#!/usr/bin/env python3
"""
Map of the main.dol engine code (LyN + game core, 0x800065A0-0x802A57E4).

Reads only the dtk output (build/RD2E41/asm/*.s) and writes build/dol_map.json:
  functions : addr, size, name, auto-object, est. TU, subsystem, callees, #callers, strings, stats
  tus       : estimated translation units (address runs) with their evidence
  regions   : contiguous address runs of one subsystem

Usage:
  python tools/dol_map.py                 # build the map (and print a summary)
  python tools/dol_map.py --show ADDR     # what the map knows about one function

Optional SDK names (from the SDK-identification work) are read from build/sdk_names.txt or
build/tmp/sdk/cov_sdk.txt when present ("ADDR SIZE CURNAME STATUS NAME" lines); they are only used to
classify engine functions by the SDK libraries they call (GX -> renderer, WPAD/KPAD -> input, ...).
"""
import argparse
import bisect
import collections
import glob
import json
import os
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASM = ROOT / "build" / "RD2E41" / "asm"
OUT = ROOT / "build" / "dol_map.json"

ENGINE_LO, ENGINE_HI = 0x800065A0, 0x802A57E4   # .text start .. start of MSL/Runtime (strlen)
MAGMA_LO, MAGMA_HI = 0x80392FF4, 0x80422180       # Ubisoft C++ UI framework linked after the SDK (out of scope here)
# third-party / runtime code inside the engine range (from docs/MAIN_DOL_LIBS_MAP.md): not decompiled
LIB_RANGES = [(0x80041C2C, 0x8006558C, "libjpeg")]
CALL_WINDOW = 300                                 # functions; calls within this distance are TU-local evidence
SHARE_WINDOW = 3                                  # functions on each side of a gap compared for shared callees

FLOAT_OPS = re.compile(r'\t(f\w+|lfs\w*|stfs\w*|lfd\w*|stfd\w*) ')
PS_OPS = re.compile(r'\t(ps_\w+|psq_l|psq_st) ')
CALL = re.compile(r'\t(bl|b) (\w+)$')
REF = re.compile(r'(\w+)@(ha|l|sda21)')
INS = re.compile(r'^/\* ([0-9A-F]{8}) ')

# SDK library -> engine subsystem hint (VR-relevant areas)
SDK_LIB_HINT = [
    (re.compile(r'^_*GX'), "render"), (re.compile(r'^_*VI'), "video"), (re.compile(r'^_*(WPAD|KPAD|WUD|wpad|kpad)'), "input"),
    (re.compile(r'^_*(PAD|SI)'), "input"), (re.compile(r'^_*(AX|AI|DSP|ax)'), "audio"),
    (re.compile(r'^_*(DVD|NAND|nand|ARC|ISFS|CNT)'), "file"), (re.compile(r'^_*(OSAlloc|OSCreateHeap|MEM)'), "memory"),
    (re.compile(r'^_*(OSGetTick|OSGetTime|OSTicksTo|OSCreateAlarm|OSSetAlarm)'), "time"),
    (re.compile(r'^_*(OSCreateThread|OSResumeThread|OSSleepThread|OSWakeupThread|OSInitMutex|OSLockMutex|OSUnlockMutex|OSWaitCond|OSSignalCond|OSSendMessage|OSReceiveMessage)'), "thread"),
    (re.compile(r'^_*(SC|HBM|TPL|CARD|ENC|NWC24|VF)'), "system"), (re.compile(r'^_*(MTX|PSMTX|C_MTX|PSVEC|VEC|C_VEC|QUAT|PSQUAT)'), "math"),
]

# tags seen in engine error strings -> subsystem
TAG_SUB = {"K3D": "K3D", "ViD": "ViD", "WORld": "WOR", "EVE": "EVE", "SNF": "SNF", "BackgroundVideO": "BVO",
           "Bink": "Bink", "GRI": "GRID", "SUB": "SUB", "ACT": "ACT", "Script": "SCR", "SNK": "SND", "OBJ": "OBJ",
           "VIS": "VIS", "SDP": "SDP", "SAV": "SAV", "PAR": "PAR", "VEG": "VEG", "SplashTexture": "K3D", "SKL": "SKL",
           "Loading": "LOA", "LOO": "LOO", "ConFiG": "CFG", "BIGfile": "BIG", "TOOdynpool": "TOO", "MaGMa": "MGM",
           "Magma": "MGM"}

# script-API prefixes -> engine subsystem (the _C functions are the scripts' view of the engine)
API_SUB = {"IO": "IO", "MTH": "MTH", "OBJ": "OBJ", "ACT": "ACT", "SCR": "SCR", "SCR2CPP": "SCR", "DYN": "DYN",
           "DBG": "DBG", "MGM": "MGM", "WOR": "WOR", "VIS": "VIS", "MDF": "MDF", "TIME": "TIME", "K3D": "K3D",
           "ZDE": "ZDE", "GRID": "GRID", "SAV": "SAV", "SND": "SND", "MATANIM": "MAT", "MAT": "MAT", "STR": "STR",
           "CAM": "CAM", "ViD": "ViD", "VIF": "VIF", "BVO": "BVO", "RAY": "RAY", "EVE": "EVE", "SUB": "SUB",
           "COLOR": "COLOR", "TXT": "TXT", "TXG": "TXG", "SKL": "SKL", "TRG": "TRG", "SNL": "SNL", "COB": "COB",
           "GRP": "OBJ", "LST": "OBJ", "LOA": "LOA", "WII": "ViD", "TBL": "TBL", "LIG": "LIG", "GBV": "GBV"}

# what a VR port has to touch
VR_SUBSYSTEMS = {
    "main": "entry point, init, main loop",
    "time": "frame timing",
    "render": "renderer: GX command emission",
    "video": "video mode / VI / retrace",
    "K3D": "renderer core (K3D)",
    "CAM": "camera, view / projection",
    "STR": "2D text drawing", "TXG": "2D text/glyphs", "TXT": "localised text", "SUB": "subtitles",
    "IO": "input layer (Wiimote / Nunchuk / MotionPlus)", "input": "input (WPAD/KPAD callers)",
    "SND": "audio", "audio": "audio (AX callers)",
    "file": "file / disc / NAND", "LOA": "loading", "BIG": "bigfile",
    "memory": "allocators", "TOO": "memory pools (TOOdynpool)",
}


def lib_of(addr):
    for lo, hi, name in LIB_RANGES:
        if lo <= addr < hi:
            return name
    return None


def load_functions():
    fns = []
    for f in sorted(ASM.glob("*_text.s")):
        cur = None
        for line in open(f, encoding="utf-8", errors="replace"):
            if line.startswith("# .text:"):
                m = re.search(r'\| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)', line)
                pending = (int(m.group(1), 16), int(m.group(2), 16))
            elif line.startswith(".fn "):
                cur = {"addr": pending[0], "size": pending[1], "name": line[4:].split(",")[0].strip().strip('"'),
                       "obj": f.stem, "calls": [], "tails": [], "refs": [], "nf": 0, "nps": 0, "nins": 0,
                       "icall": 0, "jt": 0}
            elif line.startswith(".endfn"):
                fns.append(cur)
                cur = None
            elif cur is not None and line.startswith("/*"):
                cur["nins"] += 1
                m = CALL.search(line)
                if m and not m.group(2).startswith(".L_"):
                    (cur["calls"] if m.group(1) == "bl" else cur["tails"]).append(m.group(2))
                for m in REF.finditer(line):
                    if not m.group(1).startswith(".L"):
                        cur["refs"].append(m.group(1))
                if FLOAT_OPS.search(line):
                    cur["nf"] += 1
                if PS_OPS.search(line):
                    cur["nps"] += 1
                if "\tbctrl" in line:
                    cur["icall"] += 1
                if "jumptable_" in line:
                    cur["jt"] = 1
    fns.sort(key=lambda x: x["addr"])
    return fns


def load_data():
    """label -> {addr, size, sec, kind, val}"""
    labs = {}
    for f in sorted(ASM.glob("*.s")):
        if f.stem.endswith("_text") or f.stem.startswith("__"):
            continue
        sec, pend, cur = None, None, None
        lines = open(f, encoding="utf-8", errors="replace").read().splitlines()
        for i, line in enumerate(lines):
            if line.startswith(".section") or line in (".data", ".text"):
                sec = line.split()[1].rstrip(",") if line.startswith(".section") else line
            m = re.match(r'# (\.\w+):0x[0-9A-F]+ \| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)', line)
            if m:
                pend = (m.group(1), int(m.group(2), 16), int(m.group(3), 16))
            m = re.match(r'\.obj (\S+),', line)
            if m and pend:
                nm = m.group(1).strip('"')
                nxt = lines[i + 1].strip() if i + 1 < len(lines) else ""
                kind, val = "data", None
                if nxt.startswith(".string16"):
                    kind, val = "wstring", nxt[10:]
                elif nxt.startswith(".string"):
                    kind, val = "string", nxt[8:]
                elif nxt.startswith(".float"):
                    kind, val = "float", nxt[7:]
                elif nxt.startswith(".double"):
                    kind, val = "double", nxt[8:]
                if nm.startswith("jumptable_"):
                    kind = "jumptable"
                labs[nm] = {"addr": pend[1], "size": pend[2], "sec": pend[0], "kind": kind, "val": val}
    return labs


def load_sdk_names():
    out = {}
    for p in (ROOT / "build" / "sdk_names.txt", ROOT / "build" / "tmp" / "sdk" / "cov_sdk.txt"):
        if p.exists():
            for line in open(p, encoding="utf-8", errors="replace"):
                parts = line.split()
                if len(parts) >= 5 and re.match(r'^[0-9A-F]{8}$', parts[0]):
                    out[int(parts[0], 16)] = parts[4]
            break
    return out


def sdk_hint(name):
    for rx, sub in SDK_LIB_HINT:
        if rx.match(name):
            return sub
    return None


def api_prefix(name):
    m = re.match(r'^([A-Za-z0-9]+?)_', name)
    if m and (name.endswith("_C") or "_C__F" in name or name.startswith(("SCR_go_", "SCR2CPP_", "SCR_"))):
        return m.group(1)
    return None


def string_tag(s):
    m = re.match(r'"\[([A-Za-z]+)\]', s or "")
    return m.group(1) if m else None


def build():
    fns = load_functions()
    labs = load_data()
    sdk = load_sdk_names()
    byname = {f["name"]: f for f in fns}
    addr2fn = {f["addr"]: f for f in fns}
    for a, nm in sdk.items():
        if a in addr2fn and addr2fn[a]["name"].startswith("fn_"):
            addr2fn[a]["sdk_name"] = nm
    eng = [f for f in fns if ENGINE_LO <= f["addr"] < ENGINE_HI]
    eidx = {f["name"]: i for i, f in enumerate(eng)}

    # callers
    ncall = collections.Counter()
    for f in fns:
        for c in set(f["calls"] + f["tails"]):
            ncall[c] += 1

    # ---------- TU estimation ----------
    n = len(eng)
    hard = set()          # boundary BEFORE index i
    why = collections.defaultdict(list)
    for i, f in enumerate(eng):
        if i and eng[i - 1]["obj"] != f["obj"] and not f["obj"].startswith(("auto_fn_", "auto_dtor_")):
            hard.add(i); why[i].append("dtk split")
        if f["obj"].startswith(("auto_fn_", "auto_dtor_")) and i + 1 < n:
            hard.add(i + 1); why[i + 1].append("after sinit")
        if i and lib_of(f["addr"]) != lib_of(eng[i - 1]["addr"]):
            hard.add(i); why[i].append("library range")
    # private data labels: referenced only by engine functions within a small window
    users = collections.defaultdict(set)
    for i, f in enumerate(eng):
        for r in f["refs"]:
            L = labs.get(r)
            if L and (L["kind"] in ("string", "wstring", "jumptable")):
                users[r].add(i)
    for f in fns:
        if not (ENGINE_LO <= f["addr"] < ENGINE_HI):
            for r in f["refs"]:
                if r in users:
                    users[r].add(-1)
    span = [0] * (n + 1)   # span[i] > 0: no boundary allowed before i
    private = {}
    for r, us in users.items():
        if -1 in us:
            continue
        lo, hi = min(us), max(us)
        if eng[hi]["addr"] - eng[lo]["addr"] > 0x8000:
            continue      # shared constant (e.g. a global const float) - not TU evidence
        private[r] = (lo, hi)
        span[lo + 1] += 1
        span[hi + 1] -= 1
    inside = [False] * (n + 1)
    acc = 0
    for i in range(n + 1):
        acc += span[i]
        inside[i] = acc > 0
    # duplicate literal values (a TU stores each literal once): a boundary lies between two copies
    copies = collections.defaultdict(list)
    for r, (lo, hi) in private.items():
        L = labs.get(r)
        if L and L["kind"] in ("string", "wstring") and L["val"] is not None:
            copies[(L["kind"], L["val"])].append((lo, hi, r))
    dup_gaps = []
    for key, cl in copies.items():
        cl.sort()
        for (alo, ahi, _), (blo, bhi, _) in zip(cl, cl[1:]):
            if ahi < blo:
                dup_gaps.append((ahi + 1, blo))      # boundary somewhere in [ahi+1, blo]
    # choose a boundary for each dup gap: an allowed position, preferring an existing hard boundary,
    # else the position with the largest jump of the "next private data address"
    firstref = [None] * n
    for r, (lo, hi) in private.items():
        a = labs[r]["addr"]
        if firstref[lo] is None or a < firstref[lo]:
            firstref[lo] = a
    soft = set()
    for lo, hi in sorted(set(dup_gaps)):
        if any(lo <= h <= hi for h in hard | soft):
            continue
        cands = [k for k in range(lo, hi + 1) if 0 < k < n and not inside[k]]
        if not cands:
            continue
        soft.add(cands[0] if len(cands) == 1 else min(cands, key=lambda k: (-(eng[k]["addr"] - eng[k - 1]["addr"]), k)))
    for k in soft:
        why[k].append("duplicate literal")
    # call locality: static helpers are called from their own TU, so a gap that no nearby call crosses
    # is a likely TU boundary
    cross = [0] * (n + 1)
    for i, f in enumerate(eng):
        for c in f["calls"] + f["tails"]:
            j = eidx.get(c)
            if j is None or j == i or abs(j - i) > CALL_WINDOW:
                continue
            a, b = min(i, j), max(i, j)
            cross[a + 1] += 1
            cross[b + 1] -= 1
    acc = 0
    ccount = [0] * (n + 1)
    for k in range(1, n):
        acc += cross[k]
        ccount[k] = acc
        if acc == 0 and not inside[k] and k not in hard:
            # neighbours that call the same functions are usually written together: keep them
            left = set(c for f in eng[max(0, k - SHARE_WINDOW):k] for c in f["calls"] + f["tails"])
            right = set(c for f in eng[k:k + SHARE_WINDOW] for c in f["calls"] + f["tails"])
            if not (left & right):
                soft.add(k); why[k].append("no call crosses")
    # script-API wrapper families (CAM_*_C, OBJ_*_C ...) live in one file per family
    prevp, previ = None, None
    for i, f in enumerate(eng):
        p = api_prefix(f["name"])
        if not p:
            continue
        p = API_SUB.get(p, p)
        if prevp and p != prevp and not any(previ < k <= i for k in hard | soft):
            cands = [k for k in range(previ + 1, i + 1) if not inside[k]]
            if cands:
                k = min(cands, key=lambda k: (ccount[k], -k))
                soft.add(k); why[k].append("API family change")
        prevp, previ = p, i
    allowed = [k for k in range(1, n) if not inside[k]]
    bounds = sorted(hard | soft)
    tus = []
    start = 0
    for b in bounds + [n]:
        if b <= start:
            continue
        tus.append((start, b))
        start = b
    tu_of = [0] * n
    for t, (a, b) in enumerate(tus):
        for i in range(a, b):
            tu_of[i] = t

    # ---------- subsystem evidence ----------
    ev = [collections.Counter() for _ in range(n)]
    for i, f in enumerate(eng):
        p = api_prefix(f["name"])
        if p and p in API_SUB:
            ev[i]["API:" + API_SUB[p]] += 5
        if f["name"] == "main":
            ev[i]["main"] += 10
        for r in f["refs"]:
            L = labs.get(r)
            if L and L["kind"] == "string":
                t = string_tag(L["val"])
                if t in TAG_SUB:
                    ev[i][TAG_SUB[t]] += 4
                v = L["val"] or ""
                if re.search(r'JPEG|jpeg|Huffman|APP14|JFIF|DCT|quantization', v):
                    ev[i]["libjpeg"] += 4
                if re.search(r'Bink|bink|BINK', v):
                    ev[i]["Bink"] += 3
        for c in f["calls"] + f["tails"]:
            g = byname.get(c)
            nm = (g.get("sdk_name") if g else None) or c
            if g and g["addr"] >= ENGINE_HI:
                h = sdk_hint(nm)
                if h:
                    ev[i][h] += 1 if h == "math" else 2
    # callers of the _C API wrappers' implementation: a callee only called from one API family inherits it
    api_callers = collections.defaultdict(collections.Counter)
    for i, f in enumerate(eng):
        p = api_prefix(f["name"])
        if p and p in API_SUB:
            for c in set(f["calls"] + f["tails"]):
                if c in eidx:
                    api_callers[eidx[c]][API_SUB[p]] += 1
    for j, cnt in api_callers.items():
        if len(cnt) == 1:
            ev[j][next(iter(cnt))] += 3
        else:
            for k, v in cnt.items():
                ev[j][k] += 1
    # per TU vote, then fill unknown TUs from neighbours of the same auto object
    tu_sub = []
    for (a, b) in tus:
        c = collections.Counter()
        for i in range(a, b):
            for k, v in ev[i].items():
                c[k.replace("API:", "") if not k.startswith("API:") else k] += v
        lib = lib_of(eng[a]["addr"])
        tu_sub.append("LIB:" + lib if lib else (c.most_common(1)[0][0] if c else None))
    # API wrapper TUs keep "API:X"; others: propagate along address
    for t in range(len(tus)):
        if tu_sub[t] is None:
            # nearest labelled TU in the same dtk object (prefer previous)
            obj = eng[tus[t][0]]["obj"]
            for d in range(1, 8):
                for u in (t - d, t + d):
                    if 0 <= u < len(tus) and tu_sub[u] and eng[tus[u][0]]["obj"] == obj and not tu_sub[u].startswith("API:"):
                        tu_sub[t] = "~" + tu_sub[u].lstrip("~")
                        break
                if tu_sub[t]:
                    break
    out_fns = []
    for i, f in enumerate(eng):
        strs = []
        for r in f["refs"]:
            L = labs.get(r)
            if L and L["kind"] in ("string", "wstring") and L["val"] not in strs:
                strs.append(L["val"])
        sdkc = sorted({(byname[c].get("sdk_name") or c) for c in f["calls"] + f["tails"]
                       if c in byname and byname[c]["addr"] >= ENGINE_HI})
        own = ev[i].most_common(1)[0][0] if ev[i] else None
        out_fns.append({
            "addr": "%08X" % f["addr"], "size": f["size"], "name": f["name"], "obj": f["obj"], "tu": tu_of[i],
            "sub": tu_sub[tu_of[i]] or "?", "own": own, "calls": sorted(set(f["calls"] + f["tails"])),
            "sdk_calls": sdkc, "ncallers": ncall[f["name"]], "strings": strs[:6], "nins": f["nins"],
            "nf": f["nf"], "nps": f["nps"], "icall": f["icall"], "jt": f["jt"],
        })
    out_tus = [{"id": t, "start": "%08X" % eng[a]["addr"], "end": "%08X" % (eng[b - 1]["addr"] + eng[b - 1]["size"]),
                "nfn": b - a, "first": a, "sub": tu_sub[t] or "?", "why": why.get(a, [])} for t, (a, b) in enumerate(tus)]
    # regions: merge consecutive TUs with the same subsystem (ignoring "~")
    regions = []
    for t in out_tus:
        s = t["sub"].lstrip("~")
        if regions and regions[-1]["sub"] == s:
            regions[-1]["end"] = t["end"]; regions[-1]["nfn"] += t["nfn"]; regions[-1]["ntu"] += 1
        else:
            regions.append({"sub": s, "start": t["start"], "end": t["end"], "nfn": t["nfn"], "ntu": 1})
    res = {"engine": ["%08X" % ENGINE_LO, "%08X" % ENGINE_HI], "functions": out_fns, "tus": out_tus,
           "regions": regions, "allowed_boundaries": len(allowed),
           "evidence": dict(collections.Counter(w for k in why for w in set(why[k])))}
    OUT.parent.mkdir(parents=True, exist_ok=True)
    with open(OUT, "w", encoding="utf-8") as fh:
        json.dump(res, fh)
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--show")
    args = ap.parse_args()
    if args.show:
        d = json.load(open(OUT))
        a = args.show.upper().replace("0X", "").replace("FN_", "")
        for f in d["functions"]:
            if f["addr"] == a or f["name"] == args.show:
                print(json.dumps(f, indent=1))
                t = d["tus"][f["tu"]]
                print("TU:", t)
        return 0
    res = build()
    subs = collections.Counter()
    sizes = collections.Counter()
    for f in res["functions"]:
        subs[f["sub"].lstrip("~")] += 1
        sizes[f["sub"].lstrip("~")] += f["size"]
    print("%d engine functions, %d estimated TUs, %d regions; boundary evidence: %s" %
          (len(res["functions"]), len(res["tus"]), len(res["regions"]), res["evidence"]))
    for s, c in subs.most_common():
        print("  %-12s %5d fns %8d bytes" % (s, c, sizes[s]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
