#!/usr/bin/env python3
"""enccheck: check the translator's operand-order table against the original binary.

The order in which CodeWarrior's assembler takes the operands of an instruction (`ps_sum0 fD, fA, fC, fB`,
`ps_madds0 fD, fA, fC, fB`, `ps_sel fD, fA, fC, fB`, ...) is what decides the meaning of a line of asm, and
it is easy to remember wrong. The semantics in gekko.h are written in terms of the instruction FIELDS
(A, B, C, D, as Dolphin's interpreter reads them from the instruction word), so the one thing that has to
be right on top of that is the table `translate.FIELDS`: which written operand goes to which field.

This tool tests that table without trusting anybody's memory. The asm in the sources was assembled into
the original program, so for every asm function or block it

  1. finds the function in orig/*/sys/main.dol through config/*/symbols.txt,
  2. decodes the instruction words (primary opcode, extended opcode and the register fields only),
  3. looks for the place where the mnemonics of the block occur in the same order (the compiler may put a
     few instructions of its own between the lines of a block that sits inside a C++ function),
  4. and binds every written operand to the field value the table says it goes to. A physical register
     (`f5`, `r3`, `cr1`) must equal the field; a register variable must be bound to the same register
     every time it is used in the block.

A wrong table shows up as a conflict (a variable that would have to be in two registers at once, or `f5`
written where the binary has `f2`). A block of a function that does not match the original yet (the source
keeps a variable in another register, loads through another base) shows up the same way, so such blocks
are listed as DIFFERS with the first conflicts, and counted apart from the blocks that agree.

A block that agrees with the table proves something about an operand order only if the other order would
NOT agree: `ps_merge10 x, t, t` says nothing about which of the last two operands is A. So for every
confirmed block the tool also swaps each pair of register operands of each mnemonic in the table and looks
whether the block still fits. A swap that no block rejects is reported as "not pinned": that order rests
on the instruction being of the same form as its pinned siblings, not on evidence from this program.

    python tools/pscheck/enccheck.py                   all asm of src/LyN/MTH and src/LyN/math
    python tools/pscheck/enccheck.py FILE.cpp ...      these files
    python tools/pscheck/enccheck.py -v                also list every block and where it was found

Exit code 1 when a mnemonic occurs only in blocks that differ (the table then has no support for it).
Read-only: nothing is built or modified.
"""
import argparse
import collections
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE))

import cwasm          # noqa: E402
import translate      # noqa: E402


# ---------------------------------------------------------------------------------------------------
# The original program
# ---------------------------------------------------------------------------------------------------

class Dol:
    """Code of the original main.dol, addressed by symbol name."""

    def __init__(self):
        sym_files = sorted((ROOT / "config").glob("*/symbols.txt"))
        dol_files = sorted((ROOT / "orig").glob("*/sys/main.dol"))
        if not sym_files or not dol_files:
            raise SystemExit("enccheck: config/*/symbols.txt or orig/*/sys/main.dol not found")
        self.functions = {}         # symbol name -> (address, size)
        self.by_base = collections.defaultdict(list)
        pattern = re.compile(r"^(\S+) = \.(?:text|init):0x([0-9A-Fa-f]+);.*?type:function(?:.*?size:0x([0-9A-Fa-f]+))?")
        with open(sym_files[0], encoding="utf-8", errors="replace") as f:
            for line in f:
                m = pattern.match(line)
                if m and m.group(3):
                    name = m.group(1)
                    self.functions[name] = (int(m.group(2), 16), int(m.group(3), 16))
                    self.by_base[name.split("__")[0]].append(name)
        data = dol_files[0].read_bytes()
        offs = struct.unpack(">18I", data[0x00:0x48])
        addrs = struct.unpack(">18I", data[0x48:0x90])
        sizes = struct.unpack(">18I", data[0x90:0xD8])
        self.sections = [(a, s, o) for o, a, s in zip(offs, addrs, sizes) if s]
        self.data = data

    def find(self, source_name):
        """Symbols that can be the function `name` or `Class::name` of a source file (mangled names:
        `name__F<args>` for a free function, `name__<len><Class>F<args>` for a member)."""
        if source_name in self.functions:
            return [source_name]
        parts = source_name.split("::")
        cands = self.by_base.get(parts[-1], [])
        if len(parts) > 1:
            cls = parts[-2]
            cands = [c for c in cands if re.match(r"^%s__%d%sC?F" % (re.escape(parts[-1]), len(cls), re.escape(cls)), c)]
        else:
            cands = [c for c in cands if re.match(r"^%s(__F|$)" % re.escape(parts[-1]), c)]
        return cands

    def words(self, symbol):
        """(address, [instruction words]) of a function symbol."""
        addr, size = self.functions[symbol]
        for a, s, o in self.sections:
            if a <= addr and addr + size <= a + s:
                raw = self.data[o + addr - a:o + addr - a + size]
                return addr, list(struct.unpack(">%dI" % (len(raw) // 4), raw))
        return addr, []


# ---------------------------------------------------------------------------------------------------
# Decoding (only what the engine math asm uses; anything else decodes to None)
# ---------------------------------------------------------------------------------------------------

def _bits(word, first, last):
    """Bits first..last of a word, numbered as in the PowerPC manuals (bit 0 = most significant)."""
    return (word >> (31 - last)) & ((1 << (last - first + 1)) - 1)


# primary opcode 4, extended opcode in bits 26-30 (A form): fields D, A, B, C all present
_PS_A = {10: "ps_sum0", 11: "ps_sum1", 12: "ps_muls0", 13: "ps_muls1", 14: "ps_madds0", 15: "ps_madds1",
         18: "ps_div", 20: "ps_sub", 21: "ps_add", 23: "ps_sel", 24: "ps_res", 25: "ps_mul", 26: "ps_rsqrte",
         28: "ps_msub", 29: "ps_madd", 30: "ps_nmsub", 31: "ps_nmadd"}
# primary opcode 4, extended opcode in bits 21-30 (X form)
_PS_X = {40: "ps_neg", 72: "ps_mr", 136: "ps_nabs", 264: "ps_abs",
         528: "ps_merge00", 560: "ps_merge01", 592: "ps_merge10", 624: "ps_merge11"}
_PS_CMP = {0: "ps_cmpu0", 32: "ps_cmpo0", 64: "ps_cmpu1", 96: "ps_cmpo1"}
_FP59 = {18: "fdivs", 20: "fsubs", 21: "fadds", 24: "fres", 25: "fmuls", 28: "fmsubs", 29: "fmadds",
         30: "fnmsubs", 31: "fnmadds"}
_FP63_A = {18: "fdiv", 20: "fsub", 21: "fadd", 23: "fsel", 25: "fmul", 26: "frsqrte", 28: "fmsub",
           29: "fmadd", 30: "fnmsub", 31: "fnmadd"}
_FP63_X = {12: "frsp", 40: "fneg", 72: "fmr", 136: "fnabs", 264: "fabs"}
_FP63_CMP = {0: "fcmpu", 32: "fcmpo"}


def decode(word):
    """(mnemonic, fields) of an instruction word, or None. `fields` maps a field letter to its value:
    D A B C (register numbers), W I (psq), F (CR field of a compare)."""
    op = _bits(word, 0, 5)
    d, a, b, c = _bits(word, 6, 10), _bits(word, 11, 15), _bits(word, 16, 20), _bits(word, 21, 25)
    if _bits(word, 31, 31) and op in (4, 59, 63):
        return None                                     # record form: not used, not modelled
    if op == 4:
        x5, x10 = _bits(word, 26, 30), _bits(word, 21, 30)
        if x10 in _PS_CMP:
            return _PS_CMP[x10], {"F": _bits(word, 6, 8), "A": a, "B": b}
        if x10 in _PS_X:
            return _PS_X[x10], {"D": d, "A": a, "B": b}
        if x5 in _PS_A:
            return _PS_A[x5], {"D": d, "A": a, "B": b, "C": c}
        return None
    if op in (56, 60):
        return ("psq_l" if op == 56 else "psq_st"), {"D": d, "A": a, "W": _bits(word, 16, 16), "I": _bits(word, 17, 19)}
    if op in (48, 52):
        return ("lfs" if op == 48 else "stfs"), {"D": d, "A": a}
    if op == 59:
        x5 = _bits(word, 26, 30)
        if x5 in _FP59:
            return _FP59[x5], {"D": d, "A": a, "B": b, "C": c}
        return None
    if op == 63:
        x5, x10 = _bits(word, 26, 30), _bits(word, 21, 30)
        if x10 in _FP63_CMP:
            return _FP63_CMP[x10], {"F": _bits(word, 6, 8), "A": a, "B": b}
        if x10 in _FP63_X:
            return _FP63_X[x10], {"D": d, "A": a, "B": b}
        if x5 in _FP63_A:
            return _FP63_A[x5], {"D": d, "A": a, "B": b, "C": c}
        return None
    return None


# ---------------------------------------------------------------------------------------------------
# Matching a block of source asm against decoded words
# ---------------------------------------------------------------------------------------------------

_REG = re.compile(r"^(f|r|cr)(\d+)$")


def _bind(ins, fields, env):
    """Bind the operands of one source instruction to the fields of a decoded word.

    Returns a list of conflict descriptions (empty when everything agrees). `env` maps a register
    variable to the register number it was first seen in and is updated."""
    spec = translate.FIELDS[ins.mnemonic]
    ops = list(ins.operands)
    problems = []
    if ins.mnemonic in translate.COMPARES and len(ops) == 2:
        ops = ["cr0"] + ops
    if len(ops) != len(spec):
        return ["operand count"]
    for letter, op in zip(spec, ops):
        if letter in "WI":
            if int(op, 0) != fields[letter]:
                problems.append("%s field is %d, source says %s" % (letter, fields[letter], op))
            continue
        if letter == "M":
            m = re.match(r"^(.*)\(\s*(" + cwasm.IDENT + r")\s*\)$", op, re.S)
            if not m:
                continue                                # bare symbol: the base register is the linker's business
            op, letter = m.group(2), "A"
        value = fields["D" if letter == "S" else letter]
        m = _REG.match(op)
        if m:
            if int(m.group(2)) != value:
                problems.append("operand '%s' is field %s, but the binary has %d there" % (op, letter, value))
        else:
            seen = env.setdefault(op, value)
            if seen != value:
                problems.append("variable '%s' is field %s = %d here, but it was register %d before"
                                % (op, letter, value, seen))
    return problems


MAX_GAP = 8        # words the compiler may put between two instructions of a block (constant loads, moves)


def match_block(instructions, decoded):
    """Place the checkable instructions of a block on the decoded words of the function: in order, each
    on a word with the same mnemonic, with at most MAX_GAP other words in between (inside a C++ function
    the compiler puts its own loads and moves between the lines of an asm block; an `asm` function is
    assembled as written, so there the gap is only what this decoder does not know: la, li, branches).

    Returns (position of the first instruction, conflicts). A placement without conflicts is searched
    with backtracking; when there is none, the conflicts of the nearest-word placement are returned.
    (None, None) when the mnemonics do not occur in this order at all."""
    seq = [i for i in instructions if i.mnemonic in translate.FIELDS]
    if not seq:
        return None, None
    n = len(decoded)
    budget = [200000]

    def place(k, pos, env):
        """Position list for seq[k:] starting the search at word `pos`, or None."""
        if k == len(seq):
            return []
        last = n if k == 0 else min(n, pos + MAX_GAP + 1)
        for w in range(pos, last):
            budget[0] -= 1
            if budget[0] < 0:
                return None
            dec = decoded[w]
            if dec is None or dec[0] != seq[k].mnemonic:
                continue
            trial = dict(env)
            if _bind(seq[k], dec[1], trial):
                continue
            rest = place(k + 1, w + 1, trial)
            if rest is not None:
                return [w] + rest
        return None

    found = place(0, 0, {})
    if found is not None:
        return found[0], []
    # no consistent placement: describe the nearest one
    best = (None, None)
    for start in range(n):
        if decoded[start] is None or decoded[start][0] != seq[0].mnemonic:
            continue
        env, conflicts, pos, ok = {}, [], start, True
        for ins in seq:
            while pos < n and (decoded[pos] is None or decoded[pos][0] != ins.mnemonic):
                pos += 1
            if pos >= n:
                ok = False
                break
            conflicts += ["%s: %s" % (ins.text, p) for p in _bind(ins, decoded[pos][1], env)]
            pos += 1
        if ok and (best[0] is None or len(conflicts) < len(best[1])):
            best = (start, conflicts)
    return best


def check_file(path, dol, verbose, stats):
    text = Path(path).read_text(encoding="utf-8", errors="replace")
    clean = cwasm.select_side(cwasm.strip_comments(text), True)
    macros = {u.name: u for u in cwasm.inventory(text, paired_only=False) if u.kind == "macro"}
    functions = cwasm.find_functions(clean)
    bad = 0
    for fn in functions:
        if fn.whole_asm:
            blocks = [(fn.line, cwasm.parse_asm(clean[fn.body_start + 1:fn.end - 1]))]
        else:
            blocks = [(b.line, cwasm.parse_asm(b.body)) for b in cwasm.find_asm_blocks(clean, fn.body_start, fn.end)]
            body = clean[fn.body_start:fn.end]
            for name, unit in macros.items():
                if re.search(r"(?<![\w$])%s\s*\(" % re.escape(name), body):
                    blocks += [(unit.line, b) for b in unit.blocks]
        if not blocks:
            continue
        symbols = dol.find(fn.name)
        if len(symbols) != 1:
            stats["functions without a unique symbol"] += 1
            if verbose:
                print("  ?  %s: %s" % (fn.name, "no symbol" if not symbols else "%d symbols" % len(symbols)))
            continue
        addr, words = dol.words(symbols[0])
        decoded = [decode(w) for w in words]
        for line, instructions in blocks:
            start, conflicts = match_block(instructions, decoded)
            n = sum(1 for i in instructions if i.mnemonic in translate.FIELDS)
            if n == 0:
                continue
            if start is None:
                stats["blocks not found in the binary"] += 1
                if verbose:
                    print("  -  %s line %d: mnemonic sequence not found in %s" % (fn.name, line, symbols[0]))
                continue
            if conflicts:
                stats["blocks that differ from the binary"] += 1
                print("  DIFFERS %s:%d %s (at 0x%08X)" % (Path(path).name, line, fn.name, addr + 4 * start))
                for c in conflicts[:6]:
                    print("      " + c)
                for c in conflicts:
                    stats["differs " + c.split()[0]] += 1
                continue
            stats["blocks confirmed"] += 1
            stats["instructions confirmed"] += n
            for mn in sorted({i.mnemonic for i in instructions if i.mnemonic in translate.FIELDS}):
                stats["mnemonic " + mn] += 1
                good = translate.FIELDS[mn]
                regs = [k for k, letter in enumerate(good) if letter in "DSABCF"]
                for x in range(len(regs)):
                    for y in range(x + 1, len(regs)):
                        i, j = regs[x], regs[y]
                        swapped = list(good)
                        swapped[i], swapped[j] = swapped[j], swapped[i]
                        translate.FIELDS[mn] = "".join(swapped)
                        try:
                            _start, c2 = match_block(instructions, decoded)
                        finally:
                            translate.FIELDS[mn] = good
                        stats["swap %s %d %d" % (mn, i, j)] += 0
                        if c2 is None or c2:
                            stats["swap %s %d %d" % (mn, i, j)] += 1
            if verbose:
                print("  ok %s line %d: %d instructions at 0x%08X" % (fn.name, line, n, addr + 4 * start))
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", help="source files (default: src/LyN/MTH and src/LyN/math)")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    files = [Path(f) for f in args.files]
    if not files:
        for d in (ROOT / "src" / "LyN" / "MTH", ROOT / "src" / "LyN" / "math"):
            files += sorted(d.glob("*.cpp"))
    dol = Dol()
    stats = collections.Counter()
    bad = 0
    for f in files:
        if verbose_header(f, args.verbose):
            pass
        bad += check_file(f, dol, args.verbose, stats)
    print()
    for key in ("blocks confirmed", "instructions confirmed", "blocks that differ from the binary", "blocks not found in the binary",
                "functions without a unique symbol"):
        print("%-36s %d" % (key, stats[key]))
    seen = sorted(k[9:] for k in stats if k.startswith("mnemonic "))
    print()
    print("written operand order, per mnemonic (blocks that agree; blocks that reject each swap of two operands):")
    unpinned = []
    for mn in seen:
        fields = translate.FIELDS[mn]
        swaps = []
        for key in sorted(k for k in stats if k.startswith("swap %s " % mn)):
            _w, _m, i, j = key.split()
            swaps.append("%s<->%s %d" % (fields[int(i)], fields[int(j)], stats[key]))
            if stats[key] == 0:
                unpinned.append("%s (%s<->%s)" % (mn, fields[int(i)], fields[int(j)]))
        print("  %-11s %-5s %4d   %s" % (mn, fields, stats["mnemonic " + mn], ", ".join(swaps)))
    print("NOT PINNED by any block (the two operands are always the same register in the sources): "
          + (", ".join(unpinned) or "none"))
    suspect = sorted(k[8:] for k in stats if k.startswith("differs ") and k[8:] not in seen)
    if suspect:
        bad += 1
        print("SUSPECT: used only in blocks that differ from the binary, so the table has no support for: "
              + ", ".join(suspect))
    never = sorted(set(translate.FIELDS) - set(seen))
    print("in the table but not used by a confirmed block (same form as a checked sibling, no evidence here): "
          + (", ".join(never) or "none"))
    return 1 if bad else 0


def verbose_header(path, verbose):
    if verbose:
        print(path)
    return verbose


if __name__ == "__main__":
    sys.exit(main())
