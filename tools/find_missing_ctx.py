#!/usr/bin/env python3
"""Find partial functions whose diff shows SCR2CPP_PushContext/PopContext present on only one side
(missing or extra `SCR2CPP_Context ctx(m_scr);` guard). usage: python tools/find_missing_ctx.py"""
import json, re, subprocess, sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
m = json.load(open(ROOT / "build/matched_rso.json"))
by_file = defaultdict(list)
for sym, (pct, fname) in m["partial"].items():
    if sym not in m["matched"]:
        by_file[fname].append((sym, pct))

def scan(item):
    fname, syms = item
    out = []
    for sym, pct in syms:
        p = subprocess.run([sys.executable, str(ROOT / "tools/fmatch.py"), "check",
                            str(ROOT / "src/Ai2CppWiiFinal" / fname), sym], capture_output=True, text=True, cwd=ROOT)
        t = y = 0
        for l in p.stdout.splitlines():
            if "|" not in l: continue
            a, b = l.split("|", 1)
            if "PushContext" in a: t += 1
            if "PushContext" in b: y += 1
        if t != y:
            out.append((fname, sym, pct, t, y))
    return out

with ThreadPoolExecutor(12) as ex:
    for res in ex.map(scan, sorted(by_file.items())):
        for r in res:
            print("%s\t%s\t%s\ttarget_push=%d\tours_push=%d" % r, flush=True)
