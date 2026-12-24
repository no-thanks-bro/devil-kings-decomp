#!/usr/bin/env python3
"""What the code does with the objects of a class: the part of tools/classes.py that reads instructions.

Every function is followed with the values its registers and stack slots can hold: a pointer into an object of a
known class, the address of a global, a constant, a multiple of an index. A pointer gets its class from `this`, the
parameter types in mangled names, constructors, virtual tables, and (from the round before) from members,
globals, parameters and return values whose class became known by where they are handed to.

A value is a tuple:
  ('T', class, offset, stride, origin)   pointer into an object; stride > 0: plus any multiple of it
  ('G', name, offset, stride)            address of a global
  ('L', origin, offset)                  pointer whose class is not known yet, but where it came from
  ('K', n)  ('S', offset)                constant, stack address
  ('X', token, factor)                   an unknown number times a constant
  ('V', class, offset)  ('F', class, slot)   virtual table, function taken from it
  ('N', site, offset, size)              memory from operator new; site: the call
An origin is ('m', class, offset) member, ('g', name, offset) global, ('p', function, i) argument register,
('r', name) return value, ('t', class, 0) `this`, ('o', name, 0) a global object, ('n', site, size) made by the
constructor called on that memory.
"""
import bisect
import collections
import math
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import abi  # noqa: E402
import demangle as dm  # noqa: E402
import heavy  # noqa: E402
import image as im  # noqa: E402

LOAD = {32: ('s8', 1), 33: ('s16', 2), 34: ('part', 4), 35: ('int', 4), 36: ('u8', 1), 37: ('u16', 2), 38: ('part', 4), 39: ('u32', 4),
        49: ('float', 4), 55: ('64', 8), 26: ('part', 8), 27: ('part', 8), 30: ('128', 16), 54: ('vec', 16)}
STORE = {40: ('8', 1), 41: ('16', 2), 42: ('part', 4), 43: ('int', 4), 44: ('part', 8), 45: ('part', 8), 46: ('part', 4),
         57: ('float', 4), 63: ('64', 8), 31: ('128', 16), 62: ('vec', 16)}
SCALAR = {'void', 'char', 'short', 'int', 'long', 'float', 'double', 'bool', 'unsigned char', 'signed char', 'unsigned short',
          'unsigned int', 'unsigned long', 'long long', 'unsigned long long', 'long double', '...', 'wchar_t', 'int128_t'}


class Known:
    """What is known so far; the workers of tools/heavy.py get it by fork."""

    def __init__(self):
        self.base, self.vptr, self.members, self.globs, self.params, self.rets = {}, {}, {}, {}, {}, {}
        self.slots, self.first, self.spans, self.statics = {}, {}, [], set()
        self.size, self.weak = {}, set()                   # weak: origins whose class is known from stores only

    def chain(self, c):
        out = []
        while c and c not in out:
            out.append(c)
            c = self.base.get(c)
        return out

    def common(self, a, b):
        if a == b:
            return a
        cb = self.chain(b)
        return next((x for x in self.chain(a) if x in cb), None)

    def member(self, c, off):
        """Class a pointer member points to."""
        if off == 4 and 'cUnit' in self.chain(c):          # the list pointer: the same kind of object
            return c
        m = re.match(r'cManager<(\w+)>$', next((x for x in self.chain(c) if x.startswith('cManager<')), ''))
        if m and off in (0, 0x10):
            return m.group(1)
        return next((self.members[x, off] for x in self.chain(c) if (x, off) in self.members), None)

    def owner(self, c, off):
        """The class among c and its bases that holds the offset."""
        for b in reversed(self.chain(c)):
            if b in self.size and off < self.size[b]:
                return b
        return c

    def vtable_at(self, c):
        return next((self.vptr[x] for x in reversed(self.chain(c)) if x in self.vptr), None)


K = Known()


def target(t):
    """What a parameter type points to ('cEm' for 'const cEm &'), or None."""
    t = re.sub(r'\bconst\b ?|\bvolatile\b ?', '', t).strip()
    m = re.match(r'(.*?) ?\(\*\)((?:\[\d+\])+)$', t)
    if m:
        return m.group(1) + m.group(2)
    if '(' in t or t[-1:] not in '*&':
        return None
    return t[:-1].rstrip()


def spread(n):
    """Argument registers of a parsed name: [(register, type)], `this` as ('this', class)."""
    out, i, f = [], 4, 12
    if n.cls and n.mangled not in K.statics and abi.has_this(n) and n.kind in ('func', 'oper', 'ctor', 'dtor'):
        out.append((4, ('this', n.cls)))
        i = 5
    for t in n.args or []:
        if t in ('float', 'double') and f < 20:
            out.append((32 + f, t))
            f += 1
        elif t == '...':
            break
        elif i < 12:
            out.append((i, t))
            i += 1
    return out


def join(a, b, at):
    if a == b:
        return a
    x = ('X', at, 1)
    if a is None or b is None:
        return x
    if a == ('K', 0) and b[0] in 'TLGN':
        return b
    if b == ('K', 0) and a[0] in 'TLGN':
        return a
    if a[0] == b[0] == 'T':
        c = K.common(a[1], b[1])
        if c:
            o = a[4] if a[4] == b[4] else None
            if a[2] == b[2] and a[3] == b[3]:
                return ('T', c, a[2], a[3], o)
            s = math.gcd(math.gcd(a[3], b[3]), abs(a[2] - b[2]))
            return ('T', c, min(a[2], b[2]), s, o)
        return x
    if a[0] == b[0] == 'G' and a[1] == b[1]:
        return ('G', a[1], min(a[2], b[2]), math.gcd(math.gcd(a[3], b[3]), abs(a[2] - b[2])))
    if a[0] == b[0] == 'L' and a[1] == b[1]:
        return x
    return x


def plus(a, n):
    """Value plus a constant."""
    if a is None:
        return None
    if a[0] == 'K':
        return ('K', (a[1] + n) & 0xFFFFFFFF)
    if a[0] == 'S':
        return ('S', a[1] + n)
    if a[0] in 'TGLVN':
        return a[:2] + (a[2] + n,) + a[3:]
    return None


def index(p, x):
    """Pointer plus index * constant."""
    if p[0] == 'T' and p[2] == 0 and x[2] == 1 and p[1] not in SCALAR:
        return p[:3] + (0, None)                           # a number of bytes that is not known: another object of an array
    if p[0] in 'TG':
        return p[:3] + (math.gcd(p[3], abs(x[2])),) + p[4:]
    return None


class Walk:
    def __init__(self, img, f, facts):
        self.img, self.f, self.facts = img, f, facts
        self.collect = False
        self.jalr = None
        self.at = f.addr                                   # the last instruction before a call
        self.tables = {}                                   # what a store of a virtual table fills, for each way to it

    def gname(self, t):
        if isinstance(t, str):
            return t, 0
        n = self.img.sym_at(t)
        if not n and self.img.name == 'main':
            i = bisect.bisect(K.spans, (t, 1 << 40)) - 1
            if i >= 0 and t < K.spans[i][1]:
                return K.spans[i][2], t - K.spans[i][0]
        return n or '%s:0x%x' % (self.img.name, t), 0

    def glob(self, r):
        n, o = self.gname(r[1])
        return ('G', n, r[2] + o, 0)

    def norm(self, v):
        """The address of a global object of a known class becomes a pointer to it."""
        if v and v[0] == 'G':
            t = K.globs.get(v[1])
            if t and t[0] == 'is':
                return ('T', t[1], v[2], v[3], ('o', v[1], 0))
        return v

    def start(self):
        f = self.f
        st = {29: ('S', 0)}
        n = dm.parse(f.name) if f.named else None
        if n and n.kind in ('func', 'oper', 'ctor', 'dtor'):
            for r, t in spread(n):
                st[r] = self.param(r, t)
        else:
            for i in range(4, 12):
                t = K.params.get((f.ref, i))
                st[i] = ('T', t, 0, 0, ('p', f.ref, i)) if t else ('L', ('p', f.ref, i), 0)
        return st

    def param(self, r, t):
        if isinstance(t, tuple):
            return ('T', t[1], 0, 0, ('t', t[1], 0))
        p = target(t)
        if p and p not in ('void',):
            return ('T', p, 0, 0, None)
        return ('L', ('p', self.f.ref, r), 0) if p or t in ('unsigned int', 'int') else None

    # ---- facts
    def add(self, kind, key, val=1):
        if self.collect:
            self.facts[kind].setdefault(key, collections.Counter())[self.f.ref if val is None else val] += 1

    def access(self, p, kind, width, rw):
        if self.collect and p and p[0] == 'T' and p[1] not in SCALAR:
            c = self.facts['access'].setdefault((p[1], p[2], p[3], kind, width, rw), collections.Counter())
            c[self.f.ref] += 1
            if p[4] and p[4][0] == 't' and not p[3]:
                self.add('own', (p[4][1], p[2], width), None)

    def vote(self, v, t, how):
        """The value v is used where the type t* is asked for."""
        if not self.collect or not v or not t:
            return
        if v[0] == 'T':
            if v[4] and v[4][0] == 'o':
                self.add('gis', (v[4][1], v[2], v[3]), (t, how))
            elif v[4] and v[4][0] != 't' and v[2] == 0 and not v[3]:
                self.add('use', v[4], (t, how))
            if (v[2] or how == 'arg') and v[1] not in SCALAR:
                self.add('embed', (v[1], v[2], v[3]), (t, how))
            elif v[2] == 0 and how != 'arg' and t != v[1]:
                self.add('embed', (v[1], 0, v[3]), (t, how))
        elif v[0] == 'L' and v[2] == 0:
            self.add('use', v[1], (t, how))
        elif v[0] == 'G':
            self.add('gis', (v[1], v[2], v[3]), (t, how))

    # ---- calls
    def call(self, st, tgt):
        name, ret = None, None
        jr, self.jalr = self.jalr, None
        if tgt is not None:
            c = abi.callee(self.img, tgt)
            if c:
                name = c[1].name if c[1].named else K.first.get(c[1].ref, c[1].ref)
            elif isinstance(tgt, str):
                name = tgt
        elif jr and jr[0] == 'F':
            s = K.slots.get((jr[1], jr[2]))
            name = s
            self.add('slot', (jr[1], jr[2]))
        elif jr and jr[0] == 'L' and jr[1][0] == 'g':
            for i in range(4, 8):
                v = st.get(i)
                if v and v[0] == 'T' and v[2] == 0 and not v[3]:
                    self.add('table', (jr[1][1], i), v[1])
        n = dm.parse(name) if name and ':' not in name else None
        if n and n.kind in ('func', 'oper', 'ctor', 'dtor'):
            if n.cls:
                self.add('calls', n.cls, None)
            for r, t in spread(n):
                v = self.norm(st.get(r))
                if isinstance(t, tuple):
                    if v and v[0] == 'N' and v[2] == 0 and n.kind == 'ctor':
                        self.add('made', (v[1], v[3]), (None, n.cls))
                    elif v and v[0] == 'T' and v[4] and v[4][0] == 'n' and v[2] == 0 and n.kind == 'ctor':
                        self.add('made', v[4][1:], (None, n.cls))
                    self.vote(v, t[1], 'ctor' if n.kind == 'ctor' else 'dtor' if n.kind == 'dtor' else 'this')
                else:
                    p = target(t)
                    if p and p != 'void':
                        self.vote(v, p, 'arg')
            if n.kind == 'ctor':
                m = re.match(r'cManager<(\w+)>$', n.cls)
                k = st.get(5)
                if m and k and k[0] == 'K':
                    self.add('size', m.group(1), ('manager', k[1]))
                v = self.norm(st.get(4))
                ret = v if v and v[0] == 'T' and v[1] != n.cls and v[2] == 0 else ('T', n.cls, 0, 0, ('n', v[1], v[3]) if v and v[0] == 'N' and v[2] == 0 else None)
        elif name:
            for i in range(4, 12):
                v = self.norm(st.get(i))
                if v and v[0] == 'T' and ':' in name:
                    self.add('passed', (name, i), (v[1], v[2]))
        if name:
            if name in ('__builtin_new', '__builtin_vec_new') or name.startswith('__nw'):
                k = st.get(4)
                if k and k[0] == 'K':
                    ret = ('N', '%s:0x%x' % (self.img.name, self.at), 0, k[1])
            elif name in ('memset', 'bzero'):
                v, k = self.norm(st.get(4)), st.get(6)
                if v and v[0] == 'T' and k and k[0] == 'K' and not v[3]:
                    self.add('clear', (v[1], v[2]), k[1])
            if not ret:
                t = K.rets.get(name)
                ret = ('T', t, 0, 0, ('r', name)) if t else ('L', ('r', name), 0)
        for r in [r for r in st if isinstance(r, int) and r < 64 and r in abi.CLOBBER or r == 3]:
            st.pop(r, None)
        if ret:
            st[2] = ret

    # ---- one instruction
    def load(self, st, a, w, op, rt, base, off, lo):
        kind, width = LOAD[op]
        b = self.address(st, a, w, base, off, lo)
        if b and b[0] == 'S':
            v = st.get(('s', b[1]))
            return v
        o = b
        b = self.norm(b)
        if not b:
            return None
        if b[0] == 'L':
            self.add('deref', b[1], (b[2], kind))
        self.access(b, kind, width, 'r')
        if op == 33 and b[0] == 'V':
            return ('X', a, 1)
        if op != 35:
            return None
        if b[0] == 'V':
            return ('F', b[1], (b[2] - 4) // 8) if b[2] % 8 == 4 else None
        if b[0] == 'T':
            if K.vtable_at(b[1]) == b[2] and not b[3]:
                return ('V', b[1], 0)
            if b[1][-1] == '*':
                return ('T', b[1][:-1].rstrip(), 0, 0, None)
            org = ('m', K.owner(b[1], b[2]), b[2])
            t = K.member(b[1], b[2])
            if o[0] == 'G' and not t:
                org = ('g', o[1], o[2])
                t = K.globs.get((o[1], o[2]))
                t = t[1] if t else None
            return ('T', t, 0, 0, org) if t else ('L', org, 0)
        if b[0] == 'G':
            org = ('g', b[1], b[2])
            t = K.globs.get((b[1], b[2]))
            return ('T', t[1], 0, 0, org) if t else ('L', org, 0)
        return None

    def address(self, st, a, w, base, off, lo):
        if lo:
            return self.glob(lo) if not (st.get(base) and st[base][0] == 'G' and st[base][3]) else st[base]
        return plus(st.get(base), off)

    def step(self, st, s):
        if s[0] == 'call':
            self.call(st, s[1])
            return
        a, w = s[0], s[1]
        self.at = a
        if not w:
            return
        op, rs, rt, rd, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, w & 63
        imm = (w & 0xFFFF) - ((w & 0x8000) << 1)
        r = self.img.reloc_at.get(a)
        lo = r if r and r[0] == 0 else None
        if op in LOAD:
            v = self.load(st, a, w, op, rt, rs, imm, lo)
            if op in (49, 54):
                if op == 49:
                    st.pop(32 + rt, None)
            elif rt:
                st[rt] = v if v is not None else ('X', a, 1)
            return
        if op in STORE:
            kind, width = STORE[op]
            b = self.address(st, a, w, rs, imm, lo)
            v = st.get(32 + rt) if op == 57 else None if op == 62 else ('K', 0) if rt == 0 else st.get(rt)
            if b and b[0] == 'S':
                st[('s', b[1])] = v
                if v is None:
                    st.pop(('s', b[1]))
                return
            if op == 43 and v and v[0] == 'G' and v[2] == 0 and v[1].startswith('_vt$'):                 # an inline constructor
                m = (b[1], b[3], b[2]) if b and b[0] == 'N' else b[4][1:] + (b[2],) if b and b[0] == 'T' and b[4] and b[4][0] == 'n' else None
                self.tables.setdefault(a, set()).add(m and m + (v[1],))
            o, b = b, self.norm(b)
            if b:
                if b[0] == 'L':
                    self.add('deref', b[1], (b[2], kind))
                self.access(b, 'zero' if rt == 0 and op in (40, 41, 43) else kind, width, 'w')
                if op == 43 and v and v[0] == 'G' and v[2] == 0 and v[1].startswith('_vt$') and b[0] == 'T' and not b[3]:
                    self.add('vptr', b[1], (b[2], v[1]))
                v = self.norm(v)
                if op == 43 and v and v[0] == 'T' and v[2] == 0 and not v[3] and v[4] not in K.weak:
                    if o[0] == 'G':
                        self.add('store', ('g', o[1], o[2]), v[1])
                    if b[0] == 'T':
                        self.add('store', ('m', K.owner(b[1], b[2]), b[2]), v[1])
            return
        d = im.dest(w)
        v = None
        A, B = st.get(rs), st.get(rt)
        if op in (9, 25):                                                # addiu, daddiu
            if lo:
                v = self.glob(lo)
                if A and A[0] == 'G' and A[3]:
                    v = A
            else:
                v = ('K', imm & 0xFFFFFFFF) if rs == 0 else plus(self.norm(A), imm)
        elif op == 13:
            v = ('K', w & 0xFFFF) if rs == 0 else ('K', A[1] | w & 0xFFFF) if A and A[0] == 'K' and not lo else None
        elif op == 15:
            v = ('K', (w & 0xFFFF) << 16) if not r else self.glob(r)
        elif op == 0 and fn in (0x21, 0x2D, 0x25, 0x20, 0x2C):             # addu, daddu, or
            if rt == 0 or rs == 0:
                v = (B if rs == 0 else A) if rs or rt else ('K', 0)
            elif fn != 0x25:
                A, B = self.norm(A), self.norm(B)
                if B and B[0] in 'TG' and not (A and A[0] in 'TG'):
                    A, B = B, A
                if A and A[0] in 'TG':
                    v = plus(A, B[1]) if B and B[0] == 'K' and B[1] < 1 << 31 else index(A, B if B and B[0] == 'X' else ('X', a, 1))
                elif A and B and A[0] == B[0] == 'X' and A[1] == B[1]:
                    v = ('X', A[1], A[2] + B[2])
                elif A and B and 'K' in (A[0], B[0]) and 'X' in (A[0], B[0]):
                    v = A if A[0] == 'X' else B
        elif op == 0 and fn in (0x23, 0x2F):
            if A and B and A[0] == B[0] == 'X' and A[1] == B[1]:
                v = ('X', A[1], A[2] - B[2])
        elif op == 0 and fn in (0, 0x38):                                 # sll, dsll
            n = (w >> 6) & 31
            if B and B[0] == 'K':
                v = ('K', (B[1] << n) & 0xFFFFFFFF)
            else:
                v = ('X', B[1], B[2] << n) if B and B[0] == 'X' else ('X', ('of', rt, a), 1 << n)
        elif op in (0, 28) and fn in (0x18, 0x19):                          # mult with a destination
            k = A if A and A[0] == 'K' else B if B and B[0] == 'K' else None
            if k:
                v = ('X', a, k[1] if k[1] < 1 << 31 else 1)
        elif op == 0 and fn in (0x0A, 0x0B):
            v = join(st.get(rd), A, a)
        elif op == 0 and fn == 9:
            self.jalr = A
            return
        if d:
            st[d] = v if v is not None else ('X', a, 1)

    def run(self):
        g = abi.graph(self.img, self.f)
        s0 = self.f.addr
        seen, todo, visits = {s0: self.start()}, [s0], collections.Counter()
        while todo:
            b = todo.pop(0)
            visits[b] += 1
            if visits[b] > 30:
                continue
            st = dict(seen[b])
            for s in g[b][0]:
                self.step(st, s)
            for n in g[b][1]:
                old = seen.get(n)
                if old is None:
                    new = dict(st)
                else:
                    new = {}
                    for k in old:
                        if k in st:
                            new[k] = join(old[k], st[k], (n, k))
                if new != old:
                    seen[n] = new
                    if n not in todo:
                        todo.append(n)
        self.collect = True
        self.tables.clear()
        for b, st in seen.items():
            st = dict(st)
            for s in g[b][0]:
                self.step(st, s)
            if not g[b][1]:
                v = self.norm(st.get(2))
                if v and v[0] in 'TL' and v[2] == 0:
                    self.add('ret', self.f.name if self.f.named else self.f.ref, v[1] if v[0] == 'T' else '?')
                elif v and v != ('K', 0):
                    self.add('ret', self.f.name if self.f.named else self.f.ref, '?')
        for m in self.tables.values():
            if len(m) == 1 and None not in m:              # in a loop over an array it is another object each time
                site, size, off, name = next(iter(m))
                self.add('made', (site, size), (off, name))
        return self


FACTS = 'access use embed gis size made clear slot table passed vptr store ret calls own deref'.split()


def work(job):
    name, addrs = job
    img, facts = im.load(name), {k: {} for k in FACTS}
    for a in addrs:
        Walk(img, img.func(a), facts).run()
    return facts


def merge(parts):
    out = {k: {} for k in FACTS}
    for p in parts:
        for k, d in p.items():
            o = out[k]
            for key, c in d.items():
                if key in o:
                    o[key].update(c)
                else:
                    o[key] = collections.Counter(c)
    return out


def jobs(funcs, size=60000):
    """[(image, [address])] in pieces of about the same number of bytes."""
    out = []
    for name, fs in funcs.items():
        cur, n = [], 0
        for f in fs:
            cur.append(f.addr)
            n += f.size
            if n > size:
                out.append((n, name, cur))
                cur, n = [], 0
        if cur:
            out.append((n, name, cur))
    return [(name, a) for n, name, a in sorted(out, key=lambda x: -x[0])]


def round_(funcs, known):
    global K
    K = known
    return merge(heavy.run(work, jobs(funcs)))
