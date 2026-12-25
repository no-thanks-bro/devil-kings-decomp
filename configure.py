#!/usr/bin/env python3
"""Write build.ninja and everything it needs. Then `ninja` rebuilds the game's files in build/out/.

    tools/dk.sh python3 configure.py && tools/dk.sh ninja        (configure.py after a new or removed file)

Both work in build/tree/, the build's own copy of the source: see tools/tree.py.

One object per source file of the game (config/units.csv, in link order):
  src/<unit>.cpp or .c when it exists, compiled by tools/cc.py (config/compiler.json) and compared with its place in
  the game (tools/deadstrip.py). When it still has an INCLUDE_ASM or INCLUDE_DATA line, the missing functions,
  .data, .rodata and .bss come from the game's file;
  else its assembly in asm/, which tools/split.py makes from the disc.
Inline functions and virtual tables stand behind the libraries, each in a section of its own: from the compiled file
when it has them, else from the assembly.
The linker script gives every unit its original address in every section, so that a unit of the
wrong size shows up at its own place and does not move the others.
With --modules only the part of the modules is written, build/modules.ninja. It does not need the assembly of the
main program, so tools/verify.sh builds it while a new asm/ is made.
The loadable modules (disc/modules/*.rel) are built the same way by tools/modbuild.py.
"""
import concurrent.futures as cf
import csv
import json
import os
import sys

ROOT = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import deadstrip  # noqa: E402
import image as im  # noqa: E402
import late_loads  # noqa: E402
import modbuild  # noqa: E402
import split  # noqa: E402
import tree  # noqa: E402

AS = 'mips-ps2-decompals-as -EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -I include -I .'
LD = 'mips-ps2-decompals-ld -EL'
NAME = 'SLUS_212.97'
RULES = '''# written by configure.py
builddir = build
ninja_required_version = 1.10

rule configure
  command = python3 configure.py
  generator = 1
  description = configure
rule as
  command = %s $in -o $out
  description = as $out
rule cc
  command = python3 tools/cc.py $in -o $out --dep $out.d
  depfile = $out.d
  deps = gcc
  restat = 1
  description = cc $in
rule deadstrip
  command = python3 tools/deadstrip.py $in --unit $unit $partial -o $out
  restat = 1
  description = fit $unit
rule ld
  command = %s $in -T $script -Map $map -o $out
  description = ld $out
rule raw
  command = mips-ps2-decompals-objcopy -O binary $in $out
  description = $out
''' % (AS, LD)


def write(path, text, always=False):
    """Only when it changed, so that ninja does not rebuild for nothing."""
    p = os.path.join(ROOT, path)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    if not always and os.path.exists(p):
        with open(p, encoding='utf-8') as f:
            if f.read() == text:
                return
    with open(p, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)


def source(unit):
    for ext in ('.cpp', '.c', '.s'):
        if os.path.exists(os.path.join(ROOT, 'src', unit + ext)):
            return 'src/' + unit + ext
    return None


def write_data(m, u, d):
    """The data of a unit out of the game's file, with the names the game has for it."""
    w = []
    for s, (a, e) in sorted(d.items()):
        if s == '.text' or a >= e:
            continue
        nobits = s in ('.bss', '.sbss')
        w.append('.section %s, "%s", @%s' % (s, 'a' if s == '.rodata' else 'wa', 'nobits' if nobits else 'progbits'))
        named = sorted({(x.addr, x.name) for x in m.symbols if x.kind in ('global', 'weak') and a <= x.addr < e})
        at = a
        for x, n in named + [(e, None)]:
            if x > at:
                w.append('.space 0x%X' % (x - at) if nobits else '.incbin "disc/%s", 0x%X, 0x%X' % (NAME, at - m.bias, x - at))
                at = x
            if n:
                w.append('.globl "%s"\n"%s":' % (n, n))
    p = 'build/asm/%s.data.s' % u
    write(p, '\n'.join(w) + '\n')
    return p


def given_names():
    """The names of config/symbols.csv, for assembly and sources of other files."""
    with open(split.SYMBOLS, newline='', encoding='utf-8') as f:
        return ['PROVIDE("%s" = %s);' % (r['name'], r['addr']) for r in csv.DictReader(f) if r['image'] == 'main']


def linker_script(m, table, objs, data):
    """ELF file = header, sections, then the parts that are not loaded. The output is taken out raw."""
    w = ['/* written by configure.py */', 'OUTPUT_ARCH(mips:5900)', 'ENTRY(ENTRYPOINT)',
         'INCLUDE asm/undefined_funcs.txt', 'INCLUDE asm/undefined_syms.txt', 'INCLUDE asm/names.ld', '_gp = 0x%X;' % m.gp, 'PROVIDE(_fbss = 0x%X);' % m.sections['.sbss'][0]]
    for x in m.symbols:                             # a second name for one address
        if x.kind in ('global', 'weak') and m.section(x.addr) and m.sym_at(x.addr) != x.name:
            w.append('%s = %s;' % (x.name, m.sym_at(x.addr)))
    w += given_names() + ['PROVIDE("%s" = 0);' % x.name for x in m.symbols if x.kind == 'import']     # filled in when a module is loaded
    w += ['SECTIONS', '{',
          '  .elf_header 0 : AT(0) { build/asm/elf_header.o(.data) }']
    for s in sorted(m.sections, key=lambda s: m.sections[s]):
        a, e = m.sections[s]
        nobits = s in ('.bss', '.sbss')
        w.append('  %s 0x%X %s: AT(0x%X)' % (s, a, '(NOLOAD) ' if nobits else '', a - m.bias))
        w.append('  {')
        if s == '.sndata':
            w.append('    build/asm/sndata.o(.sndata)')
        for u, d in table:
            if (u, s) in deadstrip.ONCE:
                w.append('    INCLUDE asm/%s.ld' % ('inline' if s == '.text' else 'vtables'))
            elif s in d and d[s][0] < d[s][1]:
                w.append('    . = 0x%X; %s(%s%s)' % (d[s][0] - a, objs[u] if s == '.text' else data.get(u, objs[u]), s, ' COMMON' if s == '.bss' else ''))
        w.append('    . = MAX(., 0x%X);' % (e - a))
        if s == '.bss':
            w.append('    PROVIDE(end = .); PROVIDE(_end = .);')
        w.append('  }%s' % ('' if nobits else ' = 0'))
    for off, n in split.raw_segments(m.data):
        w.append('  .raw_%s 0x%X : AT(0x%X) { build/asm/%s.o(.data) }' % (n, 0x10000000 + off, off, n))
    w += ['  /DISCARD/ : { *(*) }', '}']
    return '\n'.join(w) + '\n'


def parse(name):
    im.load(name)


def main():
    if sys.argv[1:2] in (['-h'], ['--help']):
        print(__doc__)
        return
    if not tree.inside():
        tree.run(['python3', 'configure.py'] + sys.argv[1:])
    with cf.ProcessPoolExecutor(8) as ex:           # the parsed images, where build/image_cache lacks them
        list(ex.map(parse, [n for n in im.names() if not im.cached(n)]))
    needs = 'build cc_needs: phony tools/cc.py tools/ps2as.py config/compiler.json config/functions.csv ' + ' '.join([late_loads.make(ROOT)] + [
        f for c in tree.compilers(ROOT) for f in tree.listing(ROOT, 'tools/compilers/' + c)])
    if '--modules' in sys.argv:
        write('build/modules.ninja', '\n'.join([RULES, needs] + modbuild.ninja(write, [])) + '\n')
        return
    split.split()
    m, table = im.load('main'), split.units()
    n = [RULES, needs]
    objs, data, manifest = {}, {}, []       # data: units whose data comes from the game's file
    for u, d in table:
        src = source(u)
        if src:
            objs[u] = 'build/src/%s.o' % u
            write('build/units/%s' % u, '%s %s\n' % (d, split.tail(u)))      # what a step depends on besides the object
            n.append('build build/cc/%s.o: cc %s | cc_needs config/units.csv' % (u, src))
            n.append('build %s: deadstrip build/cc/%s.o | tools/deadstrip.py tools/split.py tools/image.py config/symbols.csv build/units/%s\n  unit = %s\n  partial = %s' % (
                objs[u], u, u, u, '--partial' if deadstrip.partial(src) else ''))
            if deadstrip.partial(src) and any(a < e for s, (a, e) in d.items() if s != '.text'):
                data[u] = 'build/asm/%s.data.o' % u
                n.append('build %s: as %s | disc/%s' % (data[u], write_data(m, u, d), NAME))
            manifest.append({'src': src, 'images': ['main']})
        else:
            objs[u] = 'build/asm/%s.o' % u
            n.append('build %s: as %s | include/macro.inc' % (
                objs[u], ' '.join(split.FILE[s] % u for s in split.SECTIONS if s in d and d[s][0] < d[s][1])))
    raw = [x for _, x in split.raw_segments(m.data)] + ['elf_header']
    for x in raw:
        write('build/asm/%s.s' % x, '.section .data\n.incbin "asm/bin/%s.bin"\n' % x)
        n.append('build build/asm/%s.o: as build/asm/%s.s | asm/bin/%s.bin' % (x, x, x))
    n.append('build build/asm/sndata.o: as asm/sndata.s | include/macro.inc')
    write('build/%s.ld' % NAME, linker_script(m, table, objs, data))
    done = [u for u in objs if source(u)]       # the first copy of an inline function or a virtual table counts
    every = [objs[u] for u in done] + list(data.values()) + [objs[u] for u in objs if u not in done] + ['build/asm/%s.o' % x for x in raw] + ['build/asm/sndata.o']
    n.append('build build/%s.elf: ld %s | build/%s.ld asm/undefined_funcs.txt asm/undefined_syms.txt asm/names.ld asm/inline.ld asm/vtables.ld\n'
             '  script = build/%s.ld\n  map = build/%s.map' % (NAME, ' '.join(every), NAME, NAME, NAME))
    n.append('build build/out/%s: raw build/%s.elf' % (NAME, NAME))
    n.append('default build/out/%s' % NAME)
    n += modbuild.ninja(write, manifest)            # the modules: build/out/modules/*.rel
    n.append('build build.ninja: configure | configure.py tools/split.py tools/image.py tools/modbuild.py '
             'config/units.csv config/sections.csv config/module_sections.csv config/symbols.csv config/not_rebuilt.txt')
    write('build.ninja', '\n'.join(n) + '\n', always=True)
    write('build/manifest.json', json.dumps({'units': manifest}, indent=1) + '\n')
    print('configure: %d units and %d modules, %d sources in src/ (%d not complete)' % (
        len(table), len(modbuild.tables()), len(manifest),
        sum(deadstrip.partial(x['src']) for x in manifest)))


if __name__ == '__main__':
    main()
