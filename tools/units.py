#!/usr/bin/env python3
"""The source files (units) of main: config/units.csv, checked against the code.

  units.py            check the table, print one line for each contradiction and the totals
  units.py --list     every unit with its size and where its literals and static data lie
  units.py --csv      the same as CSV: unit,start,end,functions,bytes,rodata,data_first,data_last,bss_first,bss_last

config/units.csv     start,unit,name_from,start_from,opt
  A unit reaches from its start to the start of the next one (or to the end of the game's range).
  name_from   symbol (the name is in _GLOBAL_$I$...), path (its own path is in a string), guess
  start_from  why the file starts here: init (after _GLOBAL_$I$/$D$ of the file before), weak (an ordinary
              function after weak ones), leftovers (after the leftovers of removed header functions, which
              end every object), constants (a new block of literals starts here), names (only the names
              and the subject change: a guess), range (start of the game's code)
  opt         the unit's optimisation level (-O1 or -O2; tools/cc.py uses it). At -O2 the compiler mixes the
              saving of registers at the start of a function with other instructions, at -O1 it never does.
              A '?' marks the units with too few functions that show it.

rodata = start of the unit's literals in .rodata; every unit has one block there, in the order of the
units. Most begin with the string "D:/muhon/prog/AtariCtrl.h" (it comes from that header). Empty = the unit has none that
is used, or its place is not known. data and bss: the first and the last nameless variable that only
this unit uses, so the real block is at least as large.

Library: load() -> [{start, end, unit, name_from, start_from}], unit_of(addr) -> name or ''.
"""
import bisect
import collections
import csv
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image as im  # noqa: E402

MARK = b'D:/muhon/prog/AtariCtrl.h\0'            # the header that nearly every file includes
UCSV = os.path.join(im.ROOT, 'config', 'units.csv')


def load(_memo=[]):
    if not _memo:
        import inventory
        m = im.load('main')
        kd = inventory.kinds(m)
        with open(UCSV, newline='') as f:
            us = [dict(r, start=int(r['start'], 16)) for r in csv.DictReader(f)]
        for i, u in enumerate(us):
            stop = us[i + 1]['start'] if i + 1 < len(us) else 1 << 32
            u['funcs'] = []
            for f in m.funcs[bisect.bisect_left(m._fa, u['start']):]:
                if f.addr >= stop or kd[f.addr] == 'lib':
                    break
                u['funcs'].append(f)
            u['end'] = u['funcs'][-1].addr + u['funcs'][-1].size if u['funcs'] else u['start']
        _memo += us
    return _memo


def unit_of(addr):
    us = load()
    i = bisect.bisect_right([u['start'] for u in us], addr) - 1
    return us[i]['unit'] if i >= 0 and addr < us[i]['end'] else ''


def users(m, us):
    """nameless target -> {unit number: used by an ordinary function}, for literals, variables, functions."""
    weak = {s.addr for s in m.symbols if s.kind == 'weak'}
    out = collections.defaultdict(dict)
    for i, u in enumerate(us):
        for f in u['funcs']:
            for a in range(f.addr, f.addr + f.size, 4):
                r = m.reloc_at.get(a)
                if r and r[0] != 1 and isinstance(r[1], int) and m.sym_at(r[1]) is None:
                    out[r[1]][i] = out[r[1]].get(i, False) or f.addr not in weak
    return out


def analyse():
    """(units with ro, lit, data and bss filled in, [contradictions], [open points])"""
    m, us, bad, notes = im.load('main'), load(), [], []
    fs = {f.addr for f in m.funcs}
    seen = set()
    for i, u in enumerate(us):
        u.update(ro=None, lit=[], data=[], bss=[])
        if u['start'] not in fs or (i and u['start'] <= us[i - 1]['start']):
            bad.append('%s: 0x%x is not a function start, or out of order' % (u['unit'], u['start']))
        if u['unit'] in seen:
            bad.append('%s: used twice' % u['unit'])
        seen.add(u['unit'])
        if i and u['start'] - us[i - 1]['end'] > 0x400 and u['start_from'] != 'range':
            bad.append('%s: gap of 0x%x before it' % (u['unit'], u['start'] - us[i - 1]['end']))
    for t, by in sorted(users(m, us).items()):
        sec = m.section(t)
        if sec == '.text':
            f = m.func(t)
            if f and len(by) > 1 and not f.named:
                bad.append('0x%x: static function used by %s' % (t, ', '.join(us[i]['unit'] for i in by)))
        elif sec in ('.rodata', '.data', '.bss'):
            if len(by) > 1 and sec == '.rodata':
                bad.append('0x%x: literal used by %s' % (t, ', '.join(us[i]['unit'] for i in by)))
            elif len(by) == 1:
                i, ordinary = next(iter(by.items()))
                if sec == '.rodata':
                    us[i]['lit'].append(t)
                elif ordinary:
                    us[i][sec[1:]].append(t)
    # one block of literals for each unit, in order
    lo, hi = m.sections['.rodata']
    marks = [x for x in range(lo, hi, 4) if m.read(x, len(MARK)) == MARK and x < max(us[-1]['lit'] or [hi])]
    prev, none = lo - 1, []
    for i, u in enumerate(us):
        if not u['lit']:
            none.append(u)
            continue
        first, last = min(u['lit']), max(u['lit'])
        if first <= prev:
            bad.append('%s: its literals (0x%x) begin before the end of the unit before (0x%x)' % (u['unit'], first, prev))
        mine = [x for x in marks if prev < x < first]
        u['ro'] = first
        if mine:
            u['ro'] = mine.pop()
        if none and len(mine) == len(none):               # units with nothing but the string
            for x, v in zip(mine, none):
                v['ro'] = x
        elif len(mine) > len(none):
            notes.append('%d blocks of literals before %s belong to no unit: files whose functions were all removed, '
                         'or that are still joined with a neighbour' % (len(mine) - len(none), u['unit']))
        inside = [x for x in marks if first + 16 < x < last]
        if inside:
            bad.append('%s: %d blocks start inside it (0x%x)' % (u['unit'], len(inside), inside[0]))
        prev, none = last, []
    return us, bad, notes


def main(a):
    if a and a[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    us, bad, notes = analyse()
    x = lambda v: '0x%x' % v if v else ''                  # noqa: E731
    span = lambda l: (min(l), max(l)) if l else (None, None)  # noqa: E731
    if '--csv' in a:
        w = csv.writer(sys.stdout, lineterminator='\n')
        w.writerow('unit start end functions bytes rodata data_first data_last bss_first bss_last'.split())
        for u in us:
            w.writerow([u['unit'], x(u['start']), x(u['end']), len(u['funcs']), sum(f.size for f in u['funcs']), x(u['ro'])] +
                       [x(v) for v in span(u['data']) + span(u['bss'])])
        return 0
    if '--list' in a:
        for u in us:
            print('0x%06x %6d %4d %-15s %-6s %-9s ro %-8s data %s' % (
                u['start'], sum(f.size for f in u['funcs']), len(u['funcs']), u['unit'], u['name_from'], u['start_from'], x(u['ro']),
                '-'.join(x(v) for v in span(u['data']))))
    for b in bad:
        print('CONTRADICTION', b)
    for b in notes:
        print('OPEN', b)
    print('%d units; names: %s; starts: %s; %d contradictions' % (
        len(us), *(', '.join('%s %d' % k for k in collections.Counter(u[c] for u in us).most_common())
                   for c in ('name_from', 'start_from')), len(bad)))
    return 1 if bad else 0


if __name__ == '__main__':
    import cap
    cap.limit('units')
    sys.exit(main(sys.argv[1:]))
