#!/usr/bin/env python3
"""The source files (units) of the modules: config/module_units.csv, checked against the code.

  modunits.py            check both tables, print one line for each contradiction and the totals
  modunits.py r001       the units of a module: start, bytes, functions, name
  modunits.py --unit U   the functions of a unit, in the first module that has it

A module is linked from a few files: its own one, with _prolog and _epilog, and others that are often
in several modules as the same object (same code, other addresses). So a file is written once and is linked
into every module of the list.

config/module_units.csv     unit,name_from,start_from,bytes,like,modules
  name_from   symbol (_GLOBAL_$I$...), path (its path is in a string), function (R100Init: r100), guess
  start_from  why the file starts there: init (after _GLOBAL_$I$/$D$ of the file before), weak (an ordinary
              function after inline ones), shared (another module has it without the neighbour),
              names (only the names change and nothing static is shared: a guess), range (start of the code)
  bytes       size of its code in the first module
  like        the most similar other unit from 75% on: common instructions / instructions of the larger one
config/module_sections.csv  where the units lie in every module (tools/modbuild.py)

An inline function that several files of a module contain is there several times. Only the first copy
has its name in the symbol table and all calls go to it; the others are nameless and unused.

Library: load() -> {unit: row}, unit_of(module, address) -> name or ''.
"""
import bisect
import collections
import csv
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image as im  # noqa: E402
import modbuild as mb  # noqa: E402

UCSV = os.path.join(im.ROOT, 'config', 'module_units.csv')
OTHER = ('runtime', 'linker')


def load():
    with open(UCSV, newline='', encoding='utf-8') as f:
        return {r['unit']: dict(r, modules=r['modules'].split()) for r in csv.DictReader(f)}


def unit_of(module, addr, _memo={}):
    if module not in _memo:
        us = [(d['.text'][0], u) for u, d in mb.units(module) if '.text' in d]
        _memo[module] = [a for a, _ in us], [u for _, u in us]
    a, u = _memo[module]
    i = bisect.bisect_right(a, addr) - 1
    return u[i] if i >= 0 and u[i] not in OTHER else ''


def funcs(m, d):
    return [f for f in m.funcs if d['.text'][0] <= f.addr < d['.text'][1]]


def check():
    table, bad, found, code = load(), [], collections.defaultdict(list), collections.defaultdict(dict)
    for n in mb.tables():
        m = im.load(n)
        us = mb.units(n)
        for u, d in us:
            if u in OTHER:
                continue
            found[u].append(n)
            if '.text' not in d or not m.func(d['.text'][0]):
                bad.append('%s: %s does not start at a function' % (n, u))
                continue
            fs = funcs(m, d)
            code[u].setdefault(tuple(tuple(m.masked(f)) for f in fs), []).append(n)
        # nothing nameless is used by two files
        at = sorted((r[0], u) for u, d in us for r in d.values())
        starts = [a for a, _ in at]
        owner = lambda a: at[bisect.bisect_right(starts, a) - 1][1]  # noqa: E731
        end, users = m.sections['.text'][1], collections.defaultdict(set)
        for a, r in m.reloc_at.items():
            if a < end and isinstance(r[1], int) and not m.sym_at(r[1]):
                users[r[1]].add(owner(a))
        for t, who in users.items():
            who = who | {owner(t)}
            if len(who) > 1 and not who & set(OTHER):
                bad.append('%s: %s is used by %s' % (n, m.label(t), ' and '.join(sorted(who))))
    for u in sorted(set(table) | set(found)):
        if u not in table or table[u]['modules'] != found.get(u):
            bad.append('%s: the two tables name different modules' % u)
    several = [u for u in found if len(found[u]) > 1]
    for u in several:
        if len(code[u]) > 1:
            print('%s: %d versions of the code: %s' % (u, len(code[u]), ' | '.join(' '.join(x) for x in code[u].values())))
    for x in bad:
        print('CONTRADICTION ' + x)
    print('%d units in %d modules (%d in more than one), %d contradictions; names: %s; starts: %s' % (
        len(found), len(mb.tables()), len(several), len(bad), *(', '.join('%s %d' % x for x in sorted(
            collections.Counter(r[k] for r in table.values()).items())) for k in ('name_from', 'start_from'))))
    return bool(bad)


def main(a):
    if a and a[0] in ('-h', '--help'):
        print(__doc__)
    elif not a:
        return check()
    elif a[0] == '--unit':
        n = load()[a[1]]['modules'][0]
        m = im.load(n)
        for f in funcs(m, dict(mb.units(n))[a[1]]):
            print('%s %6d %s' % (f.ref, f.size, f.demangled))
    else:
        m, t = im.load(a[0]), load()
        for u, d in mb.units(a[0]):
            if '.text' in d:
                r = t.get(u, {'name_from': '', 'modules': []})
                print('0x%05x %7d %4d  %-14s %-8s %s' % (d['.text'][0], d['.text'][1] - d['.text'][0], len(funcs(m, d)), u,
                                                       r['name_from'], '%d modules' % len(r['modules']) if len(r['modules']) > 1 else ''))


if __name__ == '__main__':
    import cap
    cap.limit('modunits')
    sys.exit(main(sys.argv[1:]))
