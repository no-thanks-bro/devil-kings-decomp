#!/usr/bin/env python3
"""The game's code images: the main program and the 80 SNDLL modules, one interface for both.

  image.py cPl00 --info      sections, counts, how the function boundaries were found, checks
  image.py cPl00 --funcs     address, size, evidence, name of every function
  image.py cPl00 --syms      the symbol table        image.py cPl00 --imports   imported names
  image.py --check          the boundary checks over every image, one line for each doubtful one

Library:
  load(name) -> Image       'main' or a module's base name ('cPl00'); names() -> every image name
  Image: .name .sections {name: (start, end)} .read(addr, n) .word(addr) .funcs .func(name_or_addr)
         .sym_at(addr) .symbols .relocs(func) .masked(func) .vtable(addr) .cstring(addr) .in_func(addr)
         .reloc_at {addr: (type, target, addend)} .bounds (doubtful boundaries)
         .residue (main only: addresses of 8-byte leftovers {last instruction, 0} of functions that the linker
         removed; it cuts a dead function in units of 8 bytes, so one with an odd number of instructions
         leaves its last one, mostly the delay slot of its jr ra)
  Func:  image addr size name demangled, plus .how (evidence for its start) and .ref ('cPl00:0x100')
         how = sym (symbol table), jal (called or jumped to), ptr (address taken), scan (code after a finished function)

Addresses: main uses run-time addresses, a module the offset in its file image.
Relocations: a module stores every relocated field (see decode_local),
so its targets are exact; pairing a %hi with its %lo follows the registers. main is linked: only
what refers to a module is stored, with its name; its other targets are recovered from jal/j, lui+addiu/load/store and gp-relative accesses, and are a guess where
a constant happens to look like an address. relocs(func) gives (offset, 'R_MIPS_26|HI16|LO16|GPREL16|32',
name or address, addend). A target inside the image without a name is given as a number.
Parsed images are cached in build/image_cache (keyed by the contents of the file and of this script).
"""
import bisect
import functools
import glob
import hashlib
import os
import pickle
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import demangle as dm  # noqa: E402
import store  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MAIN = os.path.join(ROOT, 'disc', 'SLUS_212.97')
MODDIR = os.path.join(ROOT, 'disc', 'modules')
CACHE = os.path.join(ROOT, 'build', 'image_cache')
R = {0: 'R_MIPS_LO16', 1: 'R_MIPS_HI16', 2: 'R_MIPS_26', 3: 'R_MIPS_32', 7: 'R_MIPS_GPREL16'}
ELF_R = {2: 3, 4: 2, 5: 1, 6: 0}          # ELF reloc number -> the 2-bit type of the local stream
KIND = {0: 'none', 1: 'import', 2: 'global', 3: 'weak', 4: 'abs'}
JR_RA = 0x03E00008
CAPLIB = (0x129CE8, 0x12AB00)     # the vector library of the game in main (config/units.csv): written in assembly to a large part
LOADS = {26, 27, 30, 32, 33, 34, 35, 36, 37, 38, 39, 49, 54, 55}
STORES = {31, 40, 41, 42, 43, 44, 45, 46, 57, 62, 63}
MEM = LOADS | STORES


class Sym:
    __slots__ = ('name', 'addr', 'kind')

    def __init__(self, name, addr, kind):
        self.name, self.addr, self.kind = name, addr, kind


class Func:
    __slots__ = ('image', 'addr', 'size', 'name', 'how')

    def __init__(self, image, addr, size, name, how):
        self.image, self.addr, self.size, self.name, self.how = image, addr, size, name, how

    @property
    def demangled(self):
        return dm.demangle(self.name) or self.name

    @property
    def named(self):
        return self.how == 'sym'

    @property
    def ref(self):
        return '%s:0x%x' % (self.image, self.addr)

    def __repr__(self):
        return 'Func(%s, 0x%x, %s)' % (self.ref, self.size, self.name)


def names():
    return ['main'] + sorted(os.path.basename(f)[:-4] for f in glob.glob(os.path.join(MODDIR, '*.rel')))


def decode_local(d, p):
    """The module's own (local) relocations: a byte stream of steps.

    byte b: type = b & 3 (0 LO16, 1 HI16, 2 26, 3 32); step = b & 0xfc, added to the current offset;
    step 0 means that a 32-bit absolute offset follows, and offset 0 ends the stream."""
    a, out = 0, []
    while True:
        b = d[p]
        p += 1
        if b & 0xFC:
            a += b & 0xFC
        else:
            a = struct.unpack_from('<I', d, p)[0]
            p += 4
            if a == 0:
                return out, p
        out.append((a, b & 3))


def branch_target(a, w):
    """Target of a conditional or unconditional PC-relative branch, or None."""
    op = w >> 26
    if op in (4, 5, 6, 7, 20, 21, 22, 23) or (op == 1 and ((w >> 16) & 31) in (0, 1, 2, 3, 16, 17, 18, 19)) or \
       (op in (16, 17, 18) and ((w >> 21) & 31) == 8):
        o = w & 0xFFFF
        return a + 4 + ((o - 0x10000 if o & 0x8000 else o) << 2)
    return None


def is_likely(w):
    """A branch whose delay slot runs only when it is taken (beql, bnel, bgezl, bc1tl ...)."""
    op = w >> 26
    return op in (20, 21, 22, 23) or (op == 1 and ((w >> 16) & 31) in (2, 3, 18, 19)) or \
        (op in (16, 17, 18) and ((w >> 21) & 31) == 8 and bool((w >> 17) & 1))


def is_uncond(w):
    """b target (beq/beql of a register with itself, bgez zero) or j."""
    op = w >> 26
    return op == 2 or (op in (4, 20) and ((w >> 21) & 31) == ((w >> 16) & 31)) or w >> 16 == 0x0401


def dest(w):
    """General register written by an instruction, or 0."""
    op = w >> 26
    if op == 0:
        return 0 if (w & 63) in (8, 12, 13, 15, 17, 19) else (w >> 11) & 31
    if op == 28:
        return (w >> 11) & 31
    if op in (3,):
        return 31
    if 8 <= op <= 15 or op in (24, 25) or (op in LOADS and op not in (49, 54)):
        return (w >> 16) & 31
    if op in (16, 17, 18) and ((w >> 21) & 31) in (0, 1, 2):
        return (w >> 16) & 31
    return 0


CALLER = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31]


class Image:
    def __init__(self, name):
        self.name = name
        self.path = MAIN if name == 'main' else os.path.join(MODDIR, name + '.rel')
        with open(self.path, 'rb') as f:
            self.data = f.read()
        self.symbols, self.sections, self.reloc_at, self.bounds, self.stats = [], {}, {}, [], {}
        self.gp, self.residue = None, []

    # ---- raw access
    def read(self, addr, n):
        o = addr - self.bias
        for s, (a, e) in self.sections.items():
            if a <= addr < e and s in ('.bss', '.sbss'):
                return bytes(min(n, e - addr))
        return self.data[o:o + n] if o >= 0 else b''

    def word(self, addr):
        o = addr - self.bias
        return struct.unpack_from('<I', self.data, o)[0] if 0 <= o <= len(self.data) - 4 else 0

    def cstring(self, addr, limit=400):
        """The printable C string at addr (Shift-JIS bytes allowed), or None."""
        b = self.read(addr, limit).split(b'\0')[0]
        if not b or len(b) == limit or any(c < 32 and c not in (9, 10, 13, 27) for c in b):
            return None
        try:
            return b.decode('shift_jis')
        except UnicodeDecodeError:
            return None

    def section(self, addr):
        for s, (a, e) in self.sections.items():
            if a <= addr < e:
                return s
        return None

    # ---- lookup
    def _index(self):
        self._fa = [f.addr for f in self.funcs]
        self._fn = {f.name: f for f in self.funcs}
        self._sa, self._sn = {}, {}
        for s in self.symbols:
            if s.kind in ('global', 'weak'):
                self._sa.setdefault(s.addr, s)
                self._sn[s.name] = s
                if s.name not in self._fn:
                    i = bisect.bisect_left(self._fa, s.addr)
                    if i < len(self._fa) and self._fa[i] == s.addr:
                        self._fn[s.name] = self.funcs[i]
        self._labels = sorted(self._sa)

    def func(self, x):
        """Function by exact address, 0x string, mangled name or demangled name (None if there is none)."""
        if isinstance(x, str):
            if re.fullmatch(r'0x[0-9a-fA-F]+', x):
                x = int(x, 16)
            else:
                f = self._fn.get(x)
                return f or next((f for f in self.funcs if f.demangled == x or f.demangled.split('(')[0] == x), None)
        i = bisect.bisect_left(self._fa, x)
        return self.funcs[i] if i < len(self._fa) and self._fa[i] == x else None

    def in_func(self, addr):
        """The function that contains addr."""
        i = bisect.bisect_right(self._fa, addr) - 1
        return self.funcs[i] if i >= 0 and addr < self.funcs[i].addr + self.funcs[i].size else None

    def sym_at(self, addr):
        s = self._sa.get(addr)
        return s.name if s else None

    def label(self, addr):
        """Best text for an address: symbol, function, or symbol+offset (offset up to 0x1000, same section)."""
        n = self.sym_at(addr)
        if n:
            return n
        f = self.in_func(addr)
        if f:
            return f.name if f.addr == addr else '%s+0x%x' % (f.name, addr - f.addr)
        i = bisect.bisect_right(self._labels, addr) - 1
        if i >= 0 and addr - self._labels[i] < 0x1000 and self.section(addr) == self.section(self._labels[i]):
            return '%s+0x%x' % (self._sa[self._labels[i]].name, addr - self._labels[i])
        return '0x%x' % addr

    def relocs(self, f):
        out = []
        for a in range(f.addr, f.addr + f.size, 4):
            r = self.reloc_at.get(a)
            if r:
                t = r[1]
                if isinstance(t, int):
                    g = self.func(t)
                    t = self.sym_at(t) or (g.name if g else t)
                out.append((a - f.addr, R[r[0]], t, r[2]))
        return out

    def masked(self, f):
        """The function's words with the relocated fields cleared (what two copies have in common)."""
        ws = list(struct.unpack_from('<%dI' % (f.size // 4), self.data, f.addr - self.bias))
        for i in range(len(ws)):
            r = self.reloc_at.get(f.addr + 4 * i)
            if r:
                ws[i] &= 0xFC000000 if r[0] == 2 else 0 if r[0] == 3 else 0xFFFF0000
        return ws

    def vtable(self, addr):
        """Entries of a GCC 2.9x virtual table: 8 bytes each {short delta, short index, function}; the first
        one is the type_info function. The end is a zero entry after the first."""
        out = []
        for i in range(400):
            a = addr + 8 * i
            r = self.reloc_at.get(a + 4)
            v = r[1] if r else self.word(a + 4)
            if not v or (isinstance(v, int) and not self.func(v)):
                if i:
                    break
            out.append(v if isinstance(v, str) else (self.sym_at(v) or (self.func(v).name if self.func(v) else v)))
        return out

    # ---- parsing
    def _syms(self, tab, n, bias):
        d = self.data
        for i in range(n):
            nm, v, f = struct.unpack_from('<3I', d, tab - bias + 12 * i)
            s = d[nm - bias:d.index(b'\0', nm - bias)].decode('latin1') if nm else ''
            self.symbols.append(Sym(s, v, KIND.get(f >> 16, '?')))

    def _parse_module(self):
        self.bias = 0
        d, w = self.data, struct.unpack_from('<16I', self.data)
        assert w[0] == 0x32524E53 and w[11] == len(d), self.name
        self._syms(w[3], w[4], 0)
        self.header = {'relocs': (w[1], w[2]), 'symbols': (w[3], w[4]), 'elf_name': self.cstring(w[5]),
                       'ctors': w[6], 'dtors': w[7], 'prologue': self.word(w[8] + 4), 'epilogue': self.word(w[8] + 8),
                       'local_relocs': w[13]}
        raw = {}
        for i in range(w[2]):
            off, info, add = struct.unpack_from('<3I', d, w[1] + 12 * i)
            s = self.symbols[info >> 8]
            raw[off] = (ELF_R[info & 255], s.name if s.kind == 'import' else s.addr, add)
        local, p = decode_local(d, w[13])
        assert p == len(d)
        for a, t in local:
            raw.setdefault(a, (t, None, 0))
        strings = min([struct.unpack_from('<I', d, w[3] + 12 * i)[0] for i in range(1, w[4])] + [w[5]])
        # hard evidence for the end of .text: the last instruction field that is relocated and every call target
        last = max([a for a, r in raw.items() if r[0] in (0, 1, 2)] +
                   [(self.word(a) & 0x3FFFFFF) << 2 for a, r in raw.items() if r[0] == 2 and r[1] is None])
        # fill in the targets
        for a, r in list(raw.items()):
            if r[1] is None:
                v = self.word(a)
                raw[a] = (r[0], (v & 0x3FFFFFF) << 2 if r[0] == 2 else v if r[0] == 3 else None, 0)
        self.reloc_at = raw
        # the stream has every %hi directly in front of a %lo with the same target: those pairs are exact
        his = []
        for a, t in local:
            if t == 1:
                his.append(a)
            elif t == 0 and his:
                lo16 = self.word(a) & 0xFFFF
                v = ((self.word(his[0]) & 0xFFFF) << 16) + (lo16 - 0x10000 if lo16 & 0x8000 else lo16)
                for x in his + [a]:
                    raw[x] = (raw[x][0], v, 0)
                his = []
        self._text = (0x80, last, strings)
        self._pair_module(0x80, min(last + 4, strings))
        return strings

    def _walk_regs(self, lo, hi, visit, back=None):
        """Linear pass that keeps the state of the registers and carries it over forward branches.
        visit(a, w, regs) returns the new value of the written register or None.
        back is filled with {target: state} of the backward branches. Given to a second pass it serves the
        places that nothing in front leads to: the body of a loop that is entered at its test below."""
        known = dict(back or {})
        regs, saved, pend, stop, skipped, dead = {}, {}, None, False, None, False
        for a in range(lo, hi, 4):
            w = self.word(a)
            if a in saved:
                s = saved.pop(a)
                if not regs:
                    regs = s
                else:
                    for k, v in s.items():
                        regs.setdefault(k, v)
            elif dead and a in known:
                regs = dict(known[a])
            dead = dead and w == 0 and a not in known          # padding in front of the loop
            v = visit(a, w, regs)
            r = dest(w)
            if r:
                if v is None:
                    regs.pop(r, None)
                else:
                    regs[r] = v
            dead = dead or stop or pend == 'stop'
            if pend == 'call':
                for k in CALLER:
                    regs.pop(k, None)
            elif pend == 'stop':
                regs = {}
            elif isinstance(pend, int) and pend > a:
                saved.setdefault(pend, dict(regs))
                if stop:
                    regs = {}
            elif isinstance(pend, int) and back is not None:
                back.setdefault(pend, dict(regs))
            if skipped is not None:                        # not taken: the delay slot has not run
                regs, skipped = {} if stop else skipped, None
            op, pend, stop = w >> 26, None, False
            if op == 3 or (op == 0 and (w & 63) == 9):
                pend = 'call'
            elif op == 0 and (w & 63) == 8:
                pend = 'stop' if w == JR_RA else None
            else:
                t = branch_target(a, w)
                if t is not None:
                    pend, stop = t, is_uncond(w)
                    skipped = dict(regs) if is_likely(w) else None
                elif op == 2:
                    pend = 'stop'

    def _slot_target(self, a, sure):
        """A lui in the delay slot (address a) of a branch backwards that no use has claimed: at the loop's head another
        lui, in front of the loop, holds the same register. Follows only the taken branch, straight on from the head.
        sure(address, value) says whether that instruction is known to use this address. Returns the address or None."""
        t = branch_target(a - 4, self.word(a - 4))
        if t is None or t >= a - 4:
            return None
        w = self.word(a)
        high, holds, last = (w & 0xFFFF) << 16, {(w >> 16) & 31}, None
        x = t
        while x < a - 4:
            w = self.word(x)
            op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            if (op == 9 or op in MEM) and rs in holds:
                v = high + (imm - 0x10000 if imm & 0x8000 else imm)
                return v if sure(x, v) else None
            moved = op == 0 and (w & 63) in (0x21, 0x2D) and (rs in holds or rt in holds)
            holds = holds | {dest(w)} if moved else holds - {dest(w)}
            if last == 'call':
                holds -= set(CALLER)
            if not holds or last == 'stop':
                return None
            last = None
            if op == 3 or (op == 0 and (w & 63) == 9):
                last = 'call'
            elif is_uncond(w) or (op == 0 and (w & 63) == 8):
                last = 'stop'
            elif is_likely(w):                             # going straight on, its delay slot does not run
                x += 4
            x += 4
        return None

    def _pair_module(self, lo, hi):
        raw, st = self.reloc_at, {'pair': 0, 'fallback': 0, 'checked': 0, 'wrong': 0}
        recent = {}

        def visit(a, w, regs):
            r = raw.get(a)
            rs, rt, op = (w >> 21) & 31, (w >> 16) & 31, w >> 26
            if r and r[0] == 1:
                recent[rt] = recent['any'] = a
                return a
            if r and r[0] == 0:
                h = regs.get(rs)
                if r[1] is not None:                       # known: this tells whether the tracker is right
                    st['checked'] += 1
                    if h is None or raw[h][1] != r[1]:
                        st['wrong'] += 1
                    return None
                if h is None or isinstance(raw[h][1], str):
                    h = next((x for x in (recent.get(rs), recent.get('any')) if x and not isinstance(raw[x][1], str)), None)
                    st['fallback'] += 1
                    if h is None:
                        return None
                st['pair'] += 1
                lo16 = w & 0xFFFF
                t = ((self.word(h) & 0xFFFF) << 16) + (lo16 - 0x10000 if lo16 & 0x8000 else lo16)
                raw[a] = (0, t, 0)
                if raw[h][1] is None:
                    raw[h] = (1, t, 0)
                return None
            if op == 0 and (w & 63) in (0x21, 0x2D):       # addu/daddu carries the high part
                return regs.get(rs, regs.get(rt))
            return None
        self._walk_regs(lo, hi, visit)
        # left over: a %lo without its own %hi, in a register that the walk has lost. Its target is one that
        # an exact pair has too; the nearest %hi with the same register decides, else the nearest one.
        known, his = {}, sorted(a for a, r in raw.items() if r[0] == 1 and isinstance(r[1], int))
        for a in his:
            known.setdefault(raw[a][1] & 0xFFFF, set()).add(raw[a][1])
        for a, r in raw.items():
            if r[1] is not None or r[0] != 0:
                continue
            reg, low = (self.word(a) >> 21) & 31, self.word(a) & 0xFFFF
            near = [(((self.word(h) >> 16) & 31 != reg) * 0x4000 + abs(h - a), raw[h][1]) for h in
                    his[max(0, bisect.bisect(his, a) - 400):bisect.bisect(his, a) + 400]
                    if raw[h][1] & 0xFFFF == low]
            t = min(near)[1] if near else min(known.get(low, [None]), key=lambda t: t or 0)
            st['unpaired'] = st.get('unpaired', 0) + (t is None)
            st['nearest'] = st.get('nearest', 0) + (t is not None)
            raw[a] = (0, t if t is not None else low, 0)
        self.stats['pairs'] = st

    def _parse_main(self):
        d = self.data
        self.bias = 0x100000 - 0x1000
        shoff, = struct.unpack_from('<I', d, 32)
        ents, num, stri = struct.unpack_from('<3H', d, 46)
        sh = [struct.unpack_from('<10I', d, shoff + ents * i) for i in range(num)]
        so = sh[stri][4]
        for s in sh:
            nm = d[so + s[0]:d.index(b'\0', so + s[0])].decode()
            if s[3] >= 0x100000 and s[5]:
                self.sections[nm] = (s[3], s[3] + s[5])
            if nm == '.reginfo':
                self.gp = struct.unpack_from('<I', d, s[4] + 20)[0]
        hdr = self.sections['.sndata'][0]
        self._syms(self.word(hdr + 12), self.word(hdr + 16), self.bias)
        self.header = {'symbols': (self.word(hdr + 12), self.word(hdr + 16)), 'gp': self.gp}
        for s in self.symbols:
            if s.kind == 'none':
                s.kind = 'abs'
        lo, hi = self.sections['.text']
        img_hi = max(e for _, e in self.sections.values())
        rel = self.reloc_at

        def visit(a, w, regs):
            op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            simm = imm - 0x10000 if imm & 0x8000 else imm
            if op in (2, 3):
                t = (w & 0x3FFFFFF) << 2
                if lo <= t < hi:
                    rel[a] = (2, t, 0)
            elif op == 15:
                return (a, imm << 16) if 0x10 <= imm <= (img_hi >> 16) + 1 else None
            elif op == 9 or op in MEM:
                h = regs.get(rs)
                if h:
                    t = h[1] + simm
                    # lui x; addiu -1 is a mask, and an address must lie in a section
                    if self.section(t) and not (op == 9 and simm == -1):
                        rel[a] = (0, t, 0)
                        rel.setdefault(h[0], (1, t, 0))
                elif rs == 28:
                    rel[a] = (7, self.gp + simm, 0)
            elif op == 0 and (w & 63) in (0x21, 0x2D):
                return regs.get(rs) or regs.get(rt)
            return None
        back = {}
        self._walk_regs(lo, hi, visit, back)
        self._walk_regs(lo, hi, visit, back)
        for a in range(lo + 4, hi, 4):
            if self.word(a) >> 26 == 15 and a not in rel:
                t = self._slot_target(a, lambda x, v: rel.get(x) == (0, v, 0))
                if t is not None:
                    rel[a] = (1, t, 0)
        for s in ('.data', '.rodata', '.gcc_except_table'):
            a, e = self.sections[s]
            for x in range(a, e - 3, 4):
                v = self.word(x)
                if 0x100000 <= v < img_hi and self.section(v) and (v >= hi or v % 4 == 0):
                    rel[x] = (3, v, 0)
        # what refers to a module is 0 in the file; the loader fills it in from this table
        tab, n = self.word(hdr + 4), self.word(hdr + 8)
        for x in range(tab, tab + 12 * n, 12):
            rel[self.word(x)] = (ELF_R[self.word(x + 4) & 255], self.symbols[self.word(x + 4) >> 8].name, self.word(x + 8))

    # ---- function boundaries
    def _jump_table(self, a, lo, hi):
        """Targets of the switch table used by the jr at address a."""
        w = self.word(a)
        reg = (w >> 21) & 31
        tab = bound = None
        x = a - 4
        while x >= max(lo, a - 0x60):
            v = self.word(x)
            r = self.reloc_at.get(x)
            if r and r[0] == 0 and isinstance(r[1], int) and tab is None and r[1] >= lo and (v >> 26) in (9, 35, 39):
                tab = r[1]
            if (v >> 26) == 11 and bound is None:
                bound = v & 0xFFFF
            x -= 4
        if tab is None:
            return None, []
        out = []
        for i in range(bound if bound and bound < 2000 else 2000):
            r = self.reloc_at.get(tab + 4 * i)
            t = r[1] if r and r[0] == 3 else None
            if not isinstance(t, int) or not lo <= t < hi:
                break
            out.append(t)
        return (tab, reg), out

    def _walk(self, s, limit):
        """Follow a function from its start: (end, how it ends, branches that leave [s, limit))."""
        a, far, out, frames = s, s, [], 0
        while a < limit:
            w = self.word(a)
            t = branch_target(a, w)
            op = w >> 26
            if op == 2 and a in self.reloc_at and isinstance(self.reloc_at[a][1], int):
                t = self.reloc_at[a][1]
                if not s <= t < limit:                     # a tail call
                    t = None
            if w >> 16 == 0x27BD and w & 0x8000:           # addiu sp,sp,-N
                frames += 1
                if frames > 1 and a > far and a % 8 == 0 and a > s:
                    pw = self.word(a - 8)
                    if self.word(a - 4) == 0 or (pw >> 26) == 3:
                        e = a
                        while e > s and self.word(e - 4) == 0:
                            e -= 4
                        pe = self.word(e - 4)
                        return (e + 4 if pe >> 26 in (2, 3) or branch_target(e, pe) else e), 'noreturn', out
            if t is not None:
                if s <= t < limit:
                    far = max(far, t)
                else:
                    out.append((a, t))
            stop = w == JR_RA or is_uncond(w)
            if op == 0 and (w & 63) == 8 and w != JR_RA:
                tab, ts = self._jump_table(a, s, limit)
                if ts:
                    far = max([far] + ts)
                    self.tables[a] = (tab[0], len(ts))
                stop = True
            if stop and far <= a + 4:
                return min(a + 8, limit), 'return', out
            a += 4
        e = limit
        while e > s + 4 and self.word(e - 4) == 0:
            e -= 4
        pw = self.word(e - 4)
        if e < limit and ((pw >> 26) in (2, 3) or pw == JR_RA or branch_target(e, pw)):
            e += 4
        return e, 'limit', out

    def _inner_j(self, t):
        """Is t a label inside of a function of caplib? Its assembly jumps with j there; the code in front of such a label runs into it."""
        return self.name == 'main' and CAPLIB[0] <= t < CAPLIB[1] and self.word(t - 8) != JR_RA and self.word(t - 4) != 0

    def _find_funcs(self):
        main = self.name == 'main'
        self.tables = {}
        if main:
            lo, hi = self.sections['.text']
            cand = hi
        else:
            lo, last, strings = self._text
            cand = (last + 0x4000) & ~3                   # provisional: text ends soon after the last evidence
            cand = min(cand, strings)
            hi = cand
        how = {}
        for s in self.symbols:
            if s.kind in ('global', 'weak') and lo <= s.addr < (hi if main else last + 4) and s.addr % 4 == 0:
                how[s.addr] = 'sym'
        for a, r in self.reloc_at.items():
            # every forward j is a tail call too: GCC uses b inside a function (checked on all of main; caplib: _inner_j)
            if r[0] == 2 and isinstance(r[1], int) and lo <= r[1] < hi and (self.word(a) >> 26 == 3 or r[1] > a and not self._inner_j(r[1])):
                how.setdefault(r[1], 'jal')
        if not main:
            how.setdefault(self.header['prologue'], 'ptr')
            how.setdefault(self.header['epilogue'], 'ptr')
        for round_ in range(2):
            starts = sorted(how)
            funcs, crossing, ends = {}, [], {}
            i, a, text_end, prev, residue = 0, lo, None, None, []
            while a < hi:
                while i < len(starts) and starts[i] < a:
                    i += 1
                if i < len(starts) and starts[i] == a:
                    ev = how[a]
                else:
                    nxt = starts[i] if i < len(starts) else hi
                    b = a
                    while b < nxt and self.word(b) == 0:
                        b += 4
                    if not main and a > last and (b >= hi or b >= (a + 0x7F & ~0x7F)):
                        text_end = a
                        break
                    if b >= nxt:
                        a = nxt
                        continue
                    if main and b % 8 == 0 and self.word(b + 4) == 0 and self.word(b) >> 26 not in (2, 3) and \
                            self.word(b) != JR_RA and branch_target(b, self.word(b)) is None:
                        residue.append(b)
                        a = b + 8
                        continue
                    a, ev = b, 'scan'
                lim = next((x for x in starts[i:i + 2] if x > a), hi)
                e, end, out = self._walk(a, lim)
                if ev == 'scan' and prev is not None and (a % 8 or any(prev <= t < a for _, t in out)):
                    # not a start: code after a call that does not return, or an exception landing pad
                    funcs[prev] = (e, funcs[prev][1], end)
                    crossing += [(prev, x, t) for x, t in out if not prev <= t < e]
                    a = max(e, a + 4)
                    continue
                prev = a
                funcs[a] = (e, ev, end)
                crossing += [(a, x, t) for x, t in out]
                a = max(e, a + 4)
            if round_ == 0:                                # addresses taken in data or code that start nothing yet
                added, tabs = 0, set()
                for x, (t, n) in self.tables.items():
                    tabs.update(range(t, t + 4 * n, 4))
                fa = sorted(funcs)
                top = text_end or hi
                for x, r in self.reloc_at.items():
                    t = r[1]
                    if r[0] in (0, 3) and x not in tabs and isinstance(t, int) and lo <= t < top and t % 8 == 0 and \
                            t not in funcs:
                        k = bisect.bisect_right(fa, t) - 1
                        s0 = fa[k]
                        # only where the code before it is finished: a jump and its delay slot, then padding
                        p = t - 4
                        while p > s0 and self.word(p) == 0:
                            p -= 4
                        if (self.word(p) == JR_RA or self.word(p - 4) == JR_RA) and self.word(t) and \
                                (r[0] == 0 or t == s0 or self.section(x) != '.text'):
                            how[t] = 'ptr'
                            added += 1
                if not added:
                    break
        if not main:
            end = max(e for e, _, _ in funcs.values())
            self.sections['.text'] = (lo, end)
            self.sections['.data'] = ((end + 0x7F) & ~0x7F, self._text[2])
            self.sections['.sndata'] = (self._text[2], len(self.data))
        self.residue = residue
        self.funcs = []
        named = {}
        for s in self.symbols:
            if s.kind in ('global', 'weak') and s.name:
                named.setdefault(s.addr, s.name)
        for a in sorted(funcs):
            e, ev, end = funcs[a]
            self.funcs.append(Func(self.name, a, e - a, named.get(a) or 'func_%08X' % a, ev))
        taken = {r[1] for r in self.reloc_at.values() if r[0] in (0, 3)}
        for f in self.funcs:
            if f.how == 'scan' and f.addr in taken:
                f.how = 'ptr'
        # branches out of a function: into another function = a doubtful boundary
        for f0, x, t in crossing:
            self.bounds.append(('branch', f0, x, t))
        for a, (e, ev, end) in funcs.items():
            if end == 'limit':
                pw, qw = self.word(e - 8), self.word(e - 4)
                if not (pw >> 26 in (2, 3) or (pw >> 26 == 0 and pw & 63 in (8, 9)) or is_uncond(pw) or qw in (0x42000018,)):
                    self.bounds.append(('open end', a, e, 0))
                elif pw >> 26 == 3:
                    self.stats['ends_in_call'] = self.stats.get('ends_in_call', 0) + 1

    def _build(self):
        if self.name == 'main':
            self._parse_main()
        else:
            self._parse_module()
        self._find_funcs()

    def check(self):
        """(overlaps, code bytes outside every function)."""
        over, gap = 0, -4 * len(self.residue)
        prev = self.sections['.text'][0]
        for f in self.funcs:
            over += f.addr < prev
            gap += sum(4 for a in range(prev, f.addr, 4) if self.word(a))
            prev = f.addr + f.size
        gap += sum(4 for a in range(prev, self.sections['.text'][1], 4) if self.word(a))
        return over, gap


_loaded = {}


@functools.lru_cache(None)
def own_hash():
    with open(os.path.abspath(__file__), 'rb') as f:
        return hashlib.sha1(f.read()).hexdigest()


def save(path, data):
    """Write a file of the build. The same content leaves it untouched, so that ninja does not go on from there."""
    if isinstance(data, str):
        data = data.encode('utf-8')
    if os.path.exists(path):
        with open(path, 'rb') as f:
            if f.read() == data:
                return
    os.makedirs(os.path.dirname(path) or '.', exist_ok=True)
    with open(path, 'wb') as f:
        f.write(data)


def cached(name):
    """Is there a parsed image in the cache (current or not)?"""
    return os.path.exists(os.path.join(CACHE, name + '.pkl'))


def load(name):
    if name in _loaded:
        return _loaded[name]
    img = Image(name)
    key = (hashlib.sha1(img.data).hexdigest(), own_hash())
    pk = os.path.join(CACHE, name + '.pkl')
    def take(img, c):
        for k in attrs:
            setattr(img, k, c[k])
        img.symbols = [Sym(*s) for s in c['symbols']]
        img.funcs = [Func(name, *f) for f in c['funcs']]
    attrs = ('bias', 'gp', 'header', 'sections', 'reloc_at', 'bounds', 'stats', 'tables', 'residue')
    try:
        with open(pk, 'rb') as f:
            c = pickle.load(f)
        if c['key'] != key:
            raise ValueError
        take(img, c)
    except (OSError, ValueError, KeyError, EOFError, pickle.PickleError):
        def make():
            img._build()
            return pickle.dumps(dict({k: getattr(img, k) for k in attrs}, key=key,
                                     symbols=[(s.name, s.addr, s.kind) for s in img.symbols],
                                     funcs=[(f.addr, f.size, f.name, f.how) for f in img.funcs]), 4)
        c = store.result('image', store.digest(name, *key, store.scripts('image'), store.container()), make)
        try:
            os.makedirs(CACHE, exist_ok=True)
            tmp = '%s.%d' % (pk, os.getpid())
            with open(tmp, 'wb') as f:
                f.write(c)
            os.replace(tmp, pk)
        except OSError:
            pass
        take(img, pickle.loads(c))
    img._index()
    _loaded[name] = img
    return img


def find(ref):
    """'cPl00:0x100', 'cPl00:name', a name or an address of main -> Func (main first, then the modules)."""
    if ':' in ref and '::' not in ref.split(':', 1)[0] + ':' and ref.split(':', 1)[0] in names():
        img, x = ref.split(':', 1)
        f = load(img).func(x)
        if not f and re.fullmatch(r'0x[0-9a-fA-F]+', x):
            f = load(img).in_func(int(x, 16))
        return f
    f = load('main').func(ref)
    if not f and re.fullmatch(r'0x[0-9a-fA-F]+', ref):
        return load('main').in_func(int(ref, 16))
    if not f:
        for n in names()[1:]:
            f = load(n).func(ref)
            if f:
                break
    return f


def info(img):
    print('%s: %d functions, %d symbols (%d imported)' % (
        img.name, len(img.funcs), len(img.symbols), sum(s.kind == 'import' for s in img.symbols)))
    for s, (a, e) in img.sections.items():
        print('  %-18s 0x%06x-0x%06x  %d' % (s, a, e, e - a))
    ev = {}
    for f in img.funcs:
        ev[f.how] = ev.get(f.how, 0) + 1
    over, gap = img.check()
    print('  starts by evidence:', ', '.join('%s %d' % x for x in sorted(ev.items())))
    print('  checks: %d overlaps, %d code bytes outside functions, %d doubtful (%s)' % (
        over, gap, len(img.bounds), img.stats))
    if img.residue:
        print('  stripped-function leftovers: %d (8 bytes each)' % len(img.residue))
    print('  switch tables: %d;  header: %s' % (len(img.tables), {
        k: hex(v) if isinstance(v, int) else v for k, v in img.header.items()}))
    for b in img.bounds[:30]:
        print('    %s in %s at 0x%x -> 0x%x (%s)' % (b[0], img.func(b[1]).name, b[2], b[3], img.label(b[3])))


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return
    if a[0] == '--check':
        tot = [0] * 5
        for n in names():
            i = load(n)
            over, gap = i.check()
            t = (len(i.funcs), over, gap, len(i.bounds), sum(f.how == 'scan' for f in i.funcs))
            tot = [x + y for x, y in zip(tot, t)]
            if over or gap or i.bounds:
                print('%-6s %5d functions, %d overlaps, %d loose code bytes, %d doubtful, %d by scan only' % ((n,) + t))
        print('all: %d functions, %d overlaps, %d loose code bytes, %d doubtful, %d by scan only' % tuple(tot))
        return
    img = load(a[0])
    what = a[1] if len(a) > 1 else '--info'
    if what == '--info':
        info(img)
    elif what == '--funcs':
        for f in img.funcs:
            print('0x%06x %6d %-4s %s' % (f.addr, f.size, f.how, f.demangled))
    elif what in ('--syms', '--imports'):
        for s in sorted(img.symbols, key=lambda s: (s.addr, s.name)):
            if s.name and (what == '--syms' or s.kind == 'import'):
                print('0x%06x %-6s %s' % (s.addr, s.kind, s.name))
    else:
        sys.exit('image.py: unknown option ' + what)


if __name__ == '__main__':
    main(sys.argv[1:])
