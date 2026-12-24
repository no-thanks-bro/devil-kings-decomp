#!/usr/bin/env python3
"""What the original linker did to a compiled object: take out the functions that nobody uses.

    tools/dk.sh python3 tools/deadstrip.py OBJ --unit light08 -o OUT [-v]      (a step of build.ninja)
    tools/dk.sh python3 tools/deadstrip.py OBJ --module em10 --unit em10 -o OUT [-v]

SN's linker removed every function without a user, and every copy but the first of an inline function
that several files contain. It cut whole units of 8 bytes, but functions are any multiple of 4 long and
start at multiples of 8. So a removed function with an odd number of instructions left its last
instruction and the padding word behind; one with an even number left nothing:

    addiu $sp, $sp, 0x10        the delay slot of the removed function's `jr $ra`
    nop                         padding

1,523 such leftovers are in the .text of main, 805 of them in game code. (Seen best in the GCC runtime,
which the modules contain whole: main has lost nine functions between __unpack_f and fptoui and in their
place are the last words of fpadd's helper, fpsub, fpmul, __fpcmp_parts_f, fpcmp and fptosi, which are
odd, and nothing of fpadd, fpdiv and sitofp, which are even.) Only code was treated like this: the
literals and the second copies of virtual tables of removed code are still in .rodata. A field that
needed a relocation was never filled in there: `lw $v0, 0($v1)`.

So here, for the functions in the object's .text, in order:
  - a global or weak function is kept when main has it inside this unit (asm/units.json, from
    tools/split.py), a static one when a kept function or a table uses it; everything else is removed,
    and calls to it go to the copy that another unit has;
  - the kept ones must be the unit's functions, in the game's order;
  - after each one follow the leftovers main has there. The ones the object's own removed functions
    give are compared with them: a difference that cannot be explained by a function that is missing in
    the source is reported (-v: every one), because then a removed function is not right yet;
  - _GLOBAL_$I$... and _GLOBAL_$D$... get the game's names (the compiler makes up the last letters).

A source that is not complete (INCLUDE_ASM or INCLUDE_DATA of include/include_asm.h; --partial) goes through
here too. Each INCLUDE_ASM left a function of two words, which gets the code of the game's file. Every other
function must already be the game's: the same size and words. The unit's .data, .rodata, .bss come from the
game's file (configure.py), so the object's own ones go: a variable with a name becomes a reference to that
name, a literal or static variable the address that the game's code has at the same instruction. That their contents are
right is checked for variables with a name here, for the others by the comparison of tools/progress.py.

A module (--module) was linked without that removal: all functions of the object are there. A second copy of an
inline function has lost its name, nobody uses it. INCLUDE_ASM works as in main, but the code comes with the
relocations of the module's own table. The order of the functions decides which one an INCLUDE_ASM stands for, so
that a source can be linked into several modules, where a function without a name has another address each time.

A static variable that only removed functions used is still in .data, but an address in it was never filled in
either (eff_sys: the pointer to "NONE", 0x31e818): its relocation goes.

The compiler must have put every function into .text: the profile in config/compiler.json turns the
.gnu.linkonce sections of inline functions into .text, in the order in which they are written, as in
the game's file, and those of virtual tables into .rdata.
"""
import argparse
import csv
import functools
import json
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
UNITS = os.path.join(ROOT, 'asm', 'units.json')
SYMBOLS = os.path.join(ROOT, 'config', 'symbols.csv')
STUB = 0x00DEC0DE                                       # first word of an INCLUDE_ASM
LOCAL, GLOBAL, WEAK = 0, 1, 2
FUNC, SECTION = 2, 3
R32, R26, HI16, LO16 = 2, 4, 5, 6
MASK = {R32: 0, R26: 0xFC000000, HI16: 0xFFFF0000, LO16: 0xFFFF0000}     # what the linker leaves of a field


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


def field(e, module, off, addr):
    """The word at off in .text becomes the one the module has at addr, with its relocation: -> [offset, info]."""
    ty, name, add = module.reloc(addr)
    text = e.name.index('.text')
    w = word(e.body[text], off) & MASK[ty]
    w |= add >> 2 & 0x3FFFFFF if ty == R26 else add + 0x8000 >> 16 & 0xFFFF if ty == HI16 else \
        add & 0xFFFF if ty == LO16 else add & 0xFFFFFFFF
    struct.pack_into('<I', e.body[text], off, w)
    return [off, e.symbol(name) << 8 | ty]


def without_data(e, unit, text, span, live, place, disc, module=None):
    """Partial unit: the object's data goes; what the code needs of it is found in the game's file."""
    own = {i for i, s in enumerate(e.sh) if s[2] & 2 and i != text and s[5]}
    local = lambda s: s[3] >> 4 == LOCAL                # noqa: E731
    for s in e.syms:                                    # variables with a name: the same contents as the game's
        a = unit['data'].get(e.sym_name(s))
        if a is None or s[5] not in own or local(s) or e.sh[s[5]][1] == 8:
            continue
        ours, theirs = e.body[s[5]][s[1]:s[1] + s[2]], bytearray(disc(a, s[2]))
        for off, _ in e.rels.get(s[5], []):             # addresses in it: `tools/try.py --data` compares them
            if s[1] <= off < s[1] + s[2]:
                ours[off - s[1]:off - s[1] + 4] = theirs[off - s[1]:off - s[1] + 4] = bytes(4)
        if ours != theirs:
            raise Error('%s differs from the game at byte 0x%X' % (
                e.sym_name(s), next((i for i, (x, y) in enumerate(zip(ours, theirs)) if x != y), len(theirs))))

    fields = {off: MASK.get(info & 255, 0xFFFFFFFF) for off, info in e.rels.get(text, [])}
    for k in live:
        a, z = span[k]
        want = place.get(k)
        if want is None:                                # an INCLUDE_ASM
            continue
        if z - a != want[1]:
            raise Error('%s has 0x%X bytes, 0x%X in the game (tools/try.py shows the difference)' % (
                e.sym_name(e.syms[k]), z - a, want[1]))
        for off in range(a, z, 4):
            if (word(e.body[text], off) ^ word(disc(want[0] + off - a, 4), 0)) & fields.get(off, 0xFFFFFFFF):
                raise Error('%s differs from the game at +0x%X (tools/try.py shows the difference)' % (
                    e.sym_name(e.syms[k]), off - a))
            if module and (module.reloc(want[0] + off - a) is None) != (off not in fields):
                raise Error('%s: at +0x%X only one of game and object has an address' % (e.sym_name(e.syms[k]), off - a))
    keep = []
    for off, info in e.rels.get(text, []):              # literals and static variables: the game's address
        s = e.syms[info >> 8]
        if s[5] in own and local(s):
            k = next((k for k in live if span[k][0] <= off < span[k][1]), None)
            if k is not None and module:
                keep.append(field(e, module, off, place[k][0] + off - span[k][0]))
            elif k is not None:
                e.body[text][off:off + 4] = disc(place[k][0] + off - span[k][0], 4)
        else:
            keep.append([off, info])
    if text in e.rels:
        e.rels[text] = keep
    for s in e.syms:                                    # the linker finds the variables with a name
        if s[5] in own and s[3] & 15 != SECTION:
            s[1] = s[2] = 0
            s[3], s[5] = (s[3], 0xFFF1) if local(s) else (GLOBAL << 4, 0)
    for i in own:
        e.body[i] = bytearray()
        if i in e.rels:
            e.rels[i] = []


def unused(e, text, live, owner):
    """{section: [relocations]} of the static variables that nothing uses which is still there."""
    label = {}                                          # section -> [(place, symbol)]
    for k, s in enumerate(e.syms):
        if 0 < s[5] < len(e.sh) and s[5] != text and s[3] & 15 not in (SECTION, 4) and e.sym_name(s):
            label.setdefault(s[5], []).append((s[1], k))
    for v in label.values():
        v.sort()

    def item(sec, off):
        return next((k for a, k in reversed(label.get(sec, [])) if a <= off), None)
    used = set()
    for sec, rel in e.rels.items():
        hi = 0
        for off, info in rel:
            w, ty, s = word(e.body[sec], off), info & 255, e.syms[info >> 8]
            if ty == HI16:
                hi = (w & 0xFFFF) << 16
            if sec == text and owner(off) not in live:
                continue
            if s[3] & 15 != SECTION:
                k = info >> 8
            else:
                k = item(s[5], w if ty == R32 else (hi + (w & 0xFFFF) - ((w & 0x8000) << 1)) & 0xFFFFFFFF)
            if sec == text or k != item(sec, off):
                used.add(k)
    out = {}
    for sec, rel in e.rels.items():
        if e.name[sec] == '.data':
            out[sec] = [r for r in rel for k in [item(sec, r[0])] if k is not None and k not in used and e.syms[k][3] >> 4 == LOCAL]
    return out


def strip(data, unit, say=lambda s: None, disc=None, module=None):
    """object, {'head': [words], 'functions': [[name, [words], address, size], ...]} -> object
    disc(address, size): the game's bytes; given for a partial unit only.
    module: tools/modsplit.py's Unit; nothing is removed then."""
    e = Elf(data)
    if [n for n in e.name if n.startswith('.gnu.linkonce.t')]:
        raise Error('inline functions are in sections of their own; the compiler profile must put them into .text')
    if '.text' not in e.name:
        return data
    text = e.name.index('.text')
    code = e.body[text]
    # by config/symbols.csv, a function without a name in the game can have one
    here = [unit.get('names', {}).get(f[0], f[0]) for f in unit['functions']]
    for s in e.syms:                                    # the made-up part of the names of static initialisers
        m = re.match(r'_GLOBAL_\$[ID]\$', e.sym_name(s))
        want = [n for n in here if m and n.startswith(m.group(0))]
        if want and s[5] == text:
            e.rename(s, want[0])
    funcs = sorted([k for k, s in enumerate(e.syms) if s[5] == text and s[3] & 15 == FUNC], key=lambda k: e.syms[k][1])
    starts = {e.syms[k][1]: k for k in funcs}
    if len(starts) != len(funcs):
        raise Error('two functions at one address')
    span = {k: (e.syms[k][1], e.syms[k][1] + e.syms[k][2]) for k in funcs}
    for k in funcs:
        if not e.syms[k][2] or e.syms[k][2] & 3 or e.syms[k][1] & 7:
            raise Error('%s: no size, or not at a multiple of 8' % e.sym_name(e.syms[k]))

    def owner(off):
        return next((k for k in funcs if span[k][0] <= off < span[k][1]), None)

    # section-relative fields: (section, reloc index) -> offset in .text that the field stands for
    target = {}
    for sec, rel in e.rels.items():
        hi = []
        for i, (off, info) in enumerate(rel):
            s, t = e.syms[info >> 8], info & 255
            if not (s[3] & 15 == SECTION and s[5] == text):
                continue
            w = word(e.body[sec], off)
            if t == R32:
                target[sec, i] = w
            elif t == R26:
                target[sec, i] = (w & 0x3FFFFFF) << 2
            elif t == HI16:
                hi.append(i)
            elif t == LO16:
                lo = (w & 0xFFFF) - ((w & 0x8000) << 1)
                if not hi and not any(target.get((sec, j)) is not None for j in range(i)):
                    raise Error('%lo without %hi')
                for j in hi or [max(j for x, j in target if x == sec and rel[j][1] & 255 == HI16 and j < i)]:
                    target[sec, j] = target[sec, i] = ((word(e.body[sec], rel[j][0]) & 0xFFFF) << 16) + lo
                hi = []
            else:
                raise Error('relocation type %d against .text' % t)

    # who stays
    live = {k for k in funcs if module or e.syms[k][3] >> 4 != LOCAL and e.sym_name(e.syms[k]) in here}
    todo = set() if module else set(live)
    while todo:
        new = set()
        for sec, rel in e.rels.items():
            for i, (off, info) in enumerate(rel):
                if sec == text:
                    if owner(off) not in todo:
                        continue
                    t = target.get((sec, i))
                    k = owner(t) if t is not None else info >> 8
                else:                                   # tables: only whole functions, not the cases of a switch
                    t = target.get((sec, i))
                    k = starts.get(t) if t is not None else info >> 8
                if k in span and e.syms[k][3] >> 4 == LOCAL and k not in live:
                    new.add(k)
        live |= new
        todo = new

    kept = [k for k in funcs if k in live]
    label = lambda k: e.sym_name(e.syms[k])             # noqa: E731
    if module and disc:
        kept = in_place(kept, label, here)
    for i in range(max(len(kept), len(here))):
        have, want = label(kept[i]) if i < len(kept) else 'nothing', here[i] if i < len(here) else 'nothing'
        static = i < len(kept) and (e.syms[kept[i]][3] >> 4 == LOCAL or module)
        if have != want and not (static and want.startswith('func_')):
            raise Error('function %d of the unit is %s in the game, %s in the object' % (i + 1, want, have))

    stubs = {k for k in kept if span[k][1] - span[k][0] == 8 and word(code, span[k][0]) == STUB}
    if disc:
        where = {k: f[2:4] for k, f in zip(kept, unit['functions'])}
        if module:
            e.need_rels(text)
            for k, f in zip(kept, unit['functions']):
                if k in stubs:                          # the names and kinds of the module's own table
                    if label(k) != f[0]:
                        e.rename(e.syms[k], f[0])
                    e.syms[k][3] = (WEAK if module.weak(f[2]) else GLOBAL) << 4 | FUNC
                elif f[0].startswith('func_') and e.syms[k][3] >> 4 == GLOBAL:
                    e.rename(e.syms[k], f[0])           # static in the game, not yet in the source
        without_data(e, unit, text, span, live, {k: v for k, v in where.items() if k not in stubs}, disc, module)
    elif stubs:
        raise Error('INCLUDE_ASM in a unit that is built as complete')

    if not disc and not module:
        for sec, rel in unused(e, text, live, owner).items():
            e.rels[sec] = [r for r in e.rels[sec] if r not in rel]
            target = {k: v for k, v in target.items() if k[0] != sec}
            target.update(((sec, i), word(e.body[sec], off)) for i, (off, info) in enumerate(e.rels[sec])
                          if e.syms[info >> 8][3] & 15 == SECTION and e.syms[info >> 8][5] == text)

    # the new code
    out, new, src = bytearray(), {}, []
    at = [unit['head']] + [f[1] for f in unit['functions']]
    order, given = [None] + kept, []
    for k, words in zip(order, at):
        if k is not None:
            out += bytes(-len(out) % 8)
            new[k] = len(out)
            out += disc(*where[k]) if k in stubs else code[span[k][0]:span[k][1]]
        lo = span[k][1] if k is not None else 0
        up = next((span[x][0] for x in kept if span[x][0] >= lo), len(code))
        mine = [word(code, span[x][1] - 4) for x in funcs if x not in live and lo <= span[x][0] < up and e.syms[x][2] & 4]
        rest = iter(words)
        fits = all(any(x == y for y in rest) for x in mine)
        given.append((len(mine), len(words)))
        if mine != words and not disc:
            src.append('%safter %s: the source gives [%s], the game has [%s]' % (
                '' if fits else 'WRONG ', label(k) if k is not None else 'the start',
                ' '.join('%08x' % x for x in mine), ' '.join('%08x' % x for x in words)))
        for w in words:
            out += bytes(-len(out) % 8) + struct.pack('<2I', w, 0)
    for t in src:
        say(t)

    def moved(off):
        k = owner(off)
        if k is None:
            k = next((x for x in funcs if span[x][1] == off), None)
        return off - span[k][0] + new[k] if k in new else None

    # relocations: the fields first (in the old places), then their list
    e.body[text] = out
    for sec, rel in e.rels.items():
        keep = []
        for i, (off, info) in enumerate(rel):
            at_ = off if sec != text else moved(off)
            if at_ is None:
                continue
            t = target.get((sec, i))
            if t is not None:
                n = moved(t)
                if n is None:                           # a table of a removed function: left as it is
                    continue
                w, ty = word(e.body[sec], at_), info & 255
                w = n if ty == R32 else w & 0xFC000000 | n >> 2 if ty == R26 else \
                    w & 0xFFFF0000 | (n + 0x8000 >> 16 if ty == HI16 else n & 0xFFFF)
                struct.pack_into('<I', e.body[sec], at_, w)
            keep.append([at_, info])
        e.rels[sec] = keep
    if module:
        import mkrel                                    # the linker wants every %hi in front of its %lo
        for k in sorted(stubs):
            at_ = {new[k] + o: where[k][0] + o for o in range(0, where[k][1], 4) if module.reloc(where[k][0] + o)}
            rel = [field(e, module, x, y) for x, y in at_.items()]
            key = {x: module.reloc(y)[1:] for x, y in at_.items()}
            e.rels[text] += [[x, sym << 8 | ty] for x, ty, sym in
                             mkrel.first_free_lo([(x, info & 255, info >> 8) for x, info in rel], key)]
    for k, s in enumerate(e.syms):
        if s[5] != text or s[3] & 15 == SECTION:
            continue
        if k in span and k not in live:                 # another unit has it, or nobody
            s[1] = s[2] = 0
            if s[3] >> 4 == LOCAL:
                s[5] = 0xFFF1
            else:
                s[3], s[5] = GLOBAL << 4, 0
        else:
            s[1] = moved(s[1]) or 0
            if k in stubs:
                s[2] = where[k][1]
    return e.pack()


def in_place(ours, label, game):
    """The functions of a file of the modules that is C++ in part, in the game's order: a named one where the game has
    that name, the others in their own order in the places left. The compiler writes inline functions
    at the end of the file, behind those that are still INCLUDE_ASM."""
    at = {n: i for i, n in enumerate(game) if not n.startswith('func_')}
    fixed = {at[label(k)]: k for k in ours if label(k) in at}
    rest = iter([k for k in ours if label(k) not in at])
    out = [fixed[i] if i in fixed else next(rest, None) for i in range(max(len(ours), len(game)))]
    return [k for k in out if k is not None] + list(rest)


@functools.lru_cache(None)
def partial(src):
    """Does a source file still have an INCLUDE_ASM or INCLUDE_DATA?"""
    with open(os.path.join(ROOT, src), encoding='utf-8') as f:
        return re.search(r'^\s*INCLUDE_(ASM|DATA)\b', f.read(), re.M) is not None


def names():
    """[(address, name)] of config/symbols.csv for main."""
    if not os.path.exists(SYMBOLS):
        return []
    with open(SYMBOLS, newline='', encoding='utf-8') as f:
        return [(int(r['addr'], 16), r['name']) for r in csv.DictReader(f) if r['image'] == 'main']


def infos(us):
    """{unit: what strip() needs of a unit of main}: its part of asm/units.json and the names of its functions."""
    with open(UNITS, encoding='utf-8') as f:
        every = json.load(f)
    given = {'func_%08X' % x: n for x, n in names()}
    return {u: dict(every[u], names={f[0]: given[f[0]] for f in every[u]['functions'] if f[0] in given}) for u in us}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('obj')
    ap.add_argument('--unit', required=True)
    ap.add_argument('--module')
    ap.add_argument('-o', '--out', required=True)
    ap.add_argument('--partial', action='store_true', help='the source still has INCLUDE_ASM or INCLUDE_DATA')
    ap.add_argument('--info', help="the unit's part of asm/units.json with its names (configure.py)")
    ap.add_argument('-v', action='store_true', help='every leftover that the source does not give')
    a = ap.parse_args()
    module = None
    if a.module:
        import modsplit
        module = modsplit.Unit(a.module, a.unit)
        unit = module.info
    elif a.info:
        with open(a.info, encoding='utf-8') as f:
            unit = json.load(f)
    else:
        unit = infos([a.unit])[a.unit]
    with open(a.obj, 'rb') as f:
        data = f.read()
    who = '%s of %s' % (a.unit, a.module) if a.module else a.unit
    notes = []
    disc = None
    if a.partial:
        import image
        whole = module.m if module else image.load('main')

        def disc(addr, size):
            return whole.data[addr - whole.bias:addr - whole.bias + size]
    try:
        new = strip(data, unit, notes.append, disc, module)
    except Error as x:
        print('deadstrip: %s: %s' % (who, x), file=sys.stderr)
        return 1
    for t in notes:
        if a.v or t.startswith('WRONG'):
            print('deadstrip: %s: %s' % (who, t), file=sys.stderr)
    import image
    image.save(a.out, new)
    return 0


if __name__ == '__main__':
    sys.exit(main())
