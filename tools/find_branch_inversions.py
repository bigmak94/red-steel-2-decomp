#!/usr/bin/env python3
"""Find partial functions whose diff has a conditional branch with inverted sense (bne<->beq, blt<->bge,
bgt<->ble) on the same line pair - usually an inverted float/int guard (a real logic bug).
usage: python tools/find_branch_inversions.py   (uses build/matched_rso.json)"""
import json, re, subprocess, sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
m = json.load(open(ROOT / "build/matched_rso.json"))
by_file = defaultdict(list)
for sym, (pct, fname) in m["partial"].items():
    if sym not in m["matched"] and not fname.startswith("_tmp"):
        by_file[fname].append((sym, pct))
INV = {("bne", "beq"), ("beq", "bne"), ("blt", "bge"), ("bge", "blt"), ("bgt", "ble"), ("ble", "bgt")}
rx = re.compile(r"^\s*\S?\s*(b[a-z]+)\s+\S+\s*\|\s*(b[a-z]+)\s")

def scan(item):
    fname, syms = item
    out = []
    for sym, pct in syms:
        p = subprocess.run([sys.executable, str(ROOT / "tools/fmatch.py"), "check",
                            str(ROOT / "src/Ai2CppWiiFinal" / fname), sym], capture_output=True, text=True, cwd=ROOT)
        n = 0; prev_cror = False
        for l in p.stdout.splitlines():
            mm = rx.match(l)
            if mm and (mm.group(1), mm.group(2)) in INV:
                n += 1
        if n:
            out.append((fname, sym, pct, n))
    return out

with ThreadPoolExecutor(12) as ex:
    for res in ex.map(scan, sorted(by_file.items())):
        for r in res:
            print("%s\t%s\t%s\tinverted_branches=%d" % r, flush=True)
