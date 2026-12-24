#!/usr/bin/env python3
"""The source files (units) of the modules: config/module_units.csv, checked against the code.

  modunits.py            check both tables, print one line for each contradiction and the totals
  modunits.py r001       the units of a module: start, bytes, functions, name
  modunits.py --unit U   the functions of a unit, in the first module that has it

A module is linked from a few files: its own ones and newDelete, which is in every module. A player's files
(cPl01, cPlWep0100, ...) are in two modules: a file is written once and is linked into every module of the list.

config/module_units.csv     unit,name_from,start_from,bytes,like,modules
  name_from   path (its path is in a string), class (the file holds the type name of this class), module (the
              file with the module's own class), guess
  start_from  why the file starts there: block (a new block of literals), names (a function without literals, by
              its name), none (the file has no ordinary function: only literals, variables or inline functions)
  bytes       size of its code in the first module, inline functions included
  like        the unit that shares most of its functions exactly, from 20% on: common bytes / bytes of the larger one
config/module_sections.csv  where the units lie in every module (tools/modbuild.py). Besides the files:
    runtime, linker   see modbuild.py
    inline      all inline functions (behind the runtime, the files in the opposite order); the column `inline`
                says where those of a file start. An inline function that several files contain is there once.
    vtables     all virtual tables

How the borders are proven: every file that includes the C++ library begins its .rodata with "bad_alloc" (an unused
string of that header), at an address divisible by 16, and the type name of every class with virtual
functions stands in the .rodata of its own file.

Library: load() -> {unit: row}, unit_of(module, address) -> name or ''.
"""
import bisect
import collections
import csv
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image as im  # noqa: E402
import modbuild as mb  # noqa: E402

UCSV = os.path.join(im.ROOT, 'config', 'module_units.csv')
OTHER = ('runtime', 'linker', 'inline', 'vtables')
BLOCK = re.compile(rb'bad_alloc\0')


def load():
    with open(UCSV, newline='', encoding='utf-8') as f:
        return {r['unit']: dict(r, modules=r['modules'].split()) for r in csv.DictReader(f)}


def inline_starts(module):
    """[(address, unit)] of the inline functions of each unit, rising."""
    return sorted((int(r['inline'], 16), r['unit']) for r in mb.tables()[module] if r['inline'] and r['unit'] not in OTHER)


def unit_of(module, addr, _memo={}):
    if module not in _memo:
        us = [(d['.text'][0], u) for u, d in mb.units(module) if '.text' in d and u != 'inline']
        _memo[module] = list(zip(*(us + inline_starts(module))))
    a, u = _memo[module]
    i = bisect.bisect_right(a, addr) - 1
    return u[i] if i >= 0 and u[i] not in OTHER else ''


def funcs(m, u):
    return [f for f in m.funcs if unit_of(m.name, f.addr) == u]


def blocks(m, us):
    """The starts of the literals of the game's files: every "bad_alloc" in front of the runtime's part."""
    lo = min(d['.rodata'][0] for u, d in us if '.rodata' in d and u not in OTHER)
    hi = max(d['.rodata'][1] for u, d in us if '.rodata' in d and u not in OTHER)
    return [x.start() for x in BLOCK.finditer(m.data, lo, hi)]


def type_names(m):
    """(class, address of its type name in .rodata) for every class whose type_info function is there."""
    for f in m.funcs:
        if f.demangled.endswith(' type_info function'):
            for a in range(f.addr, f.addr + f.size, 4):
                t = m.reloc_at.get(a, (0, None))[1]
                if isinstance(t, int) and not m.func(t) and not m.sym_at(t) and m.cstring(t):
                    yield f.demangled[:-len(' type_info function')], t


def check():
    table, bad, found, code = load(), [], collections.defaultdict(list), collections.defaultdict(dict)
    guessed = {u for u, r in table.items() if r['name_from'] == 'guess'}        # their border in .data is a guess too
    for n in mb.tables():
        m = im.load(n)
        us = mb.units(n)
        for u, d in us:
            if u in OTHER:
                continue
            found[u].append(n)
            fs = funcs(m, u)
            if '.text' in d and not m.func(d['.text'][0]):
                bad.append('%s: %s does not start at a function' % (n, u))
            if '.text' not in d and table.get(u, {}).get('start_from') != 'none':
                bad.append('%s: %s has no code' % (n, u))
            code[u].setdefault(tuple(tuple(m.masked(f)) for f in fs if '.text' in d and f.addr < d['.text'][1]), []).append(n)
        # one block of literals for each file, and the type name of a class in the file of its functions
        starts = [d['.rodata'][0] for u, d in us if '.rodata' in d and u not in OTHER]
        if starts != blocks(m, us):
            bad.append('%s: the files do not begin at the blocks of literals' % n)
        ro = {u: d['.rodata'] for u, d in us if '.rodata' in d and u not in OTHER}
        home = {c: u for c, t in type_names(m) for u, (lo, hi) in ro.items() if lo <= t < hi}
        for f in m.funcs:
            c, u = f.demangled.split('(')[0].rpartition('::')[0], unit_of(n, f.addr)
            if u and c in home and home[c] != u:
                bad.append('%s: %s is in %s, its class in %s' % (n, f.demangled, u, home[c]))
        # nothing nameless is used by two files
        at = sorted([(r[0], u) for u, d in us for s, r in d.items() if (u, s) != ('inline', '.text')] + inline_starts(n))
        starts = [a for a, _ in at]
        owner = lambda a: at[bisect.bisect_right(starts, a) - 1][1]  # noqa: E731
        end, users = m.sections['.text'][1], collections.defaultdict(set)
        for a, r in m.reloc_at.items():
            if a < end and isinstance(r[1], int) and not m.sym_at(r[1]):
                users[r[1]].add(owner(a))
        for t, who in users.items():
            who = who | {owner(t)}
            if len(who) > 1 and not who & set(OTHER) and not guessed & who:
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
        for f in funcs(m, a[1]):
            print('%s %6d %s' % (f.ref, f.size, f.demangled))
    else:
        m, t = im.load(a[0]), load()
        for u, d in mb.units(a[0]):
            if u in t:
                fs, r = funcs(m, u), t[u]
                print('0x%05x %7d %4d  %-28s %-8s %s' % (d.get('.text', (0,))[0], sum(f.size for f in fs), len(fs), u,
                                                       r['name_from'], '%d modules' % len(r['modules']) if len(r['modules']) > 1 else ''))


if __name__ == '__main__':
    import cap
    cap.limit('modunits')
    sys.exit(main(sys.argv[1:]))
