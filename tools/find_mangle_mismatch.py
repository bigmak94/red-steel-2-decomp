#!/usr/bin/env python3
"""Find near-miss functions whose diff contains a call to the same function name but with a
different mangled signature (wrong parameter/pointer types in our declaration).

usage: python tools/find_mangle_mismatch.py      (uses build/matched_rso.json 'partial')
prints: file  symbol  pct  ours -> original
"""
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

line_re = re.compile(r"^\s*\S?\s*bl (\S+)\s*\|\s*bl (\S+)")


def scan(item):
    fname, syms = item
    out = []
    for sym, pct in syms:
        p = subprocess.run([sys.executable, str(ROOT / "tools/fmatch.py"), "check",
                            str(ROOT / "src/Ai2CppWiiFinal" / fname), sym],
                           capture_output=True, text=True, cwd=ROOT)
        seen = set()
        for l in p.stdout.splitlines():
            mm = line_re.match(l)
            if not mm:
                continue
            a, b = mm.group(1), mm.group(2)
            if a != b and a.split("__")[0] == b.split("__")[0] and (a, b) not in seen:
                seen.add((a, b))
                out.append((fname, sym, pct, a, b))
    return out


with ThreadPoolExecutor(12) as ex:
    for res in ex.map(scan, sorted(by_file.items())):
        for fname, sym, pct, a, b in res:
            print(f"{fname}\t{sym}\t{pct}\tORIGINAL {a}\tOURS {b}", flush=True)
