#!/usr/bin/env python3
"""Compare matched functions over all src files with and without extra compiler flags.

usage: python tools/flagprobe.py '["-pragma","opt_propagation off"]' [more flag sets...]
Prints, per flag set: functions gained / lost relative to the baseline (build/matched_rso.json).
"""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent


def check(args):
    f, extra = args
    env = dict(os.environ)
    if extra:
        env["FMATCH_EXTRA_FLAGS"] = extra
    p = subprocess.run([sys.executable, str(ROOT / "tools/fmatch.py"), "check", str(f), "-q"],
                       capture_output=True, text=True, cwd=ROOT, env=env)
    res = {}
    for l in p.stdout.splitlines():
        m = re.match(r"\[(OK|\s*[\d.]+%)\] (\S+)", l)
        if m:
            res[m.group(2)] = 100.0 if m.group(1) == "OK" else float(m.group(1).strip().rstrip("%"))
    return res


def run(extra, files):
    best = {}
    with ThreadPoolExecutor(16) as ex:
        for res in ex.map(check, [(f, extra) for f in files]):
            for k, v in res.items():
                best[k] = max(v, best.get(k, -1))
    return {k for k, v in best.items() if v >= 100.0}


def main():
    files = sorted((ROOT / "src/Ai2CppWiiFinal").glob("*.cpp"))
    if os.environ.get("PROBE_FILES"):
        files = [f for f in files if re.search(os.environ["PROBE_FILES"], f.name)]
    base = run("", files)
    print("baseline matched", len(base), flush=True)
    for extra in sys.argv[1:]:
        got = run(extra, files)
        gained, lost = sorted(got - base), sorted(base - got)
        print("==", extra)
        print("gained", len(gained), gained[:10])
        print("lost", len(lost), lost[:10], flush=True)


main()
