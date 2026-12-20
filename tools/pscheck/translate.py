"""CodeWarrior inline PowerPC assembly -> C++ that runs it on the host through the model in gekko.h.

`translate_source(text)` takes a comment-stripped source text with the `__MWERKS__` side selected and
returns the same text with

  * every `asm { ... }` statement replaced by a block of `gekko::` calls,
  * every `asm T f(...) { nofralloc ... }` function replaced by an ordinary C++ function that runs its
    instructions on a `gekko::Frame`,
  * `register float` / `register double` variables turned into `gekko::RegF` / `gekko::RegD` (a
    register with both halves), and the other `register` keywords removed.

Line numbers are kept: a translated block sits on the line of the original `asm` keyword and is padded
with the newlines the original had.

Nothing is guessed. A mnemonic or operand form that is not in the table below makes the enclosing
function (or macro) "unsupported" with a reason; the caller must report such a function NOT CHECKED.

Supported instructions, with the operands in the order they are WRITTEN in the sources (the table
FIELDS below says which instruction field each written operand is; enccheck.py checks that table against
the original program):

    psq_l   fD, d(rA), W, 0          psq_st  fS, d(rA), W, 0        (GQR index 0 only)
    ps_add  ps_sub  ps_div           fD, fA, fB
    ps_mul  ps_muls0  ps_muls1       fD, fA, fC
    ps_madd ps_msub ps_nmadd ps_nmsub  fD, fA, fC, fB               (fD = fA*fC +/- fB)
    ps_madds0 ps_madds1              fD, fA, fC, fB
    ps_sum0 ps_sum1                  fD, fA, fC, fB                 (sum0: fD = (fA0 + fB1, fC1))
    ps_sel                           fD, fA, fC, fB                 (per half: fA >= 0 ? fC : fB)
    ps_merge00 ps_merge01 ps_merge10 ps_merge11   fD, fA, fB
    ps_mr ps_neg ps_abs ps_nabs      fD, fB
    ps_cmpu0 ps_cmpu1 ps_cmpo0 ps_cmpo1  [crN,] fA, fB
    lfs  fD, d(rA)                   stfs fS, d(rA)
    fmr fneg fabs fnabs frsp frsqrte fD, fB
    fadds fsubs fdivs fadd fsub fdiv fD, fA, fB
    fmuls fmul                       fD, fA, fC
    fmadds fmsubs fnmadds fnmsubs    fD, fA, fC, fB
    fsel                             fD, fA, fC, fB
    fcmpu fcmpo                      [crN,] fA, fB
    cror                             bD, bA, bB   (lt gt eq so un, or a bit number)
    b label;  blt ble beq bge bgt bne bso bns bun bnu  [crN,] label;  blr;  nofralloc
    li rD, imm;  mr rD, rS;  addi rD, rA, imm;  la rD, d(rA) | symbol(r2) | symbol
    ori oris rD, rS, imm;  cntlzw rD, rS;  lwz rD, d(rA);  stw rS, d(rA);  cmpwi cmplwi [crN,] rA, imm

Memory operands: `d(rN)`, `d(variable)`, `symbol(r2)`, `symbol(r13)` and a bare `symbol`.
Register operands: `fN`, `rN`, `crN` or the name of a C register variable.
"""
import re

import cwasm

REG_F = re.compile(r"^f([0-9]|[12][0-9]|3[01])$")
REG_R = re.compile(r"^r([0-9]|[12][0-9]|3[01])$")
REG_CR = re.compile(r"^cr([0-7])$")
NUMBER = re.compile(r"^[-+]?(0[xX][0-9A-Fa-f]+|\d+)$")
IDENT = re.compile(r"^" + cwasm.IDENT + r"$")
CR_BITS = {"lt": 0, "gt": 1, "eq": 2, "so": 3, "un": 3}

# Integer instructions: mnemonic -> operand pattern in written order.
# G: integer register written, g: integer register read, M: memory operand, I: immediate.
SIMPLE = {
    "li": "GI", "mr": "Gg", "addi": "GgI", "la": "GM", "ori": "GgI", "oris": "GgI", "cntlzw": "Gg",
    "lwz": "GM", "stw": "gM",
}
# Floating-point instructions: which instruction FIELD each written operand goes to, in the order
# CodeWarrior's assembler takes them. D = destination FPR, S = FPR to store (it sits in the D field),
# A / B / C = source FPRs, M = memory operand d(rA), W / I = the two numbers of psq_l / psq_st,
# F = condition register field (may be left out, then cr0).
# gekko.h states the semantics in terms of these fields, exactly as Dolphin's interpreter does, so this
# table is the only place where the written operand order matters. tools/pscheck/enccheck.py checks it
# against the instruction words of the original program.
FIELDS = {
    "psq_l": "DMWI", "psq_st": "SMWI", "lfs": "DM", "stfs": "SM",
    "ps_add": "DAB", "ps_sub": "DAB", "ps_div": "DAB",
    "ps_mul": "DAC", "ps_muls0": "DAC", "ps_muls1": "DAC",
    "ps_madd": "DACB", "ps_msub": "DACB", "ps_nmadd": "DACB", "ps_nmsub": "DACB",
    "ps_madds0": "DACB", "ps_madds1": "DACB",
    "ps_sum0": "DACB", "ps_sum1": "DACB", "ps_sel": "DACB",
    "ps_merge00": "DAB", "ps_merge01": "DAB", "ps_merge10": "DAB", "ps_merge11": "DAB",
    "ps_mr": "DB", "ps_neg": "DB", "ps_abs": "DB", "ps_nabs": "DB",
    "ps_cmpu0": "FAB", "ps_cmpu1": "FAB", "ps_cmpo0": "FAB", "ps_cmpo1": "FAB",
    "fmr": "DB", "fneg": "DB", "fabs": "DB", "fnabs": "DB", "frsp": "DB", "frsqrte": "DB",
    "fadds": "DAB", "fsubs": "DAB", "fdivs": "DAB", "fadd": "DAB", "fsub": "DAB", "fdiv": "DAB",
    "fmuls": "DAC", "fmul": "DAC",
    "fmadds": "DACB", "fmsubs": "DACB", "fnmadds": "DACB", "fnmsubs": "DACB", "fsel": "DACB",
    "fcmpu": "FAB", "fcmpo": "FAB",
}
CPP_NAME = {"fabs": "fabs_"}
COMPARES = {mn for mn, fields in FIELDS.items() if fields[0] == "F"}
INT_COMPARES = {"cmpwi", "cmplwi"}
BRANCHES = {"blt": (0, True), "bge": (0, False), "bgt": (1, True), "ble": (1, False),
            "beq": (2, True), "bne": (2, False), "bso": (3, True), "bns": (3, False),
            "bun": (3, True), "bnu": (3, False)}
# Known but deliberately not modelled, with the reason shown to the user.
REFUSED = {
    "mtspr": "writes a special-purpose register (the GQRs set the psq_l/psq_st quantisation)",
    "mfspr": "reads a special-purpose register",
    "ps_res": "hardware reciprocal estimate table is not modelled",
    "ps_rsqrte": "paired reciprocal square root estimate is not modelled",
    "fres": "hardware reciprocal estimate table is not modelled",
    "bl": "calls a function from inside the asm",
    "bctr": "indirect branch", "bctrl": "indirect call", "blrl": "indirect call",
    "lfd": "double load (the harness keeps data as 32-bit words)",
    "stfd": "double store (the harness keeps data as 32-bit words)",
    "psq_lx": "indexed paired load", "psq_stx": "indexed paired store",
    "psq_lu": "paired load with update", "psq_stu": "paired store with update",
    "lfsu": "load with update", "stfsu": "store with update", "lfsx": "indexed load", "stfsx": "indexed store",
}

SUPPORTED_MNEMONICS = sorted(set(SIMPLE) | set(FIELDS) | INT_COMPARES | set(BRANCHES) |
                             {"cror", "b", "blr", "nofralloc"})


class Unsupported(Exception):
    """Raised for assembly the translator does not model; the message is shown to the user."""


class AsmInfo:
    """What the translator learned about the assembly of one function or macro.

    unsupported  None, or the reason the asm could not be translated
    mnemonics    set of mnemonics used
    mem_bases    C variables used as base registers with a non-zero displacement: {name: max disp}
    phys_fpr_in  physical FP registers read before the asm wrote them (in text order)
    paired       True when a ps_*/psq_* instruction occurs
    """

    def __init__(self):
        self.unsupported = None
        self.mnemonics = set()
        self.mem_bases = {}
        self.phys_fpr_in = set()
        self.paired = False


class _Context:
    """Translation state of one function: which physical registers the asm has set so far."""

    def __init__(self, info, ret_stmt=None, gpr_defined=(), fpr_defined=()):
        self.info = info
        self.ret_stmt = ret_stmt            # C++ statement for `blr`, None inside an asm block
        self.gpr_defined = set(gpr_defined)
        self.fpr_defined = set(fpr_defined)
        self.cr_defined = set()
        self.block_id = 0


_block_counter = [0]


def _c_string(text):
    return '"' + text.replace("\\", "\\\\").replace('"', '\\"') + '"'


def _imm(op):
    if not NUMBER.match(op):
        raise Unsupported("immediate operand '%s' is not a plain number" % op)
    return str(int(op, 0))


def _fpr(op, ctx, write):
    m = REG_F.match(op)
    if m:
        n = int(m.group(1))
        if write:
            ctx.fpr_defined.add(n)
        elif n not in ctx.fpr_defined:
            ctx.info.phys_fpr_in.add(n)
        return "gk.f[%d]" % n
    if IDENT.match(op) and not REG_R.match(op):
        return op
    raise Unsupported("floating-point register operand '%s' not understood" % op)


def _gpr(op, ctx, write):
    m = REG_R.match(op)
    if m:
        n = int(m.group(1))
        if write:
            ctx.gpr_defined.add(n)
        elif n not in ctx.gpr_defined:
            raise Unsupported("reads r%d, which the asm never sets (it would hold whatever the compiler "
                              "left there)" % n)
        return "gk.r[%d]" % n
    if IDENT.match(op) and not REG_F.match(op):
        return op
    raise Unsupported("integer register operand '%s' not understood" % op)


def _mem(op, ctx):
    m = re.match(r"^(.*)\(\s*(" + cwasm.IDENT + r")\s*\)$", op, re.S)
    if not m:
        if IDENT.match(op) and not REG_F.match(op) and not REG_R.match(op):
            return "gekko::addr(%s)" % op                       # bare symbol: its address
        raise Unsupported("memory operand '%s' not understood" % op)
    disp, base = m.group(1).strip(), m.group(2)
    if base in ("r2", "r13"):
        if IDENT.match(disp):
            return "gekko::addr(%s)" % disp                     # small-data symbol
        raise Unsupported("memory operand '%s': only symbol(r2) / symbol(r13) are understood" % op)
    if disp == "":
        disp = "0"
    if not NUMBER.match(disp):
        raise Unsupported("displacement '%s' in '%s' is not a plain number" % (disp, op))
    value = int(disp, 0)
    if base == "r0":
        raise Unsupported("memory operand '%s' uses r0 as base (means zero)" % op)
    if REG_R.match(base):
        return "gekko::ea(%s, %d)" % (_gpr(base, ctx, False), value)
    if REG_F.match(base):
        raise Unsupported("memory operand '%s' uses a floating-point register as base" % op)
    ctx.info.mem_bases[base] = max(ctx.info.mem_bases.get(base, 0), abs(value))
    return "gekko::ea(%s, %d)" % (base, value)


def _cr_field(op):
    m = REG_CR.match(op)
    if not m:
        raise Unsupported("condition register field '%s' not understood" % op)
    return int(m.group(1))


def _cr_bit(op):
    if op in CR_BITS:
        return CR_BITS[op]
    if NUMBER.match(op) and 0 <= int(op, 0) < 32:
        return int(op, 0)
    raise Unsupported("condition register bit '%s' not understood" % op)


def _translate_instruction(ins, ctx, label_name):
    """C++ statement(s) for one instruction (labels are handled by the caller)."""
    mn = ins.mnemonic
    ops = ins.operands
    info = ctx.info
    info.mnemonics.add(mn)
    if cwasm.PS_MNEMONIC.match(mn):
        info.paired = True
    if mn.endswith("."):
        raise Unsupported("record form '%s' (updates CR1 from FPSCR, not modelled)" % mn)
    hint = ""
    if mn[-1] in "+-" and mn[:-1] in BRANCHES:
        mn, hint = mn[:-1], mn[-1]
    if mn in REFUSED:
        raise Unsupported("'%s': %s" % (ins.text, REFUSED[mn]))
    if mn == "nofralloc":
        return ""
    if mn in FIELDS and mn not in COMPARES:
        fields = FIELDS[mn]
        if len(ops) != len(fields):
            raise Unsupported("'%s': expected %d operands" % (ins.text, len(fields)))
        by_field = dict(zip(fields, ops))
        if "I" in by_field:
            w, gqr = _imm(by_field["W"]), _imm(by_field["I"])
            if gqr != "0":
                raise Unsupported("'%s': GQR%s is not modelled (only GQR0, an unscaled float, is)" % (ins.text, gqr))
            if w not in ("0", "1"):
                raise Unsupported("'%s': W must be 0 or 1" % ins.text)
        # the model takes its arguments by field: d (or s), a, b, c, memory, W.
        # Sources are translated before the destination, so that a register both read and written
        # counts as read before written.
        args = {}
        for letter in "SABC":
            if letter in by_field:
                args[letter] = _fpr(by_field[letter], ctx, False)
        if "M" in by_field:
            args["M"] = _mem(by_field["M"], ctx)
        if "D" in by_field:
            args["D"] = _fpr(by_field["D"], ctx, True)
        if "W" in by_field:
            args["W"] = _imm(by_field["W"])
        return "gekko::%s(%s);" % (CPP_NAME.get(mn, mn), ", ".join(args[k] for k in "DSABCMW" if k in args))
    if mn in SIMPLE:
        pattern = SIMPLE[mn]
        if len(ops) != len(pattern):
            raise Unsupported("'%s': expected %d operands" % (ins.text, len(pattern)))
        args = [None] * len(pattern)
        for pass_writes in (False, True):
            for k, (kind, op) in enumerate(zip(pattern, ops)):
                if kind == "g" and not pass_writes:
                    args[k] = _gpr(op, ctx, False)
                elif kind == "M" and not pass_writes:
                    args[k] = _mem(op, ctx)
                elif kind == "I" and not pass_writes:
                    args[k] = _imm(op)
                elif kind == "G" and pass_writes:
                    args[k] = _gpr(op, ctx, True)
        return "gekko::%s(%s);" % (mn, ", ".join(args))
    if mn in COMPARES or mn in INT_COMPARES:
        if len(ops) == 3:
            field = _cr_field(ops[0])
            ops = ops[1:]
        elif len(ops) == 2:
            field = 0
        else:
            raise Unsupported("'%s': expected [crN,] a, b" % ins.text)
        ctx.cr_defined.add(field)
        if mn in COMPARES:
            return "gekko::%s(gk.cr, %d, %s, %s);" % (mn, field, _fpr(ops[0], ctx, False), _fpr(ops[1], ctx, False))
        return "gekko::%s(gk.cr, %d, %s, %s);" % (mn, field, _gpr(ops[0], ctx, False), _imm(ops[1]))
    if mn == "cror":
        if len(ops) != 3:
            raise Unsupported("'%s': expected 3 operands" % ins.text)
        d, a, b = (_cr_bit(o) for o in ops)
        for bit in (a, b):
            if bit >> 2 not in ctx.cr_defined:
                raise Unsupported("'%s' reads cr%d, which the asm never sets" % (ins.text, bit >> 2))
        return "gekko::cror(gk.cr, %d, %d, %d);" % (d, a, b)
    if mn == "b":
        if len(ops) != 1 or not IDENT.match(ops[0]):
            raise Unsupported("'%s': branch target not understood" % ins.text)
        return "goto %s;" % label_name(ops[0])
    if mn in BRANCHES:
        bit, want = BRANCHES[mn]
        if len(ops) == 2:
            field = _cr_field(ops[0])
            target = ops[1]
        elif len(ops) == 1:
            field, target = 0, ops[0]
        else:
            raise Unsupported("'%s': expected [crN,] label" % ins.text)
        if not IDENT.match(target):
            raise Unsupported("'%s': branch target not understood" % ins.text)
        if field not in ctx.cr_defined:
            raise Unsupported("'%s' tests cr%d, which the asm never sets (set by compiled C code)" % (ins.text, field))
        return "if (gekko::crbit(gk.cr, %d) == %s) goto %s;" % (field * 4 + bit, "true" if want else "false",
                                                              label_name(target))
    if mn == "blr":
        if ctx.ret_stmt is None:
            raise Unsupported("'blr' inside an asm block of a C++ function")
        return ctx.ret_stmt
    raise Unsupported("instruction '%s' is not modelled" % ins.text)


def translate_instructions(instructions, ctx, first_line):
    """C++ text (one line) for a list of instructions. Raises Unsupported."""
    _block_counter[0] += 1
    block_id = _block_counter[0]
    defined = {i.label for i in instructions if i.label}

    def label_name(name):
        if name not in defined:
            raise Unsupported("branch to '%s', a label outside this asm" % name)
        return "gkL%d_%s" % (block_id, name)

    out = []
    for ins in instructions:
        if ins.label:
            out.append("%s: ;" % label_name(ins.label))
            continue
        stmt = _translate_instruction(ins, ctx, label_name)
        if stmt:
            out.append('gekko::at(%s); %s' % (_c_string("line %d: %s" % (first_line + ins.line, ins.text)), stmt))
    return " ".join(out)


# ---------------------------------------------------------------------------------------------------
# Whole files
# ---------------------------------------------------------------------------------------------------

_FLOAT_LITERAL = r"[-+]?(?:\d+\.?\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?)[fF]?"


def _rewrite_segment(text):
    """rewrite_register_variables for one scope (a function, or the text between two functions)."""
    names = set()

    def declare(m):
        kind = "gekko::RegF" if m.group(1) == "float" else "gekko::RegD"
        decl = m.group(2)
        for piece in cwasm.split_commas(decl):
            nm = re.match(r"\s*(" + cwasm.IDENT + r")", piece)
            if nm:
                names.add(nm.group(1))
        decl = re.sub(r"(=\s*)(" + _FLOAT_LITERAL + r")(\s*(?:,|$))", r"\1gekko::lit(\2)\3", decl)
        return "%s%s;" % (kind, decl)

    text = re.sub(r"\bregister\s+(float|double)\b(?!\s*[*&])([^;{}()]*(?:\([^;{}]*\))?[^;{}]*);", declare, text)
    # a `register float` PARAMETER: the asm names it like a register variable (only its ps0 is defined)
    def parameter(m):
        names.add(m.group(2))
        return "%s %s" % ("gekko::RegF" if m.group(1) == "float" else "gekko::RegD", m.group(2))

    text = re.sub(r"\bregister\s+(float|double)\s+(" + cwasm.IDENT + r")\s*(?=[,)])", parameter, text)
    text = re.sub(r"\bregister\s+", "", text)
    if names:
        assign = re.compile(r"(?<![.>\w])(" + "|".join(sorted(re.escape(n) for n in names)) + r")(\s*=\s*)(" +
                            _FLOAT_LITERAL + r")(\s*;)")
        text = assign.sub(r"\1\2gekko::lit(\3)\4", text)
    return text


def rewrite_register_variables(text):
    """`register float x` -> `gekko::RegF x`, `register double x` -> `gekko::RegD x`, other `register`
    keywords dropped, and floating constants assigned to such variables wrapped in gekko::lit()
    (a constant is loaded from memory: lfs fills both halves of the register).

    Done scope by scope (each function body, and the text between functions, where the macros are),
    so that a same-named plain variable of another function is left alone. Newlines are kept."""
    out = []
    pos = 0
    for fn in cwasm.find_functions(text):
        out.append(_rewrite_segment(text[pos:fn.start]))
        out.append(_rewrite_segment(text[fn.start:fn.end]))
        pos = fn.end
    out.append(_rewrite_segment(text[pos:]))
    return "".join(out)


class Translated:
    """Result of translate_source: the new text and what was learned per function and per macro.

    functions  {(name, line): AsmInfo} for every function that has assembly (its own blocks only)
    macros     {(name, line): AsmInfo} for every #define whose replacement has an asm block
    whole      {(name, line): Signature} of the whole-asm functions as they were declared
    """

    def __init__(self):
        self.text = ""
        self.functions = {}
        self.macros = {}
        self.whole = {}


def _whole_function(fn, clean, info, enum_names):
    """C++ definition for an `asm T f(...) { ... }` function. Raises Unsupported."""
    sig = cwasm.parse_signature(fn.header)
    if sig is None:
        raise Unsupported("function header not understood")
    if sig.is_member:
        raise Unsupported("whole-asm member function (this in r3) is not handled")
    setup = []
    param_types = []
    gpr, fpr = 3, 1
    gpr_defined, fpr_defined = set(), set()
    for p in sig.params:
        kind, _base = cwasm.classify_type(p.type, enum_names)
        if kind in ("float", "double"):
            if fpr > 8:
                raise Unsupported("more than 8 floating-point parameters")
            param_types.append("gekko::RegF" if kind == "float" else "gekko::RegD")
            setup.append("gk.f[%d] = %s;" % (fpr, p.name))
            fpr_defined.add(fpr)
            fpr += 1
        elif kind in ("int", "ptr", "ref"):
            if gpr > 10:
                raise Unsupported("more than 8 integer parameters")
            param_types.append(p.type)
            setup.append("gk.r[%d] = (gekko::uptr)%s%s;" % (gpr, "&" if kind == "ref" else "", p.name))
            gpr_defined.add(gpr)
            gpr += 1
        else:
            raise Unsupported("parameter '%s %s' is passed in a way the translator does not model" % (p.type, p.name))
    rkind, _ = cwasm.classify_type(sig.ret, enum_names)
    if rkind == "void":
        ret_type, ret_stmt = "void", "return;"
    elif rkind == "float":
        ret_type, ret_stmt = "gekko::RegF", "return gekko::RegF(gk.f[1]);"
    elif rkind == "double":
        ret_type, ret_stmt = "gekko::RegD", "return gekko::RegD(gk.f[1]);"
    elif rkind in ("int", "ptr"):
        ret_type, ret_stmt = sig.ret, "return (%s)gk.r[3];" % sig.ret
    else:
        raise Unsupported("return type '%s' is not handled" % sig.ret)
    ctx = _Context(info, ret_stmt, gpr_defined, fpr_defined)
    body_text = clean[fn.body_start + 1:fn.end - 1]
    first_line = clean.count("\n", 0, fn.body_start + 1) + 1
    instructions = cwasm.parse_asm(body_text)
    body = translate_instructions(instructions, ctx, first_line)
    if rkind in ("int", "ptr") and 3 not in ctx.gpr_defined:
        raise Unsupported("returns r3 but the asm never sets it")
    quals = [q for q in sig.qualifiers if q in ("static", "inline")]
    header = " ".join(quals + [sig.declaration(ret=ret_type, param_types=param_types)])
    return "%s { gekko::Frame gk; %s %s %s }" % (header, " ".join(setup), body, ret_stmt), sig


def enum_type_names(clean):
    """Names of the enum types a text defines (they are passed like integers)."""
    names = set()
    for m in re.finditer(r"\benum\s+(" + cwasm.IDENT + r")\s*\{", clean):
        names.add(m.group(1))
    return names


def translate_source(clean):
    """Translate every piece of assembly in a comment-stripped, side-selected source text."""
    result = Translated()
    enum_names = enum_type_names(clean)
    functions = cwasm.find_functions(clean)
    macros = cwasm.find_macros(clean)
    edits = []          # (start, end, replacement)

    def pad(original, replacement, in_macro):
        newlines = original.count("\n")
        return replacement + ("\\\n" if in_macro else "\n") * newlines

    def owner_of(pos):
        for fn in functions:
            if fn.start <= pos < fn.end:
                return fn
        return None

    contexts = {}
    for name, _repl, start, end, line in macros:
        blocks = cwasm.find_asm_blocks(clean, start, end)
        if not blocks:
            continue
        info = AsmInfo()
        result.macros[(name, line)] = info
        ctx = _Context(info)
        for b in blocks:
            try:
                code = translate_instructions(cwasm.parse_asm(b.body), ctx, b.line)
            except Unsupported as e:
                info.unsupported = info.unsupported or str(e)
                code = "gekko_unsupported_asm();"
            edits.append((b.start, b.end, pad(clean[b.start:b.end], "{ " + code + " }", True)))
    macro_ranges = [(s, e) for _n, _r, s, e, _l in macros]

    for fn in functions:
        key = (fn.name, fn.line)
        if fn.whole_asm:
            info = AsmInfo()
            result.functions[key] = info
            try:
                code, sig = _whole_function(fn, clean, info, enum_names)
                result.whole[key] = sig
            except Unsupported as e:
                info.unsupported = str(e)
                code = "/* %s: asm not translated */" % fn.name
            edits.append((fn.start, fn.end, pad(clean[fn.start:fn.end], code, False)))
            continue
        blocks = [b for b in cwasm.find_asm_blocks(clean, fn.body_start, fn.end)
                  if not any(s <= b.start < e for s, e in macro_ranges)]
        if not blocks:
            continue
        info = AsmInfo()
        result.functions[key] = info
        ctx = contexts.setdefault(key, _Context(info))
        for b in blocks:
            try:
                code = translate_instructions(cwasm.parse_asm(b.body), ctx, b.line)
            except Unsupported as e:
                info.unsupported = info.unsupported or str(e)
                code = "gekko_unsupported_asm();"
            edits.append((b.start, b.end, pad(clean[b.start:b.end], "{ " + code + " }", False)))

    # every function body gets a frame for the physical registers its asm (or an asm macro) names
    for fn in functions:
        if not fn.whole_asm:
            edits.append((fn.body_start + 1, fn.body_start + 1, " gekko::Frame gk; (void)gk;"))

    edits.sort(key=lambda e: (e[0], e[1]))
    out = []
    pos = 0
    for start, end, repl in edits:
        if start < pos:
            continue            # nested inside something already replaced (asm block of a whole-asm function)
        out.append(clean[pos:start])
        out.append(repl)
        pos = end
    out.append(clean[pos:])
    result.text = rewrite_register_variables("".join(out))
    return result
