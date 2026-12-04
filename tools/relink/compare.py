#!/usr/bin/env python3
"""
Compare the relinked Ai2CppWiiFinal module against the original, translation unit by
translation unit, INCLUDING data (.ctors/.rodata/.data/.bss) and relocations.

  python tools/relink/compare.py [--orig build/relink/orig.plf] [--json build/relink/compare.json]

Needs a --non-matching --map build (configure.py --non-matching --map; ninja) and the
original partial link build/relink/orig.plf (the plf of a normal, matching build, which links
dtk's extracted objects and is byte-identical to the original module).

A unit is IDENTICAL when, for every section, its contribution in our link has the same size,
the same bytes and the same relocations as the original's split range. Relocation targets are
compared by identity, not by name: (section, unit that contains the target, offset inside
that unit), or the symbol name for imports. So `@1134` (ours) == `lbl_1_rodata_28` (original).

Per unit the first difference is classified:
  missing      unit not linked from source (no contribution in our map)
  size         contribution size differs (extra/missing functions or data, alignment)
  code         .text bytes differ
  code-reloc   .text bytes equal but a relocation targets something else
  data         .ctors/.rodata/.data bytes differ
  data-reloc   data bytes equal but a relocation differs (e.g. vtable slot names another function)
  bss          .bss size differs
"""
import argparse
import bisect
import hashlib
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from elf import Elf  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
SECTIONS = [".text", ".ctors", ".rodata", ".data", ".bss"]


def load_splits(path):
    units, cur = [], None
    for line in open(path, encoding="utf-8"):
        m = re.match(r"^(\S+\.cpp):\s*$", line)
        if m:
            cur = dict(name=m.group(1), ranges={})
            units.append(cur)
            continue
        m = re.match(r"^\s+(\.\w+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", line)
        if m and cur is not None:
            cur["ranges"][m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    return units


def load_map(path):
    """-> {section: {object.o: (start, size)}} from a mwld map (section contributions only)"""
    out = defaultdict(dict)
    sec = None
    for line in open(path, encoding="utf-8", errors="replace"):
        m = re.match(r"^(\.\w+) section layout", line)
        if m:
            sec = m.group(1)
            continue
        m = re.match(r"^\s+([0-9a-f]{8}) ([0-9a-f]{6,8}) [0-9a-f]{8} [0-9a-f]{8}\s+1 (\.\w+)\s+(\S+\.o)", line)
        if m and sec:
            start, size, obj = int(m.group(1), 16), int(m.group(2), 16), m.group(4)
            if obj in out[sec]:  # several contributions (should not happen): merge
                a, s = out[sec][obj]
                start, size = min(a, start), max(a + s, start + size) - min(a, start)
            out[sec][obj] = (start, size)
    return out


class Side:
    """One linked module: section data, relocations, and an address -> unit mapping."""

    def __init__(self, plf, unit_ranges):
        self.elf = Elf(plf)
        self.data = {}
        self.relocs = {}
        for s in SECTIONS:
            sec = self.elf.section(s)
            self.data[s] = self.elf.data(sec) if sec else b""
            rl = {}
            for off, typ, sym, add in self.elf.relocs(s):
                if sym.shndx == 0:
                    tgt = ("import", sym.name, add)
                else:
                    tgt = (sym.secname, sym.value + add)
                rl[off] = (typ, tgt)
            self.relocs[s] = rl
        self.roffs = {s: sorted(self.relocs[s]) for s in SECTIONS}
        self.unit_ranges = unit_ranges  # {section: [(start, end, unit)]} sorted
        self.symname = {}
        self.syms = defaultdict(list)  # section -> [(addr, size, name)] (functions and objects)
        for y in self.elf.symbols:
            if y.secname and y.name and y.bind in (1, 2):
                self.symname.setdefault((y.secname, y.value), y.name)
            if y.secname in SECTIONS and y.name and y.type in (1, 2):
                self.syms[y.secname].append((y.value, y.size, y.name))
        for v in self.syms.values():
            v.sort()

    def objs(self, sec, a, b):
        """symbols inside [a, b), section-relative to a; static initializers renamed SINIT"""
        out = []
        lst = self.syms.get(sec, [])
        i = bisect.bisect_left(lst, (a,))
        for addr, size, name in lst[i:]:
            if addr >= b:
                break
            if True:
                if name.startswith("__sinit_") or (name.startswith("fn_1_") and sec == ".text"):
                    name = "SINIT"
                out.append((addr - a, size, name))
        return out

    def reloc_sig(self, sec, a, b, unit=None):
        return [(off - a, self.relocs[sec][off][0], self.norm(self.relocs[sec][off][1], unit))
                for off in self.in_range(sec, a, b)]

    def in_range(self, sec, a, b):
        lst = self.roffs[sec]
        return lst[bisect.bisect_left(lst, a):bisect.bisect_left(lst, b)]

    def masked(self, sec, a, b):
        """section bytes [a, b) with every relocated field zeroed"""
        d = bytearray(self.data[sec][a:b])
        for off in self.in_range(sec, a, b):
            typ = self.relocs[sec][off][0]
            if True:
                o = off - a
                if typ in (4, 5, 6):            # ADDR16_LO / HI / HA
                    d[o:o + 2] = b"\0\0"
                elif typ in (10, 11):           # REL24 / REL14 (keep the opcode bits)
                    d[o] &= 0xFC
                    d[o + 1:o + 4] = b"\0\0\0"
                    if typ == 11:
                        d[o + 2] &= 0
                else:                           # ADDR32 and anything else: whole word
                    d[o:o + 4] = b"\0\0\0\0"
        return bytes(d)

    def unit_at(self, sec, addr):
        lst = self.unit_ranges.get(sec, [])
        lo, hi = 0, len(lst) - 1
        while lo <= hi:
            mid = (lo + hi) // 2
            a, b, u = lst[mid]
            if addr < a:
                hi = mid - 1
            elif addr >= b:
                lo = mid + 1
            else:
                return u, addr - a
        return None, addr

    ANON = re.compile(r"^(lbl_|@\d+$|jumptable_|gap_|fn_1_|__sinit_|\.L)")

    def norm(self, tgt, unit=None):
        """relocation target identity; a named target inside `unit` also keeps its offset
        (an intra-unit reference must land at the same place, e.g. reordered weak functions)"""
        if tgt[0] == "import":
            return ("sym", tgt[1], tgt[2])
        sec, addr = tgt
        name = self.symname.get((sec, addr))
        u, off = self.unit_at(sec, addr)
        if name and not self.ANON.match(name):
            return ("sym", name, off if (unit is not None and u == unit) else None)
        return (sec, u, off)


ANON_DATA = re.compile(r"^(lbl_|@\d+$|jumptable_|gap_)")


def diagnose(res, u, O, N, ours_span):
    """function-level (.text) and object-level (data) details for the worklist"""
    oa, ob = u["ranges"].get(".text", (0, 0))
    na, nb = ours_span.get((".text", u["name"]), (0, 0))
    of = O.objs(".text", oa, ob)
    nf = N.objs(".text", na, nb)
    on = [x[2] for x in of]
    nn = [x[2] for x in nf]
    so, sn = set(on), set(nn)
    res["fn_extra"] = [x for x in nn if x not in so]
    res["fn_missing"] = [x for x in on if x not in sn]
    common_o = [x for x in on if x in sn]
    common_n = [x for x in nn if x in so]
    res["fn_order_differs"] = common_o != common_n
    if res["fn_order_differs"]:
        moved = {a for a, b in zip(common_o, common_n) if a != b}
        res["fn_order_kind"] = ("basecast" if all("17SCR2CPP_BaseModel" in m for m in moved) else
                                "cast" if all(m.startswith("Cast_") for m in moved) else "other")
    od = {x[2]: x for x in of}
    nd = {x[2]: x for x in nf}
    code, rel, size = [], [], []
    for name in common_o:
        a1, s1, _ = od[name]
        a2, s2, _ = nd[name]
        if s1 != s2:
            size.append(name)
            continue
        if O.masked(".text", oa + a1, oa + a1 + s1) != N.masked(".text", na + a2, na + a2 + s2):
            code.append(name)
            continue
        r1 = [(o, t, g) for o, t, g in O.reloc_sig(".text", oa + a1, oa + a1 + s1, u["name"])]
        r2 = [(o, t, g) for o, t, g in N.reloc_sig(".text", na + a2, na + a2 + s2, u["name"])]
        if r1 != r2:
            if len(r1) == len(r2):
                diffs = [(x[0], x[2], y[2]) for x, y in zip(r1, r2) if x != y]
            else:
                diffs = [(-1, f"{len(r1)} relocs", f"{len(r2)} relocs")]
            rel.append((name, diffs))
    res["fn_size_differs"] = size
    res["fn_code_differs"] = code
    res["fn_reloc_differs"] = rel
    # data objects (named only: vtables, merged float constants, named statics)
    for sec in (".rodata", ".data", ".bss"):
        oa, ob = u["ranges"].get(sec, (0, 0))
        na, nb = ours_span.get((sec, u["name"]), (0, 0))
        on = {x[2]: x for x in O.objs(sec, oa, ob) if not ANON_DATA.match(x[2])}
        nn = {x[2]: x for x in N.objs(sec, na, nb) if not ANON_DATA.match(x[2])}
        res[f"{sec}_extra"] = sorted(set(nn) - set(on))
        res[f"{sec}_missing"] = sorted(set(on) - set(nn))
        res[f"{sec}_anon_orig"] = sum(1 for x in O.objs(sec, oa, ob) if ANON_DATA.match(x[2]))
        res[f"{sec}_anon_ours"] = sum(1 for x in N.objs(sec, na, nb) if ANON_DATA.match(x[2]))
        if sec == ".data":
            vt = []
            for name in sorted(set(on) & set(nn)):
                a1, s1, _ = on[name]
                a2, s2, _ = nn[name]
                r1 = [(o, g) for o, t, g in O.reloc_sig(sec, oa + a1, oa + a1 + s1, u["name"])]
                r2 = [(o, g) for o, t, g in N.reloc_sig(sec, na + a2, na + a2 + s2, u["name"])]
                if r1 != r2 or s1 != s2:
                    d1, d2 = dict(r1), dict(r2)
                    slots = []
                    for o in sorted(set(d1) | set(d2)):
                        x, y = d1.get(o), d2.get(o)
                        if x != y:
                            slots.append((o, x[1] if x and x[0] == "sym" else (str(x) if x else None),
                                          y[1] if y and y[0] == "sym" else (str(y) if y else None)))
                    vt.append((name, s1, s2, slots))
            res["vtable_differs"] = vt


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--orig", default="build/relink/orig.plf")
    ap.add_argument("--plf", default="build/RD2E41/Ai2CppWiiFinal/Ai2CppWiiFinal.plf")
    ap.add_argument("--map", default="build/RD2E41/Ai2CppWiiFinal/Ai2CppWiiFinal.plf.MAP")
    ap.add_argument("--splits", default="config/RD2E41/Ai2CppWiiFinal/splits.txt")
    ap.add_argument("--rso", default="build/RD2E41/Ai2CppWiiFinal/Ai2CppWiiFinal.rso")
    ap.add_argument("--orig-rso", default="orig/RD2E41/files/Ai2CppWiiFinal.rso")
    ap.add_argument("--json", default="build/relink/compare.json")
    ap.add_argument("--matching-out", default=None, help="write identical unit names here")
    args = ap.parse_args()

    units = load_splits(args.splits)
    mp = load_map(args.map)
    names = [u["name"] for u in units]

    orig_ranges = defaultdict(list)
    ours_ranges = defaultdict(list)
    for u in units:
        obj = Path(u["name"]).stem + ".o"
        for s in SECTIONS:
            if s in u["ranges"]:
                a, b = u["ranges"][s]
                orig_ranges[s].append((a, b, u["name"]))
            if obj in mp.get(s, {}):
                a, n = mp[s][obj]
                ours_ranges[s].append((a, a + n, u["name"]))
    for d in (orig_ranges, ours_ranges):
        for s in d:
            d[s].sort()
    # our ranges end where the next contribution starts (alignment fill belongs to the unit,
    # exactly like the split ranges of the original)
    our_sec_size = {s: (sec["size"] if sec else 0) for s in SECTIONS
                    for sec in [Elf(args.plf).section(s)]}
    ours_span = {}
    for s, lst in ours_ranges.items():
        for k, (a, b, n) in enumerate(lst):
            nb = lst[k + 1][0] if k + 1 < len(lst) else max(b, our_sec_size.get(s, b))
            lst[k] = (a, nb, n)
            ours_span[(s, n)] = (a, nb)
    O = Side(args.orig, orig_ranges)
    N = Side(args.plf, ours_ranges)

    results = []
    for u in units:
        obj = Path(u["name"]).stem + ".o"
        linked = any(obj in mp.get(s, {}) for s in SECTIONS)
        res = dict(unit=u["name"], status="identical", problems=[], sizes={})
        if not linked:
            res["status"] = "missing"
            res["problems"].append("not linked from source")
            results.append(res)
            continue
        for s in SECTIONS:
            oa, ob = u["ranges"].get(s, (0, 0))
            na, nb = ours_span.get((s, u["name"]), (0, 0))
            nn = nb - na
            osz, nsz = ob - oa, nn
            res["sizes"][s] = (osz, nsz)
            if osz != nsz:
                res["problems"].append(f"{s} size {osz:#x} -> {nsz:#x} ({nsz - osz:+#x})")
                continue
            if s == ".bss" or osz == 0:
                continue
            obytes = O.masked(s, oa, ob)
            nbytes = N.masked(s, na, na + nn)
            if obytes != nbytes:
                i = next(k for k in range(osz) if obytes[k] != nbytes[k])
                ndiff = sum(1 for k in range(0, osz, 4) if obytes[k:k + 4] != nbytes[k:k + 4])
                res["problems"].append(f"{s} bytes differ ({ndiff} words, first at +{i:#x} = {oa + i:#x})")
                continue
            # relocations
            bad = []
            ork = {off - oa: O.relocs[s][off] for off in O.in_range(s, oa, ob)}
            nrk = {off - na: N.relocs[s][off] for off in N.in_range(s, na, na + nn)}
            for off in sorted(set(ork) | set(nrk)):
                ov, nv = ork.get(off), nrk.get(off)
                if ov is None or nv is None or ov[0] != nv[0] or O.norm(ov[1], u["name"]) != N.norm(nv[1], u["name"]):
                    bad.append(off)
            if bad:
                off = bad[0]
                ov, nv = ork.get(off), nrk.get(off)

                def show(side, v):
                    if v is None:
                        return "-"
                    t = v[1]
                    if t[0] == "import":
                        return t[1]
                    return side.symname.get(t, "") + str(side.norm(t, u["name"]))
                res["problems"].append(f"{s} relocs differ ({len(bad)}), first at +{off:#x}: "
                                       f"{show(O, ov)} -> {show(N, nv)}")
        diagnose(res, u, O, N, ours_span)
        if res["problems"]:
            p = res["problems"][0]
            res["status"] = ("size" if " size " in p else
                             ("code" if p.startswith(".text bytes") else
                              "code-reloc" if p.startswith(".text relocs") else
                              "bss" if p.startswith(".bss") else
                              "data-reloc" if "relocs" in p else "data"))
        results.append(res)

    from collections import Counter
    c = Counter(r["status"] for r in results)
    whole = {}
    for s in SECTIONS:
        osec, nsec = O.elf.section(s), N.elf.section(s)
        whole[s] = (osec["size"] if osec else 0, nsec["size"] if nsec else 0)
    sha = {}
    for k, p in (("ours", args.rso), ("orig", args.orig_rso)):
        try:
            sha[k] = hashlib.sha1(open(p, "rb").read()).hexdigest()
        except OSError:
            sha[k] = None
    summary = dict(units=len(results), by_status=dict(c), sections=whole, rso_sha1=sha,
                   rso_identical=sha["ours"] == sha["orig"])
    json.dump(dict(summary=summary, units=results), open(args.json, "w"), indent=1)
    print(f"units {len(results)}: " + ", ".join(f"{k} {v}" for k, v in c.most_common()))
    for s, (a, b) in whole.items():
        print(f"  {s:8} orig {a:#9x}  ours {b:#9x}  ({b - a:+#x})")
    print(f"  RSO sha1 {'IDENTICAL' if summary['rso_identical'] else 'differs'} ({sha['ours']})")
    if args.matching_out:
        ident = [r["unit"] for r in results if r["status"] == "identical"]
        Path(args.matching_out).write_text(
            "# Units proven byte-identical to the original INCLUDING data and relocations\n"
            "# (tools/relink/compare.py). configure.py links them from source as Matching.\n"
            + "".join(f"{n}\n" for n in ident), encoding="utf-8")


if __name__ == "__main__":
    main()
