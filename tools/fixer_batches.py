#!/usr/bin/env python3
"""Group the non-matching RSO functions (from build/matched_rso.json, written by tools/progress.py)
into fixer batches: one batch = one or more source files with their near-miss functions.

usage: python tools/fixer_batches.py [--min 80] [--max-files 3] [--exclude-from P0400]
writes build/fixer_batches.json and prints a summary.
"""
import argparse, json, re
from collections import defaultdict
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent

ap = argparse.ArgumentParser()
ap.add_argument("--min", type=float, default=80.0, help="only functions at or above this score")
ap.add_argument("--fns-per-batch", type=int, default=12)
ap.add_argument("--exclude-from", default=None, help="skip files whose packet number is >= this (still being written)")
ap.add_argument("--exclude-list", default=None, help="file with basenames to skip (one per line), e.g. files other agents are editing")
ap.add_argument("--out", default="build/fixer_batches.json")
a = ap.parse_args()

m = json.load(open(ROOT / "build/matched_rso.json"))
matched = m["matched"]
skip = set()
if a.exclude_list:
    skip = {l.strip() for l in open(a.exclude_list) if l.strip()}
by_file = defaultdict(list)
for sym, (pct, fname) in m["partial"].items():
    if sym in matched or pct < a.min or fname in skip:
        continue
    if a.exclude_from:
        mm = re.match(r"P(\d{4})_", fname)
        if mm and int(mm.group(1)) >= int(a.exclude_from.lstrip("P")):
            continue
    by_file[fname].append((pct, sym))

batches, cur, n = [], [], 0
for fname in sorted(by_file):
    fns = sorted(by_file[fname], reverse=True)
    cur.append({"file": "src/Ai2CppWiiFinal/" + fname, "functions": [{"symbol": s, "pct": p} for p, s in fns]})
    n += len(fns)
    if n >= a.fns_per_batch:
        batches.append(cur)
        cur, n = [], 0
if cur:
    batches.append(cur)
json.dump(batches, open(ROOT / a.out, "w"), indent=1)
total = sum(len(f["functions"]) for b in batches for f in b)
print(f"{len(batches)} batches, {total} functions (>= {a.min}%)")
