#!/usr/bin/env python3
"""
Reorder the Cast_*_LIB overrides of SCR2CPP model classes to the order the original
emits them: Quest, Ingredient, Message, CheckPoint, Damage (the REVERSE of the vtable order).

Only blocks of consecutive lines that each define (with a body) one Cast_*_LIB function of
the same class are touched; pure declarations (`...();`) are left alone, so vtable layouts
cannot change (all five are overrides of SCR2CPP_BaseModel slots).

  python tools/relink/fix_cast_order.py src/Ai2CppWiiFinal/P0004_RS2_SlowMotionBullet.cpp [...]
  python tools/relink/fix_cast_order.py --check FILE...   # only report

Never run it on include/ai2cpp/scr2cpp.h (SCR2CPP_BaseModel introduces the slots there).
"""
import re
import sys

ORDER = ["Quest", "Ingredient", "Message", "CheckPoint", "Damage"]
LINE = re.compile(r"^\s*(?:virtual\s+)?\w+_LIB\s*\*\s*(?:(\w+)::)?Cast_(Quest|Ingredient|Message|CheckPoint|Damage)_LIB\s*\(\s*\)\s*\{.*\}\s*$")


def fix(text):
    lines = text.splitlines(keepends=True)
    out, i, changed = [], 0, 0
    while i < len(lines):
        m = LINE.match(lines[i])
        if not m:
            out.append(lines[i])
            i += 1
            continue
        j = i
        block = []
        while j < len(lines):
            mm = LINE.match(lines[j])
            if not mm or mm.group(1) != m.group(1):
                break
            block.append((mm.group(2), lines[j]))
            j += 1
        if len(block) > 1:
            new = sorted(block, key=lambda x: ORDER.index(x[0]))
            if [b[1] for b in new] != [b[1] for b in block]:
                changed += 1
            out.extend(b[1] for b in new)
        else:
            out.extend(b[1] for b in block)
        i = j
    return "".join(out), changed


def main():
    args = sys.argv[1:]
    check = "--check" in args
    import glob, os
    files = []
    for a in args:
        if a == "--check":
            continue
        files += sorted(glob.glob(os.path.join(a, "*.cpp"))) if os.path.isdir(a) else [a]
    for f in files:
        if f.replace("\\", "/").endswith("ai2cpp/scr2cpp.h"):
            print(f"skip {f}")
            continue
        raw = open(f, "rb").read()
        text = raw.decode("latin-1")
        new, n = fix(text)
        if n:
            print(f"{f}: {n} block(s) {'would be ' if check else ''}reordered")
            if not check:
                open(f, "wb").write(new.encode("latin-1"))


if __name__ == "__main__":
    main()
