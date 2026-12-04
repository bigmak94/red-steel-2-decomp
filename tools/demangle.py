import re, sys
def split_name(n):
    """return (func, cls, const, params_str) or None for C names"""
    depth = 0; k = 1
    while k < len(n)-1:
        ch = n[k]
        if ch == '<': depth += 1
        elif ch == '>': depth -= 1
        elif ch == '_' and n[k+1] == '_' and depth == 0 and k > 0:
            rest = n[k+2:]
            if rest and (rest[0] in 'FQC' or rest[0].isdigit()):
                return n[:k], rest
        k += 1
    return None
def parse_qual(s, p):
    """parse class qualifier at s[p]: returns (names, p)"""
    if s[p] == 'Q':
        cnt = int(s[p+1]); p += 2; names = []
        for _ in range(cnt):
            m = re.match(r'\d+', s[p:]); L = int(m.group()); p += len(m.group())
            names.append(s[p:p+L]); p += L
        return names, p
    m = re.match(r'\d+', s[p:])
    if m:
        L = int(m.group()); p += len(m.group()); return [s[p:p+L]], p+L
    return [], p
def parse_type(s, p):
    """returns (kind, p) kind in int,float,double,ll,void,ellipsis,struct"""
    while p < len(s) and s[p] in 'CVUS': p += 1
    c = s[p]
    if c in 'PR':
        p += 1
        while p < len(s) and s[p] in 'CV': p += 1
        if s[p] == 'F':
            p = parse_params(s, p+1)[1]
            if p < len(s) and s[p] == '_': p = parse_type(s, p+1)[1]
            return 'int', p
        if s[p] == 'M':
            _, p = parse_qual(s, p+1)
            k, p = parse_type(s, p)
            return 'int', p
        _, p = parse_type(s, p); return 'int', p
    if c == 'A':
        m = re.match(r'A(\d+)_', s[p:]); p += len(m.group())
        _, p = parse_type(s, p); return 'int', p
    if c == 'M':
        _, p = parse_qual(s, p+1)
        if s[p] == 'F' or (s[p] == 'C' and s[p+1] == 'F'):
            if s[p] == 'C': p += 1
            p = parse_params(s, p+1)[1]
            if p < len(s) and s[p] == '_': p = parse_type(s, p+1)[1]
            return 'ptmf', p
        _, p = parse_type(s, p); return 'int', p
    if c == 'Q' or c.isdigit():
        _, p = parse_qual(s, p); return 'struct', p
    if c == 'F':
        p = parse_params(s, p+1)[1]
        if p < len(s) and s[p] == '_': p = parse_type(s, p+1)[1]
        return 'int', p
    m = {'v':'void','c':'int','s':'int','i':'int','l':'int','b':'int','w':'int','x':'ll','f':'float','d':'double','r':'double','e':'ellipsis'}
    return m[c], p+1
def parse_params(s, p):
    out = []
    while p < len(s) and s[p] != '_':
        k, p = parse_type(s, p); out.append(k)
    return out, p
def sig(n):
    """returns dict(func, cls, const, params[list kinds]) or None"""
    sp = split_name(n)
    if not sp: return None
    func, rest = sp
    try:
        p = 0; cls = []
        if rest[0] != 'F':
            cls, p = parse_qual(rest, 0)
        const = False
        if rest[p] == 'C': const = True; p += 1
        if rest[p] != 'F': return None
        params, p = parse_params(rest, p+1)
    except Exception:
        return None
    if params == ['void']: params = []
    return {'func': func, 'cls': cls, 'const': const, 'params': params}
def regs_expected(sg, assume_this=True):
    """max int regs, max float regs"""
    ni = 0; nf = 0
    if sg['cls'] and assume_this: ni = 1
    if sg['func'] == '__dt': ni += 1   # CW destructors take a hidden 'short delete-flag' argument
    if sg['func'] == '__ct': ni += 1   # constructors of classes with virtual bases take a hidden flag (rare): be permissive
    for k in sg['params']:
        if k in ('int','struct','ptmf'): ni += 1
        elif k == 'll': ni += 1 + (ni % 2 == 1) ; ni += 1  # align to odd pair r3:r4, r5:r6
        elif k in ('float','double'): nf += 1
        elif k == 'ellipsis': return None
    return ni, nf
def class_of(n):
    s = sig(n)
    if s and s['cls']: return '::'.join(s['cls'])
    return None
def pretty(n):
    s = sig(n)
    if not s: return n
    return ('::'.join(s['cls'] + [s['func']]) if s['cls'] else s['func']) + '(' + ','.join(s['params']) + ')' + (' const' if s['const'] else '')
if __name__ == '__main__' and len(sys.argv) == 1:
    for t in ['SetColorBlend__21GRD_tt_BlendStateDescF11GRD_BlendOp13GRD_BlendFunc13GRD_BlendFunc13GRD_BlendType',
              'KeyToIndex<21GRD_tt_BlendStateDesc>__52TOOhash<21GRD_tt_BlendStateDesc,P14GRD_BlendState,8>CF21GRD_tt_BlendStateDesc_Ul',
              'ViD_SectoUpdateApply_C__FlP14MTH_tt_Vector3','__ct__14GRD_Driver_WIIFPC26GRD_tt_DriverCreationParam',
              'IO_JoystickRumbleSet_C__Fllff','__ct__Q36Quazal15StepSequenceJob4StepFMQ26Quazal15StepSequenceJobFPCvPv_vPCc','main','__sinit_\\WmlVector3_cpp']:
        s = sig(t); print(t[:60], s, s and regs_expected(s))

# ---- full textual demangler (CodeWarrior / cfront-style), best effort
_BASIC = {'v':'void','c':'char','s':'short','i':'int','l':'long','x':'long long','f':'float','d':'double','r':'long double','b':'bool','w':'wchar_t','e':'...'}
def _qual_str(s, p):
    names, p = parse_qual(s, p)
    return '::'.join(_tmpl(n) for n in names), p
def _tmpl(n):
    m = re.match(r'([^<]+)<(.*)>$', n)
    if not m: return n
    args = []; q = m.group(2); k = 0
    out = []
    while k < len(q):
        try:
            if q[k].isdigit() and not re.match(r'\d+[A-Za-z_]', q[k:]):
                m2 = re.match(r'-?\d+', q[k:]); out.append(m2.group()); k += len(m2.group())
            else:
                t, k = _type_str(q, k); out.append(t)
        except Exception:
            out.append(q[k:]); break
        if k < len(q) and q[k] == ',': k += 1
    return m.group(1) + '<' + ', '.join(out) + '>'
def _type_str(s, p):
    pre = ''
    while p < len(s) and s[p] in 'CVUS':
        pre += {'C':'const ','V':'volatile ','U':'unsigned ','S':'signed '}[s[p]]; p += 1
    c = s[p]
    if c in 'PR':
        op = '*' if c == 'P' else '&'; p += 1
        cv = ''
        while s[p] in 'CV': cv += {'C':'const ','V':'volatile '}[s[p]]; p += 1
        if s[p] == 'F':
            params, p = _params_str(s, p+1); ret = 'void'
            if p < len(s) and s[p] == '_': ret, p = _type_str(s, p+1)
            return pre + '%s (%s)(%s)' % (ret, op, params), p
        inner, p = _type_str(s, p)
        return pre + cv + inner + op, p
    if c == 'A':
        m = re.match(r'A(\d+)_', s[p:]); p += len(m.group()); inner, p = _type_str(s, p)
        return pre + inner + '[%s]' % m.group(1), p
    if c == 'M':
        cls, p = _qual_str(s, p+1)
        if s[p] == 'C': p += 1
        if s[p] == 'F':
            params, p = _params_str(s, p+1); ret = 'void'
            if p < len(s) and s[p] == '_': ret, p = _type_str(s, p+1)
            return '%s (%s::*)(%s)' % (ret, cls, params), p
        inner, p = _type_str(s, p); return '%s %s::*' % (inner, cls), p
    if c == 'Q' or c.isdigit():
        q, p = _qual_str(s, p); return pre + q, p
    if c == 'F':
        params, p = _params_str(s, p+1); ret = 'void'
        if p < len(s) and s[p] == '_': ret, p = _type_str(s, p+1)
        return '%s (%s)' % (ret, params), p
    return pre + _BASIC[c], p+1
def _params_str(s, p):
    out = []
    while p < len(s) and s[p] != '_':
        t, p = _type_str(s, p); out.append(t)
    return ', '.join(out), p
def demangle(n):
    sp = split_name(n)
    if not sp: return n
    func, rest = sp
    try:
        p = 0; cls = ''
        if rest[0] != 'F': cls, p = _qual_str(rest, 0)
        const = rest[p] == 'C'
        if const: p += 1
        if rest[p] != 'F': return n
        params, p = _params_str(rest, p+1)
        if params == 'void': params = ''
        ret = ''
        if p < len(rest) and rest[p] == '_':
            ret, p = _type_str(rest, p+1); ret += ' '
        last = cls.split('::')[-1] if cls else ''
        if func == '__ct': func = re.sub(r'<.*', '', last)
        elif func == '__dt': func = '~' + re.sub(r'<.*', '', last)
        return ret + (cls + '::' if cls else '') + _tmpl(func) + '(' + params + ')' + (' const' if const else '')
    except Exception:
        return n
if __name__ == '__main__' and len(sys.argv) > 1:
    for a in sys.argv[1:]: print(demangle(a))
