#!/usr/bin/env python3
"""Demangler for GCC 2.9x (pre-3.0 "gnu") C++ names, which current binutils no longer reads.

  demangle.py NAME...            print the readable form (an unknown name is printed as it is)
  demangle.py - < file           the same as a filter: every mangled word in the text is replaced
  demangle.py --classes [CLASS]  classes of main: member functions, statics, virtual table
          [--image NAME|all]     ... of a module, or of every image together
  demangle.py --check            demangle every name of every image, list the failures

Library: demangle(name) -> str or None; parse(name) -> Name or None with
  .kind   func | ctor | dtor | oper | vtable | static | init | fini | filekey | typeinfo | typeinfo_func | thunk
  .cls    the qualified class or ''      .base  the bare name (`move`, `cRoot`, `operator+`)
  .args   list of argument types or None .const / .static  member function qualifiers
Type index 0 of a member function is its class (so T1 is its first argument), of a plain
function its first argument, as in GCC 2.x.
"""
import re
import sys

BUILTIN = {'v': 'void', 'c': 'char', 's': 'short', 'i': 'int', 'l': 'long', 'x': 'long long',
           'f': 'float', 'd': 'double', 'r': 'long double', 'b': 'bool', 'w': 'wchar_t', 'e': '...'}
OPS = {'nw': ' new', 'dl': ' delete', 'vn': ' new[]', 'vd': ' delete[]', 'as': '=', 'ne': '!=', 'eq': '==',
       'ge': '>=', 'gt': '>', 'le': '<=', 'lt': '<', 'pl': '+', 'apl': '+=', 'mi': '-', 'ami': '-=',
       'ml': '*', 'aml': '*=', 'amu': '*=', 'dv': '/', 'adv': '/=', 'md': '%', 'amd': '%=', 'er': '^',
       'aer': '^=', 'ad': '&', 'aad': '&=', 'or': '|', 'aor': '|=', 'co': '~', 'nt': '!', 'aa': '&&',
       'oo': '||', 'pp': '++', 'mm': '--', 'ls': '<<', 'als': '<<=', 'rs': '>>', 'ars': '>>=',
       'pt': '->', 'rf': '->', 'rm': '->*', 'cl': '()', 'vc': '[]', 'cm': ',', 'cn': '?:', 'mx': '>?', 'mn': '<?',
       'sz': ' sizeof'}


class Bad(Exception):
    pass


class Name:
    __slots__ = ('kind', 'cls', 'base', 'args', 'const', 'static', 'ret', 'mangled')

    def __init__(self, kind, cls='', base='', args=None, const=False, static=False, ret=None):
        self.kind, self.cls, self.base, self.args = kind, cls, base, args
        self.const, self.static, self.ret, self.mangled = const, static, ret, None

    def __str__(self):
        q = self.cls + '::' if self.cls else ''
        if self.kind in ('func', 'oper', 'ctor', 'dtor'):
            s = q + self.base + '(' + ', '.join(self.args or []) + ')' + (' const' if self.const else '')
            return (self.ret + ' ' if self.ret else '') + s
        return {'vtable': '%s virtual table', 'typeinfo': '%s type_info node',
                'typeinfo_func': '%s type_info function', 'init': 'global constructors keyed to %s',
                'fini': 'global destructors keyed to %s',
                'filekey': 'exception frame key of the file with %s', 'thunk': 'virtual function thunk %s',
                'static': '%s'}[self.kind] % (q + self.base if self.kind in ('static', 'thunk') else
                                              self.base or self.cls)


class P:
    """Cursor over one mangled string."""

    def __init__(self, s, i=0):
        self.s, self.i, self.types, self.tparams = s, i, [], []

    def peek(self):
        return self.s[self.i] if self.i < len(self.s) else ''

    def take(self, c=None):
        ch = self.peek()
        if not ch or (c and ch != c):
            raise Bad
        self.i += 1
        return ch

    def num(self):
        m = re.compile(r'\d+').match(self.s, self.i)
        if not m:
            raise Bad
        self.i = m.end()
        return int(m.group())

    def count(self):
        """One digit, or several digits closed by an underscore."""
        m = re.compile(r'(\d+)_').match(self.s, self.i)
        if m and len(m.group(1)) > 1:
            self.i = m.end()
            return int(m.group(1))
        if not self.peek().isdigit():
            raise Bad
        return int(self.take())

    def ident(self):
        n = self.num()
        s = self.s[self.i:self.i + n]
        if n == 0 or len(s) < n or not re.match(r'[A-Za-z_$.]', s):
            raise Bad
        self.i += n
        return '(anonymous namespace)' if s.startswith('_GLOBAL_$N$') else s

    def template(self):
        self.take('t')
        name, args = self.ident(), []
        for _ in range(self.count()):
            if self.peek() == 'Z':
                self.i += 1
                args.append(self.type())
            else:
                t = self.type()
                args.append(self.value(t))
        s = ', '.join(args)
        return '%s<%s%s>' % (name, s, ' ' if s.endswith('>') else '')

    def value(self, t):
        if t[-1:] in '*&' or '(*)' in t:
            if self.peek() == '0':
                self.i += 1
                return '0'
            n = self.num()
            s = self.s[self.i:self.i + n]
            self.i += n
            return '&' + (demangle(s) or s)
        if t == 'bool':
            return 'true' if self.take() == '1' else 'false'
        neg = self.peek() == 'm'
        self.i += neg
        if self.peek() == '_':
            self.i += 1
            v = self.num()
            self.take('_')
        else:
            v = self.num()
        return repr(chr(v)) if t == 'char' and 32 <= v < 127 else str(-v if neg else v)

    def cls(self):
        """A class name: plain, template or qualified."""
        c = self.peek()
        if c == 't':
            return self.template()
        if c == 'Q':
            self.i += 1
            if self.peek() == '_':
                self.i += 1
                n = self.num()
                self.take('_')
            else:
                n = int(self.take()) if self.peek().isdigit() else 0
            if n < 1:
                raise Bad
            return '::'.join(self.template() if self.peek() == 't' else self.ident() for _ in range(n))
        if c.isdigit():
            return self.ident()
        raise Bad

    def type(self, decl=''):
        """Parse a type; decl is the declarator built so far (pointers go in front of it)."""
        c = self.peek()
        if c in 'PR':
            self.take()
            return self.type(('*' if c == 'P' else '&') + decl)
        if c == 'C' or c == 'V':
            self.take()
            q = 'const' if c == 'C' else 'volatile'
            if self.peek() in ('P', 'R'):     # CPc = char *const
                return self.type(' ' + q + (' ' + decl if decl else ''))
            return q + ' ' + self.type(decl)
        if c == 'F':
            self.take()
            a = self.args(False)
            self.take('_')
            return self.type(('(%s)' % decl if decl else '') + '(%s)' % ', '.join(a))
        if c == 'M':
            self.take()
            k = self.cls()
            const = ''
            if self.peek() == 'C':
                self.take()
                const = ' const'
            if self.peek() == 'F':
                self.take()
                a = self.args(False)
                self.take('_')
                return self.type('(%s::%s)(%s)%s' % (k, decl, ', '.join(a), const))
            return self.type(' %s::%s' % (k, decl))
        if c == 'O':
            self.take()
            k = self.cls()
            self.take('_')
            return self.type(' %s::%s' % (k, decl))
        if c == 'A':
            self.take()
            n = '' if self.peek() == '_' else str(self.num() + 1)      # the name holds the last index
            self.take('_')
            return self.type(('(%s)' % decl if decl else '') + '[%s]' % n)
        if c == 'T':
            self.take()
            n = self.count()
            if n >= len(self.types):
                raise Bad
            base = self.types[n]
        elif c == 'X' or c == 'Y':
            self.take()
            n = self.count()
            self.count()
            base = self.tparams[n] if n < len(self.tparams) else 'T%d' % n
        elif c == 'G':
            self.take()
            base = self.cls()
        elif c and c in 'US':
            self.take()
            base = ('unsigned ' if c == 'U' else 'signed ') + self.simple()
        elif c.isdigit() or c in ('t', 'Q'):
            base = self.cls()
        else:
            base = self.simple()
        if not decl:
            return base
        return base + ('' if decl[0] in '*& ' else ' ') + decl

    def simple(self):
        c = self.take()
        if c == 'I':                          # sized integer, as I80 for a 128-bit one (hexadecimal)
            if self.peek() == '_':
                self.i += 1
                m = re.compile(r'([0-9a-f]+)_').match(self.s, self.i)
            else:
                m = re.compile(r'([0-9a-f]{2})').match(self.s, self.i)
            if not m:
                raise Bad
            self.i = m.end()
            return 'int%d_t' % int(m.group(1), 16)
        if c not in BUILTIN:
            raise Bad
        return BUILTIN[c]

    def args(self, remember=True):
        """Argument types up to the end or the '_' that closes a function type (whose own arguments
        get no type index)."""
        out = []
        while self.peek() and self.peek() != '_':
            c = self.peek()
            if c == 'N':
                self.take()
                n, k = self.count(), self.count()
                if k >= len(self.types):
                    raise Bad
                out += [self.types[k]] * n
                if remember:
                    self.types += [self.types[k]] * n
                continue
            t = self.type()
            if remember:
                self.types.append(t)
            out.append(t)
        if out == ['void']:
            return []
        return out

    def end(self):
        return self.i == len(self.s)


def _signature(base, sig, kind='func'):
    """Parse what follows the double underscore of a function name."""
    p = P(sig)
    const = static = False
    ret = None
    while p.peek() and p.peek() in 'CVS' and p.i < 3:
        c = p.take()
        const |= c == 'C'
        static |= c == 'S'
    cls = ''
    if p.peek() == 'H':                       # template function: H<n>{Z<type>|<type><value>}_<args>_<ret>
        p.take()
        for _ in range(p.count()):
            if p.peek() == 'Z':
                p.take()
                p.tparams.append(p.type())
            else:
                p.tparams.append(p.value(p.type()))
        p.take('_')
        if p.peek().isdigit() or p.peek() in ('t', 'Q'):
            cls = p.cls()
            p.types.append(cls)
        elif p.peek() == 'F':
            p.take()
        a = p.args()
        if p.peek() == '_':
            p.take()
            ret = p.type()
        base = '%s<%s>' % (base, ', '.join(p.tparams))
    elif p.peek() == 'F':
        if const or static:
            raise Bad
        p.take()
        if p.end():
            raise Bad
        a = p.args()
    else:
        cls = p.cls()
        p.types.append(cls)
        if p.peek() == 'F':                   # seen on some member templates
            p.take()
        a = p.args()
    if not p.end():
        raise Bad
    if kind == 'ctor':
        base = re.sub(r'<.*', '', cls.split('::')[-1] if '<' not in cls else re.sub(r'<.*', '', cls).split('::')[-1])
    return Name(kind, cls, base, a, const, static, ret)


def _parse(s):
    m = re.match(r'_GLOBAL_[$._]([IDF])[$._](.+)$', s)
    if m:
        k = m.group(2)
        src = re.match(r'(?:[A-Z]__)?([\w.]+\.(?:cpp|cc|c|cxx|C))\w{6}$', k)
        return Name({'I': 'init', 'D': 'fini', 'F': 'filekey'}[m.group(1)], '', src.group(1) if src else demangle(k) or k)
    m = re.match(r'_[$._]_(.+)$', s)
    if m:
        p = P(m.group(1))
        c = p.cls()
        if not p.end():
            raise Bad
        return Name('dtor', c, '~' + re.sub(r'<.*', '', c).split('::')[-1], [])
    m = re.match(r'(?:_vt[$._]|__vt_)(.+)$', s)
    if m:
        p, parts = P(m.group(1)), []
        while not p.end():
            if p.peek().isdigit() or p.peek() in ('t', 'Q'):
                parts.append(p.cls())
            else:
                j = re.compile(r'[$.]|$').search(p.s, p.i).start()
                parts.append(p.s[p.i:j])
                p.i = j
            if not p.end():
                if p.take() not in '$.':
                    raise Bad
        return Name('vtable', '::'.join(parts))
    m = re.match(r'__t([if])(.+)$', s)
    if m:
        try:
            p = P(m.group(2))
            t = p.type()
            if p.end():
                return Name('typeinfo' if m.group(1) == 'i' else 'typeinfo_func', t)
        except Bad:
            pass
    m = re.match(r'__thunk_(n?\d+)_(.+)$', s)
    if m:
        return Name('thunk', '', '%s to %s' % (m.group(1).replace('n', '-'), demangle(m.group(2)) or m.group(2)))
    m = re.match(r'_(?=[\dQt])', s)
    if m:                                     # static data member: _<class>$<name>
        try:
            p = P(s, 1)
            c = p.cls()
            if p.take() in '$.' and not p.end():
                return Name('static', c, s[p.i:])
        except Bad:
            pass
    m = re.match(r'__op(.+)$', s)             # conversion operator
    if m:
        p = P(m.group(1))
        try:
            t = p.type()
            if p.s[p.i:p.i + 2] == '__':
                return _signature('operator ' + t, p.s[p.i + 2:], 'oper')
        except Bad:
            pass
    m = re.match(r'__(a?[a-z]{2})__(.+)$', s)
    if m and m.group(1) in OPS:
        return _signature('operator' + OPS[m.group(1)], m.group(2), 'oper')
    if re.match(r'__[\dQt]', s):
        try:
            return _signature('', s[2:], 'ctor')
        except Bad:
            pass
    i = s.find('__', len(s) - len(s.lstrip('_')) or 1)
    while i > 0:
        while s[i + 2:i + 3] == '_':
            i += 1
        try:
            if re.match(r'[CVS]*[\dQt]|F|H', s[i + 2:]):
                return _signature(s[:i], s[i + 2:])
        except Bad:
            pass
        i = s.find('__', i + 1)
    raise Bad


_cache = {}


def parse(name):
    """Name object of a mangled name, or None when it is not a mangled one."""
    if name not in _cache:
        try:
            r = _parse(name)
            r.mangled = name
        except (Bad, IndexError, RecursionError):
            r = None
        _cache[name] = r
    return _cache[name]


def demangle(name):
    r = parse(name)
    return str(r) if r else None


def looks_mangled(name):
    """True when a name that did not demangle should have (for the failure count)."""
    return bool(re.search(r'[A-Za-z0-9]__(F|H\d|[CSV]?(\d+[A-Za-z_]|Q\d|t\d))', name) or
                re.match(r'(_[$._]_|_vt[$.]|__\d|__t[if]\d|_GLOBAL_)', name))


def show_classes(images, only):
    import image as im
    seen = {}
    for nm in images:
        img = im.load(nm)
        vt = {}
        for s in img.symbols:
            n = parse(s.name)
            if not n or not n.cls or n.kind in ('typeinfo', 'typeinfo_func'):
                continue
            c = seen.setdefault(n.cls, {'f': {}, 's': {}, 'vt': {}, 'im': set()})
            c['im'].add(nm)
            if s.kind == 'import':
                continue
            if n.kind == 'vtable':
                c['vt'].setdefault(s.addr, (nm, s.addr))
            elif n.kind == 'static':
                c['s'][n.base] = (nm, s.addr)
            else:
                c['f'].setdefault(str(n), (nm, s.addr, s.kind))
    for k in sorted(seen):
        if only and k != only:
            continue
        c = seen[k]
        if not only:
            print('%-34s %3d functions %2d statics %s' % (k, len(c['f']), len(c['s']),
                                                          'virtual table' if c['vt'] else ''))
            continue
        print('class %s   (images: %s)' % (k, ' '.join(sorted(c['im'])[:12]) + (' ...' if len(c['im']) > 12 else '')))
        for f, (nm, a, kind) in sorted(c['f'].items(), key=lambda x: x[1]):
            print('  %s:0x%x %s%s' % (nm, a, f, '  [weak: inline or implicit]' if kind == 'weak' else ''))
        for f, (nm, a) in sorted(c['s'].items()):
            print('  %s:0x%x static %s' % (nm, a, f))
        for nm, a in list(c['vt'].values())[:1]:
            print('  %s:0x%x virtual table' % (nm, a))
            for i, t in enumerate(im.load(nm).vtable(a)):
                print('    [%d] +0x%x %s' % (i, 8 * i, t if isinstance(t, str) and not demangle(t) else
                                            demangle(t) if isinstance(t, str) else hex(t)))
    if not only:
        print('%d classes, %d with a virtual table' % (len(seen), sum(bool(c['vt']) for c in seen.values())))


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return
    if a[0] in ('--classes', '--check'):
        import image as im
        names = ['main']
        if '--image' in a:
            i = a.index('--image')
            names = im.names() if a[i + 1] == 'all' else [a[i + 1]]
            del a[i:i + 2]
        if a[0] == '--classes':
            return show_classes(names, a[1] if len(a) > 1 else None)
        allsym = {s.name for n in im.names() for s in im.load(n).symbols if s.name}
        ok = [n for n in allsym if parse(n)]
        bad = sorted(n for n in allsym if not parse(n) and looks_mangled(n))
        print('%d distinct names: %d demangled, %d plain C names, %d failures' %
              (len(allsym), len(ok), len(allsym) - len(ok) - len(bad), len(bad)))
        for n in bad[:40]:
            print('  ' + n)
        return
    if a[0] == '-':
        for line in sys.stdin:
            sys.stdout.write(re.sub(r'[\w$.]+', lambda m: demangle(m.group()) or m.group(), line))
        return
    for n in a:
        print(demangle(n) or n)


if __name__ == '__main__':
    main(sys.argv[1:])
