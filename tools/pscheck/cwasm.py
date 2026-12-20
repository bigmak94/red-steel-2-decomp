"""Reading CodeWarrior C++ sources that carry inline PowerPC assembly.

This module does the text work for tools/pscheck: it strips comments, selects one side of the
`#ifdef __MWERKS__` / `#else` / `#endif` alternatives, finds the function definitions of a file, the
`asm { ... }` blocks inside them, the whole-function `asm void f(...) { ... }` definitions, and splits
the assembly into instructions and operands.

It is a scanner, not a C++ parser. It understands exactly as much C++ as the engine math sources use
(free functions, member functions written `A::f`, `extern "C"`, namespaces, structs) and it reports what
it cannot read instead of guessing.

Line numbers are 1-based and always refer to the file as it is on disk.
"""
import re

PS_MNEMONIC = re.compile(r"^(ps_[a-z0-9]+|psq_[a-z]+)\.?$")
IDENT = r"[A-Za-z_$][A-Za-z0-9_$]*"

# ---------------------------------------------------------------------------------------------------
# Text preparation
# ---------------------------------------------------------------------------------------------------


def strip_comments(text):
    """Replace comments by spaces (newlines kept, so offsets and line numbers do not move).

    String and character literals are left alone."""
    out = []
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c == "/" and text.startswith("//", i):
            j = text.find("\n", i)
            if j < 0:
                j = n
            # a line comment ending in a backslash continues on the next line; keep it simple and do the same
            while j < n and text[j - 1] == "\\":
                j2 = text.find("\n", j + 1)
                j = n if j2 < 0 else j2
            out.append(re.sub(r"[^\n]", " ", text[i:j]))
            i = j
        elif c == "/" and text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append(re.sub(r"[^\n]", " ", text[i:j]))
            i = j
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                if text[j] == "\\":
                    j += 1
                if j < n and text[j] == "\n":
                    break
                j += 1
            out.append(text[i:j + 1])
            i = j + 1
        else:
            out.append(c)
            i += 1
    return "".join(out)


class Conditional:
    """One `#ifdef __MWERKS__ ... #else ... #endif` alternative of a file.

    Offsets are character offsets into the (comment-stripped) text: `if_start` is the start of the
    `#if` line, `mw` and `port` are the (start, end) ranges of the two bodies and `end` is the offset
    just after the `#endif` line. `port` is None when there is no `#else`."""

    def __init__(self, if_start, mw, port, end, line):
        self.if_start = if_start
        self.mw = mw
        self.port = port
        self.end = end
        self.line = line


_DIRECTIVE = re.compile(r"^[ \t]*#[ \t]*(\w+)(.*)$", re.M)


def _mwerks_polarity(kind, rest):
    """True when the directive opens a region compiled by mwcc, False for the opposite, None otherwise."""
    rest = rest.strip()
    if kind == "ifdef" and rest == "__MWERKS__":
        return True
    if kind == "ifndef" and rest == "__MWERKS__":
        return False
    if kind == "if":
        compact = rest.replace(" ", "")
        if compact in ("defined(__MWERKS__)", "defined__MWERKS__"):
            return True
        if compact in ("!defined(__MWERKS__)", "!defined__MWERKS__"):
            return False
    return None


def find_conditionals(text):
    """All `__MWERKS__` alternatives of the (comment-stripped) text, outermost and nested alike."""
    found = []
    stack = []   # entries: [polarity or None, if_start, body_start, else_start, else_body_start, line]
    for m in _DIRECTIVE.finditer(text):
        kind, rest = m.group(1), m.group(2)
        line_end = text.find("\n", m.end())
        line_end = len(text) if line_end < 0 else line_end + 1
        if kind in ("if", "ifdef", "ifndef"):
            stack.append([_mwerks_polarity(kind, rest), m.start(), line_end, None, None,
                          text.count("\n", 0, m.start()) + 1])
        elif kind in ("else", "elif") and stack:
            if kind == "elif":
                stack[-1][0] = None   # not a plain two-way alternative
            elif stack[-1][3] is None:
                stack[-1][3] = m.start()
                stack[-1][4] = line_end
        elif kind == "endif" and stack:
            pol, if_start, body_start, else_start, else_body, line = stack.pop()
            if pol is None:
                continue
            first = (body_start, else_start if else_start is not None else m.start())
            second = (else_body, m.start()) if else_start is not None else None
            if pol:
                found.append(Conditional(if_start, first, second, line_end, line))
            else:
                found.append(Conditional(if_start, second, first, line_end, line))
    found.sort(key=lambda c: c.if_start)
    return found


def select_side(text, mwerks):
    """The text as the preprocessor would leave it with `__MWERKS__` defined (True) or not (False).

    The rejected side and the directive lines are blanked with spaces, so offsets and line numbers are
    those of the original text. Other conditionals are not touched."""
    chars = list(text)

    def blank(a, b):
        for k in range(a, b):
            if chars[k] != "\n":
                chars[k] = " "

    for c in find_conditionals(text):
        keep = c.mw if mwerks else c.port
        if keep is None:
            blank(c.if_start, c.end)
        else:
            blank(c.if_start, keep[0])
            blank(keep[1], c.end)
    return "".join(chars)


# ---------------------------------------------------------------------------------------------------
# Functions
# ---------------------------------------------------------------------------------------------------

_CONTAINER = re.compile(r'^(?:extern\s*"C(?:\+\+)?"|namespace(?:\s+' + IDENT + r')?|'
                        r'(?:typedef\s+)?(?:struct|class|union|enum)\b[^()]*)$', re.S)
_KEYWORDS_BEFORE_PAREN = {"if", "for", "while", "switch", "return", "sizeof", "catch", "__declspec",
                          "__attribute__", "defined"}


class Function:
    """A function definition found in a source file.

    name        name as written, with any `Class::` qualifier
    header      text from the start of the definition to just before the body's `{`
    start, end  offsets of the whole definition (header start, one past the closing brace)
    body_start  offset of the opening `{`
    line        line of the function name
    whole_asm   True for `asm void f(...) { nofralloc ... }` definitions
    """

    def __init__(self, name, header, start, body_start, end, line, whole_asm):
        self.name = name
        self.header = header
        self.start = start
        self.body_start = body_start
        self.end = end
        self.line = line
        self.whole_asm = whole_asm

    @property
    def short_name(self):
        """Name without the class qualifier."""
        return self.name.split("::")[-1]

    def __repr__(self):
        return "<Function %s line %d%s>" % (self.name, self.line, " asm" if self.whole_asm else "")


def _skip_literal(text, i):
    """Offset just past the string or character literal starting at text[i]."""
    quote = text[i]
    j = i + 1
    n = len(text)
    while j < n and text[j] != quote:
        if text[j] == "\\":
            j += 1
        j += 1
    return j + 1


def match_brace(text, i):
    """Offset of the brace closing the `{` at text[i] (literals skipped), or -1."""
    depth = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c in "\"'":
            i = _skip_literal(text, i)
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i
        i += 1
    return -1


def _function_name(header):
    """Name of the function a definition header declares, or None when the header is not a function."""
    depth = 0
    for m in re.finditer(r"[()]", header):
        if m.group() == "(":
            if depth == 0:
                before = header[:m.start()].rstrip()
                nm = re.search(r"((?:" + IDENT + r"\s*::\s*)*~?" + IDENT + r")$", before)
                if nm and nm.group(1) not in _KEYWORDS_BEFORE_PAREN:
                    return re.sub(r"\s+", "", nm.group(1))
            depth += 1
        else:
            depth -= 1
    return None


def find_functions(text):
    """Function definitions of a comment-stripped text, in file order.

    Preprocessor lines are skipped (a `{` inside a `#define` is not a body). Bodies of `extern "C"`
    blocks, namespaces and class definitions are searched as well."""
    functions = []
    n = len(text)
    i = 0
    stmt_start = 0          # where the current declaration began
    at_line_start = True
    while i < n:
        c = text[i]
        if at_line_start and c in " \t":
            i += 1
            continue
        if at_line_start and c == "#":
            # preprocessor line, with backslash continuations
            j = i
            while True:
                k = text.find("\n", j)
                if k < 0:
                    k = n
                    break
                if text[k - 1] != "\\":
                    break
                j = k + 1
            i = k + 1
            if not text[stmt_start:i].replace(text[stmt_start:i].strip(), "").strip() and \
                    text[stmt_start:i].strip().startswith("#"):
                stmt_start = i
            else:
                # a directive in the middle of a declaration: restart the declaration after it
                stmt_start = i
            at_line_start = True
            continue
        if c == "\n":
            at_line_start = True
            i += 1
            continue
        at_line_start = False
        if c in "\"'":
            i = _skip_literal(text, i)
            continue
        if c == ";":
            stmt_start = i + 1
        elif c == "}":
            stmt_start = i + 1      # end of a namespace / extern "C" / class body we descended into
        elif c == "{":
            header = text[stmt_start:i]
            stripped = header.strip()
            close = match_brace(text, i)
            if close < 0:
                break
            if _CONTAINER.match(stripped) and "(" not in stripped:
                if re.match(r"(?:typedef\s+)?enum\b", stripped):
                    i = close + 1
                    continue
                stmt_start = i + 1    # descend
                i += 1
                continue
            name = _function_name(stripped)
            if name is None:
                # an initializer (`T x[] = { ... };`) or something this scanner does not know
                i = close + 1
                continue
            lead = len(header) - len(header.lstrip())
            start = stmt_start + lead
            name_pos = start + stripped.find(name.split("::")[-1] if "::" not in stripped else
                                             name.split("::")[0])
            whole_asm = re.search(r"\basm\b", stripped[:stripped.find("(")]) is not None
            functions.append(Function(name, stripped, start, i, close + 1,
                                      text.count("\n", 0, name_pos) + 1, whole_asm))
            i = close + 1
            stmt_start = i
            continue
        i += 1
    return functions


# ---------------------------------------------------------------------------------------------------
# Assembly
# ---------------------------------------------------------------------------------------------------

_ASM_BLOCK = re.compile(r"\basm\s*\{")


class AsmBlock:
    """An `asm { ... }` statement: `start`/`end` cover it whole, `body` is the text between the braces."""

    def __init__(self, start, end, body, line):
        self.start = start
        self.end = end
        self.body = body
        self.line = line


def find_asm_blocks(text, start=0, end=None):
    """`asm { ... }` statements between two offsets of a comment-stripped text."""
    end = len(text) if end is None else end
    blocks = []
    pos = start
    while True:
        m = _ASM_BLOCK.search(text, pos, end)
        if not m:
            break
        close = match_brace(text, m.end() - 1)
        if close < 0 or close >= end:
            break
        blocks.append(AsmBlock(m.start(), close + 1, text[m.end():close], text.count("\n", 0, m.start()) + 1))
        pos = close + 1
    return blocks


class Instruction:
    """One assembly statement: a label definition (`label` set, `mnemonic` None) or an instruction.

    `line` is the line of the statement counted from the start of the asm body (0 = first line)."""

    def __init__(self, label, mnemonic, operands, text, line=0):
        self.label = label
        self.mnemonic = mnemonic
        self.operands = operands
        self.text = text
        self.line = line

    def __repr__(self):
        return self.label + ":" if self.label else "%s %s" % (self.mnemonic, ", ".join(self.operands))


def _split_operands(text):
    """Split an operand list at the commas that are not inside parentheses."""
    parts = []
    depth = 0
    cur = []
    for ch in text:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    tail = "".join(cur).strip()
    if tail or parts:
        parts.append(tail)
    return parts


def parse_asm(body):
    """Instructions of an asm body. Statements end at a newline or a `;`; `name:` defines a label.

    Backslash-newlines (asm written inside a multi-line macro) count as plain line ends."""
    out = []
    body = body.replace("\\\n", " \n")
    for piece in re.finditer(r"[^;\n]+", body):
        line = body.count("\n", 0, piece.start())
        stmt = piece.group().strip()
        while stmt:
            m = re.match(r"(" + IDENT + r")\s*:(?!:)\s*", stmt)
            if not m:
                break
            out.append(Instruction(m.group(1), None, [], m.group(0).strip(), line))
            stmt = stmt[m.end():]
        if not stmt:
            continue
        m = re.match(r"([A-Za-z_][A-Za-z0-9_]*[.+-]?)\s*(.*)$", stmt, re.S)
        if not m:
            out.append(Instruction(None, "?", [stmt], stmt, line))
            continue
        out.append(Instruction(None, m.group(1), _split_operands(m.group(2)), " ".join(stmt.split()), line))
    return out


def has_paired_single(instructions):
    """True when any instruction is a paired-single one (ps_* or psq_*)."""
    return any(i.mnemonic and PS_MNEMONIC.match(i.mnemonic) for i in instructions)


def operand_form(op):
    """A short class name for an operand as written, used by the survey.

    fN / rN / crN        physical registers
    var                  a C variable (register variable) or label or symbol
    imm                  a number
    disp(rN) disp(var)   memory operand with a numeric displacement
    sym(r2) sym(r13)     small-data symbol
    sym(rN) sym(var)     symbolic displacement on another base
    crbit                lt / gt / eq / so/un (cror, crxor ...)
    """
    op = op.strip()
    if re.fullmatch(r"f([0-9]|[12][0-9]|3[01])", op):
        return "fN"
    if re.fullmatch(r"r([0-9]|[12][0-9]|3[01])|sp|rtoc", op):
        return "rN"
    if re.fullmatch(r"cr[0-7]", op):
        return "crN"
    if op in ("lt", "gt", "eq", "so", "un"):
        return "crbit"
    if re.fullmatch(r"[-+]?(0[xX][0-9A-Fa-f]+|\d+)", op):
        return "imm"
    m = re.fullmatch(r"(.*)\(\s*(" + IDENT + r")\s*\)", op, re.S)
    if m:
        disp, base = m.group(1).strip(), m.group(2)
        base_form = "rN" if re.fullmatch(r"r([0-9]|[12][0-9]|3[01])|sp|rtoc", base) else "var"
        if base in ("r2", "r13"):
            base_form = base
        if disp == "" or re.fullmatch(r"[-+]?(0[xX][0-9A-Fa-f]+|\d+)", disp):
            return "disp(%s)" % base_form
        if re.fullmatch(IDENT, disp):
            return "sym(%s)" % base_form
        return "expr(%s)" % base_form
    if re.fullmatch(IDENT, op):
        return "var"
    if re.fullmatch(IDENT + r"@(sda21|ha|h|l)", op):
        return "sym@" + op.split("@")[1]
    return "expr"


# ---------------------------------------------------------------------------------------------------
# Whole-file inventory
# ---------------------------------------------------------------------------------------------------

class Unit:
    """A function (or a macro) with assembly in it, as listed by `inventory`.

    kind is 'whole' (asm function), 'block' (C++ function with asm blocks) or 'macro' (a `#define`
    whose replacement text has an asm block). `blocks` holds one instruction list per asm block,
    `block_lines` their lines. `function` is None for macros."""

    def __init__(self, kind, name, line, function, blocks, block_lines):
        self.kind = kind
        self.name = name
        self.line = line
        self.function = function
        self.blocks = blocks
        self.block_lines = block_lines

    def instructions(self):
        return [i for b in self.blocks for i in b]

    def mnemonics(self):
        return sorted({i.mnemonic for i in self.instructions() if i.mnemonic})


_DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(" + IDENT + r")((?:[^\n\\]|\\.|\\\n)*)", re.M)


def find_macros(text):
    """`#define` lines of a comment-stripped text: list of (name, replacement text, start, end, line)."""
    return [(m.group(1), m.group(2), m.start(), m.end(), text.count("\n", 0, m.start()) + 1)
            for m in _DEFINE.finditer(text)]


def inventory(text, paired_only=True):
    """Every function and macro of a source text that carries assembly.

    `text` is the raw file text; the `__MWERKS__` side is selected first. With `paired_only`, units
    without a single ps_*/psq_* instruction are left out. Macro uses are expanded for this purpose only
    by name: a function that uses an asm macro is not listed for that reason alone (the macro is)."""
    clean = select_side(strip_comments(text), True)
    units = []
    for name, repl, start, _end, line in find_macros(clean):
        blocks = find_asm_blocks(repl)
        if blocks:
            parsed = [parse_asm(b.body) for b in blocks]
            if not paired_only or any(has_paired_single(p) for p in parsed):
                units.append(Unit("macro", name, line, None, parsed, [line] * len(parsed)))
    for fn in find_functions(clean):
        if fn.whole_asm:
            parsed = [parse_asm(clean[fn.body_start + 1:fn.end - 1])]
            lines = [fn.line]
        else:
            blocks = find_asm_blocks(clean, fn.body_start, fn.end)
            parsed = [parse_asm(b.body) for b in blocks]
            lines = [b.line for b in blocks]
        if not parsed:
            continue
        if paired_only and not any(has_paired_single(p) for p in parsed):
            continue
        units.append(Unit("whole" if fn.whole_asm else "block", fn.name, fn.line, fn, parsed, lines))
    units.sort(key=lambda u: u.line)
    return units


# ---------------------------------------------------------------------------------------------------
# Declarations: signatures, top-level items, structs
# ---------------------------------------------------------------------------------------------------

_QUALIFIER = re.compile(r'^(?:extern\s*"C(?:\+\+)?"|extern|static|inline|asm|virtual|__inline|'
                        r'__declspec\s*\([^)]*\))\s*')
BUILTIN_WORDS = {"void", "bool", "char", "short", "int", "long", "float", "double", "signed", "unsigned",
                 "const", "volatile"}
_INT_WORDS = {"bool", "char", "short", "int", "long", "signed", "unsigned"}


class Param:
    """One parameter: `type` as written (without the name), `name` (made up as aN when absent)."""

    def __init__(self, type_, name):
        self.type = type_
        self.name = name

    def __repr__(self):
        return "%s %s" % (self.type, self.name)


class Signature:
    """A function declarator: return type, name, parameters, and the qualifiers written before it."""

    def __init__(self, ret, name, params, qualifiers, tail):
        self.ret = ret
        self.name = name
        self.params = params
        self.qualifiers = qualifiers
        self.tail = tail

    @property
    def is_member(self):
        return "::" in self.name

    def declaration(self, name=None, ret=None, param_types=None):
        """The declarator as text, optionally with another name, return type or parameter types."""
        types = param_types or [p.type for p in self.params]
        params = ", ".join("%s %s" % (t, p.name) for t, p in zip(types, self.params))
        return "%s %s(%s)" % (ret or self.ret, name or self.name, params)


def split_commas(text):
    """Split at the commas that are outside (), [], {} and <>-free text (templates are not used here)."""
    parts = []
    depth = 0
    cur = []
    for ch in text:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    parts.append("".join(cur))
    return parts


def parse_param(text, index):
    """A Param from one parameter declaration, or None for forms this scanner does not handle
    (arrays, function pointers, default values)."""
    text = " ".join(text.split())
    if not text or any(c in text for c in "[(=") or text == "...":
        return None
    m = re.search(r"(" + IDENT + r")$", text)
    if m and m.group(1) not in BUILTIN_WORDS:
        before = text[:m.start()].rstrip()
        # `OBJ` alone is a type without a name; `OBJ o`, `float x`, `const T* p` carry a name
        if before and (before[-1] in "*&" or re.search(IDENT + r"$", before)):
            return Param(before, m.group(1))
    return Param(text, "a%d" % index)


def parse_signature(header):
    """Signature of a function prototype or definition header, or None when it cannot be read."""
    text = " ".join(header.strip().rstrip(";").split())
    qualifiers = []
    while True:
        m = _QUALIFIER.match(text)
        if not m:
            break
        qualifiers.append(" ".join(m.group().split()))
        text = text[m.end():]
    depth = 0
    open_at = None
    name = None
    for m in re.finditer(r"[()]", text):
        if m.group() == "(":
            if depth == 0 and open_at is None:
                before = text[:m.start()].rstrip()
                nm = re.search(r"((?:" + IDENT + r"\s*::\s*)*~?" + IDENT + r")$", before)
                if nm and nm.group(1) not in _KEYWORDS_BEFORE_PAREN:
                    name = nm
                    open_at = m.start()
            depth += 1
        else:
            depth -= 1
            if depth == 0 and open_at is not None:
                close_at = m.start()
                break
    else:
        return None
    if name is None:
        return None
    ret = text[:name.start()].strip()
    inner = text[open_at + 1:close_at].strip()
    params = []
    if inner and inner != "void":
        for k, piece in enumerate(split_commas(inner)):
            p = parse_param(piece, k)
            if p is None:
                return None
            params.append(p)
    return Signature(ret, re.sub(r"\s+", "", name.group(1)), params, qualifiers, text[close_at + 1:].strip())


def classify_type(type_text, enum_names=()):
    """What a parameter or return type is, as far as the harness cares.

    Returns (kind, base): kind is 'void', 'float', 'double', 'int' (any integer, bool or enum),
    'ptr' or 'ref' (base = pointee type without const), or 'other' (struct by value, pointer to
    pointer, ...)."""
    t = " ".join(type_text.replace("*", " * ").replace("&", " & ").split())
    words = [w for w in t.split() if w not in ("const", "volatile", "register", "struct", "class", "enum")]
    if not words:
        return ("other", type_text)
    stars = words.count("*")
    refs = words.count("&")
    base_words = [w for w in words if w not in "*&"]
    base = " ".join(base_words)
    if stars + refs == 1:
        return ("ptr" if stars else "ref", base)
    if stars + refs > 1:
        return ("other", type_text)
    if base == "void":
        return ("void", base)
    if base == "float":
        return ("float", base)
    if base == "double":
        return ("double", base)
    if all(w in _INT_WORDS for w in base_words) or base in enum_names:
        return ("int", base)
    return ("other", type_text)


class Item:
    """A top-level piece of a source file.

    kind   'define' (names = [macro]), 'directive' (any other preprocessor line),
           'function' (a definition; `function` is its Function), 'type' (struct/class/union/enum
           definition, forward declaration or typedef), 'proto' (function prototype), 'var' (variable)
    names  what the item declares (enumerators included for enums)
    """

    def __init__(self, kind, names, start, end, line, function=None):
        self.kind = kind
        self.names = names
        self.start = start
        self.end = end
        self.line = line
        self.function = function

    def text(self, source):
        return source[self.start:self.end]

    def __repr__(self):
        return "<Item %s %s line %d>" % (self.kind, ",".join(self.names), self.line)


_TYPE_HEAD = re.compile(r"^(?:typedef\s+)?(struct|class|union|enum)\b\s*(" + IDENT + r")?")


def _declarator_names(text):
    """Names declared by a variable declaration (`extern const float k[2] = {...}`, `float a, *b`)."""
    names = []
    for piece in split_commas(text):
        piece = re.split(r"=", piece, maxsplit=1)[0]
        piece = re.sub(r"\[[^\]]*\]", "", piece).strip()
        m = re.search(r"(" + IDENT + r")\s*$", piece)
        if m and m.group(1) not in BUILTIN_WORDS:
            names.append(m.group(1))
    return names


def _classify_declaration(text):
    """(kind, names) of a declaration that ends in `;` (text without the semicolon)."""
    stripped = " ".join(text.split())
    body = stripped
    while True:
        m = _QUALIFIER.match(body)
        if not m:
            break
        body = body[m.end():]
    if not body:
        return ("directive", [])
    if body.startswith("typedef"):
        fp = re.search(r"\(\s*\*\s*(" + IDENT + r")\s*\)", body)
        if fp:
            return ("type", [fp.group(1)])
        names = _declarator_names(re.sub(r"\{.*\}", "", body, flags=re.S))
        return ("type", names[-1:])
    head = _TYPE_HEAD.match(body)
    brace = body.find("{")
    if head and (brace >= 0 or re.fullmatch(r"(struct|class|union|enum)\s+" + IDENT, body)):
        names = [head.group(2)] if head.group(2) else []
        if brace >= 0:
            close = match_brace(body, brace)
            if head.group(1) == "enum":
                for piece in split_commas(body[brace + 1:close]):
                    m = re.match(r"\s*(" + IDENT + r")", piece)
                    if m:
                        names.append(m.group(1))
            names += _declarator_names(body[close + 1:]) if body[close + 1:].strip() else []
        return ("type", names)
    eq = body.find("=")
    paren = body.find("(")
    if paren >= 0 and (eq < 0 or paren < eq):
        name = _function_name(body)
        if name:
            return ("proto", [name])
    return ("var", _declarator_names(body))


def split_items(text):
    """Top-level items of a comment-stripped text, in file order.

    `extern "C" { ... }` and `namespace { ... }` blocks are opened and their contents listed as if
    they were written at file level."""
    items = []
    n = len(text)
    i = 0
    stmt_start = 0
    at_line_start = True

    def line_of(pos):
        return text.count("\n", 0, pos) + 1

    while i < n:
        c = text[i]
        if at_line_start and c in " \t":
            i += 1
            continue
        if at_line_start and c == "#":
            j = i
            while True:
                k = text.find("\n", j)
                if k < 0:
                    k = n
                    break
                if text[k - 1] != "\\":
                    break
                j = k + 1
            m = _DEFINE.match(text, i)
            if m:
                items.append(Item("define", [m.group(1)], i, k, line_of(i)))
            else:
                items.append(Item("directive", [], i, k, line_of(i)))
            i = k + 1
            stmt_start = i
            at_line_start = True
            continue
        if c == "\n":
            at_line_start = True
            i += 1
            continue
        at_line_start = False
        if c in "\"'":
            i = _skip_literal(text, i)
            continue
        if c == ";":
            decl = text[stmt_start:i]
            if decl.strip():
                lead = len(decl) - len(decl.lstrip())
                kind, names = _classify_declaration(decl)
                items.append(Item(kind, names, stmt_start + lead, i + 1, line_of(stmt_start + lead)))
            stmt_start = i + 1
        elif c == "}":
            stmt_start = i + 1
        elif c == "{":
            header = text[stmt_start:i]
            stripped = header.strip()
            close = match_brace(text, i)
            if close < 0:
                break
            if re.fullmatch(r'extern\s*"C(?:\+\+)?"|namespace(?:\s+' + IDENT + r')?', stripped):
                stmt_start = i + 1
                i += 1
                continue
            name = _function_name(stripped) if "(" in stripped else None
            is_type = _TYPE_HEAD.match(re.sub(r"^(?:static|extern|const)\s+", "", stripped)) and "(" not in stripped
            if name is None or is_type or "=" in stripped.split("(")[0]:
                i = close + 1       # a type definition or an initializer: the item ends at its `;`
                continue
            lead = len(header) - len(header.lstrip())
            start = stmt_start + lead
            whole_asm = re.search(r"\basm\b", stripped[:stripped.find("(")]) is not None
            fn = Function(name, stripped, start, i, close + 1, line_of(i - len(stripped) +
                                                                         max(0, stripped.rfind(name.split("::")[-1], 0, stripped.find("(") + 1))),
                          whole_asm)
            items.append(Item("function", [name], start, close + 1, fn.line, fn))
            i = close + 1
            stmt_start = i
            continue
        i += 1
    return items


class Field:
    """A data member: type as written, name, array dimensions (ints), pointer flag."""

    def __init__(self, type_, name, dims, pointer):
        self.type = type_
        self.name = name
        self.dims = dims
        self.pointer = pointer


class StructDef:
    """A struct/class/union definition reduced to its data members.

    `opaque` is a reason string when the definition has something the layout code does not handle
    (bit-fields, base classes, virtual functions, unions, nested definitions)."""

    def __init__(self, name, fields, opaque=None):
        self.name = name
        self.fields = fields
        self.opaque = opaque


def parse_struct(text):
    """StructDef of a `struct X { ... }` definition text, or None when the text is not one."""
    body_text = " ".join(text.split())
    m = re.match(r"(?:typedef\s+)?(struct|class|union)\s+(" + IDENT + r")\s*([^{;]*)\{", body_text)
    if not m:
        return None
    name = m.group(2)
    close = match_brace(body_text, m.end() - 1)
    inner = body_text[m.end():close]
    if m.group(1) == "union":
        return StructDef(name, [], "is a union")
    if m.group(3).strip():
        return StructDef(name, [], "has a base class")
    fields = []
    depth = 0
    cur = []
    statements = []
    for ch in inner:
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
        if ch == ";" and depth == 0:
            statements.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    for stmt in statements:
        stmt = re.sub(r"^(?:public|private|protected)\s*:\s*", "", stmt).strip()
        if not stmt:
            continue
        if "{" in stmt:
            if "(" in stmt.split("{")[0]:
                continue                    # inline member function
            return StructDef(name, fields, "has a nested definition")
        if "virtual" in stmt.split():
            return StructDef(name, fields, "has virtual functions")
        if "(" in stmt:
            continue                        # member function declaration
        if stmt.startswith("static ") or stmt.startswith("friend ") or stmt.startswith("typedef "):
            continue
        if ":" in stmt.replace("::", ""):
            return StructDef(name, fields, "has bit-fields")
        pieces = split_commas(stmt)
        first = pieces[0].strip()
        fm = re.match(r"(.*?)([*&\s]+)(" + IDENT + r")\s*((?:\[[^\]]*\])*)$", first)
        if not fm:
            return StructDef(name, fields, "member '%s' not understood" % stmt)
        base = " ".join(w for w in fm.group(1).split() if w not in ("const", "volatile", "struct", "class", "mutable"))
        decls = [(fm.group(2), fm.group(3), fm.group(4))]
        for extra in pieces[1:]:
            em = re.match(r"\s*([*&\s]*)(" + IDENT + r")\s*((?:\[[^\]]*\])*)$", extra)
            if not em:
                return StructDef(name, fields, "member '%s' not understood" % stmt)
            decls.append((em.group(1), em.group(2), em.group(3)))
        for stars, fname, dim_text in decls:
            dims = []
            for d in re.findall(r"\[([^\]]*)\]", dim_text):
                try:
                    dims.append(int(eval(d, {"__builtins__": {}}, {})))
                except Exception:
                    return StructDef(name, fields, "array size '%s' of member %s not a constant" % (d, fname))
            fields.append(Field(base, fname, dims, "*" in stars or "&" in stars))
    return StructDef(name, fields)


# Size and alignment of the scalar types on the Wii (32-bit PowerPC EABI as CodeWarrior lays them out).
_WII_SCALARS = {
    "float": (4, "f"), "double": (8, "d"),
    "bool": (1, "b"), "char": (1, "b"), "signed char": (1, "b"), "unsigned char": (1, "b"),
    "short": (2, "h"), "unsigned short": (2, "h"), "signed short": (2, "h"),
    "int": (4, "i"), "unsigned int": (4, "i"), "unsigned": (4, "i"), "signed": (4, "i"), "signed int": (4, "i"),
    "long": (4, "i"), "unsigned long": (4, "i"), "signed long": (4, "i"),
    "long long": (8, "q"), "unsigned long long": (8, "q"),
}


class LayoutError(Exception):
    """A type whose Wii layout this module cannot work out; the message says why."""


def wii_layout(type_name, structs, _group=None):
    """Layout of a type on the Wii: (size, alignment, leaves).

    Each leaf is (wii_offset, kind, host_offset_expression, host_type, group) with kind one of
    f (float), d (double), b/h/i/q (integers of 1/2/4/8 bytes), p (pointer). Floats that belong together
    (the x, y, z of a vector, the elements of one array) share a group number, which lets the harness
    build unit vectors and rotation matrices. `structs` maps struct names to StructDef.
    Raises LayoutError for types it cannot lay out."""
    group = _group if _group is not None else [0]
    type_name = " ".join(type_name.split())
    if type_name in _WII_SCALARS:
        size, kind = _WII_SCALARS[type_name]
        group[0] += 1
        return size, size, [(0, kind, "0", type_name, group[0])]
    sd = structs.get(type_name)
    if sd is None:
        raise LayoutError("type %s is not defined in the file (or is not a plain struct)" % type_name)
    if sd.opaque:
        raise LayoutError("struct %s %s" % (type_name, sd.opaque))
    offset = 0
    align = 1
    leaves = []
    loose = None            # group shared by consecutive plain float members (x, y, z)
    for f in sd.fields:
        count = 1
        for d in f.dims:
            count *= d
        if f.pointer:
            fsize, falign = 4, 4
        else:
            fsize, falign, _ = wii_layout(f.type, structs, [0])
        offset = (offset + falign - 1) // falign * falign
        align = max(align, falign)
        host_elem = "sizeof(void*)" if f.pointer else "sizeof(%s)" % f.type
        plain_float = not f.pointer and f.type == "float"
        if plain_float and not f.dims:
            if loose is None:
                group[0] += 1
                loose = group[0]
        else:
            loose = None
        if plain_float and f.dims:
            group[0] += 1
            array_group = group[0]
        for k in range(count):
            if f.pointer:
                group[0] += 1
                fleaves = [(0, "p", "0", "void*", group[0])]
            else:
                _s, _a, fleaves = wii_layout(f.type, structs, group)
            for (lo, kind, expr, htype, g) in fleaves:
                if plain_float:
                    g = loose if not f.dims else array_group
                leaves.append((offset + k * fsize + lo, kind,
                               "offsetof(%s, %s) + %d * %s + %s" % (type_name, f.name, k, host_elem, expr), htype, g))
        offset += fsize * count
    size = (offset + align - 1) // align * align
    return max(size, 1), align, leaves
