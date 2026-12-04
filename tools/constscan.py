#!/usr/bin/env python3
"""Scan non-matching RSO functions for WRONG CONSTANTS: diff lines where both sides reference
initialised data (float/double literals, string labels) whose bytes differ.

usage: python tools/constscan.py [--min 90] [--files A.cpp B.cpp ...]
Reads build/matched_rso.json (tools/progress.py) for the non-matching list. One compile per file,
sequential (safe to run beside agents). Prints `pct file symbol: target=<val> ours=<val>`.
"""
import argparse, json, struct, sys, tempfile
from collections import defaultdict
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import fmatch as fm

def show(b):
    if b is None: return '?'
    if len(b) >= 8 and len(b) < 12:
        return f'{struct.unpack(">d", b[:8])[0]!r}(d)'
    if len(b) >= 4 and len(b) < 8:
        return f'{struct.unpack(">f", b[:4])[0]!r}(f)'
    s = b[:24]
    return repr(s.split(b"\0")[0]) if s.count(b"\0") < len(s) else s.hex()

ap = argparse.ArgumentParser()
ap.add_argument('--min', type=float, default=90.0)
ap.add_argument('--files', nargs='*')
a = ap.parse_args()
part = json.load(open(fm.ROOT / 'build/matched_rso.json'))['partial']
by_file = defaultdict(list)
for sym, (pct, f) in part.items():
    if pct >= a.min and (not a.files or f in {Path(x).name for x in a.files}):
        by_file[f].append((pct, sym))
idx = fm.get_index(); flagsdb = fm.load_flags()
for f in sorted(by_file):
    src = fm.ROOT / 'src/Ai2CppWiiFinal' / f
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / 'out.o'
        syms = [s for s in by_file[f] if s[1] in idx]
        if not syms: continue
        mod = idx[syms[0][1]]['module']
        flags = flagsdb['common'] + flagsdb[mod]['flags'] + ['-i', str(fm.ROOT / 'include'), '-i', str(src.parent)]
        ok, msg = fm.compile_src(src, flagsdb[mod]['cc'], flags, obj)
        if not ok:
            print(f'COMPILE ERROR {f}', flush=True); continue
        fm.rename_sinit(obj, src.name)
        rdata = fm.elf_symbol_bytes(obj)
        for pct, sym in sorted(syms, reverse=True):
            e = idx[sym]
            try:
                d = fm.objdiff(fm.ROOT / e['obj'], obj, sym, td)
                l = fm.find_sym(d['left'], sym); r = fm.find_sym(d['right'], sym)
            except Exception as ex:
                continue
            if not l or not r: continue
            ldata = dict(fm.module_data(mod)); ldata.update(fm.elf_symbol_bytes(fm.ROOT / e['obj']))
            ls, rs = d['left']['symbols'], d['right']['symbols']
            li, ri = l.get('instructions', []), r.get('instructions', [])
            seen = set()
            for k in range(min(len(li), len(ri))):
                x, y = li[k], ri[k]
                if not (x.get('diff_kind') or y.get('diff_kind')): continue
                ix, iy = x.get('instruction', {}), y.get('instruction', {})
                rx, ry = ix.get('relocation'), iy.get('relocation')
                if not rx or not ry: continue
                try:
                    nx = ls[int(rx['target_symbol'])]['name']; ny = rs[int(ry['target_symbol'])]['name']
                except Exception:
                    continue
                bx, by = ldata.get(nx), rdata.get(ny)
                if bx is None or by is None: continue
                ax = int(rx.get('addend', 0) or 0); ay = int(ry.get('addend', 0) or 0)
                vx, vy = bx[ax:], by[ay:]
                n = min(len(vx), len(vy), 8)
                if n == 0 or vx[:n] == vy[:n]: continue
                if fm.const_equivalent(x, y, ldata, rdata, ls, rs): continue
                key = (show(vx), show(vy))
                if key in seen: continue
                seen.add(key)
                print(f'{pct:5.1f} {f} {sym}: target={key[0]} ours={key[1]}', flush=True)
