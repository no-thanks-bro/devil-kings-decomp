#!/usr/bin/env python3
"""Turn a unit that is still assembly into a source file: src/<unit>.cpp with one INCLUDE_ASM line per function.

    tools/dk.sh python3 tools/newunit.py UNIT...               a unit of main (config/units.csv)
    tools/dk.sh python3 tools/newunit.py modules/UNIT...       a file of the modules (config/module_units.csv)

The build is the same after it (configure.py && ninja). Then every line is replaced by its function, one after the
other. Inline functions at the end of the unit (weak in the symbol table) and `_GLOBAL_$I$...` get lines
of their own too; they go when the class, or the static object, that makes the compiler write them is there.

In a module the second copy of an inline function has no name any more; its line gets the name of the first copy
when the same code has one. Other functions without a name (they were static) are called func_... after their
address in the first module that has the file; for the other modules the order counts.
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa: E402
import deadstrip  # noqa: E402
import image as im  # noqa: E402
import split  # noqa: E402

ROOT = im.ROOT


def module_functions(unit, module):
    """[(name, weak)] of a file of the modules, as this module has it."""
    import modsplit
    u = modsplit.Unit(module, unit)
    code = lambda f: str((f.size, u.m.masked(f)))  # noqa: E731
    first = {}
    for f in u.m.funcs:
        if u.weak(f.addr):
            first.setdefault(code(f), f.name)
    fs = [u.m.func(f[2]) for f in u.info['functions']]
    taken, out = {f.name for f in fs}, []
    inline = True                                       # inline functions stand at the end of a file
    for f in reversed(fs):
        copy = None if f.named or not inline else first.get(code(f))
        if copy in taken:                               # an object has each one once: another one with the same code
            copy = None
        taken.add(copy)
        inline = inline and (bool(copy) or u.weak(f.addr) or f.name.startswith('_GLOBAL_'))
        out.append((copy or f.name, bool(copy) or u.weak(f.addr)))
    return out[::-1]


def lines(functions):
    w = []
    for i, (n, inline) in enumerate(functions):
        if inline and i and not functions[i - 1][1]:
            w.append('/* inline functions */')
        w += ['INCLUDE_ASM(%s);' % n, '']
    return w


def module_lines(unit):
    """INCLUDE_ASM lines of a file of the modules; not optimised, it can have more inline functions."""
    import modunits
    table = modunits.load()
    if unit not in table:
        return [], 0
    levels = cc.config().get('opt', {})
    kinds = {}
    for m in table[unit]['modules']:
        kinds.setdefault(levels.get(m) == '0', module_functions(unit, m))
    whole = kinds.get(False) or kinds[True]
    if len(kinds) == 1:
        return lines(whole), len(whole)
    same = lambda x, y: x == y or x[0].startswith('func_') and y[0].startswith('func_')  # noqa: E731
    n = next((i for i, (x, y) in enumerate(zip(whole, kinds[True])) if not same(x, y)), min(map(len, kinds.values())))
    if n == len(whole) == len(kinds[True]):
        return lines(whole), n
    return lines(whole[:n]) + ['#ifdef __OPTIMIZE__', ''] + lines(whole[n:]) + ['#else', ''] + \
        lines(kinds[True][n:]) + ['#endif', ''], len(whole)


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    split.split()
    with open(deadstrip.UNITS, encoding='utf-8') as f:
        units = json.load(f)
    names = {'func_%08X' % x: n for x, n in deadstrip.names()}
    weak = {s.name for s in im.load('main').symbols if s.kind == 'weak'}
    for u in a:
        p = os.path.join(ROOT, 'src', u + '.cpp')
        if u.startswith('modules/'):
            body, n = module_lines(u[8:])
        else:
            fs = [(names.get(f[0], f[0]), f[0] in weak) for f in units.get(u, {'functions': []})['functions']]
            body, n = lines(fs), len(fs)
        if not n or os.path.exists(p):
            print('%s: %s' % (u, 'src/%s.cpp exists' % u if n else 'no such unit in config/units.csv or config/module_units.csv'))
            return 1
        w = ['#include "%s.h"' % u] if os.path.exists(os.path.join(ROOT, 'include', u + '.h')) else []
        w += ['#include "include_asm.h"', ''] + body
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(w[:-1]) + '\n')
        print('src/%s.cpp: %d functions' % (u, n))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
