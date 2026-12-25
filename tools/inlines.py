#!/usr/bin/env python3
"""Small functions without a branch or a call -> C++ text, for tools/headers.py.

    tools/dk.sh python3 tools/inlines.py FUNC...        what a function stores and returns, as expressions

The instructions are followed once with an expression in every register. read(img, f, n) gives
{'stores': [(address, width, kind, value)], 'v0': ..., 'f0': ...} or None when the function has a branch, a call, or an
instruction that is not known here. An expression is a tuple:
  ('c', n)  ('fc', x)            a constant, a float constant
  ('p', i)                       a parameter; 0 is `this` in a method
  ('g', name, off)               the address of a variable
  ('+', e, n)                    e plus a constant
  ('l', kind, width, address)    a value loaded from memory
  (op, a, b)                     op = add sub and or xor sll srl sra slt sltu mul, adds subs muls divs for float
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import demangle as dm  # noqa: E402
import image as im  # noqa: E402

LOAD = {32: ('s8', 1), 33: ('s16', 2), 35: ('int', 4), 36: ('u8', 1), 37: ('u16', 2), 39: ('u32', 4), 49: ('float', 4), 55: ('64', 8)}
STORE = {40: ('8', 1), 41: ('16', 2), 43: ('int', 4), 57: ('float', 4), 63: ('64', 8)}
FLOAT = {'float', 'double'}


def plus(e, n):
    if e[0] == 'c':
        return ('c', signed(e[1] + n))
    if e[0] == 'g':
        return ('g', e[1], e[2] + n)
    if e[0] == '+':
        e, n = e[1], e[2] + n
    return ('+', e, n) if n else e


def signed(v):
    v &= 0xFFFFFFFF
    return v - (1 << 32) if v >> 31 else v


def method(n):
    return bool(n and n.cls and not n.static and n.kind in ('func', 'ctor', 'dtor', 'oper'))


def params(n, static=False):
    """The registers that the parameters arrive in: {register or ('f', register): index}, `this` first."""
    out, r, f = {}, 4, 12
    args = list(n.args or []) if n else []
    this = method(n) and not static
    if this:
        out[4], r = 0, 5
    for i, t in enumerate(args):
        if t in FLOAT:
            out['f', f] = i + this
            f += 1
        else:
            out[r] = i + this
            r += 1
    return out


def read(img, f, n=None, static=False):
    n = n or dm.parse(f.name)
    R = {0: ('c', 0)}
    for r, i in params(n, static).items():
        R[r] = ('p', i)
    rel = {o: (t, x, add) for o, t, x, add in img.relocs(f)}
    stores, size, end = [], f.size // 4, None
    order = list(range(size))
    for i in range(size):                                  # `jr ra` and its delay slot end it
        if img.word(f.addr + 4 * i) == 0x03E00008:
            order = order[:i] + [i + 1]
            end = i
            break
    if end is None:
        return None

    def g(r):
        return R.get(r)

    def address(rs, imm, o):
        t = rel.get(o)
        if t and t[0] == 'R_MIPS_LO16':
            return glob(t)
        e = g(rs)
        return plus(e, imm) if e else None

    def glob(t):
        x, add = t[1], t[2] or 0
        if isinstance(x, int):
            s = img.label(x) if img.name == 'main' else None
            if not s or not isinstance(s, str) or '0x' in s:
                return ('g', '@%x' % x, 0)
            nm, _, off = s.partition('+')
            return ('g', nm, int(off, 0) if off else 0)
        return ('g', x, add)
    for i in order:
        w, o = img.word(f.addr + 4 * i), 4 * i
        op, rs, rt, rd, sa, fn, imm = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63, w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if w == 0:
            continue
        if op == 15:
            t = rel.get(o)
            R[rt] = ('hi',) if t and t[0] == 'R_MIPS_HI16' else ('c', signed(imm << 16))
        elif op in (9, 25):
            t = rel.get(o)
            if t and t[0] == 'R_MIPS_LO16':
                R[rt] = glob(t)
            elif not g(rs):
                return None
            else:
                R[rt] = plus(g(rs), simm)
        elif op in (12, 13, 14):
            a = g(rs)
            if not a:
                return None
            if a[0] == 'c':
                R[rt] = ('c', signed({12: a[1] & imm, 13: a[1] | imm, 14: a[1] ^ imm}[op]))
            else:
                R[rt] = ({12: 'and', 13: 'or', 14: 'xor'}[op], a, ('c', imm))
        elif op in (10, 11):
            if not g(rs):
                return None
            R[rt] = ('slt' if op == 10 else 'sltu', g(rs), ('c', simm))
        elif op in LOAD:
            a = address(rs, simm, o)
            if not a or a[0] == 'hi':
                return None
            if any(s[0] == a for s in stores):             # reads what was just written: not simple
                return None
            v = ('l',) + LOAD[op] + (a,)
            R[('f', rt) if op == 49 else rt] = v
        elif op in STORE:
            a, v = address(rs, simm, o), R.get(('f', rt)) if op == 57 else g(rt)
            if op == 57 and v is None:
                return None
            if not a or not v or a[0] == 'hi':
                return None
            stores.append((a,) + (STORE[op][1], STORE[op][0], v))
        elif op == 0 and fn in (0x21, 0x2D, 0x23, 0x2F, 0x24, 0x25, 0x26, 0x27, 0x2A, 0x2B, 0x00, 0x02, 0x03, 0x04, 0x06, 0x18):
            a, b = g(rs), g(rt)
            if fn in (0, 2, 3):
                if not b:
                    return None
                R[rd] = ({0: 'sll', 2: 'srl', 3: 'sra'}[fn], b, ('c', sa)) if b[0] != 'c' else \
                    ('c', signed({0: b[1] << sa, 2: (b[1] & 0xFFFFFFFF) >> sa, 3: b[1] >> sa}[fn]))
                continue
            if not a or not b:
                return None
            if fn in (0x21, 0x2D) and b == ('c', 0):
                R[rd] = a
            elif fn in (0x21, 0x2D) and a == ('c', 0):
                R[rd] = b
            elif fn == 0x25 and b == ('c', 0):
                R[rd] = a
            elif fn in (0x21, 0x2D) and b[0] == 'c':
                R[rd] = plus(a, b[1])
            elif fn in (0x21, 0x2D) and a[0] == 'c':
                R[rd] = plus(b, a[1])
            elif fn in (4, 6):
                R[rd] = ('sll' if fn == 4 else 'srl', b, a)
            elif fn == 0x27:
                R[rd] = ('nor', a, b)
            else:
                R[rd] = ({0x21: 'add', 0x2D: 'add', 0x23: 'sub', 0x2F: 'sub', 0x24: 'and', 0x25: 'or', 0x26: 'xor', 0x2A: 'slt',
                          0x2B: 'sltu', 0x18: 'mul'}[fn], a, b)
        elif op == 17 and rs == 4 and w & 0x7FF == 0:      # mtc1
            v = g(rt)
            if not v:
                return None
            R['f', rd] = ('fc', struct.unpack('<f', struct.pack('<i', v[1]))[0]) if v[0] == 'c' else ('bits', v, None)
        elif op == 17 and rs == 16 and fn in (0, 1, 2, 3, 6, 7, 5):
            a, b = R.get(('f', rd)), R.get(('f', rt))
            if not a or fn in (0, 1, 2, 3) and not b:
                return None
            R['f', sa] = a if fn == 6 else ({0: 'adds', 1: 'subs', 2: 'muls', 3: 'divs', 7: 'negs', 5: 'abss'}[fn], a, b)
        elif op == 17 and rs == 20 and fn == 0x20:         # cvt.s.w
            a = R.get(('f', rd))
            if not a or a[0] != 'bits':
                return None
            R['f', sa] = ('tofloat', a[1], None)
        elif w == 0x03E00008:
            continue
        else:
            return None
    return {'stores': stores, 'v0': R.get(2), 'f0': R.get(('f', 0))}


# ---- expressions to text ----
BIN = {'add': '+', 'sub': '-', 'and': '&', 'or': '|', 'xor': '^', 'sll': '<<', 'srl': '>>', 'sra': '>>', 'slt': '<', 'sltu': '<', 'mul': '*',
       'adds': '+', 'subs': '-', 'muls': '*', 'divs': '/'}


class No(Exception):
    """No text for this expression."""


def number(v, hexa=False):
    return '0x%X' % (v & 0xFFFFFFFF) if hexa else str(v)


def floating(x):
    s = '%.9g' % x
    for k in range(1, 10):
        t = '%.*g' % (k, x)
        if struct.pack('<f', float(t)) == struct.pack('<f', x):
            s = t
            break
    if 'e' not in s and '.' not in s:
        s += '.0'
    return s + 'f'


class Writer:
    """names: the parameters' names (0: `this`); place(address, width, kind) -> (text, type) of the member there."""

    def __init__(self, names, place):
        self.names, self.place, self.types = names, place, None

    def text(self, e, top=False):
        k = e[0]
        if k == 'c':
            return number(e[1])
        if k == 'fc':
            return floating(e[1])
        if k == 'p':
            return self.names[e[1]]
        if k == 'l':
            return self.place(e[3], e[2], e[1])[0]
        if k in ('+', 'g'):
            return self.place(e, 0, 'address')[0]
        if k == 'bits':
            raise No()
        if k == 'negs':
            return '-' + self.text(e[1])
        if k == 'tofloat':
            return '(f32)' + self.text(e[1])
        if k == 'nor' and e[2] == ('c', 0):
            return '~' + self.text(e[1])
        if k == 'sltu' and e[1] == ('c', 0):
            s = self.condition(e[2], '!=')
        elif k == 'sltu' and e[2] == ('c', 1):
            s = self.condition(e[1], '==')
        elif k == 'xor' and e[2] == ('c', 1) and e[1][0] in ('slt', 'sltu') and e[1][1:] != (('c', 0),):
            s = '%s >= %s' % (self.text(e[1][1]), self.text(e[1][2]))
        elif k == 'and' and e[2] == ('c', 1) and e[1][0] == 'xor' and e[1][2] == ('c', 1) and e[1][1][0] in ('sra', 'srl'):
            s = '(%s & 0x%X) == 0' % (self.text(e[1][1][1]), 1 << e[1][1][2][1])
        elif k == 'and' and e[2] == ('c', 1) and e[1][0] in ('sra', 'srl') and e[1][2][0] == 'c':
            s = '(%s & 0x%X) != 0' % (self.text(e[1][1]), 1 << e[1][2][1])
        elif k == 'and' and e[2][0] == 'c':
            s = '%s & 0x%X' % (self.text(e[1]), e[2][1] & 0xFFFFFFFF)
        elif k == 'or' and e[2][0] == 'c':
            s = '%s | 0x%X' % (self.text(e[1]), e[2][1] & 0xFFFFFFFF)
        elif k == 'mul' or k in BIN:
            s = '%s %s %s' % (self.text(e[1]), BIN[k], self.text(e[2]))
        else:
            raise No()
        return s if top else '(%s)' % s

    def condition(self, e, op):
        if e[0] == 'xor':
            return '%s %s %s' % (self.text(e[1]), op, self.text(e[2]))
        return '%s %s 0' % (self.text(e), op)

    def store(self, s):
        """One assignment."""
        a, width, kind, v = s
        dst, t = self.place(a, width, kind)
        same = ('l',)
        if v[0] in ('or', 'and', 'xor', 'add', 'sub', 'adds', 'subs', 'muls') and v[1][:1] == same and v[1][3] == a:
            if v[0] == 'and' and v[2][0] == 'c' and v[2][1] < 0:
                return '%s &= ~0x%X;' % (dst, ~v[2][1] & 0xFFFFFFFF)
            if v[0] in ('or', 'and', 'xor') and v[2][0] == 'c':
                return '%s %s= 0x%X;' % (dst, BIN[v[0]], v[2][1] & 0xFFFFFFFF)
            return '%s %s= %s;' % (dst, BIN[v[0]], self.text(v[2], True))
        if v[0] == '+' and v[1][0] == 'l' and v[1][3] == a:
            return '%s%s;' % (dst, '++' if v[2] == 1 else '--' if v[2] == -1 else ' += %d' % v[2] if v[2] > 0 else ' -= %d' % -v[2])
        if v == ('c', 0) and t == 'f32':
            return '%s = 0.0f;' % dst
        if v[0] == 'c' and t == 'f32':
            return '%s = %s;' % (dst, floating(struct.unpack('<f', struct.pack('<i', v[1]))[0]))
        if v[0] == 'c' and t and t.endswith('*') and v[1] == 0:
            return '%s = 0;' % dst
        if v[0] == 'c' and t in ('u8', 'u16') and v[1] < 0:
            return '%s = 0x%X;' % (dst, v[1] & (0xFF if t == 'u8' else 0xFFFF))
        x = self.text(v, True)
        have = self.types[v[1]] if v[0] == 'p' and self.types else None
        if t and have and have != t and '*' in t + have and '[' not in t + have:
            x = '(%s)%s' % (t, x)                          # a number kept as a pointer, or an object seen as another class
        return '%s = %s;' % (dst, x)


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    for x in a:
        f = im.find(x)
        f = f[1] if isinstance(f, tuple) else f
        print(f.demangled, read(im.load(f.image), f))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
