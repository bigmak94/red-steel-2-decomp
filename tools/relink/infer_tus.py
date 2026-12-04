#!/usr/bin/env python3
"""
Infer the ORIGINAL translation units of Ai2CppWiiFinal from the binary alone.

SCR2CPP wrote one .cpp per script "function group" plus one per class core, so a TU ends
  * after a `<Group>_StaticInit` + `<Group>_Init` pair (the group's registration functions),
    unless the next function is the TU's static initializer (fn_1_XXXX), which then ends it;
  * after a static initializer (fn_1_XXXX, the unit's __sinit, always last);
  * where the code switches to another script class (a class with a `__ct__..FP3SCR`).

Checks (printed): with these boundaries
  * no file-static label (lbl_1_bss_*, string literal lbl_1_rodata_*, jump table) is referenced
    from two different TUs (statics and literals are TU-local);
  * almost no function calls a tiny (<= 8 bytes) function defined EARLIER in the same TU
    (our compiler would inline it; the original called it, so they were in different TUs).
Current result: 1256 TUs, 0 shared labels, 1 tiny call (SCR2CPP_InitializeModels).

  python tools/relink/infer_tus.py [--json build/relink/inferred_tus.json] [--md build/relink/inferred_tus.md]

The output lists, for every inferred TU, its functions and the current source files that hold
them: the target layout for re-cutting src/Ai2CppWiiFinal (one file per TU).
"""
import argparse
import bisect
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gen_splits import parse_orig_asm  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def clsof(n):
    if n.startswith("@"):
        parts = n.split("@")
        n = parts[3] if len(parts) > 3 else n
    m = re.match(r".*?__(\d+)(\w+)", n)
    if not m:
        return None
    return m.group(2)[: int(m.group(1))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--asmdir", default="build/relink/orig_asm")
    ap.add_argument("--json", default="build/relink/inferred_tus.json")
    ap.add_argument("--md", default="build/relink/inferred_tus.md")
    args = ap.parse_args()

    syms = []
    for line in open(ROOT / "config/RD2E41/Ai2CppWiiFinal/symbols.txt", encoding="utf-8"):
        m = re.match(r"(\S+) = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)", line)
        if m:
            syms.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
    syms.sort()
    text_end = syms[-1][0] + syms[-1][1]
    script = set()
    for a, s, n in syms:
        m = re.match(r"__ct__(\d+)(\w+)FP3SCR$", n)
        if m:
            script.add(m.group(2)[: int(m.group(1))])

    def run_len(i, c):
        """how many of the following class-qualified functions (from i) belong to class c; a lone
        method of another class inside a group is an inline/weak function, not a new TU"""
        k = 0
        for a, s, n in syms[i:i + 8]:
            if n.startswith(("Cast_", "@", "fn_1_")) or clsof(n) not in script:
                continue
            if clsof(n) != c:
                break
            k += 1
        return k

    bounds, why = [0], ["start"]
    lastcls = None
    for i, (a, s, n) in enumerate(syms):
        c = clsof(n)
        if i > 0:
            pn = syms[i - 1][2]
            if (re.match(r"\w+_Init__\d+\w+FP3SCR$", pn) and i >= 2
                    and re.match(r"\w+_StaticInit__\d+\w+Fv$", syms[i - 2][2]) and not n.startswith("fn_1_")):
                bounds.append(a)
                why.append("group")
            elif pn.startswith("fn_1_"):
                bounds.append(a)
                why.append("sinit")
            elif (c in script and lastcls in script and c != lastcls and not n.startswith(("fn_1_", "Cast_", "@"))
                  and run_len(i, c) >= 2):
                bounds.append(a)
                why.append("class")
        if c in script and not n.startswith(("Cast_", "@")) and (lastcls is None or run_len(i, c) >= 2):
            lastcls = c

    # ---- consistency checks
    fns, objs = parse_orig_asm(args.asmdir)
    tu = lambda addr: bisect.bisect_right(bounds, addr) - 1  # noqa: E731
    local = {o["name"] for o in objs if o["name"].startswith(("lbl_1_rodata", "lbl_1_bss", "jumptable_"))}
    users = defaultdict(set)
    for n, f in fns.items():
        for r in f["refs"]:
            if r in local:
                users[r].add(tu(f["addr"]))
    shared = sorted(r for r, u in users.items() if len(u) > 1)
    small = {n: f for n, f in fns.items() if f["size"] <= 8}
    tiny_same = [(n, r) for n, f in fns.items() for r in f["refs"]
                 if r in small and r != n and small[r]["addr"] < f["addr"] and tu(small[r]["addr"]) == tu(f["addr"])]

    # ---- map to current files (file splits)
    files = []
    txt = (ROOT / "config/RD2E41/Ai2CppWiiFinal/splits.txt").read_text(encoding="utf-8")
    for m in re.finditer(r"^(\S+\.cpp):\n\t\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", txt, re.M):
        files.append((int(m.group(2), 16), int(m.group(3), 16), Path(m.group(1)).name))
    out = []
    per_tu_fns = defaultdict(list)
    for a, s, n in syms:
        per_tu_fns[tu(a)].append(n)
    for k, b in enumerate(bounds):
        e = bounds[k + 1] if k + 1 < len(bounds) else text_end
        fl = [f for (fa, fb, f) in files if fa < e and fb > b]
        names = per_tu_fns[k]
        strong = [x for x in names if not x.startswith(("@", "fn_1_")) and clsof(x) in script]
        cls_ = clsof(strong[0]) if strong else (clsof(names[0]) or "misc")
        grp = None
        for x in reversed(names):
            m = re.match(r"(\w+)_StaticInit__\d+\w+Fv$", x)
            if m:
                grp = m.group(1)
                break
        name = f"{cls_}__{grp}" if grp else f"{cls_}__core"
        out.append(dict(index=k, start=b, end=e, cut=why[k], name=name, functions=names, files=fl))
    stats = dict(tus=len(bounds), cuts=dict(Counter(why)), shared_labels=len(shared), tiny_calls_same_tu=len(tiny_same))
    json.dump(dict(stats=stats, tus=out, shared=shared, tiny_same=tiny_same[:20]), open(args.json, "w"), indent=0)

    # files vs TUs
    tset = set(bounds) | {text_end}
    fk = Counter()
    for a, b, f in files:
        inner = [t for t in bounds if a < t < b]
        sa, sb = a in tset, b in tset
        fk["exactly one TU" if sa and sb and not inner else "several whole TUs" if sa and sb
           else "boundary inside a TU"] += 1
    stats["files"] = dict(fk)
    stats["tus_over_several_files"] = sum(1 for t in out if len(t["files"]) > 1)

    md = ["# Inferred original translation units (generated by tools/relink/infer_tus.py)\n\n",
          "```\n" + json.dumps(stats, indent=1) + "\n```\n\n",
          "| # | start | end | inferred TU | functions | current files |\n|---|---|---|---|---|---|\n"]
    for t in out:
        md.append(f"| {t['index']} | {t['start']:#x} | {t['end']:#x} | {t['name']} | {len(t['functions'])} | "
                  f"{', '.join(t['files'])} |\n")
    Path(args.md).write_text("".join(md), encoding="utf-8")
    print(json.dumps(stats, indent=1))


if __name__ == "__main__":
    main()
