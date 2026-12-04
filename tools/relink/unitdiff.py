#!/usr/bin/env python3
"""
Side-by-side layout of one unit in the original vs the relinked module: functions (.text) and
data objects (.ctors/.rodata/.data/.bss) with their unit-relative offsets and sizes.
Use it to fix function order (T7), data order (R3), vtables (D2-D5), extra/missing symbols.

  python tools/relink/unitdiff.py P0083_RS2_MultiTrigger.cpp [--sections .text,.bss]

Needs a --non-matching --map build and build/relink/orig.plf (see docs/RELINK.md).
"""
import argparse
import itertools
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import compare as C  # noqa: E402
from elf import Elf  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("unit", help="file name, e.g. P0083_RS2_MultiTrigger.cpp")
    ap.add_argument("--sections", default=".text,.ctors,.rodata,.data,.bss")
    ap.add_argument("--orig", default="build/relink/orig.plf")
    ap.add_argument("--plf", default="build/RD2E41/Ai2CppWiiFinal/Ai2CppWiiFinal.plf")
    ap.add_argument("--map", default="build/RD2E41/Ai2CppWiiFinal/Ai2CppWiiFinal.plf.MAP")
    ap.add_argument("--splits", default="config/RD2E41/Ai2CppWiiFinal/splits.txt")
    args = ap.parse_args()

    units = C.load_splits(args.splits)
    u = next((x for x in units if x["name"].endswith("/" + Path(args.unit).name)), None)
    if not u:
        sys.exit(f"unit {args.unit} not in splits")
    mp = C.load_map(args.map)
    obj = Path(u["name"]).stem + ".o"
    O, N = Elf(args.orig), Elf(args.plf)

    def syms(e, sec, a, b):
        out = []
        for y in e.symbols:
            if y.secname == sec and y.type in (1, 2) and y.name and a <= y.value < b:
                out.append((y.value - a, y.size, y.name))
        return sorted(set(out))

    for sec in args.sections.split(","):
        oa, ob = u["ranges"].get(sec, (0, 0))
        na, nn = mp.get(sec, {}).get(obj, (0, 0))
        o, n = syms(O, sec, oa, ob), syms(N, sec, na, na + nn)
        if not o and not n:
            continue
        print(f"== {sec}  original {ob - oa:#x} bytes | ours {nn:#x} bytes")
        on = {x[2] for x in o}
        nm = {x[2] for x in n}
        for a, b in itertools.zip_longest(o, n):
            left = f"{a[0]:#7x} {a[1]:#6x} {a[2]}" if a else ""
            right = f"{b[0]:#7x} {b[1]:#6x} {b[2]}" if b else ""
            flag = " " if (a and b and a[2] == b[2] and a[0] == b[0]) else ("*" if (a and a[2] in nm) or (b and b[2] in on) else "!")
            print(f"{flag} {left[:70]:<70} | {right[:70]}")
    print("legend: ' ' same name+offset, '*' present on both sides but elsewhere, '!' only on one side")


if __name__ == "__main__":
    main()
