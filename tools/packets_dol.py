#!/usr/bin/env python3
"""
Work packets for the main.dol engine (LyN) decompilation -> build/packets_dol.json

A packet is a contiguous address run of ~10-25 engine functions owned by ONE agent. It never crosses an
estimated translation-unit boundary in the middle of a file: each estimated TU (see tools/dol_map.py) that
the packet touches becomes one source file, src/LyN/<subsystem>/<SUB>_<startaddr>.cpp. Large TUs are cut
into several packets (one file per piece, named after the piece's first address).

Every packet carries: total size, largest function, a difficulty estimate (easy / medium / hard), a VR tier
(1 = main loop, timing, renderer, video, camera, input; 2 = 2D/HUD text, memory, files; 3 = audio; 4 = rest)
and a "ready" ratio (share of its calls that go to functions that are named, SDK, or inside the packet).
Packets are ordered VR tier first, then easiest / most ready first.

Usage:
  python tools/packets_dol.py                  # (re)build build/dol_map.json if needed, write build/packets_dol.json
  python tools/packets_dol.py --show D0042     # print one packet (functions, files, difficulty)
  python tools/packets_dol.py --stats          # counts by difficulty and tier
  python tools/packets_dol.py --add-magma      # (re)generate only D0550+ (Wii layer / Magma / edgeAnim), keep D0001-D0549
"""
import argparse
import collections
import json
import math
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MAP = ROOT / "build" / "dol_map.json"
OUT = ROOT / "build" / "packets_dol.json"
SNAPSHOT = ROOT / "tools" / "packets_dol.json"  # tracked copy, read by --show when build/ has none
SRC = ROOT / "src" / "LyN"

MIN_FNS, MAX_FNS = 10, 25

TIER = {}
for s in ("main", "time", "render", "video", "K3D", "API:K3D", "CAM", "API:CAM", "IO", "API:IO", "input",
          "ViD", "API:ViD"):
    TIER[s] = 1
for s in ("STR", "API:STR", "TXG", "API:TXG", "TXT", "API:TXT", "SUB", "API:SUB", "memory", "TOO", "file",
          "LOA", "BIG", "CFG", "MTH", "API:MTH", "math"):
    TIER[s] = 2
for s in ("audio", "SND", "API:SND", "SNF", "BVO", "Bink"):
    TIER[s] = 3


def fn_difficulty(f):
    size, nps, nf, calls = f["size"], f["nps"], f["nf"], len(f["calls"])
    if size > 800 or nps > 12 or (nf > 40 and size > 400) or calls > 25 or f["icall"] > 6:
        return 2
    if size <= 160 and nps == 0 and nf <= 6 and not f["jt"] and calls <= 4:
        return 0
    return 1


def subdir(sub):
    s = sub.lstrip("~").replace("API:", "")
    return re.sub(r'[^A-Za-z0-9]', "_", s) or "misc"


def existing_defs():
    """Names of functions DEFINED (with a body) in src/LyN/**/*.cpp (rough text scan; a NONMATCHING one counts too)."""
    done = set()
    rx = re.compile(r'^(?:extern "C" )?[A-Za-z_][\w \*&:<>]*?\b(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?\{', re.M)
    if SRC.exists():
        for p in SRC.rglob("*.cpp"):
            for m in rx.finditer(p.read_text(encoding="utf-8", errors="replace")):
                done.add(m.group(1))
    return done


def build():
    if not MAP.exists():
        sys.path.insert(0, str(ROOT / "tools"))
        import dol_map
        dol_map.build()
    d = json.load(open(MAP, encoding="utf-8"))
    F = d["functions"]
    named = {f["name"] for f in F if not f["name"].startswith("fn_")}
    engine_names = {f["name"] for f in F}
    tus = d["tus"]
    # cut each TU into pieces of <= MAX_FNS, then pack consecutive pieces (same dtk object) into packets
    pieces = []
    for t in tus:
        if t["sub"].startswith("LIB:"):
            continue          # library code (libjpeg ...): use the real library, no packets
        a, n = t["first"], t["nfn"]
        k = max(1, math.ceil(n / MAX_FNS))
        step = math.ceil(n / k)
        for j in range(0, n, step):
            pieces.append({"tu": t["id"], "sub": t["sub"], "lo": a + j, "hi": min(a + j + step, a + n),
                           "whole": n <= MAX_FNS})
    packets = []
    cur = []
    for pc in pieces:
        n_cur = sum(p["hi"] - p["lo"] for p in cur)
        n_pc = pc["hi"] - pc["lo"]
        same_obj = cur and (F[cur[-1]["hi"] - 1]["obj"] == F[pc["lo"]]["obj"] or F[pc["lo"]]["obj"].startswith("auto_fn_"))
        if cur and (n_cur >= MIN_FNS or n_cur + n_pc > MAX_FNS or not same_obj or not cur[-1]["whole"] or not pc["whole"]):
            packets.append(cur)
            cur = []
        cur.append(pc)
    if cur:
        packets.append(cur)
    done = existing_defs()
    out = []
    for i, pk in enumerate(packets):
        fns = [F[k] for pc in pk for k in range(pc["lo"], pc["hi"])]
        inside = {f["name"] for f in fns}
        calls = [c for f in fns for c in f["calls"] if c not in inside]
        ready = sum(1 for c in calls if c in named or c not in engine_names) / len(calls) if calls else 1.0
        diffs = [fn_difficulty(f) for f in fns]
        total = sum(f["size"] for f in fns)
        nhard = diffs.count(2)
        avg = sum((1, 3, 8)[x] for x in diffs) / len(diffs)
        if nhard >= 3 or total > 8000 or max(f["size"] for f in fns) > 2500 or avg > 4:
            diff = "hard"
        elif nhard == 0 and avg <= 1.8 and total <= 3000:
            diff = "easy"
        else:
            diff = "medium"
        subs = collections.Counter(pc["sub"].lstrip("~") for pc in pk for _ in range(pc["hi"] - pc["lo"]))
        sub = subs.most_common(1)[0][0]
        tier = min(TIER.get(pc["sub"].lstrip("~"), 4) for pc in pk)
        files = []
        for pc in pk:
            a = F[pc["lo"]]["addr"]
            s = pc["sub"].lstrip("~")
            files.append({"path": "src/LyN/%s/%s_%s.cpp" % (subdir(s), subdir(s), a), "tu": pc["tu"],
                          "whole_tu": pc["whole"], "functions": [F[k]["name"] for k in range(pc["lo"], pc["hi"])]})
        out.append({
            "id": None, "sub": sub, "tier": tier, "difficulty": diff, "ready": round(ready, 2),
            "start": fns[0]["addr"], "end": "%08X" % (int(fns[-1]["addr"], 16) + fns[-1]["size"]),
            "nfn": len(fns), "total_size": total, "max_size": max(f["size"] for f in fns),
            "float_heavy": sum(1 for f in fns if f["nps"] > 4 or f["nf"] > 20),
            "done": sum(1 for f in fns if f["name"] in done or f["name"].split("__")[0] in done),
            "files": files,
            "functions": [{"addr": f["addr"], "name": f["name"], "size": f["size"],
                           "difficulty": ["easy", "medium", "hard"][fn_difficulty(f)]} for f in fns],
        })
    drank = {"easy": 0, "medium": 1, "hard": 2}
    out.sort(key=lambda p: (p["tier"], drank[p["difficulty"]], -p["ready"], p["start"]))
    for i, p in enumerate(out):
        p["id"] = "D%04d" % (i + 1)
    out = out + magma_packets(len(out) + 1)
    with open(OUT, "w", encoding="utf-8") as fh:
        json.dump(out, fh, indent=1)
    return out


# --------------------------------------------------------------------------------------------------------------
# Ubisoft code above the SDK: Wii system layer, Magma UI middleware, edgeAnim (packets D0550 onward).
# See docs/MAGMA_SETUP.md. Packets are numbered in ADDRESS order (not by difficulty/readiness) so that the ids
# never change when names get applied to config/RD2E41/symbols.txt. Files go under src/Magma/<group>/.
# --------------------------------------------------------------------------------------------------------------
ASM = ROOT / "build" / "RD2E41" / "asm"
MG_SRC = ROOT / "src" / "Magma"
MG_WII_LO, MG_LO, MG_EDGE_LO, MG_HI = 0x80385988, 0x8038DCE4, 0x8041E4A8, 0x80422200
# estimated TU starts inside the Wii layer (RVL_* classes of Rabbids 4 + the unnamed NAND/save code)
MG_WII_BREAKS = (0x80385D5C, 0x80386034, 0x803869B8, 0x80387B74, 0x80387C1C, 0x80387D94, 0x80388460, 0x8038CED0)
MG_GROUP_CAP = 10          # a TU's trailing run of weak functions after its static initialiser: at most this many
_MG_CALL = re.compile(r'\t(bl|b) (\w+)$')
_MG_REF = re.compile(r'(\w+)@(ha|l|sda21)')


def _mg_load():
    """Functions of 0x80385988-0x80422200 from the dtk asm, string/vtable data, prologue style."""
    fns = []
    for f in sorted(ASM.glob("*_text.s")):
        cur, pend, prol = None, None, []
        for line in open(f, encoding="utf-8", errors="replace"):
            if line.startswith("# .text:"):
                m = re.search(r'\| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)', line)
                pend = (int(m.group(1), 16), int(m.group(2), 16))
                if not (MG_WII_LO <= pend[0] < MG_HI):
                    pend = None
            elif line.startswith(".fn ") and pend:
                cur = {"addr": pend[0], "size": pend[1], "name": line[4:].rsplit(",", 1)[0].strip().strip('"'),
                       "obj": f.stem, "calls": [], "refs": [], "nf": 0, "nps": 0, "icall": 0, "jt": 0, "prol": []}
            elif line.startswith(".endfn"):
                if cur:
                    fns.append(cur)
                cur, pend = None, None
            elif cur is not None and line.startswith("/*"):
                m = _MG_CALL.search(line)
                if m and not m.group(2).startswith(".L_"):
                    cur["calls"].append(m.group(2))
                for m in _MG_REF.finditer(line):
                    if not m.group(1).startswith(".L"):
                        cur["refs"].append(m.group(1))
                if re.search(r'\t(f\w+|lfs\w*|stfs\w*|lfd\w*|stfd\w*) ', line):
                    cur["nf"] += 1
                if re.search(r'\t(ps_\w+|psq_l|psq_st) ', line):
                    cur["nps"] += 1
                if "\tbctrl" in line:
                    cur["icall"] += 1
                if "jumptable_" in line:
                    cur["jt"] = 1
                if len(cur["prol"]) < 40:
                    cur["prol"].append(re.sub(r'/\*.*\*/\s*', '', line.strip()))
    fns.sort(key=lambda x: x["addr"])
    return fns


def _mg_data():
    """strings (label -> text) and pointer tables (label -> referenced symbol names) of the data sections."""
    strs, vt = {}, {}
    for f in sorted(ASM.glob("auto_0[6-9]_*.s")) + sorted(ASM.glob("auto_1[0-2]_*.s")):
        lines = open(f, encoding="utf-8", errors="replace").read().splitlines()
        cur = None
        for i, line in enumerate(lines):
            m = re.match(r'\.obj (\S+),', line)
            if m:
                cur = m.group(1).strip('"')
                vt[cur] = []
                nxt = lines[i + 1].strip() if i + 1 < len(lines) else ""
                if nxt.startswith(".string") and not nxt.startswith(".string16"):
                    strs[cur] = nxt[8:]
                continue
            if line.startswith(".endobj"):
                cur = None
            elif cur:
                m = re.match(r'\s*\.4byte (\w+)', line)
                if m and not m.group(1).startswith("0x"):
                    vt[cur].append(m.group(1))
    return strs, vt


def _mg_style(f):
    """'size' (stmw / _savegpr from 3 regs), 'speed' (separate stw saves of 2-4 regs) or None (undecidable).
    Ubisoft's -O4,s code (engine, Wii layer, first part of Magma) and the -O4,p code (rest of Magma, edgeAnim,
    SDK) differ visibly in the way callee-saved registers are saved."""
    t = " | ".join(f["prol"])
    if "stfd f" in t or "psq_st" in t:
        return None
    if re.search(r'stmw r(2\d|30)', t):
        return "size"
    m = re.search(r'bl _savegpr_(\d+)', t)
    if m:
        return "size" if 32 - int(m.group(1)) <= 4 else None
    regs = set(re.findall(r'stw r(2[7-9]|3[01]), 0x[0-9a-f]+\(r1\)', t))
    return "speed" if len(regs) >= 2 else None


def _mg_label_group(cls):
    if cls is None:
        return None
    if cls.startswith("SpecificType"):
        return "Core"
    if cls.startswith("Action"):
        return "Action"
    if "Font" in cls:
        return "Font"
    if cls.endswith("Handler"):
        return "Handler"
    if cls.endswith("TimingStrategy"):
        return "Timing"
    return "Widget"


def magma_packets(first_id=550):
    """Packets for the Wii layer, Magma and edgeAnim (functions 0x80385988-0x80422168), appended after D0549."""
    fns = _mg_load()
    strs, vt = _mg_data()
    n = len(fns)
    idx = {f["addr"]: i for i, f in enumerate(fns)}
    byname = {f["name"]: i for i, f in enumerate(fns)}
    # dol_map (engine) names, for the "ready" estimate
    eng_named, eng_all = set(), set()
    if MAP.exists():
        for f in json.load(open(MAP, encoding="utf-8"))["functions"]:
            eng_all.add(f["name"])
            if not f["name"].startswith("fn_"):
                eng_named.add(f["name"])
    r4 = {}
    r4f = ROOT / "build" / "tmp" / "r4names" / "renames.txt"
    if r4f.exists():
        for line in open(r4f, encoding="utf-8"):
            if line.startswith("#"):
                continue
            c = line.rstrip("\n").split("\t")
            if len(c) >= 9 and c[5] != "rejected" and MG_WII_LO <= int(c[0], 16) < MG_HI:
                r4[int(c[0], 16)] = (c[2], c[5], c[8])
    for f in fns:
        f["sdk"] = [c for c in f["calls"]]
        f["style"] = _mg_style(f)
        f["region"] = "wii" if f["addr"] < MG_LO else ("edge" if f["addr"] >= MG_EDGE_LO else "magma")

    def refs_of(f):
        out = set(f["calls"])
        for r in f["refs"]:
            out.add(r)
            out.update(vt.get(r, ()))
        return out

    # ---- TU estimation: boundary BEFORE index i
    hard = {0}
    for i, f in enumerate(fns):
        if i and f["region"] != fns[i - 1]["region"]:
            hard.add(i)
        if f["addr"] in MG_WII_BREAKS:
            hard.add(i)
    sinit_idx = [i for i, f in enumerate(fns) if f["obj"].startswith("auto_fn_") and f["region"] == "magma"]
    tu_cls = {}                                # TU end index -> class string of its static initialiser
    for si in sinit_idx:
        # the TU's weak functions (ctor/dtor/inlines) follow its static initialiser: extend over the following
        # functions that are referenced from the TU so far (from the previous boundary to the last member)
        t0 = max(h for h in hard if h <= si)
        refd = set()
        for g in range(t0, si + 1):
            refd |= refs_of(fns[g])
        last = si
        j = si + 1
        while j < n and j - si <= MG_GROUP_CAP and fns[j]["region"] == "magma" and fns[j]["name"] in refd:
            refd |= refs_of(fns[j])
            last = j
            j += 1
        if last + 1 < n:
            hard.add(last + 1)
        cls = [strs[r][1:-1] for r in fns[si]["refs"] if r in strs]
        tu_cls[last + 1] = cls[0] if cls else None
    bounds = sorted(hard) + [n]
    tus = []
    for a, b in zip(bounds, bounds[1:]):
        if b > a:
            tus.append((a, b))
    # group (directory) of each TU: class family of its static initialiser, inherited from the previous TU
    grp, prev = [], "Core"
    for (a, b) in tus:
        r = fns[a]["region"]
        if r != "magma":
            grp.append(r)
            continue
        g = _mg_label_group(tu_cls.get(b))
        prev = g or prev
        grp.append(prev)
    # mode (compiler flags) of each TU: see docs/MAGMA_SETUP.md
    modes, last_mode = [], "core"
    for (a, b), g in zip(tus, grp):
        r = fns[a]["region"]
        votes = collections.Counter(fns[k]["style"] for k in range(a, b) if fns[k]["style"])
        if r == "wii":
            modes.append(("wii", "evidence" if votes["size"] else "region"))
        elif r == "edge":
            modes.append(("edge", "evidence" if votes["speed"] else "region"))
        else:
            if votes["size"] and votes["speed"]:
                m, c = ("core" if votes["size"] > votes["speed"] else "speed"), "mixed"
            elif votes["size"]:
                m, c = "core", "evidence"
            elif votes["speed"]:
                m, c = "speed", "evidence"
            else:
                m, c = last_mode, "inherited"
            last_mode = m
            modes.append((m, c))
    # ---- pieces (<= MAX_FNS functions) and packets
    pieces = []
    for t, (a, b) in enumerate(tus):
        cnt = b - a
        mx = 5 if fns[a]["region"] == "edge" else MAX_FNS      # edgeAnim: 19 functions, 15 KB, four of them huge
        k = max(1, math.ceil(cnt / mx))
        step = math.ceil(cnt / k)
        for j in range(0, cnt, step):
            pieces.append({"tu": 1000 + t, "t": t, "lo": a + j, "hi": min(a + j + step, b), "whole": cnt <= mx})
    packets, cur = [], []
    for pc in pieces:
        n_cur = sum(p["hi"] - p["lo"] for p in cur)
        n_pc = pc["hi"] - pc["lo"]
        same = cur and fns[cur[-1]["lo"]]["region"] == fns[pc["lo"]]["region"] and modes[cur[-1]["t"]][0] == modes[pc["t"]][0]
        if cur and (n_cur >= MIN_FNS or n_cur + n_pc > MAX_FNS or not same or not cur[-1]["whole"] or not pc["whole"]
                    or fns[pc["lo"]]["region"] == "edge"):
            packets.append(cur)
            cur = []
        cur.append(pc)
    if cur:
        packets.append(cur)
    # functions already written (src/Magma/**/*.cpp, probes excluded)
    done = {}
    rx = re.compile(r'^(?:extern "C" )?[A-Za-z_][\w \*&:<>]*?\b(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?\{', re.M)
    if MG_SRC.exists():
        for pth in MG_SRC.rglob("*.cpp"):
            if any(x in pth.parts for x in ("_probe", "_examples", "_scratch")):
                continue
            done[pth.relative_to(ROOT).as_posix()] = {m.group(1) for m in rx.finditer(
                pth.read_text(encoding="utf-8", errors="replace"))}
    names_all = eng_all | {f["name"] for f in fns}
    named = eng_named | {f["name"] for f in fns if not f["name"].startswith("fn_")}
    out = []
    for pk in packets:
        pf = [fns[k] for pc in pk for k in range(pc["lo"], pc["hi"])]
        inside = {f["name"] for f in pf}
        calls = [c for f in pf for c in set(f["calls"]) if c not in inside]
        ready = sum(1 for c in calls if c in named or c not in names_all) / len(calls) if calls else 1.0
        def fd(f):
            size, calls_n = f["size"], len(set(f["calls"]))
            if size > 800 or f["nps"] > 12 or (f["nf"] > 40 and size > 400) or calls_n > 25 or f["icall"] > 6:
                return 2
            if size <= 160 and f["nps"] == 0 and f["nf"] <= 6 and not f["jt"] and calls_n <= 4:
                return 0
            return 1
        diffs = [fd(f) for f in pf]
        total = sum(f["size"] for f in pf)
        nhard = diffs.count(2)
        avg = sum((1, 3, 8)[x] for x in diffs) / len(diffs)
        if nhard >= 3 or total > 8000 or max(f["size"] for f in pf) > 2500 or avg > 4:
            diff = "hard"
        elif nhard == 0 and avg <= 1.8 and total <= 3000:
            diff = "easy"
        else:
            diff = "medium"
        region = pf[0]["region"]
        files = []
        for pc in pk:
            a = fns[pc["lo"]]["addr"]
            g = grp[pc["t"]]
            if region == "wii":
                path, label = "src/Magma/wii/WII_%08X.cpp" % a, "wii"
            elif region == "edge":
                path, label = "src/Magma/edge/EDGE_%08X.cpp" % a, "edge"
            else:
                path, label = "src/Magma/%s/%s_%08X.cpp" % (g, g.upper(), a), g
            files.append({"path": path, "tu": pc["tu"], "whole_tu": pc["whole"], "mode": modes[pc["t"]][0],
                          "mode_basis": modes[pc["t"]][1],
                          "functions": [fns[k]["name"] for k in range(pc["lo"], pc["hi"])]})
        fl = []
        for f in pf:
            e = {"addr": "%08X" % f["addr"], "name": f["name"], "size": f["size"],
                 "difficulty": ["easy", "medium", "hard"][fd(f)]}
            if f["addr"] in r4:
                e["r4_name"], e["r4_conf"], e["r4_sig"] = r4[f["addr"]]
            fl.append(e)
        fdone = 0
        for fl_ in files:
            have = done.get(fl_["path"], ())
            fdone += sum(1 for nm in fl_["functions"] if nm in have or nm.split("__")[0] in have)
        out.append({
            "id": None, "sub": {"wii": "WII", "edge": "EDGE"}.get(region, "MGM:" + grp[pk[0]["t"]]),
            "tier": {"wii": 4, "magma": 2, "edge": 1}[region], "difficulty": diff, "ready": round(ready, 2),
            "start": "%08X" % pf[0]["addr"], "end": "%08X" % (pf[-1]["addr"] + pf[-1]["size"]),
            "nfn": len(pf), "total_size": total, "max_size": max(f["size"] for f in pf),
            "float_heavy": sum(1 for f in pf if f["nps"] > 4 or f["nf"] > 20),
            "done": fdone,
            "files": files, "functions": fl,
        })
    for i, p in enumerate(out):
        p["id"] = "D%04d" % (first_id + i)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--show")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--rebuild-map", action="store_true")
    ap.add_argument("--add-magma", action="store_true",
                    help="(re)generate only the packets D0550+ (Wii layer, Magma, edgeAnim) and write them after "
                         "the existing D0001-D0549, which stay untouched")
    args = ap.parse_args()
    if args.add_magma:
        old = json.load(open(OUT, encoding="utf-8"))
        out = [p for p in old if int(p["id"][1:]) < 550] + magma_packets(550)
        with open(OUT, "w", encoding="utf-8") as fh:
            json.dump(out, fh, indent=1)
        d = collections.Counter(p["difficulty"] for p in out[549:])
        print("%d packets D0001-D%04d (D0550+: %d packets, %d functions, %s) -> %s" % (
            len(out), len(out), len(out) - 549, sum(p["nfn"] for p in out[549:]), dict(d), OUT.relative_to(ROOT)))
        return 0
    if args.show:
        for p in json.load(open(OUT if OUT.exists() else SNAPSHOT, encoding="utf-8")):
            if p["id"] == args.show:
                print("%s  %s  tier %d  %s  %d fns  %d bytes (max %d)  ready %.2f  %s-%s" % (
                    p["id"], p["sub"], p["tier"], p["difficulty"], p["nfn"], p["total_size"], p["max_size"],
                    p["ready"], p["start"], p["end"]))
                for fl in p["files"]:
                    print("  file", fl["path"], ("(whole TU)" if fl["whole_tu"] else "(part of a larger TU)") +
                          ("  [flags mode: %s, %s]" % (fl["mode"], fl["mode_basis"]) if "mode" in fl else ""))
                    for n in fl["functions"]:
                        f = next(x for x in p["functions"] if x["name"] == n)
                        print("     %s %-40s %5d %s" % (f["addr"], n, f["size"], f["difficulty"]))
                        if f.get("r4_sig") or f.get("r4_name"):
                            # name/signature of the same function in Raving Rabbids: Travel in Time (LyN);
                            # "inferred" hints are position-only guesses: verify against the asm.
                            print("          R4 (%s): %s" % (f.get("r4_conf", "?"), f.get("r4_sig") or f.get("r4_name")))
                return 0
        print("no packet", args.show)
        return 1
    if args.rebuild_map:
        sys.path.insert(0, str(ROOT / "tools"))
        import dol_map
        dol_map.build()
    out = build()
    c = collections.Counter((p["tier"], p["difficulty"]) for p in out)
    d = collections.Counter(p["difficulty"] for p in out)
    print("%d packets, %d functions -> %s" % (len(out), sum(p["nfn"] for p in out), OUT.relative_to(ROOT)))
    print("by difficulty:", dict(d))
    for t in (1, 2, 3, 4):
        print("  tier %d: %s" % (t, {k: c[(t, k)] for k in ("easy", "medium", "hard")}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
