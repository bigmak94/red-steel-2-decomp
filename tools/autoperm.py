#!/usr/bin/env python3
"""Automatic source permuter for near-miss functions.

For every non-matching function at or above --min (from build/matched_rso.json) it tries cheap
source mutations (statement swaps, declaration moves/splits/merges, compound assignment forms,
operand swaps, temp inlining, if/else inversion), hill-climbing on the fmatch score. A mutated
function is written back ONLY when it becomes an exact [OK] and nothing else in the file regresses
(an exact match proves the mutation is what the original source did; a mere score gain does not).

usage: python tools/autoperm.py [--min 97] [--max 100] [--jobs 12] [--depth 3] [--exclude-list F]
                                [--only-list F] [--cap 600] [--files a.cpp b.cpp]
"""
import argparse, hashlib, json, re, subprocess, sys, threading
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "src/Ai2CppWiiFinal"
TMP = ROOT / "build/tmp/autoperm"

ap = argparse.ArgumentParser()
ap.add_argument("--min", type=float, default=97.0)
ap.add_argument("--max", type=float, default=100.0)
ap.add_argument("--jobs", type=int, default=12)
ap.add_argument("--depth", type=int, default=3)
ap.add_argument("--cap", type=int, default=600, help="max compiles per function (all levels)")
ap.add_argument("--beam", type=int, default=3, help="candidates kept per level")
ap.add_argument("--exclude-list", default=None)
ap.add_argument("--only-list", default=None)
ap.add_argument("--files", nargs="*", default=None)
ap.add_argument("--dol-list", default=None,
                help="main.dol mode: JSON {repo-relative source path: {symbol: pct}} (non-exact functions only); "
                     "--files then filters by repo-relative path or file name")
ap.add_argument("--log", default="build/tmp/autoperm/log.txt")
ap.add_argument("--done-file", default="build/tmp/autoperm/done.txt",
                help="functions already searched without success (symbol + hash of source and options); skipped on rerun")
A = ap.parse_args()

LINE = re.compile(r'\[(OK|\s*[\d.]+%)\] (\S+)')


def run_check(path, syms=None):
    cmd = [sys.executable, str(ROOT / "tools/fmatch.py"), "check", str(path)] + list(syms or []) + ["-q"]
    p = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    if "COMPILE ERROR" in p.stdout:
        return None
    r = {}
    for l in p.stdout.splitlines():
        m = LINE.match(l)
        if m:
            r[m.group(2)] = 100.0 if m.group(1) == "OK" else float(m.group(1).strip().rstrip("%"))
    return r


def sym_parts(sym):
    if re.match(r'^fn_[0-9A-Fa-f]{8}$', sym):
        return None, sym  # unnamed main.dol function, defined extern "C" under that exact name
    if sym.startswith("__") or sym.startswith("@") or sym.startswith("fn_"):
        return None
    m = re.match(r'^(\w+?)__(\d+)', sym)
    if m:
        n = int(m.group(2))
        cls = sym[m.end():m.end() + n]
        return cls, m.group(1)
    m = re.match(r'^(\w+?)__F', sym)
    if m:
        return None, m.group(1)
    return None


def find_fn(text, sym):
    """Return (start, end) of the definition (start of its first line .. after the closing brace)."""
    p = sym_parts(sym)
    if not p:
        return None
    cls, name = p
    pat = (re.escape(cls) + r'::' if cls else r'') + re.escape(name) + r'\s*\('
    spans = []
    for m in re.finditer(r'(?m)^(?![ \t/#}])[^\n;{}]*?\b' + pat + r'[^;{}]*\{[ \t]*\r?$', text):
        if not cls and '::' in m.group(0).split('(')[0]:
            continue
        e = re.compile(r'(?m)^\}').search(text, m.end())
        if e:
            spans.append((m.start(), e.end()))
    return spans[0] if len(spans) == 1 else None


KW = {"return", "delete", "goto", "break", "continue", "else", "case", "throw", "new", "typedef", "using",
      "if", "for", "while", "do", "switch", "default", "static", "extern"}
DECL = re.compile(r'^(\s*)((?:(?:const|unsigned|signed|volatile|register|struct)\s+)*[A-Za-z_][\w:]*(?:\s*[\*&]+\s*|\s+)(?:const\s+)?)'
                  r'([A-Za-z_]\w*)(\s*=\s*(.*)|\s*\(.*\)|\s*\[.*\])?;\s*$')
SCALAR = re.compile(r'^(?:unsigned\s+|signed\s+)?(?:long|int|short|char|float|double|bool|[A-Za-z_]\w*\s*\*+)\s*$')


def indent(s):
    return len(s) - len(s.lstrip(' \t'))


def is_decl(s):
    m = DECL.match(s)
    if not m:
        return None
    first = s.split()[0] if s.split() else ''
    if first in KW or first.rstrip('(') in KW:
        return None
    if m.group(3) in KW:
        return None
    return m


def is_stmt(s):
    t = s.strip()
    if not t.endswith(';') or '{' in t or t.startswith('}'):
        return False
    w = re.match(r'[A-Za-z_]*', t).group(0)
    return w not in {"break", "return", "goto", "else", "case", "default", "continue", "for", "while", "do"}


def mutations(lines, _nested=False):
    """lines: body lines without EOL chars. Yields (desc, newlines)."""
    n = len(lines)
    out = []
    # A: adjacent statement swap
    for i in range(1, n - 2):
        a, b = lines[i], lines[i + 1]
        if is_stmt(a) and is_stmt(b) and indent(a) == indent(b) and a != b:
            L = lines[:]
            L[i], L[i + 1] = b, a
            out.append((f"swap {i}", L))
    decls = [(i, is_decl(lines[i])) for i in range(1, n - 1)]
    decls = [(i, m) for i, m in decls if m]
    # B: move declarations within their block
    for i, m in decls:
        ind = indent(lines[i])
        for step in (-1, 1):
            j, cnt = i + step, 0
            while 1 <= j < n - 1 and cnt < 10:
                lj = lines[j]
                if lj.strip() and indent(lj) < ind:
                    break
                if indent(lj) == ind and lj.strip() and not (step == -1 and lj.strip().startswith('}')):
                    if abs(j - i) > 1 or not is_stmt(lj):  # adjacent stmt swaps already covered by A
                        L = lines[:]
                        x = L.pop(i)
                        if step == 1:
                            # land after line j (skip a whole nested block if j opens one)
                            k = j
                            if lj.rstrip().endswith('{'):
                                k = j + 1
                                while k < n - 1 and not (indent(lines[k]) == ind and lines[k].strip().startswith('}')):
                                    k += 1
                                # follow "} else {" chains
                                while k < n - 1 and lines[k].rstrip().endswith('{'):
                                    k += 1
                                    while k < n - 1 and not (indent(lines[k]) == ind and lines[k].strip().startswith('}')):
                                        k += 1
                            if lj.strip().startswith('}'):
                                j += step
                                continue
                            L.insert(k, x)
                            j = k
                        else:
                            L.insert(j, x)
                        out.append((f"move {i}->{j}", L))
                        cnt += 1
                j += step
    # C: split "T x = e;" into a hoisted "T x;" and "x = e;"
    top = 1
    while top < n - 1 and (is_decl(lines[top]) or 'SCR2CPP_Context' in lines[top]):
        top += 1
    for i, m in decls:
        if m.group(5) is None or not SCALAR.match(m.group(2)):
            continue
        ty, nm, e = m.group(2).strip(), m.group(3), m.group(5)
        sp = '' if ty.endswith('*') else ' '
        base = ' ' * indent(lines[1]) if n > 2 else '    '
        for pos, tag in ((1, 'top'), (top, 'aftertop'), (i, 'here')):
            if pos > i:
                continue
            if tag == 'here' and False:
                continue
            L = lines[:]
            L[i] = f"{m.group(1)}{nm} = {e};"
            L.insert(pos, f"{base if tag != 'here' else m.group(1)}{ty}{sp}{nm};")
            out.append((f"split {i} {tag}", L))
    # C': merge "T x;" with its first assignment
    for i, m in decls:
        if m.group(4) is not None:
            continue
        nm = m.group(3)
        w = re.compile(r'\b' + re.escape(nm) + r'\b')
        for j in range(i + 1, n - 1):
            if w.search(lines[j]):
                am = re.match(r'^(\s*)' + re.escape(nm) + r' = (.*);\s*$', lines[j])
                if am and indent(lines[j]) == indent(lines[i]):
                    L = lines[:]
                    L[j] = f"{am.group(1)}{m.group(2)}{nm} = {am.group(2)};"
                    L.pop(i)
                    out.append((f"merge {i}+{j}", L))
                    L = lines[:]
                    L[i] = f"{m.group(1)}{m.group(2)}{nm} = {am.group(2)};"
                    L.pop(j)
                    out.append((f"mergeup {i}+{j}", L))
                break
    # E: compound assignment forms
    for i in range(1, n - 1):
        s = lines[i]
        m = re.match(r'^(\s*(?:if \(.*\) )?)(.+?) = (.+?) ([*+\-/]) (.+);\s*$', s)
        if m and m.group(2) == m.group(3):
            L = lines[:]
            L[i] = f"{m.group(1)}{m.group(2)} {m.group(4)}= {m.group(5)};"
            out.append((f"compound {i}", L))
        m = re.match(r'^(\s*(?:if \(.*\) )?)(.+?) = (.+) ([*+]) (.+?);\s*$', s)
        if m and m.group(2) == m.group(5):
            L = lines[:]
            L[i] = f"{m.group(1)}{m.group(2)} {m.group(4)}= {m.group(3)};"
            out.append((f"compound-r {i}", L))
        m = re.match(r'^(\s*(?:if \(.*\) )?)([^=]+?) ([*+\-/])= (.+);\s*$', s)
        if m:
            L = lines[:]
            L[i] = f"{m.group(1)}{m.group(2)} = {m.group(2)} {m.group(3)} ({m.group(4)});"
            out.append((f"expand {i}", L))
            if m.group(3) in '*+':
                L = lines[:]
                L[i] = f"{m.group(1)}{m.group(2)} = ({m.group(4)}) {m.group(3)} {m.group(2)};"
                out.append((f"expand-r {i}", L))
    # H: inline single-use locals (any type); H2: all single-use locals feeding the same line at once
    body = lines
    groups = defaultdict(list)
    for i, m in decls:
        if m.group(5) is None or '&' in m.group(2):
            continue
        nm, e = m.group(3), m.group(5)
        w = re.compile(r'(?<![\w.>])' + re.escape(nm) + r'\b')
        uses = [(j, w.findall(body[j])) for j in range(i + 1, n)]
        uses = [(j, u) for j, u in uses if u]
        if len(uses) == 1 and len(uses[0][1]) == 1:
            j = uses[0][0]
            if re.search(r'&\s*' + re.escape(nm) + r'\b|\b' + re.escape(nm) + r'\s*(?:[+\-*/|&]?=[^=]|\+\+|--|\.)', body[j]):
                continue
            simple = re.match(r'^[\w.>\-]+(?:\(.*\))?$', e) is not None
            rep = e if simple else f"({e})"
            groups[j].append((i, w, rep))
            L = lines[:]
            L[j] = w.sub(lambda _: rep, L[j], count=1)
            L.pop(i)
            out.append((f"inline {i}->{j}", L))
    if groups and not _nested:
        # fixpoint: keep inlining single-use locals until nothing is left (chains like r = v + m; F(r);)
        L, descs = lines, []
        for _ in range(8):
            step = [(d, x) for d, x in mutations(L, _nested=True) if d.startswith('inline-all')] or \
                   [(d, x) for d, x in mutations(L, _nested=True) if d.startswith('inline ')]
            if not step:
                break
            L = step[0][1]
            descs.append(step[0][0])
            if len(descs) > 1:
                out.append((f"inline-chain{len(descs)}", L))
    for j, g in groups.items():
        if len(g) < 2:
            continue
        L = lines[:]
        for i, w, rep in g:
            L[j] = w.sub(lambda _: rep, L[j], count=1)
        for i in sorted((i for i, _, _ in g), reverse=True):
            L.pop(i)
        out.append((f"inline-all ->{j}", L))
    # G: const on class-type locals
    for i, m in decls:
        if m.group(5) is None or SCALAR.match(m.group(2)) or 'const' in m.group(2) or '&' in m.group(2):
            continue
        L = lines[:]
        L[i] = f"{m.group(1)}const {m.group(2)}{m.group(3)}{m.group(4)};"
        out.append((f"const {i}", L))
    # F: commutative operand swap on simple operands
    TOK = r'(?:[A-Za-z_][\w.]*|\d[\w.]*)'
    cre = re.compile(r'(?<![\w.\)\]>*/\-+] )(?<![\w.\)\]>])(' + TOK + r') (\*|\+|==|!=) (' + TOK + r')(?![\w.(\[]|->| [*/])')
    for i in range(1, n - 1):
        for m in cre.finditer(lines[i]):
            if m.group(1) == m.group(3):
                continue
            L = lines[:]
            L[i] = lines[i][:m.start()] + f"{m.group(3)} {m.group(2)} {m.group(1)}" + lines[i][m.end():]
            out.append((f"commute {i}@{m.start()}", L))
    # R: if/else inversion
    for i in range(1, n - 1):
        m = re.match(r'^(\s*)if \((.*)\) \{\s*$', lines[i])
        if not m:
            continue
        ind = indent(lines[i])
        j = i + 1
        while j < n - 1 and not (indent(lines[j]) == ind and lines[j].strip().startswith('}')):
            j += 1
        if j >= n - 1 or lines[j].strip() != '} else {':
            continue
        k = j + 1
        while k < n - 1 and not (indent(lines[k]) == ind and lines[k].strip().startswith('}')):
            k += 1
        if k >= n - 1 or lines[k].strip() != '}':
            continue
        c = m.group(2)
        L = lines[:i] + [f"{m.group(1)}if (!({c})) {{"] + lines[j + 1:k] + [lines[j]] + lines[i + 1:j] + lines[k:]
        out.append((f"invert {i}", L))
    return out


lock = threading.Lock()
DONE_PATH = ROOT / A.done_file
DONE = set(DONE_PATH.read_text(encoding="utf-8").splitlines()) if DONE_PATH.exists() else set()


def done_key(sym, src):
    h = hashlib.md5(f"{A.depth}|{A.cap}|{A.beam}|{src}".encode("latin-1")).hexdigest()
    return f"{sym} {h}"


def mark_done(key):
    with lock:
        DONE.add(key)
        with open(DONE_PATH, "a", encoding="utf-8") as f:
            f.write(key + "\n")


def log(msg):
    with lock:
        print(msg, flush=True)
        with open(ROOT / A.log, "a", encoding="utf-8") as f:
            f.write(msg + "\n")


def write_retry(path, data, tries=6):
    """Scratch writes can fail for a moment on Windows when a scanner or an editor has the file open."""
    import time
    for k in range(tries):
        try:
            path.write_bytes(data)
            return
        except OSError:
            if k == tries - 1:
                raise
            time.sleep(0.5 * (k + 1))


def work(item):
    fname, syms = item
    if A.dol_list:
        # main.dol sources pick their flag profile from their folder: keep the scratch copy beside the file
        fpath = ROOT / fname
        tmp = fpath.parent / ("_ap_" + fpath.name)
    else:
        fpath = SRC / fname
        tmpdir = TMP / fname.replace('.cpp', '')
        tmpdir.mkdir(parents=True, exist_ok=True)
        tmp = tmpdir / fname
    text = fpath.read_bytes().decode("latin-1")
    base = run_check(fpath)
    if base is None:
        return fname, 0, 0
    gained = tried = 0
    for sym in sorted(syms, key=lambda s: -base.get(s, 0)):
        if base.get(sym, 0) >= 100.0 or sym not in base:
            continue
        span = find_fn(text, sym)
        if not span:
            continue
        tried += 1
        s, e = span
        raw_lines = text[s:e].split('\n')
        cr = [l.endswith('\r') for l in raw_lines]
        use_cr = sum(cr) * 2 > len(cr)
        cur = [l.rstrip('\r') for l in raw_lines]
        dkey = done_key(sym, '\n'.join(cur))
        if dkey in DONE:
            tried -= 1
            continue
        found = None
        seen = {'\n'.join(cur)}
        budget = A.cap
        beam = [(base[sym], '', cur)]
        for depth in range(A.depth):
            nxt = []
            share = max(20, budget // max(1, len(beam)))
            for bscore, bdesc, bl in beam:
                for desc, L in mutations(bl)[:share]:
                    if budget <= 0:
                        break
                    key = '\n'.join(L)
                    if key in seen:
                        continue
                    seen.add(key)
                    budget -= 1
                    body = ('\r\n' if use_cr else '\n').join(L)
                    write_retry(tmp, (text[:s] + body + text[e:]).encode("latin-1"))
                    r = run_check(tmp, [sym])
                    if not r or sym not in r:
                        continue
                    d2 = (bdesc + ' + ' if bdesc else '') + desc
                    if r[sym] >= 100.0:
                        found = (d2, L)
                        break
                    if r[sym] >= base[sym] - 1.0:
                        nxt.append((r[sym], d2, L))
                if found or budget <= 0:
                    break
            if found or not nxt or budget <= 0:
                break
            nxt.sort(key=lambda t: -t[0])
            beam = nxt[:A.beam]
        if not found:
            mark_done(dkey)
            continue
        body =('\r\n' if use_cr else '\n').join(found[1])
        new_text = text[:s] + body + text[e:]
        # drop the NONMATCHING marker right above the definition
        ls = new_text.rfind('\n', 0, s - 1) + 1
        if new_text[ls:s].lstrip().startswith('// NONMATCHING'):
            new_text = new_text[:ls] + new_text[s:]
        write_retry(tmp, new_text.encode("latin-1"))
        full = run_check(tmp)
        if full is None or full.get(sym, 0) < 100.0 or any(v >= 100.0 and full.get(k, 0) < 100.0 for k, v in base.items()):
            log(f"  rejected (file regression) {sym}")
            continue
        fpath.write_bytes(new_text.encode("latin-1"))
        text, old = new_text, base[sym]
        base = full
        gained += 1
        log(f"[OK] {old:.1f}% -> 100%  {sym}  ({fname}; {found[0]})")
    try:
        tmp.unlink()
    except OSError:
        pass
    return fname, gained, tried


def main():
    TMP.mkdir(parents=True, exist_ok=True)
    if A.dol_list:
        d = json.load(open(ROOT / A.dol_list))
        m = {"matched": {}, "partial": {sym: (pct, path) for path, fns in d.items() for sym, pct in fns.items()}}
    else:
        m = json.load(open(ROOT / "build/matched_rso.json"))
    skip = set()
    if A.exclude_list:
        skip = {l.strip() for l in open(A.exclude_list) if l.strip()}
    only = None
    if A.only_list:
        only = {l.strip() for l in open(A.only_list) if l.strip()}
    if A.files:
        only = {Path(f).name for f in A.files}
        if A.dol_list:
            only |= {f.replace("\\", "/") for f in A.files}
            only |= {p for p in d if Path(p).name in only}
    by = defaultdict(list)
    for sym, (pct, fname) in m["partial"].items():
        if sym in m["matched"] or not (A.min <= pct < A.max) or fname in skip or (only is not None and fname not in only):
            continue
        by[fname].append(sym)
    log(f"autoperm: {len(by)} files, {sum(len(v) for v in by.values())} functions in [{A.min}, {A.max})")
    tot = tr = 0
    with ThreadPoolExecutor(A.jobs) as ex:
        for fname, g, t in ex.map(work, sorted(by.items(), key=lambda kv: -len(kv[1]))):
            tot += g
            tr += t
    log(f"autoperm done: +{tot} [OK] out of {tr} functions tried")


main()
