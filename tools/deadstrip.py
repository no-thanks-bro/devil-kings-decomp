#!/usr/bin/env python3
"""Compiled object -> the object that is linked: compares it with the file's place in the game and fills the gaps.

    tools/dk.sh python3 tools/deadstrip.py OBJ --unit cCockpit [--partial] -o OUT             (a step of build.ninja)
    tools/dk.sh python3 tools/deadstrip.py OBJ --module r012 --unit r012 [--partial] -o OUT

How the original linker put the program together: the .text of every file, the libraries, and behind them the
sections `.gnu.linkonce.t.*`, one for every inline or template function, and the first copy of each only. Virtual
tables (`.gnu.linkonce.d._vt$*`) stand in the same way behind all other .data. Nothing was removed. So the compiler's object can
be linked nearly as it is. Every function and table that is not compiled yet has a section of the same name in the
assembly, which stands behind all compiled files on the linker's command line (tools/split.py, tools/modsplit.py): it
counts only as long as no compiled file has it.

Checked here, an error stops the build:
  - the functions in .text are those of the file in the game, in its order. A static function has no name in the
    game (func_...): only its place counts. In main its name comes from config/symbols.csv;
  - every inline function and virtual table that the compiler wrote is in the game, a table with the same entries.
    An inline function belongs to the first file that has it (column `inline` of config/units.csv and
    config/module_sections.csv); the copy in a later file is taken out here;
  - a complete file has all its inline functions, and each section has the size of its place.

A file that is not complete (INCLUDE_ASM or INCLUDE_DATA of include/include_asm.h; --partial):
  - each INCLUDE_ASM left a function of two words, which gets the code of the game, in a module with its relocations;
  - its inline functions need no line: those that the compiler does not write come from the assembly;
  - every written function must already be the game's: the same size and words;
  - .data, .rodata and .bss come from the game's file, so the object's own go: a variable with a name becomes a
    reference to that name (its contents are compared here), a literal or static variable the address that the
    game's code has at the same instruction (tools/progress.py compares what stands there).
"""
import argparse
import functools
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
STUB = 0x00DEC0DE                                       # first word of an INCLUDE_ASM
LOCAL, GLOBAL, WEAK = 0, 1, 2
FUNC, SECTION = 2, 3
ABS = 0xFFF1
R32, R26, HI16, LO16 = 2, 4, 5, 6
MASK = {R32: 0, R26: 0xFC000000, HI16: 0xFFFF0000, LO16: 0xFFFF0000}     # what the linker leaves of a field
# the places of the sections of their own: (row of the table of units, section) -> what their names begin with
ONCE = {('inline', '.text'): '.gnu.linkonce.t.', ('inline', '.data'): '.gnu.linkonce.d.', ('vtables', '.data'): '.gnu.linkonce.d.',
        ('vtables', '.gcc_except_table'): '.gnu.linkonce.d.'}      # behind the exception table: all of r000, r003, r006, r010, and the
                                                                   # table of the class cEPlNN in its module (not in cEPl01, cEPl13)
SECTIONS = ('.text', '.data', '.rodata', '.bss')        # of a compiled object, besides those of inline functions


class Error(Exception):
    pass


class Elf:
    """A relocatable MIPS object with REL sections, taken apart and written again."""

    def __init__(self, data):
        if data[:7] != b'\x7fELF\x01\x01\x01':
            raise Error('not a little-endian ELF32 object')
        self.head = bytearray(data[:52])
        off, = struct.unpack_from('<I', data, 32)
        n, names = struct.unpack_from('<2H', data, 48)
        self.sh = [list(struct.unpack_from('<10I', data, off + 40 * i)) for i in range(n)]
        self.body = [bytearray(data[s[4]:s[4] + s[5]]) if s[1] not in (0, 8) else bytearray() for s in self.sh]
        self.name = [self.cstr(names, s[0]) for s in self.sh]
        self.symtab = next(i for i, s in enumerate(self.sh) if s[1] == 2)
        self.strtab = self.sh[self.symtab][6]
        self.index = {}                                     # name -> symbol, see symbol()
        b = self.body[self.symtab]
        self.syms = [list(struct.unpack_from('<3I2BH', b, k)) for k in range(0, len(b), 16)]
        self.rels = {s[7]: [list(struct.unpack_from('<2I', self.body[i], k)) for k in range(0, len(self.body[i]), 8)]
                     for i, s in enumerate(self.sh) if s[1] == 9}
        self.relsec = {s[7]: i for i, s in enumerate(self.sh) if s[1] == 9}
        if any(s[1] == 4 for s in self.sh):
            raise Error('RELA sections are not supported')

    def cstr(self, sec, off):
        b = self.body[sec]
        return b[off:b.index(b'\0', off)].decode('latin-1')

    def sym_name(self, s):
        return self.cstr(self.strtab, s[0])

    def rename(self, s, name):
        s[0] = len(self.body[self.strtab])
        self.body[self.strtab] += name.encode('latin-1') + b'\0'
        self.index = {}

    def symbol(self, name):
        """Index of a symbol with this name, a new undefined one if there is none."""
        if not self.index:
            self.index = {self.sym_name(s): k for k, s in enumerate(self.syms) if s[3] >> 4 != LOCAL}
        if name not in self.index:
            index = self.index
            self.syms.append([0, 0, 0, GLOBAL << 4, 0, 0])
            self.rename(self.syms[-1], name)
            self.index = index
            index[name] = len(self.syms) - 1
        return self.index[name]

    def drop(self, sec):
        """Take out a section of its own with the function or table in it: the name becomes a reference to another file's copy."""
        names, = struct.unpack_from('<H', self.head, 50)
        self.sh[sec][0], self.sh[sec][2], self.sh[sec][5] = len(self.body[names]), 0, 0      # ld would count a copy by its name
        self.body[names] += b'.dropped\0'
        self.name[sec], self.body[sec] = '.dropped', bytearray()
        if sec in self.rels:
            self.rels[sec] = []
        for s in self.syms:
            if s[5] == sec and s[3] & 15 != SECTION:
                s[1:] = [0, 0, GLOBAL << 4, 0, 0]

    def need_rels(self, sec):
        """A section without relocations gets a list for them."""
        if sec in self.rels:
            return
        names, = struct.unpack_from('<H', self.head, 50)
        name = '.rel' + self.name[sec]
        self.sh.append([len(self.body[names]), 9, 0, 0, 0, 0, self.symtab, sec, 4, 8])
        self.body[names] += name.encode('latin-1') + b'\0'
        self.body.append(bytearray())
        self.name.append(name)
        self.rels[sec], self.relsec[sec] = [], len(self.sh) - 1
        struct.pack_into('<H', self.head, 48, len(self.sh))

    def pack(self):
        self.body[self.symtab] = bytearray(b''.join(struct.pack('<3I2BH', *s) for s in self.syms))
        for t, r in self.rels.items():
            self.body[self.relsec[t]] = bytearray(b''.join(struct.pack('<2I', *x) for x in r))
        out = bytearray(self.head)
        for s, b in zip(self.sh, self.body):
            if s[1] == 0:
                continue
            out += bytes(-len(out) % max(4, s[8]))
            s[4] = len(out)
            if s[1] != 8:
                s[5] = len(b)
                out += b
        out += bytes(-len(out) % 4)
        struct.pack_into('<I', out, 32, len(out))
        return bytes(out + b''.join(struct.pack('<10I', *s) for s in self.sh))


def word(b, o):
    return struct.unpack_from('<I', b, o)[0]


def signed(w):
    return (w & 0xFFFF ^ 0x8000) - 0x8000


def once(lines, prefix):
    """The assembly of the inline functions or the virtual tables: each one in the section that the compiler gives it."""
    out, name = [], None
    flags = 'ax' if prefix.endswith('.t.') else 'aw'
    for x in lines:
        w = x.split()
        if w and w[0] in ('glabel', 'weaklabel', 'dlabel', 'weakdlabel') and not name:
            name = w[1]
            out += ['', '.section "%s%s", "%s"' % (prefix, name, flags), '.align 3' if flags == 'ax' else '']
        if name:
            out.append(x.strip() if x.startswith('.align') else x)
        if w and w[0] in ('endlabel', 'enddlabel') and w[1] == name:
            name = None
    return out


def unit_info(m, unit, places, tables, tail, names, target):
    """What fit() has to know of a file: functions, inline: [[name, address, size]] in order; once: the inline
    functions of all files, tables: {virtual table: (address, size)}, sections: {section: (start, end)}, data: {variable: address};
    entry(address) -> the names of what a word of a table points to; why(name): a remark on a name that is not in once.
    tables: where the virtual tables stand, [(start, end)]; tail: the file's part of the inline functions; names: {address: [(name, weak)]}"""
    inside = lambda a: any(x <= a < y for k, (x, y) in places.items() if k != '.text')  # noqa: E731
    rows = lambda lo, hi: [[f.name, f.addr, f.size] for f in m.funcs if lo <= f.addr < hi]  # noqa: E731
    table = {names[a][0][0]: (a, b - a) for lo, hi in tables for here in [sorted(a for a in names if lo <= a < hi)] for a, b in zip(here, here[1:] + [hi])}
    kinds = {x.name: x.kind for x in m.symbols}
    where = {n: a for a, ns in names.items() for n, _ in ns}

    def entry(a):
        n = target(a)
        return {n} | {x for x, _ in names.get(where.get(n), ())} if n else set()

    def why(n):
        return {'import': ' (the module takes it from the main program: it is not inline)',
                'global': ' (there it is an ordinary function: it is not inline)'}.get(kinds.get(n), '')
    return {'functions': rows(*places.get('.text', (0, 0))), 'inline': rows(*tail),
            'once': {n for n, k in kinds.items() if k == 'weak'}, 'tables': table,
            'sections': places, 'data': {n: a for a, ns in names.items() if inside(a) for n, _ in ns}, 'entry': entry, 'why': why}


class Function:
    """A function of the object: its symbol, its place in the object, and the game's function: at, long, name there."""

    def __init__(self, e, k, sec):
        s = e.syms[k]
        self.sym, self.sec, self.lo, self.hi, self.name = k, sec, s[1], s[1] + s[2], e.sym_name(s)
        self.static = s[3] >> 4 == LOCAL
        self.stub = s[2] == 8 and word(e.body[sec], s[1]) == STUB
        self.at = self.long = self.theirs = None

    def game(self, row):
        self.theirs, self.at, self.long = row


def functions(e, sec):
    out = sorted((Function(e, k, sec) for k, s in enumerate(e.syms) if s[5] == sec and s[3] & 15 == FUNC), key=lambda f: f.lo)
    for f, g in zip(out, out[1:] + [None]):
        if f.hi == f.lo or f.hi & 3 or f.lo & 7 or g and g.lo < f.hi:
            raise Error('%s: no size, not at a multiple of 8, or two functions at one place' % f.name)
    return out


def ordinary(e, unit, module):
    """The functions of .text, each with the game's: the same ones in the same order."""
    out = functions(e, e.name.index('.text')) if '.text' in e.name else []
    here = unit['functions']
    for i in range(max(len(out), len(here))):
        have, want = out[i] if i < len(out) else None, here[i] if i < len(here) else None
        nameless = want and want[0].startswith('func_')
        given = unit.get('names', {}).get(want[0]) if want else None
        if have and want and (have.name in (want[0], given) or nameless and not given and (have.static or have.stub)):
            have.game(want)
            continue
        if have and nameless and not given and not have.static:
            raise Error('%s stands where the game has %s, a function without a name: it has to be static, or another one is missing' % (have.name, want[0]))
        raise Error('function %d of the file is %s in the game, %s in the source' % (
            i + 1, want[0] if want else 'nothing', have.name if have else 'nothing'))
    return out


def inline(e, unit, partial):
    """The sections of their own: inline functions and virtual tables. -> the functions that belong to this file; the
    copies of functions that an earlier file has are taken out."""
    out, theirs = [], {f[0]: f for f in unit['inline']}
    for i, n in enumerate(e.name):
        if not n.startswith('.gnu.linkonce.') or e.sh[i][1] != 1:
            continue
        kind, n = n[14:16], n[16:]
        if kind == 't.':
            f = functions(e, i)
            if len(f) != 1 or f[0].name != n or f[0].lo:
                raise Error('section of %s: one function was expected' % n)
            if n in theirs:
                f[0].game(theirs[n])
                out += f
            elif n in unit['once']:
                e.drop(i)
            else:
                raise Error('the source gives an inline function that the game does not have: %s%s' % (n, unit['why'](n)))
        elif kind == 'd.' and n not in unit['tables']:
            raise Error('the source gives a virtual table that the game does not have: %s' % n)
        elif kind not in ('t.', 'd.'):
            raise Error('unknown section %s' % e.name[i])
    lost = [n for n in theirs if n not in [f.name for f in out]]
    if lost and not partial:
        raise Error('%d inline functions of the file are not in the source yet: %s (INCLUDE_DATA keeps the file open)' % (len(lost), ' '.join(lost)))
    return out


def check_tables(e, unit):
    """A virtual table must be the game's: size and entries."""
    for i, n in enumerate(e.name):
        if not n.startswith('.gnu.linkonce.d.') or e.sh[i][1] != 1:
            continue
        n, body = n[16:], e.body[i]
        at, size = unit['tables'][n]
        ours = {off: e.sym_name(e.syms[info >> 8]) for off, info in e.rels.get(i, [])}
        for off in range(4, max(size, len(body)), 8):
            want = unit['entry'](at + off) if off < size else set()
            if ours.get(off) not in (want or {None}):
                raise Error('%s: entry %d is %s in the game, %s in the source' % (
                    n, off // 8, ' '.join(sorted(want)) or 'nothing', ours.get(off, 'nothing')))


def same(e, f, read, module):
    """A function of a file that is not complete must already be the game's: size, words, places of the addresses."""
    if f.hi - f.lo != f.long:
        raise Error('%s has 0x%X bytes, 0x%X in the game (tools/try.py shows the difference)' % (f.name, f.hi - f.lo, f.long))
    fields = {off: MASK.get(info & 255, 0xFFFFFFFF) for off, info in e.rels.get(f.sec, []) if f.lo <= off < f.hi}
    for off in range(f.lo, f.hi, 4):
        at = f.at + off - f.lo
        if (word(e.body[f.sec], off) ^ read(at)) & fields.get(off, 0xFFFFFFFF):
            raise Error('%s differs from the game at +0x%X (tools/try.py shows the difference)' % (f.name, off - f.lo))
        if module and (module.reloc(at) is None) != (off not in fields):
            raise Error('%s: at +0x%X only one of game and source has an address' % (f.name, off - f.lo))


def from_game(e, module, read, at):
    """The word of the game at an address and, in a module, its relocation -> (word, symbol << 8 | type or None, addend)"""
    r = module and module.reloc(at)
    if not r:
        return read(at), None, 0
    ty, name, add = r
    w = read(at) & MASK[ty]
    w |= add >> 2 & 0x3FFFFFF if ty == R26 else add + 0x8000 >> 16 & 0xFFFF if ty == HI16 else \
        add & 0xFFFF if ty == LO16 else add & 0xFFFFFFFF
    return w, e.symbol(name) << 8 | ty, add


def code_of(e, f, read, module):
    """The bytes of a function in a file that is not complete, and its relocations [[offset in it, info]]: an INCLUDE_ASM
    as the game has it; else the source's own, but literals and variables of this file at the game's address."""
    if f.stub:
        got = {o: from_game(e, module, read, f.at + o) for o in range(0, f.long, 4)}
        rel = [(o, r & 255, r >> 8) for o, (_, r, _) in got.items() if r is not None]
        if rel:
            import mkrel                                # the linker wants every %hi in front of its %lo
            rel = mkrel.first_free_lo(rel, {o: (r >> 8, add) for o, (_, r, add) in got.items() if r is not None})
        return b''.join(struct.pack('<I', w) for w, _, _ in got.values()), [[o, s << 8 | ty] for o, ty, s in rel]
    body, rel = bytearray(e.body[f.sec][f.lo:f.hi]), []
    for off, info in e.rels.get(f.sec, []):
        if not f.lo <= off < f.hi:
            continue
        s = e.syms[info >> 8]
        if s[5] and s[3] & 15 != FUNC and (s[3] >> 4 == LOCAL or s[3] & 15 == SECTION):
            w, info, _ = from_game(e, module, read, f.at + off - f.lo)
            struct.pack_into('<I', body, off - f.lo, w)
        if info is not None:
            rel.append([off - f.lo, info])
    if module and any(info & 255 == HI16 for _, info in rel):
        import mkrel                                    # the assembler may have put a %hi in front of a %lo of another function
        key = {o: module.reloc(f.at + o)[1:] for o, _ in rel}
        rel = [[o, s << 8 | ty] for o, ty, s in mkrel.first_free_lo(sorted((o, i & 255, i >> 8) for o, i in rel), key)]
    return bytes(body), rel


def check_data(e, unit, bytes_of):
    """The variables with a name that the source of a file defines, which is not complete, against the game's."""
    for s in e.syms:
        a = unit['data'].get(e.sym_name(s))
        if a is None or s[3] >> 4 == LOCAL or not 0 < s[5] < len(e.sh) or e.sh[s[5]][1] == 8 or e.name[s[5]].startswith('.gnu.'):
            continue
        ours, theirs = e.body[s[5]][s[1]:s[1] + s[2]], bytearray(bytes_of(a, s[2]))
        for off, _ in e.rels.get(s[5], []):             # addresses in it: `tools/try.py --data` compares them
            if s[1] <= off < s[1] + s[2]:
                ours[off - s[1]:off - s[1] + 4] = theirs[off - s[1]:off - s[1] + 4] = bytes(4)
        if ours != theirs:
            raise Error('%s differs from the game at byte 0x%X' % (
                e.sym_name(s), next((i for i, (x, y) in enumerate(zip(ours, theirs)) if x != y), len(theirs))))


def without_data(e):
    """The object's own data goes; the linker finds the variables with a name in the game's."""
    own = {i for i, s in enumerate(e.sh) if s[2] & 2 and not s[2] & 4 and not e.name[i].startswith('.gnu.')}
    for s in e.syms:
        if s[5] in own and s[3] & 15 != SECTION:
            s[1] = s[2] = 0
            s[3], s[5] = (s[3], ABS) if s[3] >> 4 == LOCAL else (GLOBAL << 4, 0)
    for i in own:
        e.body[i] = bytearray()
        e.sh[i][5] = 0
        if i in e.rels:
            e.rels[i] = []


def fits(e, unit, bytes_of):
    """The sections of a complete file must fill the file's place in the game; behind them only padding."""
    for i, s in enumerate(e.sh):
        if e.name[i] not in SECTIONS or not s[5]:
            continue
        a, z = unit['sections'].get(e.name[i], (0, 0))
        size = s[5] if s[1] == 8 else len(e.body[i])
        rest = max(0, z - a - size)
        if size > z - a or s[1] != 8 and rest and any(bytes_of(a + size, rest)):
            raise Error('%s of the file has 0x%X bytes, 0x%X in the game' % (e.name[i], size, z - a))
    for n, (a, z) in unit['sections'].items():
        if n != '.text' and not any(e.name[i] == n and s[5] for i, s in enumerate(e.sh)) and any(bytes_of(a, z - a)):
            raise Error('the source has no %s, the game 0x%X bytes' % (n, z - a))


def fit(data, unit, bytes_of, partial, module=None):
    """object -> object. unit: unit_info(); bytes_of(address, size) -> the game's bytes; module: tools/modsplit.py's Unit."""
    e = Elf(data)
    read = lambda a: word(bytes_of(a, 4), 0)            # noqa: E731
    for s in e.syms:                                    # the made-up part of the names of static initialisers
        m = re.match(r'_GLOBAL_\$[ID]\$', e.sym_name(s))
        want = [f[0] for f in unit['functions'] if m and f[0].startswith(m.group(0))]
        if want and s[5]:
            e.rename(s, want[0])
    plain = ordinary(e, unit, module)
    own = inline(e, unit, partial)
    check_tables(e, unit)
    if not partial:
        if any(f.stub for f in plain):
            raise Error('INCLUDE_ASM in a file that is built as complete')
        fits(e, unit, bytes_of)
        return e.pack()

    check_data(e, unit, bytes_of)
    for f in plain + own:
        if not f.stub:
            same(e, f, read, module)
    done = [(f, *code_of(e, f, read, module)) for f in plain + own]
    if plain:                                           # .text anew, every function at the game's distance
        text, start = plain[0].sec, unit['sections']['.text'][0]
        e.body[text] = bytearray(plain[-1].at + plain[-1].long - start)
    for sec in {f.sec for f in plain + own if any(d[0].sec == f.sec and d[2] for d in done)}:
        e.need_rels(sec)
    for sec in {f.sec for f in plain + own}:
        if sec in e.rels:
            e.rels[sec] = []
    for f, body, rel in done:
        at = f.at - start if f in plain else 0
        e.body[f.sec][at:at + len(body)] = body
        if rel:
            e.rels[f.sec] += [[at + o, info] for o, info in rel]
        s = e.syms[f.sym]
        s[1], s[2] = at, len(body)
        if f.stub and f.name != f.theirs:
            e.rename(s, f.theirs)
    without_data(e)
    return e.pack()


@functools.lru_cache(None)
def partial(src):
    """Does a source file still have an INCLUDE_ASM or INCLUDE_DATA?"""
    with open(os.path.join(ROOT, src), encoding='utf-8') as f:
        return re.search(r'^\s*INCLUDE_(ASM|DATA)\b', f.read(), re.M) is not None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('obj')
    ap.add_argument('--unit', required=True)
    ap.add_argument('--module')
    ap.add_argument('-o', '--out', required=True)
    ap.add_argument('--partial', action='store_true', help='the source still has INCLUDE_ASM or INCLUDE_DATA')
    a = ap.parse_args()
    import image
    if a.module:
        import modsplit
        u = module = modsplit.Unit(a.module, a.unit)
    else:
        import split
        u, module = split.Unit(a.unit), None
    with open(a.obj, 'rb') as f:
        data = f.read()
    try:
        new = fit(data, u.info, lambda at, n: u.m.data[at - u.m.bias:at - u.m.bias + n], a.partial, module)
    except Error as x:
        print('%s%s: %s' % (a.unit, ' in ' + a.module if a.module else '', x), file=sys.stderr)
        return 1
    image.save(a.out, new)
    return 0


if __name__ == '__main__':
    sys.exit(main())
