#!/usr/bin/env python3
"""The source files (units) of main: config/units.csv, checked against the code.

  units.py            check the table, print one line for each contradiction and the totals
  units.py --list     every unit: start, bytes, functions, how many of them inline, name, how it is known
  units.py --unit U   the functions of a unit
  units.py --csv      unit,start,end,functions,bytes,inline_functions,inline_bytes

config/units.csv     start,unit,name_from,start_from,opt,inline
  A unit reaches from its start to the start of the next one (or to the end of the game's range). A unit without
  ordinary functions (only literals, variables or inline functions) has the start of the next one.
  name_from   symbol (the name is in _GLOBAL_$I$..., _GLOBAL_$N$...), path (its own path is in a string), class (the
              file with the type name of this class: nearly every file of the game is named after its class), guess
  start_from  why the file starts here: init (after _GLOBAL_$I$/$D$ of the file before), block (a new block of
              literals starts here), names (only the names and the subject change: a guess), none (no ordinary
              function), range (start of the game's code)
  opt         the unit's optimisation level (tools/cc.py uses it)
  inline      start of its inline functions behind the libraries. They stand there in the order of the units, each one
              with the first file that contains it. The last row, `inline`, is no file: it is that whole range.
config/sections.csv  where each unit starts in .data, .rodata, .bss (tools/split.py)

How the borders are proven: every file that includes the C++ library begins its .rodata with "bad_alloc" (an unused
string of that header), and the type name of every class with virtual functions stands in the .rodata of its own
file. In .data and .bss a border is a guess when a variable that several files use stands at it.

Library: load() -> [{start, end, unit, name_from, start_from, ordinary, funcs}], unit_of(addr) -> name or ''.
"""
import bisect
import collections
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image as im  # noqa: E402

BLOCK = re.compile(rb'bad_alloc\0')
UCSV = os.path.join(im.ROOT, 'config', 'units.csv')
INLINE = 'inline'                                       # the last row


def load(_memo=[]):
    if not _memo:
        import inventory
        m = im.load('main')
        kd = inventory.kinds(m)
        with open(UCSV, newline='') as f:
            us = [dict(r, start=int(r['start'], 16)) for r in csv.DictReader(f)]
        behind = us.pop()['start']
        for u, nxt in zip(us, [u['start'] for u in us[1:]] + [behind]):
            u['ordinary'] = [f for f in m.funcs[bisect.bisect_left(m._fa, u['start']):bisect.bisect_left(m._fa, nxt)] if kd[f.addr] != 'lib']
            u['end'] = u['ordinary'][-1].addr + u['ordinary'][-1].size if u['ordinary'] else u['start']
        at = sorted((int(u['inline'], 16), u) for u in us if u['inline'])
        for (a, u), b in zip(at, [a for a, _ in at[1:]] + [1 << 32]):
            u['tail'] = [f for f in m.funcs[bisect.bisect_left(m._fa, a):] if f.addr < b]
        for u in us:
            u['funcs'] = u['ordinary'] + u.get('tail', [])
        _memo += us
    return _memo


def unit_of(addr, _memo={}):
    if not _memo:
        _memo.update({f.addr: u['unit'] for u in load() for f in u['funcs']})
    f = im.load('main').in_func(addr)
    return _memo.get(f.addr, '') if f else ''


def analyse():
    """[contradictions]"""
    import modunits
    import split
    m, us, bad = im.load('main'), load(), []
    places = dict(split.units())
    fs, seen = {f.addr for f in m.funcs}, set()
    for a, b in zip(us, us[1:] + [None]):
        if a['start'] not in fs or b and (a['start'] > b['start'] or (a['start'] == b['start']) != (a['start_from'] == 'none')):
            bad.append('%s: 0x%x is not a function start, or out of order' % (a['unit'], a['start']))
        if a['unit'] in seen:
            bad.append('%s: used twice' % a['unit'])
        seen.add(a['unit'])
    tails = [int(u['inline'], 16) for u in us if u['inline']]
    if tails != sorted(tails) or not set(tails) <= fs:
        bad.append('the inline functions are not in the order of the units')
    # one block of literals for each unit, in order (a file in C, or without that header, has none)
    ro = {u['unit']: places[u['unit']]['.rodata'] for u in us if '.rodata' in places.get(u['unit'], {})}
    first = min(a for a, _ in ro.values())
    end = max(b for _, b in ro.values())
    starts = {a for a, _ in ro.values()}
    for x in BLOCK.finditer(m.data, first - m.bias, end - m.bias):
        if x.start() + m.bias not in starts:
            bad.append('0x%x: a block of literals starts inside a unit' % (x.start() + m.bias))
    of = {f.addr: u['unit'] for u in us for f in u['funcs']}
    home = {}
    for c, t in modunits.type_names(m):
        home.update({c: u for u, (a, b) in ro.items() if a <= t < b})
    for u in us:
        for f in u['funcs']:
            for a in range(f.addr, f.addr + f.size, 4):
                r = m.reloc_at.get(a)
                if not r or r[0] == 1 or not isinstance(r[1], int) or m.sym_at(r[1]):
                    continue
                t = r[1]
                g = m.func(t)
                if g and not g.named and of.get(t, u['unit']) != u['unit']:
                    bad.append('0x%x: static function of %s used by %s' % (t, of[t], u['unit']))
                elif first <= t < end and not ro.get(u['unit'], (0, 0))[0] <= t < ro.get(u['unit'], (0, 0))[1]:
                    bad.append('0x%x: literal outside of %s, used by %s' % (t, u['unit'], f.demangled))
    for f in m.funcs:
        c = f.demangled[:-len(' type_info function')]
        if f.demangled.endswith(' type_info function') and home.get(c, of.get(f.addr)) != of.get(f.addr):
            bad.append('0x%x: %s is in %s, its type name in %s' % (f.addr, f.demangled, of.get(f.addr), home[c]))
    return bad


def main(a):
    if a and a[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    us = load()
    size = lambda fs: sum(f.size for f in fs)              # noqa: E731
    if '--csv' in a:
        w = csv.writer(sys.stdout, lineterminator='\n')
        w.writerow('unit start end functions bytes inline_functions inline_bytes'.split())
        for u in us:
            t = u.get('tail', [])
            w.writerow([u['unit'], '0x%x' % u['start'], '0x%x' % u['end'], len(u['funcs']), size(u['funcs']), len(t), size(t)])
        return 0
    if '--unit' in a:
        for u in us:
            if u['unit'] == a[-1]:
                for f in u['funcs']:
                    print('%s %6d %s' % (f.ref, f.size, f.demangled))
        return 0
    if '--list' in a:
        for u in us:
            print('0x%06x %6d %4d %3d  %-20s %-7s%s' % (
                u['start'], size(u['funcs']), len(u['funcs']), len(u.get('tail', [])), u['unit'], u['name_from'], u['start_from']))
    bad = analyse()
    for b in bad:
        print('CONTRADICTION', b)
    print('%d units; names: %s; starts: %s; %d contradictions' % (
        len(us), *(', '.join('%s %d' % k for k in collections.Counter(u[c] for u in us).most_common())
                   for c in ('name_from', 'start_from')), len(bad)))
    return 1 if bad else 0


if __name__ == '__main__':
    import cap
    cap.limit('units')
    sys.exit(main(sys.argv[1:]))
