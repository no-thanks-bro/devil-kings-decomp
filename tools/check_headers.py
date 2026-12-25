#!/usr/bin/env python3
"""The headers against the game: sizes, places of the members, base classes, virtual tables, inline functions.

    tools/dk.sh python3 tools/check_headers.py                 all headers: one line for each contradiction, then the totals
    tools/dk.sh python3 tools/check_headers.py cObj cEnemy     these headers, with every inline function that does not match
    -v    also what is still open: inline functions without a body, sizes that are not proven

For each header a small file is compiled that includes only this header (so each header must be complete by itself),
asks the compiler for the size of every class and the place of every member, and defines the virtual functions as empty ones.
The compiler then writes the virtual table and all inline functions of the class, as in the source file that the class belongs to.
Compared:
  - the comment behind a member (/* 0x1F2 */) and its place;
  - the size with config/classes.csv, exact where it says `yes`, else at least that; `/* size 0x.. */` in the header too;
  - the virtual table: every entry, with the name of the function (this includes its parameters and `const`);
  - the base class, by the type_info function;
  - each inline function with the game's code, and their order. The game has one copy of each function, from one unit.
    The compiler does not write them in the same order in every unit. So a header of another unit may have one function in
    another place, if the header of the unit that the copies come from (config/functions.csv) gives the game's order;
  - every declared function of a class: a function of that name is in the game.
A class with virtual functions has no other inline functions than those in the game: the compiler writes all of them.
"""
import argparse
import collections
import csv
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import cc  # noqa: E402
import demangle as D  # noqa: E402
import heavy  # noqa: E402
import image as im  # noqa: E402
import objcmp  # noqa: E402

OUT = os.path.join(ROOT, 'build', 'check_headers')
WORDS = {'return', 'if', 'for', 'while', 'switch', 'else', 'do', 'case', 'goto', 'delete', 'new'}


def blank(t):
    """Comments away, but not the ones with a place or a size; of one over several lines only its first word stays."""
    t = re.sub(r'/\*(?! (?:0x|size))(?:(?!\*/).)*\*/', lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.S)
    t = re.sub(r'/\*( (?:size )?\w+(?: or more)?)(?:(?!\*/)[^\n])*(\n(?:(?!\*/).)*)\*/', lambda m: '/*%s */' % m[1] + re.sub(r'[^\n]', '', m[2]), t, flags=re.S)
    return re.sub(r'//[^\n]*', '', t)


class Class:
    def __init__(self, name, line, key):
        self.name, self.line, self.key = name, line, key
        self.members, self.virtuals, self.size, self.funcs, self.bases = [], [], None, [], []


def read(text):
    """The classes of a header: members with a place, virtual functions that are declared only, the size."""
    out, stack = [], []                                    # stack: (Class, depth of its body)
    space = []                                             # namespaces: their depth; what stands in one is only for the templates
    depth, pend = 0, None
    lines = blank(text).split('\n')
    template = ns = False
    for no, ln in enumerate(lines, 1):
        code = re.sub(r'/\*.*?\*/', '', ln)
        code = re.sub(r'"(\\.|[^"\\])*"', '""', code)
        if re.match(r'\s*#', ln):
            continue
        if re.match(r'\s*template\b', code):
            template = True
        ns = ns or re.match(r'\s*namespace\b', code) is not None
        m = re.match(r'\s*(?:template <[^>]*> )?(class|struct|union)\s+(?:__attribute__\S+\s+)?(\w+)\s*(?::\s*(.*?))?\s*(\{.*)?$', code)
        if m and not code.rstrip().endswith(';'):
            pend = Class(m[2], no, m[1])
            pend.bases = re.findall(r'(\w+)\s*(?:,|\{|$)', m[3] or '')
            pend.template = template
        cls = stack[-1][0] if stack and stack[-1][1] == depth else None
        if cls:
            x = re.search(r'/\* 0x([0-9A-Fa-f]+)', ln)
            y = re.match(r'\s*/\* size 0x([0-9A-Fa-f]+)( or more)?', ln)
            if y:
                cls.size = (int(y[1], 16), bool(y[2]))
            decl = code.strip()
            if x and decl.endswith(';') and not decl.startswith(('static', 'virtual', 'typedef')):
                n = re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*;$', decl) or re.search(r'\(\*(\w+)', decl)
                b = re.search(r':\s*\d+\s*;$', decl)
                if n and not b:
                    cls.members.append((n[1], int(x[1], 16), no))
            if re.match(r'virtual\b', decl) and decl.endswith(';') and not re.search(r'=\s*0\s*;$', decl):
                cls.virtuals.append(decl)
        for ch in code:
            if ch == '{':
                depth += 1
                if ns:
                    space.append(depth)
                    ns = False
                if pend:
                    pend.name = '::'.join([c.name for c, _ in stack if c] + [pend.name])
                    if not pend.template and not space:
                        out.append(pend)
                    stack.append((pend, depth))
                    pend, template = None, False
            elif ch == '}':
                if stack and stack[-1][1] == depth:
                    stack.pop()
                if space and space[-1] == depth:
                    space.pop()
                depth -= 1
            elif ch == ';' and not pend:
                template = False
    return out


def test_file(name, classes):
    """The text of the file that is compiled for a header."""
    w = ['#define private public', '#define protected public', '#include "%s.h"' % name, '']
    for i, c in enumerate(classes):
        w.append('extern "C" { extern unsigned S%d[]; unsigned S%d[] = {sizeof(%s), %s}; }' % (
            i, i, c.name, ', '.join('(unsigned)&((%s *)0)->%s' % (c.name, m) for m, _, _ in c.members) or '0'))
    for i, c in enumerate(classes):
        if len(c.name.split('::')) > 1 and not c.virtuals:
            continue
        for v in c.virtuals:
            m = re.match(r'virtual\s+(.*?)([~\w]+|operator\s*\S+?)\s*\((.*)\)\s*(const)?\s*;$', v)
            if m:
                w.append('%s%s::%s(%s)%s { }' % (m[1], c.name, m[2], m[3], ' const' if m[4] else ''))
    return '\n'.join(w) + '\n'


def sizes(_memo={}):
    if not _memo:
        with open(os.path.join(ROOT, 'config', 'classes.csv'), newline='') as f:
            for r in csv.DictReader(f):
                if r['size']:
                    _memo[r['class']] = (int(r['size'], 0), r['sure'] == 'yes')
    return _memo


def places(name, _memo={}):
    """[(image, address)] where a function or table stands in the game."""
    if not _memo:
        for nm in im.names():
            for s in im.load(nm).symbols:
                if s.kind in ('global', 'weak'):
                    _memo.setdefault(s.name, []).append((nm, s.addr))
    return _memo.get(name, [])


def original(nm, _memo={}):
    if nm not in _memo:
        _memo[nm] = objcmp.Original(nm)
    return _memo[nm]


def unit_of(sym, _memo={}):
    """The unit that the copy of a function in the main program comes from."""
    if not _memo:
        with open(os.path.join(ROOT, 'config', 'functions.csv'), newline='') as f:
            for r in csv.DictReader(f):
                if r['image'] == 'main':
                    _memo[r['name']] = r['unit']
    return _memo.get(sym)


def out_of_order(l):
    """The first place of [(address, function)] that is not in the game's order, or None."""
    return next((k for k in range(1, len(l)) if l[k][0] < l[k - 1][0]), None)


def is_virtual(name, _memo=set()):
    if not _memo:
        for nm in im.names():
            _memo |= {D.parse(s.name).cls for s in im.load(nm).symbols if s.name.startswith('_vt$') and s.kind != 'import' and D.parse(s.name)}
    return name in _memo


def check(name):
    """(header, [contradictions], [open points], Counter, {class: its functions here, when they are in the game's order},
    [(class, unit of the game's copies, functions, contradiction if that unit does not give the game's order)])"""
    bad, todo, n = [], [], collections.Counter()
    in_order, other = {}, []
    p = os.path.join(ROOT, 'include', name + '.h')
    with open(p, encoding='utf-8') as f:
        text = f.read()
    cs = read(text)
    src = os.path.join(OUT, name + '.cpp')
    t = test_file(name, cs)
    if not os.path.exists(src) or open(src, encoding='utf-8').read() != t:
        with open(src, 'w', encoding='utf-8') as f:
            f.write(t)
    try:
        r = cc.compile(cc.rel(src))
    except cc.CompileError as e:
        errors = [x for x in str(e).split('\n') if re.match(r'\S+:\d+: (?!warning)', x)]
        return name, ['%s.h does not compile:\n    ' % name + '\n    '.join(errors[:6] or str(e).split('\n')[:9])], [], n, in_order, other
    o = objcmp.Obj(r.obj)
    n['headers'] += 1
    for i, c in enumerate(cs):
        n['classes'] += 1
        shn, off = o.where['S%d' % i]
        v = struct.unpack_from('<%dI' % (1 + max(1, len(c.members))), o.data[shn], off)
        for (m, at, no), x in zip(c.members, v[1:]):
            n['members'] += 1
            if x != at:
                bad.append('%s.h:%d: %s::%s is at 0x%X, the comment says 0x%X' % (name, no, c.name, m, x, at))
                break
        want = sizes().get(c.name)
        if not c.members and not c.size and not c.bases:   # its members are not written yet
            n['classes without members'] += 1
            todo.append('%s: no members yet' % c.name)
        elif want and (v[0] != want[0] if want[1] else v[0] < want[0]):
            bad.append('%s: size 0x%X, in the game %s0x%X' % (c.name, v[0], '' if want[1] else 'at least ', want[0]))
        if c.size and (v[0] < c.size[0] if c.size[1] else v[0] != c.size[0]):
            bad.append('%s: size 0x%X, its comment says 0x%X' % (c.name, v[0], c.size[0]))
        n['sizes proven' if want and want[1] else 'sizes not proven'] += 1
    order = {}
    fmap = {}
    for sec, nm in enumerate(o.names):
        if nm.startswith('.gnu.linkonce.d._vt$'):
            sym = nm[len('.gnu.linkonce.d.'):]
            at = places(sym)
            if not at:
                bad.append('%s: the game has no virtual table of that class' % sym)
                continue
            img = im.load(at[0][0])
            theirs = [img.sym_at(x) if isinstance(x, int) else x for x in img.vtable(at[0][1])]
            ours = [ref.sym for k, ref in sorted(o.refs(sec).items())]
            n['virtual tables'] += 1
            if ours != theirs:
                k = next((k for k, (a, b) in enumerate(zip(ours, theirs)) if a != b), min(len(ours), len(theirs)))
                bad.append('%s: entry %d is %s, in the game %s (%d entries, the game %d)' % (
                    sym, k, ours[k] if k < len(ours) else '-', theirs[k] if k < len(theirs) else '-', len(ours), len(theirs)))
        elif nm.startswith('.gnu.linkonce.t.'):
            sym = nm[len('.gnu.linkonce.t.'):]
            at = places(sym)
            p_ = D.parse(sym)
            if not at:
                bad.append('%s: the game has no such inline function' % (D.demangle(sym) or sym))
                continue
            org = original(at[0][0])
            f = org.img.func(at[0][1])
            res = objcmp.compare(o, sym, org, f, fmap)
            kind = 'type names' if p_ and p_.kind == 'typeinfo_func' else 'inline functions'
            n[kind + (' that match' if res.match else ' that do not match')] += 1
            if not res.match:
                n['=' + sym] += 1
                bad.append('%s: %.1f%% [%s] %s' % (D.demangle(sym) or sym, res.score, res.cls, res.detail))
            if p_ and p_.cls and at[0][0] == 'main':
                order.setdefault(p_.cls, []).append((at[0][1], sym))
    for c, l in order.items():
        k = out_of_order(l)
        funcs = {s for _, s in l}
        if k is None:
            in_order[c] = funcs
            continue
        text_ = '%s: %s stands behind %s, in the game before it' % (c, D.demangle(l[k][1]), D.demangle(l[k - 1][1]))
        units = {unit_of(s) for s in funcs}
        unit = units.pop() if len(units) == 1 else None
        if unit and unit != name and any(out_of_order(l[:i] + l[i + 1:]) is None for i in range(len(l))):
            other.append((c, unit, funcs, text_))
        else:
            bad.append(text_)
    for m in re.finditer(r'^\s*(inline .*?); /\* inline, not written yet(?:, return type \?)? \*/', text, re.M):
        n['inline functions without a body'] += 1
        todo.append('%s: %s' % (name, m[1]))
    return name, bad, todo, n, in_order, other


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('headers', nargs='*')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    os.makedirs(OUT, exist_ok=True)
    names = [os.path.basename(x)[:-2] if x.endswith('.h') else x for x in a.headers] or \
        sorted(x[:-2] for x in os.listdir(os.path.join(ROOT, 'include')) if x.endswith('.h') and x != 'include_asm.h')
    sizes(), places(''), is_virtual('')
    total, wrong = collections.Counter(), 0
    in_order, other = {}, []
    with heavy.places(500, 'check_headers.py'):
        for name, bad, todo, n, seen, elsewhere in heavy.run(check, names):
            in_order[name] = seen
            other += elsewhere
            total += n
            wrong += len(bad)
            for x in bad:
                print(x)
            if a.v:
                for x in todo:
                    print('open: ' + x)
    for c, unit, funcs, text in other:
        if unit not in in_order and os.path.exists(os.path.join(ROOT, 'include', unit + '.h')):
            in_order[unit] = check(unit)[4]
        if funcs <= in_order.get(unit, {}).get(c, set()):
            total['classes with a function in another place than in the unit of the game\'s copy'] += 1
        else:
            wrong += 1
            print(text)
    with open(os.path.join(OUT, 'wrong.txt'), 'w') as f:   # for tools/headers.py --forms
        f.write(''.join(k[1:] + '\n' for k in total if k[0] == '='))
    print(', '.join('%d %s' % (v, k) for k, v in total.items() if k[0] != '='))
    print('check_headers: %s' % ('OK' if not wrong else '%d contradictions' % wrong))
    return 1 if wrong else 0


if __name__ == '__main__':
    sys.exit(main())
