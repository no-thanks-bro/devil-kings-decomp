#!/usr/bin/env python3
"""First version of the headers: include/<unit>.h for the source files of main and of the modules.

    tools/dk.sh python3 tools/headers.py UNIT...         write include/<unit>.h where there is none
    tools/dk.sh python3 tools/headers.py --all           ... for every unit that has something to declare
    tools/dk.sh python3 tools/headers.py --merge X...    a header that is begun by hand: what is missing in it is added, its names and comments stay
    tools/dk.sh python3 tools/headers.py --print X       show it: X = a unit or a class
    tools/dk.sh python3 tools/headers.py --owner X...    the header where a type or a variable belongs
    tools/dk.sh python3 tools/headers.py --forms         after check_headers.py: for the inline functions that did not match, the
                                                         next possible order of the statements; at the end none ("not written yet")
    --out DIR ...                                        in front of the others: write to DIR instead of include/

An existing header is only changed by --merge. It keeps the names of members and parameters, types, comments and bodies of
functions, enums and all that is no class; it brings the members and functions that are not there yet, the order of the
functions, sizes and base classes. tools/check_headers.py compares the result with the game.

Where it comes from: the methods from the mangled names; which are virtual, and their order, from the virtual
tables; the order of the inline ones from their places behind the libraries (in a class with virtual functions the compiler writes all
of them, in the order of the class); their bodies from the code (tools/inlines.py); base classes, sizes and data
members from tools/classes.py; the name of a member from its getter or setter, else field_0x..; what is returned
from the code (tools/abi.py).
A comment `?` marks what is not certain: the type of a member that is seen in one place only, a return type.

A class belongs to the unit of its first ordinary member function, or of its inline ones; a type without functions to the
unit with the most functions that name it. HOME below has the exceptions.
"""
import collections
import csv
import json
import multiprocessing
import os
import pickle
import re
import sys
import textwrap

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import abi  # noqa: E402
import classes as C  # noqa: E402
import demangle as D  # noqa: E402
import headertext as T  # noqa: E402
import image as im  # noqa: E402
import inlines as I  # noqa: E402

ROOT = im.ROOT
INCLUDE = os.path.join(ROOT, 'include')
SCALARS = {'unsigned char': 'u8', 'signed char': 's8', 'unsigned short': 'u16', 'short': 's16', 'unsigned int': 'u32', 'int': 'int',
           'unsigned long': 'u64', 'long': 's64', 'float': 'f32', 'double': 'f64'}
WIDTH = {'u8': 1, 's8': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'int': 4, 'f32': 4, 'u64': 8, 's64': 8, 'VEC': 16, 'MTX': 64, 'bool': 4, 'char': 1}
WORDS = set(SCALARS) | set(WIDTH) | {'char', 'void', 'const', 'volatile', 'unsigned', 'signed', 'long', 'short', 'double', 'f64', 'wchar_t'}
KINDS = {'u8': ('u8', 1), 's8': ('s8', 1), 'u16': ('u16', 2), 's16': ('s16', 2), 'f32': ('float', 4), 'u64': ('64', 8), 's64': ('64', 8)}
# types that belong elsewhere than the rule says
HOME = {'Action3': 'sub_mori', 'Hermite3Data': 'sub_mori', 'PolyData': 'cCockpitParts', 'G_MATS': 'cOriginParts', 'QWORD': 'libgs', 'PointColor': 'CockpitParts_Map'}
FORMS_FILE = os.path.join(ROOT, 'build', 'forms.json')
TEMPLATES = {'cListCtrl': 'cListCtrl', 'cBlock': 'cBlock', 'cRingBuffer': 'sub_mori'}     # the headers of the game's own templates
LIBRARY = re.compile(r'^(_STL|__\w+_type_info|bad_\w+|exception|type_info|\(anon)')


def spell(t):
    """A type of a mangled name as it is written here."""
    t = re.sub(r'_STL::vector<(.*?), _STL::allocator<.*?> >', r'vector<\1>', t)
    t = re.sub(r'^float \(\(\*\)\[4\]\)\[4\]$', 'MTX *', t)
    t = re.sub(r'^float \(\(&\)\[4\]\)\[4\]$', 'MTX &', t)
    t = re.sub(r'^(const )?float \(&\)\[4\]$', r'\1VEC &', t)
    t = re.sub(r'^float \(\*\)\[4\]$', 'MTX', t)
    for a, b in SCALARS.items():
        if ' ' in a or a in ('float', 'double'):
            t = re.sub(r'\b%s\b' % a, b, t)
    t = re.sub(r'\bshort\b', 's16', re.sub(r'\blong\b(?! long)', 's64', t))
    return re.sub(r'(\w|>)([*&]+)', r'\1 \2', t).replace('* *', '**')


def names_in(t):
    """Class names in a type: [(name, True when used by value)]"""
    out, t = [], spell(t)
    for m in re.finditer(r'[A-Za-z_]\w*(?:::\w+)*', t):
        if m[0] not in WORDS and m[0] != 'vector':
            out.append((m[0], re.fullmatch(r'(const )?%s( const)?' % re.escape(m[0]), t.strip()) is not None))
    return out


def lower(n):
    """GetClutNo -> clutNo, get_KONum -> KONum"""
    n = n.lstrip('_')
    return n if len(n) > 1 and n[1].isupper() or not n else n[0].lower() + n[1:]


def inline_key():
    with open(I.__file__, 'rb') as f:
        return hash(f.read().hex()) if False else len(f.read())


class Tables:
    def __init__(self):
        self.d = C.data()
        self.c = self.d['classes']
        self.unit_of, self.rows = {}, collections.defaultdict(list)
        with open(os.path.join(ROOT, 'config', 'functions.csv'), newline='') as f:
            for r in csv.DictReader(f):
                if r['kind'] == 'game' and r['unit']:
                    self.unit_of[r['image'], int(r['addr'], 16)] = r['unit']
                    self.rows[r['unit']].append(r)
        self.weak = {(s.addr) for s in im.load('main').symbols if s.kind == 'weak'}
        self.uses, self.value = collections.defaultdict(collections.Counter), set()
        self.owner, self.of = {}, collections.defaultdict(list)
        seen = set()
        for u, rs in self.rows.items():
            for r in rs:
                n = D.parse(r['name'])
                if not n or r['name'] in seen:
                    continue
                seen.add(r['name'])
                for t in n.args or []:
                    for x, v in names_in(t):
                        self.uses[x][u] += 1
                        if v and x not in self.c:
                            self.value.add(x)
        for c in set(self.c) | set(self.uses):
            if '<' in c or '::' in c or LIBRARY.match(c):
                continue
            fs = self.c[c]['methods'] if c in self.c else []
            at = sorted((f[5], f[0] != 'main', f[1], f[0]) for f in fs if f[4] != 'static' and (f[0], f[1]) in self.unit_of)
            if c in HOME:
                u = HOME[c]
            elif at:
                u = self.unit_of[at[0][3], at[0][2]]
            elif self.uses[c]:
                u = max(sorted(self.uses[c]), key=lambda x: self.uses[c][x])
            else:
                u = self.by_table(c)
            if u:
                self.owner[c] = u
                self.of[u].append(c)
        units = set(self.rows) | {r[0] for r in csv.reader(open(os.path.join(ROOT, 'config', 'units.csv'), newline=''))} | set(im.names())
        for c in sorted(set(self.c) - set(self.owner)):
            if '<' in c or '::' in c or LIBRARY.match(c):
                continue
            m = re.match(r'c(?:Ev|R)(0\w\w)_', c)          # an event of a room without a function of its own
            u = c if c in units else 'r' + m[1].lower() if m else None
            if u:
                self.owner[c] = u
                self.of[u].append(c)
        self.read_written()
        self.fields_of, self.done = {}, {}
        self.vars = self.variables()
        self.named = self.member_names()

    def read_written(self):
        """What the headers in include/ have already: types and variables belong there."""
        self.written, self.hand, self.alias, self.declared = {}, {}, {}, set()
        for h in sorted(os.listdir(INCLUDE)):
            if not h.endswith('.h') or h == 'include_asm.h':
                continue
            with open(os.path.join(INCLUDE, h), encoding='utf-8') as f:
                x = self.written[h[:-2]] = T.Header(f.read())
            for c, k in x.classes.items():
                self.hand[c] = k
                was = self.owner.get(c)
                if was and was != h[:-2]:
                    self.of[was].remove(c)
                    if h[:-2] not in self.rows and was + '.h' not in os.listdir(INCLUDE):
                        self.alias[was] = h[:-2]
                if was != h[:-2]:
                    self.of[h[:-2]].append(c)
                self.owner[c] = h[:-2]
            for kind, n, _ in x.pieces:
                self.declared.update((h[:-2], w) for w in n.split() if w not in ('operator', 'new', 'new[]'))
                if kind in ('type', 'extern') and n:
                    if n in self.owner and self.owner[n] != h[:-2] and n in self.of[self.owner[n]]:
                        self.of[self.owner[n]].remove(n)
                    self.owner[n] = h[:-2]
        for u, h in self.alias.items():
            self.rows[h] += self.rows.pop(u, [])
            for c in self.of.pop(u, []):
                self.of[h].append(c)
            for c in self.owner:
                if self.owner[c] == u:
                    self.owner[c] = h

    def elsewhere(self, n, h):
        """A name that another header declares already."""
        return any(x == n and k != h for k, x in self.declared)

    def hand_func(self, c, f):
        """The declaration that was written by hand for a member function."""
        k = self.hand.get(c)
        if not k:
            return None
        base = f[11].replace(' []', '[]')
        l = [x for x in k.funcs if x.base == (base if f[4] not in ('ctor', 'dtor') else ('~' if f[4] == 'dtor' else '') + c.split('::')[-1]) and
             len(x.params) == len(f[10])]
        types = [T.norm(spell(x).replace(c + '::', '')) for x in f[10]]
        return next((x for x in l if [y[0].replace(c + '::', '') for y in x.params] == types and x.const == f[12]),
                    l[0] if len(l) == 1 and sum(g[11] == f[11] for g in self.c[c]['methods']) == 1 else None)

    def hand_fields(self, c, out):
        """The members that were written by hand, in front of the generated ones."""
        k = self.hand.get(c)
        ms = sorted((m for m in k.members if not m.pad), key=lambda m: m.off) if k else []
        end = self.size(c) or 1 << 30
        for i, m in enumerate(ms):
            z = width(self, spell(m.type)) if m.type else 4
            dims = re.findall(r'\[(\w+)\]', m.dims)
            if m.type and spell(m.type).rstrip('*& ') not in set(WIDTH) | set(self.c) | {'void', 'char', 'const char', 'const void'} and not m.type.endswith('*'):
                z = 0                                      # an enum or a type of the library: up to the next member
            n = 1
            for d in dims:
                n = n * int(d, 0) if n and re.match(r'\d', d) else 0
            nxt = min([x.off for x in ms[i + 1:]] + [o for o, *_ in out if o > m.off] + [end])
            z = z * n or (nxt - m.off)
            plain = m.type and len(dims) <= 1 and n
            ty = spell(m.type) if plain else '@' + (m.decl or m.type + (' ' if m.type[-1] not in '*&' else '') + m.name + m.dims).rstrip(';')
            new = []
            for f in out:
                o, name, t, count, note, pad = f
                e = o + width(self, t) * (count or 1) if t[0] != '@' else o + 1
                if e <= m.off or o >= m.off + z:
                    new.append(f)
                    continue
                if o < m.off:
                    new.append((o, 'field_0x%02x' % o, 'u8', m.off - o, '', True))
                if e > m.off + z:
                    new.append((m.off + z, 'field_0x%02x' % (m.off + z), 'u8', e - m.off - z, '', True))
            note = (': ' if m.note and not m.note.startswith('GUESS') else ' ' if m.note else '') + m.note
            new.append((m.off, m.name, ty, int(dims[0], 0) if plain and dims else 0, note, False))
            out = sorted(new, key=lambda f: f[0])
        return out

    def by_table(self, c):
        """The unit of a class that has nothing but a type name."""
        import classes
        for nm in ('main',) + tuple(im.names()[1:]):
            f = im.load(nm)._fn.get('__tf%d%s' % (len(c), c))
            if f and (nm, f.addr) in self.unit_of:
                return self.unit_of[nm, f.addr]
        return None

    def bases(self, c):
        return self.c[c]['bases'] if c in self.c else []

    def chain(self, c):
        return C.chain(c, self.d)

    def size(self, c):
        s = self.c[c]['size'] if c in self.c else None
        return s[0] if s else 0

    # ---- the names of members ----
    def member_names(self):
        """{class: {offset: (name, type of the parameter or None)}} from getters and setters."""
        kept = os.path.join(ROOT, 'build', 'headers.pkl')
        now = (C.key(), inline_key())
        try:
            with open(kept, 'rb') as f:
                k, out, self.setters = pickle.load(f)
            if k == now:
                return out
        except (OSError, ValueError, EOFError, pickle.PickleError):
            pass
        votes = collections.defaultdict(lambda: collections.defaultdict(collections.Counter))
        types = collections.defaultdict(dict)
        for c, v in self.c.items():
            for f in v['methods']:
                n = D.parse(f[2])
                if f[4] != 'func' or not f[6] or f[6] > 32:
                    continue
                g = im.load(f[0])
                r = I.read(g, g.func(f[1]), n, f[9])
                if not r:
                    continue
                m = re.match(r'(?:get|Get|GET|is|Is)_?(\w+)$', n.base)
                own = lambda a: a[0] == '+' and a[1] == ('p', 0) and a[2] or (0 if a == ('p', 0) else None)     # noqa: E731
                e = r['f0'] if r['f0'] and r['f0'][0] == 'l' else r['v0']
                if m and not r['stores'] and not f[10] and e and not n.base.lower().startswith(('getp', 'get_p')) | False:
                    a = own(e[3]) if e[0] == 'l' else own(e) if e[0] == '+' else None
                    if a:
                        votes[self.home(c, a)][a][lower(m[1])] += 2
                m = re.match(r'(?:set|Set|SET)_?(\w+)$', n.base)
                if m and len(r['stores']) == 1 and r['stores'][0][3] == ('p', 1) and len(f[10]) == 1:
                    a = own(r['stores'][0][0])
                    if a:
                        votes[self.home(c, a)][a][lower(m[1])] += 1
                        t = spell(f[10][0])
                        if WIDTH.get(t, 4) == r['stores'][0][1] or t[-1] == '*' and r['stores'][0][1] == 4:
                            types[self.home(c, a)][a] = t
        out = {}
        for c, v in votes.items():
            taken = {f[11] for k in self.c if c in self.chain(k) or k in self.chain(c) for f in self.c[k]['methods']}
            used, o = set(), {}
            for a, k in sorted(v.items()):
                for n in sorted(k, key=lambda x: (-k[x], x)):
                    if n not in taken and n not in used and n not in WORDS and re.match(r'[A-Za-z_]', n):
                        used.add(n)
                        o[a] = n
                        break
            out[c] = o
        self.setters = dict(types)
        with open(kept, 'wb') as f:
            pickle.dump((now, out, self.setters), f)
        return out

    def home(self, c, off):
        """The class in the chain of c that has the member at off."""
        for b in reversed(self.chain(c)):
            if off < self.size(b):
                return b
        return c

    # ---- data members ----
    def fields(self, c):
        """[(offset, name, type, count, bytes of one, note)]"""
        if c in self.fields_of:
            return self.fields_of[c]
        self.fields_of[c] = []
        names = self.named.get(c, {}) if hasattr(self, 'named') else {}
        _, used, _ = C.fields(c, self.d, nested=True)
        out = []
        for off, n, t, count, note in used:
            t = {'s32': 'int', 'float': 'f32', 'Vec': 'VEC', 'Mtx': 'MTX', 'Mtx*': 'MTX *', 'long': 'u64', 'float*': 'f32 *'}.get(t, t)
            t = spell(t)
            if t.endswith('*') and '::' in t and not self.nested_ok(c, t):
                t = 'void *'
            st = self.setters.get(c, {}).get(off) if hasattr(self, 'setters') else None
            if st and not count and (note or t in ('int', 'void *')) and (WIDTH.get(st) == WIDTH.get(t, 4)) and st != 'bool':
                t = st
            if not t.endswith(('*', ']')) and t not in WIDTH and '<' not in t and '(' not in t and not self.size(t):
                t, note = 'int', ' ?'                      # a type of which nothing is known
            need = 16 if t in ('VEC', 'MTX') else 8 if t in ('u64', 's64') else 4 if t.endswith('*') or t in ('int', 'u32', 'f32') else 1
            m = re.fullmatch(r'(\w+) \*', t)
            if m and m[1] != c and m[1] in self.c and c in self.chain(m[1]):
                t = c + ' *'                               # this class does not know those that derive from it
            if t == 'u64' and note:                        # copied as raw bytes
                t, count = 'int', 2 * (count or 1)
            if need == 1 and self.aligned(t) > 1:
                need = self.aligned(t)
            if off % need:                                 # copied as raw bytes
                t, count, note = 'u8', width(self, t) * (count or 1), ' ?'
            pad = n.endswith(' pad')
            n = names.get(off) if off in names and not pad else re.sub('0x([0-9a-f]+)', lambda m: '0x%s' % m[1], n.replace(' pad', ''))
            out.append((off, n, t, count, note, pad))
        end, flat_ = -1, []
        for f in out:                                      # what lies inside of the member before it
            if f[0] >= end:
                flat_.append(f)
                end = f[0] + (16 if f[2].startswith('vector<') else 0)
        out = self.hand_fields(c, flat_)
        self.fields_of[c] = out
        return out

    def aligned(self, t):
        """How a type that is a member by value must be aligned, as far as its size shows it."""
        if t.endswith('*') or t not in self.c or t == 'int':
            return 1
        ts = [f[2] for b in self.chain(t) for f in self.fields(b)]
        return 16 if 'VEC' in ts or 'MTX' in ts else 8 if 'u64' in ts or 's64' in ts else max([self.aligned(x) for x in ts if x != t] + [4])

    def nested_ok(self, c, t):
        o = t.split('::')[0].replace('const ', '')
        return o == c.split('::')[0]

    # ---- variables ----
    def variables(self):
        """{unit: [(address, name, bytes to the next one)]} of main, and the owner of each."""
        out = collections.defaultdict(list)
        import split
        m = im.load('main')
        lib = {'lib', 'crt0'}
        at = collections.defaultdict(list)
        for u, d in split.units():
            for s, r in d.items():
                at[s].append((r[0], r[1], u))
        ss = sorted({s.addr: s for s in m.symbols if s.kind in ('global', 'weak') and m.section(s.addr) not in (None, '.text')}.values(), key=lambda s: s.addr)
        for i, s in enumerate(ss):
            n = D.parse(s.name)
            if n and n.kind in ('vtable', 'typeinfo', 'typeinfo_func', 'static') or not re.fullmatch(r'[A-Za-z_]\w*', s.name) or s.name.startswith(('_vt', '__ti')):
                continue
            u = next((u for a, e, u in at[m.section(s.addr)] if a <= s.addr < e), None)
            if not u or u in lib or u.startswith('lib_'):
                continue
            nxt = ss[i + 1].addr if i + 1 < len(ss) else s.addr
            u = self.alias.get(u, u)
            if self.owner.get(s.name, u) == u:
                out[u].append((s.addr, s.name, nxt - s.addr))
            self.owner.setdefault(s.name, u)
        return out


# ---- text ----
def width(t, x):
    if x.endswith('*'):
        return 4
    if x.startswith('vector<'):
        return 16
    return WIDTH.get(x) or t.size(x) or 4


LOOKED = {}                                                # {class: the classes whose members its inline functions use}


class Place:
    """Turns an address into the text of a member: for the bodies of inline functions."""

    def __init__(self, t, c, types, names):
        self.t, self.c, self.types, self.names, self.used = t, c, types, names, set()

    def __call__(self, a, w, kind):
        t = self.t
        if a[0] == 'g':
            if a[1][0] == '@' or not re.fullmatch(r'\w+', a[1]):
                raise I.No()
            self.used.add(a[1])
            v = [x for x in VARS(t).get(a[1], [])]
            if a[2] == 0 and v and (not w or WIDTH.get(v[0]) == w or v[0].endswith('*')):
                return ('&' if not w else '') + a[1], v[0]
            raise I.No()
        base, off = (a[1], a[2]) if a[0] == '+' else (a, 0)
        if base == ('p', 0) and self.types[0] is not None:
            pre, cls = '', self.c
        elif base[0] == 'p':
            ty = self.types[base[1]]
            m = re.fullmatch(r'(const )?([\w:]+) [*&]', ty or '')
            if not m or m[2] not in t.c:
                if m and m[2] in WIDTH and WIDTH[m[2]] == w and off % w == 0 and ty.endswith('*'):
                    i = off // w
                    return ('%s[%d]' % (self.names[base[1]], i) if i else '*' + self.names[base[1]]), m[2]
                raise I.No()
            pre, cls = self.names[base[1]] + ('->' if ty.endswith('*') else '.'), m[2]
            LOOKED.setdefault(self.c, set()).add(cls)
        elif base[0] == 'l' and base[1] == 'int':
            s, ty = self(base[3], base[2], base[1])
            m = re.fullmatch(r'([\w:]+) \*', ty or '')
            if not m:
                raise I.No()
            if m[1] in WIDTH and WIDTH[m[1]] == w and off % w == 0:
                return ('%s[%d]' % (s, off // w) if off else '*' + s), m[1]
            if m[1] not in t.c:
                raise I.No()
            pre, cls = s + '->', m[1]
            LOOKED.setdefault(self.c, set()).add(cls)
        else:
            raise I.No()
        s, ty = self.member(cls, off, w, kind)
        if not w:
            return ('' if ty in ('VEC', 'MTX') or ty.endswith(']') else '&') + pre + s, ty
        return pre + s, ty

    def member(self, c, off, w, kind):
        t = self.t
        for b in t.chain(c):
            for o, n, ty, count, note, pad in t.fields(b):
                if pad or not o <= off:
                    continue
                one = width(t, ty)
                k = count or 1
                if off >= o + one * k:
                    continue
                i, r = divmod(off - o, one)
                s = n + ('[%d]' % i if count else '')
                if not w and r == 0:
                    if count and i == 0:
                        return n, ty + ' [%d]' % count
                    return s, ty
                if ty == 'VEC' and w == 4 and kind == 'float' and r % 4 == 0:
                    return '%s[%d]' % (s, r // 4), 'f32'
                if ty == 'MTX' and w == 4 and kind == 'float' and r % 4 == 0:
                    return '%s[%d][%d]' % (s, r // 16, r % 16 // 4), 'f32'
                if ty in t.c and not ty.endswith('*') and one > 4:
                    x, y = self.member(ty, r, w, kind)
                    return s + '.' + x, y
                if r == 0 and one == w and ((ty == 'f32') == (kind == 'float')):
                    if ty in ('u8', 'u16', 's8', 's16') and kind in ('u8', 's8', 'u16', 's16') and kind != ty:
                        raise I.No()
                    return s, ty
                raise I.No()
        raise I.No()


def VARS(t, _memo={}):
    """{variable: [type, note]} for the variables whose type is known from the code."""
    if not _memo:
        globs = t.d.get('globs') or {}
        for u, vs in t.vars.items():
            for a, n, size in vs:
                _memo[n] = guess_variable(t, a, n, size, globs)
    return _memo


def guess_variable(t, a, n, size, globs):
    g = globs.get(n)
    if g and g[0] == 'is' and not any(x[0] == '__pure_virtual' for x in (t.c.get(g[1]) or {'slots': ()})['slots']):
        c = 'MTX' if g[1] == 'float[4]' else spell(g[1])
        z = width(t, c)
        return [c, '', size // z if c in t.c and 2 * z <= size and t.c[c]['size'][2] == '!' else 0]
    g = globs.get((n, 0))
    if g and g[0] == 'ptr' and '::' not in g[1]:
        return [spell(g[1] + '*') if ' ' in spell(g[1] + '*') else g[1] + ' *', '', size // 4 if size >= 16 else 0]
    k = accesses(t).get(a)
    if k:
        (kind, w), _ = k.most_common(1)[0]
        ty = {'s8': 's8', 'u8': 'u8', '8': 'u8', 's16': 's16', 'u16': 'u16', '16': 'u16', 'float': 'f32', 'int': 'int', '64': 'u64', '128': 'VEC', 'vec': 'VEC'}.get(kind)
        if ty and size < 2 * max(w, 8) and size // w >= 1:
            return [ty, '?' if kind in ('int', '8', '16') else '', 0]
        if ty:
            return [ty, '?', size // w]
    return ['u8', '?', size]


def accesses(t, _memo={}):
    """{address: Counter of (kind, width)} of the loads and stores of main with a fixed address."""
    if not _memo:
        import classflow as cf
        m = im.load('main')
        for a, (ty, x, _) in m.reloc_at.items():
            if ty == 0 and isinstance(x, int):
                op = m.word(a) >> 26
                k = cf.LOAD.get(op) or cf.STORE.get(op)
                if k:
                    _memo.setdefault(x, collections.Counter())[k] += 1
    return _memo


def returned(t, c, f):
    """What a method returns, as text, and whether that is a guess."""
    nm, a, name, text, kind, weak, sz, ret, ptr, static, args, base = f[:12]
    if kind in ('ctor', 'dtor'):
        return '', False
    h = t.hand_func(c, f)
    if h and h.ret:
        return ('VEC *' if h.ret == 'MTX_ROWS' else h.ret + ('' if h.ret.endswith(('*', '&')) else ' ')), False
    if base in ('operator new', 'operator new[]', 'operator new []'):
        return 'void *', False
    at = next((i for i, x in enumerate(t.c[c]['slots']) if x[0] == name), None)
    if at is not None:
        b = next(b for b in reversed(t.chain(c)) if at < len(t.c[b]['slots']))
        if t.c[b]['slots'][at][0] == '__pure_virtual':
            return returned_plain(t, c, at), False
    for b in t.chain(c)[1:]:                               # an overriding function returns what the first one does
        for g in t.c[b]['methods']:
            if g[11] == base and g[10] == args and g[4] == 'func' and g[2] in {s[0] for s in t.c[b]['slots']}:
                return returned(t, b, g)
    if ptr and ret != 'void':
        return ('VEC *' if ptr == 'float[4]' else spell(ptr + '*')) if '::' not in ptr or t.nested_ok(c, ptr) else 'void *', False
    return {'int': ('int ', False), 'float': ('f32 ', False), 'void': ('void ', False)}.get(ret, ('void ', True))


NAMES = [(r'cObj \*', 'obj'), (r'(cEnemy|cEmBase|cEnemyHuman) [*&]', 'em'), (r'cPl \*', 'pl'), (r'VEC &', 'pos'), (r'MTX( [*&])?', 'mtx'), (r'const char \*', 'name')]


def parameter_names(args, base, taken=()):
    out = []
    for i, x in enumerate(args):
        t = spell(x)
        n = next((n for p, n in NAMES if re.fullmatch(p, t)), None)
        m = re.match(r'(?:set|Set|SET)_?(\w+)$', base)
        if m and len(args) == 1 and re.match('[A-Za-z]', m[1]):
            n = lower(m[1])
        if not n or n in out or n in WORDS or n in taken:
            n = 'abcdefghijklmnopqrstuvw'[i]
        out.append(n)
    return out


def declare(t, n):
    """A parameter: type and name together."""
    return t + n if t[-1] in '*&' else t.replace('(*)', '(*%s)' % n) if '(*)' in t else t.replace('(&)', '(&%s)' % n) if '(&)' in t else t + ' ' + n


FORMS = json.load(open(FORMS_FILE)) if os.path.exists(FORMS_FILE) else {}
                                                # {mangled name: number of the form to write}, from tools/check_headers.py


def body(t, c, f):
    """The text of an inline function: ('type ', [lines], parameter names) or None. Several forms: FORMS chooses."""
    import itertools
    img = im.load(f[0])
    n = D.parse(f[2])
    fn = img.func(f[1])
    if fn is None or f[4] == 'dtor':
        return None
    r = I.read(img, fn, n, f[9])
    if r is None:
        return None
    static = f[9]
    fnames = {x[1] for b in t.chain(c) for x in t.fields(b)}
    h = t.hand_func(c, f)
    pn = [x[1] for x in h.params] if h and all(x[1] for x in h.params) else parameter_names(f[10], f[11], fnames)
    types = [spell(x) for x in f[10]]
    if not static:
        pn, types = ['this'] + pn, [c + ' *'] + types
    else:
        types = types or [None]
    p = Place(t, c, types if not static else types, pn)
    w = I.Writer(pn, p)
    if static:
        p.types = [None] + types if False else types
    w.types = types
    try:
        ret, guess = returned(t, c, f)
        lines = [w.store(s) for s in r['stores']]
        forms = [lines]
        if len(lines) > 1:
            forms += [[w.store(s) for s in q] for q in (sorted(r['stores'], key=str_key),)]
            if len(lines) <= 4:
                forms += [list(q) for q in itertools.permutations(lines)]
        e = r['f0'] if ret == 'f32 ' else r['v0']
        fixed = next((x[1] == 'over' for x in t.c[c]['slots'] if x[0] == f[2]), False)
        ret0 = ret
        if e == ('p', 0) and not static:                   # the first member, seldom the object itself
            e = ('+', e, 0)
        out = []
        val = None
        if ret not in ('void ', '') and e:
            val = w.text(e, True)
            if e[0] == 'l':
                ty = p(e[3], e[2], e[1])[1]
                if ret in ('int ', 'void *') and ty and ty != 'int':
                    ret = ty + ('' if ty.endswith('*') else ' ')
            elif e[0] in ('+', 'g'):
                where, ty = p(e, 0, 'address')
                if '.' in where:                           # deep inside a member: its type is not known well enough
                    return None
                if ret in ('int ', 'void *', 'void '):
                    arr = re.fullmatch(r'(.*) \[\d+\]', ty)
                    ty = arr[1] if arr else ty
                    ret = 'f32 *' if ty == 'VEC' else 'MTX_PTR' if ty == 'MTX' else ty + '*' if ty.endswith('*') else ty + ' *'
            elif ' != 0' in val or ' == 0' in val:
                ret = 'bool '
        if fixed and ret != ret0 and val:                  # the base class says what it returns
            ret = ret0
            val = '(%s)%s' % (ret.strip(), val)
        if ret == 'MTX_PTR':
            return None
        if val and ret.endswith('*') and e[0] == 'l':
            ty = p(e[3], e[2], e[1])[1]
            if ty != ret and not (ty and ty.endswith(']')):
                val = '(%s)%s' % (ret.strip(), val)
        for x in forms:
            out.append(x + (['return %s;' % val] if val else []))
            if val and x:
                out.append(x)
        if ret not in ('void ', '') and not e:
            return None
        k = FORMS.get(f[2], 0)
        if k >= len(out):
            return None
        ls = out[k]
        if ret not in ('void ', '') and not any(x.startswith('return') for x in ls):
            ret = 'void '
        return ret, ls, pn if static else pn[1:]
    except I.No:
        return None


def str_key(s):
    a = s[0]
    return (str(a[1]), a[2]) if a[0] == '+' else (str(a), 0)


def method_text(t, c, f, virtual, implicit=False):
    """Lines of one member function."""
    nm, a, name, text, kind, weak, sz, ret, ptr, static, args, base, const = f[:13]
    short = c.split('::')[-1].split('<')[0]
    h = t.hand_func(c, f)
    if h and h.body and weak:
        ls = textwrap.dedent('    ' * (not h.text.startswith(' ')) + h.text).split('\n')
        i = next(i for i, x in enumerate(ls) if T.strip('\n'.join(ls[:i + 1])).strip())
        if virtual and not h.virtual:
            ls[i] = 'virtual ' + ls[i]
        return ls
    b = body(t, c, f) if weak and kind != 'dtor' else None
    r, guess = returned(t, c, f)
    if kind == 'ctor':
        base = short
    elif kind == 'dtor':
        base = '~' + short
    types = [spell(x) for x in args]
    pre = 'static ' if static and not base.startswith('operator') else 'virtual ' if virtual else ''
    if weak and b is None and kind != 'dtor':              # still to be written
        guess = ', return type ?' if guess or kind not in ('ctor', 'dtor') and r == 'void ' and re.match('get|Get', base) else ''
        return ['%s%s%s(%s)%s; /* inline, not written yet%s */' % ('inline ' + pre if not static else pre, r, base, ', '.join(types), ' const' if const else '', guess)]
    if b:
        r, lines, pn = b
        used = ' '.join(lines)
        ps = ', '.join(declare(x, y) if re.search(r'\b%s\b' % y, used) else x for x, y in zip(types, pn))
    else:
        ps, lines = ', '.join(declare(x, y[1]) if y[1] else x for x, y in zip(types, h.params if h else [('', '')] * len(types))), None
    above = h.note.split('\n') if h and h.note else []
    behind = ' /* %s */' % h.comment if h and h.comment else ''
    head = '%s%s%s(%s)%s' % (pre, r, base, ps, ' const' if const else '')
    if kind == 'dtor' and weak:
        return [head + ' {}']
    if lines is None:
        return above + [head + ';' + (behind or (' /* return type ? */' if guess else ''))]
    if not lines:
        return above + [head + ' {}' + behind]
    if len(lines) == 1 and len(head) + len(lines[0]) < 128:
        return above + [head + ' { %s }' % lines[0] + behind]
    return above + [head, '{'] + ['    ' + x for x in lines] + ['}']


def own_methods(t, c):
    """The member functions in the order in which the class must declare them, and which are virtual: [(row, virtual)]"""
    v = t.c[c]
    slots = [s[0] for s in v['slots']]
    new = [s[0] for s in v['slots'] if s[1] == 'new']
    ms = {f[2]: f for f in v['methods'] if f[4] != 'static'}
    # the compiler writes a destructor of its own before the type_info function, one that stands in the class behind it
    drop = {k for k, f in ms.items() if f[4] == 'dtor' and f[5] and (v['bases'] or k not in slots) and not behind_type(c, f)}
    pure = [i for i, s in enumerate(v['slots']) if s[0] == '__pure_virtual' and s[1] in ('new', 'over')]
    names = {f[11] for k, f in ms.items() if k not in slots}
    pure += [i for i, s in enumerate(v['slots']) if s[0] == '__pure_virtual' and s[1] == 'same' and
             re.sub(r'^virtual .*?(\w+)\(.*', r'\1', pure_line(t, c, i)[0]) in names]     # said again, because it has a body here
    pure.sort()
    both = {re.sub(r'^.*?virtual \S+ [*&]?|^.*?virtual \w+ ', '', pure_line(t, c, i)[0]).split('(')[0] for i in pure}
    drop |= {k for k, f in ms.items() if f[11] in both and k not in slots and not f[5]}      # a pure virtual function that has a body too
    ms = {k: f for k, f in ms.items() if k not in drop}
    A = [s for s in new if s in ms]
    B = sorted((k for k, f in ms.items() if f[5]), key=lambda k: (ms[k][0] != 'main', ms[k][0], ms[k][1]))
    after = collections.defaultdict(set)
    for l in (A, B):
        for x, y in zip(l, l[1:]):
            after[y].add(x)
    first = {k: (0 if f[4] in ('ctor', 'dtor') and not f[5] else 1, f[0] != 'main', f[0], f[1]) for k, f in ms.items()}
    left, out, done = dict(ms), [], set()
    while left:
        ready = [k for k in left if not after[k] - done] or list(left)      # a contradiction: the place in the game decides
        k = min(ready, key=lambda k: (first[k], k))
        out.append((left.pop(k), k in slots))
        done.add(k)
    return out, pure


def behind_type(c, f):
    x = im.load(f[0])._fn.get('__tf%d%s' % (len(c), c))
    return x is not None and x.addr < f[1]


def nested_types(t, c):
    out = {x for x in list(t.c) + list(t.uses) if x.startswith(c + '::') and '<' not in x and x.count('::') == c.count('::') + 1}
    todo, done = sorted(out), []
    while todo:                                            # one that is a member of another stands before it
        x = next((x for x in todo if not any(y != x and x in t.c and any(f[2] == y for f in t.fields(x)) for y in todo)), todo[0])
        todo.remove(x)
        done.append(x)
    return done


def class_text(t, c, pad=''):
    v = t.c.get(c)
    short = c.split('::')[-1]
    if v is None:
        if c in t.value:
            return pad + 'enum %s\n%s{\n%s    %s_0\n%s};\n' % (short, pad, pad, short, pad)
        return pad + 'struct %s;\n' % short
    rows = []
    h = t.hand.get(c)
    if h and not v['methods'] and not v['slots'] and not v['bases']:
        return textwrap.indent(h.text, pad) + '\n'
    have = {n for n, _ in h.types} if h else set()
    for _, x in h.types if h else []:
        rows += textwrap.dedent(x).split('\n') + ['']
    for x in nested_types(t, c):
        if x.split('::')[-1] in have:
            continue
        rows += [y for y in class_text(t, x).rstrip('\n').split('\n')] + ['']
    ms, pure = own_methods(t, c)
    names = {i: s for i, s in enumerate(v['slots'])}
    todo = [i for i in pure]
    lines = []
    slot = {s[0]: i for i, s in enumerate(v['slots'])}
    for f, virt in ms:
        if virt and f[2] in slot and names[slot[f[2]]][1] == 'new':
            while todo and todo[0] < slot[f[2]]:
                lines += pure_line(t, c, todo.pop(0))
        lines += method_text(t, c, f, virt)
    for i in todo:
        lines += pure_line(t, c, i)
    if h:                                                  # small functions that the game has only inside of others
        known = {f[11] for f in v['methods']} | {c, '~' + c}
        for x in h.funcs:
            if x.body and x.base not in known:
                lines += textwrap.dedent(x.text).split('\n')
            elif x.base not in known and not x.pure:
                print('%s::%s: not a function of the game, left out' % (c, x.base), file=sys.stderr)
    rows += lines
    st = sorted(f for f in v['methods'] if f[4] == 'static')
    if h:
        lines = [y for x in h.rest for y in textwrap.dedent(x).split('\n')]
        st = [f for f in st if not any(re.search(r'\b%s\b' % re.escape(f[11]), x) for x in lines)]
        rows += lines
    if st:
        rows += ([''] if lines else []) + ['static %s;' % static_member(t, c, f) for f in st]
    fs = t.fields(c)
    start = len(rows) + 1
    if fs:
        rows += [''] if rows and rows[-1] else []
        for off, n, ty, count, note, _ in fs:
            if ty[0] == '@':
                rows.append('%s; /* 0x%03X%s */' % (ty[1:], off, note))
                continue
            rows.append('%s; /* 0x%03X%s */' % (declare(ty, n) + ('[0x%X]' % count if count and ty == 'u8' and _ else '[%d]' % count if count else ''), off, note))
    wide = min(40, max([len(x.split(' /* 0x')[0]) for x in rows[start:]] or [0]))
    rows[start:] = [x if ' /* 0x' not in x else '%-*s /* 0x%s' % ((wide,) + tuple(x.split(' /* 0x', 1))) for x in rows[start:]]
    if v['vptr'] is not None and v['vptr'] >= sum(t.size(b) for b in v['bases'][:1]):
        rows.append('/* 0x%03X: virtual table */' % v['vptr'])
    if v['size']:
        rows.append('/* size 0x%X%s */' % (v['size'][0], '' if v['size'][2] == '!' else ' or more'))
    plain = not v['methods'] and not v['slots'] and not v['bases']
    if plain:
        body_ = ['    ' + r if r else '' for r in rows]
        out = 'struct %s\n{\n%s\n};\n' % (short, '\n'.join(body_))

    else:
        body_ = ['public:'] + ['    ' + r if r else '' for r in rows]
        out = 'class %s%s\n{\n%s\n};\n' % (short, ' : ' + ', '.join('public ' + b for b in v['bases']) if v['bases'] else '', '\n'.join(body_))
    if h and h.tail and not any(f[2] in ('VEC', 'MTX') for f in fs):
        out = out.rstrip()[:-1] + ' ' + h.tail + ';\n'
    if h and h.note:
        out = h.note + '\n' + out
    out = re.sub(r'\b%s::(?=\w)' % re.escape(c), '', out)
    return '\n'.join(pad + x if x else x for x in out.split('\n'))


def static_member(t, c, f):
    n = '_%d%s$%s' % (len(c), c, f[11])
    g = guess_variable(t, f[1], n, next_symbol(f[0], f[1]) - f[1], t.d.get('globs') or {})
    return declare(g[0], f[11]) + ('[%d]' % g[2] if g[2] else '')


def next_symbol(nm, a, _memo={}):
    if nm not in _memo:
        _memo[nm] = sorted({s.addr for s in im.load(nm).symbols if s.kind in ('global', 'weak')})
    import bisect
    i = bisect.bisect_right(_memo[nm], a)
    return _memo[nm][i] if i < len(_memo[nm]) else a + 4


def pure_line(t, c, i):
    for b in reversed(t.chain(c)):
        h = t.hand.get(b)
        if h and any(f.pure for f in h.funcs):
            news = [k for k, x in enumerate(t.c[b]['slots']) if x[0] == '__pure_virtual' and x[1] == 'new']
            ps = [f for f in h.funcs if f.pure]
            if len(ps) == len(news) and i in news and not re.match(r'(?i)dummy|pure', ps[news.index(i)].base):
                return textwrap.dedent(ps[news.index(i)].text).split('\n')
    return pure_line_(t, c, i)


def pure_line_(t, c, i):
    """A pure virtual function has no name in the game: take it from a derived class that defines it."""
    for k in sorted(t.c, key=lambda k: (len(t.chain(k)), k)):
        if c in t.chain(k)[1:] and i < len(t.c[k]['slots']):
            n = t.c[k]['slots'][i][0]
            p = D.parse(n)
            if p and p.kind == 'func':
                r = returned_plain(t, c, i)
                return ['virtual %s%s(%s)%s = 0;' % (r, p.base, ', '.join(spell(x) for x in p.args or []), ' const' if p.const else '')]
    return ['virtual void pure_%d() = 0;' % i]


def address(f):
    """Does an inline function return the address of a member?"""
    g = im.load(f[0])
    r = I.read(g, g.func(f[1]), D.parse(f[2]), f[9]) if f[6] and f[6] <= 32 else None
    return bool(r and r['v0'] and r['v0'][0] == '+' and r['v0'][1] == ('p', 0))


def returned_plain(t, c, i, _memo={}):
    """What a pure virtual function returns: all functions that stand in that place of the table together."""
    root = next((b for b in reversed(t.chain(c)) if i < len(t.c[b]['slots'])), c)
    if (root, i) in _memo:
        return _memo[root, i]
    if t.c[root]['slots'][i][0] != '__pure_virtual':
        f = next((f for b in t.chain(root) for f in t.c[b]['methods'] if f[2] == t.c[root]['slots'][i][0]), None)
        return returned(t, root, f)[0] if f else 'void '
    n = collections.Counter()
    for k in t.c:
        if root in t.chain(k) and i < len(t.c[k]['slots']):
            f = next((f for f in t.c[k]['methods'] if f[2] == t.c[k]['slots'][i][0]), None)
            if f:
                h = t.hand_func(k, f)
                if h and h.ret:
                    n[('VEC *' if h.ret == 'MTX_ROWS' else h.ret), 9] += 1
                elif f[8] and f[7] != 'void':
                    n[spell(f[8] + '*') if '::' not in f[8] and f[8] != 'float[4]' else 'void *', 5] += 1
                elif f[5] and address(f):
                    n['void *', 4] += 1
                else:
                    n[{'int': 'int', 'float': 'f32'}.get(f[7], 'void'), {'int': 2, 'float': 3}.get(f[7], 0)] += 1
    best = [k for k in n if k[1] == max(x[1] for x in n)]
    r = best[0][0] if len({x[0] for x in best}) == 1 else 'void *' if best and best[0][0][-1] == '*' else 'void'
    _memo[root, i] = r + ('' if r[-1] in '*&' else ' ')
    return _memo[root, i]


def used_types(t, c):
    """(complete types that the class needs, others that it names): names of outer classes."""
    v = t.c.get(c)
    whole, ahead = set(), set()
    if v is None:
        return whole, ahead
    whole |= set(v['bases'])

    def name(x, by_value):
        o = x.split('::')[0]
        if '<' in x or o == c.split('::')[0]:
            return
        if '::' in x or by_value:
            whole.add(o)
        else:
            ahead.add(o)
    text = class_text(t, c)
    code = re.sub(r'/\*.*?\*/', '', text)
    for ln in code.split('\n'):
        for m in re.finditer(r'[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*', re.sub(r'"[^"]*"', '', ln)):
            x = m[0]
            o = x.split('::')[0]
            if o in t.owner and (o in t.c or o in t.uses) and o != c.split('::')[0]:
                rest = ln[m.end():].lstrip()
                name(x, not rest.startswith(('*', '&', '>')))
            elif o in t.owner and x in VARS(t):
                whole.add('$' + x)
        if 'vector<' in ln:
            whole.add('vector')
        for m in re.finditer(r'\b(cListCtrl|cBlock|cRingBuffer)<([\w:]+)', ln):
            whole.add('=' + TEMPLATES[m[1]])
            if '::' not in m[2]:
                ahead.add(m[2])
    whole |= {x for x in LOOKED.get(c, ()) if x in t.owner and x != c}
    h = t.hand.get(c)
    for f in h.funcs if h else ():                         # a body that looks into another class
        if f.body and '->' in f.text:
            for off, n, ty, *_ in t.fields(c):
                m = re.fullmatch(r'(\w+) \*', ty)
                if m and re.search(r'\b%s(\[[^\]]*\])*->' % re.escape(n), f.text) and m[1] in t.owner and m[1] != c:
                    whole.add(m[1])
    return whole, ahead


def free_functions(t, unit):
    """Lines for the functions outside of classes: C++ ones, C ones."""
    cpp, c = [], []
    for r in t.rows.get(unit, []):
        a = int(r['addr'], 16)
        if t.elsewhere(re.split(r'__(?=[FQ\d])', r['name'])[0], unit) or (unit, re.split(r'__(?=[FQ\d])', r['name'])[0]) in t.declared:
            continue
        if not re.fullmatch(r'[A-Za-z_][\w$.]*', r['name']) or r['name'].startswith(('func_', '_GLOBAL_', '__tf', '__builtin_')):
            continue
        img = im.load(r['image'])
        f = img.func(a)
        n = D.parse(r['name'])
        what = abi.settled(img, f)[0]
        ret = {'int': 'int ', 'float': 'f32 '}.get(what, 'void ')
        note = '' if what in ('int', 'float', 'void') else ' /* return type ? */'
        if n and n.kind in ('func', 'oper') and not n.cls:
            if n.base.startswith('operator new'):
                ret, note = 'void *', ''
            cpp.append((a, '%s%s(%s);%s' % (ret, n.base.replace(' []', '[]'), ', '.join(spell(x) for x in n.args or []), note), n))
        elif n is None and '$' not in r['name']:
            try:
                k = abi.takes(img, f)
                args = ['int'] * (k.ints if k.fixed is None else k.fixed) + ['f32'] * k.floats + ['...'] * (k.fixed is not None)
            except Exception:                              # noqa: BLE001
                args = []
            if r['name'] != 'main':
                c.append((a, '%s%s(%s);' % (ret, r['name'], ', '.join(args) or ('void' if unit_is_c(unit) else '')) + ' /* parameters and return type ? */', None))
    return cpp, c


def unit_is_c(unit):
    return unit in ('cse_', 'eflSifRpc', 'eflSpuMap', 'mlMemMap', 'mlPhd', 'mlRpcQueue', 'mlSys', 'mlSe', 'mlTsb', 'PhdMerge', 'mc')


def needs(t, a, b, _memo={}):
    """Does the header a need the header b, for the classes of the game?"""
    seen, todo = {a}, [a]
    while todo:
        x = todo.pop()
        if x not in _memo:
            _memo[x] = {t.owner[y] for c in t.of.get(x, ()) for y in used_types(t, c)[0] if y in t.owner} - {x}
        todo += _memo[x] - seen
        seen |= _memo[x]
    return b in seen


def header(t, unit):
    """The text of include/<unit>.h, or None when there is nothing to declare."""
    cs = list(t.of.get(unit, []))
    cpp, plain_c = free_functions(t, unit)
    vs = [(a, n, z) for a, n, z in t.vars.get(unit, [])]
    hw = t.written.get(unit)                               # what is written by hand
    if hw:
        vs = [v for v in vs if (unit, v[1]) not in t.declared]
        cpp = [y for y in cpp if not (y[2].base in ('operator new', 'operator new[]', 'operator new []') and 'operator new' in str(hw.pieces))]
        cs = [c for c in cs if (c in t.c or c in t.value) and (c in hw.classes or (unit, c) not in t.declared)] + [c for c in hw.classes if c not in t.c]
    if not cs and not cpp and not plain_c and not vs:
        return None
    order, done = [], set()
    first = {c: min([(f[5], f[0] != 'main', f[1]) for f in t.c[c]['methods'] if f[4] != 'static'] or [(-1, 0, 0)]) if c in t.c else (-2, 0, 0) for c in cs}
    need = {c: used_types(t, c) for c in cs}

    def place(c):
        if c in done:
            return
        done.add(c)
        for b in sorted(need[c][0], key=str):
            if b in cs:
                place(b)
        order.append(c)
    inline = lambda c: min([f[1] for f in t.c[c]['methods'] if f[5]] or [1 << 40]) if c in t.c else -1        # noqa: E731
    for c in sorted(cs, key=lambda c: (first[c][0] if first[c][0] < 0 else 0, inline(c), first[c], c)):
        place(c)
    include, ahead = set(), set()
    for c in order:
        w, a = need[c]
        for x in w:
            y = x.lstrip('$')
            if x[0] == '=' and x[1:] == unit:
                pass
            elif x == 'vector' or x[0] == '=':
                include.add(x.lstrip('='))
            elif t.owner.get(y) and t.owner[y] != unit:
                include.add(t.owner[y])
        ahead |= {x for x in a if x not in w}
    for _, line, n in cpp + plain_c:
        for m in re.finditer(r'[A-Za-z_]\w*(?:::\w+)*', line.split('(', 1)[1]):
            o = m[0].split('::')[0]
            if o in t.owner and (o in t.c or o in t.uses) and o not in order:
                (include.add(t.owner[o]) if '::' in m[0] or o in t.value or not re.match(r'\s*[*&]', line.split('(', 1)[1][m.end():]) else ahead.add(o))
    var = []
    for a, n, z in vs:
        ty, note, count = (VARS(t)[n] + [0])[:3]
        o = ty.replace(' *', '').split('::')[0]
        if o in t.owner and o not in order:
            (include.add(t.owner[o]) if not ty.endswith('*') else ahead.add(o))
        var.append('extern %s%s; /* 0x%X%s */' % (declare(ty, n), '[%s]' % ('0x%X' % count if ty == 'u8' else count) if count else '', a, ' ?' if note else ''))
        if 'vector<' in ty:
            include.add('vector')
            ahead |= {x for x in re.findall(r'\w+', ty) if x in t.owner and x not in order}
    include.discard(unit)
    ahead = {x for x in ahead if (t.owner.get(x) or '-') not in include and x not in t.value} | {x for x in ahead if x in cs and x not in t.value}
    for x in list(ahead):
        if t.owner.get(x) in include and x not in cs:
            ahead.discard(x)
    for x in {x for c in order for x in need[c][1]} | set():
        if x in t.value and t.owner[x] != unit:
            include.add(t.owner[x])
    guard = re.sub(r'\W', '_', unit).upper().lstrip('_') + '_H'
    texts = [hw.classes[c].text + '\n' if hw and c in hw.classes and c not in t.c else class_text(t, c) for c in order]
    if hw:                                                 # what is written by hand and is no class
        first_, last = [], []
        for kind, n, text in hw.pieces:
            if kind != 'class':
                (last if kind in ('extern', 'func') else first_).append(text)
        first_ = [y.strip('\n') + ('' if y.lstrip('\n')[0] == '#' and i + 1 < len(first_) and first_[i + 1].lstrip('\n')[0] == '#' or '\n#' in y and i + 1 < len(first_) and '#' in first_[i + 1][:3] else '\n') for i, y in enumerate(first_)]
        texts = first_ + texts + (['\n'.join(y if y.startswith('\n') and y[1] == '\n' else y.lstrip('\n') for y in last) + '\n'] if last else [])
    if re.search(r'\b(VEC|MTX)\b', '\n'.join(texts + var + [l for _, l, _ in cpp + plain_c])):
        include.add('vec')
    lines = hw.top if hw and hw.top else ['#include "types.h"']
    kept, macros = [], False
    for y in lines:                                        # not one that needs this header itself
        m = re.match(r'#include "(.*)\.h"$', y)
        macros |= y.lstrip('\n')[:4] == '#def' or '#ifn' in y
        if not m or m[1] not in t.of or m[1] in include or macros or not needs(t, m[1], unit):
            kept.append(y.strip('\n'))
    lines = kept + ['#include "%s.h"' % y for y in sorted(include) if '#include "%s.h"' % y not in kept]
    w = ['#ifndef ' + guard, '#define ' + guard, ''] + lines + ['']
    if hw:
        ahead |= {y for _, y in hw.ahead}
    if ahead:
        w += ['%s %s;' % (t.hand[x].kind if x in t.hand else 'class' if x not in t.c or t.c[x]['methods'] or t.c[x]['slots'] or t.c[x]['bases'] else 'struct', x) for x in sorted(ahead)] + ['']
    w += texts
    if var:
        w += var + ['']
    cx = not unit_is_c(unit)
    if cpp:
        w += [l for _, l, _ in cpp] + ['']
    if plain_c:
        w += (['extern "C" {'] if cx else []) + [l for _, l, _ in plain_c] + (['}'] if cx else []) + ['']
    return '\n'.join(w + ['#endif', ''])


def declared(x):
    """Prints where include/ has a type or a variable; False when it is not there yet."""
    for h in sorted(os.listdir(INCLUDE)):
        with open(os.path.join(INCLUDE, h), encoding='utf-8') as f:
            for i, ln in enumerate(f, 1):
                if re.match(r'\s*(?:(?:class|struct|union|enum) %s\b(?!.*;)|typedef .*\b%s(?:\[\d*\])*;|extern [^()]*\b%s(?:\[\w*\])*;|#define %s\b)' % ((re.escape(x),) * 4), ln):
                    print('%s: include/%s:%d' % (x, h, i))
                    return True
    return False


TABLES = None


def one(u):
    return header(TABLES, u)


def main(a):
    out = INCLUDE
    if a[:1] == ['--out']:
        out = a[1]
        os.makedirs(out, exist_ok=True)
        a = a[2:]
    if a[:1] == ['--forms']:
        with open(os.path.join(ROOT, 'build', 'check_headers', 'wrong.txt')) as f:
            for x in f.read().split():
                FORMS[x] = FORMS.get(x, 0) + 1
        with open(FORMS_FILE, 'w') as f:
            json.dump(FORMS, f)
        return 0
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    if a[0] == '--owner':
        a = [a[0]] + [c for c in a[1:] if not declared(c.split('::')[0])]
        if not a[1:]:
            return 0
    t = Tables()
    if a[0] == '--owner':
        for c in a[1:]:
            print('%s: include/%s.h' % (c, t.owner.get(c.split('::')[0], '? (in no name of the game)')))
        return 0
    if a[0] == '--merge':
        for x in a[1:]:
            x = t.alias.get(x, x)
            s = header(t, x)
            if s:
                with open(os.path.join(out, x + '.h'), 'w', encoding='utf-8', newline='\n') as f:
                    f.write(s)
        return 0
    if a[0] == '--print':
        for x in a[1:]:
            print(class_text(t, x) if x in t.c and x not in t.rows else header(t, x) or 'nothing to declare')
        return 0
    made = 0
    us = [u for u in (sorted(set(t.of) | set(t.rows)) if a[0] == '--all' else a)
          if u not in t.alias and not re.match(r'r0\w\w$', u) and not os.path.exists(os.path.join(INCLUDE, u + '.h'))]
    global TABLES
    TABLES = t
    with multiprocessing.get_context('fork').Pool(min(16, os.cpu_count() or 4)) as pool:
        texts = pool.map(one, us, chunksize=2)
    for u, s in zip(us, texts):
        if s:
            p = os.path.join(out, u + '.h')
            with open(p, 'w', encoding='utf-8', newline='\n') as f:
                f.write(s)
            made += 1
    print('%d headers written' % made)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
