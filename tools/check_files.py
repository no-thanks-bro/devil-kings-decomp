#!/usr/bin/env python3
"""Compare the rebuilt files (build/out/) with the game's: config/checksums.sha1, all 81 of them.

    tools/dk.sh python3 tools/check_files.py

A file must have the game's hash; a missing one is an error. For a wrong file the first different places are
shown with their unit and symbol.
The modules in config/not_rebuilt.txt are compared part by part instead: header (but for the size of the file, which
follows from the relocations), image, names and symbols must be equal, byte by byte, and so must the set of the
relocations. Exactly one relocation, an imported or an own one, stands in another place of the order. Anything else is
an error, and they are never counted as identical.
Last line: "files: 78 of 81 identical, 3 with one relocation entry in another place (modules/r00a.rel ...)".
Exit 0 only when nothing is wrong.
"""
import bisect
import hashlib
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'build', 'out')
sys.path.insert(0, os.path.join(ROOT, 'tools'))


def show(name):
    """Where a wrong file differs."""
    with open(os.path.join(OUT, name), 'rb') as f:
        new = f.read()
    with open(os.path.join(ROOT, 'disc', name), 'rb') as f:
        old = f.read()
    if len(new) != len(old):
        print('  %s: %d bytes, the original has %d' % (name, len(new), len(old)))
    diff = [i for i in range(0, min(len(new), len(old)), 4) if new[i:i + 4] != old[i:i + 4]]
    print('  %s: %d different words' % (name, len(diff)))
    if name != 'SLUS_212.97':
        show_module(os.path.basename(name)[:-4], diff, new, old)
        return
    import image
    import split
    m = image.load('main')
    starts = sorted((r[0], u, s) for u, d in split.units() for s, r in d.items())
    last = shown = None
    for i in diff:
        a = i + m.bias
        s = m.section(a)
        k = bisect.bisect_right(starts, (a, '~')) - 1
        unit = starts[k][1] if s and s != '.sndata' and k >= 0 else '-'
        key = (unit, s, m.label(a).split('+')[0])
        if key != last:
            last, shown = key, (shown or 0) + 1
            if shown > 12:
                print('    ...')
                break
            print('    0x%08X  %s %s  %s  is %s, should be %s' % (
                a, unit, s or 'file 0x%x' % i, m.label(a), new[i:i + 4][::-1].hex(), old[i:i + 4][::-1].hex()))


def show_module(name, diff, new, old):
    """The first different functions and variables of a module; without any: the tables behind the image."""
    import image
    import modbuild
    m, end = image.load(name), modbuild.image_end(name)
    starts = sorted((r[0], u, s) for u, d in modbuild.units(name) for s, r in d.items())
    seen = []
    for i in diff:
        k = bisect.bisect_right(starts, (i, '~')) - 1
        w = 'the header' if i < 0x80 else '%s %s  %s' % (*starts[k][1:], m.label(i).split('+')[0]) if i < end else \
            'behind the image: %s' % next((t for t, a in (
                ('own relocations', m.header['local_relocs']), ('symbols', m.header['symbols'][0]),
                ('imported relocations', m.header['relocs'][0])) if i >= a), 'names')
        if w not in seen:
            seen.append(w)
            if len(seen) > 12:
                print('    ...')
                break
            print('    0x%05X  %s  is %s, should be %s' % (i, w, new[i:i + 4][::-1].hex(), old[i:i + 4][::-1].hex()))
    if seen and all(w.startswith('behind') or w == 'the header' for w in seen):
        print('    (the image is right: a relocation or a symbol differs)')


def own_relocations(d, at):
    """The entries [(address, type)] from `at` to the end of the file, which must be written as mkrel.py does it."""
    import image
    import mkrel
    try:
        rel, end = image.decode_local(d, at)
    except (IndexError, struct.error):
        return None
    kind = {v: k for k, v in mkrel.STEP_TYPE.items()}
    return rel if end == len(d) and mkrel.steps([(a, kind[t], 0) for a, t in rel]) == d[at:] else None


def moved(new, old):
    """The one entry that stands in another place: (entry, its index in new, its index in old), or None."""
    if len(new) != len(old) or new == old:
        return None
    diff = [i for i, (x, y) in enumerate(zip(new, old)) if x != y]
    a, b = diff[0], diff[-1]
    if new[a] == old[b] and new[a + 1:b + 1] == old[a:b]:
        return new[a], a, b
    if new[b] == old[a] and new[a:b] == old[a + 1:b + 1]:
        return new[b], b, a
    return None


def one_moved(new, old):
    """Compare two modules part by part. -> (what is wrong or None, the entry that stands in another place)"""
    def imported(d):
        return [struct.unpack_from('<3I', d, a) for a in range(w[1], w[3], 12)]
    if len(new) < 0x80 or new[:4] != old[:4]:
        return 'the header differs', None
    w = struct.unpack_from('<15I', old)
    end, = struct.unpack_from('<I', old, w[3])              # behind the last variable: the names of the symbols
    size = slice(44, 48)                                    # the size of the file
    for name, a, b in (('header', 0, 0x80), ('image', 0x80, end), ('names', end, w[1]),
                       ('symbols', w[3], w[13])):
        x, y = bytearray(new[a:b]), bytearray(old[a:b])
        if not a:
            if struct.unpack('<I', x[size])[0] != len(new):
                return 'the size in the header is not the size of the file', None
            x[size] = y[size]
        if x != y:
            i = next((i for i, (p, q) in enumerate(zip(x, y)) if p != q), min(len(x), len(y)))
            return 'the %s differ%s, first at 0x%x' % (name, '' if name[-1] == 's' else 's', a + i), None
    n, o = own_relocations(new, w[13]), own_relocations(old, w[13])
    if n is None or o is None:
        return 'its own relocations cannot be read', None
    found = []
    for what, x, y in (('imported', imported(new), imported(old)), ('own', n, o)):
        if sorted(x) != sorted(y):
            return 'the %s relocations are not the same ones: %s' % (what, ' '.join('0x%x' % r[0] for r in sorted(set(x) ^ set(y))[:8])), None
        if x != y:
            found.append((what, moved(x, y)))
    if len(found) != 1 or not found[0][1]:
        return 'more than one relocation stands in another place', None
    return None, (found[0][0], *found[0][1])


def main():
    if len(sys.argv) > 1:
        print(__doc__)
        return 0
    with open(os.path.join(ROOT, 'config', 'checksums.sha1')) as f:
        want = [line.split() for line in f if line.strip()]
    with open(os.path.join(ROOT, 'config', 'not_rebuilt.txt')) as f:
        todo = [x.strip() for x in f if x.strip() and not x.startswith('#')]
    good, wrong, apart = 0, 0, []
    for sha, name in want:
        p = os.path.join(OUT, name)
        if not os.path.exists(p):
            wrong += 1
            print('MISSING ' + name)
            continue
        with open(p, 'rb') as f:
            new = f.read()
        same = hashlib.sha1(new).hexdigest() == sha
        if same and name in todo:
            wrong += 1
            print('config/not_rebuilt.txt: %s is identical now, take it out' % name)
        elif same:
            good += 1
        elif name in todo and name.startswith('modules/'):
            with open(os.path.join(ROOT, 'disc', name), 'rb') as f:
                old = f.read()
            why, m = one_moved(new, old) if hashlib.sha1(old).hexdigest() == sha else ('disc/%s is not the file of the game' % name, None)
            if why:
                wrong += 1
                print('WRONG %s: %s' % (name, why))
                show(name)
            else:
                apart.append(name)
                print('%s: the %s relocation at 0x%x is entry %d, in the game entry %d; all else is equal' % (name, m[0], m[1][0], m[2], m[3]))
        else:
            wrong += 1
            print('WRONG ' + name)
            show(name)
    for t in todo:
        if t not in [name for _, name in want]:
            wrong += 1
            print('config/not_rebuilt.txt: "%s" is not a file of config/checksums.sha1' % t)
    if good + wrong + len(apart) < len(want):
        wrong += 1
    print('files: %d of %d identical%s%s' % (
        good, len(want), ', %d WRONG' % wrong if wrong else '',
        ', %d with one relocation entry in another place (%s)' % (len(apart), ' '.join(apart)) if apart else ''))
    return 1 if wrong else 0


if __name__ == '__main__':
    sys.exit(main())
