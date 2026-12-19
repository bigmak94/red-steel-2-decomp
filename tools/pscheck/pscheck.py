#!/usr/bin/env python3
"""pscheck: compare the plain C version of a paired-single routine with its original assembly.

The engine math sources keep two versions of such code:

    #ifdef __MWERKS__
    <the original code with CodeWarrior inline asm>
    #else
    // PORT NOTE: plain C form of the paired-single code above (tools/pscheck).
    <plain C/C++>
    #endif

For every function (or `#define`) that holds asm, this tool builds REF (the asm translated to C++ that
executes it on a model of the Gekko FPU, see gekko.h and translate.py) and PORT (the `#else` side),
compiles both into one small program with the host C++ compiler, runs them on the same inputs and
compares every output. Asm that has no `#else` side yet is reported as NOT CHECKED.

    python tools/pscheck/pscheck.py                       everything in src/LyN/MTH and src/LyN/math
    python tools/pscheck/pscheck.py FILE.cpp ...          the functions and macros of these files
    python tools/pscheck/pscheck.py fn_8003A7FC CosSin    these functions only
    python tools/pscheck/pscheck.py --selftest            the copies in tools/pscheck/selftest (with expected results)
    python tools/pscheck/pscheck.py --model-test          the direct test of the FPU model
    python tools/pscheck/pscheck.py --survey              mnemonics and operand forms used by the sources
    python tools/pscheck/pscheck.py --dry-run FILE.cpp    can the harness run the asm side? (checks nothing)

Results per function: PASS, FAIL (first failing input, expected, got) or NOT CHECKED (reason).
The exit code is 1 when anything FAILs (with --strict also when anything is NOT CHECKED).
See README.md in this folder for what a PASS does and does not mean.
"""
import argparse
import collections
import concurrent.futures
import os
import re
import shutil
import struct
import subprocess
import sys
import threading
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE))

import cwasm          # noqa: E402
import modelcases     # noqa: E402
import overrides      # noqa: E402
import translate      # noqa: E402

DEFAULT_DIRS = [ROOT / "src" / "LyN" / "MTH", ROOT / "src" / "LyN" / "math"]
INCLUDE_DIRS = [ROOT / "include"]
WORK = ROOT / "build" / "tmp" / "pscheck"
IDENT_RE = re.compile(cwasm.IDENT)


# --dry-run: build and run the translated asm against ITSELF. Nothing is compared with any C code, so
# nothing can PASS; the point is to learn, before the C side is written, whether the harness can handle
# a unit at all (translation, types, stand-ins, inputs, outputs, undefined register halves).
DRY_RUN = False

# Functions of the C library: when a source only declares one of these, both versions call the host's.
HOST_LIBM = frozenset("""sqrtf sqrt fabsf fabs sinf sin cosf cos tanf tan asinf asin acosf acos atanf atan
    atan2f atan2 floorf floor ceilf ceil fmodf fmod powf pow expf exp logf log""".split())


class NotChecked(Exception):
    """The unit cannot be checked; the message is the reason shown to the user."""


# ---------------------------------------------------------------------------------------------------
# Host compiler
# ---------------------------------------------------------------------------------------------------

def find_compiler():
    """The host C++ compiler: $CXX, else g++ on PATH, else the w64devkit copy under tools_src."""
    env = os.environ.get("CXX")
    if env:
        return env
    found = shutil.which("g++")
    if found:
        return found
    local = ROOT / "tools_src" / "w64devkit" / "bin" / ("g++.exe" if os.name == "nt" else "g++")
    if local.exists():
        return str(local)
    return None


def compile_command(cxx, source, exe):
    """Command line that builds one generated file. FP contraction is off: the C side must not be fused
    behind our back, and the model computes its own fused operations. Local variables without an
    initialiser start as zeros (-ftrivial-auto-var-init=zero, GCC 12 or later): the game passes
    uninitialised locals to callees that fill them, a stand-in callee reads what it is given, and both
    versions must then read the same thing."""
    cmd = [cxx, "-std=gnu++17", "-O1", "-ffp-contract=off", "-fno-fast-math", "-fno-strict-aliasing",
           "-ftrivial-auto-var-init=zero", "-w", "-I", str(HERE), str(source), "-o", str(exe)]
    if os.name == "nt":
        cmd.insert(1, "-static")
    return cmd


def run_tool(cmd, timeout):
    """Run a command; returns (exit code or None on timeout, stdout, stderr)."""
    env = dict(os.environ)
    if os.name == "nt":
        env["PATH"] = str(Path(cmd[0]).parent) + os.pathsep + env.get("PATH", "")
    try:
        p = subprocess.run(cmd, capture_output=True, timeout=timeout, env=env)
    except subprocess.TimeoutExpired:
        return None, "", "timed out after %d s" % timeout
    return p.returncode, p.stdout.decode("utf-8", "replace"), p.stderr.decode("utf-8", "replace")


# ---------------------------------------------------------------------------------------------------
# Data of the original program (constants the asm loads from .sdata2 and friends)
# ---------------------------------------------------------------------------------------------------

class GameData:
    """Reads the bytes of a data symbol from the original main.dol, located through symbols.txt."""

    def __init__(self):
        self.symbols = None
        self.sections = None
        self.dol = None
        self.problem = None
        self.loaded = False
        self.lock = threading.Lock()

    def _load(self):
        """Read symbols.txt and the DOL once. Units are generated from several threads: the first one
        loads, the others wait for it."""
        with self.lock:
            if not self.loaded:
                self._load_locked()
                self.loaded = True

    def _load_locked(self):
        self.symbols = {}
        sym_files = sorted((ROOT / "config").glob("*/symbols.txt"))
        dol_files = sorted((ROOT / "orig").glob("*/sys/main.dol"))
        if not sym_files or not dol_files:
            self.problem = "config/*/symbols.txt or orig/*/sys/main.dol not found"
            return
        pattern = re.compile(r"^(\S+) = [^:]+:0x([0-9A-Fa-f]+);(?:.*?\bsize:0x([0-9A-Fa-f]+))?")
        with open(sym_files[0], encoding="utf-8", errors="replace") as f:
            for line in f:
                m = pattern.match(line)
                if m:
                    self.symbols[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16) if m.group(3) else 0)
        self.dol = dol_files[0].read_bytes()
        offs = struct.unpack(">18I", self.dol[0x00:0x48])
        addrs = struct.unpack(">18I", self.dol[0x48:0x90])
        sizes = struct.unpack(">18I", self.dol[0x90:0xD8])
        self.sections = [(a, s, o) for o, a, s in zip(offs, addrs, sizes) if s]

    def read(self, name, size):
        """(bytes, note): the first `size` bytes of the symbol (zeros with a note for .bss).
        Raises NotChecked when the symbol or the DOL cannot be found."""
        self._load()
        if self.problem:
            raise NotChecked("needs the data of %s: %s" % (name, self.problem))
        if name in self.symbols:
            addr, sym_size = self.symbols[name]
        else:
            m = re.fullmatch(r"lbl_([0-9A-Fa-f]{8})", name)
            if not m:
                raise NotChecked("needs the data of %s, which is not in symbols.txt" % name)
            addr, sym_size = int(m.group(1), 16), 0
        size = max(size, sym_size)
        if size <= 0:
            raise NotChecked("cannot tell the size of the data symbol %s" % name)
        for a, s, o in self.sections:
            if a <= addr and addr + size <= a + s:
                return self.dol[o + addr - a:o + addr - a + size], None
        return bytes(size), "%s is not in the DOL image (.bss): provided as zeros" % name


GAME_DATA = GameData()


# ---------------------------------------------------------------------------------------------------
# Source files
# ---------------------------------------------------------------------------------------------------

class Decl:
    """A top-level item of one view of a file."""

    def __init__(self, view, item, rank, origin):
        self.view = view
        self.kind = item.kind
        self.names = item.names
        self.text = item.text(view.texts[rank])
        self.line = item.line
        self.start = item.start
        self.rank = rank
        self.function = item.function
        self.origin = origin            # the Source the item comes from (the file or one of its headers)
        self._sig = False

    @property
    def order(self):
        return (self.rank, self.line, self.start)

    @property
    def signature(self):
        if self._sig is False:
            header = self.function.header if self.function else self.text
            self._sig = cwasm.parse_signature(header)
        return self._sig

    @property
    def macro_has_params(self):
        return re.match(r"\s*#\s*define\s+" + cwasm.IDENT + r"\(", self.text) is not None


class View:
    """One preprocessed side of a file and of the headers it includes (headers first)."""

    def __init__(self, texts, origins):
        self.texts = texts
        self.decls = []
        self.by_name = collections.defaultdict(list)
        self.structs = {}
        for rank, (text, origin) in enumerate(zip(texts, origins)):
            for item in cwasm.split_items(text):
                d = Decl(self, item, rank, origin)
                self.decls.append(d)
                for n in d.names:
                    self.by_name[n].append(d)
                if d.kind == "type":
                    sd = cwasm.parse_struct(d.text)
                    if sd:
                        self.structs[sd.name] = sd

    def function(self, name, line=None):
        """The definition of a function, the one nearest to `line` when the name is not unique."""
        found = [d for d in self.by_name.get(name, []) if d.kind == "function" and d.rank == len(self.texts) - 1]
        if not found:
            return None
        if line is None:
            return found[0]
        return min(found, key=lambda d: abs(d.line - line))


class Source:
    """A source file (or header) read in all the forms the harness needs."""

    _cache = {}

    def __init__(self, path, is_header=False):
        self.path = Path(path)
        raw = self.path.read_text(encoding="utf-8", errors="replace")
        self.clean = cwasm.strip_comments(raw)
        self.conditionals = cwasm.find_conditionals(self.clean)
        self.mw_text = cwasm.select_side(self.clean, True)
        self.port_text = cwasm.select_side(self.clean, False)
        self.tr = translate.translate_source(self.mw_text)
        self.headers = []
        if not is_header:
            for m in re.finditer(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', self.clean, re.M):
                for base in [self.path.parent] + INCLUDE_DIRS:
                    cand = base / m.group(1)
                    if cand.exists():
                        self.headers.append(Source.load(cand, True))
                        break
            everything = self.headers + [self]
            self.ref = View([s.tr.text for s in everything], everything)
            self.port = View([s.port_text for s in everything], everything)
            self.mw = View([s.mw_text for s in everything], everything)

    @classmethod
    def load(cls, path, is_header=False):
        key = (str(Path(path).resolve()), is_header)
        if key not in cls._cache:
            cls._cache[key] = cls(path, is_header)
        return cls._cache[key]

    @property
    def display(self):
        try:
            return self.path.resolve().relative_to(ROOT).as_posix()
        except ValueError:
            return self.path.as_posix()

    def units(self):
        """Every function and macro of the file that holds asm. One whose asm is not inside an
        `#ifdef __MWERKS__` ... `#else` ... `#endif` alternative is listed too, with `no_c_side` set: it
        must show up as NOT CHECKED, not be passed over in silence."""
        found = {}
        functions = cwasm.find_functions(self.mw_text)
        macros = cwasm.find_macros(self.mw_text)

        def add(kind, name, line, pos):
            unit = found.setdefault((kind, name, line), Unit(self, kind, name, line))
            cond = next((c for c in self.conditionals if c.mw is not None and c.mw[0] <= pos < c.mw[1]), None)
            if cond is None:
                why = "its asm is not inside an `#ifdef __MWERKS__` / `#else` alternative: no plain C side yet"
            elif cond.port is None:
                why = "the `#ifdef __MWERKS__` at line %d has no `#else`: there is no plain C side to compare" % cond.line
            else:
                return
            if unit.no_c_side is None:
                unit.no_c_side = why

        for fn in functions:
            if fn.whole_asm:
                add("function", fn.name, fn.line, fn.body_start)
        for blk in cwasm.find_asm_blocks(self.mw_text, 0, len(self.mw_text)):
            macro = next((m for m in macros if m[2] <= blk.start < m[3]), None)
            if macro:
                add("macro", macro[0], macro[4], blk.start)
                continue
            fn = next((f for f in functions if f.start <= blk.start < f.end), None)
            if fn:
                add("function", fn.name, fn.line, blk.start)
        return sorted(found.values(), key=lambda u: u.line)


class Unit:
    """One thing to check: a function or a macro of a source file."""

    def __init__(self, source, kind, name, line):
        self.source = source
        self.kind = kind
        self.name = name
        self.line = line
        self.no_c_side = None       # why there is no plain C side to compare with (None: there is one)
        self.status = None          # PASS / FAIL / NOT CHECKED
        self.reason = ""            # NOT CHECKED reason or FAIL detail
        self.stats = {}
        self.notes = []
        self.callees = []           # (name, "stand-in" | "real")
        self.generated = None
        self.compiler_output = ""

    @property
    def label(self):
        return "%s%s" % (self.name, " (macro)" if self.kind == "macro" else "")


# ---------------------------------------------------------------------------------------------------
# Building the generated program of a unit
# ---------------------------------------------------------------------------------------------------

def c_string(text):
    return '"' + text.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n") + '"'


def c_ident(text):
    return re.sub(r"\W", "_", text)


def strip_linkage(text):
    """Remove `extern "C"` (the two versions live in two namespaces and must not share a C symbol)."""
    return re.sub(r'\bextern\s*"C(?:\+\+)?"\s*', "", text)


def resolve(view, name, user, text, real_names):
    """Declarations that the identifier `name`, used inside `user` (whose relevant text is `text`),
    refers to: list of (role, Decl) with role type / var / macro / real / standin."""
    cands = view.by_name.get(name)
    if not cands:
        return []
    out = []
    called = re.search(r"(?<![\w$])" + re.escape(name) + r"\s*\(", text) is not None
    funcs = [c for c in cands if c.kind == "function"]
    protos = [c for c in cands if c.kind == "proto"]
    if (funcs or protos) and called and name not in user.names:
        if not funcs and name in HOST_LIBM:
            out.append(("host", protos[0]))
        elif funcs:
            out.append(("real" if name in real_names else "standin", funcs[0]))
        else:
            out.append(("standin", protos[0]))
    defines = [c for c in cands if c.kind == "define" and c is not user and
               (c.rank, c.start) < (user.rank, user.start)]
    if defines:
        d = max(defines, key=lambda c: (c.rank, c.start))
        if called or not d.macro_has_params:
            out.append(("macro", d))
    for c in cands:
        if c.kind in ("type", "var") and c is not user:
            out.append((c.kind, c))
    return out


class Closure:
    """Everything a set of root functions needs from one view."""

    def __init__(self, view, roots, real_names):
        self.view = view
        self.real_names = real_names
        self.types_vars = []
        self.reals = list(roots)
        self.standins = {}
        self.host = set()           # C library functions left to the host
        self.macros = []
        seen = set(id(r) for r in roots)
        work = [(r, r.text) for r in roots]
        while work:
            user, text = work.pop()
            for name in set(IDENT_RE.findall(text)):
                for role, dep in resolve(view, name, user, text, real_names):
                    if role == "host":
                        self.host.add(name)
                        continue
                    if role == "standin":
                        if dep.names[0] not in self.standins:
                            self.standins[dep.names[0]] = dep
                            header = dep.function.header if dep.function else dep.text
                            work.append((dep, header))
                        continue
                    if id(dep) in seen:
                        continue
                    seen.add(id(dep))
                    if role == "real":
                        self.reals.append(dep)
                    elif role == "macro":
                        self.macros.append(dep)
                    else:
                        self.types_vars.append(dep)
                    work.append((dep, dep.text))

    def macros_of(self, decl, text=None):
        """The macro definitions in force for a declaration, dependencies first."""
        out = []
        seen = set()

        def visit(user, t):
            for name in set(IDENT_RE.findall(t)):
                for role, dep in resolve(self.view, name, user, t, self.real_names):
                    if role == "macro" and id(dep) not in seen:
                        seen.add(id(dep))
                        visit(dep, dep.text)
                        out.append(dep)

        visit(decl, text if text is not None else decl.text)
        return out


def line_directive(decl):
    return '#line %d "%s"' % (decl.line, decl.origin.display)


def emit_macros(macros):
    lines = []
    for m in macros:
        lines.append("#undef %s" % m.names[0])
        lines.append(line_directive(m))
        lines.append(m.text)
    return lines


# CodeWarrior intrinsics that the C code of the sources calls, with what they mean on the host.
# The value None marks one the harness will not stand in for (the reason is shown).
MW_INTRINSICS = {
    "__fsel": ("static inline double pscheck_fsel(double a, double b, double c) { return a >= -0.0 ? b : c; }\n"
               "#define __fsel(a, b, c) pscheck_fsel(a, b, c)", "fsel: a >= 0 ? b : c"),
    "__fabs": ("#define __fabs(x) std::fabs((double)(x))", "fabs"),
    "__fabsf": ("#define __fabsf(x) std::fabs((float)(x))", "fabs on a float"),
    "__fnabs": ("#define __fnabs(x) (-std::fabs((double)(x)))", "fnabs"),
    "__fres": (None, "the hardware reciprocal estimate table is not modelled"),
    "__frsqrte": (None, "use the frsqrte instruction in an asm block; the intrinsic is not wired to the model"),
}


def var_shape(decl, name, structs):
    """(base type, element count, is_const) of a variable declaration, or None when it is not a plain
    object or array of a type this tool can lay out."""
    text = " ".join(strip_linkage(decl.text).rstrip(";").split())
    text = re.split(r"=", text, maxsplit=1)[0].strip()
    m = re.match(r"(?:(?:extern|static)\s+)*(.*?)\b" + re.escape(name) + r"\s*((?:\[[^\]]*\])*)\s*$", text)
    if not m or "*" in m.group(1) or "," in m.group(1) or "&" in m.group(1):
        return None
    words = m.group(1).split()
    base = " ".join(w for w in words if w not in ("const", "volatile", "struct", "class"))
    count = 1
    for d in re.findall(r"\[([^\]]*)\]", m.group(2)):
        try:
            count *= int(eval(d, {"__builtins__": {}}, {}))
        except Exception:
            return None
    try:
        cwasm.wii_layout(base, structs)
    except cwasm.LayoutError:
        return None
    return base, count, "const" in words


def data_definition(decl, structs):
    """C++ lines that provide an `extern` data symbol with the bytes of the original program, and an
    optional note. The storage is an array of words in host byte order (each word has the value of the
    big-endian word of the DOL), aliased through a macro of the symbol's name."""
    text = " ".join(strip_linkage(decl.text).rstrip(";").split())
    name = decl.names[0]
    m = re.match(r"extern\s+(.*?)\b" + re.escape(name) + r"\s*((?:\[[^\]]*\])*)\s*$", text)
    if not m:
        raise NotChecked("data declaration '%s' not understood" % text)
    ctype, dims_text = m.group(1).strip(), m.group(2)
    if "*" in ctype:
        raise NotChecked("data symbol %s is a pointer: its target cannot be rebuilt on the host" % name)
    base = " ".join(w for w in ctype.split() if w not in ("const", "volatile", "struct", "class"))
    try:
        elem_size, _align, leaves = cwasm.wii_layout(base, structs)
    except cwasm.LayoutError as e:
        raise NotChecked("data symbol %s: %s" % (name, e))
    count = 1
    unsized = False
    for d in re.findall(r"\[([^\]]*)\]", dims_text):
        if not d.strip():
            unsized = True
            continue
        try:
            count *= int(eval(d, {"__builtins__": {}}, {}))
        except Exception:
            raise NotChecked("array size of data symbol %s is not a constant" % name)
    data, note = GAME_DATA.read(name, 0 if unsized else elem_size * count)
    if unsized:
        count = len(data) // elem_size
        dims_text = dims_text.replace("[]", "[%d]" % count, 1)
    data = data[:elem_size * count]
    is_const = "const" in ctype.split()
    kinds = {k for _o, k, _e, _t, _g in leaves}
    notes = [note] if note else []
    if kinds <= {"b"}:
        storage, values = "uint8_t", ["0x%02X" % b for b in data]
    elif kinds <= {"h"}:
        storage, values = "uint16_t", ["0x%04X" % v for v in struct.unpack(">%dH" % (len(data) // 2), data)]
    else:
        if kinds & {"b", "h"}:
            notes.append("data symbol %s mixes field sizes: provided as 32-bit words, its 8/16-bit fields would "
                         "read wrong on a little-endian host" % name)
        if kinds & {"d", "q"}:
            notes.append("data symbol %s is declared as a 64-bit type: provided as two 32-bit words in memory "
                         "order (what psq_l/lfs read); C code reading it as a double would not get its value" % name)
        if "p" in kinds:
            raise NotChecked("data symbol %s contains pointers" % name)
        data = data + bytes(-len(data) % 4)
        storage, values = "uint32_t", ["0x%08Xu" % v for v in struct.unpack(">%dI" % (len(data) // 4), data)]
    raw = "pscheck_data_" + name
    lines = ["alignas(8) static %s%s %s[] = {%s};" % ("const " if is_const else "", storage, raw, ", ".join(values))]
    if dims_text:
        lines.append("#define %s (*(%s (*)%s)%s)" % (name, ctype, dims_text, raw))
    else:
        lines.append("#define %s (*(%s*)%s)" % (name, ctype, raw))
    return lines, notes


class Layouts:
    """Collects the struct layouts the generated program needs and emits their tables."""

    def __init__(self, structs):
        self.structs = structs
        self.done = {}

    def get(self, type_name):
        """Name of the C++ Layout object for a type. Raises cwasm.LayoutError."""
        type_name = " ".join(type_name.split())
        if type_name not in self.done:
            size, _align, leaves = cwasm.wii_layout(type_name, self.structs)
            self.done[type_name] = (size, leaves)
        return "LAYOUT_" + c_ident(type_name)

    def emit(self):
        lines = []
        for type_name, (size, leaves) in self.done.items():
            ident = c_ident(type_name)
            rows = ["    {%s, '%s', sizeof(%s), %d, 0x%X}," % (expr, kind, htype, group, off)
                    for off, kind, expr, htype, group in leaves]
            lines.append("static const pscheck::Leaf LEAVES_%s[] = {\n%s\n};" % (ident, "\n".join(rows)))
            lines.append("static const pscheck::Layout LAYOUT_%s = {%s, sizeof(%s), 0x%X, LEAVES_%s, %d};"
                         % (ident, c_string(type_name), type_name, size, ident, len(leaves)))
        return lines


def standin_definition(decl, layouts, enum_names):
    """C++ definition of the deterministic stand-in for a function the unit calls."""
    sig = decl.signature
    if sig is None:
        raise NotChecked("cannot build a stand-in for '%s': declaration not understood" % decl.names[0])
    if sig.is_member:
        raise NotChecked("calls the member function %s, for which no stand-in can be built" % sig.name)
    body = ["    pscheck::Stub pscheck_stub(%s);" % c_string(sig.name)]
    outs = []
    for p in sig.params:
        kind, base = cwasm.classify_type(p.type, enum_names)
        if kind in ("float", "double", "int"):
            body.append("    pscheck_stub.in_value((double)%s);" % p.name)
        elif kind in ("ptr", "ref"):
            try:
                layout = layouts.get(base)
            except cwasm.LayoutError:
                continue            # opaque object: neither read nor written by the stand-in
            ptr = ("&" if kind == "ref" else "") + p.name
            body.append("    pscheck_stub.in_object(%s, %s);" % (ptr, layout))
            if "const" not in p.type.split("*")[0].split("&")[0].split():
                outs.append("    pscheck_stub.out_object((void*)%s, %s);" % (ptr, layout))
        else:
            raise NotChecked("cannot build a stand-in for %s: parameter '%s %s' is passed by value"
                             % (sig.name, p.type, p.name))
    body += outs
    rkind, _ = cwasm.classify_type(sig.ret, enum_names)
    if rkind in ("float", "double"):
        body.append("    return (%s)pscheck_stub.out_value();" % sig.ret)
    elif rkind == "int":
        body.append("    return (%s)(pscheck_stub.out_value() > 0.0);" % sig.ret)
    elif rkind == "ptr":
        body.append("    return 0;")
    elif rkind != "void":
        raise NotChecked("cannot build a stand-in for %s: return type '%s'" % (sig.name, sig.ret))
    quals = ""
    return "%s%s {\n%s\n}" % (quals, sig.declaration(), "\n".join(body))


def macro_unit_functions(unit):
    """For a macro unit: the texts of the two wrapper functions that expand it, and their signature."""
    src = unit.source
    mw_macro = next((m for m in cwasm.find_macros(src.mw_text) if m[0] == unit.name and m[4] == unit.line), None)
    if mw_macro is None:
        raise NotChecked("macro definition not found")
    head = re.match(r"\s*\(([^)]*)\)", mw_macro[1])
    if not head:
        raise NotChecked("macro without parameters")
    params = [p.strip() for p in head.group(1).split(",") if p.strip()]
    body = mw_macro[1][head.end():]
    typed = []
    for p in params:
        m = re.search(r"\bregister\s+([^=;]*?)(" + cwasm.IDENT + r")\s*=\s*(?:\([\w\s*]+\)\s*)?\(?\s*" + re.escape(p) + r"\s*\)?\s*[;,]", body)
        if not m:
            raise NotChecked("cannot tell the type of macro parameter '%s' (it is not copied into a typed "
                             "register variable; if it names a register of the caller, check the function "
                             "that uses the macro instead)" % p)
        ptype = " ".join(m.group(1).split())
        if ptype in ("float", "double"):
            typed.append("%s %s" % (ptype, p))
        else:
            typed.append("%s %s" % (ptype, p))
    name = "pscheck_macro_" + unit.name
    decl = "void %s(%s)" % (name, ", ".join(typed))
    call = "%s(%s);" % (unit.name, ", ".join(params))
    return name, decl, call


class Pseudo:
    """A function the harness writes itself (the wrapper that expands a macro), shaped like a Decl."""

    def __init__(self, view, name, text, line, origin, header):
        self.view = view
        self.kind = "function"
        self.names = [name]
        self.text = text
        self.line = line
        self.start = 1 << 60
        self.rank = len(view.texts) - 1
        self.function = cwasm.Function(name, header, 0, 0, 0, line, False)
        self.origin = origin
        self.signature = cwasm.parse_signature(header)

    @property
    def order(self):
        return (self.rank, self.line, self.start)


def generate(unit):
    """C++ text of the program that checks one unit. Raises NotChecked."""
    src = unit.source
    ov = overrides.get(unit.name)
    if unit.no_c_side is not None and not DRY_RUN:
        raise NotChecked(unit.no_c_side)
    port_view = src.ref if DRY_RUN else src.port
    enum_names = set()
    for part in [src] + src.headers:
        enum_names |= translate.enum_type_names(part.mw_text) | translate.enum_type_names(part.port_text)

    all_units = src.units()
    mw_function_names = {d.names[0] for d in src.mw.decls if d.kind == "function"}
    port_function_names = {d.names[0] for d in port_view.decls if d.kind == "function"}

    def translatable(name, line):
        info = src.tr.functions.get((name, line))
        return info is None or info.unsupported is None

    real_ref = {u.name for u in all_units if u.kind == "function" and "::" not in u.name and
                translatable(u.name, u.line) and port_view.function(u.name) is not None}
    real_port = set(real_ref) | (port_function_names - mw_function_names)
    real_ref |= {n for n in (mw_function_names - port_function_names)
                 if all(translatable(n, d.line) for d in src.mw.by_name[n] if d.kind == "function")}

    if unit.kind == "function":
        if "::" in unit.name:
            raise NotChecked("member function: a whole-function check needs the class; not supported yet "
                             "(check the helper or macro that holds the asm instead)")
        info = src.tr.functions.get((unit.name, unit.line))
        if info is not None and info.unsupported:
            raise NotChecked("asm not translated: " + info.unsupported)
        ref_root = src.ref.function(unit.name, unit.line)
        port_root = port_view.function(unit.name, unit.line)
        if ref_root is None:
            raise NotChecked("function definition not found on the __MWERKS__ side")
        if port_root is None:
            raise NotChecked("no definition of %s on the #else side" % unit.name)
        whole_sig = src.tr.whole.get((unit.name, unit.line))
        mw_decl = src.mw.function(unit.name, unit.line)
        sig = whole_sig or mw_decl.signature
        port_sig = port_root.signature
        call_name = unit.name
    else:
        key = (unit.name, unit.line)
        info = src.tr.macros.get(key)
        if info is not None and info.unsupported:
            raise NotChecked("asm not translated: " + info.unsupported)
        name, decl, call = macro_unit_functions(unit)
        if not any(d.kind == "define" for d in port_view.by_name.get(unit.name, [])):
            raise NotChecked("no #define of %s on the #else side" % unit.name)
        ref_text = translate.rewrite_register_variables("%s { gekko::Frame gk; (void)gk; %s }" % (decl, call))
        ref_root = Pseudo(src.ref, name, ref_text, unit.line + 1, src, decl)
        port_root = Pseudo(port_view, name, ref_text if DRY_RUN else "%s { %s }" % (decl, call), unit.line + 1, src, decl)
        # the wrappers sit just after the macro: use the definition in force there
        for root, view in ((ref_root, src.ref), (port_root, port_view)):
            defs = [d for d in view.by_name.get(unit.name, []) if d.kind == "define" and d.rank == root.rank]
            near = min(defs, key=lambda d: abs(d.line - unit.line))
            root.start = near.start + len(near.text) + 1
            root.line = near.line + near.text.count("\n") + 1
        whole_sig = None
        sig = ref_root.signature
        port_sig = port_root.signature
        call_name = name
    if DRY_RUN:
        port_sig = sig
    if sig is None or port_sig is None:
        raise NotChecked("function header not understood")

    ref_c = Closure(src.ref, [ref_root], real_ref)
    port_c = Closure(port_view, [port_root], real_port)

    for m in ref_c.macros:
        minfo = m.origin.tr.macros.get((m.names[0], m.line))
        if minfo is not None and minfo.unsupported:
            raise NotChecked("asm of macro %s not translated: %s" % (m.names[0], minfo.unsupported))
    for d in ref_c.reals:
        dinfo = d.origin.tr.functions.get((d.names[0], d.line)) if d.function else None
        if dinfo is not None and dinfo.unsupported:
            raise NotChecked("asm of %s not translated: %s" % (d.names[0], dinfo.unsupported))

    notes = []
    if ov["why"]:
        notes.append("override: " + ov["why"])
    code_text = " ".join(d.text for c in (ref_c, port_c) for d in c.reals + c.macros)
    intrinsic_lines = []
    for name, (definition, meaning) in sorted(MW_INTRINSICS.items()):
        if not re.search(r"(?<![\w$])" + re.escape(name) + r"\s*\(", code_text):
            continue
        if definition is None:
            raise NotChecked("the C code calls the compiler intrinsic %s: %s" % (name, meaning))
        intrinsic_lines.append(definition)
        notes.append("the C code calls the CodeWarrior intrinsic %s; the harness defines it for the host (%s)"
                     % (name, meaning))
    structs = dict(src.port.structs)
    structs.update(src.ref.structs)
    layouts = Layouts(structs)

    out = ["// Generated by tools/pscheck/pscheck.py for %s of %s. Do not edit." % (unit.label, src.display),
           "#include <cmath>", "#include <math.h>", "#include <cstddef>", "#include <cstdint>", "#include <cstdio>",
           "#include <cstdlib>", "#include <cstring>", '#include "gekko.h"', '#include "pscheck_rt.h"', ""]
    out += intrinsic_lines

    # ---- shared declarations: types and data, in file order
    shared = {}
    for c in (ref_c, port_c):
        for d in c.types_vars:
            shared.setdefault((d.kind, " ".join(d.text.split())), (d, c))
    global_rows = []
    for d, c in sorted(shared.values(), key=lambda dc: dc[0].order):
        used = c.macros_of(d)
        out += emit_macros(used)
        text = strip_linkage(d.text)
        if d.kind == "var" and re.match(r"\s*extern\b", text) and "=" not in text:
            lines, data_notes = data_definition(d, structs)
            notes += [n for n in data_notes if n]
            out += lines
        else:
            out.append(line_directive(d))
            out.append(text)
        out += ["#undef %s" % m.names[0] for m in used]
        if d.kind == "var":
            for name in d.names:
                shape = var_shape(d, name, structs)
                if shape is None and re.search(r"\bconst\b", re.split(r"=", text, maxsplit=1)[0]):
                    continue
                if shape is not None and shape[2]:
                    continue                    # const data: an input, never an output
                if shape is None:
                    global_rows.append((name, None, 1))
                    notes.append("global '%s' is used by both versions: put back before each run; its type is not "
                                 "known to the harness, so a difference in it cannot be judged" % name)
                else:
                    global_rows.append((name, layouts.get(shape[0]), shape[1]))
                    notes.append("global '%s' is used by both versions: put back before each run and compared "
                                 "like an output" % name)
    out.append("")

    # ---- stand-ins for the functions both versions call
    standins = dict(ref_c.standins)
    for name, d in port_c.standins.items():
        standins.setdefault(name, d)
    standin_text = []
    for name in sorted(standins):
        standin_text.append(standin_definition(standins[name], layouts, enum_names))
        unit.callees.append((name, "stand-in"))
    for d in ref_c.reals[1:]:
        unit.callees.append((d.names[0], "real (translated asm / C version)"))
    for name in sorted(ref_c.host | port_c.host):
        unit.callees.append((name, "C library of the host"))

    # ---- parameters of the unit
    params = []
    args_ref, args_port = [], []
    ptr_types = {}
    if len(sig.params) != len(port_sig.params):
        raise NotChecked("the two sides declare different parameter lists")
    if len(sig.params) > 16:
        raise NotChecked("more than 16 parameters")
    for k, (p, q) in enumerate(zip(sig.params, port_sig.params)):
        kind, base = cwasm.classify_type(p.type, enum_names)
        qkind, qbase = cwasm.classify_type(q.type, enum_names)
        if (kind, base) != (qkind, qbase):
            raise NotChecked("parameter %d differs between the two sides ('%s' / '%s')" % (k + 1, p.type, q.type))
        dom = ov["domain"].get(p.name)
        dom_text = "true, %r, %r" % (float(dom[0]), float(dom[1])) if dom else "false, 0, 0"
        if kind in ("float", "double"):
            params.append('{%s, \'f\', 0, 1, %s}' % (c_string(p.name), dom_text))
            if whole_sig and ov["ps1_args"].get(p.name) == "same":
                args_ref.append("gekko::Reg%s(gekko::lit(a.f[%d]))" % ("F" if kind == "float" else "D", k))
            else:
                args_ref.append("(%s)a.f[%d]" % (kind, k))
            args_port.append("(%s)a.f[%d]" % (qkind, k))
        elif kind == "int":
            params.append('{%s, \'i\', 0, 1, %s}' % (c_string(p.name), dom_text))
            args_ref.append("(%s)a.i[%d]" % (p.type, k))
            args_port.append("(%s)a.i[%d]" % (q.type, k))
        elif kind in ("ptr", "ref"):
            try:
                layout = layouts.get(base)
            except cwasm.LayoutError as e:
                raise NotChecked("cannot build an input for parameter '%s': %s" % (p.name, e))
            count = ov["array"].get(p.name, overrides.FLOAT_POINTER_COUNT if base == "float" else 1)
            params.append('{%s, \'p\', &%s, %d, false, 0, 0}' % (c_string(p.name), layout, count))
            ptr_types[k] = (base, count)
            if kind == "ptr":
                args_ref.append("(%s)a.ptr[%d]" % (p.type, k))
                args_port.append("(%s)a.ptr[%d]" % (q.type, k))
            else:
                args_ref.append("*(%s*)a.ptr[%d]" % (base, k))
                args_port.append("*(%s*)a.ptr[%d]" % (base, k))
        else:
            raise NotChecked("parameter '%s %s' is of a kind the harness cannot build" % (p.type, p.name))

    # register variables used as base registers: the asm offsets must match the host layout
    extra_layouts = []
    fn_info = src.tr.functions.get((unit.name, unit.line)) if unit.kind == "function" else src.tr.macros.get((unit.name, unit.line))
    if fn_info is not None:
        scope = ref_root.text
        for var, disp in sorted(fn_info.mem_bases.items()):
            m = re.search(r"([A-Za-z_][\w ]*?)\s*\*\s*(?:const\s+)?" + re.escape(var) + r"\s*[=;,)]", scope)
            if not m:
                continue
            base = " ".join(w for w in m.group(1).split() if w not in ("const", "volatile", "struct", "register"))
            if base in ("float", "char", "unsigned char", "void") or disp == 0:
                continue
            try:
                extra_layouts.append(layouts.get(base))
            except cwasm.LayoutError as e:
                raise NotChecked("the asm addresses memory through '%s' (%s*) with an offset, and the layout of that "
                                 "type cannot be verified: %s" % (var, base, e))

    # aliasing patterns: each pair of pointer parameters to the same type, then all of them together
    n = len(sig.params)
    patterns = [list(range(n))]
    if not ov["no_alias"]:
        ks = sorted(ptr_types)
        for i, a in enumerate(ks):
            for b in ks[i + 1:]:
                if ptr_types[a] == ptr_types[b]:
                    row = list(range(n))
                    row[b] = a
                    patterns.append(row)
        groups = collections.defaultdict(list)
        for k in ks:
            groups[ptr_types[k]].append(k)
        row = list(range(n))
        for members in groups.values():
            for k in members[1:]:
                row[k] = members[0]
        if row not in patterns:
            patterns.append(row)

    # ---- return values
    rkind, _ = cwasm.classify_type(sig.ret, enum_names)
    prkind, _ = cwasm.classify_type(port_sig.ret, enum_names)
    ref_call = "ref::%s(%s)" % (call_name, ", ".join(args_ref))
    port_call = "port::%s(%s)" % (call_name, ", ".join(args_port))
    if ov["pair_return"]:
        if not whole_sig or rkind not in ("float", "double"):
            raise NotChecked("pair_return is set but the function is not a whole-asm function returning in f1")
        ref_stmt = "pscheck::ret_set_reg(r, %s, true);" % ref_call
        port_stmt = "pscheck::ret_set_pair(r, %s);" % port_call
        if not DRY_RUN and prkind in ("float", "double", "int", "void", "ptr"):
            raise NotChecked("the asm returns a pair in f1 (pair_return override): the C version must return a "
                             "struct of two floats, not '%s'" % port_sig.ret)
    else:
        if rkind != prkind:
            raise NotChecked("the two sides return different types ('%s' / '%s')" % (sig.ret, port_sig.ret))
        if rkind == "void":
            ref_stmt, port_stmt = ref_call + ";", port_call + ";"
        elif rkind in ("float", "double"):
            ref_stmt = ("pscheck::ret_set_reg(r, %s, false);" if whole_sig else "pscheck::ret_set(r, %s);") % ref_call
            port_stmt = "pscheck::ret_set(r, %s);" % port_call
        elif rkind == "int":
            ref_stmt = "pscheck::ret_set_int(r, (long long)%s);" % ref_call
            port_stmt = "pscheck::ret_set_int(r, (long long)%s);" % port_call
        else:
            raise NotChecked("return type '%s' is of a kind the harness cannot compare" % sig.ret)

    if DRY_RUN:
        port_stmt = ref_stmt.replace(ref_call, "port::%s(%s)" % (call_name, ", ".join(args_ref)))
    out += layouts.emit()
    out.append("")
    out += standin_text
    out.append("")

    # ---- the two versions
    for label, c in (("ref", ref_c), ("port", port_c)):
        out.append("namespace %s {" % label)
        reals = sorted(c.reals, key=lambda d: d.order)
        for d in reals:
            header = d.function.header if d.function else d.text
            used = c.macros_of(d, header)
            out += emit_macros(used)
            out.append(strip_linkage(header) + ";")
            out += ["#undef %s" % m.names[0] for m in used]
        for d in reals:
            used = c.macros_of(d)
            out += emit_macros(used)
            out.append(line_directive(d))
            out.append(strip_linkage(d.text))
            out += ["#undef %s" % m.names[0] for m in used]
        out.append("}  // namespace %s" % label)
        out.append("")

    out.append('#line 1 "pscheck driver"')
    out.append("static const pscheck::ParamDesc PARAMS[] = {\n    %s\n};" % ",\n    ".join(params or ['{"", 0, 0, 0, false, 0, 0}']))
    out.append("static const int ALIAS[] = {%s};" % ", ".join(str(v) for row in patterns for v in row) if n else
               "static const int ALIAS[] = {0};")
    out.append("static const char* NOTES[] = {%s};" % ", ".join([c_string(x) for x in notes] + ["0"]))
    out.append("static const pscheck::GlobalDesc GLOBALS[] = {%s};" % ", ".join(
        ["{%s, (void*)&%s, sizeof(%s), %s, %d}" % (c_string(g), g, g, ("&" + lay) if lay else "0", cnt)
         for g, lay, cnt in global_rows] + ["{0, 0, 0, 0, 0}"]))
    out.append("static void call_ref(const pscheck::Args& a, pscheck::Ret& r) { %s }" % ref_stmt)
    out.append("static void call_port(const pscheck::Args& a, pscheck::Ret& r) { %s }" % port_stmt)
    out.append("int main() {")
    for lay in sorted(set(extra_layouts)):
        out.append("    if (pscheck::layout_problem(%s)) return 0;" % lay)
    out.append("    pscheck::UnitDesc u = {%s, PARAMS, %d, ALIAS, %d, %r, %d, 0x%Xu, %s, NOTES, %d, GLOBALS, %d};"
               % (c_string(unit.name), n, len(patterns), float(ov["tolerance"]), int(ov["cases"]), overrides.SEED,
                  "true" if ov["assume_ps1_copy"] else "false", len(notes), len(global_rows)))
    out.append("    return pscheck::run_unit(u, call_ref, call_port);")
    out.append("}")
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------------------------------------------
# Running
# ---------------------------------------------------------------------------------------------------

def parse_program_output(unit, code, stdout, stderr):
    """Fill the unit's status from what its program printed."""
    fields = {}
    detail = []
    in_detail = False
    for line in stdout.splitlines():
        if line == "DETAIL<<":
            in_detail = True
        elif line == "DETAIL>>":
            in_detail = False
        elif in_detail:
            detail.append(line)
        elif line.startswith("NOTE "):
            unit.notes.append(line[5:])
        elif " " in line:
            k, v = line.split(" ", 1)
            fields[k] = v
    if "CRASH" in fields:
        where = fields["CRASH"]
        if where.startswith("PORT"):
            unit.status = "FAIL"
            unit.reason = "the C version crashed (%s) where the asm did not" % where
        else:
            unit.status = "NOT CHECKED"
            unit.reason = "the harness crashed in %s" % where
        return
    status = fields.get("STATUS")
    for k in ("CASES", "ASMCASES", "OUTPUTS", "MAXABS", "MAXREL", "MAXUNITS", "TOLERANCE", "FAILURES"):
        if k in fields:
            unit.stats[k] = fields[k]
    if status == "PASS":
        unit.status = "REF RUNS" if DRY_RUN else "PASS"
    elif status == "FAIL" and DRY_RUN:
        unit.status = "NOT CHECKED"
        unit.reason = ("the translated asm does not give the same result twice on the same input (it depends on "
                       "something the harness does not put back): " + " ".join(" ".join(detail).split())[:300])
    elif status == "FAIL":
        unit.status = "FAIL"
        unit.reason = "\n".join(detail)
    elif status == "NOTCHECKED":
        unit.status = "NOT CHECKED"
        unit.reason = fields.get("REASON", "")
    else:
        unit.status = "NOT CHECKED"
        unit.reason = "the check program ended without a verdict (exit code %s) %s" % (code, stderr.strip()[:200])


def first_error(text):
    """The first compiler error line, shortened."""
    for line in text.splitlines():
        if "error" in line:
            return " ".join(line.split())[:300]
    return " ".join(text.split())[:300]


def check_unit(unit, cxx, keep):
    """Generate, build and run the check of one unit; fills unit.status and friends."""
    try:
        code = generate(unit)
    except NotChecked as e:
        unit.status, unit.reason = "NOT CHECKED", str(e)
        return unit
    folder = WORK / "gen" / c_ident(unit.source.display)
    folder.mkdir(parents=True, exist_ok=True)
    stem = "%s_L%d" % (c_ident(unit.name), unit.line)
    cpp = folder / (stem + ".cpp")
    exe = folder / (stem + (".exe" if os.name == "nt" else ""))
    cpp.write_text(code, encoding="utf-8", newline="\n")
    unit.generated = cpp
    rc, out, err = run_tool(compile_command(cxx, cpp, exe), 300)
    unit.compiler_output = err
    if rc != 0:
        unit.status = "NOT CHECKED"
        unit.reason = "does not compile on the host: " + first_error(err)
        return unit
    rc, out, err = run_tool([str(exe)], 120)
    if rc is None:
        unit.status, unit.reason = "NOT CHECKED", "the check program did not finish in 120 s (endless loop?)"
    else:
        parse_program_output(unit, rc, out, err)
    if not keep:
        try:
            exe.unlink()
        except OSError:
            pass
    return unit


def print_unit(unit, verbose):
    s = unit.stats
    head = "  %-12s %s  (line %d)" % (unit.status, unit.label, unit.line)
    if unit.status == "REF RUNS":
        head += "  %s cases, %s output values (asm against itself: nothing was checked)" % (
            s.get("CASES", "?"), s.get("OUTPUTS", "?"))
    if unit.status == "PASS":
        head += "  %s cases, %s output values, max abs err %s, max rel err %s, worst %s of %s allowed units" % (
            s.get("CASES", "?"), s.get("OUTPUTS", "?"), s.get("MAXABS", "?"), s.get("MAXREL", "?"),
            s.get("MAXUNITS", "?"), s.get("TOLERANCE", "?"))
    if unit.status in ("PASS", "REF RUNS"):
        if s.get("ASMCASES") != s.get("CASES"):
            head += "; the asm ran in %s of the cases" % s.get("ASMCASES", "?")
    print(head)
    pad = " " * 15
    if unit.status == "FAIL":
        if s.get("FAILURES"):
            print("%s%s of %s cases differ; first:" % (pad, s["FAILURES"], s.get("CASES", "?")))
        for line in unit.reason.splitlines():
            print(pad + line)
    elif unit.status == "NOT CHECKED":
        print(pad + "reason: " + unit.reason)
    if unit.callees and unit.status != "NOT CHECKED":
        print(pad + "callees: " + ", ".join("%s [%s]" % c for c in unit.callees))
    for n in unit.notes:
        print(pad + "note: " + n)
    if verbose:
        if unit.generated:
            print(pad + "generated: " + str(unit.generated))
        if unit.compiler_output.strip() and unit.status == "NOT CHECKED":
            for line in unit.compiler_output.strip().splitlines()[:30]:
                print(pad + "| " + line)


def collect_units(args_items):
    """Units selected by the command line: paths select files, other words select names."""
    files = []
    names = []
    for item in args_items:
        p = Path(item)
        if p.is_dir():
            files += sorted(p.glob("*.cpp")) + sorted(p.glob("*.h"))
        elif p.exists():
            files.append(p)
        else:
            names.append(item)
    if not files:
        for d in DEFAULT_DIRS:
            files += sorted(d.glob("*.cpp"))
    units = []
    for f in files:
        text = Path(f).read_text(encoding="utf-8", errors="replace")
        if not re.search(r"\basm\b", text):
            continue
        units += Source.load(f).units()
    if names:
        wanted = set(names)
        units = [u for u in units if u.name in wanted or u.name.split("::")[-1] in wanted]
        missing = wanted - {u.name for u in units} - {u.name.split("::")[-1] for u in units}
        for m in sorted(missing):
            print("warning: no function or macro with asm named '%s' in the selected sources" % m)
    return units


def run_units(units, cxx, verbose, keep, jobs):
    """Check the units (in parallel) and print the report. Returns the count per status."""
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        list(pool.map(lambda u: check_unit(u, cxx, keep), units))
    counts = collections.Counter()
    current = None
    for u in units:
        if u.source.display != current:
            current = u.source.display
            print(current)
        print_unit(u, verbose)
        counts[u.status] += 1
    return counts


def read_expected(path):
    """The EXPECTED file of the selftest: {(file, unit): (status, text that must be in the report)}."""
    expected = {}
    for line in Path(path).read_text(encoding="utf-8").splitlines():
        words = line.split("#")[0].split(None, 3)
        if len(words) >= 3:
            expected[(words[0], words[1])] = (words[2].replace("_", " "), words[3].strip() if len(words) > 3 else "")
    return expected


def selftest(cxx, verbose, keep, jobs):
    """Run the harness on tools/pscheck/selftest and compare with the EXPECTED file: the status of every
    unit and, for FAIL and NOT CHECKED, a piece of text the report must contain (failing for the wrong
    reason is a failure of the selftest)."""
    folder = HERE / "selftest"
    expected = read_expected(folder / "EXPECTED")
    units = collect_units([str(p) for p in sorted(folder.glob("*.cpp"))])
    run_units(units, cxx, verbose, keep, jobs)
    print()
    bad = 0
    seen = set()
    for u in units:
        key = (u.source.path.name, u.name)
        seen.add(key)
        if key not in expected:
            print("selftest: %s %s has no line in EXPECTED" % key)
            bad += 1
            continue
        want, text = expected[key]
        if want != u.status:
            print("selftest: %s %s is %s, expected %s" % (key[0], key[1], u.status, want))
            bad += 1
        elif text and text not in u.reason:
            print("selftest: %s %s is %s as expected, but not for the expected reason (\"%s\" is not in the report)"
                  % (key[0], key[1], u.status, text))
            bad += 1
    for key in sorted(set(expected) - seen):
        print("selftest: %s %s is listed in EXPECTED but was not found" % key)
        bad += 1
    wanted = collections.Counter(v[0] for v in expected.values())
    print("selftest: %d units, expected %s: %s" % (
        len(units), ", ".join("%d %s" % (v, k) for k, v in sorted(wanted.items())),
        "all as expected" if not bad else "%d MISMATCH(ES)" % bad))
    return 1 if bad else 0


def _double_bits(value):
    return struct.unpack(">Q", struct.pack(">d", float(value)))[0]


def _single_bits(value):
    """Bit pattern of a value that must be exactly representable as a single."""
    if isinstance(value, modelcases.Bits32):
        return value.bits
    bits = struct.unpack(">I", struct.pack(">f", float(value)))[0]
    back = struct.unpack(">f", struct.pack(">I", bits))[0]
    if back != float(value) and value == value:
        raise ValueError("%r is not a single-precision value" % value)
    return bits


def model_test_program():
    """(C++ text, problems): the program that runs every case of modelcases.py, and what is wrong with
    the case table itself (refusals that were not refused, supported mnemonics without a case)."""
    problems = []
    tested = set()
    out = ["// Generated by tools/pscheck/pscheck.py --model-test from modelcases.py. Do not edit.",
           "#include <cstdint>", "#include <cstdio>", "#include <cstring>", "#include <string>", '#include "gekko.h"', "",
           "static int g_failed = 0, g_run = 0;",
           "static bool g_verbose = false;",
           "static std::string hexd(double v) { char b[80]; std::snprintf(b, sizeof b, \"%a [%016llX]\", v, (unsigned long long)gekko::bits64(v)); return b; }",
           "static void half(std::string& err, const char* reg, int h, double got, uint64_t want, bool want_nan) {",
           "    bool ok = want_nan ? got != got : gekko::bits64(got) == want;",
           "    if (!ok) err += std::string(\"    \") + reg + (h ? \".ps1\" : \".ps0\") + \": expected \" + (want_nan ? std::string(\"a NaN\") : hexd(gekko::from_bits64(want))) + \", got \" + hexd(got) + \"\\n\";",
           "}",
           "static void done(const char* name, const std::string& err) {",
           "    ++g_run;",
           "    if (!err.empty()) { ++g_failed; std::printf(\"FAIL %s\\n%s\", name, err.c_str()); }",
           "    else if (g_verbose) std::printf(\"ok   %s\\n\", name);",
           "}", ""]
    for n, c in enumerate(modelcases.CASES):
        info = translate.AsmInfo()
        ctx = translate._Context(info, None, gpr_defined=(3, 4))
        instructions = cwasm.parse_asm(c["asm"])
        tested |= {(i.mnemonic[:-1] if i.mnemonic[-1] in "+-" else i.mnemonic) for i in instructions if i.mnemonic}
        try:
            code = translate.translate_instructions(instructions, ctx, 1)
        except translate.Unsupported as e:
            problems.append("case '%s' is not translated: %s" % (c["name"], e))
            continue
        mem_bits = [_single_bits(v) for v in c["mem"]]
        want_mem = list(mem_bits)
        for k, v in c["expect_mem"].items():
            want_mem[k] = _single_bits(v)
        want_imem = list(c["imem"])
        for k, v in c["expect_imem"].items():
            want_imem[k] = v
        body = ["static void case_%d() {" % n,
                "    const char* name = %s;" % c_string(c["name"]),
                "    gekko::Frame gk;",
                "    uint32_t mem[16] = {%s};" % ", ".join("0x%08Xu" % v for v in mem_bits),
                "    uint32_t imem[8] = {%s};" % ", ".join("0x%08Xu" % (v & 0xFFFFFFFF) for v in c["imem"]),
                "    const uint32_t want_mem[16] = {%s};" % ", ".join("0x%08Xu" % v for v in want_mem),
                "    const uint32_t want_imem[8] = {%s};" % ", ".join("0x%08Xu" % (v & 0xFFFFFFFF) for v in want_imem),
                "    gekko::begin_case();",
                "    gk.r[3] = (gekko::uptr)mem; gk.r[4] = (gekko::uptr)imem;"]
        for reg, (v0, v1) in sorted(c["f"].items()):
            body.append("    gk.f[%d] = gekko::PS(gekko::from_bits64(0x%016XULL), gekko::from_bits64(0x%016XULL));"
                        % (int(reg[1:]), _double_bits(v0), _double_bits(v1)))
        body.append("    { " + code + " }")
        body.append("    std::string err; char b[200];")
        for reg, pair in sorted(c["expect_f"].items()):
            for h, v in enumerate(pair):
                if v is not None:
                    body.append("    half(err, \"%s\", %d, gk.f[%d].ps%d, 0x%016XULL, %s);"
                                % (reg, h, int(reg[1:]), h, _double_bits(v), "true" if v != v else "false"))
                    body.append("    if (gk.f[%d].u%d) err += \"    %s.ps%d is flagged undefined\\n\";" % (int(reg[1:]), h, reg, h))
        for reg, v in sorted(c["expect_r"].items()):
            body.append("    if ((int32_t)gk.r[%d] != %d) { std::snprintf(b, sizeof b, \"    %s: expected %d, got %%d\\n\", (int)(int32_t)gk.r[%d]); err += b; }"
                        % (int(reg[1:]), v, reg, v, int(reg[1:])))
        if c["undefined"] is None:      # what a store of an undefined half leaves in memory is not specified
            body.append("    for (int i = 0; i < 16; ++i) if (mem[i] != want_mem[i]) { std::snprintf(b, sizeof b, \"    mem[%d]: expected 0x%08X, got 0x%08X\\n\", i, (unsigned)want_mem[i], (unsigned)mem[i]); err += b; }")
        body.append("    for (int i = 0; i < 8; ++i) if (imem[i] != want_imem[i]) { std::snprintf(b, sizeof b, \"    imem[%d]: expected 0x%08X, got 0x%08X\\n\", i, (unsigned)want_imem[i], (unsigned)imem[i]); err += b; }")
        if c["undefined"] is None:
            body.append("    if (gekko::st().undef_site) { err += std::string(\"    consumed an undefined register half: \") + gekko::st().undef_what + \" at \" + gekko::st().undef_site + \"\\n\"; }")
        else:
            body.append("    if (!gekko::st().undef_site) err += \"    the use of an undefined register half was not noticed\\n\";")
            body.append("    else if (!std::strstr(gekko::st().undef_what, %s)) err += std::string(\"    noticed the wrong thing: \") + gekko::st().undef_what + \"\\n\";"
                        % c_string(c["undefined"]))
        body.append("    done(name, err);")
        body.append("}")
        out += body
    out += ["", "int main(int argc, char** argv) {",
            "    g_verbose = argc > 1;",
            "    if (!gekko::host_fma_ok()) { std::printf(\"FAIL std::fma of this host is not a correctly rounded fused multiply-add\\n\"); ++g_failed; }",
            "    else if (g_verbose) std::printf(\"ok   std::fma of this host rounds once\\n\");"]
    out += ["    case_%d();" % n for n in range(len(modelcases.CASES)) if ("static void case_%d() {" % n) in out]
    out += ["    std::printf(\"RESULT %d %d\\n\", g_run, g_failed);", "    return g_failed ? 1 : 0;", "}"]

    for r in modelcases.REFUSALS:
        info = translate.AsmInfo()
        ctx = translate._Context(info, None, gpr_defined=(3, 4))
        try:
            translate.translate_instructions(cwasm.parse_asm(r["asm"]), ctx, 1)
        except translate.Unsupported as e:
            if r["reason"] not in str(e):
                problems.append("refusal '%s': refused for another reason: %s" % (r["name"], e))
            continue
        problems.append("refusal '%s': `%s` was translated instead of refused" % (r["name"], r["asm"]))
    control = {"blr", "nofralloc"}
    for mn in sorted(set(translate.SUPPORTED_MNEMONICS) - tested - control):
        problems.append("no case for the supported mnemonic '%s'" % mn)
    return "\n".join(out) + "\n", problems


def model_test(cxx, verbose):
    """Run the cases of modelcases.py: the translator and the FPU model against hand-computed values."""
    WORK.mkdir(parents=True, exist_ok=True)
    code, problems = model_test_program()
    cpp = WORK / "model_test.cpp"
    exe = WORK / ("model_test" + (".exe" if os.name == "nt" else ""))
    cpp.write_text(code, encoding="utf-8", newline="\n")
    rc, out, err = run_tool(compile_command(cxx, cpp, exe), 300)
    if rc != 0:
        print("model test: does not compile\n" + err)
        return 1
    rc, out, err = run_tool([str(exe)] + (["-v"] if verbose else []), 120)
    result = None
    for line in out.splitlines():
        if line.startswith("RESULT "):
            result = [int(x) for x in line.split()[1:]]
        else:
            print(line)
    sys.stderr.write(err)
    for p in problems:
        print("FAIL " + p)
    if result is None:
        print("model test: the test program ended without a result (exit code %s)" % rc)
        return 1
    run, failed = result
    refused = len(modelcases.REFUSALS)
    bad = failed + len(problems)
    print("model test: %d cases run on the model, %d refusals checked, %d supported mnemonics covered: %s"
          % (run, refused, len(set(translate.SUPPORTED_MNEMONICS) - {"blr", "nofralloc"}),
             "all as expected" if not bad else "%d FAILURE(S)" % bad))
    return 1 if bad else 0


def survey(paths):
    """Print every mnemonic and operand form used by the asm of the given files."""
    files = []
    for p in paths or DEFAULT_DIRS + [ROOT / "include" / "LyN" / "lyn.h"]:
        p = Path(p)
        files += sorted(p.glob("*.cpp")) if p.is_dir() else [p]
    counts = collections.Counter()
    forms = collections.defaultdict(collections.Counter)
    kinds = collections.Counter()
    with_ps = 0
    for f in files:
        units = cwasm.inventory(f.read_text(encoding="utf-8", errors="replace"), paired_only=False)
        if any(any(cwasm.has_paired_single(b) for b in u.blocks) for u in units):
            with_ps += 1
        for u in units:
            paired = any(cwasm.has_paired_single(b) for b in u.blocks)
            kinds[(u.kind, paired)] += 1
            for ins in u.instructions():
                if ins.mnemonic:
                    counts[ins.mnemonic] += 1
                    forms[ins.mnemonic][", ".join(cwasm.operand_form(o) for o in ins.operands)] += 1
    print("%d files with asm units, %d of them with paired-single code" % (
        sum(1 for f in files if cwasm.inventory(f.read_text(encoding="utf-8", errors="replace"), False)), with_ps))
    for (kind, paired), n in sorted(kinds.items()):
        print("  %3d %s units %s" % (n, kind, "with paired-single instructions" if paired else "without"))
    print("%-11s %5s  %-9s %s" % ("mnemonic", "count", "status", "operand forms"))
    for mn, n in counts.most_common():
        base = mn[:-1] if mn[-1] in "+-" else mn
        status = "ok" if base in translate.SUPPORTED_MNEMONICS else ("refused" if base in translate.REFUSED else "UNKNOWN")
        print("%-11s %5d  %-9s %s" % (mn, n, status, " | ".join("%s x%d" % kv for kv in forms[mn].most_common())))
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("items", nargs="*", help="source files, folders or function names")
    ap.add_argument("-v", "--verbose", action="store_true", help="show notes, generated files and compiler output")
    ap.add_argument("-j", "--jobs", type=int, default=2, help="parallel compiles (default 2, at most 4)")
    ap.add_argument("--keep", action="store_true", help="keep the check programs in build/tmp/pscheck/gen")
    ap.add_argument("--strict", action="store_true", help="exit 1 also when something is NOT CHECKED")
    ap.add_argument("--list", action="store_true", help="list the units without checking them")
    ap.add_argument("--dry-run", action="store_true",
                    help="run the translated asm against itself: shows what the harness can handle before the "
                         "C side exists; checks nothing, never reports PASS")
    ap.add_argument("--selftest", action="store_true", help="run on tools/pscheck/selftest and compare with EXPECTED")
    ap.add_argument("--model-test", action="store_true", help="run the direct test of the FPU model")
    ap.add_argument("--survey", action="store_true", help="list mnemonics and operand forms of the sources")
    args = ap.parse_args()
    args.jobs = max(1, min(4, args.jobs))
    global DRY_RUN
    DRY_RUN = args.dry_run

    if args.survey:
        return survey(args.items)
    cxx = find_compiler()
    if cxx is None:
        print("no host C++ compiler: set CXX, put g++ on PATH, or unpack w64devkit under tools_src/")
        return 2
    if args.model_test:
        return model_test(cxx, args.verbose)
    if args.selftest:
        rc = model_test(cxx, args.verbose)
        return selftest(cxx, args.verbose, args.keep, args.jobs) or rc
    units = collect_units(args.items)
    if args.list:
        for u in units:
            print("%s:%d  %s" % (u.source.display, u.line, u.label))
        return 0
    if not units:
        print("no function or macro with asm found in the selected sources")
        return 0
    counts = run_units(units, cxx, args.verbose, args.keep, args.jobs)
    print()
    if DRY_RUN:
        print("dry run, nothing was checked: %d REF RUNS (the harness can run the asm side), %d NOT CHECKED"
              % (counts["REF RUNS"], counts["NOT CHECKED"]))
        return 0
    print("%d PASS, %d FAIL, %d NOT CHECKED" % (counts["PASS"], counts["FAIL"], counts["NOT CHECKED"]))
    if counts["FAIL"] or (args.strict and counts["NOT CHECKED"]):
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
