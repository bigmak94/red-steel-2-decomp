#!/usr/bin/env python3
"""
Per-function matching harness for the Red Steel 2 (RD2E41) decomp.

Usage:
  python tools/fmatch.py asm SYMBOL            # print target assembly for SYMBOL
  python tools/fmatch.py find TEXT             # list function symbols containing TEXT
  python tools/fmatch.py check SRC.cpp [SYMBOL ...] [--cc VER] [--flags "..."] [-q]
        Compile SRC.cpp and diff every function it defines (or only SYMBOLs)
        against the original. Prints match % and, for mismatches, a diff.
        Exit code 0 only if every checked symbol is a 100% match.

The symbol -> target object index is cached in build/fmatch_index.json and
rebuilt automatically when the asm directory is newer.
"""
import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build" / "RD2E41"
OBJDIFF = ROOT / "build" / "tools" / "objdiff-cli.exe"
COMPILERS = ROOT / "build" / "compilers"
INDEX = ROOT / "build" / "fmatch_index.json"
FLAGS_FILE = ROOT / "tools" / "fmatch_flags.json"

MODULE_DIRS = {
    "main": BUILD,
    "Ai2CppWiiFinal": BUILD / "Ai2CppWiiFinal",
}


def load_flags():
    with open(FLAGS_FILE, encoding="utf-8") as f:
        return json.load(f)


def build_index():
    idx = {}
    for mod, d in MODULE_DIRS.items():
        asm_dir = d / "asm"
        for asm in sorted(asm_dir.glob("*.s")):
            obj = d / "obj" / (asm.stem + ".o")
            with open(asm, encoding="utf-8", errors="replace") as f:
                for line in f:
                    if line.startswith(".fn "):
                        name = line[4:].split(",")[0].strip().strip('"')
                        idx[name] = {"module": mod, "obj": str(obj.relative_to(ROOT)),
                                     "asm": str(asm.relative_to(ROOT))}
    with open(INDEX, "w", encoding="utf-8") as f:
        json.dump(idx, f)
    return idx


def get_index():
    if INDEX.exists():
        newest = max(p.stat().st_mtime for d in MODULE_DIRS.values() for p in (d / "asm").glob("*.s"))
        if INDEX.stat().st_mtime >= newest:
            with open(INDEX, encoding="utf-8") as f:
                return json.load(f)
    return build_index()


def target_asm(sym, idx):
    e = idx.get(sym)
    if not e:
        return None
    out, on = [], False
    with open(ROOT / e["asm"], encoding="utf-8", errors="replace") as f:
        for line in f:
            if line.startswith(".fn ") and line[4:].split(",")[0].strip().strip('"') == sym:
                on = True
            if on:
                out.append(line.rstrip("\n"))
                if line.startswith(".endfn"):
                    break
    return "\n".join(out)


def compile_src(src, cc, flags, out_obj):
    exe = COMPILERS / cc / "mwcceppc.exe"
    cmd = [str(exe)] + flags + ["-c", str(src), "-o", str(out_obj)]
    p = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    msg = (p.stdout + p.stderr).strip()
    return p.returncode == 0 and out_obj.exists(), msg


def objdiff(target, base, sym, tmpdir):
    out = Path(tmpdir) / "diff.json"
    p = subprocess.run([str(OBJDIFF), "diff", "-1", str(target), "-2", str(base), sym,
                        "-o", str(out), "--format", "json"], capture_output=True, text=True)
    if not out.exists():
        return None
    with open(out, encoding="utf-8") as f:
        return json.load(f)


def find_sym(side, sym):
    for s in side.get("symbols", []):
        if s.get("name") == sym:
            return s
    return None


def fmt_ins(i):
    ins = i.get("instruction")
    return ins.get("formatted", "").strip() if ins else ""


def print_diff(l, r, width=48):
    li, ri = l.get("instructions", []), r.get("instructions", [])
    n = max(len(li), len(ri))
    print(f"    {'TARGET (original)':<{width}} | YOURS")
    for k in range(n):
        a = li[k] if k < len(li) else {}
        b = ri[k] if k < len(ri) else {}
        kind = a.get("diff_kind") or b.get("diff_kind") or ""
        mark = {"": " ", "DIFF_REPLACE": "R", "DIFF_DELETE": "-", "DIFF_INSERT": "+",
                "DIFF_OP_MISMATCH": "O", "DIFF_ARG_MISMATCH": "A"}.get(kind, "?")
        print(f"  {mark} {fmt_ins(a):<{width}} | {fmt_ins(b)}")


def defined_functions(obj_path):
    """Return names of defined STT_FUNC symbols in a big-endian ELF32 object."""
    import struct
    d = Path(obj_path).read_bytes()
    shoff, = struct.unpack(">I", d[0x20:0x24])
    shentsize, shnum = struct.unpack(">HH", d[0x2E:0x32])
    secs = [struct.unpack(">10I", d[shoff + i * shentsize: shoff + i * shentsize + 40]) for i in range(shnum)]
    out = []
    for sec in secs:
        if sec[1] != 2:  # SHT_SYMTAB
            continue
        strtab = secs[sec[6]]
        for off in range(sec[4], sec[4] + sec[5], 16):
            name, value, size, info, other, shndx = struct.unpack(">IIIBBH", d[off:off + 16])
            if (info & 0xF) == 2 and shndx != 0 and size:
                end = d.index(bytes(1), strtab[4] + name)
                out.append(d[strtab[4] + name:end].decode("latin-1"))
    return out


def cmd_check(args):
    idx = get_index()
    flagsdb = load_flags()
    src = Path(args.src).resolve()
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / "out.o"
        mod_hint = None
        if args.symbols:
            e = idx.get(args.symbols[0])
            mod_hint = e["module"] if e else None
        mod = args.module or mod_hint or "Ai2CppWiiFinal"
        cc = args.cc or flagsdb[mod]["cc"]
        flags = flagsdb["common"] + flagsdb[mod]["flags"] + ["-i", str(ROOT / "include"), "-i", str(src.parent)]
        if args.flags:
            flags += args.flags.split()
        ok, msg = compile_src(src, cc, flags, obj)
        if not ok:
            print("COMPILE ERROR:\n" + msg)
            return 2
        if msg and not args.quiet:
            print(msg)
        syms = args.symbols
        if not syms:
            syms = defined_functions(obj)
        all_ok = True
        results = []
        for sym in syms:
            e = idx.get(sym)
            if not e:
                print(f"[??] {sym}: not a known target function (check the mangled name)")
                all_ok = False
                continue
            d = objdiff(ROOT / e["obj"], obj, sym, td)
            l = find_sym(d["left"], sym) if d else None
            r = find_sym(d["right"], sym) if d else None
            if not r:
                print(f"[--] {sym}: not found in your object (name/signature mismatch?)")
                all_ok = False
                continue
            pct = l.get("match_percent", 0.0) if l else 0.0
            results.append((sym, pct))
            ok_sym = pct >= 100.0 and l.get("size") == r.get("size")
            all_ok &= ok_sym
            tag = "OK" if ok_sym else f"{pct:5.1f}%"
            print(f"[{tag}] {sym} (target size {int(l.get('size','0'))}, yours {int(r.get('size','0'))})")
            if not ok_sym and not args.quiet:
                print_diff(l, r)
        return 0 if all_ok else 1


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("asm"); a.add_argument("symbol")
    f = sub.add_parser("find"); f.add_argument("text"); f.add_argument("-n", type=int, default=50)
    c = sub.add_parser("check"); c.add_argument("src"); c.add_argument("symbols", nargs="*")
    c.add_argument("--cc"); c.add_argument("--flags"); c.add_argument("--module")
    c.add_argument("-q", "--quiet", action="store_true")
    sub.add_parser("reindex")
    args = ap.parse_args()
    if args.cmd == "reindex":
        print(len(build_index()), "functions indexed"); return 0
    if args.cmd == "asm":
        t = target_asm(args.symbol, get_index())
        print(t if t else f"unknown symbol {args.symbol}")
        return 0 if t else 1
    if args.cmd == "find":
        hits = [s for s in get_index() if args.text in s]
        print("\n".join(hits[: args.n])); print(f"({len(hits)} matches)")
        return 0
    if args.cmd == "check":
        return cmd_check(args)


if __name__ == "__main__":
    sys.exit(main())
