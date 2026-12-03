#!/usr/bin/env python3
# Straight-line PowerPC asm -> C statements (from the P0233 agent).
# usage: python tools/asm2c.py <mangled symbol>     (or a file of asm lines)
# Handles straight-line code: m_vars/m_initVars field stores, constant loads, direct calls.
# Branches, loops and return values are NOT handled: use it for big init/descriptor functions, then
# hand-fix and verify with fmatch.py check.
import re, struct, sys

VOLATILE_G = ['r%d' % i for i in range(0, 13)]
VOLATILE_F = ['f%d' % i for i in range(0, 14)]


def flit(v):
    for d in range(1, 10):
        s = '%.*g' % (d, v)
        if struct.unpack('<f', struct.pack('<f', float(s)))[0] == v:
            break
    if '.' not in s and 'e' not in s and 'n' not in s:
        s += '.0'
    return s + 'f'


def fsym(sym):
    m = re.match(r'"?@F_([0-9a-fA-F]{8})"?@[hl][ai]?', sym)
    if not m:
        raise ValueError('bad float sym ' + sym)
    return struct.unpack('<f', bytes.fromhex(m.group(1)))[0]


def parse_mangled_params(name):
    # returns (qualified_name, class or None, [param kinds]) ; kinds: 'i' or 'f' or '?'
    m = re.match(r'^(.*?)__(.*)$', name)
    if not m:
        return name, None, None
    fname, rest = m.group(1), m.group(2)
    cls = None
    mc = re.match(r'^(\d+)(\w+?)F', rest)
    if mc and rest[len(mc.group(1)) + len(mc.group(2))] == 'F':
        n = int(mc.group(1))
        cls = rest[len(mc.group(1)):len(mc.group(1)) + n]
        params = rest[len(mc.group(1)) + n + 1:]
    else:
        mf = re.match(r'^F(.*)$', rest)
        if not mf:
            return fname, None, None
        params = mf.group(1)
    kinds = []
    i = 0
    while i < len(params):
        c = params[i]
        if c == 'v':
            break
        if c == 'f':
            kinds.append('f')
        elif c in 'lisc' or c == 'b':
            kinds.append('i')
        elif c == 'U':
            kinds.append('i')
            i += 1
        elif c == 'P':
            kinds.append('p')
            # skip pointee type
            i += 1
            while i < len(params) and params[i] == 'C':
                i += 1
            if i < len(params) and params[i] in 'lisfcbv':
                pass
            continue
        else:
            kinds.append('?')
        i += 1
    return fname, cls, kinds


class Gen:
    def __init__(self):
        self.G = {}
        self.F = {}
        self.out = []
        self.loop = None
        self.ctr = None
        self.pending_inc = None
        self.err = []

    def emit(self, s):
        self.out.append(('    ' * (2 if self.loop else 1)) + s)

    def val(self, reg):
        return self.G.get(reg, ('?',))

    def addr(self, base, k, var):
        parts = ['(char*)' + base]
        if var:
            parts.append(var)
        if k:
            if k < 0:
                parts.append('- 0x%x' % (-k))
            else:
                parts.append('+ 0x%x' % k)
        s = ' + '.join(parts[:1] + ([parts[1]] if var else []))
        if k:
            s += ' ' + (('- 0x%x' % (-k)) if k < 0 else ('+ 0x%x' % k))
        return s

    def addr_of(self, v, off):
        # v: value of base reg
        if v[0] == 'this':
            if off == 0xe8:
                return ('iv', 0, None)
            if off == 0xe4:
                return ('mv', 0, None)
            return None
        if v[0] in ('iv', 'mv'):
            return (v[0], v[1] + off, v[2])
        return None

    def mem_text(self, a):
        base = 'm_initVars' if a[0] == 'iv' else 'm_vars'
        return self.addr(base, a[1], a[2])

    def fmt_int(self, v):
        if v < 0:
            return '%d' % v
        return '0x%x' % v

    def ival(self, reg):
        v = self.val(reg)
        if v[0] == 'c':
            return self.fmt_int(v[1])
        if v[0] == 'expr':
            return v[1]
        if v[0] == 'var':
            return v[1]
        raise ValueError('int value unknown for %s: %r' % (reg, v))

    def fval(self, reg):
        v = self.F.get(reg, ('?',))
        if v[0] == 'f':
            return flit(v[1])
        if v[0] == 'expr':
            return v[1]
        raise ValueError('float value unknown for %s: %r' % (reg, v))

    def step(self, line):
        line = line.strip()
        if not line:
            return
        if line.endswith(':') and line.startswith('.L'):
            # loop head
            if self.ctr is not None:
                self.emit('unsigned long cnt = %s;' % self.fmt_int(self.ctr))
            init = self.val('r6')
            if init[0] == 'c':
                self.emit('long off = %s;' % self.fmt_int(init[1]))
            else:
                self.err.append('loop init r6 unknown %r' % (init,))
                self.emit('long off = 0;')
            self.G['r6'] = ('var', 'off', None)
            self.emit('do {')
            self.loop = True
            return
        m = re.match(r'^(\S+)\s*(.*)$', line)
        op, args = m.group(1), m.group(2)
        ops = [a.strip() for a in re.split(r',(?![^()]*\))', args)] if args else []

        if op in ('stwu', 'mflr', 'mtlr', 'blr'):
            return
        if op == 'addi' and ops[1] == 'r1':
            self.G[ops[0]] = ('?',)
            return
        if op == 'addi' and ops[0] == 'r11':
            return
        if op == 'lwz' and ops[0] == 'r0' and ops[1].endswith('(r1)'):
            return
        if op in ('stw', 'stfs', 'lfs', 'lwz') and ops[-1].endswith('(r1)'):
            if op == 'lwz':
                self.G[ops[0]] = ('?',)
            return
        if op == 'stw' and ops[0] in ('r0', 'r31') and ops[1].endswith('(r1)'):
            return
        if op == 'bl' and ops[0].startswith('_savegpr') or op == 'bl' and ops[0].startswith('_restgpr'):
            return
        if op == 'bl':
            return self.call(ops[0])
        if op == 'mtctr':
            self.ctr = self.val(ops[0])[1] if self.val(ops[0])[0] == 'c' else None
            if self.ctr is None:
                self.err.append('ctr unknown')
            return
        if op == 'bdnz':
            # end of loop
            self.emit('off += 0x%x;' % self.pending_inc if self.pending_inc else 'off += 0;')
            self.loop = None
            self.emit('} while (--cnt);')
            self.ctr = None
            self.pending_inc = None
            self.G['r6'] = ('?',)
            return
        if op == 'li':
            self.G[ops[0]] = ('c', int(ops[1], 0))
            return
        if op == 'lis':
            v = ops[1]
            if '@ha' in v:
                self.G[ops[0]] = ('sym', v)
            else:
                self.G[ops[0]] = ('c', int(v, 0) << 16)
            return
        if op == 'mr':
            self.G[ops[0]] = self.val(ops[1])
            return
        if op == 'fmr':
            self.F[ops[0]] = self.F.get(ops[1], ('?',))
            return
        if op == 'addi':
            src = self.val(ops[1])
            if not re.match(r'^-?(0x[0-9a-fA-F]+|\d+)$', ops[2]):
                # label operand (lbl@l): keep the symbol, the address is resolved by hand
                self.G[ops[0]] = ('sym', ops[2].split('@')[0])
                return
            imm = int(ops[2], 0)
            if src[0] == 'c':
                self.G[ops[0]] = ('c', src[1] + imm)
            elif src[0] in ('iv', 'mv'):
                self.G[ops[0]] = (src[0], src[1] + imm, src[2])
            elif src[0] == 'var':
                if ops[0] == 'r6' and ops[1] == 'r6' and imm == 0xdc:
                    self.pending_inc = imm
                    self.G[ops[0]] = src
                else:
                    self.err.append('addi on var')
            else:
                self.err.append('addi on %r at %s' % (src, line))
                self.G[ops[0]] = ('?',)
            return
        if op == 'add':
            a = self.val(ops[1])
            b = self.val(ops[2])
            if a[0] in ('iv', 'mv') and b[0] == 'var':
                self.G[ops[0]] = (a[0], a[1], b[1])
            elif b[0] in ('iv', 'mv') and a[0] == 'var':
                self.G[ops[0]] = (b[0], b[1], a[1])
            else:
                self.err.append('add of %r %r' % (a, b))
                self.G[ops[0]] = ('?',)
            return
        if op == 'lwz':
            off, base = re.match(r'(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', ops[1]).groups()
            off = int(off, 0)
            bv = self.val(base)
            a = self.addr_of(bv, off)
            if a is not None:
                if a[0] == 'iv' and a[1] == 0 and a[2] is None:
                    pass
                self.G[ops[0]] = ('expr', '*(long*)(%s)' % self.mem_text(a)) if a[0] != 'this' else ('?',)
                # keep pointer aliases for base pointers
                if a[1] == 0 and a[2] is None and bv[0] == 'this':
                    self.G[ops[0]] = (a[0], 0, None)
            else:
                self.G[ops[0]] = ('?',)
            return
        if op in ('stw', 'stfs'):
            off, base = re.match(r'(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', ops[1]).groups()
            off = int(off, 0)
            bv = self.val(base)
            a = self.addr_of(bv, off)
            if a is None:
                self.err.append('store to unknown base: ' + line)
                return
            if op == 'stw':
                self.emit('*(long*)(%s) = %s;' % (self.mem_text(a), self.ival(ops[0])))
            else:
                self.emit('*(float*)(%s) = %s;' % (self.mem_text(a), self.fval(ops[0])))
            return
        if op == 'lfs':
            m2 = re.match(r'(".*?"|\S+?)\((r\d+)\)', ops[1])
            sym, base = m2.group(1), m2.group(2)
            if '@F_' in sym:
                self.F[ops[0]] = ('f', fsym(sym))
            else:
                off = int(sym, 0)
                bv = self.val(base)
                a = self.addr_of(bv, off)
                if a is None:
                    self.err.append('lfs unknown base: ' + line)
                    self.F[ops[0]] = ('?',)
                else:
                    self.F[ops[0]] = ('expr', '*(float*)(%s)' % self.mem_text(a))
            return
        if op == 'lfs':
            return
        self.err.append('unhandled: ' + line)

    def call(self, target):
        if target.startswith('SCR2CPP_PushContext'):
            self.emit('SCR2CPP_Context ctx(m_scr);')
            return
        if target.startswith('SCR2CPP_PopContext'):
            return
        if target.startswith('__as__17sAttackDescriptor'):
            d = self.val('r3')
            s = self.val('r4')
            self.emit('*(sAttackDescriptor*)(%s) = *(sAttackDescriptor*)(%s);' % (self.mem_text(d), self.mem_text(s)))
            return
        fname, cls, kinds = parse_mangled_params(target)
        if kinds is None:
            self.err.append('cannot parse ' + target)
            return
        args = []
        ireg = 3 if cls is None else 4
        freg = 1
        if cls is not None:
            if self.val('r3') != ('this',):
                self.err.append('member call without this in r3: ' + target)
        for k in kinds:
            if k == 'i':
                args.append(self.ival('r%d' % ireg))
                ireg += 1
            elif k == 'f':
                args.append(self.fval('f%d' % freg))
                freg += 1
            else:
                self.err.append('param kind %s in %s' % (k, target))
        if cls is not None:
            q = '%s::%s' % (cls, fname)
        else:
            q = fname
        self.emit('%s(%s);' % (q, ', '.join(args)))
        for r in VOLATILE_G:
            self.G.pop(r, None)
        for f in VOLATILE_F:
            self.F.pop(f, None)
        self.G['r3'] = ('?',)

    def run(self, lines):
        for ln in lines:
            ln = re.sub(r'^\s*\.fn.*$', '', ln)
            if ln.strip().startswith('.endfn') or ln.strip().startswith('.fn') or not ln.strip():
                continue
            if ln.strip() == 'blr':
                continue
            try:
                self.step(ln)
            except Exception as e:  # keep going: emit the raw line for hand translation
                self.out.append('    // ?? ' + ln.strip() + '   (' + str(e)[:60] + ')')
                self.err.append(ln.strip())
        return self.out


if __name__ == '__main__':
    import os
    if os.path.exists(sys.argv[1]):
        src = open(sys.argv[1]).read().splitlines()
    else:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import fmatch
        src = fmatch.target_asm(sys.argv[1], fmatch.get_index()).splitlines()
    src = [l.split('*/')[-1] for l in src]
    g = Gen()
    g.G['r31'] = ('this',)
    g.G['r3'] = ('this',)
    lines = []
    for l in src:
        l = l.strip()
        if l.startswith('.L'):
            # label lines like ".L_xxx:" or "b .L_xxx"
            pass
        lines.append(l)
    # Pre-mark: mr r31, r3 handled by step
    out = g.run(lines)
    print('\n'.join(out))
    print('// ERRORS:' if g.err else '// no errors', file=sys.stderr)
    for e in g.err:
        print('  ' + e, file=sys.stderr)
