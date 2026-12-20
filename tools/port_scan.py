#!/usr/bin/env python3
"""Inventory of 32-bit / PowerPC / CodeWarrior assumptions in the sources (GitHub issue #16).

A grep tool with a table of named patterns. It scans src/ and include/ and counts, per pattern, the
source lines that match. docs/PORT_ASSUMPTIONS.md explains every pattern and the replacement to use
in the native (x86-64 / ARM64) build.

    python tools/port_scan.py                 summary table (hits and files per pattern, split by area)
    python tools/port_scan.py --md            the same table as Markdown (pasted into the doc)
    python tools/port_scan.py --json          machine-readable (add --hits to include every hit)
    python tools/port_scan.py --list ID       every hit of one pattern as path:line: text
    python tools/port_scan.py --list ID --sample 30     30 evenly spaced hits (to check a regex)
    python tools/port_scan.py --distinct ID   the different matched texts of a pattern, with counts
    python tools/port_scan.py --pragmas       every #pragma that occurs, with its count and class
    python tools/port_scan.py --patterns      the pattern table (id, description, replacement, regex)
    python tools/port_scan.py --sdk ...       also scan the third-party trees src/sdk and include/sdk

How it counts
* One hit = one source line that matches (several matches on a line count once). "files" = files with
  at least one hit. For some patterns the tool also counts the different matched texts ("distinct",
  for example the number of different lbl_ symbols).
* Files are read as latin-1. Nothing is preprocessed: text inside `#if 0` and macro bodies is scanned
  like everything else, and a statement split over several lines is seen line by line.
* "code" patterns are matched on the text with // and /* */ comments blanked and the contents of
  string and character literals blanked, so a word in a comment or in a message is not a hit.
  "comment" patterns are matched on the comment text only, case-insensitively (the PORT NOTE style
  markers).
* Regex conventions of the table: `~` stands for optional spaces/tabs. A leading `\\b` (word start),
  `\\B` (inside an identifier), `\\w*` (rest of an identifier to the left) or `^~` (first thing on
  the line) is checked by the scanner, not by the regex, so that every regex starts with literal text
  and the scan stays fast. The patterns never use \\s, so a match never runs over a line end.
* Areas: scripts = src/Ai2CppWiiFinal, engine = src/LyN, magma = src/Magma, include = include/
  (without include/sdk), other = src/sdk and include/sdk (only with --sdk) plus the extra text files a
  pattern names itself (docs/FOLLOWUPS.txt for port-note).
"""

from __future__ import annotations

import argparse
import bisect
import json
import re
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

SCAN_DIRS = ("src", "include")
SDK_DIRS = ("src/sdk/", "include/sdk/")
SOURCE_EXT = {".c", ".cpp", ".cp", ".cc", ".cxx", ".h", ".hpp", ".hh", ".inc"}
AREAS = ("scripts", "engine", "magma", "include", "other")
AREA_PREFIX = (
    ("src/sdk/", "other"),
    ("include/sdk/", "other"),
    ("src/Ai2CppWiiFinal/", "scripts"),
    ("src/LyN/", "engine"),
    ("src/Magma/", "magma"),
    ("include/", "include"),
)

# ---------------------------------------------------------------------------------------------------
# Source views
# ---------------------------------------------------------------------------------------------------

# One token = a comment, a string literal or a character literal (whichever starts first).
TOKEN_RE = re.compile(
    rb"//[^\n]*"
    rb"|/\*.*?\*/"
    rb"|\"(?:\\.|[^\"\\\n])*\""
    rb"|'(?:\\.|[^'\\\n]){1,4}'",
    re.S)
KEEP_NEWLINES = bytes(10 if i == 10 else 32 for i in range(256))
SPACES = b" " * 4096
HASH_PRAGMA_RE = re.compile(r"#[ \t]*pragma[ \t]+([A-Za-z_]\w*)[ \t]*([^\n]*)")


class Source:
    """One file: raw text, code view (comments and literal contents blanked) and comment view
    (only the comments, lower-cased). All three have the same length, so offsets are shared."""
    __slots__ = ("rel", "area", "raw", "code", "comment", "_starts", "_pragmas", "cache")

    def __init__(self, rel: str, area: str, data: bytes, plain_text: bool = False):
        self.rel = rel
        self.area = area
        self.raw = data.decode("latin-1")
        self._starts = None
        self._pragmas = None
        self.cache = {}
        if plain_text:                       # a .txt file: everything is "comment"
            self.code = ""
            self.comment = self.raw.lower()
            return
        code = bytearray(data)
        comment = bytearray(b"\n" * len(data))
        for m in TOKEN_RE.finditer(data):
            a, b = m.span()
            if data[a] == 47:                # '/': a comment
                tok = data[a:b]
                comment[a:b] = tok
                code[a:b] = tok.translate(KEEP_NEWLINES)
            elif b - a > 2:                  # a literal: keep the quotes, blank the contents
                n = b - a - 2
                code[a + 1:b - 1] = SPACES[:n] if n <= 4096 else b" " * n
        self.code = code.decode("latin-1")
        self.comment = comment.decode("latin-1").lower()

    def _line_starts(self):
        if self._starts is None:
            starts = [0]
            find = self.raw.find
            i = find("\n")
            while i != -1:
                starts.append(i + 1)
                i = find("\n", i + 1)
            self._starts = starts
        return self._starts

    def line_of(self, offset: int) -> int:
        return bisect.bisect_right(self._line_starts(), offset)

    def line_text(self, line: int) -> str:
        starts = self._line_starts()
        a = starts[line - 1]
        b = starts[line] if line < len(starts) else len(self.raw)
        return self.raw[a:b].rstrip("\r\n")

    def pragmas(self):
        """[(offset, name, argument text)] for every #pragma line of the code view."""
        if self._pragmas is None:
            out = []
            code = self.code
            for m in HASH_PRAGMA_RE.finditer(code):
                if code[code.rfind("\n", 0, m.start()) + 1:m.start()].strip(" \t") == "":
                    out.append((m.start(), m.group(1), m.group(2).strip()))
            self._pragmas = out
        return self._pragmas


def _is_word(ch: str) -> bool:
    return ch == "_" or ch.isalnum()


# ---------------------------------------------------------------------------------------------------
# Custom matchers (a regex is not enough). Each takes a Source and yields (offset, matched text).
# ---------------------------------------------------------------------------------------------------

# CodeWarrior pragmas, by what they mean for the native build.
PRAGMA_CLASSES = {
    # only steer inlining / optimisation / data placement of the PowerPC build: delete
    "codegen": {
        "dont_inline", "always_inline", "auto_inline", "inline_depth", "inline_bottom_up",
        "opt_propagation", "opt_common_subs", "opt_strength_reduction", "opt_loop_invariants",
        "opt_lifetimes", "opt_dead_code", "opt_dead_assignments", "opt_unroll_loops",
        "opt_vectorize_loops", "opt_usedef_mem_limit", "optimization_level", "optimize_for_size",
        "optimizewithasm", "peephole", "scheduling", "use_lmw_stmw", "function_align",
        "ppc_unroll_factor_limit", "ppc_unroll_speculative", "ppc_unroll_instructions_limit",
        "pool_data", "pool_strings", "readonly_strings", "merge_float_consts", "dont_reuse_strings",
        "fp_contract", "global_optimizer", "schedule", "processor", "gprfloatcopy", "ipa",
    },
    # change struct layout or the section a symbol lands in: needs a decision per use
    "layout": {"pack", "options", "section", "force_active", "align"},
    # save / restore the pragma state around the above
    "scope": {"push", "pop"},
    # diagnostics and language switches
    "diag": {"warning", "warn_notinlined", "warn_unusedarg", "warn_unusedvar", "warn_padding",
             "cplusplus", "c99", "dollar_identifiers", "unused", "once", "cats", "exceptions", "mark"},
}


def pragma_class(name: str) -> str:
    for cls, names in PRAGMA_CLASSES.items():
        if name in names:
            return cls
    return "unknown"


def pragma_key(name: str, arg: str) -> str:
    return (name + " " + re.sub(r"\(.*", "", arg).strip()).strip()


def _pragma_matcher(cls: str):
    def match(src):
        for off, name, arg in src.pragmas():
            if pragma_class(name) == cls:
                yield off, pragma_key(name, arg)
    match.__name__ = f"pragma_{cls}"
    return match


# A placeholder virtual: `virtual void v12();`, `virtual long s3(long);`, `virtual void vt_slot7();`,
# `virtual void fx();`. A short alphabetic prefix followed by a number (optionally one trailing
# letter), or a one/two-letter name. Real script names (Enemy_PlayAnimTurn90R) have a longer prefix.
FILLER_NAME = (r"(?:[A-Za-z]{0,6}_?(?:[A-Za-z]{0,5}_)?[0-9][0-9A-Fa-f]{0,4}[a-z]?|[a-z][a-z]?|"
               r"Slot[0-9A-Fa-f]+|pad\w*|dummy\w*|unk\w*)")
FILLER_VIRTUAL = r"virtual[ \t]+[\w \t\*&:]+?[ \t\*&]" + FILLER_NAME + r"[ \t]*\("
FILLER_VIRTUAL_RE = re.compile(FILLER_VIRTUAL)
FILLER_MACRO_USE_RE = re.compile(r"VF(?:4|8|16|32|64|128|256)[ \t]*\(")
CLASS_HEAD_RES = [re.compile(kw + r"[ \t]+(\w+)[ \t]*(?::[^;{}\n]*)?\{") for kw in ("class", "struct")]
BRACE_RE = re.compile(r"[{}]")


def dummy_vtable_class(src):
    """Classes that are only a view of another class's vtable: at least 3 placeholder virtuals that
    make up half or more of the virtuals, or a body built from a filler macro (XX_VF16(a) ...)."""
    code = src.code
    if "virtual" not in code:
        return
    # offsets of placeholder virtuals and filler-macro uses; only classes around one of them are parsed
    marks = sorted([m.start() for m in FILLER_VIRTUAL_RE.finditer(code)]
                   + [m.start() for m in FILLER_MACRO_USE_RE.finditer(code)])
    if not marks:
        return
    heads = sorted((m.start(), m.end(), m.group(1)) for rx in CLASS_HEAD_RES for m in rx.finditer(code)
                   if not (m.start() and _is_word(code[m.start() - 1])))
    for start, body_start, name in heads:
        i = bisect.bisect_left(marks, body_start)
        if i == len(marks):
            break
        depth = 1
        end = -1
        for b in BRACE_RE.finditer(code, body_start):
            depth += 1 if b.group(0) == "{" else -1
            if depth == 0:
                end = b.start()
                break
        if end == -1 or marks[i] > end:
            continue
        body = code[body_start:end]
        fillers = len(FILLER_VIRTUAL_RE.findall(body))
        macros = len(FILLER_MACRO_USE_RE.findall(body))
        if macros or (fillers >= 3 and fillers * 2 >= body.count("virtual")):
            yield start, name


EMPTY_BODY_RE = re.compile(r"\{[ \t]*\}")
NONVOID_SIG_RE = re.compile(
    r"(?:^|[;{}])[ \t]*(?:(?:virtual|static|inline)[ \t]+)*"
    r"((?:(?:const|unsigned|signed)[ \t]+)*[A-Za-z_][\w:]*(?:[ \t]*[\*&])*)[ \t]+[\*&]?"
    r"(?:[A-Za-z_]\w*::)*[A-Za-z_]\w*[ \t]*\([^;{}()]*\)[ \t]*(?:const[ \t]*)?$")
NOT_A_TYPE = {"void", "return", "else", "new", "delete", "case", "goto", "operator", "explicit", "typedef",
              "using", "virtual", "static", "inline", "extern", "struct", "class", "friend", "public",
              "private", "protected", "do", "if", "while", "for", "switch", "namespace", "enum", "union"}


def missing_return(src):
    """Non-void function whose body is empty: `Damage_LIB* Cast_Damage_LIB() {}`. The CodeWarrior
    build returns whatever is in r3 (a bare blr); in standard C++ flowing off the end is undefined."""
    code = src.code
    for m in EMPTY_BODY_RE.finditer(code):
        head = code[code.rfind("\n", 0, m.start()) + 1:m.start()]
        s = NONVOID_SIG_RE.search(head)
        if s and s.group(1).split()[-1].rstrip("*& \t") not in NOT_A_TYPE and "operator" not in head:
            yield m.start(), None


BITFIELD_TAIL_RE = re.compile(r":[ \t]*\d+[ \t]*[;,]")
BITFIELD_HEAD_RE = re.compile(r"[ \t]*(?:(?:unsigned|signed|const|volatile)[ \t]+)*[A-Za-z_]\w*(?:[ \t]+\w+)?[ \t]*")
BITFIELD_NOT = re.compile(r"[ \t]*(?:case|default|public|private|protected|goto|return)\b")


def bitfield(src):
    """Bit-field members: `unsigned long b30 : 1;`. The text between the previous `;` `{` `,` and the
    colon must be a plain `type name` (this rejects ?: expressions, labels and case lines)."""
    code = src.code
    for m in BITFIELD_TAIL_RE.finditer(code):
        a = max(code.rfind("\n", 0, m.start()), code.rfind(";", 0, m.start()),
                code.rfind("{", 0, m.start()), code.rfind(",", 0, m.start())) + 1
        head = code[a:m.start()]
        if BITFIELD_HEAD_RE.fullmatch(head) and not BITFIELD_NOT.match(head) and head.strip():
            yield m.start(), None


# Accessor macros built on byte offsets: `#define IVF(off) (*(float*)((char*)m_initVars + (off)))`,
# `#define U32(p, o) (*(unsigned long*)((p) + (o)))`, `#define HUDM ((X*)f(*(SCR**)((char*)g() + 0x13e84)))`.
OFFSET_MACRO = (r"#[ \t]*define[ \t]+(\w+)(\([^)\n]*\))?[ \t]+"
                r"([^\n]*(?:\([ \t]*(?:const[ \t]+)?(?:unsigned[ \t]+)?char[ \t]*\*[ \t]*\)[^\n]*\+"
                r"|\*[ \t]*\([ \t]*[\w \t:]+\*+[ \t]*\)[ \t]*\([^\n]*\+)[^\n]*)")
OFFSET_MACRO_RE = re.compile(OFFSET_MACRO)
CHAR_CAST = r"\([ \t]*(?:const[ \t]+)?(?:unsigned[ \t]+|signed[ \t]+)?char[ \t]*\*[ \t]*\)"
OPERAND = (r"(?:\((?:[^()\n]|\([^()\n]*\))*\)"
           r"|[&\*]?[\w\.:]+(?:->[\w\.]+)*(?:\((?:[^()\n]|\([^()\n]*\))*\))?(?:\[[^\]\n]*\])?)")
# direct forms: `(char*)p + ...`, and `*(T*)(p + 0x34)` on a char* base
RAW_OFFSET_RES = [
    re.compile(CHAR_CAST + r"[ \t]*" + OPERAND + r"[ \t]*\+"),
    re.compile(r"\*[ \t]*\([ \t]*[\w \t:]+\*+[ \t]*\)[ \t]*"
               r"\([ \t]*[\w\.]+(?:->[\w\.]+)*[ \t]*\+[ \t]*0x[0-9A-Fa-f]+[ \t]*\)"),
]
# direct forms that load or store a pointer: `*(T**)((char*)p + 0xNN)`, `*(T**)(p + 0xNN)`
RAW_OFFSET_PTR_RE = re.compile(r"\*[ \t]*\([ \t]*[\w \t:]+\*[ \t]*(?:volatile[ \t]*)?\*+[ \t]*\)[ \t]*\(")
PTR_BODY_RE = re.compile(r"\*[ \t]*\([ \t]*[\w \t:]+\*[ \t]*\*+[ \t]*\)")
VAR_BLOCK_RE = re.compile(r"\b(?:m_vars|m_initVars|m_staticVars|SCR_go_Get(?:Universe\w*|Vars|InitVars|StaticVars))\b")
# direct forms on the script variable blocks
VAR_BLOCK_DIRECT_RES = [
    re.compile(CHAR_CAST + r"[ \t]*(?:m_vars|m_initVars|m_staticVars)\b"),
    re.compile(r"SCR_go_Get(?:Universe\w*|Vars|InitVars|StaticVars)[ \t]*\([^()\n]*\)[ \t]*\+"),
    re.compile(r",[ \t]*m_(?:vars|initVars|staticVars)[ \t]*,"),
]


def _offset_macros(src):
    """{name: (takes_args, body)} for the offset accessor macros defined in this file."""
    macros = src.cache.get("offset_macros")
    if macros is None:
        macros = {}
        code = src.code
        if "define" in code:
            for m in OFFSET_MACRO_RE.finditer(code):
                if code[code.rfind("\n", 0, m.start()) + 1:m.start()].strip(" \t") == "":
                    macros[m.group(1)] = (bool(m.group(2)), m.group(3), m.start())
        src.cache["offset_macros"] = macros
    return macros


def _uses(src, names, extra=""):
    """Offsets of the uses of the given macros of this file (their own #define lines are skipped)."""
    names = list(names)
    if not names:
        return
    code = src.code
    rx = re.compile(r"(?:" + "|".join(sorted(map(re.escape, names), key=len, reverse=True)) + r")\b" + extra)
    for m in rx.finditer(code):
        if m.start() and _is_word(code[m.start() - 1]):
            continue
        head = code[code.rfind("\n", 0, m.start()) + 1:m.start()]
        if "".join(head.split()) == "#define":           # the name right after `#define`
            continue
        yield m.start()


def raw_offset(src):
    """Field access by byte offset: the direct forms plus every use of an accessor macro of the file."""
    for rx in RAW_OFFSET_RES:
        for m in rx.finditer(src.code):
            yield m.start(), None
    for off in _uses(src, _offset_macros(src).keys()):
        yield off, None


def raw_offset_ptr(src):
    """Pointer-sized fields at a hard offset: `*(T**)((char*)p + 0xNN)`, uses of accessor macros whose
    body loads a pointer (PTR(p, o), KEY(i)), and uses of typed accessors with a pointer type
    (FLD(void*, p, 0xNN))."""
    for m in RAW_OFFSET_PTR_RE.finditer(src.code):
        yield m.start(), None
    macros = _offset_macros(src)
    ptr_macros = [n for n, (_, body, _) in macros.items() if PTR_BODY_RE.search(body)]
    typed = [n for n, (args, body, _) in macros.items() if args and n not in ptr_macros]
    for off in _uses(src, ptr_macros):
        yield off, None
    for off in _uses(src, typed, r"[ \t]*\([ \t]*(?:const[ \t]+)?[A-Za-z_][\w \t:]*\*+[ \t]*,"):
        yield off, None


def script_var_block(src):
    """Accesses to the script variable blocks (m_vars, m_initVars, m_staticVars, the universe block)
    by byte offset: the direct forms plus uses of accessor macros whose body names a block."""
    for rx in VAR_BLOCK_DIRECT_RES:
        for m in rx.finditer(src.code):
            yield m.start(), None
    macros = _offset_macros(src)
    for off in _uses(src, [n for n, (_, body, _) in macros.items() if VAR_BLOCK_RE.search(body)]):
        yield off, None


# ---------------------------------------------------------------------------------------------------
# Pattern table
# ---------------------------------------------------------------------------------------------------

P = []


def pat(id, group, short, desc, fix, rx=None, scope="code", custom=None, distinct=False, extra=()):
    """rx: one regex or a list of alternatives. Each alternative is a string, or (regex, before) where
    `before` must match the whole text between the line start and the match."""
    alts = []
    for item in ([] if rx is None else [rx] if isinstance(rx, (str, tuple)) else rx):
        src_rx, before = item if isinstance(item, tuple) else (item, None)
        left = None
        body = src_rx
        if body.startswith(r"\b"):
            left, body = "word", body[2:]
        elif body.startswith(r"\B"):                     # must continue an identifier: report the whole word
            left, body = "ident", body[2:]
        elif body.startswith(r"\w*"):                    # may continue an identifier: report the whole word
            left, body = "expand", body[3:]
        elif body.startswith("^~"):
            before, body = "~", body[2:]
        alts.append({
            "src": src_rx if not isinstance(item, tuple) else f"{src_rx}   (line prefix: {item[1]})",
            "rx": re.compile(body.replace("~", r"[ \t]*")),
            "left": left,
            "before": re.compile(before.replace("~", r"[ \t]*")) if before is not None else None,
        })
    P.append({"id": id, "group": group, "short": short, "desc": desc, "fix": fix, "scope": scope,
              "custom": custom, "alts": alts, "distinct": distinct, "extra": tuple(extra)})


INT = r"(?:unsigned[ \t]+|signed[ \t]+)?(?:long|int)"
NARROW = r"(?:volatile[ \t]+)?(?:(?:unsigned|signed)[ \t]+)?(?:char|short)"
LITERAL_SIZE = r"(?:0x[0-9A-Fa-f]+|\d+)"
PS_MNEMONICS = (r"ps(?:q_(?:lux|lx|lu|l|stux|stx|stu|st)|_(?:add|sub|mul|div|madds0|madds1|madd|msub|nmadd|nmsub|"
                r"muls0|muls1|sum0|sum1|merge00|merge01|merge10|merge11|neg|abs|nabs|mr|sel|res|rsqrte|"
                r"cmpu0|cmpu1|cmpo0|cmpo1))\b")

# ---- markers (comment text, lower case) ---------------------------------------------------------------
pat("port-note", "marker", "port markers in comments",
    "comment markers left for the port: PORT NOTE, 'note for the port', 'VR / native / PC port', 'portable'",
    "read each one; it names the natural form to restore or a decision the port has to take",
    [r"\bport[ \t]+note", r"\bnote[ \t]+for[ \t]+the[ \t]+port", r"\bvr[ \t]+port\b", r"\bnative[ \t]+port\b",
     r"\bpc[ \t]+port\b", r"\bopen[ \t]+for[ \t]+the[ \t]+port", r"\bport[ \t]+(?:must|should|can|needs)\b",
     r"portable\b"],
    scope="comment", extra=("docs/FOLLOWUPS.txt",))
pat("workaround-note", "marker", "comments naming a matching workaround",
    "comments that call a construct a workaround, a dummy class / vtable / view, a filler, or a by-value copy",
    "read each one; the real source form is usually given next to it",
    [r"\bworkaround", r"\bdummy[ \t]+(?:class|vtable|view|virtual)", r"\bfiller", r"\bby[- ]value\b",
     r"\bsource[ \t]+form\b", r"\boriginal[ \t]+form\b", r"\bnatural[ \t]+form\b", r"\bmatching[- ]only\b"],
    scope="comment")

# ---- PowerPC code ----------------------------------------------------------------------------------------
pat("asm-func", "ppc", "functions written in assembly",
    "whole functions written in PowerPC assembly (`asm void f(...) { ... }`)",
    "rewrite in C from the math given in the comments above each one",
    (r"\basm[ \t]+[A-Za-z_][^;{\n]*\(", r"~(?:(?:static|inline|extern~\"[^\"\n]*\")[ \t]+)*"))
pat("asm-block", "ppc", "`asm { }` blocks",
    "PowerPC `asm { ... }` blocks inside C++ functions and macros",
    "C code: vector copies become struct assignment, ps_* math becomes scalar float code",
    r"\basm~\{")
pat("ps-insn", "ppc", "paired-single instruction lines",
    "lines holding paired-single instructions (psq_l, psq_st, ps_madd, ps_sum0, ...)",
    "scalar float code first; SSE / NEON behind one vector header later",
    r"\b" + PS_MNEMONICS, distinct=True)
pat("vec-copy-macro", "ppc", "`MTH_M_VecCopy` uses",
    "uses of MTH_M_VecCopy, the 12-byte paired-single copy macro of include/LyN/lyn.h",
    "`*dst = *src;` (turn the macro into an inline function in one place)",
    r"\bMTH_M_VecCopy~\(")
pat("register-var", "ppc", "`register` variables",
    "`register` variables: operands of asm blocks, or a way to steer register order",
    "drop the keyword (removed in C++17); the variable goes away with its asm block",
    r"\bregister[ \t]+(?:const[ \t]+|unsigned[ \t]+|signed[ \t]+)*[A-Za-z_]")
pat("gqr-spr", "ppc", "GQR / special register access",
    "special-purpose register access: the GQR quantisation registers, mtspr / mfspr, HID2, MSR, time base",
    "delete; quantised psq loads become explicit integer -> float conversions with a scale",
    [r"\bm[tf]spr\b", r"\bGQR[0-7]\b", r"\bHID2\b", r"\bm[tf]msr\b", r"\bmftbu?\b"])
pat("hw-address", "ppc", "literal hardware addresses",
    "literal Wii addresses: the GX FIFO 0xCC008000 and other 0xCC00xxxx / 0xCD00xxxx registers, casts of 0x8xxxxxxx",
    "platform layer call (a FIFO write becomes an append to a vertex buffer); no literal addresses",
    [r"\b0x[Cc][CcDd]00[0-9A-Fa-f]{4}\b", r"\(~[\w \t]+\*+~\)~0x[89][0-9A-Fa-f]{7}\b"])

# ---- CodeWarrior intrinsics, runtime and language extensions ----------------------------------------------
pat("cw-fp-intrinsic", "cw", "`__fsel`, `__fres`, `__fabs` ...",
    "CodeWarrior float intrinsics: __fsel, __fres, __frsqrte, __fabs, __fabsf, __fnabs, __abs, __fmadd ...",
    "__fsel(a,b,c) -> (a >= 0 ? b : c); __fres(x) -> 1.0f / x; __frsqrte(x) -> 1.0f / sqrtf(x); __fabs -> fabsf",
    r"\b__(?:fsel|fres|frsqrte|fabs|fabsf|fnabs|fnabsf|abs|labs|fmadd|fmadds|fmsub|fmsubs|fnmadd|fnmadds|"
    r"fnmsub|fnmsubs|fctiw|fctiwz|sqrt|sqrtf|setflm)~\(", distinct=True)
pat("cw-int-intrinsic", "cw", "`__cntlzw`, `__rlwimi`, `__dcbz` ...",
    "CodeWarrior integer and cache intrinsics: __cntlzw, __rlwimi, __rlwinm, __rlwnm, __dcbz, __dcbf, __mulhw ...",
    "__cntlzw -> std::countl_zero (32 for 0); rotate-and-mask -> shifts and masks; cache ops -> memset / nothing",
    r"\b__(?:cntlzw|rlwimi|rlwinm|rlwnm|dcbz|dcbf|dcbst|dcbt|dcbtst|dcbi|icbi|mulhw|mulhwu|eieio|sync|isync)~\(",
    distinct=True)
pat("cw-byte-reverse", "cw", "`__lwbrx`, `__lhbrx`, `__stwbrx`",
    "byte-reversed load / store intrinsics (__lwbrx, __lhbrx, __stwbrx, __sthbrx): little-endian data on PowerPC",
    "one read_le16 / read_le32 helper; on a little-endian host it is a plain load",
    r"\b__(?:lwbrx|lhbrx|stwbrx|sthbrx)~\(", distinct=True)
pat("cw-runtime", "cw", "CodeWarrior runtime helpers by name",
    "CodeWarrior C++ runtime helpers called by name: __ptmf_*, __construct_array, __register_global_object, "
    "__alloca, __va_arg ...",
    "the C++ the helper implements: member-pointer call, new[] / delete[], a static object with a destructor",
    r"\b__(?:ptmf_test|ptmf_cmpr|ptmf_call|ptmf_call4|ptmf_scall|ptmf_scall4|ptmf_cast|construct_array|"
    r"construct_new_array|destroy_arr|destroy_new_array|destroy_new_array2|destroy_new_array3|"
    r"register_global_object|register_atexit|cvt_fp2unsigned|cvt_sll_flt|cvt_ull_flt|cvt_dbl_usll|"
    r"cvt_dbl_ull|div2i|div2u|mod2i|mod2u|shl2i|shr2i|shr2u|alloca|builtin_va_info|va_arg|"
    r"init_cpp_exceptions|fini_cpp_exceptions)\b", distinct=True)
pat("mangled-name", "cw", "mangled symbols as identifiers",
    "CodeWarrior-mangled symbols used as C identifiers (__ct__3OBJFv, __vt__5Class, Method__5ClassFl, Func__Fff)",
    "the C++ entity itself: constructor / placement new, the class's own vtable, a normal method or function call",
    [r"\b__(?:ct|dt|vt|nw|dl|nwa|dla|as|eq|ne|pl|mi|ml|dv|vc|cl|apl|ami|amu|adv)__[0-9A-Za-z_]+",
     r"\b__sinit_\w+",
     r"\B__(?:Q[2-9]|[1-9])\w*F[0-9A-Za-z_]+\b",
     r"\B__C?F(?:[vcsilfdbxew]|[UCPRSQAM][0-9A-Za-z_]|[1-9][0-9]*[A-Za-z_])[0-9A-Za-z_]*\b"],
    distinct=True)
pat("cw-attribute", "cw", "`__attribute__` / `__declspec`",
    "__attribute__((...)) and __declspec(...): always_inline for matching, aligned(n) on locals, const / pure",
    "delete always_inline; aligned -> alignas(n); keep the rest behind a portability macro",
    r"\b__(?:attribute__|declspec)~\(")
pat("operator-new-ul", "cw", "`operator new(unsigned long)`",
    "class operator new declared with `unsigned long` instead of size_t",
    "`size_t` (unsigned long is 32 bits on 64-bit Windows, so the declaration does not compile there)",
    r"\boperator[ \t]+new~(?:\[~\])?~\(~unsigned[ \t]+long\b")
pat("pragma-codegen", "cw", "code generation pragmas",
    "#pragma that only steers CodeWarrior code generation (dont_inline, opt_*, pool_data, use_lmw_stmw ...)",
    "delete; keep the comment when it documents how the original unit was built",
    custom=_pragma_matcher("codegen"), distinct=True)
pat("pragma-scope", "cw", "`#pragma push` / `pop`",
    "#pragma push / pop, the save and restore around the pragmas above",
    "delete together with the pragma they bracket",
    custom=_pragma_matcher("scope"), distinct=True)
pat("pragma-layout", "cw", "layout pragmas (`pack`)",
    "#pragma that changes struct layout or sections (pack, options align, section, force_active)",
    "`#pragma pack(push, n)` / `pack(pop)` (same on clang, gcc, MSVC) if the layout is real; else delete",
    custom=_pragma_matcher("layout"), distinct=True)
pat("pragma-diag", "cw", "warning / language pragmas",
    "#pragma for warnings and language switches (warning off (10184), cplusplus, dollar_identifiers)",
    "delete; `warning off (10184)` marks functions without a return statement (see missing-return)",
    custom=_pragma_matcher("diag"), distinct=True)
pat("pragma-unknown", "cw", "unclassified pragmas",
    "#pragma whose name is not in PRAGMA_CLASSES of this script",
    "classify it in PRAGMA_CLASSES, then delete or translate",
    custom=_pragma_matcher("unknown"), distinct=True)

# ---- matching-only constructs -------------------------------------------------------------------------------
pat("volatile", "matching", "`volatile` loads",
    "`volatile` casts and locals that force a reload or stop store forwarding (plus the GX FIFO writes)",
    "plain load of the member; delete the temporary it feeds",
    r"\bvolatile\b")
pat("filler-virtual", "matching", "placeholder virtual declarations",
    "placeholder virtual declarations: `virtual void v12();`, `virtual long s3();`, `vt_slot7`, `fx`",
    "one real class definition per engine / script class in a shared header, with named virtuals",
    r"\b" + FILLER_VIRTUAL)
pat("filler-virtual-macro", "matching", "filler-virtual macros",
    "macros that generate filler virtuals (`#define XX_VF4(p) virtual void p##a(); ...`) and their uses",
    "call the real method on the real class; the slot number only describes CodeWarrior's vtable",
    [r"^~#~define[ \t]+\w+\([^)\n]*\)[ \t]+(?:virtual\b|\w*VF(?:4|8|16|32|64)~\()",
     r"\B_VF(?:4|8|16|32|64|128|256)~\("])
pat("dummy-vtable-class", "matching", "vtable-view classes",
    "class definitions that are a view of another class's vtable (mostly placeholder virtuals, or filler macros)",
    "include the real class and call the method by name",
    custom=dummy_vtable_class, distinct=True)
pat("fnptr-cast", "matching", "casts to function-pointer types",
    "casts to a function-pointer type: hand-made virtual calls through a vtable slot, calls that add a hidden "
    "result pointer, callback tables with one generic signature",
    "a normal virtual call / by-value return; for callback tables a typed function pointer per table",
    r"\(~[\w \t\*&:]+\(~\*+~\)~\([^()\n]*\)~\)")
pat("pod-by-pointer", "matching", "by-value struct passed as POD pointer",
    "by-value struct arguments passed as a pointer to a hand-made copy (`XX_DC_POD*`, `TakeDamagePOD`)",
    "pass the struct by value through the real virtual (the PowerPC EABI passes a struct as a pointer to a "
    "copy; x86-64 and ARM64 do not)",
    r"\BPOD\b")
pat("missing-return", "matching", "non-void function, empty body",
    "non-void functions with an empty body (`Damage_LIB* Cast_Damage_LIB() {}`): a bare blr in the original",
    "`return 0;` (callers test the pointer); flowing off the end is undefined behaviour and clang / gcc drop the ret",
    custom=missing_return)
pat("static-alias-macro", "matching", "macros re-typing a static",
    "self-referential macros that re-type a static (`#define lbl_1_bss_40 (*(void**)&lbl_1_bss_40)`)",
    "declare the static with its real type and delete the macro",
    r"^~#~define[ \t]+(\w+)[ \t]+\(?~\*~\([^)\n]*\)~\(?~&~\1\b")

# ---- data and code still owned by the original binary -------------------------------------------------------
pat("orig-label", "binary", "`lbl_` data labels",
    "data referenced by address label (lbl_XXXXXXXX in main.dol, lbl_1_bss_ / data_ / rodata_ in the script module)",
    "define the object in source with its real name and type (roadmap stage 3)",
    r"\blbl_(?:[0-9A-Fa-f]{8}|\d+_(?:bss|data|rodata|sdata|sbss|sdata2|sbss2|ctors|dtors)_[0-9A-Fa-f]+)\b",
    distinct=True)
pat("orig-fn", "binary", "`fn_` address-named functions",
    "functions referenced by address (fn_8XXXXXXX): unnamed engine, Magma, SDK and runtime functions",
    "rename (symbols.txt pass), then one prototype in a shared header instead of one per file",
    r"\bfn_[0-9A-Fa-f]{8}\b", distinct=True)

# ---- 32-bit pointers, layouts, loaded data, the script VM ---------------------------------------------------
pat("ptr-to-int", "ptr32", "pointer cast to `long` / `int`",
    "pointer converted to a 32-bit integer: `(long)&x`, `(unsigned long)this`, `(long)m_obj`, `(long)(T*)p`, "
    "`(long)XXX_Get...()`",
    "keep the pointer type; where an integer is needed use uintptr_t; a 4-byte script slot needs a handle",
    r"\(~" + INT + r"~\)~(?:&|this\b|\(~[\w \t]+\*+~\)|m_(?:obj|scr|vars|initVars|staticVars)\b|"
    r"[A-Za-z_]\w*(?:Get|Create|Alloc|Find|New|Duplicate)\w*~\()")
pat("int-to-ptr", "ptr32", "integer cast to pointer",
    "integer converted to a pointer: `(T*)(long)x`, and a pointer read from a long slot `(SCR*)*(long*)(...)`",
    "as ptr-to-int: carry the pointer type through, or resolve a handle",
    [r"\(~[\w \t:]+\*+~\)~\(~" + INT + r"~\)", r"\(~[\w \t:]+\*+~\)~\*~\(~" + INT + r"~\*~\)"])
pat("handle-as-long", "ptr32", "`m_handle` read or written as `long`",
    "script object handles (`object::m_handle`, a 4-byte pointer on Wii) converted to and from long",
    "give `object` one 32-bit handle type with explicit to-pointer / from-pointer functions",
    [r"\(~(?:volatile[ \t]+)?(?:unsigned[ \t]+)?long~(?:volatile~)?\*~\)~&~[\w\.\[\]]*(?:->[\w\.\[\]]+)*m_handle\b",
     r"\(~(?:unsigned[ \t]+)?long~\)~[\w\.\[\]]*(?:->[\w\.\[\]]+)*m_handle\b",
     r"\bm_handle~=~\(~void~\*~\)~(?!0~;)"])
pat("raw-offset", "ptr32", "field access by byte offset",
    "field access by byte offset: `*(T*)((char*)p + 0xNN)`, `*(T*)(p + 0xNN)`, and uses of the accessor "
    "macros a file defines on top of that (FLD, IV, IVF, U32, PTR ...)",
    "a struct with named members; every offset after a pointer member moves on a 64-bit target",
    custom=raw_offset)
pat("raw-offset-ptr", "ptr32", "pointer field at a hard offset",
    "pointer-sized fields at a hard-coded offset: `*(T**)((char*)p + 0xNN)`, `FLD(void*, p, 0xNN)`, PTR(p, o)",
    "a named pointer member; in a block laid out by the script compiler or a file, a 32-bit handle",
    custom=raw_offset_ptr)
pat("offset-macro", "ptr32", "offset accessor macro definitions",
    "definitions of accessor macros: `#define IVF(off) (*(float*)((char*)m_initVars + (off)))`",
    "delete once the block they index has a struct",
    "^~" + OFFSET_MACRO)
pat("script-var-block", "ptr32", "script variable block access by offset",
    "script variable blocks indexed by byte offset: m_vars / m_initVars / m_staticVars / the universe block, "
    "directly or through an accessor macro",
    "a generated struct per script with 32-bit cells (int32_t, float, 32-bit handle); the offsets come from "
    "the script compiler and must not move",
    custom=script_var_block)
pat("this-offset", "ptr32", "`this` + byte offset",
    "members reached as `(char*)this + 0xNN` or FLD(T, this, 0xNN): offsets of CodeWarrior's object layout",
    "name the member; the offset of anything after a vptr, vbptr or pointer member differs per ABI",
    [r"\(~(?:unsigned[ \t]+)?char~\*~\)~this\b", r",~this~,~(?:0x[0-9A-Fa-f]+|\d+)~\)"])
pat("pad-member", "ptr32", "`char pad[...]` filler members",
    "`char pad[0xNN]` filler members that pin the following members to their Wii offsets",
    "real members; pin a layout only if the bytes come from a file, and then with fixed-width types",
    r"\bchar[ \t]+\w*(?:pad|Pad|PAD|fill|gap|unk|rsv|reserved)\w*~\[[^\]\n]+\]~;")
pat("stride-4", "ptr32", "literal 4-byte strides",
    "tables stepped by a literal 4 on a byte pointer: `(char*)p + i * 4`, `(char*)p + (i << 2)`",
    "index a typed array; if the elements are pointers the stride is sizeof(T*)",
    CHAR_CAST.replace(r"[ \t]*", "~") + r"[^;\n]*?(?:\*~4\b(?!~[\*\.])|<<~2\b)")
pat("literal-size-copy", "ptr32", "literal-size block copies",
    "memcpy / memmove / memset / memcmp with a literal byte count (`memcpy(&d, &s, 0x74)`)",
    "sizeof the real type; a literal only for file formats",
    r"\bmem(?:cpy|move|set|cmp)~\([^;\n]*,~" + LITERAL_SIZE + r"~\)")
pat("alloc-literal", "ptr32", "allocations with a literal size",
    "heap allocations sized by a literal or by `n * 4` / `n << 2` (K3D_Alloc(0x4C), fn_8001CBD8(heap, n * 4))",
    "sizeof(T) / n * sizeof(T*); objects with pointer members grow on a 64-bit target",
    [r"\w*Alloc\w*~\((?:[^;\n(),]*,)?~(?:" + LITERAL_SIZE + r"|[^,;\n]*?(?:\*~4|<<~2))~[,\)]",
     r"\bfn_(?:8001CBD8|800400DC)~\([^,;\n]*,~(?:" + LITERAL_SIZE + r"|[^,;\n]*?(?:\*~4|<<~2))~[,\)]"])
pat("loader-io", "ptr32", "file-data readers and load callbacks",
    "where file data becomes structures: cursor readers (Priv_ReadDOE*, fn_8002CCDC ...), *LoadFromBuffer, "
    "p_Callback_Load*",
    "byte-swap in the readers (one place); check every loader for bulk copies that bypass them",
    [r"\bPriv_Read\w+", r"\w*LoadFromBuffer\b", r"\bp_Callback_Load\w*",
     r"\bfn_8002(?:C964|CC1C|CCDC|CD98|CE54)\b"], distinct=True)
pat("loader-ref", "ptr32", "loader key -> pointer references",
    "loader references: a 32-bit resource key that the loader later replaces by a pointer in the same slot "
    "(fn_800312A4, LOA_tt_Ref, LOA_*Ref*, LOA_*KeySearch*)",
    "keep key and pointer in separate members, or make the slot pointer-sized and never read it from file",
    [r"\bfn_800312A4\b", r"\bLOA_tt_Ref\b", r"\bLOA_\w*(?:Ref|Resolve|KeySearch|SearchKey)\w*"], distinct=True)
pat("vm-cell", "ptr32", "script VM stack and bytecode cells",
    "script VM plumbing with 4-byte cells: the operand stack globals (lbl_8054DE18..24), the pop / push helpers, "
    "SCR_eval_KEYWORD_* handlers, `pc[n]` / `return pc + n`",
    "one cell type (uint32_t) for bytecode and stack; pointers on the VM stack become handles or a wider "
    "side stack",
    [r"\blbl_8054DE(?:18|1C|20|24)\b", r"\bfn_(?:8007E2C0|8007F238|8007E678|80090490|8007E434|8007F298|8007F080)\b",
     r"\bSCR_eval_KEYWORD_\w+", r"\bSCR_(?:Push|Pop)\w*", r"\breturn[ \t]+pc~\+~\d", r"\bpc~\[~\d+~\]"])

# ---- long and other type-size assumptions -----------------------------------------------------------------
pat("long-type", "types", "`long` as the 32-bit type",
    "`long` / `unsigned long` used as the 32-bit integer type: script API signatures, VM cells, struct members",
    "int32_t / uint32_t (through s32 / u32 typedefs); `long` is 8 bytes on LP64 Linux / macOS / Android and "
    "4 bytes on 64-bit Windows",
    r"\blong\b(?<!long[ \t]long)(?<!long[ \t][ \t]long)(?![ \t]+(?:long|double)\b)")
pat("long-deref", "types", "memory viewed as `long`",
    "memory reinterpreted as long: `*(long*)p`, `*(unsigned long*)((char*)x + off)`, `(long*)&var`",
    "the fixed-width typedef first (these read 8 bytes on LP64), then a real member instead of the cast",
    r"\(~(?:volatile[ \t]+)?(?:unsigned[ \t]+|signed[ \t]+)?long~(?:volatile~)?\*+~\)")
pat("wchar", "types", "`wchar_t` and `L\"\"` literals",
    "wchar_t and L\"...\" literals: 16-bit UTF-16 on Wii and Windows, 32-bit on Linux / macOS / Android",
    "char16_t and u\"...\" for game text",
    [r"\bwchar_t\b", r"\bL\"", r"\bL'"])
pat("float-pun", "types", "float/int pointer punning",
    "an integer object read as float through a pointer cast: `*(float*)&bits`, `*(float*)&pc[1]`",
    "memcpy or std::bit_cast (strict aliasing); the reverse direction is counted under long-deref",
    r"\*~\(~(?:const[ \t]+)?float~\*~\)~&")

# ---- endianness ---------------------------------------------------------------------------------------------
pat("bitfield", "endian", "bit-field members",
    "bit-field members (CodeWarrior for PowerPC allocates them from the most significant bit)",
    "masks and shifts on a uint32_t when the word is also used whole, saved or loaded; otherwise leave",
    custom=bitfield)
pat("union", "endian", "unions",
    "unions: overlays of words, floats, halves and bytes (byte order decides which member sees which bits)",
    "check each: float/word overlays are fine, word/byte and word/short overlays need masks",
    r"\bunion\b")
pat("narrow-view", "endian", "wide object through a narrow pointer",
    "a wider object read through a char / short pointer: `*(unsigned char*)&word`, `((unsigned short*)&x)[1]`",
    "shift and mask the value; element 0 is the high part only on a big-endian target",
    [r"\*~\(~" + NARROW + r"~\*~\)~&", r"\(~\(~" + NARROW + r"~\*~\)~&~[\w\.\[\]]+(?:->[\w\.\[\]]+)*~\)~\["])

BY_ID = {p["id"]: p for p in P}

# ---------------------------------------------------------------------------------------------------
# Scanner
# ---------------------------------------------------------------------------------------------------


def find(p, src):
    """Yield (offset, matched text) for one pattern in one file."""
    if p["custom"]:
        yield from p["custom"](src)
        return
    text = src.comment if p["scope"] == "comment" else src.code
    for alt in p["alts"]:
        left = alt["left"]
        before = alt["before"]
        for m in alt["rx"].finditer(text):
            a = m.start()
            what = m.group(0)
            if left == "word":
                if a and _is_word(text[a - 1]):
                    continue
            elif left is not None:                       # "ident" / "expand": report the whole identifier
                if left == "ident" and not (a and _is_word(text[a - 1])):
                    continue
                while a and _is_word(text[a - 1]):
                    a -= 1
                what = text[a:m.end()]
            if before is not None and not before.fullmatch(text, text.rfind("\n", 0, a) + 1, a):
                continue
            yield a, what


def area_of(rel: str) -> str:
    for prefix, area in AREA_PREFIX:
        if rel.startswith(prefix):
            return area
    return "other"


def source_files(include_sdk: bool):
    for top in SCAN_DIRS:
        base = ROOT / top
        if not base.is_dir():
            continue
        for path in sorted(base.rglob("*")):
            rel = path.relative_to(ROOT).as_posix()
            is_sdk = rel.startswith(SDK_DIRS)
            if is_sdk and not include_sdk:
                continue
            # the SDK reference trees also hold C++ standard headers without an extension (<cstring> ...)
            if (path.suffix.lower() in SOURCE_EXT or (is_sdk and path.suffix == "")) and path.is_file():
                yield path, rel


def read_sources(include_sdk: bool):
    """Yield (relative path, bytes) in path order. The reads run on a few threads: on Windows the
    first read of each file is slow (on-access virus scan) and that wait overlaps well."""
    files = list(source_files(include_sdk))
    with ThreadPoolExecutor(max_workers=16) as pool:
        for (path, rel), data in zip(files, pool.map(lambda item: item[0].read_bytes(), files)):
            yield rel, data


def scan(include_sdk: bool = False, only=None, keep_hits: bool = True):
    """Run the patterns. Returns (results, stats); results[id] = dict(hits, files, by_area,
    files_by_area, distinct, list)."""
    pats = [p for p in P if only is None or p["id"] in only]
    res = {p["id"]: {"hits": 0, "files": 0, "by_area": dict.fromkeys(AREAS, 0),
                     "files_by_area": dict.fromkeys(AREAS, 0), "distinct": {}, "list": []} for p in pats}
    nfiles = 0
    nbytes = 0

    def run(src: Source, selected):
        for p in selected:
            r = res[p["id"]]
            lines = set()
            want_distinct = p["distinct"]
            for off, what in find(p, src):
                if want_distinct and what:
                    key = " ".join(what.split())
                    r["distinct"][key] = r["distinct"].get(key, 0) + 1
                lines.add(src.line_of(off))
            if not lines:
                continue
            r["hits"] += len(lines)
            r["files"] += 1
            r["by_area"][src.area] += len(lines)
            r["files_by_area"][src.area] += 1
            if keep_hits:
                r["list"].extend((src.rel, ln, src.line_text(ln).strip()) for ln in sorted(lines))

    for rel, data in read_sources(include_sdk):
        nfiles += 1
        nbytes += len(data)
        run(Source(rel, area_of(rel), data), pats)

    # extra plain-text files named by individual patterns (reported under "other")
    extras = {}
    for p in pats:
        for rel in p["extra"]:
            extras.setdefault(rel, []).append(p)
    for rel, selected in extras.items():
        path = ROOT / rel
        if path.is_file():
            run(Source(rel, "other", path.read_bytes(), plain_text=True), selected)

    return res, {"files": nfiles, "bytes": nbytes}


def pragma_table(include_sdk: bool = False):
    """Every #pragma that occurs: 'name argument' -> [class, count, files]."""
    table = {}
    for rel, data in read_sources(include_sdk):
        seen = set()
        for _, name, arg in Source(rel, area_of(rel), data).pragmas():
            key = pragma_key(name, arg)
            row = table.setdefault(key, [pragma_class(name), 0, 0])
            row[1] += 1
            if key not in seen:
                seen.add(key)
                row[2] += 1
    return table


# ---------------------------------------------------------------------------------------------------
# Output
# ---------------------------------------------------------------------------------------------------

def _rows(res):
    for p in P:
        if p["id"] in res:
            yield p, res[p["id"]]


def _regex_text(p):
    if p["custom"]:
        return f"<custom matcher {p['custom'].__name__}>"
    return "\n        ".join(a["src"] for a in p["alts"])


def print_summary(res, stats, elapsed, include_sdk):
    head = f"{'pattern':<22}{'hits':>8}{'files':>7}" + "".join(f"{a:>9}" for a in AREAS) + f"{'distinct':>10}"
    print(head)
    print("-" * len(head))
    group = None
    for p, r in _rows(res):
        if p["group"] != group:
            group = p["group"]
            print(f"[{group}]")
        d = str(len(r["distinct"])) if p["distinct"] else ""
        print(f"{p['id']:<22}{r['hits']:>8}{r['files']:>7}"
              + "".join(f"{r['by_area'][a]:>9}" for a in AREAS) + f"{d:>10}")
    print("-" * len(head))
    print(f"{stats['files']} files, {stats['bytes'] / 1e6:.1f} MB scanned in {elapsed:.1f} s"
          f" ({'with' if include_sdk else 'without'} src/sdk and include/sdk). hits = matching lines.")
    print("Details: --list ID [--sample N], --distinct ID, --pragmas, --patterns. "
          "Meaning and replacements: docs/PORT_ASSUMPTIONS.md")


def print_md(res, stats, include_sdk):
    print("| Pattern id | What | Hits | Files | Scripts | Engine | Magma | Include | Other |")
    print("|---|---|--:|--:|--:|--:|--:|--:|--:|")
    for p, r in _rows(res):
        a = r["by_area"]
        print("| " + " | ".join([f"`{p['id']}`", p["short"], f"{r['hits']:,}", f"{r['files']:,}"]
                               + [f"{a[k]:,}" for k in AREAS]) + " |")
    print()
    print(f"{stats['files']:,} files scanned, {'with' if include_sdk else 'without'} `src/sdk` and "
          f"`include/sdk`. Hits are matching lines; Other is `docs/FOLLOWUPS.txt`"
          + (" and the SDK trees." if include_sdk else "."))


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(
        description="Count 32-bit / PowerPC / CodeWarrior assumptions in src/ and include/ (issue #16).")
    ap.add_argument("--list", metavar="ID", action="append", help="print every hit of this pattern (repeatable)")
    ap.add_argument("--sample", metavar="N", type=int, help="with --list: only N evenly spaced hits")
    ap.add_argument("--distinct", metavar="ID", help="print the distinct matched texts of a pattern with counts")
    ap.add_argument("--json", action="store_true", help="machine-readable summary")
    ap.add_argument("--hits", action="store_true", help="with --json: include every hit")
    ap.add_argument("--md", action="store_true", help="summary as a Markdown table")
    ap.add_argument("--pragmas", action="store_true", help="list every #pragma that occurs")
    ap.add_argument("--patterns", action="store_true", help="print the pattern table")
    ap.add_argument("--sdk", action="store_true",
                    help="also scan src/sdk and include/sdk (third-party reference code)")
    args = ap.parse_args(argv)

    for stream in (sys.stdout, sys.stderr):          # hit lines carry raw Latin-1 characters
        try:
            stream.reconfigure(encoding="utf-8", errors="replace")
        except (AttributeError, ValueError):
            pass

    if args.patterns:
        for p in P:
            print(f"{p['id']}  [{p['group']}, {p['scope']}]\n  what: {p['desc']}\n  fix:  {p['fix']}\n"
                  f"  find: {_regex_text(p)}\n")
        return 0

    if args.pragmas:
        table = pragma_table(args.sdk)
        print(f"{'count':>6} {'files':>6}  {'class':<8} pragma")
        for key, (cls, count, files) in sorted(table.items(), key=lambda kv: (kv[1][0], -kv[1][1], kv[0])):
            print(f"{count:>6} {files:>6}  {cls:<8} {key}")
        return 0

    wanted = list(args.list or [])
    if args.distinct:
        wanted.append(args.distinct)
    for pid in wanted:
        if pid not in BY_ID:
            print(f"unknown pattern id: {pid}\nknown ids: {', '.join(BY_ID)}", file=sys.stderr)
            return 2

    t0 = time.perf_counter()
    res, stats = scan(args.sdk, only=set(wanted) if wanted else None,
                      keep_hits=bool(args.list) or (args.json and args.hits))
    elapsed = time.perf_counter() - t0

    if args.distinct:
        for key, count in sorted(res[args.distinct]["distinct"].items(), key=lambda kv: (-kv[1], kv[0])):
            print(f"{count:>7}  {key}")
        return 0

    if args.list:
        for pid in args.list:
            hits = res[pid]["list"]
            if args.sample and len(hits) > args.sample:
                step = len(hits) / args.sample
                hits = [hits[int(i * step)] for i in range(args.sample)]
            for rel, line, text in hits:
                print(f"{rel}:{line}: {text[:240]}")
        return 0

    if args.json:
        out = {"root": ROOT.as_posix(), "sdk": args.sdk, "files": stats["files"], "bytes": stats["bytes"],
               "seconds": round(elapsed, 2), "areas": list(AREAS), "patterns": []}
        for p, r in _rows(res):
            item = {"id": p["id"], "group": p["group"], "scope": p["scope"], "description": p["desc"],
                    "replacement": p["fix"],
                    "regex": [a["src"] for a in p["alts"]] or None,
                    "matcher": p["custom"].__name__ if p["custom"] else "regex",
                    "hits": r["hits"], "files": r["files"], "hits_by_area": r["by_area"],
                    "files_by_area": r["files_by_area"]}
            if p["distinct"]:
                item["distinct"] = len(r["distinct"])
                item["top"] = sorted(r["distinct"].items(), key=lambda kv: (-kv[1], kv[0]))[:25]
            if args.hits:
                item["list"] = [{"path": rel, "line": line, "text": text} for rel, line, text in r["list"]]
            out["patterns"].append(item)
        json.dump(out, sys.stdout, indent=1)
        print()
        return 0

    if args.md:
        print_md(res, stats, args.sdk)
        return 0

    print_summary(res, stats, elapsed, args.sdk)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (BrokenPipeError, OSError) as exc:           # output piped into `head`
        if isinstance(exc, BrokenPipeError) or getattr(exc, "errno", None) in (22, 32):
            try:
                sys.stdout.close()
            except Exception:
                pass
            sys.exit(0)
        raise
