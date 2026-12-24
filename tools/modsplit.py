#!/usr/bin/env python3
"""Take a loadable module (disc/modules/<module>.rel) apart into assembly.

  modsplit.py r001 [...]     write asm/modules/em10/ (the build does it when something changed)
  modsplit.py --all          all of them, in parallel

    asm/modules/<module>/<unit>.s             the code of a unit
    asm/modules/<module>/<unit>.<section>.s   its .data, .rodata, ...
    asm/modules/<module>/names.ld             the names made up here (func_, D_, .L), for the other objects of the module
    asm/modules/<module>/inline.ld            the places of the inline functions (vtables.ld: virtual tables), each a section
    asm/modules/<module>/symbols.txt          name of the ELF file, then the symbols in the order of the module's table

A module stores every relocated field, so all names in the assembly are exact: %hi, %lo, jal and .word
have a name exactly where the original has a relocation, imported names included. Names come
from the module's own table; the others are func_, D_ and jtbl_ with the offset in the module.
"""
import collections
import functools
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image as im  # noqa: E402
import deadstrip  # noqa: E402
import modbuild as mb  # noqa: E402
import store  # noqa: E402

ONCE = deadstrip.ONCE
ELF_NAME = '..\\PS2_EE_RELEASE\\%s.elf'
OPERAND = '@@'
ELF_TYPE = {0: 6, 1: 5, 2: 4, 3: 2}                     # type of the module format -> of an ELF object


class Split:
    def __init__(self, name):
        m = self.m = im.load(name)
        self.end = mb.image_end(name)
        self.names = collections.defaultdict(list)          # address -> [(name, weak)]
        for s in m.symbols:
            if s.kind in ('global', 'weak'):
                self.names[s.addr].append((s.name, s.kind == 'weak'))
        self.func = {f.addr: f for f in m.funcs}
        self.tab = {t: n for t, n in m.tables.values()}
        self.text = m.sections['.text']
        self.memo = {}
        # a %hi/%lo never means the middle of another function: it is a table whose index does not start at 0
        # (&tbl[i - 5]), so the address lies in front of the table, here in front of the first variable
        self.data0 = m.sections['.data'][0]
        self.before = {r[1] for a, r in m.reloc_at.items() if r[0] < 2 and isinstance(r[1], int) and
                       self.text[0] <= r[1] < self.text[1] and r[1] not in self.func and m.in_func(r[1]) != m.in_func(a)}

    @functools.cached_property
    def targets(self):
        """Every address that something refers to: it gets a label."""
        m = self.m
        out = {r[1] for r in m.reloc_at.values() if isinstance(r[1], int) and not (r[0] < 2 and r[1] in self.before)}
        if self.before:
            out.add(self.data0)
        for f in m.funcs:
            for a in range(f.addr, f.addr + f.size, 4):
                t = im.branch_target(a, m.word(a))
                if t is not None:
                    out.add(t)
        return out

    def label(self, t):
        if t in self.names:
            return self.names[t][0][0]
        if t in self.func:
            return self.func[t].name
        if self.text[0] <= t < self.text[1]:
            return '.L%08X' % t if self.m.in_func(t) else 'D_%08X' % t
        return ('jtbl_%08X' if t in self.tab else 'D_%08X') % t

    def ref(self, r):
        if r[0] < 2 and r[1] in self.before:
            return '%s - 0x%X' % (self.label(self.data0), self.data0 - r[1] - r[2])
        n = r[1] if isinstance(r[1], str) else self.label(r[1])
        return '%s + 0x%X' % (n, r[2]) if r[2] else n

    def disasm(self, w, operand):
        """Text of an instruction word; with an operand, OPERAND stands for the immediate or the target."""
        key = (w, operand)
        s = self.memo.get(key)
        if s is None:
            import rabbitizer
            ins = rabbitizer.Instruction(w, vram=0, category=rabbitizer.InstrCategory.R5900)
            s = ins.disassemble(immOverride=OPERAND) if operand else ins.disassemble()
            if not ins.isValid() or s.startswith('.word') or 'invalid' in s.lower():
                s = '.word      0x%08X' % w
            if operand and OPERAND not in s:
                sys.exit('modsplit.py: %s: no place for a name in %08x %s' % (self.m.name, w, s))
            self.memo[key] = s
        return s

    def code(self, lo, hi):
        m, out, delay = self.m, [], False
        rel, word, targets = m.reloc_at, m.word, self.targets
        ends = {f.addr + f.size: f for f in m.funcs if lo <= f.addr < hi}
        a = lo
        while a < hi:
            if a in ends:
                out.append('endlabel %s' % self.names.get(ends[a].addr, [(ends[a].name,)])[0][0])
            if a in self.func:
                out += ['', '.align 3'] if a % 8 == 0 else ['']
                for n, weak in self.names.get(a) or [(self.func[a].name, False)]:
                    out.append(('weaklabel ' if weak else 'glabel ') + n)
            elif a in self.names:
                out += [('weaklabel ' if weak else 'glabel ') + n for n, weak in self.names[a]]
            elif a in targets:
                out.append(self.label(a) + ':')
            w = word(a)
            r = rel.get(a)
            t = im.branch_target(a, w)
            if r:
                s = self.disasm(w & (0xFC000000 if r[0] == 2 else 0xFFFF0000), True) if r[0] != 3 else '.word      @@'
                n = self.ref(r)
                s = s.replace(OPERAND, n if r[0] > 1 else '%%%s(%s)' % ('hi' if r[0] else 'lo', n))
            elif t is not None:
                s = self.disasm(w & 0xFFFF0000, True).replace(OPERAND, self.label(t))
            else:
                s = self.disasm(w, False)
            out.append('    /* %05X %s */  %s%s' % (a, w.to_bytes(4, 'little').hex().upper(), ' ' if delay else '', s))
            delay = t is not None or w >> 26 in (2, 3) or (w >> 26 == 0 and w & 63 in (8, 9))
            a += 4
        if hi in ends:
            out.append('endlabel %s' % self.names.get(ends[hi].addr, [(ends[hi].name,)])[0][0])
        return out

    def data(self, lo, hi, nobits=False):
        m, out = self.m, []
        marks = sorted({t for t in self.targets if lo <= t < hi} | {t for t in self.names if lo <= t < hi} | {lo})
        if hi == self.end and hi in self.names:
            marks.append(hi)
        for a, b in zip(marks, marks[1:] + [hi]):
            ns = self.names.get(a) or [(self.label(a), False)] if a in self.targets or a in self.names else []
            out.append('')
            out += [('weakdlabel ' if weak else 'dlabel ') + n for n, weak in ns]
            if nobits:
                if m.read(a, b - a).strip(b'\0'):
                    sys.exit('modsplit.py: %s: 0x%x is not empty' % (m.name, a))
                out.append('    /* %05X */  .space 0x%X' % (a, b - a))
            else:
                self.values(a, b, out)
            if ns:
                out.append('enddlabel ' + ns[0][0])
        return out

    def values(self, a, b, out):
        m = self.m
        while a < b:
            r = m.reloc_at.get(a)
            if r:
                out.append('    /* %05X */  .word %s' % (a, self.ref(r)))
                a += 4
                continue
            s = m.data[a:b].split(b'\0', 1)[0]
            if a % 4 == 0 and len(s) > 1 and a + len(s) < b and re.fullmatch(rb'[\t\n\r\x1b\x20-\x7e\x80-\xfc]+', s) and \
                    self.is_text(s):
                e = a + len(s) + 1
                out.append('    /* %05X */  .asciz "%s"' % (a, self.quote(s)))
                p = min(b, e + 3 & ~3)
                if p > e and not m.data[e:p].strip(b'\0'):
                    out.append('    .align 2')
                    e = p
                a = e
            elif a % 4 or b - a < 4:
                out.append('    /* %05X */  .byte 0x%02X' % (a, m.data[a]))
                a += 1
            else:
                e = a
                while e + 4 <= b and e not in m.reloc_at and not m.word(e):
                    e += 4
                if e - a >= 32:
                    out.append('    /* %05X */  .space 0x%X' % (a, e - a))
                    a = e
                else:
                    out.append('    /* %05X */  .word 0x%08X' % (a, m.word(a)))
                    a += 4

    @staticmethod
    def is_text(s):
        """A string and not a number that happens to be printable."""
        try:
            t = s.decode('shift_jis')
        except UnicodeDecodeError:
            return False
        return len(s) >= 4 or t.isalnum()

    @staticmethod
    def quote(s):
        return ''.join('\\' + chr(c) if c in b'"\\' else chr(c) if 32 <= c < 127 else
                       {9: '\\t', 10: '\\n', 13: '\\r'}.get(c, '\\%03o' % c) for c in s)

    def files(self):
        """{path: contents} of all that is written for the module."""
        m = self.m
        us = mb.units(m.name)
        out, first = {}, {}
        for u, places in us:
            for s in places:
                first.setdefault(s, u)
        for u, places in us:
            for s, (a, b) in places.items():
                flags = {'.text': ', "ax"', '.rodata': ', "a"', '.gcc_except_table': ', "aw"', '.data': ', "aw"'}.get(s, ', "aw", @nobits')
                head = ['.include "macro.inc"', '', '.section %s%s' % (s, flags)]
                if u == 'linker' and s in mb.NOBITS and a % 8 == 0:   # common variables, also of compiled files
                    head.append('.align 3')
                body = ['.set noat', '.set noreorder'] + self.code(a, b) if s == '.text' else self.data(a, b, s in mb.NOBITS)
                if (u, s) in ONCE:
                    head, body = ['.include "macro.inc"', '', '.set noat', '.set noreorder'], deadstrip.once(body, ONCE[u, s])
                out[mb.asm_file(m.name, u, s)] = ('\n'.join(head + body) + '\n').encode()
                if (u, s) in ONCE:
                    out['asm/modules/%s/%s.ld' % (m.name, u)] = ''.join('. = 0x%X; *("%s%s")\n' % (
                        x - dict(us)[first[s]][s][0], ONCE[u, s], self.names[x][0][0]) for x in sorted(self.names) if a <= x < b).encode()
        inner = {r[1] for r in m.reloc_at.values() if isinstance(r[1], int) and r[1] not in self.before} | ({self.data0} if self.before else set())
        out['asm/modules/%s/names.ld' % m.name] = ''.join('PROVIDE("%s" = 0x%X);\n' % (
            self.label(t), t) for t in sorted(inner) if t not in self.names).encode()
        out['asm/modules/%s/symbols.txt' % m.name] = ('elf %s\n' % m.header['elf_name'] + ''.join('%s\n' % s.name for s in m.symbols[1:])).encode()
        return out


class Unit:
    """A file of a module as tools/deadstrip.py needs it for a compiled source."""

    def __init__(self, module, unit):
        self.split = s = Split(module)
        self.m = m = s.m
        us = mb.units(module)
        tables = dict(us).get('vtables', {})             # one section, .data or .gcc_except_table
        self.info = deadstrip.unit_info(m, unit, dict(us)[unit], next(iter(tables.values()), (0, 0)),
                              mb.tail(module, unit), s.names, lambda a: (self.reloc(a) or (0, None))[1])

    def weak(self, addr):
        return any(w for _, w in self.split.names.get(addr, ()))

    def reloc(self, addr):
        """The relocated field at an address: (type, name, addend) or None."""
        r, s = self.m.reloc_at.get(addr), self.split
        if r and r[0] < 2 and r[1] in s.before:
            return ELF_TYPE[r[0]], s.label(s.data0), r[1] + r[2] - s.data0
        return r and (ELF_TYPE[r[0]], r[1] if isinstance(r[1], str) else self.split.label(r[1]), r[2])


def one(n):
    """The files of a module. What decides them: its .rel, its rows of config/module_sections.csv and the scripts."""
    key = store.digest(n, store.scripts('modsplit'), store.container(), store.read(os.path.join(im.MODDIR, n + '.rel')),
                       store.rows('module_sections.csv', n))
    files = store.unpack(store.result('modsplit', key, lambda: store.pack(Split(n).files())))
    d = os.path.join(im.ROOT, 'asm', 'modules', n)
    os.makedirs(d, exist_ok=True)
    for p, b in files.items():
        im.save(os.path.join(im.ROOT, p), b)
    for x in os.listdir(d):
        if 'asm/modules/%s/%s' % (n, x) not in files:
            os.remove(os.path.join(d, x))


if __name__ == '__main__':
    args = sys.argv[1:]
    if not args or args[0] in ('-h', '--help'):
        print(__doc__)
    elif args[0] == '--all':
        import multiprocessing
        with multiprocessing.Pool() as p:
            p.map(one, list(mb.tables()), 1)
    else:
        for x in args:
            one(x)
