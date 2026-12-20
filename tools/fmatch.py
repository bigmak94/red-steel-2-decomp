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

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hosttools  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT / "build" / "RD2E41"
OBJDIFF = hosttools.native_tool("objdiff-cli")
COMPILERS = hosttools.COMPILERS
INDEX = ROOT / "build" / "fmatch_index.json"
FLAGS_FILE = ROOT / "tools" / "fmatch_flags.json"
SINIT_MAP = ROOT / "tools" / "sinit_map.json"
LABEL = re.compile(r'lbl_1_(bss|data|rodata)_([0-9A-F]+)$')
ADDR_LABEL = re.compile(r'lbl_[0-9A-Fa-f]{8}$')


def rename_sinit(obj, src_name):
    """The static initializer of a translation unit is named after the source file
    (`__sinit_\\FILE_cpp`); the target calls it fn_1_XXXX. tools/sinit_map.json maps a source file to
    the target function, and the symbol is renamed in the compiled object so it is diffed like any
    other function."""
    if not SINIT_MAP.exists():
        return
    with open(SINIT_MAP, encoding="utf-8") as f:
        target = json.load(f).get(src_name)
    if not target:
        return
    d = bytearray(Path(obj).read_bytes())
    i = d.find(b"__sinit_")
    if i < 0:
        return
    e = d.index(b"\0", i)
    new = target.encode("latin-1")
    if len(new) > e - i:
        # Longer name (main.dol: the target keeps the ORIGINAL file's `__sinit_\\Name_cpp`): append a copy of
        # the string table with the new name at the end of the object and point the symbol at it.
        import struct
        shoff, = struct.unpack_from(">I", d, 0x20)
        shentsize, shnum = struct.unpack_from(">HH", d, 0x2E)
        secs = [struct.unpack_from(">10I", d, shoff + k * shentsize) for k in range(shnum)]
        for s in secs:
            if s[1] != 2:
                continue
            stoff, stsize = secs[s[6]][4], secs[s[6]][5]
            for off in range(s[4], s[4] + s[5], 16):
                name, = struct.unpack_from(">I", d, off)
                if d[stoff + name:stoff + name + 8] != b"__sinit_":
                    continue
                tab = bytes(d[stoff:stoff + stsize]) + new + b"\0"
                d += bytes((-len(d)) % 4)
                struct.pack_into(">II", d, shoff + s[6] * shentsize + 16, len(d), len(tab))
                struct.pack_into(">I", d, off, stsize)
                d += tab
                Path(obj).write_bytes(bytes(d))
                return
        return
    d[i:e] = new + bytes(e - i - len(new))
    Path(obj).write_bytes(bytes(d))

MODULE_DIRS = {
    "main": BUILD,
    "Ai2CppWiiFinal": BUILD / "Ai2CppWiiFinal",
}

# Source directories (first path component under src/) whose files belong to main.dol. Used to pick the
# compiler flags when `check` is given no symbol and no --module (RSO files keep the old default).
MAIN_SRC_DIRS = ("LyN", "sdk", "Magma")


def profile_for_path(src, flagsdb):
    """Flag profile for a main.dol source outside the engine: src/sdk/<lib>/... uses "sdk_<lib>" (or "sdk"),
    src/Magma/... uses "magma", when that key exists in fmatch_flags.json. None = use the module's flags."""
    try:
        parts = Path(src).resolve().relative_to(ROOT / "src").parts
    except ValueError:
        return None
    cands = []
    if len(parts) > 2 and parts[0] == "sdk":
        cands += ["sdk_" + parts[1], "sdk"]
    elif parts and parts[0] == "Magma":
        cands.append("magma")
    return next((c for c in cands if c in flagsdb), None)


def module_for_path(src):
    try:
        parts = Path(src).resolve().relative_to(ROOT / "src").parts
    except ValueError:
        return None
    return "main" if parts and parts[0] in MAIN_SRC_DIRS else None


def asm_files(d):
    """The module's asm files. With TU splits dtk writes asm/<lib>/<unit>.s (+ asm/auto_*.s for
    anything not covered by a split); without splits only asm/auto_*.s. Top-level files left over
    from an older split (stale auto_*.s) are ignored."""
    asm_dir = d / "asm"
    sub = sorted(p for p in asm_dir.rglob("*.s") if p.parent != asm_dir)
    top = sorted(asm_dir.glob("*.s"))
    if not sub:
        return top
    oldest = min(p.stat().st_mtime for p in sub) - 60
    return sub + [p for p in top if p.stat().st_mtime >= oldest]


def obj_for_asm(d, asm):
    return (d / "obj" / asm.relative_to(d / "asm")).with_suffix(".o")


def obj_files(d):
    return [obj_for_asm(d, a) for a in asm_files(d) if obj_for_asm(d, a).exists()]


def load_flags():
    with open(FLAGS_FILE, encoding="utf-8") as f:
        return json.load(f)


def fn_name(line):
    """Name of a `.fn NAME, scope` line; quoted names may contain commas (template arguments)."""
    rest = line[4:].strip()
    if rest.startswith('"'):
        return rest[1:rest.index('"', 1)]
    return rest.rsplit(",", 1)[0].strip()


def build_index():
    idx = {}
    for mod, d in MODULE_DIRS.items():
        for asm in asm_files(d):
            obj = obj_for_asm(d, asm)
            with open(asm, encoding="utf-8", errors="replace") as f:
                for line in f:
                    if line.startswith(".fn "):
                        name = fn_name(line)
                        idx[name] = {"module": mod, "obj": str(obj.relative_to(ROOT)),
                                     "asm": str(asm.relative_to(ROOT))}
    with open(INDEX, "w", encoding="utf-8") as f:
        json.dump(idx, f)
    return idx


def get_index():
    if INDEX.exists():
        newest = max(p.stat().st_mtime for d in MODULE_DIRS.values() for p in asm_files(d))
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
            if line.startswith(".fn ") and fn_name(line) == sym:
                on = True
            if on:
                out.append(line.rstrip("\n"))
                if line.startswith(".endfn"):
                    break
    return "\n".join(out)


def dump_raw(label, length=0x200):
    """Raw bytes from the label onwards (dtk sometimes splits strings into float objects)."""
    for mod, d in MODULE_DIRS.items():
        for o in obj_files(d):
            syms = elf_symbol_bytes(o)
            if label in syms:
                import struct
                data = Path(o).read_bytes()
                b = syms[label]
                # extend with the following bytes of the same section
                shoff, = struct.unpack(">I", data[0x20:0x24])
                tail = b
                # find section containing the symbol data
                pos = data.find(b) if b else -1
                if pos >= 0:
                    tail = data[pos:pos + length]
                print("-- raw bytes from %s (may continue past the label; strings end at 00):" % label)
                for k in range(0, len(tail), 16):
                    chunk = tail[k:k + 16]
                    hexs = " ".join("%02x" % c for c in chunk)
                    asc = "".join(chr(c) if 32 <= c < 127 else "." for c in chunk)
                    print("  +0x%03x  %-47s  %s" % (k, hexs, asc))
                return


def cmd_data(label):
    """Print the original contents of a data/rodata label (e.g. a string literal)."""
    for d in MODULE_DIRS.values():
        for asm in asm_files(d):
            txt = asm.read_text(encoding="utf-8", errors="replace")
            for key in (f'.obj {label},', f'.obj "{label}",'):
                i = txt.find(key)
                if i >= 0:
                    print(txt[i:txt.find(".endobj", i)].strip())
                    dump_raw(label)
                    return 0
    print(f"no data label {label} found")
    return 1


def cmd_vtable(cls):
    """Print the original vtable of a class (virtual function order) and the demangled entries."""
    sym = f"__vt__{len(cls)}{cls}"
    for d in MODULE_DIRS.values():
        for asm in asm_files(d):
            txt = asm.read_text(encoding="utf-8", errors="replace")
            i = txt.find(f".obj {sym},")
            if i < 0:
                continue
            j = txt.find(".endobj", i)
            print(txt[i:j].strip())
            print("(slots: 2 header words, then virtual functions in declaration order; after a 0,0 pair"
                  " come the vtables for each virtual-base interface, thunks are compiler-generated)")
            return 0
    print(f"no vtable {sym} found")
    return 1


def compile_src(src, cc, flags, out_obj):
    cmd = hosttools.mwcc(cc) + flags + ["-c", str(src), "-o", str(out_obj)]
    p = subprocess.run(cmd, capture_output=True, text=True, errors="replace", cwd=ROOT)
    msg = (p.stdout + p.stderr).strip()
    return p.returncode == 0 and out_obj.exists(), msg


def objdiff(target, base, sym, tmpdir):
    out = Path(tmpdir) / "diff.json"
    p = subprocess.run([str(OBJDIFF), "diff", "-1", str(target), "-2", str(base), sym,
                        "-o", str(out), "--format", "json"], capture_output=True, text=True, errors="replace")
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


# Target-side "rest of section" bytes per data symbol: dtk sizes address labels (lbl_1_rodata_X) to the next
# label, but a pooled reference can point past that size (label + addend); const_equivalent falls back here.
_LREST = {}


def elf_symbol_bytes(obj_path, rest=None):
    """Map symbol name -> bytes of its data (for data symbols with a size), plus index list.
    If `rest` is a dict, also store name -> bytes from the symbol to the end of its section."""
    import struct
    d = Path(obj_path).read_bytes()
    shoff, = struct.unpack(">I", d[0x20:0x24])
    shentsize, shnum = struct.unpack(">HH", d[0x2E:0x32])
    secs = [struct.unpack(">10I", d[shoff + i * shentsize: shoff + i * shentsize + 40]) for i in range(shnum)]
    out = {}
    for sec in secs:
        if sec[1] != 2:
            continue
        strtab = secs[sec[6]]
        for off in range(sec[4], sec[4] + sec[5], 16):
            name, value, size, info, other, shndx = struct.unpack(">IIIBBH", d[off:off + 16])
            if shndx == 0 or shndx >= 0xff00 or shndx >= len(secs):
                continue
            end = d.index(bytes(1), strtab[4] + name)
            nm = d[strtab[4] + name:end].decode("latin-1")
            tsec = secs[shndx]
            if tsec[1] == 8 or not nm:  # NOBITS
                continue
            if not size:  # e.g. string literals: take the rest of the section
                size = max(0, tsec[5] - value)
            out[nm] = d[tsec[4] + value: tsec[4] + value + size]
            if rest is not None:
                rest[nm] = d[tsec[4] + value: tsec[4] + tsec[5]]
    return out


_MODULE_DATA = {}


def module_data(mod):
    """Bytes of every data symbol defined in the module's non-code split objects."""
    if mod not in _MODULE_DATA:
        m = {}
        for o in obj_files(MODULE_DIRS[mod]):
            m.update(elf_symbol_bytes(o, _LREST))
        _MODULE_DATA[mod] = m
    return _MODULE_DATA[mod]


_ROBJ = [None, None]  # path of our compiled object, lazily parsed {section index: sorted [(value, name)]} + {name: (shndx, value, sectype)}


def _our_symtab():
    if _ROBJ[1] is None and _ROBJ[0]:
        import struct
        d = Path(_ROBJ[0]).read_bytes()
        shoff, = struct.unpack(">I", d[0x20:0x24])
        shentsize, shnum = struct.unpack(">HH", d[0x2E:0x32])
        secs = [struct.unpack(">10I", d[shoff + i * shentsize: shoff + i * shentsize + 40]) for i in range(shnum)]
        by_sec, by_name = {}, {}
        for sec in secs:
            if sec[1] != 2:
                continue
            strtab = secs[sec[6]]
            for off in range(sec[4], sec[4] + sec[5], 16):
                name, value, size, info, other, shndx = struct.unpack(">IIIBBH", d[off:off + 16])
                if shndx == 0 or shndx >= len(secs):
                    continue
                end = d.index(bytes(1), strtab[4] + name)
                nm = d[strtab[4] + name:end].decode("latin-1")
                if nm:
                    by_sec.setdefault(shndx, []).append((value, nm))
                    by_name.setdefault(nm, (shndx, value, secs[shndx][1]))
        for v in by_sec.values():
            v.sort()
        _ROBJ[1] = (by_sec, by_name)
    return _ROBJ[1]


def pooled_bss_address(rn, ra):
    """Our side references uninitialised data through a pool/section symbol + addend (`#pragma pool_data on`).
    If the object it lands in is a static named by its address (lbl_XXXXXXXX), return that final address."""
    st = _our_symtab()
    if not st or rn not in st[1]:
        return None
    shndx, value, sectype = st[1][rn]
    if sectype != 8:  # NOBITS only: initialised data is compared by content elsewhere
        return None
    off = value + ra
    best = None
    for v, nm in st[0].get(shndx, []):
        if ADDR_LABEL.match(nm) and v <= off and (best is None or v >= best[0]):
            best = (v, int(nm[4:], 16))
    return None if best is None else best[1] + (off - best[0])


def const_equivalent(l, r, ldata, rdata, lsyms, rsyms):
    """True if two instructions differ only by relocation target symbols whose data is identical."""
    li, ri = l.get("instruction"), r.get("instruction")
    if not li or not ri:
        return False
    lr, rr = li.get("relocation"), ri.get("relocation")
    if (lr or rr) and all(x is None or x.get("type_name") == "R_PPC_NONE" for x in (lr, rr)) and \
            li.get("parts") == ri.get("parts"):
        # Identical instruction; only one side carries objdiff's pooled-reference annotation
        # (R_PPC_NONE: base register + offset resolved to a symbol). Happens when the pooled object
        # belongs to another unit in the per-TU split, so objdiff cannot resolve it on that side.
        return True
    if not lr or not rr or lr.get("type") != rr.get("type"):
        return False
    if [p for p in li["parts"] if "arg" not in p or not p["arg"].get("reloc")] !=        [p for p in ri["parts"] if "arg" not in p or not p["arg"].get("reloc")]:
        return False
    try:
        ln = lsyms[int(lr["target_symbol"])]["name"]
        rn = rsyms[int(rr["target_symbol"])]["name"]
    except (KeyError, IndexError, ValueError):
        return False
    fm = re.match(r"@([FD])_([0-9a-f]{8}|[0-9a-f]{16})$", ln)
    if fm and not int(lr.get("addend", 0) or 0):
        # merge_float_consts names a constant by its value (little-endian hex): compare with our bytes.
        want = bytes.fromhex(fm.group(2))[::-1]
        rb = rdata.get(rn)
        ra = int(rr.get("addend", 0) or 0)
        if rb is not None and rb[ra:ra + len(want)] == want:
            return True
    if ln == rn and int(lr.get("addend", 0) or 0) == int(rr.get("addend", 0) or 0) and LABEL.match(ln):
        # Same address-named label and same offset: the same final address by construction.
        return True
    lm, rm = LABEL.match(ln), LABEL.match(rn)
    if ADDR_LABEL.match(ln) and ln != rn:
        # main.dol: the target names data by address (lbl_XXXXXXXX). Ours may name a neighbouring label of the same
        # block (objdiff's pooled-reference annotation), or go through a pooled .bss base (`#pragma pool_data on`)
        # + addend that lands in a static named by its address: equal when both give the same final address.
        ra = int(rr.get("addend", 0) or 0)
        ours = int(rn[4:], 16) + ra if ADDR_LABEL.match(rn) else pooled_bss_address(rn, ra)
        if ours is not None and int(ln[4:], 16) + int(lr.get("addend", 0) or 0) == ours:
            return True
    if lm and rm:
        # Both sides are address-named labels (ours may be a neighbouring label of the same block, or
        # a pooled reference resolved by objdiff): same section and same final address.
        same = lm.group(1) == rm.group(1) and \
            int(lm.group(2), 16) + int(lr.get("addend", 0) or 0) == int(rm.group(2), 16) + int(rr.get("addend", 0) or 0)
        if not same or lm.group(1) == "bss":
            return same
        # initialised data: the contents are compared below as well
    lb, rb = ldata.get(ln), rdata.get(rn)
    if lb is None and rb is None and ln.startswith("lbl_1_bss_"):
        # Both sides point at uninitialized data (no bytes to compare). Accept: the symbol
        # identity is verified when the full module is relinked and byte-compared.
        return int(lr.get("addend", 0) or 0) == int(rr.get("addend", 0) or 0)
    if lb is None or rb is None:
        return False
    la, ra = int(lr.get("addend", 0) or 0), int(rr.get("addend", 0) or 0)
    if la >= len(lb) and ln in _LREST:
        # Reference past the dtk label size (pooled base + offset): compare the referenced object only,
        # a NUL-terminated string if it looks like one, else at most 8 bytes.
        tail = _LREST[ln][la:]
        nul = tail.find(bytes(1), 0, 512)
        if nul > 0 and all(32 <= c < 127 or c in (9, 10, 13) or c >= 0xa0 for c in tail[:nul]):
            lb = tail[:nul + 1]
        else:
            lb = tail[:8]
        rb = rb[ra:]
        n = min(len(lb), len(rb))
        return n == len(lb) and lb == rb[:n] if nul > 0 and len(lb) == nul + 1 else (n >= 1 and lb[:n] == rb[:n])
    lb, rb = lb[la:], rb[ra:]
    if not lb:
        return False
    # The target symbol is one object (float, double, string...): our side must hold the same
    # bytes at the referenced offset (our compiler may pool several literals in one symbol).
    n = min(len(lb), len(rb))
    return n >= 1 and lb[:n] == rb[:n]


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
        mod = args.module or mod_hint or module_for_path(src) or "Ai2CppWiiFinal"
        prof = flagsdb[(not args.module and profile_for_path(src, flagsdb)) or mod]
        cc = args.cc or prof["cc"]
        inc = [str(ROOT / i) for i in prof.get("include", [])] or [os.environ.get("FMATCH_INCLUDE", str(ROOT / "include"))]
        flags = prof.get("common", flagsdb["common"]) + prof["flags"] + [x for i in inc for x in ("-i", i)] + ["-i", str(src.parent)]
        if args.flags:
            flags += args.flags.split()
        if os.environ.get("FMATCH_EXTRA_FLAGS"):
            ef = os.environ["FMATCH_EXTRA_FLAGS"]
            flags += json.loads(ef) if ef.startswith("[") else ef.split()
        ok, msg = compile_src(src, cc, flags, obj)
        if not ok:
            print("COMPILE ERROR:\n" + msg)
            return 2
        if msg and not args.quiet:
            print(msg)
        rename_sinit(obj, src.name)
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
            if l and pct < 100.0 and l.get("size") == r.get("size"):
                ldata = dict(module_data(e["module"])); ldata.update(elf_symbol_bytes(ROOT / e["obj"], _LREST))
                rdata = elf_symbol_bytes(obj)
                if _ROBJ[0] != str(obj):
                    _ROBJ[0], _ROBJ[1] = str(obj), None
                li, ri = l.get("instructions", []), r.get("instructions", [])
                bad = [k for k in range(max(len(li), len(ri)))
                       if (li[k] if k < len(li) else {}).get("diff_kind") or (ri[k] if k < len(ri) else {}).get("diff_kind")]
                if bad and len(li) == len(ri) and all(
                        const_equivalent(li[k], ri[k], ldata, rdata, d["left"]["symbols"], d["right"]["symbols"]) for k in bad):
                    pct = 100.0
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
    v = sub.add_parser("vtable"); v.add_argument("cls")
    dd = sub.add_parser("data"); dd.add_argument("label")
    args = ap.parse_args()
    if args.cmd == "data":
        return cmd_data(args.label)
    if args.cmd == "vtable":
        return cmd_vtable(args.cls)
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
