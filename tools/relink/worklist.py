#!/usr/bin/env python3
"""
Turn build/relink/compare.json (tools/relink/compare.py) into a per-file worklist
(docs/RELINK_WORKLIST.md) and category counts (build/relink/categories.json).

  python tools/relink/worklist.py [--out docs/RELINK_WORKLIST.md]
"""
import argparse
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from elf import Elf  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
THUNK = re.compile(r"^@\d+@\d+@")


def cls(unit):
    return re.sub(r"^P\d{4}_", "", Path(unit).stem)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--compare", default="build/relink/compare.json")
    ap.add_argument("--report", default="build/relink/splits_report.json")
    ap.add_argument("--objdir", default="build/RD2E41/src/Ai2CppWiiFinal")
    ap.add_argument("--imports", default="build/relink/rso_imports.txt")
    ap.add_argument("--out", default="docs/RELINK_WORKLIST.md")
    ap.add_argument("--json", default="build/relink/categories.json")
    ap.add_argument("--tus", default="build/relink/inferred_tus.json")
    args = ap.parse_args()

    cmp_ = json.load(open(args.compare))
    units = cmp_["units"]
    rep = json.load(open(args.report))
    orig_syms = {}
    for line in open(ROOT / "config/RD2E41/Ai2CppWiiFinal/symbols.txt", encoding="utf-8"):
        m = re.match(r"(\S+) = (\.\w+):0x([0-9A-F]+);", line)
        if m:
            orig_syms[m.group(1)] = (m.group(2), int(m.group(3), 16))
    imports = set(Path(args.imports).read_text().split()) if Path(args.imports).exists() else set()

    # where each original function lives (unit), from the compare data
    fn_unit = {}
    for u in units:
        pass
    splits = {}
    cur = None
    for line in open(ROOT / "config/RD2E41/Ai2CppWiiFinal/splits.txt", encoding="utf-8"):
        m = re.match(r"^(\S+\.cpp):", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"^\s+\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", line)
        if m and cur:
            splits[cur] = (int(m.group(1), 16), int(m.group(2), 16))
    starts = sorted((a, b, n) for n, (a, b) in splits.items())

    def unit_of_fn(name):
        s = orig_syms.get(name)
        if not s or s[0] != ".text":
            return None
        for a, b, n in starts:
            if a <= s[1] < b:
                return n
        return None

    # our objects: undefined symbols
    obj_undef = {}
    defined_any = set()
    for u in units:
        p = Path(args.objdir) / (Path(u["unit"]).stem + ".o")
        if not p.exists():
            continue
        e = Elf(p)
        obj_undef[u["unit"]] = sorted({y.name for y in e.symbols if y.shndx == 0 and y.name})
        defined_any |= {y.name for y in e.symbols if y.shndx != 0 and y.name and y.bind in (1, 2)}

    # multi-file TU groups (consecutive files with the same class name)
    order = [u["unit"] for u in units]
    groups = []
    for n in order:
        if groups and cls(groups[-1][0]) == cls(n):
            groups[-1].append(n)
        else:
            groups.append([n])
    group_of = {n: g for g in groups for n in g if len(g) > 1}

    tus_of_file = defaultdict(list)
    inferred = Path(args.tus)
    if inferred.exists():
        for t in json.load(open(inferred))["tus"]:
            for f in t["files"]:
                tus_of_file[f].append(t)

    cat_units = defaultdict(set)
    cat_items = Counter()
    per = defaultdict(list)

    def add(unit, cat, text, n=1):
        cat_units[cat].add(unit)
        cat_items[cat] += n
        per[unit].append((cat, text))

    for u in units:
        n = u["unit"]
        if u["status"] == "identical":
            continue
        # ---- structure (against the inferred original TUs, tools/relink/infer_tus.py)
        fname = Path(n).name
        mine = tus_of_file.get(fname, [])
        whole = [t for t in mine if t["files"] == [fname]]
        cut = [t for t in mine if len(t["files"]) > 1]
        if len(mine) > 1:
            add(n, "S1 file holds several original TUs (split it)",
                f"{len(mine)} TUs: " + ", ".join(t["name"] for t in mine[:6]) + (" ..." if len(mine) > 6 else ""),
                len(mine))
        if cut:
            add(n, "S4 file boundary cuts an original TU (re-cut with the neighbour files)",
                "; ".join(f"{t['name']} spans {', '.join(t['files'])}" for t in cut[:3]), len(cut))
        # ---- text
        extra = u.get("fn_extra", [])
        hacks = [x for x in extra if x not in orig_syms and x != "SINIT"]
        moved = [x for x in extra if x in orig_syms and not THUNK.match(x)]
        thunks_x = [x for x in extra if THUNK.match(x) and x in orig_syms]
        if hacks:
            add(n, "T1 helper functions that do not exist in the original",
                "remove (emit/force helpers, wrong names): " + ", ".join(hacks[:8]) + (" ..." if len(hacks) > 8 else ""),
                len(hacks))
        if moved:
            where = Counter(unit_of_fn(x) for x in moved)
            add(n, "T2 weak/inline function emitted in the wrong unit",
                "emitted here, original has it in another unit: " +
                ", ".join(f"{x} (orig: {Path(unit_of_fn(x) or '?').name})" for x in moved[:6]) +
                (" ..." if len(moved) > 6 else ""), len(moved))
        if thunks_x:
            add(n, "T3 virtual-base thunks emitted in the wrong unit",
                f"{len(thunks_x)} thunks (e.g. {thunks_x[0]}) belong to another unit (class/vtable declared in the wrong file)",
                len(thunks_x))
        missing = u.get("fn_missing", [])
        m_sinit = [x for x in missing if x == "SINIT"]
        m_thunk = [x for x in missing if THUNK.match(x)]
        m_weak = [x for x in missing if x not in m_sinit and x not in m_thunk and x in defined_any]
        m_none = [x for x in missing if x not in m_sinit and x not in m_thunk and x not in m_weak]
        if m_sinit:
            add(n, "T4 missing static initializer (file-scope objects not constructed in source)",
                "the original unit has a __sinit (.ctors entry); define the file-static `object`s it constructs")
        if m_thunk:
            add(n, "T5 missing virtual-base thunks",
                f"{len(m_thunk)} thunks missing (e.g. {m_thunk[0]}): the class layout/override set differs", len(m_thunk))
        if m_weak:
            add(n, "T2 weak/inline function emitted in the wrong unit",
                "original emits here but ours emits elsewhere: " + ", ".join(m_weak[:6]) + (" ..." if len(m_weak) > 6 else ""),
                len(m_weak))
        if m_none:
            add(n, "T6 functions not decompiled / not defined",
                ", ".join(m_none[:6]) + (" ..." if len(m_none) > 6 else ""), len(m_none))
        if u.get("fn_order_differs") and u.get("fn_order_kind") == "basecast":
            add(n, "T7c SCR2CPP_BaseModel::Cast_* weak emission order (open problem)",
                "the original emits them Quest-first; no known source/flag reproduces it (docs/RELINK.md)")
        elif u.get("fn_order_differs") and u.get("fn_order_kind") == "cast":
            add(n, "T7a Cast_*_LIB order (Quest, Ingredient, Message, CheckPoint, Damage)",
                "run tools/relink/fix_cast_order.py on this file")
        elif u.get("fn_order_differs"):
            add(n, "T7b function definition order differs", "reorder definitions to the original address order "
                "(tools/relink/unitdiff.py shows both orders); mind inlining: see docs/RELINK.md")
        bad = u.get("fn_code_differs", []) + u.get("fn_size_differs", [])
        if bad:
            add(n, "T8 non-matching function code", f"{len(bad)}: " + ", ".join(bad[:5]) + (" ..." if len(bad) > 5 else ""),
                len(bad))
        rel = Counter()
        lbls = set()
        for fname, diffs in u.get("fn_reloc_differs", []):
            for off, a, b in diffs:
                if off == -1:
                    rel["count"] += 1
                    continue
                if b[0] == "sym" and str(b[1]).startswith("lbl_"):
                    lbls.add(b[1])
                elif a[0] == "sym" and b[0] == "sym" and a[1] != b[1]:
                    rel["name"] += 1
                elif a[0] == "sym" and b[0] == "sym":
                    rel["fnoff"] += 1
                elif a[0] != "sym" and b[0] != "sym" and a[1] != b[1]:
                    rel["otherunit"] += 1
                elif a[0] != "sym" and b[0] != "sym":
                    rel["dataoff"] += 1
                else:
                    rel["mixed"] += 1
        if rel["name"]:
            add(n, "R1 call/reference to a differently named symbol", f"{rel['name']} relocations", rel["name"])
        if rel["otherunit"]:
            add(n, "R2 data owned by another unit (static of a split class / shared label)",
                f"{rel['otherunit']} references go to another unit's data", rel["otherunit"])
        if rel["dataoff"]:
            add(n, "R3 string/float/static order within the unit differs",
                f"{rel['dataoff']} references land at another offset of this unit's data", rel["dataoff"])
        if rel["fnoff"] and not u.get("fn_order_differs"):
            add(n, "T7b function definition order differs", f"{rel['fnoff']} intra-unit calls land elsewhere")
        # ---- data
        und = obj_undef.get(n, [])
        ext = sorted(x for x in und if x.startswith("lbl_1_"))
        if ext or lbls:
            labs = sorted(set(ext) | lbls)
            add(n, "D1 extern label instead of owned data",
                "define in this file (static/const with the real contents, or a string literal): " + ", ".join(labs[:10]) +
                (" ..." if len(labs) > 10 else ""), len(labs))
        wrong = [x for x in und if x not in imports and not x.startswith("lbl_1_") and x not in defined_any]
        if wrong:
            add(n, "R4 reference to a symbol that exists nowhere (wrong class in mangled name)",
                ", ".join(wrong[:6]) + (" ..." if len(wrong) > 6 else ""), len(wrong))
        for vt, s1, s2, slots in u.get("vtable_differs", []):
            other = [(o, a, b) for o, a, b in slots if a and b and a != b]
            miss = [(o, a, b) for o, a, b in slots if a and not b]
            extra_ = [(o, a, b) for o, a, b in slots if b and not a]
            dt = [x for x in miss if x[1] and x[1].startswith("__dt__")]
            if dt:
                add(n, "D2 vtable lacks the virtual destructor slot",
                    f"{vt}: declare the destructor `virtual` (BaseModel has none; every generated class adds it)")
            if other:
                add(n, "D3 vtable slot names another function",
                    f"{vt}: " + "; ".join(f"+{o:#x} {b} -> should be {a}" for o, a, b in other[:4]) +
                    (" ..." if len(other) > 4 else ""), len(other))
            if (miss and not dt) or extra_:
                add(n, "D4 vtable has missing/extra slots",
                    f"{vt}: {len(miss)} missing, {len(extra_)} extra (size {s1:#x} -> {s2:#x})")
            if not other and not miss and not extra_ and slots:
                add(n, "D5 vtable entries point at reordered functions",
                    f"{vt}: same functions, different order in the unit")
        for p in u["problems"]:
            m = re.match(r"(\.\w+) size (0x[0-9a-f]+) -> (0x[0-9a-f]+)", p)
            if m and m.group(1) in (".rodata", ".data", ".bss", ".ctors"):
                add(n, f"D6 {m.group(1)} size differs", p)
            if re.match(r"\.(rodata|data) bytes differ", p):
                add(n, "D7 data bytes differ (string text/order, float values, tables)", p)

    # structural problems from the split generator
    for f, parent in rep.get("nested", {}).items():
        add("Ai2CppWiiFinal/" + f, "S2 file is not a TU of its own (nested in another unit)",
            f"its functions sit inside {parent}: make them inline (weak) in that file's class and delete this file")
    for f in rep.get("files_without_code", []):
        add("Ai2CppWiiFinal/" + f, "S3 file defines no linked code",
            "only weak/inline helpers or nothing: delete or merge into the unit that uses it")

    summary = dict(
        units=len(units),
        status=cmp_["summary"]["by_status"],
        categories={k: dict(units=len(v), items=cat_items[k]) for k, v in sorted(cat_units.items())},
        multi_file_groups=dict(groups=sum(1 for g in groups if len(g) > 1),
                               files=sum(len(g) for g in groups if len(g) > 1)),
    )
    json.dump(summary, open(args.json, "w"), indent=1)

    out = ["# Relink worklist (generated)\n\n",
           "Generated by `python tools/relink/worklist.py` from `tools/relink/compare.py` on the relinked RSO.\n",
           "Read `docs/RELINK.md` first (categories and fix patterns). Regenerate after fixing.\n\n",
           f"Units: {len(units)}; status: " + ", ".join(f"{k} {v}" for k, v in cmp_['summary']['by_status'].items()) + "\n\n",
           "## Category counts\n\n| Category | Units | Items |\n|---|---|---|\n"]
    for k, v in sorted(cat_units.items()):
        out.append(f"| {k} | {len(v)} | {cat_items[k]} |\n")
    out.append("\n## Per file\n")
    for n in order + sorted(set(per) - set(order)):
        if n not in per:
            continue
        out.append(f"\n### {Path(n).name}\n")
        for c, t in per[n]:
            out.append(f"- **{c.split()[0]}** {t}\n")
    Path(args.out).write_text("".join(out), encoding="utf-8")
    for k, v in sorted(cat_units.items()):
        print(f"{len(v):4} units {cat_items[k]:6} items  {k}")


if __name__ == "__main__":
    main()
