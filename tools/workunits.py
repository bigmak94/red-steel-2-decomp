#!/usr/bin/env python3
"""Group RSO functions into work units by owning class (consecutive runs in address order)."""
import json, re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent

def demangle_class(name):
    # Itanium-ish CW mangling: <func>__<len><Class>F... ; ctor/dtor/vt use __ct__/__dt__
    m = re.match(r'^(?:__ct|__dt|__vt|__RTTI)?__?(?:.*?)__(\d+)([A-Za-z_][A-Za-z0-9_]*)', name)
    m = re.search(r'__(\d+)([A-Za-z_]\w*)', name)
    if not m:
        return None
    n = int(m.group(1)); rest = m.group(2)
    if len(rest) < n:
        return None
    return rest[:n]

def load_rso_functions():
    out = []
    for l in open(ROOT / 'config/RD2E41/Ai2CppWiiFinal/symbols.txt', encoding='utf-8'):
        if 'type:function' not in l: continue
        name = l.split(' = ')[0]
        addr = int(re.search(r'\.text:0x([0-9A-Fa-f]+)', l).group(1), 16)
        size = int(re.search(r'size:0x([0-9A-Fa-f]+)', l).group(1), 16)
        out.append((addr, name, size))
    out.sort()
    # dedupe identical lines
    res, seen = [], set()
    for a, n, s in out:
        if (a, n) in seen: continue
        seen.add((a, n)); res.append((a, n, s))
    return res

def main():
    fns = load_rso_functions()
    units, cur, cur_cls = [], [], None
    for a, n, s in fns:
        cls = demangle_class(n) if not n.startswith('fn_') else cur_cls
        if cls is None: cls = cur_cls
        if cur and cls != cur_cls and not n.startswith('fn_'):
            units.append((cur_cls, cur)); cur = []
        cur.append({'addr': a, 'name': n, 'size': s}); cur_cls = cls
        if n.startswith('fn_'):  # static initializer ends a TU
            units.append((cur_cls, cur)); cur = []; cur_cls = None
    if cur: units.append((cur_cls, cur))
    out = []
    for i, (cls, f) in enumerate(units):
        out.append({'id': f'U{i:04d}', 'class': cls, 'start': f[0]['addr'], 'nfn': len(f),
                    'bytes': sum(x['size'] for x in f), 'functions': f})
    json.dump(out, open(ROOT / 'build/workunits_rso.json', 'w'), indent=0)
    print(len(out), 'units')
    import collections
    print('fn per unit buckets', sorted(collections.Counter(min(u['nfn'], 50)//5*5 for u in out).items()))
    for u in out[:15]: print(u['id'], hex(u['start']), u['class'], u['nfn'], u['bytes'])

main()
