"""Reads a header that was written by hand into its pieces, so that tools/headers.py can add what is missing.

    h = Header(text)
    h.includes   ['"types.h"', '<new>']
    h.pieces     what stands between the classes: [(kind, name, text)], kind = type / extern / func / macro / other
    h.classes    {name: Class}: comment, bases, tail (`__attribute__` behind the body), types (nested), funcs, members
    a function   Func: base name, parameter types and names, return type, text of the body or None, the whole text, comment
    a member     Member: offset, type, name, array sizes, comment
"""
import re

KEYWORDS = {'const', 'unsigned', 'signed', 'int', 'char', 'short', 'long', 'float', 'double', 'void', 'bool', 'struct', 'class', 'enum', 'volatile',
            'u8', 's8', 'u16', 's16', 'u32', 's32', 'u64', 's64', 'f32', 'f64', 'u128'}


class Func:
    pass


class Member:
    pass


class Class:
    pass


def split_items(t):
    """The declarations of a piece of text, each with the comments before it and behind it on its last line."""
    out, i, n, start, depth, paren = [], 0, len(t), 0, 0, 0
    while i < n:
        c = t[i]
        if t.startswith('/*', i):
            i = t.index('*/', i) + 2
            continue
        if t.startswith('//', i):
            i = (t.find('\n', i) + n + 1) % (n + 1)
            continue
        if c == '"' or c == "'":
            j = i + 1
            while t[j] != c:
                j += 2 if t[j] == '\\' else 1
            i = j + 1
            continue
        if c == '#' and not t[start:i].strip() or c == '#' and t[:i].rsplit('\n', 1)[-1].strip() == '' and depth == 0 and paren == 0:
            j = i
            while True:
                j = t.find('\n', j)
                if j < 0:
                    j = n
                    break
                if t[j - 1] != '\\':
                    break
                j += 1
            out.append(t[start:j])
            i = start = j
            continue
        if c in '([':
            paren += 1
        elif c in ')]':
            paren -= 1
        elif c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
        end = False
        if c == ';' and depth == 0 and paren == 0:
            end = True
        elif c == '}' and depth == 0:                      # the end of a function; behind a type or a list follows a ;
            head = strip(t[start:i]).lstrip()
            end = not re.match(r'(typedef|struct|class|union|enum|template\s*<[^>]*>\s*(class|struct))\b[^()]*\{', head) and '=' not in head.split('{')[0]
        elif c == ':' and depth == 0 and paren == 0 and re.fullmatch(r'\s*(public|private|protected)\s*', strip(t[start:i])):
            end = True
        i += 1
        if end:
            j = t.find('\n', i)
            j = n if j < 0 else j
            rest = t[i:j]
            if re.fullmatch(r'\s*;?\s*(/\*.*?\*/)?\s*', rest) or rest.lstrip().startswith('/*') and '*/' not in rest:
                if '/*' in rest and '*/' not in rest:
                    j = t.index('*/', i) + 2
                i = j
            out.append(t[start:i])
            start = i
    if t[start:].strip():
        out.append(t[start:])
    return out


def strip(t):
    return re.sub(r'//[^\n]*', '', re.sub(r'/\*.*?\*/', '', t, flags=re.S))


def lead(item):
    """The comment that stands before a declaration."""
    m = re.match(r'\s*((?:/\*.*?\*/\s*)+)', item, re.S)
    return m[1].strip() if m else ''


def trail(item):
    m = re.search(r'[;}]\s*/\*\s*((?:(?!\*/).)*?)\s*\*/\s*$', item, re.S)
    return m[1] if m else ''


def split_args(t):
    out, d, cur = [], 0, ''
    for c in t:
        d += c in '(<[' and 1 or c in ')>]' and -1 or 0
        if c == ',' and d == 0:
            out.append(cur)
            cur = ''
        else:
            cur += c
    return [x.strip() for x in out + [cur] if x.strip() and x.strip() != 'void']


def param(t):
    """(type, name or '') of one parameter."""
    t = re.sub(r'\s*=.*$', '', t.strip())
    m = re.search(r'\(\s*([*&])\s*(\w*)\s*\)', t)
    if m:
        return norm(t[:m.start()] + '(' + m[1] + ')' + t[m.end():]), m[2]
    m = re.match(r'(.*?)(\w+)\s*((?:\[[^\]]*\])*)$', t, re.S)
    if m and m[2] not in KEYWORDS and m[1].strip() and m[1].strip() not in ('const', 'struct', 'class', 'enum', 'unsigned'):
        return norm(m[1] + ('*' if m[3] else '')), m[2]
    return norm(t), ''


def norm(t):
    """One spelling for a type, to compare two."""
    t = re.sub(r'\s+', ' ', t).strip()
    t = re.sub(r'\b(struct|class|enum) ', '', t)
    t = re.sub(r'\bMTX ?\*', 'f32 (*)[4][4]', t)
    t = re.sub(r'\bMTX\b', 'f32 (*)[4]', t)
    t = re.sub(r'\bVEC ?&', 'f32 (&)[4]', t)
    t = re.sub(r'\bs32\b', 'int', t)
    return re.sub(r'\s*([*&()\[\],])\s*', r'\1', t)


def read_func(item):
    code = strip(item).strip()
    m = re.match(r'(.*?)(operator\s*(?:new|delete)?\s*(?:\[\]|\(\)|[^\s\w(]+)?|~?\w+)\s*\(', code, re.S)
    # a type with brackets before the name: f32 (*getWMat2())[4]
    w = re.match(r'(.*?)\(\s*\*\s*(\w+)\s*\(', code, re.S)
    f = Func()
    if w and w[1].strip() and not re.search(r'[(){]', w[1]):
        m, f.wrap = w, True
    elif m:
        f.wrap = False
    else:
        return None
    i, d = m.end(), 1
    while d:
        d += {'(': 1, ')': -1}.get(code[i], 0)
        i += 1
    f.base = re.sub(r'\s+', ' ', m[2]).strip()
    f.params = [param(x) for x in split_args(code[m.end():i - 1])]
    rest = code[i:].strip()
    f.const = rest.startswith('const') or rest.startswith(')') and 'const' in rest.split('{')[0]
    f.pure = re.search(r'=\s*0\s*;$', rest) is not None
    r = m[1].strip()
    f.virtual = re.search(r'\bvirtual\b', r) is not None
    f.static = re.search(r'\bstatic\b', r) is not None
    f.ret = re.sub(r'\s+', ' ', re.sub(r'\b(virtual|static|inline|friend|extern)\b', '', r)).strip()
    if f.wrap:
        f.ret = 'MTX_ROWS'
    f.body = '{' in rest
    f.text, f.note, f.comment = item.strip('\n'), lead(item), trail(item)
    return f


def read_member(item):
    code = strip(item).strip()
    x = trail(item)
    m = re.match(r'0x([0-9A-Fa-f]+)(.*)$', x, re.S)
    k = re.match(r'(.*?)(\w+)\s*((?:\[[^\]]*\]\s*)*);$', code, re.S)
    p = re.match(r'(.*?\(\s*\*\s*)(\w+)(\s*\).*);$', code, re.S)
    if ':' in code and not p and re.search(r':\s*\d+\s*;$', code) or not (k or p):
        return None
    b = Member()
    if p and not (k and '(' not in k[1]):
        b.name, b.type, b.dims, b.decl = p[2], None, '', code
    else:
        b.name, b.type, b.dims, b.decl = k[2], re.sub(r'\s+', ' ', k[1]).strip(), k[3].replace(' ', ''), None
    o = re.match(r'field_0x([0-9a-fA-F]+)$', b.name)
    b.off = int(m[1], 16) if m else int(o[1], 16) if o else None
    b.note = m[2].strip(' :') if m else x
    b.lead = lead(item)
    b.pad = bool(o)
    return b


def read_class(item):
    code = strip(item).strip()
    m = re.match(r'(class|struct|union)\s+(\w+)\s*(?::([^{]*))?\{', code)
    if not m or not re.search(r'\}\s*(__attribute__\s*\(\(.*?\)\))?\s*;$', code, re.S):
        return None
    c = Class()
    c.kind, c.name, c.note, c.text = m[1], m[2], lead(item), item.strip('\n')
    c.bases = [x.split()[-1] for x in (m[3] or '').split(',') if x.strip()]
    a = item.index('{', len(item) - len(item.lstrip()) + len(c.note))
    b = item.rindex('}')
    c.tail = strip(item[b + 1:]).strip().rstrip(';').strip()
    c.types, c.funcs, c.members, c.rest = [], [], [], []
    for x in split_items(item[a + 1:b]):
        s = strip(x).strip()
        if not s:
            continue
        if re.fullmatch(r'(public|private|protected)\s*:', s):
            continue
        t = re.match(r'(?:typedef|(?:struct|class|union|enum)\s+\w+\s*;|(?:struct|class|union|enum)\b\s*(\w*)[^;()]*\{)', s)
        if t:
            c.types.append((t[1] or '', x.strip('\n')))
            continue
        f = read_func(x) if '(' in s and not re.match(r'[^{(]*\(\s*\*\s*\w+\s*(\[[^\]]*\])*\s*\)', s) or re.match(r'[^(]*\(\s*\*\s*\w+\s*\(', s) else None
        if f:
            c.funcs.append(f)
            continue
        k = read_member(x) if s.endswith(';') and not s.startswith(('static', 'friend', 'struct ' + '{')) else None
        if k and k.off is not None:
            c.members.append(k)
        else:
            c.rest.append(x.strip('\n'))
    return c


class Header:
    def __init__(self, text):
        self.includes, self.pieces, self.classes, self.ahead = [], [], {}, []
        self.top = []                                      # includes and the macros between them, in their order
        items = split_items(text)
        guard = next((m[1] for x in items for m in [re.match(r'#\s*ifndef\s+(\w+)', strip(x).strip())] if m), None)
        depth = 0
        for x in items:
            s = strip(x).strip()
            if not s:
                continue
            m = re.match(r'#\s*include\s*([<"].*?[>"])', s)
            if m:
                self.includes.append(m[1])
                self.top += [y[2] for y in self.pieces if y[0] == 'macro'] + ['#include ' + m[1]]
                self.pieces = [y for y in self.pieces if y[0] != 'macro']
                continue
            if s[0] == '#':
                k = re.match(r'#\s*(define|undef)\s+(\w+)', s)
                depth += 1 if re.match(r'#\s*if', s) else -1 if re.match(r'#\s*endif', s) else 0
                if re.match(r'#\s*(ifndef|define)\s+%s\b' % guard, s) or re.match(r'#\s*endif', s) and depth == 0:
                    continue
                self.pieces.append(('macro', k[2] if k else '', x.strip('\n')))
                continue
            c = read_class(x)
            if c:
                self.classes[c.name] = c
                self.pieces.append(('class', c.name, x.strip('\n')))
                continue
            m = re.match(r'(?:struct|class|union|enum)\s*(\w*)\s*(\{|;)', s)
            if m:
                if m[2] == '{':
                    self.pieces.append(('type', m[1], x.strip('\n')))
                else:
                    self.ahead.append((s.split()[0], m[1]))
                continue
            if re.match(r'(typedef|template)\b', s):
                self.pieces.append(('type', (re.findall(r'(\w+)(?:\[[^\]]*\])*\s*;$', s) or re.findall(r'(?:class|struct)\s+(\w+)\s*\{', s) or [''])[0], x.strip('\n')))
                continue
            m = re.match(r'extern\s+"C"\s*\{', s)
            if m:
                self.pieces.append(('func', ' '.join(re.findall(r'(\w+)\s*\(', s)), x.strip('\n')))
                continue
            if s.startswith('extern') and '(' not in s:
                self.pieces.append(('extern', re.sub(r'(\[[^\]]*\]|\s)*;$', '', s).split()[-1].lstrip('*&'), x.strip('\n')))
                continue
            f = read_func(x) if '(' in s else None
            self.pieces.append(('func' if f else 'other', f.base if f else '', x.strip('\n')))
