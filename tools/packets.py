#!/usr/bin/env python3
"""Cut the RSO into work packets (contiguous functions, split preferably at class changes)."""
import json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
ROOT = Path(__file__).resolve().parent.parent
from workunits_lib import load_rso_functions, demangle_class

HEADER_PROVIDED = {"__ct__6vectorFfff", "__dt__15SCR2CPP_ContextFv", "__ct__6objectFv",
    "__pl__6vectorCFRC6vector", "__as__6vectorFRC6vector", "__mi__6vectorCFv", "__mi__6vectorCFRC6vector",
    "__apl__6vectorFRC6vector", "__ami__6vectorFRC6vector", "__amu__6vectorFf", "__ne__6vectorFRC6vector",
    "__adv__6vectorFf"} | {
    f"Cast_{k}_LIB__17SCR2CPP_BaseModelFv" for k in ["Quest", "Ingredient", "Message", "CheckPoint", "Damage"]}

def main(max_fns=25, max_bytes=6000):
    fns = [f for f in load_rso_functions() if not f[1].startswith('fn_') and f[1] not in HEADER_PROVIDED]
    packets, cur, cur_bytes, last_cls = [], [], 0, None
    for a, n, s in fns:
        cls = demangle_class(n) or last_cls
        full = len(cur) >= max_fns or cur_bytes + s > max_bytes
        if cur and (full and (cls != last_cls or len(cur) >= max_fns * 2 or cur_bytes > max_bytes * 2)):
            packets.append(cur); cur, cur_bytes = [], 0
        cur.append({'addr': a, 'name': n, 'size': s, 'class': cls}); cur_bytes += s; last_cls = cls
    if cur: packets.append(cur)
    out = []
    for i, p in enumerate(packets):
        classes = []
        for f in p:
            if f['class'] not in classes: classes.append(f['class'])
        out.append({'id': f'P{i:04d}', 'prefix': f'src/Ai2CppWiiFinal/P{i:04d}_',
                    'classes': classes, 'start': hex(p[0]['addr']), 'nfn': len(p),
                    'bytes': sum(f['size'] for f in p), 'functions': [f['name'] for f in p]})
    json.dump(out, open(ROOT / 'tools/packets_rso.json', 'w'), indent=1)
    print(len(out), 'packets;', sum(p['nfn'] for p in out), 'functions')

if __name__ == '__main__':
    main()
