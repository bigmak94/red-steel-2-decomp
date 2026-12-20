#!/usr/bin/env python3
"""Apply library (SDK, MSL, runtime, libjpeg) names to config/RD2E41/symbols.txt.

  python tools/sdk_names.py functions            # report what would change
  python tools/sdk_names.py functions --apply    # rename in symbols.txt and in every source that uses the old name
  python tools/sdk_names.py data                 # learn data names from matching library functions (needs the build)
  python tools/sdk_names.py data --apply

`functions` reads src/sdk/validated_names.tsv: functions that are still `fn_XXXXXXXX` in symbols.txt but are
reproduced byte for byte by a function of src/sdk (docs/MAIN_DOL_SDK_IMPORT.md, 7.1). A row is applied only if

  * the address still carries the `fn_` name the table expects,
  * the address lies inside the address range of the library the source file belongs to
    (docs/MAIN_DOL_LIBS_MAP.md, 3.2). Tiny stubs match by content anywhere: the engine has its own copies of
    `DEBUGPrint`-style empty functions, and those are not library code,
  * the new name is not used by another function. File-local statics that share a name (`emit_byte`,
    `start_pass`, `OnShutdown`, `parse_format` ...) are left alone: main.dol has no translation-unit splits
    yet, so two functions of one name cannot be told apart by the checker.

`data` compiles every src/sdk file and looks at functions whose code is identical to the original except for
the names of the data they reference. Where the original side is an address label (`lbl_8054E3C8`) and the
source side a real name, the pair is a rename candidate. A candidate is applied only if every reference to
that address agrees on the name.

After `--apply`, run `ninja` (the split objects and the assembly carry the names) and delete
build/fmatch_index.json.
"""
import argparse
import re
import sys
import tempfile
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYMBOLS = ROOT / "config" / "RD2E41" / "symbols.txt"
TABLE = ROOT / "src" / "sdk" / "validated_names.tsv"
SOURCE_DIRS = ("src", "include")
SOURCE_EXT = (".c", ".cpp", ".cp", ".h", ".hpp", ".inc")

# Address range of each library in main.dol (docs/MAIN_DOL_LIBS_MAP.md 3.1 and 3.2), keyed by the folder
# name under src/sdk with its compiler-variant suffix removed.
LIB_RANGES = {
    "jpeg": [(0x80041C2C, 0x8006558C)],
    "runtime": [(0x802A57E4, 0x802A8504)],
    "msl": [(0x802A8504, 0x802B8460)],
    "trk": [(0x802B8460, 0x802BD5C4)],
    "ndev": [(0x802BD5C4, 0x802BE094)],
    "nand": [(0x802BE0A0, 0x802C1124)],
    "os": [(0x802C1130, 0x802CF20C)],
    "nwc24": [(0x802CDFF0, 0x802CE100), (0x80332910, 0x80332950)],
    "pad": [(0x802CF210, 0x802CF26C)],
    "rso": [(0x802CF26C, 0x802D07E0)],
    "sc": [(0x802D07E0, 0x802D2A44)],
    "si": [(0x802D2A50, 0x802D3B78)],
    "tpl": [(0x802D3B80, 0x802D3DA0)],
    "usb": [(0x802D3DA0, 0x802D52EC)],
    "vi": [(0x802D52F0, 0x802D9D9C)],
    "wenc": [(0x802D9D9C, 0x802DA074)],
    "wpad": [(0x802DA080, 0x802EB1AC)],
    "wud": [(0x802EB1B0, 0x802F1BF0)],
    "ai": [(0x802F1BF0, 0x802F21BC)],
    "arc": [(0x802F21C0, 0x802F2B98)],
    "ax": [(0x802F2BA0, 0x802F6600)],
    "axfx": [(0x802F6600, 0x802FB384)],
    "base": [(0x802FB390, 0x802FB5B0)],
    "bte": [(0x802FB5B0, 0x80328D74)],
    "cx": [(0x80328D80, 0x80328F0C)],
    "db": [(0x80328F10, 0x80329010)],
    "dsp": [(0x80329010, 0x80329B98)],
    "dvd": [(0x80329BA0, 0x80332908)],
    "enc": [(0x80332950, 0x80335828)],
    "esp": [(0x80335830, 0x80335E50)],
    "euart": [(0x80335E50, 0x803361D0)],
    "exi": [(0x803361D0, 0x80337F98)],
    "fs": [(0x80337FA0, 0x80339480)],
    "gx": [(0x80339480, 0x80341650)],
    "hbm": [(0x80341650, 0x803649A8)],
    "ipc": [(0x803649B0, 0x80366B9C)],
    "kpad": [(0x80366BA0, 0x8036EF68)],
    "mem": [(0x8036EF70, 0x8036FB00)],
    "mtx": [(0x80373460, 0x80373B74)],
}
# src/sdk/<folder> -> library, where stripping the variant suffix is not enough.
FOLDER_LIB = {"wud_xb": "wud", "gx_bump": "gx", "os_utf": "os", "enc_jp": "enc", "bte_wii": "bte",
              "runtime_eh": "runtime", "runtime_rtti": "runtime", "trk_pool": "trk", "trk_nopool": "trk"}
ALL_LIBS = (0x80041C2C, 0x8006558C), (0x802A57E4, 0x80373B80)

SYM_LINE = re.compile(r"^(\S+) = (\.?\w+):0x([0-9A-Fa-f]+); // (.*)$")
ADDR_NAME = re.compile(r"^(fn|lbl|dtor)_[0-9A-F]{8}$")      # names dtk made up from the address


def lib_of(src):
    """Library of a path below src/sdk ("gx_gari/GXTev.c" -> "gx")."""
    folder = src.replace("\\", "/").split("/")[0]
    if folder in FOLDER_LIB:
        return FOLDER_LIB[folder]
    return folder[:-5] if folder.endswith("_gari") else folder


def in_ranges(addr, ranges):
    return any(a <= addr < b for a, b in ranges)


class Symbols:
    """symbols.txt, kept line by line so that an edit changes nothing but the names."""

    def __init__(self, path=SYMBOLS):
        self.path = path
        self.lines = path.read_text(encoding="utf-8").split("\n")
        self.at = {}                    # address -> [line index]
        self.names = Counter()
        for i, line in enumerate(self.lines):
            m = SYM_LINE.match(line)
            if m:
                self.at.setdefault(int(m.group(3), 16), []).append(i)
                self.names[m.group(1)] += 1

    def entry(self, addr, kind=None):
        """(line index, name, section, attributes) of the symbol at addr (kind: "function" / "object")."""
        for i in self.at.get(addr, []):
            m = SYM_LINE.match(self.lines[i])
            if kind is None or ("type:" + kind) in m.group(4):
                return i, m.group(1), m.group(2), m.group(4)
        return None

    def rename(self, i, new):
        m = SYM_LINE.match(self.lines[i])
        self.names[m.group(1)] -= 1
        self.names[new] += 1
        self.lines[i] = "%s = %s:0x%s; // %s" % (new, m.group(2), m.group(3), m.group(4))

    def save(self):
        self.path.write_text("\n".join(self.lines), encoding="utf-8", newline="\n")


def rename_in_sources(renames):
    """Replace whole-word occurrences of the old names in every source and header. Returns
    (files changed, references changed)."""
    if not renames:
        return 0, 0
    pat = re.compile(r"\b(%s)\b" % "|".join(sorted(map(re.escape, renames), key=len, reverse=True)))
    files = refs = 0
    for top in SOURCE_DIRS:
        for p in sorted((ROOT / top).rglob("*")):
            if p.suffix not in SOURCE_EXT or not p.is_file():
                continue
            raw = p.read_bytes()
            text = raw.decode("latin-1")            # sources hold raw Latin-1 bytes; keep them as they are
            new, n = pat.subn(lambda m: renames[m.group(1)], text)
            if n:
                p.write_bytes(new.encode("latin-1"))
                files += 1
                refs += n
    return files, refs


# ---------------------------------------------------------------------------------------------- functions

def plan_functions(syms):
    rows = [l.rstrip("\n").split("\t") for l in TABLE.read_text(encoding="utf-8").split("\n")
            if l.strip() and not l.startswith("#")]
    wanted = Counter(r[2] for r in rows)
    accept, reject = [], []
    for addr_s, old, new, src in rows:
        addr = int(addr_s, 16)
        e = syms.entry(addr, "function")
        lib = lib_of(src)
        if e is None:
            reject.append((addr_s, old, new, src, "no function at this address"))
        elif e[1] == new:
            continue                                                   # already applied
        elif not ADDR_NAME.match(e[1]):
            reject.append((addr_s, old, new, src, "address is named %s now" % e[1]))
        elif lib not in LIB_RANGES:
            reject.append((addr_s, old, new, src, "no address range known for library %s" % lib))
        elif not in_ranges(addr, LIB_RANGES[lib]):
            where = "another library" if in_ranges(addr, ALL_LIBS) else "engine or game code"
            reject.append((addr_s, old, new, src, "outside the %s range (%s): a look-alike, not this function"
                           % (lib.upper(), where)))
        elif wanted[new] > 1:
            reject.append((addr_s, old, new, src, "file-local name used by %d functions; needs unit splits"
                           % wanted[new]))
        elif syms.names[new]:
            reject.append((addr_s, old, new, src, "name already used by another symbol; needs unit splits"))
        else:
            accept.append((e[0], addr_s, e[1], new, src))
    return accept, reject


def cmd_functions(args):
    syms = Symbols()
    accept, reject = plan_functions(syms)
    per_lib = Counter(lib_of(a[4]) for a in accept)
    print("%d names to apply: %s" % (len(accept), ", ".join("%s %d" % kv for kv in sorted(per_lib.items()))))
    print("%d rows left out:" % len(reject))
    for why, n in Counter(r[4].split(":")[0].split(";")[0] for r in reject).most_common():
        print("  %4d  %s" % (n, why))
    if args.verbose:
        for r in reject:
            print("  %s %-34s %-22s %s" % (r[0], r[2], r[3], r[4]))
    if not args.apply:
        print("(dry run; pass --apply to write)")
        return 0
    for i, _, _, new, _ in accept:
        syms.rename(i, new)
    syms.save()
    files, refs = rename_in_sources({old: new for _, _, old, new, _ in accept})
    print("symbols.txt: %d functions renamed; sources: %d references in %d files" % (len(accept), refs, files))
    print("now run ninja and delete build/fmatch_index.json")
    return 0


# --------------------------------------------------------------------------------------------------- data

def data_pairs_of_file(src):
    """[(target data symbol, our data symbol, function)] for every function of one src/sdk file whose
    instructions equal the original everywhere except in the name a relocation points at."""
    import fmatch
    idx, flagsdb = fmatch.get_index(), fmatch.load_flags()
    src = Path(src).resolve()
    prof = flagsdb[fmatch.profile_for_path(src, flagsdb) or "main"]
    inc = [str(ROOT / i) for i in prof.get("include", [])] or [str(ROOT / "include")]
    flags = prof.get("common", flagsdb["common"]) + prof["flags"] + [x for i in inc for x in ("-i", i)] + \
        ["-i", str(src.parent)]
    out = []
    with tempfile.TemporaryDirectory() as td:
        obj = Path(td) / "out.o"
        ok, _ = fmatch.compile_src(src, prof["cc"], flags, obj)
        if not ok:
            return None
        for sym in fmatch.defined_functions(obj):
            e = idx.get(sym)
            if not e:
                continue
            d = fmatch.objdiff(ROOT / e["obj"], obj, sym, td)
            l = fmatch.find_sym(d["left"], sym) if d else None
            r = fmatch.find_sym(d["right"], sym) if d else None
            if not l or not r or l.get("size") != r.get("size"):
                continue
            li, ri = l.get("instructions", []), r.get("instructions", [])
            if len(li) != len(ri):
                continue
            pairs, same = [], True
            for a, b in zip(li, ri):
                ia, ib = a.get("instruction"), b.get("instruction")
                if not ia or not ib:
                    same = same and not ia and not ib
                    continue
                strip = lambda ins: [p for p in ins["parts"] if "arg" not in p or not p["arg"].get("reloc")]
                if strip(ia) != strip(ib):
                    same = False
                    break
                ra, rb = ia.get("relocation"), ib.get("relocation")
                if not ra and not rb:
                    continue
                if not ra or not rb or ra.get("type") != rb.get("type") or \
                        int(ra.get("addend", 0) or 0) != int(rb.get("addend", 0) or 0):
                    same = False
                    break
                tn = d["left"]["symbols"][int(ra["target_symbol"])]["name"]
                on = d["right"]["symbols"][int(rb["target_symbol"])]["name"]
                if tn != on:
                    pairs.append((tn, on, sym))
            if same:
                out += pairs
    return out


def cmd_data(args):
    sys.path.insert(0, str(ROOT / "tools"))
    files = sorted(p for p in (ROOT / "src" / "sdk").rglob("*") if p.suffix in (".c", ".cpp", ".cp"))
    votes = defaultdict(Counter)          # target label -> our name -> references
    where = defaultdict(set)
    failed = 0
    with ThreadPoolExecutor(args.jobs) as ex:
        for f, pairs in zip(files, ex.map(data_pairs_of_file, files)):
            if pairs is None:
                failed += 1
                continue
            for tn, on, fn in pairs:
                votes[tn][on] += 1
                where[tn].add(f.relative_to(ROOT / "src" / "sdk").as_posix())
    syms = Symbols()
    accept, skipped = [], Counter()
    for tn, names in sorted(votes.items()):
        m = re.match(r"^lbl_([0-9A-F]{8})$", tn)
        if not m:
            skipped["original side is not an address label"] += 1
            continue
        addr = int(m.group(1), 16)
        real = {n: c for n, c in names.items() if re.match(r"^[A-Za-z_]\w*$", n) and not ADDR_NAME.match(n)}
        if not real:
            skipped["source side is an anonymous constant or string"] += 1
            continue
        if len(names) > 1:
            skipped["references disagree on the name"] += 1
            continue
        new = next(iter(real))
        e = syms.entry(addr, "object")
        if e is None or e[1] != tn:
            skipped["label is not an object in symbols.txt"] += 1
            continue
        libs = {lib_of(w) for w in where[tn]}
        if len(libs) > 1:
            skipped["referenced from more than one library"] += 1
            continue
        if syms.names[new] or sum(1 for a in accept if a[3] == new):
            skipped["name already used by another symbol"] += 1
            continue
        accept.append((e[0], tn, sorted(where[tn])[0], new, real[new]))
    print("%d source files compiled (%d failed), %d data labels referenced by matching functions"
          % (len(files), failed, len(votes)))
    print("%d data names to apply" % len(accept))
    for why, n in skipped.most_common():
        print("  %4d left out: %s" % (n, why))
    if args.verbose:
        for _, tn, f, new, refs in accept:
            print("  %s -> %-32s %-28s %d refs" % (tn, new, f, refs))
    if not args.apply:
        print("(dry run; pass --apply to write)")
        return 0
    for i, _, _, new, _ in accept:
        syms.rename(i, new)
    syms.save()
    files_n, refs = rename_in_sources({tn: new for _, tn, _, new, _ in accept})
    print("symbols.txt: %d objects renamed; sources: %d references in %d files" % (len(accept), refs, files_n))
    print("now run ninja and delete build/fmatch_index.json")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("functions", "data"):
        p = sub.add_parser(name)
        p.add_argument("--apply", action="store_true")
        p.add_argument("-v", "--verbose", action="store_true")
        if name == "data":
            p.add_argument("--jobs", type=int, default=6)
    args = ap.parse_args()
    return cmd_functions(args) if args.cmd == "functions" else cmd_data(args)


if __name__ == "__main__":
    sys.exit(main())
