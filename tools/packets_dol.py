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
    with open(OUT, "w", encoding="utf-8") as fh:
        json.dump(out, fh, indent=1)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--show")
    ap.add_argument("--stats", action="store_true")
    ap.add_argument("--rebuild-map", action="store_true")
    args = ap.parse_args()
    if args.show:
        for p in json.load(open(OUT, encoding="utf-8")):
            if p["id"] == args.show:
                print("%s  %s  tier %d  %s  %d fns  %d bytes (max %d)  ready %.2f  %s-%s" % (
                    p["id"], p["sub"], p["tier"], p["difficulty"], p["nfn"], p["total_size"], p["max_size"],
                    p["ready"], p["start"], p["end"]))
                for fl in p["files"]:
                    print("  file", fl["path"], "(whole TU)" if fl["whole_tu"] else "(part of a larger TU)")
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
