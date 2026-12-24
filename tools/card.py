#!/usr/bin/env python3
"""Everything about one function in one call, to start writing it.

    tools/dk.sh python3 tools/card.py FUNC      mangled or demangled name, address of main, r001:0x100, em10:NAME

  --skip asm,draft,...   leave parts out        --only asm,...   only these (the head line always comes)
  --lines N              length of the whole card (default 390)
  --fresh                compare all C units again first (else: what the last check found finished)
  --selftest             test the parts that need finished source, on a small made-up tree in build/

Parts, in this order:
  head      size, unit and neighbours in it, state in the source, arguments and return value (tools/abi.py),
            copies, siblings, the same function in a module built without optimisation (-O0)
  parked    head comment of a saved version, and what the leads file says about the function or its unit
  near      the three nearest finished functions with their source, also those that match in another working copy
  class     the declaration of its class, its size, bases and most used members as the code shows them (tools/classes.py)
  calls     its callees: declaration from the headers, else the name and what the code says it returns
  data      strings, constants and variables: how they are read or written, who else uses them
  callers   who calls it or points to it, and whether the result is read
  draft     m2c's C; one line instead when m2c cannot do the function (vector unit, 128-bit registers)
  asm       tools/funcasm.py; the end is cut when the card is full, the command for the rest is printed
"""
import collections
import csv
import glob
import json
import os
import re
import shutil
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import abi  # noqa: E402
import classes  # noqa: E402
import cppscan  # noqa: E402
import demangle as dm  # noqa: E402
import funcasm  # noqa: E402
import image as im  # noqa: E402
import inventory  # noqa: E402
import nearest  # noqa: E402
import refs  # noqa: E402
import similar  # noqa: E402

PARTS = 'parked near class calls data callers draft asm'.split()
WIDTH = {32: 's8', 33: 's16', 34: 's32', 35: 's32', 36: 'u8', 37: 'u16', 38: 's32', 39: 'u32', 49: 'f32', 55: 's64', 26: 's64', 27: 's64',
         30: '128 bit', 54: 'vector', 40: 's8', 41: 's16', 42: 's32', 43: 's32', 46: 's32', 57: 'f32', 63: 's64', 44: 's64', 45: 's64',
         31: '128 bit', 62: 'vector', 9: 'address', 8: 'address'}
O0 = ['em40', 'em41', 'em42', 'em43', 'em44', 'em45', 'em4e']
CMD = 'tools/dk.sh python3 tools/'


def table():
    """ref -> row of config/functions.csv."""
    with open(inventory.FCSV, newline='', encoding='utf-8') as f:
        return {'%s:%s' % (r['image'], r['addr']): r for r in csv.DictReader(f)}


def given_names():
    """ref -> name used in the source, for functions without a symbol (configure.py's manifest, config/symbols.csv)."""
    out = {}
    for u in cppscan.manifest():
        out.update({r: n for n, r in u.get('functions', {}).items()})
    p = os.path.join(cppscan.ROOT, 'config', 'symbols.csv')
    if os.path.exists(p):
        with open(p, newline='', encoding='utf-8') as f:
            out.update({'%s:0x%x' % (r['image'], int(r['addr'], 16)): r['name'] for r in csv.DictReader(f)})
    return out


def key(name):
    """(scope, bare name) and argument types of a symbol, as cppscan wants them."""
    n = dm.parse(name)
    return ((n.cls, re.sub(r'\s*(operator)\s*', r'\1', n.base)), n.args) if n and n.kind in ('func', 'oper', 'ctor', 'dtor') else (('', name), None)


def locate(img, f, names, unit=''):
    """The Item of a function in the source of its image: a definition, or the line that still includes its assembly."""
    name = names.get(f.ref) or f.name
    k, args = key(name)
    paths = sorted(cppscan.sources(img.name), key=lambda p: (os.path.splitext(os.path.basename(p))[0] != unit, p))
    group = paths[:1] if unit and paths and os.path.splitext(os.path.basename(paths[0]))[0] == unit else []
    for ps in ([group] if group else []) + [paths, cppscan.headers()]:
        got = cppscan.find([k, ('', name)], ps)
        x = cppscan.pick([i for i in got[k] if i.kind == 'def'], args)
        x = x or next((i for i in got[('', name)] if i.kind == 'asm'), None)
        if x:
            return x
    return None


def cut(lines, n, rest):
    return lines if len(lines) <= n else lines[:max(0, n - 1)] + ['    ... %d more lines: %s' % (len(lines) - max(0, n - 1), rest)]


def short(s, n):
    return s if len(s) <= n else s[:n - 3] + '...'


def counterpart(img, f):
    """The same function in a module that was built without optimisation: by name, else by its place between two
    functions that both modules name; the second only when the names it uses agree too."""
    if img.name == 'main' or img.name in O0 or inventory.kinds(img)[f.addr] == 'lib':
        return None
    uses = lambda i, g: collections.Counter(r[1] for a, r in ((a, i.reloc_at.get(a)) for a in range(g.addr, g.addr + g.size, 4))  # noqa: E731
                                            if r and isinstance(r[1], str))
    order = sorted((n for n in O0 if n in im.names()), key=lambda n: (n[-1] != img.name[-1], n))
    for n in order:
        o = im.load(n)
        if f.named and not f.name.startswith('_GLOBAL_'):
            g = o._fn.get(f.name)
            if g and g.named:
                return g, 'same name'
            continue
        i = next(i for i, x in enumerate(img.funcs) if x.addr == f.addr)
        lo = next((k for k in range(i - 1, -1, -1) if img.funcs[k].named and img.funcs[k].name in o._fn), None)
        hi = next((k for k in range(i + 1, len(img.funcs)) if img.funcs[k].named and img.funcs[k].name in o._fn), None)
        if lo is None and hi is None:
            continue
        p = [o._fa.index(o._fn[img.funcs[k].name].addr) if k is not None else None for k in (lo, hi)]
        if p[0] is None:
            lo, p[0] = -1, -1
        if hi is None or p[1] - p[0] != hi - lo:
            continue
        g = o.funcs[p[0] + i - lo]
        a, b = uses(img, f), uses(o, g)
        if a and sum((a & b).values()) >= 0.8 * sum(a.values()):
            return g, 'same place in the file, uses the same names'
    return None


def head(img, f, row, ref, names, fin, d):
    m = dm.parse(f.name)
    unit = (row or {}).get('unit', '')
    kind = {'ctor': 'constructor', 'dtor': 'destructor', 'oper': 'operator'}.get(m.kind if m else '', '')
    weak = any(s.kind == 'weak' for s in img.symbols if s.addr == f.addr and s.kind != 'import')
    out = ['== %s  %s' % (f.ref, f.demangled)]
    how = (kind or ('static member' if m and m.cls and abi.is_static(m) else 'member' if m and m.cls else 'function')) if f.named else \
        'no symbol: static, or never exported'
    out.append('   symbol %s; %d bytes, %d instructions; %s%s' % (f.name, f.size, f.size // 4, how, ', weak: inline or implicit' if weak else ''))
    x = locate(img, f, names, unit)
    state = 'C in %s:%d-%d%s' % (x.path, x.first, x.last, ', finished' if ref in fin else ', not finished') if x and x.kind == 'def' else \
        'still assembly, %s:%d' % (x.path, x.first) if x else 'finished' if ref in fin else 'not in the source yet'
    near = ''
    if unit and f.image == 'main':
        import units
        u = next((u for u in units.load() if u['unit'] == unit), None)
        if u:
            i = next(i for i, g in enumerate(u['funcs']) if g.addr == f.addr)
            near = ' (its name is a guess)' if u['name_from'] == 'guess' else ''
            near += ', function %d of %d' % (i + 1, len(u['funcs']))
            near += ', after %s' % short(u['funcs'][i - 1].demangled, 50) if i else ''
            near += ', before %s' % short(u['funcs'][i + 1].demangled, 50) if i + 1 < len(u['funcs']) else ''
    elif f.image != 'main':
        i = next(i for i, g in enumerate(img.funcs) if g.addr == f.addr)
        near = ', '.join([''] + ['%s %s %s' % (w, g.ref, short(g.demangled, 40)) for w, g in (
            ('after', img.funcs[i - 1] if i else None), ('before', img.funcs[i + 1] if i + 1 < len(img.funcs) else None)) if g])
    out.append('   %s%s; %s' % ('unit ' + unit if unit else 'image ' + f.image, near, state))
    g, t = abi.given(f), abi.takes(img, f)
    text = '%d integer/pointer, %d float%s' % (t.ints, t.floats, ', then variable ones' if t.fixed is not None else '')
    if g and '...' not in (m.args or []) and (t.ints > g.ints or t.floats > g.floats):
        text += ' (MORE than its name says: a class returned by value takes a0, or a variable is used without a value)'
    o = counterpart(img, f)
    if not o and ref != f.ref and ref[:4] != 'main':
        q = im.find(ref)
        o = counterpart(im.load(q.image), q)
    r, n, k = abi.settled(img, f)
    if r == 'maybe' and o:
        r = abi.settled(im.load(o[0].image), o[0])[0]
    own = abi.returns(img, f)
    why = {'int': 'v0 is set for the caller', 'float': 'f0 is set for the caller', 'void': 'neither v0 nor f0 is set for a caller',
           'maybe': 'its own code leaves it open (v0 holds the result of the last call or of a branch slot)'}[own]
    out.append('   argument registers read: %s; returns %s: %s, %s' % (
        text, {'int': 'an integer or pointer', 'float': 'a float', 'void': 'nothing', 'maybe': 'perhaps nothing (as in the draft)'}[r], why,
        'read by %d of %d calls' % (k, n) if n else 'no direct call seen'))
    if ref != f.ref:
        out.append('   the same code as %s%s' % (ref, ', with other names or addresses in it: write both alike' if ref.split(':')[0] == f.image else ''))
    c = []
    for n in im.names() if d['copies'].get(ref) else ():
        same = [a for a, r in inventory.module_functions(n) if r == ref and (n, a) != (f.image, f.addr)]
        c += ['%s:0x%x' % (n, a) for a in same] if n == f.image else [n] * bool(same)
    if c:
        out.append('   copies in: ' + short(' '.join(c), 200))
    if o:
        out.append('   NOT OPTIMISED (-O0) in %s (%s), %d instructions: every variable and inline function shows; %sfuncasm.py %s --draft' % (
            o[0].ref, o[1], o[0].size // 4, CMD, o[0].ref))
    return out, unit, r


def parked(f, names, unit):
    out, base = [], key(names.get(f.ref) or f.name)[0]
    stems = {f.name, names.get(f.ref), '%s_%s' % (f.image, f.name), '::'.join(x for x in base if x), '%s_0x%x' % (f.image, f.addr),
             f.demangled.split('(')[0].replace('::', '_')} - {None}
    if len(base[1]) > 4 and not base[0]:
        stems.add(base[1])
    for p in glob.glob(os.path.join(cppscan.ROOT, 'process', 'parked', '**', '*.c*'), recursive=True):
        folder = os.path.basename(os.path.dirname(p))
        if os.path.splitext(os.path.basename(p))[0] not in stems or f.name.startswith('func_') and folder not in (unit, f.image, 'parked'):
            continue
        with open(p, encoding='utf-8') as h:
            t = h.read()
        m = re.match(r'\s*(/\*.*?\*/|(?:[ \t]*//[^\n]*\n)+)', t, re.S)
        rel = os.path.relpath(p, cppscan.ROOT).replace(os.sep, '/')
        out += ['saved version: ' + rel] + cut((m.group(1) if m else '(no head comment)').strip().split('\n'), 25, rel)
    words = [w for w in {f.name, f.ref, '::'.join(x for x in base if x)} if len(w) > 3]
    rx = re.compile(r'(?<![\w:])(%s)(?!\w)' % '|'.join(map(re.escape, words)))
    for p in sorted(glob.glob(os.path.join(cppscan.ROOT, 'process', 'leads', '*.md'))):
        rel = 'process/leads/' + os.path.basename(p)
        own = unit and os.path.basename(p)[:-3] == unit.split('/')[-1]           # the file of its own unit: every line
        with open(p, encoding='utf-8') as h:
            hit = [short(x.strip(), 300) for x in h if x.strip() and not x.startswith('#') and (own or rx.search(x))]
        out += cut(['lead: ' + x for x in hit], 12, rel)
    return out


def near(f, ref, names, fin, tab, d, room, far):
    """The nearest finished functions by opcodes; when fewer than three are similar, finished ones of the same class or unit.
    far: what matches in other working copies (similar.shared())."""
    if not fin and not far:
        return ['none: no function is finished yet'], []
    from Levenshtein import ratio
    pos = {x[0]: i for i, x in enumerate(d['fs'])}
    s, unit, cls = d['ops'][pos[ref]] if ref in pos else '', tab.get(ref, {}).get('unit'), getattr(dm.parse(f.name), 'cls', '')
    best = sorted(((ratio(s, d['ops'][pos[r]], score_cutoff=0.6), r) for r in [*fin, *far] if r in pos and r != ref), key=lambda x: (-x[0], x[1]))
    pick = [(r, '%.2f of the opcodes' % v) for v, r in best if v][:3]
    if len(pick) < 3:
        def close(r):
            n = dm.parse(tab[r]['name'])
            a = 'same class' if cls and n and n.cls == cls else 'same unit' if unit and tab[r]['unit'] == unit else ''
            return (a != 'same class', abs(int(tab[r]['addr'], 16) - f.addr)), r, a + ', not similar'
        more = sorted(c for c in (close(r) for r in fin if r in tab and r != ref and r not in [p[0] for p in pick]) if c[2][0] == 's')
        pick += [(r, w) for _, r, w in more[:3 - len(pick)]]
    out = []
    for i, (r, why) in enumerate(pick):
        g = im.find(r)
        if r in far:
            where, text = similar.text_of(r, far[r])
            out.append('-- %s  %s  (%s)  %s' % (r, short(g.demangled, 90), why, where))
            out += cut(text.strip('\n').split('\n'), max(12, (room - len(out)) // (len(pick) - i)), '%ssimilar.py %s --text' % (CMD, f.ref))
            continue
        x = locate(im.load(g.image), g, names, tab.get(r, {}).get('unit', ''))
        out.append('-- %s  %s  (%s)%s' % (r, short(g.demangled, 90), why, '  %s:%d' % (x.path, x.first) if x else ''))
        lim = max(12, (room - len(out)) // (len(pick) - i))
        out += cut(x.text.split('\n'), lim, '%s:%d-%d' % (x.path, x.first, x.last)) if x and x.kind == 'def' else ['   (its source was not found)']
    left = [(v, d['fs'][j][0]) for v, j in (d['near'][pos[ref]] if ref in pos else ()) if v >= 0.85 and d['fs'][j][0] not in fin and d['fs'][j][0] not in far]
    return out or ['none is similar, and none of its class or unit is finished'], left


def variables(img, f):
    """target -> {how: set of types}, for everything that is no call; and the calls in order."""
    var, calls = collections.OrderedDict(), collections.OrderedDict()
    inner = {t for a, (t, n) in img.tables.items() if f.addr <= a < f.addr + f.size}
    for a in range(f.addr, f.addr + f.size, 4):
        r = img.reloc_at.get(a)
        if not r or r[0] == 1 or isinstance(r[1], int) and (f.addr < r[1] < f.addr + f.size or r[1] in inner):
            continue
        op = img.word(a) >> 26
        if r[0] == 2:
            calls[r[1]] = calls.get(r[1], 0) + 1
            continue
        how = 'written' if op in im.STORES else 'read' if op in im.LOADS else 'address'
        var.setdefault((r[1], r[2]), collections.OrderedDict()).setdefault(how, []).append(WIDTH.get(op, '?'))
    return var, calls


def declared(keys):
    """{(scope, name): [items]} from the headers."""
    ps = cppscan.headers()
    return cppscan.find(keys, ps) if ps else {k: [] for k in keys}


def one_line(x):
    t = re.sub(r'/\*.*?\*/|//[^\n]*', '', x.text, flags=re.S)
    return short(' '.join(t.split('{')[0].split()).rstrip(' ;') + (';' if x.kind == 'decl' else ' { inline }'), 150) + '  // %s:%d' % (x.path, x.last)


def call_part(img, f, calls, names, fin):
    out, dec = [], declared([key(names.get(c[1].ref, c[1].name) if c else t)[0] for c, t in ((abi.callee(img, t), t) for t in calls)])
    ret = {'int': 'returns an integer or pointer', 'float': 'returns a float', 'void': 'returns nothing', 'maybe': 'return value open'}
    for t, n in calls.items():
        c = abi.callee(img, t)
        name = names.get(c[1].ref, c[1].name) if c else t
        if not isinstance(name, str):
            name = 'func_%08X' % name
        k, args = key(name)
        x = cppscan.pick(dec.get(k, []), args) or (dec.get(k) or [None])[0]
        times = ' x%d' % n if n > 1 else ''
        if x:
            out.append('%s%s' % (one_line(x), times))
            continue
        p = dm.parse(name)
        s = '%-60s %s' % (short(str(p) if p else name, 110) + times, c[1].ref if c else '(another module)')
        if c:
            g = abi.given(c[1])
            w = abi.takes(*c)
            s += ', %d bytes, %s%s%s' % (c[1].size, ret[abi.returns(*c)], '' if g else ', takes %d integer, %d float' % (w.ints, w.floats) +
                                         (', ...' if w.fixed is not None else ''), ', static' if p and p.cls and abi.is_static(p) else '')
            s += ', finished' if c[1].ref in fin else ''
        out.append(s)
    m, vt = dm.parse(f.name), {}
    lw = {}
    for a in range(f.addr, f.addr + f.size, 4):            # calls through a table: lw rx, off(table); jalr rx
        w = img.word(a)
        if w >> 26 == 0 and w & 63 == 9 and (w >> 21) & 31 in lw:
            vt[lw[(w >> 21) & 31]] = vt.get(lw[(w >> 21) & 31], 0) + 1
        if im.dest(w):
            lw.pop(im.dest(w), None)
        if w >> 26 == 35 and (w & 7) == 4 and not img.reloc_at.get(a) and (w >> 21) & 31 != 29:
            lw[(w >> 16) & 31] = w & 0xFFFF
    tab = None
    if m and m.cls and vt:
        for i in (img, im.load('main')):
            s = next((s for s in i.symbols if s.addr and s.kind != 'import' and s.name.startswith('_vt') and getattr(dm.parse(s.name), 'cls', '') == m.cls), None)
            if s:
                tab = i.vtable(s.addr)
                break
    for o, n in sorted(vt.items()):
        e = tab[o // 8] if tab and o // 8 < len(tab) else None
        out.append('virtual (or through a pointer at +0x%x): entry %d of the table%s%s' % (
            o, o // 8, ' x%d' % n if n > 1 else '', '; if the object is a %s: %s' % (m.cls, dm.demangle(e) or e) if isinstance(e, str) else ''))
    return out or ['calls nothing']


def data_part(img, f, var):
    idx = refs.index()
    m = im.load('main')
    loc = refs.local_index(img)
    keys = {}
    for (t, add) in var:
        n = t if isinstance(t, str) else img.sym_at(t)
        if n:
            p = dm.parse(n)
            keys[t] = (p.cls, p.base) if p and p.kind == 'static' else ('', n)
    dec, out = declared(list(set(keys.values()))), []
    for (t, add), hs in var.items():
        i, a = (img, t) if isinstance(t, int) else (m, m._sn[t].addr) if t in m._sn else (None, None)
        n = t if isinstance(t, str) else img.label(t)
        lab = (dm.demangle(n) or n) + ('+0x%x' % add if add else '')
        if i and i.in_func(a):
            g = i.func(a)
            out.append('address of the function %s  %s' % (short(lab, 80), g.ref if g else ''))
            continue
        s = i.cstring(a) if i else None
        if s and len(s) > 1 and list(hs) == ['address'] and not i.sym_at(a):
            out.append('string  %s' % short(json.dumps(s, ensure_ascii=False), 140))
            continue
        w = ', '.join('%s%s' % (h, '' if h == 'address' else ' as ' + '/'.join(dict.fromkeys(v))) for h, v in hs.items())
        w = w.replace('address', 'address taken')
        types = {x for v in hs.values() for x in v}
        sec = i.section(a) if i else None
        if a is not None and sec in ('.rodata', '.data', '.sdata', '.lit4') and types <= {'f32', 's32', 'u8', 's8', 's16', 'u16'} and i.word(a) and not i.reloc_at.get(a):
            w += ', at the start %s' % (funcasm.fl(i.word(a)) if 'f32' in types else i.read(a, 1)[0] if types <= {'u8', 's8'} else
                                        struct.unpack('<h', i.read(a, 2))[0] if types <= {'s16', 'u16'} else hex(i.word(a)))
        if lab.find('+0x') > 0 and i:
            lab = 'D_%08X (%s)' % (a, lab)
        if a is not None and not i.sym_at(a) and sec in ('.rodata', '.data', '.sdata') and 'address' in types:
            w += ', starts with ' + ' '.join(short(i.label(i.reloc_at[x][1]), 40) if x in i.reloc_at and isinstance(i.reloc_at[x][1], int) else
                                             '0x%x' % i.word(x) for x in range(a & ~3, a + 16, 4))
        us = [x[:2] for x in idx['idx'].get(a, [])] if i is m else [(img.name, x[0]) for x in loc.get(a, [])]
        other = sum(n != f.image or not f.addr <= x < f.addr + f.size for n, x in us)
        x = next(iter(dec.get(keys.get(t), [])), None)
        lab = lab if lab[:2] != '0x' else 'D_%08X' % a
        out.append('%-34s %s%s; %s; %s' % (lab, 'main ' if i is m and img is not m else '', sec if i else '(another module)', w,
                                           '%d other uses' % other if other else 'only used here' if i else 'imported'))
        if x and x.kind in ('decl', 'def'):
            out.append('    ' + one_line(x))
    return out or ['uses none']


def caller_part(img, f):
    idx, grp = refs.index(), collections.OrderedDict()
    ref = lambda n, g: '%s:0x%x' % (n, g.addr)             # noqa: E731
    for n, a, how in sorted(abi.callers(img, f), key=lambda x: (x[0] != f.image, x[0], x[1])):
        i = im.load(n)
        g = i.in_func(a)
        grp.setdefault(ref(n, g) if g else '%s:0x%x' % (n, a), (i, g, []))[2].append((a, how))
    if f.named and img.name != 'main':
        for n, a in idx['missing'].get(f.name, ()):
            if n != img.name:
                g = im.load(n).in_func(a)
                grp.setdefault(ref(n, g) if g else '%s:0x%x' % (n, a), (im.load(n), g, []))[2].append((a, 'call' if g else 'pointer'))
    out = []
    for r, (i, g, us) in list(grp.items())[:14]:
        if g:
            read = sum(bool(abi.read_after(i, g, a)) for a, how in us if how == 'call')
            c = idx['copies'].get(r, 0)
            out.append('%-15s %-70s %s%s%s%s' % (r, short(g.demangled, 70), us[0][1], ' x%d' % len(us) if len(us) > 1 else '',
                                                 ', reads the result' if read else '', '  (+%d copies)' % c if c else ''))
        else:
            a = us[0][0]
            k = max((s.addr for s in i.symbols if s.addr and s.addr <= a and s.name.startswith('_vt') and s.kind != 'import'), default=None)
            t = 'pointer in the data at ' + i.label(a)
            if k is not None and a < k + 8 * len(i.vtable(k)):
                t = '%s, entry %d (+0x%x)' % (dm.demangle(i.sym_at(k)) or i.sym_at(k), (a - k) // 8, a - k)
            out.append('%-15s %s' % (r, t))
    if len(grp) > 14:
        out.append('... %d more: %srefs.py %s' % (len(grp) - 14, CMD, f.ref))
    return out or ['none found: called only through pointers, or not at all']


def vector_code(img, f):
    return sum(inventory.is_vu0(img.word(a)) for a in range(f.addr, f.addr + f.size, 4))


def draft_part(img, f, run):
    if not run:
        return ['none: %d of the %d instructions are for the vector unit, which m2c does not know; the draft with holes: %sfuncasm.py %s --draft' % (
            vector_code(img, f), f.size // 4, CMD, f.ref)]
    text, bad = funcasm.draft_end(img, f, run)
    if not bad:
        return text.strip('\n').split('\n')
    c = list(dict.fromkeys(b.split(': ')[1].split()[0] for b in bad if b.startswith('unknown')))
    other = list(dict.fromkeys(b for b in bad if not b.startswith('unknown')))
    return ['none: m2c fails (%s); the draft with holes: %sfuncasm.py %s --draft' % (
        '; '.join(['unknown: ' + ' '.join(c[:6]) + (' ... (%d different)' % len(c) if len(c) > 6 else '')] * bool(c) + other[:2]), CMD, f.ref)]


def asm_part(img, f):
    out = funcasm.render(img, f).split('\n')
    return [x[4:] if x[:4] == '    ' else x for x in out[1:] if x.strip() and not re.match(r'\s*\.(set|globl|type|size)\b|%s:$' % re.escape(f.name), x)]


def card(x, parts, room, fresh=False):
    f = im.find(x)
    if not f:
        sys.exit('card.py: no function ' + x + nearest.hint(x))
    img, tab, d = im.load(f.image), table(), similar.index()
    d['copies'] = refs.index()['copies']
    ref = similar.first_copy(f)
    row, names, fin = tab.get(f.ref) or tab.get(ref), given_names(), similar.done(cppscan.ROOT, fresh)
    out, unit, ret = head(img, f, row, ref, names, fin, d)
    # abi.py must not work on two functions at the same time: the draft gets its declarations here, m2c runs beside the rest
    run = funcasm.draft_start(img, f, 'void' if ret == 'maybe' else ret) if 'draft' in parts and not vector_code(img, f) else None
    var, calls = variables(img, f)
    m = dm.parse(f.name)

    def part(title, lines, n=None, rest=''):
        out.extend(['', '== ' + title] + (cut(lines, n, rest) if n else lines))
    if 'parked' in parts:
        p = parked(f, names, unit)
        if p:
            part('saved work', p)
    if 'near' in parts:
        lines, left = near(f, ref, names, fin, tab, d, 120, similar.shared(fin))
        part('nearest finished functions', lines)
        if left:
            out.append('not finished yet, at least 0.85 like it: ' + ', '.join('%s (%.2f)' % (r, v) for v, r in left[:6]))
    if 'class' in parts and m and m.cls and m.kind != 'vtable':
        sc, _, b = m.cls.rpartition('::')
        c = next((x for x in declared([(sc, b)])[(sc, b)] if x.kind == 'class'), None)
        part('class ' + m.cls + ('  %s:%d' % (c.path, c.first) if c else ''),
             c.text.split('\n') if c else ['not declared in the headers yet; its functions: %sdemangle.py --classes %s' % (CMD, m.cls)], 60,
             '%s:%d-%d' % (c.path, c.first, c.last) if c else '')
        out.extend(classes.brief(m.cls) + ['more: %sclasses.py %s' % (CMD, m.cls)])
    if 'calls' in parts:
        part('calls', call_part(img, f, calls, names, fin), 45, '%srefs.py %s --from' % (CMD, f.ref))
    if 'data' in parts:
        part('data', data_part(img, f, var), 45, '%srefs.py %s --from' % (CMD, f.ref))
    if 'callers' in parts:
        part('callers', caller_part(img, f))
    asm = asm_part(img, f) if 'asm' in parts else []
    if 'draft' in parts:
        lines = draft_part(img, f, run)
        left = room - len(out) - 4
        part('draft by m2c (unk408 = offset 0x408)' if len(lines) > 1 else 'draft', lines,
             max(1, left - len(asm), left * 6 // 10), '%sfuncasm.py %s --draft' % (CMD, f.ref))
    if asm:
        n = max(10, room - len(out) - 2)
        part('asm', asm, n, '%sfuncasm.py %s | sed -n "%d,\\$p"' % (CMD, f.ref, n + 6))
    return out


def selftest():
    """A made-up tree: a header, one C++ unit with finished functions, a saved version, a lead."""
    top = os.path.join(im.ROOT, 'build', 'card_test')
    shutil.rmtree(top, ignore_errors=True)
    files = {
        'include/em_wep.h': 'class cModel;\n// A weapon in the hand of an enemy.\nclass cEmWep : public cEm {\npublic:\n    void setYarareCube(float x, float y, float z, tagVec *pos);\n'
                            '    int id() const { return m_id; }\n    int m_id;\n};\nvoid YarareInitCube(cEm *em, float x, float y, float z, float w, float h, float d, s16 parts, u16 flag);\n'
                            'extern cCamCtrl CamCtrl;\n',
        'src/em_wep.cpp': '#include "em_wep.h"\n\nstatic const char *text = "} { ;";\n\n/* Sets the hit box. */\nvoid cEmWep::setYarareCube(float x, float y, float z, tagVec *pos)\n{\n'
                          '    if (pos != NULL) { // a brace }\n        YarareInitCube(this, pos->x, pos->y, pos->z, x, y, z, 0, 1);\n    }\n}\n\n'
                          'INCLUDE_ASM("asm/em_wep", move__6cEmWep);\n',
        'process/parked/em_wep/move__6cEmWep.cpp': '/* best 71, class regs.\n   next: the loop counter as short */\nvoid cEmWep::move() {}\n',
        'process/leads/em_wep.md': '# Leads\n- the flags are a bit field\n', 'process/leads/other.md': '- nothing\n',
        'build/manifest.json': json.dumps({'units': [{'src': 'src/em_wep.cpp', 'images': ['main']}]}),
        'build/progress_cache.json': json.dumps({'k main v 0': [[['main:0x116c28', True, '']], []]})}
    for p, t in files.items():
        os.makedirs(os.path.dirname(os.path.join(top, p)), exist_ok=True)
        with open(os.path.join(top, p), 'w', encoding='utf-8') as h:
            h.write(t)
    cppscan.ROOT, bad = top, 0
    parts = [p for p in PARTS if p not in ('draft', 'asm')]

    def expect(name, text, *want):
        nonlocal bad
        for w in want:
            if w not in text:
                bad += 1
                print('MISSING in %s: %r' % (name, w))
    a = '\n'.join(card('cEmWep::setYarareCube', parts, 390))
    expect('finished function', a, 'C in src/em_wep.cpp:5-11, finished', 'class cEmWep : public cEm {', 'int m_id;',
           'void YarareInitCube(cEm *em, float x', 'include/em_wep.h:9', 'lead: - em_wep: the flags')
    b = '\n'.join(card('move__6cEmWep', parts, 390))
    expect('unfinished member', b, 'still assembly, src/em_wep.cpp:13', 'saved version: process/parked/em_wep/move__6cEmWep.cpp', 'next: the loop counter',
           '-- main:0x116c28', 'same class', '/* Sets the hit box. */', 'YarareInitCube(this, pos->x')
    fake = im.load('main').func(0x1dec98)
    c = '\n'.join(card(fake.ref, parts, 390))
    expect('sibling', c, 'nearest finished functions', 'of the opcodes)  src/em_wep.cpp:5')
    shutil.rmtree(top, ignore_errors=True)
    print('CARD SELFTEST ' + ('FAILED' if bad else 'OK'))
    return 1 if bad else 0


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    if '--selftest' in a:
        return selftest()
    opt = {}
    for o in ('--skip', '--only', '--lines'):
        if o in a:
            i = a.index(o)
            opt[o] = a[i + 1]
            del a[i:i + 2]
    parts = [p for p in PARTS if p in opt.get('--only', ','.join(PARTS)).split(',') and p not in opt.get('--skip', '').split(',')]
    wrong = [p for o in ('--skip', '--only') for p in opt.get(o, '').split(',') if p and p not in PARTS]
    x = [y for y in a if not y.startswith('--')]
    if wrong or len(x) != 1:
        sys.exit('card.py: %s' % ('no part ' + ' '.join(wrong) if wrong else 'one function, please') + '; the parts are ' + ' '.join(PARTS))
    print('\n'.join(card(x[0], parts, int(opt.get('--lines', 390)), '--fresh' in a)))
    return 0


if __name__ == '__main__':
    import cap
    cap.limit('card')
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
