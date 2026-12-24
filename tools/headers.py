#!/usr/bin/env python3
"""First version of the headers, from the names in main: include/<unit>.h for every source file.

    tools/dk.sh python3 tools/headers.py UNIT...         write include/<unit>.h where there is none
    tools/dk.sh python3 tools/headers.py --all           ... for every unit that has something to declare
    tools/dk.sh python3 tools/headers.py --print X       show it: X = a unit or a class (also `cManager<cEm>`)
    tools/dk.sh python3 tools/headers.py --owner X...    the header where a type belongs

From the symbol table: member functions, their parameters, `const`, `static`. From the virtual tables: what is
virtual, and the order. From the type_info functions: the base classes. Bodies of inline functions only when
they are empty or return a constant. From the code (tools/abi.py): whether something is returned.
Not known here: what an `int` that is returned really is (a pointer, a bool, ...), data members, variables.

A class belongs to the unit of its first ordinary member function, or of its first inline one; a type
without functions to the unit with the most functions that use it. HOME below has the exceptions.
"""
import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import abi  # noqa: E402
import demangle as D  # noqa: E402
import image as im  # noqa: E402
import split  # noqa: E402

ROOT = im.ROOT
TYPES = [('unsigned char', 'u8'), ('signed char', 's8'), ('unsigned short', 'u16'),
         ('unsigned int', 'u32'), ('unsigned long', 'u64')]
WORDS = {'char', 'short', 'int', 'long', 'float', 'double', 'void', 'bool', 'const', 'volatile', 'unsigned', 'signed',
         'u8', 's8', 'u16', 'u32', 'u64', 'wchar_t', '__complex__'}
# types that many units share get a header of their own
HOME = {'tagVec': 'vec', 'tagVEC': 'vec', 'cUnit': 'unit', 'cCoord': 'coord', '_GXColor': 'gx', '_GXTexObj': 'gx',
        '_GXTlutObj': 'gx', '_GXFogType': 'gx', 'OSFontHeader': 'gx', 'OSModuleHeader': 'gx'}
# by value in a parameter list stands an enumeration, but these are structures
STRUCTS = {'tagVec', '_GXColor'}
# what the virtual functions of cManager<T> return, for its derived classes (include/manager.h)
MANAGER = {'memAlloc': 'void* ', 'memFree': 'void ', 'memClear': 'void ', 'log': 'void ', 'destroy': 'void ', 'construct': 'int '}
LIBRARY = re.compile(r'^(_STL|__\w+_type_info|bad_\w+|exception|type_info|cAllocator)')


def spell(t):
    for a, b in TYPES:
        t = re.sub(r'\b%s\b' % a, b, t)
    return t


def names_in(t):
    """Class names in a type: [(name, True when used by value)]"""
    out = []
    for m in re.finditer(r'[A-Za-z_]\w*(?:::\w+)*', re.sub(r'<[^<>]*>', '', spell(t))):
        if m[0] not in WORDS:
            out.append((m[0], re.fullmatch(r'(const )?%s( const)?' % re.escape(m[0]), spell(t).strip()) is not None))
    return out


class Tables:
    def __init__(self):
        self.m = m = im.load('main')
        self.units = [(u, d['.text']) for u, d in split.units() if '.text' in d]
        self.funcs = {f.addr: f for f in m.funcs}
        self.weak = {s.addr for s in m.symbols if s.kind == 'weak'}
        self.cls = collections.defaultdict(list)        # class -> [(address, Name)]
        self.free = collections.defaultdict(list)       # unit -> [(address, Name)]
        self.static, self.vt, self.tf = collections.defaultdict(list), {}, {}
        self.uses, self.value = collections.defaultdict(collections.Counter), set()
        for s in m.symbols:
            if s.kind not in ('global', 'weak'):
                continue
            n = D.parse(s.name)
            if n is None:
                if m.section(s.addr) == '.text' and self.unit(s.addr) and re.fullmatch(r'[A-Za-z]\w*', s.name):
                    self.free[self.unit(s.addr)].append((s.addr, s.name))
                continue
            if n.kind == 'vtable':
                self.vt[n.cls] = s.addr
            elif n.kind == 'typeinfo_func':
                self.tf[n.cls] = s.addr
            elif n.kind == 'static':
                self.static[n.cls].append((s.addr, n.base))
            elif n.kind in ('func', 'ctor', 'dtor', 'oper') and self.unit(s.addr):
                (self.cls[n.cls] if n.cls else self.free[self.unit(s.addr)]).append((s.addr, n))
                for t in n.args or []:
                    for x, v in names_in(t):
                        self.uses[x][self.unit(s.addr)] += 1
                        if v and x not in STRUCTS:
                            self.value.add(x)
        for v in list(self.cls.values()) + list(self.free.values()):
            v.sort(key=lambda x: x[0])
        self.owner, self.of = {}, collections.defaultdict(list)
        known = [c for c in set(self.cls) | set(self.vt) | set(self.uses) if '<' not in c and '::' not in c and not LIBRARY.match(c)]
        for c in sorted(known):
            fs = self.cls.get(c, [])
            at = [a for a, _ in fs if a not in self.weak] or [a for a, _ in fs]
            if c in HOME:
                u = HOME[c]
            elif [a for a, _ in fs if a not in self.weak] or (at and c not in self.vt):
                u = self.unit(min(at))
            elif c in self.vt:
                u = next(u for u, d in split.units() if '.rodata' in d and d['.rodata'][0] <= self.vt[c] < d['.rodata'][1])
            elif c in self.uses:
                u = max(sorted(self.uses[c]), key=lambda x: self.uses[c][x])
            else:
                continue
            self.owner[c] = u
            self.of[u].append(c)

    def unit(self, a):
        return next((u for u, (x, y) in self.units if x <= a < y and not u.startswith(('crt0', 'lib_', 'lib'))), None) \
            if a < self.units[-1][1][1] else None

    def named(self, c):
        """The classes that the type_info function of c names: all those above it, or the nearest of them."""
        f = self.funcs.get(self.tf.get(c))
        out, hi = set(), {}
        for i in range(f.size // 4 if f else 0):
            w = self.m.word(f.addr + 4 * i)
            op, rs, rt = w >> 26, w >> 21 & 31, w >> 16 & 31
            a = None
            if op == 3:
                a = (w & 0x3FFFFFF) << 2
            elif op == 15:
                hi[rt] = (w & 0xFFFF) << 16
            elif rs in hi and (op == 9 or op >= 32):
                a = hi[rs] + (w & 0xFFFF) - ((w & 0x8000) << 1)
            n = D.parse(self.m.sym_at(a) or '') if a else None
            if n and n.kind in ('typeinfo', 'typeinfo_func') and n.cls != c:
                out.add(n.cls)
        return out

    def above(self, c):
        out = self.named(c)
        for b in list(out):
            out |= self.above(b)
        return out

    def bases(self, c):
        """The direct ones: named, and not above another one that is named."""
        n = self.named(c)
        return sorted(b for b in n if not any(b in self.above(x) for x in n if x != b))

    def table(self, c):
        """[address of the function] of the virtual table, without the type_info entry."""
        a, out = self.vt.get(c), []
        while a:
            a += 8
            w = self.m.word(a + 4)
            if not w or w not in self.funcs:
                break
            out.append(w)
        return out

    def body(self, a):
        f = self.funcs[a]
        w = [self.m.word(a + 4 * i) for i in range(f.size // 4)]
        if len(w) == 2 and w[0] == 0x03E00008:
            if w[1] == 0:
                return ' {}'
            if w[1] == 0x0000102D or w[1] == 0x00001021:
                return ' { return 0; }'
            if w[1] >> 16 == 0x2402:
                return ' { return %d; }' % (w[1] & 0x7FFF)
        return None


def returned(t, c, a, n):
    """An overriding function returns what the function in the topmost class returns."""
    if n.kind == 'func' and c:
        for b in t.bases(c):
            if b.startswith('cManager<') and n.base in MANAGER:
                return MANAGER[n.base]
            for x in t.table(b):
                m = D.parse(t.funcs[x].name)
                if m and m.kind == 'func' and m.base == n.base and params(m) == params(n):
                    return returned(t, m.cls, x, m)
    body = t.body(a) if a in t.weak else None
    if body and 'return' in body:
        return 'int '
    return {'int': 'int ', 'float': 'float '}.get(abi.settled(t.m, t.funcs[a])[0], 'void ')


def params(n):
    return '(' + (', '.join(spell(x) for x in n.args or []) or '') + ')'


def declaration(t, c, a, n, virtual):
    short = c.split('::')[-1].split('<')[0]
    body = t.body(a) if a in t.weak else None
    ret = returned(t, c, a, n) if n.kind == 'func' else 'void '
    base = n.base
    if n.kind == 'ctor':
        ret, base = '', short
    elif n.kind == 'dtor':
        ret, base = '', '~' + short
    elif base in ('operator new', 'operator new []', 'operator new[]'):
        ret = 'void* '
    args = re.sub(r'\b%s::(?=\w)' % re.escape(c), '', params(n)) if c else params(n)
    s = '%s%s%s%s%s' % ('static ' if n.static and not base.startswith('operator') else '', 'virtual ' if virtual else '', ret, base, args)
    s += (' const' if n.const else '') + (body if body else ';')
    if a in t.weak and not body:
        s += '    // inline'
    return s


def class_text(t, c, pad=''):
    short = c.split('::')[-1]
    bases = t.bases(c)
    table = t.table(c)
    over = {}
    for b in bases:
        for a in t.table(b):
            n = D.parse(t.funcs[a].name)
            if n:
                over['~' if n.kind == 'dtor' else n.base + params(n)] = a
    mine, seen = dict(t.cls.get(c, [])), set()
    key = lambda n: '~' if n.kind == 'dtor' else n.base + params(n)     # noqa: E731
    virt = [(a, mine[a]) for a in table if a in mine]
    rows = []
    nested = sorted({x for a, n in t.cls.get(c, []) for y in n.args or [] for x, _ in names_in(y) if x.startswith(c + '::')} |
                    {x for x in list(t.cls) + list(t.uses) if x.startswith(c + '::') and '<' not in x})
    for x in nested:
        if x in t.value and x not in t.cls:
            rows.append('enum %s { %s_0 };' % (x.split('::')[-1], x.split('::')[-1]))
        elif x in t.cls:
            rows += class_text(t, x).split('\n')[:-1]
        else:
            rows.append('struct %s;' % x.split('::')[-1])
    if rows and rows[-1]:
        rows.append('')
    first = [(a, n) for a, n in mine.items() if n.kind == 'ctor' and a not in t.weak]
    rows += [declaration(t, c, a, n, False) for a, n in first]
    for a, n in virt:
        seen.add(a)
        if n.kind == 'dtor' and a in t.weak and bases:      # made by the compiler, unless its body shows more
            continue
        rows.append(declaration(t, c, a, n, True))
    rest = [declaration(t, c, a, n, key(n) in over) for a, n in mine.items()
            if a not in seen and n.kind != 'ctor' and not (n.kind == 'dtor' and a in t.weak and bases)]
    rows += ([''] if rest and rows and rows[-1] else []) + rest
    if t.static.get(c):
        rows += [''] + ['// static variable: ' + n for _, n in sorted(t.static[c])]
    fields = ['public:'] + ['    ' + r if r else '' for r in rows]
    out = 'class %s%s {\n%s\n};\n' % (short, ' : ' + ', '.join('public ' + b for b in bases) if bases else '', '\n'.join(fields))
    return '\n'.join(pad + x if x else x for x in out.split('\n'))


def header(t, unit):
    """The text of include/<unit>.h, or None when there is nothing to declare."""
    classes = list(t.of.get(unit, []))
    free = [(a, n) for a, n in t.free.get(unit, []) if a not in t.weak]
    if not classes and not free:
        return None
    done, order = set(), []

    def place(c):                                           # a base class comes first
        if c in done:
            return
        done.add(c)
        inside = [x.split('::')[0] for _, n in t.cls.get(c, []) for y in n.args or [] for x, _ in names_in(y) if '::' in x]
        for b in t.bases(c) + inside:                       # a nested type needs its class before it, too
            if b in classes:
                place(b)
        order.append(c)
    enums = [c for c in classes if c in t.value and c not in t.cls and c not in t.vt]
    plain = [c for c in classes if c not in t.cls and c not in t.vt and c not in enums]
    real = sorted([c for c in classes if c in t.cls or c in t.vt], key=lambda c: min([a for a, _ in t.cls.get(c, [])] or [0]))
    for c in real:
        place(c)
    include, ahead = {'types'}, set()

    def need(c, whole=False):
        whole = whole or '::' in c
        c = c.split('::')[0]
        if '<' in c:
            include.add('manager')
        elif c in t.owner:
            if t.owner[c] == unit and (c in enums):
                return
            if t.owner[c] != unit and (whole or (c in t.value and c not in t.cls and c not in t.vt)):
                include.add(t.owner[c])
            elif t.owner[c] != unit or c in classes:
                ahead.add(c)
    for c in order:
        for b in t.bases(c):
            need(b, True)
        for _, n in t.cls.get(c, []) + [y for x in t.cls if x.startswith(c + '::') for y in t.cls[x]]:
            for y in n.args or []:
                for x, _ in names_in(y):
                    if x.split('::')[0] != c:
                        need(x)
    for _, n in free:
        for y in (n.args or []) if not isinstance(n, str) else []:
            for x, _ in names_in(y):
                need(x)
    guard = re.sub(r'\W', '_', unit).upper() + '_H'
    w = ['#ifndef ' + guard, '#define ' + guard, ''] + ['#include "%s.h"' % x for x in sorted(include, key=lambda x: (x != 'types', x))] + ['']
    ahead -= set(plain)
    if ahead:
        w += ['%s %s;' % ('class' if x in t.cls or x in t.vt else 'struct', x) for x in sorted(ahead)] + ['']
    for c in enums:
        w += ['enum %s { %s_0 };' % (c, c), '']
    for c in plain:
        w += ['struct %s {' % c, '};', '']
    for c in order:
        w += [class_text(t, c)]
    c_names = [n for _, n in free if isinstance(n, str)]
    if free:
        w += [declaration(t, '', a, n, False) for a, n in free if not isinstance(n, str)]
        if c_names:
            w += ['', 'extern "C" {'] + ['void %s();' % n for n in c_names] + ['}']
        w += ['']
    return '\n'.join(w + ['#endif', ''])


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    t = Tables()
    if a[0] == '--owner':
        for c in a[1:]:
            print('%s: include/%s.h' % (c, t.owner.get(c, '? (in no name of main)')))
        return 0
    if a[0] == '--print':
        for x in a[1:]:
            print(class_text(t, x) if x in t.cls or x in t.vt else header(t, x) or 'nothing to declare')
        return 0
    made = 0
    for u in (sorted(set(t.of) | set(t.free)) if a[0] == '--all' else a):
        p, h = os.path.join(ROOT, 'include', u + '.h'), header(t, u)
        if h and not os.path.exists(p):
            with open(p, 'w', encoding='utf-8', newline='\n') as f:
                f.write(h)
            made += 1
    print('headers: %d written' % made)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
