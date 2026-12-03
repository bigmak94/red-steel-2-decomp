#!/usr/bin/env python3
"""Print the task description for a packet: python tools/packet_prompt.py P0001"""
import json, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
pid = sys.argv[1]
p = next(x for x in json.load(open(ROOT / 'tools/packets_rso.json')) if x['id'] == pid)
sizes = {}
for l in open(ROOT / 'config/RD2E41/Ai2CppWiiFinal/symbols.txt', encoding='utf-8'):
    if 'type:function' in l:
        import re
        sizes[l.split(' = ')[0]] = int(re.search(r'size:0x([0-9A-Fa-f]+)', l).group(1), 16)
print(f"Packet {pid}: {len([n for n in p['functions'] if not n.startswith('@')])} functions, {p['bytes']} bytes of code. Classes: {', '.join(p['classes'])}")
print(f"File prefix: {p['prefix']}<ClassName>.cpp")
print("Functions (address order, size in bytes):")
HELPERS = {'__ml__FRC6vectorf', '__dv__FRC6vectorf', '__ml__FfRC6vector'}
fns = [n for n in p['functions'] if not n.startswith('@') and n not in HELPERS]
for n in fns:
    print(f"  {n}  ({sizes.get(n, '?')})")
