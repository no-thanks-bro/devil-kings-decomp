#!/usr/bin/env python3
"""The build of the loadable modules (disc/modules/*.rel): what configure.py writes for them.

For each module: tools/modsplit.py takes it apart into asm/modules/<module>/, the units are assembled or
compiled, ld links them at address 0 and keeps the relocations, tools/mkrel.py makes the .rel from that.

config/module_sections.csv   image,unit,.text,.data,.rodata,.gcc_except_table,.sbss,.bss
  The units of every module in link order and where each one starts in every section (empty = nothing
  there; it ends where the next one starts). The last two rows of a module are not units of the game:
    runtime   the compiler's runtime library and the C library functions linked into the module
    linker    what the linker itself made: the lists of constructors and destructors, the frame table,
              the common variables

  modbuild.py r001     the units of a module with their places
Library: units(module) -> [(unit, {section: (start, end)})], ninja() -> lines for build.ninja.
"""
import csv
import functools
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cc  # noqa: E402
import deadstrip  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, 'config', 'module_sections.csv')
SECTIONS = ['.text', '.data', '.rodata', '.gcc_except_table', '.sbss', '.bss']
NOBITS = ('.sbss', '.bss')
LD = 'mips-ps2-decompals-ld -EL -q --unresolved-symbols=ignore-all --no-warn-mismatch'
RULES = '''
rule modsplit
  command = python3 tools/modsplit.py $module
  restat = 1
  description = split $module
rule modld
  command = %s $in -T $script -Map $map -o $out
  description = ld $out
rule mkrel
  command = python3 tools/mkrel.py $in -o $out
  restat = 1
  description = $out
rule modcc
  command = python3 tools/cc.py $in --image $module --same "$same" -o $out --dep $out.d
  depfile = $out.d
  deps = gcc
  restat = 1
  description = cc $in for $module
rule modstrip
  command = python3 tools/deadstrip.py $in --module $module --unit $unit $partial -o $out
  restat = 1
  description = deadstrip $unit of $module
rule install
  command = cp $in $out
  description = $out
''' % LD


@functools.lru_cache(None)
def image_end(module):
    """Address behind the last variable: the names of the symbols start there."""
    with open(os.path.join(ROOT, 'disc', 'modules', module + '.rel'), 'rb') as f:
        f.seek(12)
        tab, = struct.unpack('<I', f.read(4))
        f.seek(tab)
        return struct.unpack('<I', f.read(4))[0]


def tables(_memo={}):
    """{module: [row]} in the order of the table."""
    if not _memo and os.path.exists(TABLE):
        t = {}
        with open(TABLE, newline='', encoding='utf-8') as f:
            for r in csv.DictReader(f):
                t.setdefault(r['image'], []).append(r)
        _memo.update(t)         # in one step: several threads ask for it
    return _memo


def not_rebuilt():
    """The modules in config/not_rebuilt.txt: their files are still wrong, so the build does not deliver them."""
    with open(os.path.join(ROOT, 'config', 'not_rebuilt.txt'), encoding='utf-8') as f:
        return {x.strip()[8:-4] for x in f if x.startswith('modules/')}


def places(rows, end):
    out = [(r['unit'], {}) for r in rows]
    for s in reversed(SECTIONS):
        for r, (u, d) in reversed(list(zip(rows, out))):
            if r[s]:
                a = int(r[s], 16)
                if a > end:
                    sys.exit('config/module_sections.csv: %s: %s of %s starts after the next unit' % (r['image'], s, u))
                if a < end:
                    d[s] = (a, end)
                end = a
    return out


def units(module):
    return places(tables()[module], image_end(module))


def tail(module, unit):
    """(start, end) of the inline functions of a file."""
    rows = tables()[module]
    at = sorted(int(r['inline'], 16) for r in rows if r['inline'])
    mine = next((int(r['inline'], 16) for r in rows if r['unit'] == unit and r['inline']), None)
    end = dict(units(module)).get('inline', {}).get('.text', (0, 0))[1]
    return (mine, next((a for a in at if a > mine), end)) if mine is not None else (0, 0)


def asm_file(module, unit, section):
    return 'asm/modules/%s/%s%s.s' % (module, unit, '' if section == '.text' else section)


def once_script(module, unit, section):
    """The part of the linker script with the places of the inline functions or of the virtual tables in a section."""
    return 'asm/modules/%s/%s%s.ld' % (module, unit, section if section == '.gcc_except_table' else '')


@functools.lru_cache(None)                                # a file system call takes long on the host folder
def source(unit):
    """In a folder of their own: `sscrn` is a file of the main program and a module."""
    for ext in ('.cpp', '.c'):
        if os.path.exists(os.path.join(ROOT, 'src', 'modules', unit + ext)):
            return 'src/modules/' + unit + ext
    return None


def linker_script(module, us, objs, data):
    w = ['/* written by configure.py */', 'OUTPUT_ARCH(mips:5900)', 'INCLUDE asm/modules/%s/names.ld' % module, 'SECTIONS', '{']
    for s in SECTIONS:
        here = [(u, d[s]) for u, d in us if s in d]
        if here:
            a = here[0][1][0]
            w.append('  %s 0x%X%s : {' % (s, a, ' (NOLOAD)' if s in NOBITS else ''))
            for u, p in here:
                if (u, s) in deadstrip.ONCE:
                    w.append('    INCLUDE ' + once_script(module, u, s))
                else:
                    w.append('    . = 0x%X; %s(%s)' % (p[0] - a, objs[u] if s == '.text' else data.get(u, objs[u]), s))
            w.append('    . = MAX(., 0x%X);' % (here[-1][1][1] - a))
            w.append('  }' + ('' if s in NOBITS else ' = 0'))
    w += ['  .symtab 0 : { *(.symtab) }', '  .strtab 0 : { *(.strtab) }', '  .shstrtab 0 : { *(.shstrtab) }',
          '  /DISCARD/ : { *(*) }', '}']
    return '\n'.join(w) + '\n'


def ninja(write, manifest):
    """The lines for build.ninja. write(path, text) writes a file when it changed; compiled units are added
    to manifest."""
    n, compiled = [RULES], {}
    first, at = {}, {}      # a source that several modules compile in the same way: one object
    helpers = 'tools/deadstrip.py tools/modsplit.py tools/modbuild.py tools/image.py tools/mkrel.py'
    for m in tables():
        us, objs, here, split_out = units(m), {}, {}, ['asm/modules/%s/symbols.txt' % m, 'asm/modules/%s/names.ld' % m]
        scripts = [once_script(m, u, s) for u, s in deadstrip.ONCE if s in dict(us).get(u, ())]
        data = {}                                           # not complete: the data still comes from the module
        for u, d in us:
            objs[u] = 'build/modules/%s/%s.o' % (m, u)
            src = source(u) if u not in ('runtime', 'linker') else None
            if src:
                compiled.setdefault(src, []).append(m)
                part = deadstrip.partial(src)
                here[u] = 'part' if part else 'src'
                how = src, json.dumps(cc.settings(src, image=m)[::2])
                if how not in first:
                    first[how] = 'build/cc/modules/%s/%s.o' % (m, u), []
                    at[how] = len(n), m
                    n.append('')
                obj, same = first[how]
                same.append(m)
                n.append('build %s: modstrip %s | %s build/modules/%s.units\n  module = %s\n  unit = %s\n  partial = %s' % (
                    objs[u], obj, helpers, m, m, u, '--partial' if part else ''))
                files = [asm_file(m, u, s) for s in SECTIONS if s in d and s != '.text'] if part else []
                if files:
                    data[u] = 'build/modules/%s/%s.data.o' % (m, u)
            else:
                files = [asm_file(m, u, s) for s in SECTIONS if s in d]
            if files:
                split_out += files
                n.append('build %s: as %s | include/macro.inc' % (data.get(u, objs[u]), ' '.join(files)))
        split_out += scripts
        n.append('build %s: modsplit disc/modules/%s.rel | tools/modsplit.py tools/modbuild.py tools/image.py build/modules/%s.places\n'
                 '  module = %s' % (' '.join(split_out), m, m, m))
        write('build/modules/%s.ld' % m, linker_script(m, us, objs, data))
        write('build/modules/%s.units' % m, ''.join('%s %s %s\n' % (
            u, here.get(u, 'asm'), ' '.join('%s=0x%X' % (s, d[s][0]) for s in SECTIONS if s in d))
            for u, d in us))
        write('build/modules/%s.places' % m, ''.join('%s %s\n' % (u, d) for u, d in us))     # all that the assembly depends on
        # the first copy of an inline function or a virtual table counts: the compiled units in their order, then the assembly
        n.append('build build/modules/%s.elf: modld %s | build/modules/%s.ld %s\n  script = build/modules/%s.ld\n  map = build/modules/%s.map'
                 % (
                     m, ' '.join([objs[u] for u in objs if u in here] + list(data.values()) + [objs[u] for u in objs if u not in here]),
                     m, ' '.join(['asm/modules/%s/names.ld' % m] + scripts), m, m))
        n.append('build build/modules/%s.rel: mkrel build/modules/%s.elf asm/modules/%s/symbols.txt build/modules/%s.units | '
                 'tools/mkrel.py tools/image.py' % (m, m, m, m))
        if m in not_rebuilt():                  # built and linked like the others, but not delivered
            n.append('default build/modules/%s.rel' % m)
            continue
        n.append('build build/out/modules/%s.rel: install build/modules/%s.rel' % (m, m))
        n.append('default build/out/modules/%s.rel' % m)
    for how, (i, m) in at.items():
        n[i] = 'build %s: modcc %s | cc_needs\n  module = %s\n  same = %s' % (first[how][0], how[0], m, ' '.join(first[how][1][1:]))
    manifest += [{'src': src, 'images': ms} for src, ms in compiled.items()]
    return n


if __name__ == '__main__':
    if len(sys.argv) != 2 or sys.argv[1] not in tables():
        print(__doc__)
    else:
        for u, d in units(sys.argv[1]):
            print('%-16s %s' % (u, '  '.join('%s 0x%x-0x%x' % (s, *d[s]) for s in SECTIONS if s in d)))
