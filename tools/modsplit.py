#!/usr/bin/env python3
"""Take a loadable module (disc/modules/<module>.rel) apart into assembly.

  modsplit.py r001 [...]     write asm/modules/em10/ (the build does it when something changed)
  modsplit.py --all          all of them, in parallel
  modsplit.py --table        print config/module_sections.csv anew: the units and their starts in .text stay,
                             all other places are found from the code; contradictions go to stderr

    asm/modules/<module>/<unit>.s             the code of a unit
    asm/modules/<module>/<unit>.<section>.s   its .data, .rodata, ...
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
import modbuild as mb  # noqa: E402
import store  # noqa: E402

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
        out = {}
        for u, places in us:
            for s, (a, b) in places.items():
                flags = {'.text': ', "ax"', '.rodata': ', "a"', '.gcc_except_table': ', "aw"', '.data': ', "aw"'}.get(s, ', "aw", @nobits')
                head = ['.include "macro.inc"', '', '.section %s%s' % (s, flags)]
                if u == 'linker' and s in mb.NOBITS and a % 8 == 0:   # common variables, also of compiled files
                    head.append('.align 3')
                body = ['.set noat', '.set noreorder'] + self.code(a, b) if s == '.text' else self.data(a, b, s in mb.NOBITS)
                out[mb.asm_file(m.name, u, s)] = ('\n'.join(head + body) + '\n').encode()
        out['asm/modules/%s/symbols.txt' % m.name] = ('elf %s\n' % m.header['elf_name'] + ''.join('%s\n' % s.name for s in m.symbols[1:])).encode()
        return out


def borders(m):
    """{section: start} and the places where the runtime and the linker's own data start, from the module."""
    import inventory
    kd = inventory.kinds(m)
    d, end = m.data, mb.image_end(m.name)
    up = lambda x: (x + 0x7F) & ~0x7F  # noqa: E731
    sym = {s.name: s.addr for s in m.symbols if s.kind in ('global', 'weak')}
    data = m.sections['.data'][0]
    users = collections.defaultdict(set)                    # address -> kinds of the functions that use it
    for a, r in m.reloc_at.items():
        if isinstance(r[1], int) and r[1] >= data and m.in_func(a):
            users[r[1]].add(kd[m.in_func(a).addr])
    lib = sorted(t for t, k in users.items() if k == {'lib'})
    game = [t for t, k in users.items() if 'game' in k]
    # .data: the runtime's part starts with the pointer into the destructor list, the last piece is the frame table
    crt = min(t for t in lib if m.reloc_at.get(t, (0, 0))[1] == sym['__DTOR_LIST__'] + 4)
    if sym['__CTOR_LIST__'] > up(crt) and 'sn_frame_table' not in sym:
        tail, last = None, crt + 4
    else:
        tail = last = sym['__CTOR_LIST__']
        a = sym.get('sn_frame_table', sym['__DTOR_LIST__'])
        while m.word(a):
            a += 4
        last = a + 4
    out = {'.text': m.funcs[0].addr, '.data': data, '.rodata': up(last)}
    # exception tables: the frame tables in the runtime's .data point to them (the game's units have none)
    ex = [r[1] for a, r in m.reloc_at.items() if r[0] == 3 and isinstance(r[1], int) and crt <= a < last and r[1] > last and
          r[1] % 0x80 == 0]
    z = end
    while d[z - 1] == 0:
        z -= 1
    z = max([z] + [a + 4 for a in m.reloc_at if a < end])   # a table of imported addresses is all zeros
    if ex:
        out['.gcc_except_table'] = min(ex)
    out['.sbss'] = up(z)
    ti = [a for n, a in sym.items() if a >= out['.sbss']]
    small = [a for a in ti if a < out['.sbss'] + 0x80]
    out['.bss'] = up(max(small) + 1) if small else out['.sbss']
    if not small:
        del out['.sbss']
    ro_end = out.get('.gcc_except_table', up(z))
    ro = [t for t in lib if out['.rodata'] <= t < ro_end and t > max([g for g in game if g < ro_end], default=0)]
    bss = [t for t in lib if t >= out['.bss'] and not m.sym_at(t)]
    after = [t for t in set(users) | set(sym.values()) if bss and t > max(bss) and t < end]
    run = {'.text': m.func('__do_global_dtors').addr, '.data': crt, '.rodata': min(ro) if ro else None,
           '.gcc_except_table': out.get('.gcc_except_table'), '.bss': min(bss) if bss else None}
    link = {'.data': tail, '.sbss': out.get('.sbss'), '.bss': min(after) if after else None}
    return out, run, link


def data_starts(m, rows):
    """Where the units start in .data, .rodata and .bss, from the units' starts in .text: a nameless variable or
    literal belongs to the unit whose code uses it, and the units have the same order in every section.
    -> ([{section: start}], contradictions, {section: start} of the runtime)"""
    import bisect
    out, run, link = borders(m)
    first = [r['.text'] for r in rows]
    unit = lambda a: bisect.bisect_right(first, a) - 1  # noqa: E731
    users = collections.defaultdict(set)
    for a, r in m.reloc_at.items():
        if isinstance(r[1], int):
            users[r[1]].add(a)

    def owners(t, seen=()):
        s = set()
        for a in users.get(t, ()):
            if a < run['.text']:
                s.add(unit(a))
            elif a >= m.sections['.data'][0] and a in line and a not in seen and len(seen) < 6:   # through a table
                k = bisect.bisect_right(marks, a) - 1
                if m.sym_at(marks[k]) is None:
                    s |= owners(marks[k], seen + (a,))
        return s
    res, odd = [{} for _ in rows], []
    marks = sorted(t for t in users if t >= m.sections['.data'][0])
    line = set(m.reloc_at)
    for s in ('.data', '.rodata', '.bss'):
        lo = out[s]
        hi = min(x for x in (run.get(s), link.get(s), out.get({'.data': '.rodata', '.rodata': '.gcc_except_table'}.get(s)),
                             out.get('.sbss') if s != '.bss' else None, out['.bss'] if s != '.bss' else None,
                             mb.image_end(m.name)) if x)
        if lo >= hi:
            continue
        own = [(t, min(o)) for t in marks if lo <= t < hi for o in [owners(t)] if len(o) == 1]
        # the longest rising row of owners; what is not in it contradicts the order
        best, back, tail = [], [], []
        for i, (t, u) in enumerate(own):
            k = bisect.bisect_right([own[j][1] for j in tail], u)
            back.append(tail[k - 1] if k else None)
            if k == len(tail):
                tail.append(i)
            else:
                tail[k] = i
        i = tail[-1] if tail else None
        while i is not None:
            best.append(own[i])
            i = back[i]
        best.reverse()
        odd += ['%s 0x%x is used by unit %d only' % (s, t, u) for t, u in own if (t, u) not in best]
        for t, u in best:
            res[u].setdefault(s, t)
        if s == '.rodata':
            # nearly every file begins with "bad_alloc", an unused string from a header: it stands in front of
            # the unit's first literal, and is all that a unit without literals has
            bad = [lo + x.start() for x in re.finditer(rb'bad_alloc\0', m.data[lo:hi])]
            last = {u: t for t, u in best}
            for u, t in last.items():
                res[u]['last'] = t
            # (the small file with the operators new and delete does not have it)
            have = sorted(last) + [len(rows)]
            for i, j in zip(have, have[1:]):
                p = [x for x in bad if last[i] < x < (res[j][s] if j < len(rows) else hi)]
                free = [u for u in range(i + 1, j + 1) if u == len(rows) or rows[u]['unit'] != 'new']
                n = min(len(p), len(free))
                for u, x in zip(free[len(free) - n:], p[len(p) - n:]):
                    if u < len(rows):
                        res[u][s] = x
                    else:
                        run[s] = x
        if best:
            res[best[0][1]][s] = lo
        else:
            res[0][s] = lo
    return res, odd, run


def table():
    """config/module_sections.csv anew, from its units and their starts in .text."""
    import csv
    done = {}
    for n in im.names()[1:]:
        m = im.load(n)
        _, _, link = borders(m)
        rows = [{'unit': r['unit'], '.text': int(r['.text'], 16)} for r in mb.tables().get(n, [])
                if r['unit'] not in ('runtime', 'linker')] or [{'unit': n, '.text': m.funcs[0].addr}]
        res, odd, run = data_starts(m, rows)
        for x in odd:
            print('%s: %s' % (n, x), file=sys.stderr)
        for r, d in zip(rows, res):
            r.update(d)
        done[n] = rows + [dict(run, unit='runtime'), dict(link, unit='linker')]
    # a file that is in several modules has the same literals in each: what is more belongs to the next unit
    moved = True
    while moved:
        moved, size = False, collections.defaultdict(list)
        for rows in done.values():
            for i, r in enumerate(rows[:-2]):
                nxt = [x['.rodata'] for x in rows[i + 1:] if x.get('.rodata')]
                if r.get('.rodata') and nxt:
                    size[r['unit'], rows[i + 1]['.text'] - r['.text']].append((nxt[0] - r['.rodata'], r, rows[i + 1]))
        for x in size.values():
            least = min(v[0] for v in x)
            for much, r, after in x:
                if much > least and r['.rodata'] + least > r.get('last', 0):
                    after['.rodata'], moved = r['.rodata'] + least, True
    w = csv.writer(sys.stdout, lineterminator='\n')
    w.writerow(['image', 'unit'] + mb.SECTIONS)
    for n, rows in done.items():
        for r in rows:
            w.writerow([n, r['unit']] + ['0x%x' % r[s] if r.get(s) else '' for s in mb.SECTIONS])


class Unit:
    """A unit of a module as tools/deadstrip.py needs it for a compiled source."""

    def __init__(self, module, unit):
        self.split = s = Split(module)
        self.m = m = s.m
        d = dict(mb.units(module))[unit]
        lo, hi = d.get('.text', (0, 0))
        inside = lambda a: any(x <= a < y for k, (x, y) in d.items() if k != '.text')  # noqa: E731
        self.info = {'head': [], 'functions': [[f.name, [], f.addr, f.size] for f in m.funcs if lo <= f.addr < hi],
                     'data': {n: a for a, ns in s.names.items() if inside(a) for n, _ in ns}}

    def weak(self, addr):
        return any(w for _, w in self.split.names.get(addr, ()))

    def reloc(self, addr):
        """The relocated field at an address: (type, name, addend) or None."""
        r = self.m.reloc_at.get(addr)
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
    elif args[0] == '--table':
        table()
    elif args[0] == '--all':
        import multiprocessing
        with multiprocessing.Pool() as p:
            p.map(one, list(mb.tables()), 1)
    else:
        for x in args:
            one(x)
