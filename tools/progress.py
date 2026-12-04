#!/usr/bin/env python3
"""Re-verify every src/Ai2CppWiiFinal/*.cpp with fmatch and record matched functions."""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent

def check(f):
    p = subprocess.run([sys.executable, str(ROOT / 'tools/fmatch.py'), 'check', str(f), '-q'],
                       capture_output=True, text=True, cwd=ROOT)
    res = {}
    if 'COMPILE ERROR' in p.stdout:
        return f, None
    for l in p.stdout.splitlines():
        m = re.match(r'\[(OK|\s*[\d.]+%)\] (\S+)', l)
        if m:
            res[m.group(2)] = 100.0 if m.group(1) == 'OK' else float(m.group(1).strip().rstrip('%'))
    return f, res

def main():
    files = sorted((ROOT / 'src/Ai2CppWiiFinal').glob('*.cpp'))
    packets = json.load(open(ROOT / 'tools/packets_rso.json'))
    total = sum(p['nfn'] for p in packets)
    best = {}
    errors = []
    with ThreadPoolExecutor(int(os.environ.get('PROGRESS_JOBS', '16'))) as ex:
        for f, res in ex.map(check, files):
            if res is None:
                errors.append(f.name); continue
            for k, v in res.items():
                if v > best.get(k, (-1, ''))[0]:
                    best[k] = (v, f.name)
    matched = {k: v[1] for k, v in best.items() if v[0] >= 100.0}
    if os.environ.get('FMATCH_INCLUDE'):
        print(f'(experimental include) matched {len(matched)}'); return
    json.dump({'matched': matched, 'partial': {k: v for k, v in best.items() if v[0] < 100}},
              open(ROOT / 'build/matched_rso.json', 'w'), indent=0)
    bytes_by = {}
    for l in open(ROOT / 'config/RD2E41/Ai2CppWiiFinal/symbols.txt', encoding='utf-8'):
        if 'type:function' in l:
            bytes_by[l.split(' = ')[0]] = int(re.search(r'size:0x([0-9A-Fa-f]+)', l).group(1), 16)
    mb = sum(bytes_by.get(k, 0) for k in matched)
    tb = sum(bytes_by.values())
    print(f'files: {len(files)}  compile errors: {len(errors)} {errors[:10]}')
    print(f'RSO matched functions: {len(matched)} / {len(bytes_by)}  ({100*len(matched)/len(bytes_by):.2f}%)')
    print(f'RSO matched code bytes: {mb} / {tb}  ({100*mb/tb:.2f}%)')
    for p in packets:
        done = sum(1 for n in p['functions'] if n in matched)
        p['done'] = done
    json.dump(packets, open(ROOT / 'build/packet_status.json', 'w'), indent=0)

main()
