#!/usr/bin/env python3
"""Compile every src/Ai2CppWiiFinal/*.cpp with the RSO flags into build/relink/obj (input of
gen_splits.py, which needs to know what each file defines, including files not in splits.txt yet).

  python tools/relink/compile_all.py [--jobs 4]
"""
import argparse
import json
import subprocess
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
# same code flags as tools/fmatch_flags.json + the layout flags of configure.py (cflags_rso)
EXTRA = ["-func_align", "4", "-pragma", "merge_float_consts on", "-pragma", "readonly_strings on"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--out", default="build/relink/obj")
    args = ap.parse_args()
    fl = json.load(open(ROOT / "tools/fmatch_flags.json"))
    flags = fl["common"] + fl["Ai2CppWiiFinal"]["flags"] + EXTRA + ["-i", "include", "-i", "src/Ai2CppWiiFinal"]
    cc = ROOT / "build/compilers" / fl["Ai2CppWiiFinal"]["cc"] / "mwcceppc.exe"
    out = ROOT / args.out
    out.mkdir(parents=True, exist_ok=True)
    srcs = sorted((ROOT / "src/Ai2CppWiiFinal").glob("*.cpp"))

    def one(s):
        p = subprocess.run([str(cc)] + flags + ["-c", str(s.relative_to(ROOT)), "-o", str(out / (s.stem + ".o"))],
                           capture_output=True, text=True, cwd=ROOT)
        return s.name, p.returncode, (p.stdout + p.stderr)[-400:]

    fails = 0
    with ThreadPoolExecutor(args.jobs) as ex:
        for n, rc, msg in ex.map(one, srcs):
            if rc:
                fails += 1
                print("FAIL", n, msg)
    print(f"{len(srcs)} compiled, {fails} failed")


if __name__ == "__main__":
    main()
