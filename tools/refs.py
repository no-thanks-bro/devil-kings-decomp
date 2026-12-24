#!/usr/bin/env python3
"""Who calls, reads or points to a function or a data address, over every image.

  refs.py X                 users of X: a mangled or demangled name, an address of main (0x...), cPl00:0x...
  refs.py X --from          the other direction: what the function X calls and reads
  refs.py --strings [RE] [--image cPl00]   strings with their users (main by default)
  refs.py --ctors [--image cPl00|all]      static constructors and destructors in the order of the lists

Users in modules are given for the first copy of a function only; '(+N copies)' counts the modules that
hold the same code. Users of main addresses inside a named object are found by address: 0x3ca1e8 is
shown as CamCtrl+0x8, and `refs.py CamCtrl` lists the users of every address up to the next symbol
(sizes are not known). main is linked, so its references are recovered (see image.py).
"""
import bisect
import collections
import os
import pickle
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import demangle as dm  # noqa: E402
import image as im  # noqa: E402

PK = os.path.join(im.ROOT, 'build', 'refs.pkl')
SHORT = {0: 'lo', 1: 'hi', 2: 'call', 3: 'pointer', 7: 'gp'}
READ = {32: 'read', 33: 'read', 34: 'read', 35: 'read', 36: 'read', 37: 'read', 39: 'read', 49: 'read', 55: 'read',
        30: 'read', 54: 'read', 40: 'write', 41: 'write', 43: 'write', 57: 'write', 63: 'write', 31: 'write',
        62: 'write', 9: 'address', 2: 'jump', 3: 'call'}


def build():
    """main address -> [(image, address of the word, how)], from the first copies and all module data."""
    import inventory
    main, idx, copies, missing = im.load('main'), {}, collections.Counter(), {}
    for n, rows in inventory.scan():
        img = im.load(n)
        text = img.sections['.text']
        own = [(f.addr, f.addr + f.size) for f, _, ref, _ in rows if ref == f.ref or n == 'main']
        st = [a for a, _ in own]
        for f, _, ref, _ in rows:
            if ref != f.ref:
                copies[ref] += 1
        for a, (t, tgt, add) in img.reloc_at.items():
            if t == 1:
                continue
            if n != 'main':
                if not isinstance(tgt, str):
                    continue
                s = main._sn.get(tgt)
                if s is None:
                    missing.setdefault(tgt, []).append((n, a))
                    continue
                tgt = s.addr + (add if add < 0x80000000 else add - (1 << 32))
            if text[0] <= a < text[1]:
                i = bisect.bisect_right(st, a) - 1
                if i < 0 or a >= own[i][1]:
                    continue
                how = READ.get(img.word(a) >> 26, SHORT[t])
            else:
                how = 'pointer'
            idx.setdefault(tgt, []).append((n, a, how))
    d = {'key': key(), 'idx': idx, 'copies': dict(copies), 'missing': missing}
    os.makedirs(os.path.dirname(PK), exist_ok=True)
    tmp = PK + '.%d' % os.getpid()
    with open(tmp, 'wb') as f:
        pickle.dump(d, f, 4)
    os.replace(tmp, PK)
    return d


def key():
    p = os.path.dirname(os.path.abspath(__file__))
    return tuple(int(os.stat(os.path.join(p, x)).st_mtime) for x in ('image.py', 'inventory.py', 'refs.py'))


def index():
    try:
        with open(PK, 'rb') as f:
            d = pickle.load(f)
        if d['key'] == key():
            return d
    except (OSError, KeyError, EOFError, pickle.PickleError):
        pass
    return build()


def local_index(img):
    """address -> [(address of the word, how)] inside one image."""
    out = {}
    lo, hi = img.sections['.text']
    for a, (t, tgt, add) in img.reloc_at.items():
        if t != 1 and isinstance(tgt, int):
            out.setdefault(tgt, []).append((a, READ.get(img.word(a) >> 26, SHORT[t]) if lo <= a < hi else 'pointer'))
    return out


def print_users(rows, copies, base=None):
    """rows: (image, word address, how, target address)"""
    grp = collections.OrderedDict()
    for n, a, how, t in sorted(rows, key=lambda r: (r[0] != 'main', r[0], r[1])):
        img = im.load(n)
        f = img.in_func(a)
        k = (n, f.addr if f else a)
        grp.setdefault(k, (f, img, collections.OrderedDict()))[2].setdefault(
            how + ('+0x%x' % (t - base) if base is not None and t != base else ''), []).append(a)
    for (n, a), (f, img, hs) in grp.items():
        c = copies.get('%s:0x%x' % (n, a), 0)
        print('  %-15s %-46s %s%s' % ('%s:0x%x' % (n, a), (f.demangled if f else img.label(a) + ' (data)')[:46],
                                      ', '.join(h + (' x%d' % len(v) if len(v) > 1 else '') for h, v in hs.items()),
                                      '  (+%d copies)' % c if c else ''))
    print('%d users' % len(grp))


def users(x):
    d = index()
    m = im.load('main')
    img, addr = m, None
    mo = re.fullmatch(r'(\w+):(.+)', x) if '::' not in x else None
    if mo and mo.group(1) in im.names():
        img, x = im.load(mo.group(1)), mo.group(2)
    if re.fullmatch(r'0x[0-9a-fA-F]+', x):
        addr = int(x, 16)
    else:
        f = img.func(x)
        s = img._sn.get(x) or next((s for s in img.symbols if s.addr and dm.demangle(s.name) == x), None)
        if not f and not s and img is m:
            f = im.find(x)
            if f:
                img = im.load(f.image)
        if x in d['missing'] and not f and not s:
            print('%s: not in main; imported by' % x)
            return print_users([(n, a, READ.get(im.load(n).word(a) >> 26, 'pointer'), 0) for n, a in d['missing'][x]], d['copies'])
        if not f and not s:
            import nearest
            sys.exit('refs.py: nothing called ' + x + nearest.hint(x))
        addr = f.addr if f else s.addr
    end, named = addr + 1, img.sym_at(addr)
    if named and not img.func(addr):                      # a data object: up to the next symbol
        i = bisect.bisect_right(img._labels, addr)
        end = img._labels[i] if i < len(img._labels) else addr + 0x1000
        e = img.sections.get(img.section(addr) or '', (0, end))[1]
        end = max(addr + 1, min(end, e))
    s = img.cstring(addr) if not img.in_func(addr) else None
    print('%s:0x%x %s%s' % (img.name, addr, dm.demangle(named or '') or img.label(addr), '  "%s"' % s if s and len(s) > 2 else ''))
    if img is m:
        rows = [(n, a, h, t) for t in range(addr, end) for n, a, h in d['idx'].get(t, ())] if end - addr < 200000 else []
    else:
        li = local_index(img)
        rows = [(img.name, a, h, t) for t in range(addr, end) for a, h in li.get(t, ())]
        rows += [(n, a, READ.get(im.load(n).word(a) >> 26, 'pointer'), addr)      # other modules import it by name
                 for n, a in d['missing'].get(named, ()) if n != img.name]
    print_users(rows, d['copies'], addr)


def uses(x):
    f = im.find(x)
    if not f:
        import nearest
        sys.exit('refs.py: no function ' + x + nearest.hint(x))
    img = im.load(f.image)
    print('%s %s, %d bytes' % (f.ref, f.demangled, f.size))
    seen = collections.OrderedDict()
    for a in range(f.addr, f.addr + f.size, 4):
        r = img.reloc_at.get(a)
        if r and r[0] != 1:
            seen.setdefault((r[1], r[2]), []).append(READ.get(img.word(a) >> 26, SHORT[r[0]]))
    for (t, add), hs in seen.items():
        if isinstance(t, int) and f.addr < t < f.addr + f.size:
            continue
        n = t if isinstance(t, str) else img.label(t)
        s = img.cstring(t) if isinstance(t, int) and not img.in_func(t) and not img.sym_at(t) else None
        print('  %-8s %s%s%s%s' % (hs[0], dm.demangle(n) or n, '+0x%x' % add if add else '',
                                   ' x%d' % len(hs) if len(hs) > 1 else '', '  %r' % s if s and len(s) > 2 else ''))


def strings(img):
    """[(address, text, [functions that use it])] for the literals that code or data point to."""
    out = []
    for t, us in sorted(local_index(img).items()):
        if img.section(t) in ('.rodata', '.data', '.sdata') and not img.sym_at(t):
            s = img.cstring(t)
            if s and len(s) > 2 and (img.word(t - 1 & ~3) >> (8 * ((t - 1) & 3)) & 255) == 0:
                fs = []
                for a, h in us:
                    f = img.in_func(a)
                    if (f.name if f else '(data)') not in fs:
                        fs.append(f.name if f else '(data)')
                out.append((t, s, fs))
    return out


def init_lists(img):
    """(constructors, destructors) of an image, from the runs of pointers to _GLOBAL_$I$ / $D$ functions."""
    res = {'I': [], 'D': []}
    for a, (t, tgt, _) in sorted(img.reloc_at.items()):
        if t == 3 and isinstance(tgt, int) and not img.in_func(a):
            f = img.func(tgt)
            if f:
                for k in 'ID':
                    if f.name.startswith('_GLOBAL_$%s$' % k):
                        res[k].append((a, f))
    return res['I'], res['D']


def ctors(names):
    for n in names:
        i, d = init_lists(im.load(n))
        if not i and not d:
            continue
        print('%s: %d constructors, %d destructors (list address, function)' % (n, len(i), len(d)))
        for k, l in (('init', i), ('fini', d)):
            for a, f in l:
                p = dm.parse(f.name)
                print('  %s 0x%06x  0x%06x %6d  %s' % (k, a, f.addr, f.size, p.base if p else f.name))


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return
    names = ['main']
    if '--image' in a:
        i = a.index('--image')
        names = im.names() if a[i + 1] == 'all' else [a[i + 1]]
        del a[i:i + 2]
    if a[0] == '--strings':
        rx = re.compile(a[1] if len(a) > 1 else '')
        for n in names:
            for t, s, fs in strings(im.load(n)):
                if rx.search(s):
                    print('%s:0x%x %r  %s' % (n, t, s[:90], ', '.join((dm.demangle(x) or x)[:40] for x in fs[:4]) +
                                              (' +%d' % (len(fs) - 4) if len(fs) > 4 else '')))
    elif a[0] == '--ctors':
        ctors(names)
    elif '--from' in a:
        a.remove('--from')
        uses(a[0])
    else:
        users(a[0])


if __name__ == '__main__':
    import cap
    cap.limit('refs')
    main(sys.argv[1:])
