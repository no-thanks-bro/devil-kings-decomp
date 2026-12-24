#!/usr/bin/env python3
"""Make a loadable module (.rel, the SNDLL format of the SN loader) from a linked ELF file.

    mkrel.py build/modules/r001.elf asm/modules/r001/symbols.txt build/modules/r001.units -o build/modules/r001.rel

The ELF file is linked at address 0 with its relocations kept (ld -q). A module is: header, the image from 0x80
to the end of .bss, names of the symbols, name of the ELF file, relocations against imported symbols, symbols,
and the module's own relocations as a stream of steps.
symbols.txt gives the order of the symbol table; the values, the kinds and the hashes are made here.
The .units file says where every unit starts and whether it is assembled ("asm"), compiled ("src") or
compiled with functions that still come from the module ("part").

Order of the relocations: by address, but a %hi stands directly in front of "its" %lo, as the original
assemblers left them (ours leaves some at other places, so it is done here for compiled units too). They looked at
one section of one object file at a time, so the order depends on the borders of the files: the game's files with
lo_in_function, every inline function (a section of its own) too, each object of the runtime library with
first_free_lo (an older assembler).
"""
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from image import branch_target, save  # noqa: E402

R32, R26, HI16, LO16, PC16 = 2, 4, 5, 6, 10
STEP_TYPE = {LO16: 0, HI16: 1, R26: 2, R32: 3}
IMPORT, GLOBAL, WEAK = 1, 2, 3
# the first function of every object of the runtime library, as far as they have %hi/%lo pairs
RUNTIME = ['__do_global_dtors', '__pack_f', '_$_9type_info', '__pack_d', 'terminate__Fv',
           'before__C9type_infoRC9type_info', '__default_terminate', '__muldi3', 'sn_reg_frame']
AFTER = '__muldi3'                      # the object behind this one starts with a nameless function
LAST = ['__main', 'sn_dereg_frame']     # the last function of the runtime; the game's inline functions stand behind it


class Elf:
    def __init__(self, path):
        with open(path, 'rb') as f:
            self.d = d = f.read()
        off, = struct.unpack_from('<I', d, 32)
        size, num, names = struct.unpack_from('<3H', d, 46)
        self.sh = [struct.unpack_from('<10I', d, off + size * i) for i in range(num)]
        base = self.sh[names][4]
        self.names = [self.text(base + h[0]) for h in self.sh]
        tab = next(h for h in self.sh if h[1] == 2)
        strs = self.sh[tab[6]][4]
        self.syms = []                                      # (name, value, binding, section, type)
        self.funcs = {}                                     # start -> end
        for nm, v, size, info, _, sec in struct.iter_unpack('<IIIBBH', d[tab[4]:tab[4] + tab[5]]):
            self.syms.append((self.text(strs + nm), v, info >> 4, sec, info & 15))
            if info & 15 == 2 and sec:
                self.funcs[v] = v + size

    def text(self, o):
        return self.d[o:self.d.index(b'\0', o)].decode('latin1')

    def relocs(self):
        """[(address, type, symbol index)] in the order of the file."""
        out = []
        for h in self.sh:
            if h[1] == 9:
                out += [(a, i & 255, i >> 8) for a, i in struct.iter_unpack('<II', self.d[h[4]:h[4] + h[5]])]
            elif h[1] == 4:
                sys.exit('mkrel.py: relocations with addends are not expected here')
        return out


def name_hash(s):
    h = 0
    for c in s.encode('latin1'):
        h = h * 31 + c & 0xFFFF
    return h


def lo_in_function(rel, key, funcs, target):
    """One section of a file of the game. From the first %hi to the last: it moves in front of the next %lo of the same
    address in its function that no %hi has taken yet; if there is none, in front of the first %lo of that address
    in the section, behind the %hi that are there already.
    "Its function" is the first one of the symbol table that has the address between its start and its end, the end
    included: a %hi at the very start of a function belongs to the function in front of it when no padding lies
    between them. The table has the order in which the file mentions the functions, by a call or by their own start.
    funcs: [(start, end)] by address; target: {address of a relocation: address that it refers to}."""
    if not funcs:
        return sorted(rel)
    named = {a: a for a, _ in funcs}
    for r in rel:
        t = target.get(r[0])
        if t in named:
            named[t] = min(named[t], r[0])
    table = sorted(funcs, key=lambda f: named[f[0]])
    los = collections.defaultdict(list)
    for r in sorted(rel):
        if r[1] == LO16:
            los[key[r[0]]].append(r[0])
    taken, front, moved = set(), collections.defaultdict(list), set()
    for r in sorted(rel):
        if r[1] != HI16 or key.get(r[0]) not in los:
            continue
        end = next((e for a, e in table if a <= r[0] <= e), 0)
        same = los[key[r[0]]]
        lo = next((x for x in same if r[0] < x < end and x not in taken), None)
        if lo is None:
            lo = same[0]
        else:
            taken.add(lo)
        front[lo].append(r)
        moved.add(r[0])
    out = []
    for r in sorted(rel):
        if r[0] not in moved:
            out += front.get(r[0], []) + [r]
    return out


def first_free_lo(rel, key):
    """From the last %hi to the first: it stays when its %lo comes next, else it moves in front of the first
    %lo of the same address that has no %hi in front of it, or of the first one at all."""
    rel = list(rel)
    for h in [r for r in reversed(rel) if r[1] == HI16]:
        i, k = rel.index(h), key[h[0]]
        fits = lambda r: r[1] == LO16 and key[r[0]] == k  # noqa: E731
        if i + 1 < len(rel) and fits(rel[i + 1]):
            continue
        c = [j for j, r in enumerate(rel) if fits(r)]
        if c:
            free = [j for j in c if not j or rel[j - 1][1] != HI16 or key[rel[j - 1][0]] != k]
            j = (free or c)[0]
            rel.insert(j - (i < j), rel.pop(i))
    return rel


def order(rel, units, key, word, text_end, funcs, target):
    """rel in the order that the original assemblers gave it."""
    rest = sorted(rel)
    out = []
    for (a, how), (b, _) in zip(units, units[1:] + [(1 << 32, '')]):
        part = [r for r in rest if a <= r[0] < b]
        if how == 'game':
            out += lo_in_function(part, key, [f for f in funcs if a <= f[0] < b], target)
        else:                                               # branches had an entry in this assembler's list too
            hi = min(b, text_end) if part else a
            br = [(x, PC16, 0) for x in range(a, hi, 4) if branch_target(x, word(x)) is not None]
            out += [r for r in first_free_lo(sorted(part + br), key) if r[1] != PC16]
    return out


def read_units(path, value, funcs, text_end):
    """[(start in .text, rule)] of every section of the original object files, and of what follows .text"""
    out = []
    with open(path) as f:
        for line in f:
            u, how, *places = line.split()
            start = dict(p.split('=') for p in places).get('.text')
            if start and u == 'runtime':
                out += [(value[n], 'runtime') for n in RUNTIME if n in value]
                if AFTER in value:
                    out.append((value[AFTER + ' end'], 'runtime'))
            elif start and u != 'inline':
                out.append((int(start, 16), 'game'))
    out += [(a, 'game') for a, _ in funcs if a >= value[LAST[-1] + ' end']] + [(text_end, 'game')]    # the inline functions
    return sorted(out)


def steps(rel):
    """The module's own relocations as a byte stream."""
    out, at = bytearray(), 0
    for a, t, _ in rel:
        d = a - at
        if 0 < d <= 0xFC and d % 4 == 0:
            out.append(d | STEP_TYPE[t])
        else:
            out.append(STEP_TYPE[t])
            out += struct.pack('<I', a)
        at = a
    return bytes(out) + b'\0\0\0\0\0'


def make(elf_path, sym_path, unit_path):
    e = Elf(elf_path)
    with open(sym_path, encoding='utf-8') as f:
        lines = f.read().split('\n')[:-1]
    elf_name, table = lines[0][4:], lines[1:]
    end = max(h[3] + h[5] for h in e.sh if h[2] & 2)
    img = bytearray(end)
    for h in e.sh:
        if h[2] & 2 and h[1] != 8:
            img[h[3]:h[3] + h[5]] = e.d[h[4]:h[4] + h[5]]
    by_name = {s[0]: s for s in e.syms if s[2] in (1, 2)}
    index = {n: i + 1 for i, n in enumerate(table)}
    gone = [n for n in table if n not in by_name]
    if gone:
        sys.exit('mkrel.py: %s: no such symbol: %s' % (elf_path, ' '.join(gone[:10])))
    new = [n for n, s in by_name.items() if n not in index and (s[3] == 0 or not n.startswith(('func_', 'D_', 'jtbl_', '.L')))]
    if new:
        sys.exit('mkrel.py: %s: symbols that the module does not have: %s' % (elf_path, ' '.join(new[:10])))
    value = {s[0]: s[1] for s in e.syms if s[3]}
    after = sorted(s[1] for s in e.syms if s[3] and s[4] == 2 and s[1] > value.get(AFTER, 0))
    value[AFTER + ' end'] = after[0] if after else end
    last = max(value.get(n, 0) for n in LAST)
    value[LAST[-1] + ' end'] = min((s[1] for s in e.syms if s[3] and s[4] == 2 and s[1] > last), default=end)
    word = lambda a: struct.unpack_from('<I', img, a)[0]  # noqa: E731

    # what a %hi and its %lo have in common: the symbol and the addend, or the address in the module
    rel, key, open_, at = [r for r in e.relocs() if r[1] != PC16], {}, [], {}
    for a, t, s in rel:
        if t == HI16:
            open_.append((a, s))
        elif t == LO16:
            lo = word(a) & 0xFFFF
            mine = [h for h, hs in open_ if hs == s]        # the assembler may put the %hi of another symbol between
            if e.syms[s][3]:
                near = (word(mine[0]) & 0xFFFF) << 16 if mine else at.get(s, e.syms[s][1])
                key[a] = at[s] = near + (lo - near + 0x8000 & 0xFFFF) - 0x8000
            else:
                key[a] = (s, lo)
            for h in mine:
                key[h] = key[a]
            open_ = [o for o in open_ if o[1] != s]
    if open_:
        sys.exit('mkrel.py: %s: %%hi at 0x%x without its %%lo' % (elf_path, open_[0][0]))
    text = e.sh[e.names.index('.text')]
    text_end, funcs = text[3] + text[5], sorted(e.funcs.items())
    target = {a: (word(a) & 0x3FFFFFF) << 2 if t == R26 else key.get(a) for a, t, s in rel if e.syms[s][3] and t != R32}
    rel = order(rel, read_units(unit_path, value, funcs, text_end), key, word, text_end, funcs, target)

    imported, own = [], []
    lo_of = {}
    pend = []
    for a, t, s in rel:                                     # addend of an imported %hi: from its %lo
        if t == HI16:
            pend.append(a)
        elif t == LO16:
            for h in pend:
                lo_of[h] = (word(a) & 0xFFFF ^ 0x8000) - 0x8000
            pend = []
    for a, t, s in rel:
        if t not in STEP_TYPE:
            sys.exit('mkrel.py: %s: relocation type %d at 0x%x' % (elf_path, t, a))
        if e.syms[s][3]:
            own.append((a, t, s))
            continue
        w = word(a)
        add = {R32: w, R26: (w & 0x3FFFFFF) << 2, LO16: ((w & 0xFFFF) ^ 0x8000) - 0x8000,
               HI16: ((w & 0xFFFF) << 16) + lo_of.get(a, 0)}[t]
        imported.append((a, index[e.syms[s][0]] << 8 | t, add & 0xFFFFFFFF))
    for a, i, _ in imported:
        struct.pack_into('<I', img, a, word(a) & {R32: 0, R26: 0xFC000000, HI16: 0xFFFF0000}.get(i & 255, 0xFFFFFFFF))

    names, at = bytearray(b'\0'), {}
    for n in table:
        at[n] = end + len(names)
        names += n.encode('latin1') + b'\0'
    out = img + names
    elf_at = len(out)
    out += elf_name.encode('latin1') + b'\0'
    out += bytes(-len(out) % 4)
    rel_at = len(out)
    out += b''.join(struct.pack('<3I', *r) for r in imported)
    sym_at = len(out)
    out += struct.pack('<3I', end, 0, 0)
    for n in table:
        _, v, bind, sec, _ = by_name[n]
        kind = IMPORT if not sec else WEAK if bind == 2 else GLOBAL
        out += struct.pack('<3I', at[n], v if sec else 0, kind << 16 | name_hash(n))
    entry_at = len(out)
    # an older SNDLL version: no table of entry points, word 8 points at the own relocations, word 9 is 0
    own_at = len(out)
    out += steps(own)
    struct.pack_into('<15I', out, 0, 0x32524E53, rel_at, len(imported), sym_at, len(table) + 1, elf_at,
                     value['__do_global_ctors'], value['__do_global_dtors'], entry_at, 0, 0x80, len(out), 0, own_at, own_at)
    return bytes(out)


if __name__ == '__main__':
    if len(sys.argv) != 6 or sys.argv[4] != '-o':
        print(__doc__)
        sys.exit(len(sys.argv) > 1 and sys.argv[1] not in ('-h', '--help'))
    data = make(*sys.argv[1:4])
    save(sys.argv[5], data)
