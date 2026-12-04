#!/usr/bin/env python3
"""
Generate translation-unit splits for the Ai2CppWiiFinal RSO: one split per
src/Ai2CppWiiFinal/*.cpp, derived from what each compiled source object defines.

Inputs
  config/RD2E41/Ai2CppWiiFinal/symbols.txt   original symbols + addresses
  <objdir>/*.o                                 our objects (tools/relink/compile_all.py)
  tools/sinit_map.json                         source file -> original fn_1_XXXX static initializer
  <asmdir>/*.s                                 dtk asm of the ORIGINAL module made WITHOUT TU splits
                                               (auto_* files; used to attribute data to functions)

Outputs
  config/RD2E41/Ai2CppWiiFinal/splits.txt     (with --write)
  build/relink/splits_report.json             nested / interleaved / data-order problems

Algorithm (text)
  * anchor = original function whose name is defined STRONG by exactly one of our objects
    (or the file's static initializer from sinit_map.json)
  * a file whose anchors lie strictly inside another (bigger) file's anchor span is "nested":
    in the original it is not a TU of its own (usually a struct helper the original emitted inline/weak
    inside the enclosing TU). Nested files get no split; they are listed in the report.
  * the remaining files are ordered by their first anchor; a split starts at its first anchor,
    pulled back over preceding functions that only this file defines (weak functions emitted first),
    and ends where the next split starts.

Algorithm (data)
  * every data object of the original (.rodata/.data/.bss) is owned by the earliest TU whose code
    (or whose already-owned data, e.g. a vtable -> nothing, a jump table -> code) references it;
  * unreferenced objects inherit the owner of the previous object;
  * a TU's data range runs from its first owned object to the next TU's first owned object.
    Objects whose owner goes backwards (non-monotonic) are reported as data-order conflicts.
  * .ctors: one 4-byte slot per static initializer, in text order.
"""
import argparse
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from elf import Elf  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
SYMBOLS = ROOT / "config/RD2E41/Ai2CppWiiFinal/symbols.txt"
SPLITS = ROOT / "config/RD2E41/Ai2CppWiiFinal/splits.txt"
SINIT_MAP = ROOT / "tools/sinit_map.json"

SECTION_HEADER = """Sections:
	.text       type:code align:4
	.ctors      type:rodata align:32
	.dtors      type:rodata align:32
	.rodata     type:rodata align:32
	.data       type:data align:32
	.bss        type:bss align:8
"""
DATA_SECTIONS = (".rodata", ".data", ".bss")
SEC_SIZE = {}


def load_symbols():
    syms = []
    for line in open(SYMBOLS, encoding="utf-8"):
        m = re.match(r"(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // (.*)", line)
        if not m:
            continue
        name, sec, addr, rest = m.groups()
        size = re.search(r"size:0x([0-9A-Fa-f]+)", rest)
        syms.append(dict(name=name, sec=sec, addr=int(addr, 16), size=int(size.group(1), 16) if size else 0,
                         func="type:function" in rest))
    return syms


def load_defs(objdir):
    strong, weak = defaultdict(set), defaultdict(set)
    files = []
    for p in sorted(Path(objdir).glob("*.o")):
        f = p.stem + ".cpp"
        files.append(f)
        for y in Elf(p).symbols:
            if y.secname == ".text" and y.type == 2:
                (strong if y.bind == 1 else weak if y.bind == 2 else strong)[y.name].add(f)
    return files, strong, weak


def parse_orig_asm(asmdir):
    """-> functions {name: (addr, size, refs)}, data objects [(sec, addr, size, name, refs)]"""
    fns, objs = {}, []
    hdr = re.compile(r"^# (\.\w+):0x[0-9A-F]+ \| 0x([0-9A-F]+) \| size: 0x([0-9A-F]+)")
    for asm in sorted(Path(asmdir).rglob("*.s")):
        cur = None
        sec_addr = None
        for line in open(asm, encoding="utf-8", errors="replace"):
            m = hdr.match(line)
            if m:
                sec_addr = (m.group(1), int(m.group(2), 16), int(m.group(3), 16))
                continue
            if line.startswith(".fn ") or line.startswith(".obj "):
                name = line.split(None, 1)[1].rsplit(",", 1)[0].strip().strip('"')
                cur = dict(name=name, sec=sec_addr[0], addr=sec_addr[1], size=sec_addr[2], refs=set())
                (fns.__setitem__(name, cur) if line.startswith(".fn") else objs.append(cur))
                continue
            if line.startswith(".endfn") or line.startswith(".endobj"):
                cur = None
                continue
            if cur is None:
                continue
            body = line.split("*/", 1)[1] if "*/" in line else line
            for q, u in re.findall(r'"([^"]+)"|([A-Za-z_][\w$]*)', body):
                cur["refs"].add(q or u)
    return fns, objs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--objdir", default="build/relink/obj")
    ap.add_argument("--asmdir", default="build/relink/orig_asm")
    ap.add_argument("--text-only", action="store_true")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--report", default="build/relink/splits_report.json")
    args = ap.parse_args()

    syms = load_symbols()
    fn_syms = sorted([s for s in syms if s["sec"] == ".text" and s["func"]], key=lambda s: s["addr"])
    text_end = max(s["addr"] + s["size"] for s in fn_syms)
    files, strong, weak = load_defs(args.objdir)
    sinit = json.load(open(SINIT_MAP, encoding="utf-8"))
    for f, fn in sinit.items():
        strong[fn].add(f)

    # ---- anchors
    anchors = {}  # index -> file
    dup = {}
    for i, s in enumerate(fn_syms):
        o = strong.get(s["name"], set())
        if len(o) == 1:
            anchors[i] = next(iter(o))
        elif len(o) > 1:
            dup[s["name"]] = sorted(o)
    per_file = defaultdict(list)
    for i, f in sorted(anchors.items()):
        per_file[f].append(i)

    # ---- duplicates: keep the owner whose span is closest (the other one is a stray definition)
    # (resolved implicitly: duplicates are not anchors)

    # ---- nested files
    span = {f: (v[0], v[-1]) for f, v in per_file.items()}
    nested = {}
    for f, (a, b) in span.items():
        for g, (c, d) in span.items():
            if g != f and c < a and b < d and len(per_file[g]) > len(per_file[f]):
                # g encloses f; pick the tightest encloser
                if f not in nested or (d - c) < (span[nested[f]][1] - span[nested[f]][0]):
                    nested[f] = g
    top = [f for f in per_file if f not in nested]

    # ---- interleaving among top-level files (minor runs)
    seq = [(i, anchors[i]) for i in sorted(anchors) if anchors[i] in top]
    runs = []
    for i, f in seq:
        if runs and runs[-1][0] == f:
            runs[-1][2] = i
            runs[-1][3] += 1
        else:
            runs.append([f, i, i, 1])
    main_run = {}
    for r in runs:
        if r[0] not in main_run or r[3] > main_run[r[0]][3]:
            main_run[r[0]] = r
    minor = [dict(file=r[0], first=fn_syms[r[1]]["name"], count=r[3],
                  inside=next((q[0] for q in runs if q is not r and q[1] <= r[1] <= q[2]), None))
             for r in runs if main_run[r[0]] is not r]
    order = sorted(top, key=lambda f: main_run[f][1])
    # sanity: main runs must be ordered
    starts = {}
    prev_end = -1
    for f in order:
        r = main_run[f]
        starts[f] = r[1]
    # pull split starts back over leading functions defined only by this file
    for k, f in enumerate(order):
        if k == 0:
            starts[f] = 0
            continue
        prevf = order[k - 1]
        i = starts[f]
        while i - 1 > main_run[prevf][2]:
            n = fn_syms[i - 1]["name"]
            if (f in weak.get(n, ()) or f in strong.get(n, ())) and prevf not in weak.get(n, ()) and prevf not in strong.get(n, ()):
                i -= 1
            else:
                break
        starts[f] = i
    text_ranges = {}
    for k, f in enumerate(order):
        a = fn_syms[starts[f]]["addr"]
        b = fn_syms[starts[order[k + 1]]]["addr"] if k + 1 < len(order) else text_end
        text_ranges[f] = (a, b)

    def tu_of_addr(addr):
        # binary search over ordered starts
        lo, hi = 0, len(order) - 1
        while lo < hi:
            mid = (lo + hi + 1) // 2
            if text_ranges[order[mid]][0] <= addr:
                lo = mid
            else:
                hi = mid - 1
        return lo

    report = dict(nested=nested, minor_runs=minor, duplicate_strong=dup,
                  files_without_code=[f for f in files if f not in per_file])

    data_ranges = defaultdict(dict)
    conflicts = []
    if not args.text_only:
        fns, objs = parse_orig_asm(args.asmdir)
        fn_tu = {n: tu_of_addr(v["addr"]) for n, v in fns.items()}
        owner = {}
        for n, v in fns.items():
            for r in v["refs"]:
                if r in fns:
                    continue
                t = fn_tu[n]
                if r not in owner or t < owner[r]:
                    owner[r] = t
        # second pass: data referenced only from data (e.g. string tables) -> owner of referencing data
        by_name = {o["name"]: o for o in objs}
        for _ in range(2):
            for o in objs:
                if o["name"] in owner:
                    for r in o["refs"]:
                        if r in by_name and r not in owner:
                            owner[r] = owner[o["name"]]
        # ctors: slot k belongs to the TU of the k-th static initializer
        sinits = sorted([s for s in fn_syms if s["name"].startswith("fn_1_")], key=lambda s: s["addr"])
        ctors_tus = defaultdict(list)
        for k, s in enumerate(sinits):
            ctors_tus[tu_of_addr(s["addr"])].append(k * 4)
        for t, slots in ctors_tus.items():
            data_ranges[order[t]][".ctors"] = (min(slots), max(slots) + 4)
        for sec in DATA_SECTIONS:
            items = sorted([o for o in objs if o["sec"] == sec], key=lambda o: o["addr"])
            sec_end = max(o["addr"] + o["size"] for o in items)
            cur = None
            firsts = {}
            for o in items:
                t = owner.get(o["name"])
                if t is None or o["name"].startswith("gap_"):
                    continue
                if cur is not None and t < cur:
                    conflicts.append(dict(section=sec, obj=o["name"], addr=o["addr"], owner=order[t],
                                          after=order[cur]))
                    continue
                if t not in firsts:
                    firsts[t] = o["addr"]
                cur = t
            ts = sorted(firsts)
            for k, t in enumerate(ts):
                a = firsts[t]
                b = firsts[ts[k + 1]] if k + 1 < len(ts) else sec_end
                if k == 0:
                    a = 0
                data_ranges[order[t]][sec] = (a, b)
        report["data_conflicts"] = conflicts

    out = [SECTION_HEADER]
    for f in order:
        out.append(f"\nAi2CppWiiFinal/{f}:\n")
        a, b = text_ranges[f]
        out.append(f"\t.text       start:0x{a:08X} end:0x{b:08X}\n")
        for sec in (".ctors", ".rodata", ".data", ".bss"):
            if sec in data_ranges[f]:
                a, b = data_ranges[f][sec]
                if b > a:
                    out.append(f"\t{sec:<11} start:0x{a:08X} end:0x{b:08X}\n")
    if args.write:
        SPLITS.write_text("".join(out), encoding="utf-8")
    Path(args.report).write_text(json.dumps(report, indent=1, sort_keys=True), encoding="utf-8")
    json.dump(dict(order=order, text=text_ranges, data=data_ranges), open("build/relink/tu_ranges.json", "w"), indent=0)
    print(f"files {len(files)}  splits {len(order)}  nested {len(nested)}  minor-runs {len(minor)}  "
          f"dup-strong {len(dup)}  no-code {len(report['files_without_code'])}  data-conflicts {len(conflicts)}")


if __name__ == "__main__":
    main()
