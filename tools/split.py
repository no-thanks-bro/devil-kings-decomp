#!/usr/bin/env python3
"""Take the main program (disc/SLUS_212.97) apart into assembly: writes asm/.

    tools/dk.sh python3 tools/split.py [--force]      configure.py calls it; does nothing when asm/ is current

    asm/<unit>.s                       the code of a unit
    asm/data/<unit>.<section>.s        its .data, .rodata, ... (names as splat gives them)
    asm/sndata.s                       the symbol table of the SN loader, by name
    asm/inline.s, asm/data/inline.data.s   every inline function and virtual table in a section of its own (tools/deadstrip.py)
    asm/inline.ld, asm/vtables.ld      their places; asm/names.ld: the names made up here, for the linker
    asm/bin/*.bin                      ELF header, section table and vector unit overlays: raw
    asm/undefined_*.txt                names for addresses that are not in any section

The disassembly is made by splat: the code unit by unit, every other section in one piece. cut() then divides those
at the places of the units, so that a corrected place takes a second and not a new disassembly. It all comes from
  - the section table of the ELF,
  - config/units.csv: the source files and where the code of each one starts,
  - config/sections.csv: where each one starts in the other sections (empty or no line = it has nothing
    there; it ends where the next one starts), and two pieces of library code: crt0, lib.
    `lib` has the linker's lists and the vector unit programs too, `inline` the virtual tables. The starts come
    from the blocks of literals (tools/units.py) and from the users of every variable. A start in .data or .bss can
    be some shared variables off: move it when a unit shows it,
  - the names and function boundaries of tools/image.py. The names in config/symbols.csv are not used here:
    they are second names for the addresses (configure.py), so that a new name does not split everything anew.

"""
import collections
import csv
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import deadstrip  # noqa: E402
import image as im  # noqa: E402

ROOT = im.ROOT
UNITS = os.path.join(ROOT, 'config', 'units.csv')
PLACES = os.path.join(ROOT, 'config', 'sections.csv')
SYMBOLS = os.path.join(ROOT, 'config', 'symbols.csv')
ASM = os.path.join(ROOT, 'asm')
TMP = os.path.join(ROOT, 'build', 'split')
WHOLE = os.path.join(TMP, 'whole')
STAMP = os.path.join(TMP, 'stamp')
ADDRESS = re.compile(r'    /\* (?:[0-9A-F]+ )?([0-9A-F]{8})\b[^*]*\*/ +\.')   # the letters of a string follow it in a comment alone
# the order of the sections in the file; .sndata belongs to the linker, not to a unit
SECTIONS = ['.text', '.data', '.rodata', '.gcc_except_table', '.sbss', '.bss']
KIND = {'.text': 'asm', '.data': 'data', '.rodata': 'rodata', '.gcc_except_table': 'gcc_except_table', '.sdata': 'sdata',
        '.sbss': 'sbss', '.bss': 'bss'}
FILE = {'.text': 'asm/%s.s', '.data': 'asm/data/%s.data.s', '.rodata': 'asm/data/%s.rodata.s',
        '.gcc_except_table': 'asm/data/%s.gcc_except_table.s', '.sdata': 'asm/data/%s.sdata.s',
        '.sbss': 'asm/data/%s.sbss.s', '.bss': 'asm/data/%s.bss.s'}


def units():
    """[(unit, {section: (start, end)})] in link order."""
    ends = {s: b for s, (a, b) in im.load('main').sections.items()}
    with open(UNITS, newline='', encoding='utf-8') as f:
        text = {r['unit']: r['start'] for r in csv.DictReader(f)}
    with open(PLACES, newline='', encoding='utf-8') as f:
        rows = {r['unit']: r for r in csv.DictReader(f)}
    for u, r in rows.items():
        if bool(r['.text']) == (u in text):
            sys.exit('config/sections.csv: %s needs its .text in exactly one of units.csv and sections.csv' % u)
        text.setdefault(u, r['.text'])
    names = sorted(text, key=lambda u: int(text[u], 16))
    out = [(u, {}) for u in names]
    for s in SECTIONS:
        end = ends[s]
        for u, d in reversed(out):
            v = text[u] if s == '.text' else rows.get(u, {}).get(s)
            if v:
                a = int(v, 16)
                if a > end or (a == ends[s] and s == '.text'):   # equal starts: the first unit has no code left
                    sys.exit('config/sections.csv: %s of %s starts after the next unit' % (s, u))
                d[s] = (a, end)
                end = a
        if end != im.load('main').sections[s][0]:
            sys.exit('config/sections.csv: no unit at the start of ' + s)
    return out


def section_headers(d):
    off, = struct.unpack_from('<I', d, 32)
    size, num, names = struct.unpack_from('<3H', d, 46)
    raw = [struct.unpack_from('<10I', d, off + size * i) for i in range(num)]
    base = raw[names][4]
    return off, [(d[base + r[0]:d.index(b'\0', base + r[0])].decode(),) + r[1:] for r in raw]


def raw_segments(d):
    """The parts of the file that are not loaded: [(file offset, name)]."""
    off, heads = section_headers(d)
    end = max(h[4] + h[5] for h in heads if h[3] and h[5] and h[1] != 8)
    out = [(end, 'gap')]
    for h in heads:
        if not h[3] and h[5]:
            n = 'vu_overlays' if h[0].startswith('.DVP.overlay.') else h[0].strip('.').replace('.', '_')
            if n not in [x for _, x in out]:
                out.append((h[4], n))
    return sorted(out + [(off, 'section_table')])


def write_symbols(m, path):
    with open(path, 'w', encoding='utf-8') as o:
        seen = set()
        for f in m.funcs:
            o.write('%s = 0x%X; // type:func size:0x%X\n' % (f.name, f.addr, f.size))
            seen.add(f.addr)
        for a in m.residue:
            o.write('leftover_%08X = 0x%X; // type:func size:0x8\n' % (a, a))
            seen.add(a)
        named = [(s.addr, s.name) for s in m.symbols if s.kind in ('global', 'weak')]
        for a, n in named:
            if a not in seen and m.section(a):
                seen.add(a)
                o.write('%s = 0x%X;\n' % (n, a))


def config(m, table):
    off = lambda a: a - m.bias  # noqa: E731
    sub = []
    for s in SECTIONS:
        for name, d in table if s == '.text' else [('whole', m.sections)]:
            if s in d and d[s][0] < d[s][1]:
                a = d[s][0]
                sub.append({'type': KIND[s], 'vram': a, 'name': name} if s in ('.sbss', '.bss') else [off(a), KIND[s], name])
        if s == '.data':
            sub.append([off(m.sections['.sndata'][0]), 'bin', 'sndata'])
    raw = raw_segments(m.data)
    segs = [{'name': 'elf_header', 'type': 'bin', 'start': 0},
            {'name': 'main', 'type': 'code', 'start': off(m.sections['.text'][0]), 'vram': m.sections['.text'][0],
             'bss_size': m.sections['.bss'][1] - m.bias - raw[0][0], 'subsegments': sub}]
    segs += [{'name': n, 'type': 'bin', 'start': a} for a, n in raw] + [[len(m.data)]]
    return {'name': 'Devil Kings (USA)', 'sha1': hashlib.sha1(m.data).hexdigest(), 'segments': segs, 'options': {
        'basename': 'SLUS_212.97', 'target_path': 'disc/SLUS_212.97', 'base_path': '../..',
        'platform': 'ps2', 'compiler': 'EEGCC', 'gp_value': m.gp,
        'asm_path': 'asm', 'asset_path': 'asm/bin', 'src_path': 'build/split/src', 'build_path': 'build',
        'cache_path': 'build/split/cache', 'ld_script_path': 'build/split/unused.ld',
        'symbol_addrs_path': ['build/split/symbols.txt'],
        'undefined_funcs_auto_path': 'asm/undefined_funcs.txt', 'undefined_syms_auto_path': 'asm/undefined_syms.txt',
        'section_order': SECTIONS,
        'find_file_boundaries': False, 'create_c_files': False, 'generate_asm_macros_files': False,
        'pair_rodata_to_text': False, 'disasm_unknown': True, 'string_encoding': 'ASCII', 'data_string_encoding': 'ASCII',
        'rodata_string_guesser_level': 2, 'data_string_guesser_level': 2}}


def write_sndata(m, path):
    """The loader's symbol table: header, names, entries {name, address, kind << 16 | hash of the name}."""
    lo, hi = m.sections['.sndata']
    hi = next(a for s, (a, _) in m.sections.items() if s == '.rodata')
    tab, n = m.header['symbols']
    word = m.word
    names, out = {0: None}, ['.section .sndata, "wa"', '', 'dlabel __sn_symbol_table']
    first = min(word(tab + 12 * i) for i in range(n) if word(tab + 12 * i))
    head = {3: 'sn_symbols', 1: 'sn_symbols', 8: 'sn_symbols_end'}
    known = {'sn_symbols': tab, 'sn_symbols_end': tab + 12 * n}
    for i in range((first - lo) // 4):
        v = word(lo + 4 * i)
        out.append('    .word %s' % (head[i] if i in head and v == known[head[i]] else '0x%X' % v))
    out.append('')
    a = first
    for i in range(n):
        p = word(tab + 12 * i)
        if p and p not in names:
            if p != a:
                sys.exit('split.py: the names of .sndata are not in one run')
            s = m.data[p - m.bias:m.data.index(b'\0', p - m.bias)].decode('ascii')
            names[p] = s
            out.append('.Ln%d: .asciz "%s"' % (i, s))
            a += len(s) + 1
    out += ['    .balign 4', '', 'sn_imports:']         # relocations against symbols of the modules
    out += ['    .word 0x%X' % word(x) for x in range((a + 3) & ~3, tab, 4)]
    out += ['', 'sn_symbols:']
    for i in range(n):
        p, v, f = (word(tab + 12 * i + 4 * k) for k in range(3))
        sym = m.symbols[i]
        by_name = sym.kind in ('global', 'weak') and m.section(v) and sym.name != '__sn_symbol_table'
        out.append('    .word %s, %s, 0x%X' % ('.Ln%d' % i if p else 0, '"%s"' % sym.name if by_name else '0x%X' % v, f))
    out.append('sn_symbols_end:')
    rest = [word(x) for x in range(tab + 12 * n, hi, 4)]
    while rest and rest[-1] == 0:
        rest.pop()
    out += ['    .word 0x%X' % v for v in rest]
    with open(path, 'w', encoding='utf-8') as o:
        o.write('.include "macro.inc"\n\n' + '\n'.join(out) + '\n')


class Unit:
    """A file of main as tools/deadstrip.py needs it for a compiled source."""

    def __init__(self, unit):
        self.m = m = im.load('main')
        table = dict(units())
        names = collections.defaultdict(list)
        for x in m.symbols:
            if x.kind in ('global', 'weak') and m.section(x.addr):
                names[x.addr].append((x.name, x.kind == 'weak'))
        self.info = deadstrip.unit_info(m, unit, table[unit], [table['inline']['.data']], tail(unit), names,
                                        lambda a: names[m.word(a)][0][0] if m.word(a) in names else None)
        with open(SYMBOLS, newline='', encoding='utf-8') as f:      # static functions that have a name in the source
            self.info['names'] = {'func_%08X' % int(r['addr'], 16): r['name'] for r in csv.DictReader(f) if r['image'] == 'main'}


def tail(unit):
    """(start, end) of the inline functions of a file."""
    with open(UNITS, newline='', encoding='utf-8') as f:
        rows = {r['unit']: int(r['inline'], 16) for r in csv.DictReader(f) if r['inline']}
    if unit not in rows:
        return 0, 0
    return rows[unit], min([a for a in rows.values() if a > rows[unit]], default=dict(units())['inline']['.text'][1])


def write_once(m, table, whole):
    """asm/inline.s and asm/data/inline.data.s with every inline function and virtual table in a section of its own;
    asm/inline.ld and asm/vtables.ld put them in their places."""
    names = {x.addr: x.name for x in reversed(m.symbols) if x.kind in ('global', 'weak')}
    for s, text, ld in (('.text', whole, 'inline.ld'), ('.data', None, 'vtables.ld')):
        path = os.path.join(ROOT, FILE[s] % 'inline')
        if text is None:
            with open(path, encoding='utf-8') as f:
                text = f.read()
        prefix, (a, b) = deadstrip.ONCE['inline', s], dict(table)['inline'][s]
        im.save(path, '\n'.join(['.include "macro.inc"', '.set noat', '.set noreorder'] + deadstrip.once(text.split('\n'), prefix)) + '\n')
        im.save(os.path.join(ASM, ld), ''.join('. = 0x%X; *("%s%s")\n' % (x - m.sections[s][0], prefix, names[x])
                                               for x in sorted(names) if a <= x < b))


def write_names():
    """asm/names.ld: the names that splat made up (func_, D_, .L), for the other objects of the program."""
    out = {}
    for d in (ASM, os.path.join(ASM, 'data')):
        for n in os.listdir(d):
            if n.endswith('.s'):
                with open(os.path.join(d, n), encoding='utf-8') as f:
                    out.update((x[0], int(x[1], 16)) for x in re.findall(r'^ *[adgj]label ((?:\w+_|\.L)([0-9A-F]{8}))$', f.read(), re.M))
    im.save(os.path.join(ASM, 'names.ld'), ''.join('PROVIDE("%s" = 0x%X);\n' % x for x in sorted(out.items())))


def cut(text, places, data):
    """The assembly of a whole section (splat's, with addresses in the comments) -> {unit: the text of its part}.

    places: [(unit, start, end)] in order. A start in the middle of a line's bytes takes them from the program instead."""
    head, _, body = text.partition('/* Generated by')
    body = body[body.index('\n') + 1:]
    items, early = [], []                               # [address, lines in front and at it, lines behind it]
    for x in body.split('\n'):
        m = ADDRESS.match(x)
        if m:
            items.append([int(m.group(1), 16), early + [x], []])
            early = []
        elif items and (x.startswith('enddlabel') or x.startswith('    /*') and not early):
            items[-1][2].append(x)
        else:
            early.append(x)
    out, k = {}, 0
    for u, lo, hi in places:
        w = []
        while k < len(items) and items[k][0] < hi:
            at, front, behind = items[k]
            end = items[k + 1][0] if k + 1 < len(items) else places[-1][2]
            if at < lo or end > hi:                     # only a part of it belongs to this unit
                x, y = max(at, lo), min(end, hi)
                w += [t for t in front[:-1] if at >= lo and not t.startswith('.align')]
                w += ['    /* %X %08X */ %s' % (x, x, '.space 0x%X' % (y - x) if data is None else '.byte ' + ', '.join('0x%02X' % c for c in data(x, y)))]
                w += behind if end <= hi else []
            else:                                       # .align counts from the start of the unit, which can be any word
                w += ['.org 0x%X' % (at - lo) if t.startswith('.align') else t for t in front] + behind
            if end > hi:
                break
            k += 1
        here = {t.split()[1].rstrip(',') for t in w if t.startswith('dlabel')}
        w = [t for t in w if not t.startswith('enddlabel') or t.split()[1] in here]     # a variable cut in two has no size
        if not w:
            sys.exit('split.py: nothing in the assembly of %s for %s' % (head.split('.section ')[1].split(',')[0], u))
        out[u] = head + '\n'.join(w).rstrip('\n') + '\n'
    return out


def hashed(*parts):
    with open(os.path.abspath(__file__), 'rb') as f:
        return hashlib.sha1(f.read() + b'\0'.join(x if isinstance(x, bytes) else repr(x).encode() for x in parts)).hexdigest()


def keys():
    """-> (hash of all that the work of splat depends on: the program, what tools/image.py finds in it, where the code
    of every unit starts; the same with the places of the units in the other sections)."""
    m, table = im.load('main'), units()
    with open(deadstrip.__file__.replace('.pyc', '.py'), 'rb') as f:
        own = f.read()
    whole = hashed(m.data, m.bias, m.gp, m.header, m.sections, m.residue, [(x.addr, x.name, x.kind) for x in m.symbols],
                   [(f.addr, f.size, f.name) for f in m.funcs], [(u, d['.text']) for u, d in table])
    return whole, hashed(whole, table, own)


def disassemble(m, table):
    """splat: asm/<unit>.s, and every other section in one piece in build/split/whole/. Takes half a minute."""
    import yaml
    shutil.rmtree(TMP, ignore_errors=True)
    os.makedirs(WHOLE)
    for n in set(os.listdir(ASM)) - {'modules'}:    # asm/ itself is a mounted volume; modules/ is of tools/modsplit.py
        p = os.path.join(ASM, n)
        shutil.rmtree(p) if os.path.isdir(p) else os.remove(p)
    write_symbols(m, os.path.join(TMP, 'symbols.txt'))
    y = os.path.join(TMP, 'SLUS_212.97.yaml')
    with open(y, 'w', encoding='utf-8') as f:
        yaml.safe_dump(config(m, table), f, sort_keys=False)
    r = subprocess.run(['splat', 'split', y], capture_output=True, text=True, cwd=ROOT)
    with open(os.path.join(TMP, 'splat.log'), 'w') as f:
        f.write(r.stdout + r.stderr)
    if r.returncode:
        sys.exit(r.stdout[-3000:] + r.stderr[-3000:] + 'split.py: splat failed')
    for s in SECTIONS[1:]:
        shutil.move(os.path.join(ROOT, FILE[s] % 'whole'), os.path.join(WHOLE, s))
    shutil.move(os.path.join(ASM, 'inline.s'), os.path.join(WHOLE, 'inline'))
    write_sndata(m, os.path.join(ASM, 'sndata.s'))


def split(force=False):
    """-> True when something in asm/ was written anew."""
    whole, all_ = keys()
    old = []
    if not force and os.path.exists(STAMP):
        with open(STAMP) as f:
            old = f.read().split()
    if old == [whole, all_]:
        return False
    m, table = im.load('main'), units()
    if not old or old[0] != whole:
        disassemble(m, table)
    elif os.path.exists(STAMP):
        os.remove(STAMP)                            # not current until everything is written
    files = set()
    for s in SECTIONS[1:]:
        with open(os.path.join(WHOLE, s), encoding='utf-8') as f:
            text = f.read()
        nobits = s in ('.sbss', '.bss')
        if s == '.bss':                             # so that common variables of C units can be merged with them
            text = re.sub(r'(\.section \.bss[^\n]*\n)', r'\1.align 3\n', text, count=1)
        places = [(u, *d[s]) for u, d in table if s in d and d[s][0] < d[s][1]]
        for u, t in cut(text, places, None if nobits else lambda a, b: m.data[a - m.bias:b - m.bias]).items():
            im.save(os.path.join(ROOT, FILE[s] % u), t)
            files.add(os.path.basename(FILE[s] % u))
    for n in os.listdir(os.path.join(ASM, 'data')):
        if n not in files:
            os.remove(os.path.join(ASM, 'data', n))
    with open(os.path.join(WHOLE, 'inline'), encoding='utf-8') as f:
        write_once(m, table, f.read())
    write_names()
    with open(STAMP, 'w') as f:
        f.write('%s %s' % (whole, all_))
    return True


if __name__ == '__main__':
    if '-h' in sys.argv or '--help' in sys.argv:
        print(__doc__)
    else:
        print('split: ' + ('asm/ written' if split('--force' in sys.argv) else 'asm/ is current'))
