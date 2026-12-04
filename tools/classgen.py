#!/usr/bin/env python3
"""
Generate C++ class declarations (inheritance chain + virtual functions in vtable order)
for a class of Ai2CppWiiFinal.rso, from the original vtables.

  python tools/classgen.py RS2_Enemy_libs          # print declarations for the whole chain
  python tools/classgen.py RS2_Enemy_libs --chain  # just print the inheritance chain

Data members are NOT known: each class gets a `// members:` placeholder comment. Return types
are inferred from the original code (r3 / f1 written before returning); check them.
"""
import json
import re
import subprocess
import sys
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).parent))
import fmatch  # noqa: E402

DTK = ROOT / "tools_bin" / "dtk.exe"
if not DTK.exists():
    DTK = ROOT / "build" / "tools" / "dtk.exe"
CACHE = ROOT / "build" / "classgen_cache.json"
IFACES = ["Damage_LIB", "CheckPoint_LIB", "Message_LIB", "Ingredient_LIB", "Quest_LIB"]


def _asm_files():
    """RSO asm files (per-TU files once the module has TU splits; see fmatch.asm_files)"""
    sys.path.insert(0, str(ROOT / "tools"))
    from fmatch import asm_files
    return asm_files(ROOT / "build/RD2E41/Ai2CppWiiFinal")


def load_vtables():
    vts = {}
    for asm in _asm_files():
        cur = None
        for line in asm.read_text(encoding="utf-8", errors="replace").splitlines():
            m = re.match(r'\.obj "?__vt__(\d+)(\w+?)"?, ', line)
            if m and len(m.group(2)) >= int(m.group(1)):
                cur = m.group(2)[: int(m.group(1))]
                vts[cur] = []
                continue
            if cur is not None:
                if line.startswith(".endobj"):
                    cur = None
                    continue
                m = re.match(r'\s*\.4byte\s+"?([^"]+?)"?\s*$', line)
                if m:
                    vts[cur].append(m.group(1))
    return vts


def split_blocks(entries):
    """Primary block (after the 2 header words) and secondary blocks (each after a 0,0 header)."""
    blocks, cur, i = [], [], 2
    while i < len(entries):
        if entries[i] == "0x00000000" and i + 1 < len(entries) and entries[i + 1] == "0x00000000":
            blocks.append(cur); cur = []; i += 2; continue
        if entries[i] != "0x00000000":
            cur.append(entries[i])
        i += 1
    blocks.append(cur)
    return blocks[0], [b for b in blocks[1:] if b]


def method_key(sym):
    """Method identity independent of the defining class: name + parameter mangling."""
    s = re.sub(r"^@\d+@\d+@", "", sym)
    if s.startswith("__dt__"):
        return "~"
    m = re.match(r"^(.+?)__(\d+)(\w+)$", s)
    if not m:
        return s
    name, n, rest = m.group(1), int(m.group(2)), m.group(3)
    return name + "|" + rest[n:]


def owner_class(sym):
    s = re.sub(r"^@\d+@\d+@", "", sym)
    m = re.match(r"^.+?__(\d+)(\w+)$", s)
    if not m:
        return None
    return m.group(2)[: int(m.group(1))]


@lru_cache(maxsize=None)
def demangle(sym):
    p = subprocess.run([str(DTK), "demangle", sym], capture_output=True, text=True)
    out = p.stdout.strip()
    if out and not out.startswith("Failed"):
        return out
    # names containing "__" (e.g. SwitchWMP__LastInit) defeat the demangler: demangle a placeholder
    m = re.match(r"^(.+?)(__\d+\w+)$", sym)
    while m:
        name, rest = m.group(1), m.group(2)
        if re.match(r"^__(\d+)", rest) and not re.match(r"^__\d+$", rest):
            p = subprocess.run([str(DTK), "demangle", "QQQ" + rest], capture_output=True, text=True)
            o2 = p.stdout.strip()
            if o2 and not o2.startswith("Failed") and "QQQ" in o2:
                return o2.replace("QQQ", name)
        m = re.match(r"^(.+?__.+?)(__\d+\w+)$", sym) if m.group(1) == name and "__" not in name else None
        break
    return sym


_RET = None


def all_rets():
    """Return-type guess for every RSO function, computed once and cached."""
    global _RET
    if _RET is not None:
        return _RET
    newest = max(p.stat().st_mtime for p in _asm_files())
    if CACHE.exists() and CACHE.stat().st_mtime >= newest:
        _RET = json.load(open(CACHE))
        return _RET
    _RET = {}
    for asm in _asm_files():
        name, body = None, []
        for line in asm.read_text(encoding="utf-8", errors="replace").splitlines():
            if line.startswith(".fn "):
                name, body = line[4:].split(",")[0].strip().strip('"'), []
            elif line.startswith(".endfn") and name:
                _RET[name] = ret_from_lines(body); name = None
            elif name and "*/" in line:
                body.append(line.split("*/")[-1].strip())
    for _ in range(4):
        for k, v in list(_RET.items()):
            if v and v.startswith("->"):
                t = _RET.get(v[2:])
                if t and not t.startswith("->"):
                    _RET[k] = t
    for k, v in list(_RET.items()):
        if v and v.startswith("->"):
            _RET[k] = None
    json.dump(_RET, open(CACHE, "w"))
    return _RET


def infer_ret(sym, idx=None):
    return all_rets().get(sym)


def _mangled_params(sym):
    """Very small CodeWarrior mangled-parameter splitter: ['P3OBJ', 'P15MTH_tt_Matrix44', 'l', ...]."""
    m = re.search(r"__F(.*)$", sym)
    if not m:
        return []
    p, out, i = m.group(1), [], 0
    while i < len(p):
        j = i
        while j < len(p) and p[j] in "PRCU":
            j += 1
        mm = re.match(r"(\d+)", p[j:])
        if mm:
            n = int(mm.group(1))
            j += len(mm.group(1)) + n
        else:
            j += 1
        out.append(p[i:j])
        i = j
    return out


def hidden_ret(a):
    """Detect a class-type return through a hidden pointer (r3 = return slot, r4 = this)."""
    head = [l for l in a[:40] if not l.startswith(("stfd", "psq_st", "stw r0", "stwu", "mflr", "addi r11", "bl _savegpr", "stmw"))][:12]
    r_ret = None
    for l in head:
        m = re.match(r"mr (r\d+), r3$", l)
        if m:
            r_ret = m.group(1)
            break
    if not r_ret:
        return None
    # `this` in r4: an early load through r4 (or a copy of it) BEFORE r4 is overwritten
    r4copies = {"r4"}
    found = False
    for l in head:
        m = re.match(r"mr (r\d+), r4$", l)
        if m:
            r4copies.add(m.group(1))
            continue
        m = re.match(r"lwz (r\d+), 0x0\((r\d+)\)$", l)
        if m and m.group(2) in r4copies:
            found = True
            break
        m = re.match(r"\w+\.? (r\d+),", l)
        if m and m.group(1) in r4copies and not l.startswith(("stw", "stmw", "cmp")):
            r4copies.discard(m.group(1))
            if not r4copies:
                break
    if not found:
        return None
    # r3 dereferenced before the first call (this->vbptr->m_scr for the context): r3 is `this`, no hidden return
    for l in a:
        if l.startswith("bl ") and "_savegpr" not in l and "_savefpr" not in l:
            break
        m = re.match(r"lwz r\d+, 0x0\((r\d+)\)$", l)
        if m and m.group(1) in ("r3", r_ret):
            return None
    txt = chr(10).join(a)
    if "__ct__15MTH_tt_Matrix44FRC15MTH_tt_Matrix44" in txt or "__as__15MTH_tt_Matrix44" in txt or re.search(r"(stfs f|stw r)\d+, 0x3c\(%s\)" % r_ret, txt):
        return "MTH_tt_Matrix44"
    # return slot passed as the N-th pointer argument of an engine call (OBJ_RotationGetM44_C(o, &ret), MTH_M44Mul_C(a, b, &ret))
    for i, l in enumerate(a):
        m8 = re.match(r"mr r([4-9]|10), %s$" % r_ret, l)
        if not m8:
            continue
        for l2 in a[i + 1:i + 12]:
            if l2.startswith("bl "):
                ptypes = _mangled_params(l2[3:].strip())
                k = int(m8.group(1)) - 3
                if k < len(ptypes) and ptypes[k] in ("P15MTH_tt_Matrix44", "P14MTH_tt_Vector3"):
                    return "MTH_tt_Matrix44" if "Matrix44" in ptypes[k] else "vector"
                break
    if re.search(r"(stfs f|stw r)\d+, 0x8\(%s\)" % r_ret, txt) or re.search(r"stfs f\d+, 0x4\(%s\)" % r_ret, txt) or re.search(r"mr r3, %s\n(?:[^\n]*\n){0,8}?bl __ct__6vectorFfff" % r_ret, txt) or "mr r4, %s" % r_ret in txt:
        return "vector"
    if re.search(r"stw r\d+, 0x0\(%s\)" % r_ret, txt):
        return "object"
    # return slot forwarded to another hidden-return call: same type as that callee
    for i, l in enumerate(a):
        if l == "mr r3, %s" % r_ret:
            for l2 in a[i + 1:i + 20]:
                if l2.startswith("bl "):
                    callee = l2[3:].strip()
                    m6 = re.match(r"__a\w+__(\d+)(\w+?)F", callee)
                    if m6:  # operator=, +=, ... on the return slot: it is that class
                        return m6.group(2)[: int(m6.group(1))]
                    if re.match(r"__(mi|pl|ml|dv|ng)__", callee) and "6vector" in callee:
                        return "vector"  # vector operator result built in the return slot
                    m7 = re.search(r"__FP(15MTH_tt_Matrix44|14MTH_tt_Vector3)", callee)
                    if m7:  # engine call filling the return slot through its first pointer argument
                        return "MTH_tt_Matrix44" if "Matrix44" in m7.group(1) else "vector"
                    return "->" + callee
    return None


def ret_from_lines(a):
    if not a:
        return None
    hr = hidden_ret(a)
    if hr:
        return hr
    if a[0].startswith("b ") and len(a) == 1:
        return None  # tail call: unknown
    pops = [i for i, l in enumerate(a) if l.startswith("bl ") and "PopContext" in l]
    last_bl = max([i for i, l in enumerate(a) if l.startswith("bl ") and "_restgpr" not in l
                   and "_savegpr" not in l and "PopContext" not in l] + [-1])
    if pops:
        # the return value is moved into r3/f1 after the context is popped
        last_bl = max(last_bl, pops[-1])
    tail = a[last_bl + 1:]
    if any(re.match(r"(fmr|lfs|lfd|fadds|fsubs|fmuls|fdivs|fneg|fabs|frsp) f1,", l) for l in tail):
        return "float"
    rw = [i for i, l in enumerate(tail) if re.match(r"(?!st|cmp|b|lf|fc)\w+\.? r3,", l)]
    if rw:
        later = tail[rw[-1] + 1:]
        # in a leaf, r3 used as scratch (consumed by a later store/op) is not a return value
        if last_bl != -1 or not any(re.search(r"[ ,(]r3[,)]|, r3$", l) for l in later):
            return "long"
    if last_bl == -1:
        # leaf: any write to r3 at all?
        writes = [i for i, l in enumerate(a) if re.match(r"\w+\.? r3,", l)
                  and not l.startswith(("stw", "stfs", "stb", "sth", "cmp"))]
        if writes:
            # a scratch use of r3 (value stored/consumed later) is not a return value
            later = a[writes[-1] + 1:]
            if not any(re.search(r"[ ,(]r3[,)]|, r3$", l) for l in later):
                return "long"
    return "void"



def ctor_layout(cls, idx):
    """From the original constructor: (end of the class's own non-virtual part, {offset: field name})."""
    sym = "__ct__%d%sFP3SCR" % (len(cls), cls)
    t = fmatch.target_asm(sym, idx)
    if not t:
        return None, {}
    a = [l.split("*/")[-1].strip() for l in t.splitlines() if "*/" in l]
    addis = {}
    root = None
    for l in a[:40]:
        m = re.match(r"addi (r\d+), r3, (0x[0-9a-f]+)$", l)
        if m:
            addis[m.group(1)] = int(m.group(2), 16)
        m = re.match(r"stw (r\d+), 0x0\(r3\)$", l)
        if m and m.group(1) in addis:
            root = addis[m.group(1)]
            break
    this_reg = None
    for l in a[:12]:
        m = re.match(r"mr (r\d+), r3$", l)
        if m:
            this_reg = m.group(1)
            break
    fields = {}
    names = {"SCR_go_GetVars__FP3SCR": "m_vars", "SCR_go_GetInitVars__FP3SCR": "m_initVars",
             "SCR_go_GetStaticVars__FP3SCRUl": "m_staticVars"}
    last_bl = None
    for l in a:
        if l.startswith("bl "):
            last_bl = l[3:].strip()
            continue
        m = re.match(r"stw r3, (0x[0-9a-f]+)\((r\d+)\)$", l)
        if m and this_reg and m.group(2) == this_reg and last_bl:
            off = int(m.group(1), 16)
            if off not in fields:
                fields[off] = names.get(last_bl, "m_%s_%x" % (re.sub(r"__.*", "", last_bl)[:40], off))
        last_bl = None if not l.startswith("bl ") else last_bl
    return root, fields

def main():
    if len(sys.argv) < 2:
        print(__doc__); return 1
    cls = sys.argv[1]
    vts = load_vtables()
    if cls not in vts:
        print(f"no vtable for {cls}"); return 1
    prim = {c: split_blocks(v)[0] for c, v in vts.items()}
    sec = {c: split_blocks(v)[1] for c, v in vts.items()}
    keys = {c: [method_key(s) for s in p] for c, p in prim.items()}

    def parent_of(c):
        """Parent = class X whose vtable is a prefix of c's, where every slot is either the very
        same symbol or overridden by c; prefer the longest, then the one with most own slots."""
        best, bscore = None, (-1, -1)
        pc = prim[c]
        for o, po in prim.items():
            if o == c or o == "SCR2CPP_BaseModel" or len(po) > len(pc) or len(po) < 5:
                continue
            ok = True
            own = 0
            for a, b in zip(po, pc):
                if a == b:
                    own += owner_class(a) == o
                    continue
                if method_key(a) == method_key(b) and owner_class(b) == c:
                    continue
                ok = False
                break
            if ok and (own > 0 or o == c + "_libs"):
                score = (len(po), own)
                if score > bscore:
                    best, bscore = o, score
        return best

    idx0 = fmatch.get_index()

    def ctor_parent(c):
        """The direct base class whose constructor the original ctor calls (authoritative)."""
        t = fmatch.target_asm("__ct__%d%sFP3SCR" % (len(c), c), idx0)
        if not t:
            return None
        ifaces = set(IFACES)
        for m in re.finditer(r"bl __ct__(\d+)(\w+?)FP3SCR", t):
            n = int(m.group(1)); name = m.group(2)[:n]
            if name != c and name not in ifaces:
                return name
        return None

    chain = [cls]
    while True:
        p = ctor_parent(chain[-1]) or parent_of(chain[-1])
        if not p or p in chain:
            break
        chain.append(p)
    chain.reverse()
    if "--chain" in sys.argv:
        print(" -> ".join(["SCR2CPP_BaseModel"] + chain)); return 0

    idx = fmatch.get_index()
    fn_by_class = {}
    for sym3, ent in idx.items():
        if ent.get("module") != "Ai2CppWiiFinal":
            continue
        oc = owner_class(sym3)
        if oc:
            fn_by_class.setdefault(oc, []).append(sym3)
    iface_ret = {}
    for m in re.finditer(r"virtual\s+([\w*]+)\s+(\w+)\(", (ROOT / "include/ai2cpp/interfaces.h").read_text(encoding="utf-8")):
        iface_ret[m.group(2)] = m.group(1)
    slot_ret = {}
    for c2, p2 in prim.items():
        for sym2 in p2:
            r = infer_ret(sym2)
            k2 = method_key(sym2)
            if r in ("vector", "object"):
                slot_ret[k2] = r
            elif r and r != "void":
                slot_ret[k2] = r if slot_ret.get(k2) in (None, "void", r) else slot_ret[k2]
            elif r == "void":
                slot_ret.setdefault(k2, "void")

    def ifaces_of(c):
        found = []
        for blk in sec[c]:
            names = " ".join(blk)
            for i in IFACES:
                if f"{len(i)}{i}" in names and i not in found:
                    found.append(i)
            # thunk-only blocks: identify by method names
            if not any(f"{len(i)}{i}" in names for i in IFACES):
                if "MSGLIB_" in names: found.append("Message_LIB")
                elif "Checkpoint" in names or "Chkp" in names: found.append("CheckPoint_LIB")
                elif "TakeDamage" in names or "DamageContext" in names: found.append("Damage_LIB")
                elif "LibIngredient" in names: found.append("Ingredient_LIB")
                elif "Quest" in names: found.append("Quest_LIB")
        return [i for i in dict.fromkeys(found)]

    out = ['#include "ai2cpp/interfaces.h"', "",
           f"// Generated by tools/classgen.py {cls}: chain " + " -> ".join(["SCR2CPP_BaseModel"] + chain),
           "// Virtual functions are in original vtable order. Members m_vars/m_initVars/m_staticVars",
           "// and other constructor-stored fields are placed at their real offsets; the char m_pad",
           "// arrays are unknown members: split them into real fields as you discover them.", ""]
    prev, prev_keys, prev_ifaces = "SCR2CPP_BaseModel", keys.get("__none__", None), []
    prev_end = 8  # SCR2CPP_BaseModel: vbptr 0x0, vptr 0x4
    base_keys = []
    for c in chain:
        my_ifaces = ifaces_of(c)
        new_ifaces = [i for i in my_ifaces if i not in prev_ifaces]
        bases = [f"public {prev}"] + [f"public virtual {i}" for i in new_ifaces]
        cls_start = len(out)
        out.append(f"class {c} : {', '.join(bases)} {{")
        out.append("public:")
        root, fields = ctor_layout(c, idx)
        start = prev_end + 4 * len(new_ifaces)
        if root is None:
            out.append(f"    // members: unknown (no constructor found) - own fields start at 0x{start:X}")
        else:
            cur = start
            for off in sorted(fields):
                if off < cur or off >= root:
                    continue
                if off > cur:
                    out.append(f"    char m_pad{cur:X}[0x{off - cur:X}];")
                out.append(f"    void* {fields[off]};   // 0x{off:X}")
                cur = off + 4
            if root > cur:
                out.append(f"    char m_pad{cur:X}[0x{root - cur:X}];   // unknown members up to 0x{root:X}")
            out.append(f"    // own part ends at 0x{root:X} (virtual Root starts there in a standalone object)")
        prev_end = root if root is not None else start
        out.append(f"    {c}(SCR* scr);")
        out.append(f"    static void StaticInit();")
        out.append(f"    void Init(SCR* scr);")
        for k, sym in zip(keys[c], prim[c]):
            if k in base_keys and owner_class(sym) != c:
                continue
            if k == "~":
                if owner_class(sym) == c:
                    out.append(f"    virtual ~{c}();")
                continue
            if k.startswith("Cast_") and owner_class(sym) != c:
                continue
            if k in base_keys and owner_class(sym) == c:
                pass  # override
            elif owner_class(sym) != c and k not in base_keys:
                pass  # new slot introduced by c but implemented elsewhere? still declare
            dm = demangle(sym)
            m = re.match(r"^[\w:]+::(\w+)\((.*)\)(\s*const)?$", dm)
            if not m:
                out.append(f"    // ?? {sym}"); continue
            name, params, const = m.group(1), m.group(2), m.group(3) or ""
            if owner_class(sym) != c and k in base_keys:
                continue
            ret = iface_ret.get(name) or slot_ret.get(k) or infer_ret(sym) or "void"
            if name.startswith("Cast_"):
                ret = name[5:] + "*"
            out.append(f"    virtual {ret} {name}({params}){const};")
        # interface overrides (secondary blocks): thunks name the override
        for blk in sec[c]:
            for sym in blk:
                if sym.startswith("@") and owner_class(sym) == c and not re.sub(r"^@\d+@\d+@", "", sym).startswith("__dt__"):
                    real = re.sub(r"^@\d+@\d+@", "", sym)
                    dm = demangle(real)
                    m = re.match(r"^[\w:]+::(\w+)\((.*)\)$", dm)
                    rt = iface_ret.get(m.group(1)) if m else None
                    line = f"    virtual {rt or infer_ret(real) or 'void'} {m.group(1)}({m.group(2)});" if m else f"    // ?? {sym}"
                    declared = m and any((" " + m.group(1) + "(") in l for l in out[cls_start:])
                    if not declared:
                        out.append(line + "  // interface override")
        # non-virtual members of this class (from the symbol table), not already declared
        declared_names = set()
        for _l in out[cls_start:]:
            for _tok in _l.replace("(", " ( ").split():
                pass
            _p = _l.find("(")
            if _p > 0:
                declared_names.add(_l[:_p].split()[-1] if _l[:_p].split() else "")
        nv = []
        for sym2 in sorted(fn_by_class.get(c, [])):
            if sym2.startswith(("__ct__", "__dt__", "@")) or sym2 in prim[c]:
                continue
            dm2 = demangle(sym2)
            m2 = re.match(r"^[\w:]+::(\w+)\((.*)\)(\s*const)?$", dm2)
            if not m2:
                continue
            nm2, params2, const2 = m2.group(1), m2.group(2), m2.group(3) or ""
            if nm2 in ("StaticInit", "Init") or nm2 in declared_names:
                continue
            rt2 = infer_ret(sym2) or "void"
            stat = "static " if (nm2.startswith(("TRIGGER_", "TRACK_")) or nm2.endswith("StaticInit")) else ""
            if nm2.startswith(("TRIGGER_", "TRACK_")):
                rt2 = "long"
            if nm2 == "Create" and params2 == "SCR*":
                stat, rt2 = "static ", c + "*"
            nv.append(f"    {stat}{rt2} {nm2}({params2}){const2};")
            declared_names.add(nm2)
        if nv:
            out.append("    // non-virtual members (from the original symbols; return types inferred, check them)")
            out.extend(nv)
        out.append("};")
        out.append("")
        base_keys = keys[c]
        prev, prev_ifaces = c, prev_ifaces + new_ifaces
    known = {"void", "long", "int", "short", "char", "float", "double", "bool", "unsigned", "signed", "const",
             "virtual", "static", "class", "public", "object", "vector", "SCR", "OBJ", "SKL", "VIS", "ZDE",
             "MTH_tt_Vector3", "K3D_material", "ViD_tt_Stock_", "SCR_tt_StringID_", "SCR_tt_Trigger_",
             "S_Message", "S_DamageContext", "SCR_tt_MemoContext_", "SCR2CPP_Context", "SCR2CPP_Root",
             "SCR2CPP_BaseModel"} | set(IFACES) | set(chain)
    fwd = set()
    for l in out:
        if "(" not in l:
            continue
        for tok in re.findall(r"[A-Za-z_][A-Za-z0-9_]*", l[l.find("("):]):
            if tok not in known and (tok[0].isupper() or "_tt_" in tok or re.match(r"^(s[A-Z]|st_)", tok)) and not tok.startswith("Cast_"):
                fwd.add(tok)
        head = l[:l.find("(")].split()
        if len(head) >= 2:
            rt = head[-2].rstrip("*&")
            if rt not in known and (rt[:1].isupper() or "_tt_" in rt):
                fwd.add(rt)
    if fwd:
        ins = 1
        out[ins:ins] = ["struct %s;" % t for t in sorted(fwd)]
    print("\n".join(out))
    return 0


if __name__ == "__main__":
    sys.exit(main())
