#!/usr/bin/env python3
"""First-draft C for a function with m2c (github.com/matt-kempster/m2c), from our dtk asm.

usage: python tools/m2c_draft.py SYMBOL [SYMBOL ...] [--m2c-args "..."]

m2c lives outside the repo (default ../rs2_refs/m2c beside the repo, override with env M2C_DIR).
The output is a DRAFT: types are guesses (s32/u8/?), struct fields appear as raw offsets, and
register-level temporaries are explicit. Rewrite it in the engine's style (docs/MAIN_DOL_GUIDE.md)
and verify with `python tools/fmatch.py check`. Useful mainly for control flow (loops, switches,
nested ifs) and for not missing statements in long functions.
"""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
M2C = Path(os.environ.get("M2C_DIR", str(Path(__file__).resolve().parent.parent.parent / "rs2_refs" / "m2c"))) / "m2c.py"


def main():
    args = sys.argv[1:]
    extra = []
    if "--m2c-args" in args:
        i = args.index("--m2c-args")
        extra = args[i + 1].split()
        del args[i:i + 2]
    if not args:
        print(__doc__)
        return 2
    if not M2C.exists():
        print(f"m2c not found at {M2C} (set M2C_DIR)")
        return 2
    rc = 0
    for sym in args:
        asm = subprocess.run([sys.executable, str(ROOT / "tools/fmatch.py"), "asm", sym],
                             capture_output=True, text=True, cwd=ROOT).stdout
        if ".fn " not in asm:
            print(f"// {sym}: no asm found")
            rc = 1
            continue
        with tempfile.NamedTemporaryFile("w", suffix=".s", delete=False, encoding="utf-8") as t:
            t.write(asm + "\n")
            path = t.name
        try:
            p = subprocess.run([sys.executable, str(M2C), "--target", "ppc-mwcc-c", *extra,
                                "--function", sym, path], capture_output=True, text=True, cwd=ROOT)
            print(f"// ---- m2c draft: {sym} ----")
            print(p.stdout.rstrip() or p.stderr.rstrip())
        finally:
            os.unlink(path)
    return rc


if __name__ == "__main__":
    sys.exit(main())
