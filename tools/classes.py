#!/usr/bin/env python3
"""The classes of the game: bases, size, virtual functions, methods and members, read from its files.

  classes.py NAME            one class at a glance        --all      longer lists, with example functions
  classes.py NAME --at 0x1a0 who reads or writes the member at that offset
  classes.py NAME --fields   its data members as lines for a header, unknown ones as field_0x..
  classes.py --top [-n 40]   the classes by the number of functions that use them
  classes.py --tree [NAME]   who derives from whom
  classes.py --write         config/classes.csv: class, base, size, how sure (rows with `hand` stay as they are)
  classes.py --build         read everything again (done by itself, once for all working copies, when its inputs changed)

NAME: cEnemy, cListCtrl<cEFF_EFM>, or cListCtrl<T> for what all its instances have in common.

Where it comes from:
  bases      the type_info functions; without one the constructor (guess)
  size       operator new and the managers (exact, when nothing derives from the class); else from the last member
             used by its own methods up to the first one only a derived class uses
  members    tools/classflow.py: every load and store through a pointer whose class is known, in all distinct
             functions of the main program and the modules. Members of a base stand in the base.
  marks      `!` proven: a constructor, method or parameter type names it and nothing contradicts it, or it is read in one
             way by several functions; `?` a guess (one place only, only written, or places that disagree)
A signature shows the parameter types of the mangled name; the return type comes from the code: `int` is any
value in v0, `?` = the code does not say.
"""
import argparse
import collections
import csv
import os
import pickle
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import heavy  # noqa: E402

PK = os.path.join(ROOT, 'build', 'classes.pkl')              # used only without tools/store.py
CSV = os.path.join(ROOT, 'config', 'classes.csv')
ROUNDS = 4
BUILD_MB = 700                                                 # what build() needs with its workers
SIZES = {'tagVec': 16, 'float': 4, 'int': 4, 'unsigned int': 4, 'short': 2, 'unsigned short': 2, 'char': 1, 'signed char': 1,
         'unsigned char': 1, 'float[4]': 64}

TEMPLATES = {'cListCtrl': 0xC, 'cBlock': 0x1C, 'cRingBuffer': 0xC}         # where the pointer to the virtual table stands


# ---- reading the files ----
def hierarchy(im, dm):
    """class -> its direct bases from the type_info functions, class -> [(image, address)] of virtual tables."""
    bases, vt = {}, {}
    for nm in im.names():
        img = im.load(nm)
        for s in img.symbols:
            n = dm.parse(s.name) if s.kind != 'import' else None
            if not n:
                continue
            if n.kind == 'vtable':
                vt.setdefault(n.cls, []).append((nm, s.addr))
            elif n.kind == 'typeinfo_func' and n.cls not in bases and img.func(s.addr):
                seen, how = [], None                       # its own node comes first, then that of the direct base
                for _, _, t, _ in img.relocs(img.func(s.addr)):
                    if isinstance(t, str) and t.startswith('__rtti_'):
                        how = t[7:]
                    elif isinstance(t, str) and t[:4] in ('__ti', '__tf'):
                        m = dm.demangle('__tf' + t[4:]).replace(' type_info function', '')
                        if m != n.cls and m not in seen:
                            seen.append(m)
                if how in ('user', 'si', 'class'):
                    bases[n.cls] = seen if how == 'class' else seen[:1]
    return bases, vt


def choose(c, K, cf):
    """The class that a set of votes {class: number} speaks for, and whether all agree."""
    c = {k: v for k, v in c.items() if k not in cf.SCALAR and k != '?'}
    if not c:
        return None, False
    best = max(c, key=lambda k: (c[k], k))
    fam = {k: v for k, v in c.items() if best in K.chain(k) or k in K.chain(best)}
    if sum(fam.values()) < 0.7 * sum(c.values()):
        return None, False
    while True:                                            # a method of a derived class says more than one of the base
        kids = [k for k in fam if k != best and best in K.chain(k)]
        tops = {K.chain(k)[K.chain(k).index(best) - 1] for k in kids}
        if len(tops) != 1:
            break
        best = max(kids, key=lambda k: (-len(K.chain(k)), fam[k]))
    return best, len(fam) == len(c)


def lowest(cs, K):
    """Common base of some classes, or None."""
    cs = [c for c in cs if c != '?']
    r = cs[0] if cs else None
    for c in cs[1:]:
        r = K.common(r, c) if r else None
    return r


def table_functions(name, first, im):
    """The functions in a table of pointers."""
    if ':0x' in name:
        nm, a = name.split(':')
        img, a = im.load(nm), int(a, 16)
    else:
        img = im.load('main')
        if name not in img._sn:
            return []
        a = img._sn[name].addr
    out = []
    while True:
        r = img.reloc_at.get(a)
        t = r[1] if r and r[0] == 3 else img.word(a) if img.name == 'main' else None
        f = img.func(t) if isinstance(t, int) and t else None
        if not f:
            return out
        out.append(f.name if f.named else first.get(f.ref, f.ref))
        a += 4


def types_only(c, hows=None):
    o = collections.Counter()
    for (t, how), n in c.items():
        if hows is None or how in hows:
            o[t] += n
    return o


def parts(facts, K, dm):
    """Objects with a virtual table inside others: their constructor is inline, so the place where it stores the pointer tells it."""
    at = {}
    for c, v in facts['vptr'].items():
        for off, vt in v:
            m = dm.parse(vt)
            t = m.cls if m else None
            if t and t not in K.chain(c) and c not in K.chain(t) and K.vtable_at(t) is not None and off >= K.vtable_at(t):
                k = (c, off - K.vtable_at(t))
                if k not in at or at[k] in K.chain(t):
                    at[k] = t
    for (c, off), t in at.items():
        if off or not K.chain(t)[1:]:
            facts['embed'].setdefault((c, off, 0), collections.Counter())[t, 'ctor'] += 20


def solve(facts, K, void, cf, dm, im):
    """The classes of members, globals, parameters and return values, for the next round."""
    for c in facts['vptr'].values():
        for off, vt in c:
            m = dm.parse(vt)
            if m:
                K.vptr[m.cls] = min(off, K.vptr.get(m.cls, 1 << 20))
    for c in K.vptr:                                       # the instances of a template are only seen inside other objects
        if '<' in c:
            K.vptr[c] = TEMPLATES.get(c.split('<')[0], K.vptr[c])
    parts(facts, K, dm)
    K.members, K.globs, K.params = {}, {}, {}
    K.weak = set()
    vals, sure, reads = {}, {}, collections.Counter()
    for (c, off, st, kind, w, rw), fs in facts['access'].items():
        if rw == 'r' and kind == 'int':
            reads[K.owner(c, off), off] += sum(fs.values())
    for org, c in facts['use'].items():
        vals.setdefault(org, [collections.Counter(), collections.Counter()])[0].update(types_only(c))
    for org, c in facts['store'].items():
        vals.setdefault(org, [collections.Counter(), collections.Counter()])[1].update(c)
    for org, (use, st) in vals.items():
        t, ok = choose(use, K, cf)
        n, m = sum(use.values()), sum(st.values())
        if org[0] == 'm' and 100 * (n + m) < reads[org[1:]]:
            continue                                       # one odd use of a member that is read everywhere
        if not t:
            t, ok = lowest(st, K), len(st) == 1 and m > 1
            K.weak.add(org)
        if t:
            sure[org] = ok
            if org[0] == 'm':
                K.members[org[1], org[2]] = t
            elif org[0] == 'g':
                K.globs[org[1], org[2]] = ('ptr', t)
            elif org[0] == 'p':
                K.params[org[1], org[2]] = t
    for (g, off, st), c in facts['gis'].items():
        if off == 0:
            t = lowest(types_only(c, ('ctor',)), K) or choose(types_only(c), K, cf)[0]
            if t and (st == 0 or g not in K.globs):
                K.globs[g] = ('is', t)
    given = {}
    for (f, i), c in facts['passed'].items():
        for (t, off), n in c.items():
            if off == 0 and t not in cf.SCALAR:
                given.setdefault((f, i), collections.Counter())[t] += n
    for (g, i), c in facts['table'].items():
        for f in table_functions(g, K.first, im):
            given.setdefault((f, i), collections.Counter()).update({t: n for t, n in c.items() if t not in cf.SCALAR})
    for key, c in given.items():
        t, u = lowest(list(c), K), K.params.get(key)
        if t and not (u and t in K.chain(u)):
            K.params[key] = t
    for f, c in facts['ret'].items():
        t = lowest([x for x in c if x not in cf.SCALAR], K)
        u = choose(vals[('r', f)][0], K, cf)[0] if ('r', f) in vals else None
        if u and (not t or t in K.chain(u)):
            t = u
        if t and f not in void:
            K.rets[f] = t
    return sure


def key():
    """Everything that decides the index, by content: so all working copies find the same one."""
    import store
    return store.digest(heavy.tools('classes', 'classflow', 'image', 'demangle', 'abi', 'inventory', 'refs'), heavy.game_files(), store.container(),
                        sorted((r['class'], r['base'], r['size']) for r in table() if r['how'].startswith('hand')))


def signature(args):
    import abi
    import image as im
    out = {}
    for nm, a, name in args:
        img = im.load(nm)
        r, looked, reads = abi.settled(img, img.func(a))
        out[name] = r
    return out


def build():
    import abi
    import classflow as cf
    import demangle as dm
    import image as im
    import inventory
    bases, vt = hierarchy(im, dm)
    K = cf.Known()
    K.base = {c: b[0] for c, b in bases.items() if b}
    hand = {r['class']: r for r in table() if r['how'].startswith('hand')}
    for c, r in hand.items():
        if r['base']:
            bases[c] = r['base'].split()
            K.base[c] = bases[c][0]
    funcs, info = {}, {}
    for nm, rs in inventory.scan():
        for f, _, ref, kind in rs:
            K.first[f.ref] = ref
            if ref == f.ref and kind == 'game':
                funcs.setdefault(nm, []).append(f)
    methods, seen = {}, set()
    for nm in im.names():
        img = im.load(nm)
        for s in img.symbols:
            n = dm.parse(s.name)
            if not n or not n.cls or n.kind not in ('func', 'oper', 'ctor', 'dtor', 'static'):
                continue
            if n.kind == 'func' and s.name not in K.statics and abi.is_static(n):
                K.statics.add(s.name)
            if s.kind in ('global', 'weak') and s.name not in seen:
                seen.add(s.name)
                f = img.func(s.addr)
                methods.setdefault(n.cls, []).append((nm, s.addr, s.name, s.kind == 'weak', f.size if f else 0))
    for c, l in vt.items():
        nm, a = l[0]
        for i, t in enumerate(im.load(nm).vtable(a)):
            if isinstance(t, str):
                K.slots[c, i] = t
    void = {f.name if f.named else f.ref for nm, fs in funcs.items() for f in fs if abi.returns(im.load(nm), f) == 'void'}
    K.size = {c: int(r['size'], 0) for c, r in hand.items() if r['size']}
    for _ in range(ROUNDS):
        facts = cf.round_(funcs, K)
        sure = solve(facts, K, void, cf, dm, im)
        K.size = {c: v[0] for c, v in sizes(facts, K, hand).items()}
    todo = [(nm, a, name) for l in methods.values() for nm, a, name, _, size in l if size and '$' not in name[:3]]
    ret = {}
    for d in heavy.run(signature, [todo[i::60] for i in range(60)]):
        ret.update(d)
    owner = {K.first.get(f.ref, f.ref): dm.parse(f.name).cls for nm, fs in funcs.items() for f in fs
             if f.named and dm.parse(f.name) and dm.parse(f.name).cls}
    names = {f.ref: f.demangled.split('(')[0] for nm, fs in funcs.items() for f in fs if f.named}
    if os.environ.get('RAW'):
        pickle.dump((facts, K.__dict__), open(os.environ['RAW'], 'wb'))
    special = {}                                           # the class that a module implements: em10 -> cEm10
    for nm in im.names():
        own = [c for c in (dm.parse(s.name).cls for s in im.load(nm).symbols if s.name.startswith('_vt$') and s.kind != 'import')
               if K.chain(c)[1:2] == ['cEm']]
        if nm != 'main' and len(own) == 1:
            special[nm] = own[0]
    return assemble(facts, K, bases, methods, ret, owner, names, sure, hand, special, cf, dm)


def made(facts, K, dm, kids=()):
    """class -> the sizes given to operator new for it. A constructor is called or stands in the code; then the store of the virtual table
    tells the class. An object has the tables of its bases (same place, stored before) and of its members (in front of its own) too.
    kids: a class that others derive from is left out unless its constructor is called: several `new` can share the last part of their code."""
    out = {}
    for (site, size), v in facts['made'].items():
        found = []
        for off, name in v:
            c = name if off is None else getattr(dm.parse(name), 'cls', None)
            at = K.vtable_at(c) if c else None
            if c and (off is None or off == at) and size > (at or 0):
                found.append((at if at is not None else -1, len(K.chain(c)), c))
        if found:
            top = max(found)[:2]
            for c in {c for at, n, c in found if (at, n) == top and (not kids or not kids[c] or (None, c) in v)}:
                out.setdefault(c, {}).setdefault(size, site)
    return out


def sizes(facts, K, hand):
    """class -> (size, how, sure)."""
    kids = collections.defaultdict(list)
    for c, b in K.base.items():
        kids[b].append(c)
    out = {}
    low, seen = collections.Counter(), collections.defaultdict(collections.Counter)
    align = collections.defaultdict(lambda: 4)
    for c, off, w in facts['own']:
        if off >= 0:
            low[c] = max(low[c], off + w)
            seen[c][off] += 1
            align[c] = max(align[c], w)
    with_this = set(low)
    for c, off, st, kind, w, rw in facts['access']:        # a plain struct: what anybody uses
        if off >= 0 and not st and c not in with_this and c not in K.base:
            low[c] = max(low[c], off + w)
            align[c] = max(align[c], w)
    import demangle as dm
    news = made(facts, K, dm, kids)
    for c in set(facts['size']) | set(news):
        v, new = facts['size'].get(c, {}), news.get(c, {})
        mgr = {n for how, n in v if how == 'manager'}
        if new and len(new) == 1:
            out[c] = (min(new), 'operator new', '!')
        elif mgr and not kids[c]:
            out[c] = (max(mgr), 'its manager', '!')
    whole, part = {}, {}
    for (c, off), v in facts['clear'].items():             # memset over the whole object, by its size
        if len(v) == 1 and off == 0:
            whole[c] = next(iter(v))
        for (t, how), n in facts['embed'].get((c, off, 0), {}).items():
            if len(v) == 1 and off and t not in SIZES:
                part[t] = next(iter(v))
    for d, sure in (part, '?'), (whole, '!'):
        for c, n in d.items():
            if c not in out and n >= low[c] and not kids[c] and c not in SIZES:
                out[c] = (n, 'cleared as a whole', sure)
    for c, r in hand.items():
        if r['size']:
            out[c] = (int(r['size'], 0), r['how'], '!')
    aligned = set()                                        # trees whose proven sizes are all multiples of 16: a base has a vector
    for c in set(K.base.values()):
        exact = [int(r['size'], 0) for k, r in hand.items() if r['size'] and c in K.chain(k)]
        if len(exact) > 2 and not any(n % 16 for n in exact):
            aligned.add(c)
    caps = collections.defaultdict(list)                   # a base class is not larger than the smallest that derives from it
    for k in list(out):
        for b in K.chain(k)[1:]:
            caps[b].append(out[k][0])
    for c in K.vptr:                                       # a class without a base ends with the pointer to its virtual table
        at = K.vtable_at(c)
        if c not in K.base and c not in out and at is not None:
            z = max([4] + [w for (k, off, w) in facts['own'] if k == c and off < at] +
                    [16 for (k, off, st), v in facts['embed'].items() if k == c and off < at and off % 16 == 0 and
                     types_only(v, ('ctor', 'this', 'arg')).get('float[4]')])
            if c in aligned:
                z = 16
            if z > 4 and c not in aligned:                 # a copy of 8 or 16 bytes does not prove how it is aligned
                out[c] = (at + 4, 'at least', '?')
            else:
                out[c] = ((at + 4 + z - 1) // z * z, 'ends with its virtual table', '!')
    for c in sorted(set(low) | set(K.base) | set(K.base.values()), key=lambda c: -len(K.chain(c))):
        if c in out:
            continue
        b = K.base.get(c)
        up = [o for k in kids[c] for o in seen[k] if o >= low[c]]
        lo = max(low[c], out[b][0] if b in out else 0, low[b] if b else 0)
        z = align[c] = max([align[c]] + [align[b] for b in K.chain(c)] + [16 for b in K.chain(c) if b in aligned])
        lo = (lo + z - 1) // z * z
        up = [o // z * z for o in up + caps[c] if o // z * z >= lo]
        out[c] = ((min(up) if up else lo), 'below 0x%x, the first member of a derived class' % min(up) if up else 'at least', '?')
    return out


def assemble(facts, K, bases, methods, ret, owner, names, sure, hand, special, cf, dm):
    size = sizes(facts, K, hand)
    K.size = {c: v[0] for c, v in size.items()}
    own = K.owner

    embed = {}
    for (c, off, st), v in facts['embed'].items():
        if off < 0 or c in cf.SCALAR:
            continue
        o = own(c, off)
        e = embed.setdefault((o, off), [collections.Counter(), 0])
        for (t, how), n in v.items():
            if off == 0 and (t in K.chain(o) or o in K.chain(t)):
                continue
            e[0][t, how] += n
        e[1] = st or e[1]
    inner = {}                                             # class -> [(offset, end, type, stride, proven)]
    for (c, off), (v, st) in embed.items():
        named = types_only(v, ('ctor', 'dtor', 'this')) or types_only(v)
        t, ok = choose(named, K, cf)
        if not t and named:
            t, ok = named.most_common(1)[0][0], len(named) == 1
        if t and (off or t in size) and c not in K.chain(t) and t not in K.chain(c) and not (c in size and size[c][2] == '!' and off >= size[c][0]):
            z = SIZES.get(t) or (size[t][0] if t in size else 0)
            v_ = K.vtable_at(c)
            if v_ is not None and off < v_ < off + z:      # the pointer to the virtual table stands there
                continue
            how = 3 if types_only(v, ('ctor', 'dtor')) else 2 if types_only(v, ('this',)) else 1
            inner.setdefault(c, []).append((-how, -sum(named.values()), off, off + z, t, st, ok))
    for c, l in inner.items():                             # where two overlap, the better proven one stays
        keep = []
        for _, _, a, e, t, st, ok in sorted(l):
            if not any(a < y and x < e for x, y, *_ in keep):
                keep.append((a, e, t, st, ok))
        inner[c] = sorted(x for x in keep if x[0] or x[1] < size.get(c, (1 << 30,))[0])   # the same address: a real part is smaller
    loose = {t for l in inner.values() for a, _, t, _, _ in l if a % 16}      # those are not aligned to 16
    mem, users = {}, collections.defaultdict(set)

    def put(c, off, st, kind, w, rw, fs, depth=0):
        o = own(c, off)
        if o in size and size[o][2] == '!' and off >= size[o][0]:
            for nm in {f.split(':')[0] for f in fs} if o == 'cEm' else ():
                if special.get(nm):                        # a cast in the module of a derived class
                    put(special[nm], off, st, kind, w, rw, {f: n for f, n in fs.items() if f.split(':')[0] == nm}, 9)
            return
        users[o].update(fs)
        m = mem.setdefault(o, {}).setdefault(off, dict(kind=collections.Counter(), st=0, f=set(), w=collections.Counter(), rw=set()))
        for f in fs:
            m['kind'][kind, w, rw] += 1
        m['f'].update(fs)
        m['rw'].add(rw)
        m['st'] = st or m['st']
        if depth < 4:
            for a, e, t, s, ok in inner.get(o, ()):
                if a <= off < e and t not in cf.SCALAR and t not in SIZES and (a or t != o):
                    put(t, off - a, 0 if st and st == s else st, kind, w, rw, fs, depth + 1)
                    break
    for (c, off, st, kind, w, rw), fs in facts['access'].items():
        if off >= 0 and c[-1] != '*' and '[' not in c and not (st and st % w):
            put(c, off, st, kind, w, rw, fs)
    for c, fs in facts['calls'].items():
        users[c].update(fs)
    for f, c in owner.items():
        users[c].add(f)
    copies = {}                                            # functions that copy 16 bytes there, and nothing beside them
    for (c, off, st, kind, w, rw), fs in facts['access'].items():
        if (kind, w) in (('part', 8), ('64', 8)):
            copies.setdefault((own(c, off), rw), {}).setdefault(off, set()).update(fs)
    for (c, rw), at in copies.items():
        for off, fs in at.items():
            fs = (fs & at.get(off + 8, set())) - at.get(off - 8, set()) - at.get(off + 16, set())
            if fs and off in mem.get(c, {}):
                mem[c][off]['kind']['copy', 16, rw] = len(fs)
    points = collections.Counter()
    for org, v in facts['deref'].items():
        if org[0] == 'm':
            points[org[1:]] += sum(v.values())
    out = {}
    slotuse = facts['slot']
    for c in set(mem) | set(methods) | set(bases) | set(size) | set(K.base):
        if c in cf.SCALAR or c[-1] == '*' or '[' in c:
            continue
        ms = []
        for off, m in sorted(mem.get(c, {}).items()):
            ms.append([off, dict(m['kind']), m['st'], sorted(m['f']), None, None])
        at = {m[0]: m for m in ms}
        for (k, org) in ((x[1:], x) for x in sure if x[0] == 'm'):
            if own(k[0], k[1]) == c and (k in K.members):
                m = at.get(k[1])
                if m:
                    t = K.members[k]
                    m[4] = (t, sure[org]) if not m[4] or m[4][0] == t else (lowest([t, m[4][0]], K) or t, False)
        for m in ms:
            if not m[4] and points[c, m[0]] and any(k[0] == 'int' for k in m[1]):
                m[4] = ('void', points[c, m[0]] > 1)
        for a, e, t, s, ok in inner.get(c, ()):
            if a in at:
                at[a][5] = (t, s, ok)
            else:
                ms.append([a, {}, s, [], None, (t, s, ok)])
        ms.sort(key=lambda m: m[0])
        sl = []
        i = 0
        while (c, i) in K.slots:
            b = next((x for x in K.chain(c)[1:] if (x, i) in K.slots), None)
            sl.append((K.slots[c, i], 'new' if not b else 'same' if K.slots[b, i] == K.slots[c, i] else 'over',
                       sum(slotuse.get((c, i), {}).values())))
            i += 1
        fs = []
        for nm, a, name, weak, sz in methods.get(c, []):
            n = dm.parse(name)
            fs.append((nm, a, name, str(n), n.kind, weak, sz, ret.get(name), K.rets.get(name), name in K.statics, n.args or [], n.base, n.const))
        out[c] = dict(bases=bases.get(c, [K.base[c]] if c in K.base else []), rtti=c in bases, size=size.get(c), vptr=K.vtable_at(c), loose=c in loose,
                      members=ms, slots=sl, methods=fs, users=len(users[c]), kids=sorted(k for k, b in K.base.items() if b == c))
    d = dict(classes=out, names=names, base=K.base, globs=dict(K.globs))
    for _ in range(3):                                     # an embedded object can reach beyond the last access
        for k, c in out.items():
            ms = [(m[0] + width(m[1], d), m[1]) for m in flat(c, d)]
            old = c['size'] or (0, 'at least', '?')
            if ms and old[2] == '?' and 'below' not in old[1]:
                b = K.base.get(k)
                z = 16 if any(m[1] == 'tagVec' or (out.get(m[1]) or {}).get('align') == 16 for m in flat(c, d)) or \
                    b and (out[b].get('align') == 16 or 'cCoord' in K.chain(b)) else 8 if any(m[1] == 'long' for x in (c, out.get(b)) if x for m in flat(x, d)) else 4
                c['align'] = z
                if c['vptr'] is not None and (not b or c['vptr'] >= (out[b]['size'] or (0,))[0]):
                    ms.append((c['vptr'] + 4, ''))
                e = (max(ms)[0] + z - 1) // z * z
                if e > old[0]:
                    c['size'] = (e, 'at least', '?')
    return d


def data(fresh=False):
    import refs
    return heavy.kept('classes', key(), build, BUILD_MB, PK, fresh, refs.index)


# ---- showing ----
NAMES = {('float', 4): 'float', ('s8', 1): 's8', ('u8', 1): 'u8', ('s16', 2): 's16', ('u16', 2): 'u16', ('int', 4): 'int', ('u32', 4): 'u32'}


def member_type(m):
    """(type, array stride or 0, proven) of a member."""
    off, kinds, st, fs, ptr, emb = m
    if ptr and not (emb and '<' in emb[0]):
        return ptr[0] + '*', 0 if st < 4 else st, ptr[1] and len(fs) > 1
    if emb:
        return emb[0], emb[1], emb[2]
    r, w, z = collections.Counter(), collections.Counter(), collections.Counter()
    for (k, width, rw), n in kinds.items():
        (r if rw == 'r' else w)[k, width] += n
        z[width] += n if k != 'zero' and k in ('s8', 'u8', '8', 's16', 'u16', '16', 'int', 'u32', 'float') else 0
    most = max(z, key=lambda k: z[k]) if z else 0
    kr = {NAMES[k]: n for k, n in r.items() if k in NAMES and k[1] == most}
    wf = w['float', 4] if most == 4 else 0
    if kr or wf:
        kr['float'] = kr.get('float', 0) + wf
        t = max(kr, key=lambda k: kr[k])
        n = sum(z.values())
        return t, st, len(fs) > 1 and kr[t] + (w[{'s8': '8', 'u8': '8', 's16': '16', 'u16': '16'}.get(t, 'int'), most] if t != 'float' else 0) > 0.95 * n
    for k, t in ((('8', 1), 'u8'), (('16', 2), 'u16'), (('int', 4), 'int'), (('zero', 1), 'u8'), (('zero', 2), 'u16'), (('zero', 4), 'int')):
        if k in w:
            return t, st, False
    ks = r + w
    if ('vec', 16) in ks:
        return 'tagVec', st, len(fs) > 1
    if ('64', 8) in ks:
        return 'long', st, False
    if ('128', 16) in ks:
        return 'tagVec', st, False
    return 'part', st, False


def width(t, d):
    if t[-1] == '*':
        return 4
    c = d['classes'].get(t) if t not in SIZES else None
    return SIZES.get(t) or {'s8': 1, 'u8': 1, 's16': 2, 'u16': 2, 'u32': 4, 'long': 8, 'part': 1}.get(t) or \
        (c['size'][0] if c and c['size'] else 0) or 4


def flat(c, d):
    """Members without those that lie inside an embedded object: (offset, type, stride, proven, functions, reads, writes)."""
    out, end, at = [], 0, {m[0]: m for m in c['members']}

    def kind(off, *ks):
        return off in at and not at[off][4] and not at[off][5] and any(k[:2] in ks for k in at[off][1])
    for m in c['members']:
        t, st, ok = member_type(m)
        o = m[0]
        if o < end or t == 'part' and not kind(o, ('part', 8)):
            continue
        if t == 'tagVec' and (o % 16 or c.get('loose')):                       # its alignment is 16
            m = m[:5] + [None]
            t, st, ok = member_type(m)
            t = 'float' if t == 'tagVec' else t
        if o % 16 == 0 and not c.get('loose') and not m[4] and not m[5] and t in ('part', 'long', 'float', 'int', 'tagVec'):
            f3 = [kind(o + i, ('float', 4)) for i in (0, 4, 8, 12)]
            if not any(kind(o + i, ('int', 4), ('u8', 1), ('u16', 2), ('s16', 2), ('s8', 1)) for i in range(16)) and \
                    (kind(o, ('copy', 16)) or kind(o + 8, ('part', 8), ('64', 8)) and kind(o, ('part', 8), ('64', 8)) and f3[:3] == [True] * 3):
                t, st, ok = 'tagVec', st if st >= 16 else 0, True             # copied as a struct
            elif t == 'float' and f3 == [True, True, True, False] and \
                    not any(o + i in at and set(k[0] for k in at[o + i][1]) - {'zero'} for i in range(12, 16)):
                t, st, ok = 'tagVec', st if st >= 16 else 0, False
        if t in ('u16', 's16') and any(k[:2] in (('u8', 1), ('8', 1), ('s8', 1)) for k in (at[o + 1][1] if o + 1 in at else ())):
            t, ok = 'u8', False                            # two bytes that are sometimes read at once
        if t == 'long' and (c.get('size') or (0,))[0] % 8:
            t = 'int'
        if t == 'part' or o % (16 if t == 'float[4]' else min(width(t, d), 8 if t == 'long' else 4)):
            continue
        if t not in NAMES.values() or t[-1] == '*':
            end = m[0] + width(t, d)
        elif t in ('int', 'float', 'u32'):
            end = m[0] + 4
        r = sum(n for (k, w, rw), n in m[1].items() if rw == 'r')
        out.append((m[0], t, st, ok, m[3], r, sum(m[1].values()) - r))
    return out


def ret_type(f):
    nm, a, name, text, kind, weak, sz, ret, ptr = f[:9]
    if kind in ('ctor', 'dtor'):
        return ''
    if ptr and ret != 'void':
        return ptr + '* '
    return {'int': 'int ', 'float': 'float ', 'void': 'void '}.get(ret, '? ')


def chain(c, d):
    out = []
    while c and c not in out:
        out.append(c)
        c = d['base'].get(c)
    return out


def sz(c):
    return '0x%x%s' % (c['size'][0], c['size'][2]) if c.get('size') else '?'


def show(name, d, a):
    c = d['classes'][name]
    ch = chain(name, d)
    print('class %s%s   size %s%s   %d functions use it' % (
        ' : '.join(ch), ' (also %s)' % ', '.join(c['bases'][1:]) if len(c['bases']) > 1 else '', sz(c),
        ' (%s)' % c['size'][1] if c.get('size') else '', c['users']))
    for b in ch[1:]:
        print('  base %-10s size %s' % (b, sz(d['classes'][b])))
    if c['kids']:
        print('  derived (%d): %s' % (len(c['kids']), ' '.join(c['kids'][:99 if a.all else 14]) + (' ...' if len(c['kids']) > 14 and not a.all else '')))
    if c['slots']:
        print('virtual table%s:' % (' (pointer at 0x%x)' % c['vptr'] if c['vptr'] is not None else ''))
        for i, (n, how, use) in enumerate(c['slots']):
            if i:
                print('  [%d] %-5s %s%s' % (i, {'same': '', 'over': 'over', 'new': 'new'}[how], text(n),
                                            '   called %dx' % use if use else ''))
    if c['methods']:
        virt = {s[0] for s in c['slots']}
        print('methods:')
        for f in sorted(c['methods'], key=lambda f: (f[0] != 'main', f[0], f[1])):
            if f[4] == 'static':
                print('  static member %s at %s:0x%x' % (f[11], f[0], f[1]))
                continue
            print('  %-14s %s%s%s%s' % ('%s:0x%x' % f[:2], 'static ' if f[9] else 'virtual ' if f[2] in virt else '', ret_type(f),
                                          f[3][len(name) + 2:], '   inline' if f[5] else ''))
    ms = flat(c, d)
    if ms:
        print('members%s:' % (' of its own' if len(ch) > 1 else ''))
    lim = len(ms) if a.all else 70
    for off, t, st, ok, fs, r, w in ms[:lim]:
        print('  0x%-4x %-22s %s %4d functions, %d reads %d writes%s' % (
            off, t + (' [stride 0x%x]' % st if st else ''), '!' if ok else '?', len(fs), r, w,
            '   ' + ' '.join(d['names'].get(f, f) for f in fs[:4]) if a.all else ''))
    if len(ms) > lim:
        print('  ... %d more (--all)' % (len(ms) - lim))


def text(n):
    import demangle as dm
    return dm.demangle(n) or n


def show_at(name, off, d):
    for b in chain(name, d):
        for m in d['classes'][b]['members']:
            if m[0] <= off < m[0] + 16 and (m[0] == off or m[0] < off < m[0] + width(member_type(m)[0], d)):
                t, st, ok = member_type(m)
                print('%s +0x%x %s%s' % (b, m[0], t, ' !' if ok else ' ?'))
                for (k, w, rw), n in sorted(m[1].items(), key=lambda x: -x[1]):
                    print('  %4d %s as %s (%d bytes)' % (n, {'r': 'reads', 'w': 'writes'}[rw], k, w))
                for f in m[3]:
                    print('  %-16s %s' % (f, d['names'].get(f, '')))


def cpp(t):
    for x, y in (('unsigned int', 'u32'), ('unsigned short', 'u16'), ('unsigned char', 'u8'), ('signed char', 's8'), ('float[4]', 'Mtx')):
        t = t.replace(x, y)
    return t


def fields(name, d, names=None, types=None, nested=False):
    """The data members as lines for a header, without the members of the base: [text], [(offset, field name, type)].
    names: {offset: a better name than field_0x..}, types: {offset: (type, bytes)} where they are known better.
    nested: for tools/headers.py: the list is (offset, field name, type, count or 0, note), types inside other classes with their names."""
    c = d['classes'][name]
    base = chain(name, d)[1:2]
    pos = d['classes'][base[0]]['size'][0] if base and d['classes'][base[0]].get('size') else 0
    end = c['size'][0] if c.get('size') else 1 << 30
    out, used = [], []
    for b in c['bases'][1:]:                               # further bases follow the first one
        pos += (d['classes'][b]['size'] or (0,))[0]
    ms = [m for m in flat(c, d) if pos <= m[0] < end and not any(o <= m[0] < o + n for o, (_, n) in (types or {}).items())]
    ms = sorted(ms + [(o, t, 0, True, [], 0, 0) for o, (t, _) in (types or {}).items()], key=lambda m: m[0])
    own_table = c['vptr'] is not None and c['vptr'] >= pos  # the compiler puts the pointer behind the data members
    if own_table:
        ms = [m for m in ms if m[0] < c['vptr']]
        tail, end = end, c['vptr']

    def line(t, n, off, count='', note=''):
        pad = n.endswith(' pad')
        n = (names or {}).get(off, n) if not pad else n[:-4]
        out.append('    %-32s /* 0x%02X%s */' % ('%s %s%s;' % (t, n, count), off, note))
        used.append((off, n, t) if not nested else (off, n + (' pad' if pad else ''), t, int(re.match(r'\[(\w+)\]', count)[1], 0) if count else 0, note))
    for i, (off, t, st, ok, fs, r, w) in enumerate(ms):
        if off < pos:
            continue
        if off > pos:
            line('u8', 'field_0x%02x pad' % pos, pos, '[0x%x]' % (off - pos))
        wd = types[off][1] if types and off in types else width(t, d)
        nxt = next((m[0] for m in ms[i + 1:] if m[0] >= off + wd), min(end, off + wd))
        n = (nxt - off) // st if st >= wd else 1
        nm, note = 'field_0x%02x' % off, '' if ok else ' ?'
        if st > wd and n > 1 and nested:
            line('u8', nm, off, '[0x%x]' % (n * st), ' ?: %d of 0x%x bytes, %s first in each' % (n, st, cpp(t)))
            pos = off + n * st
            continue
        if st > wd and n > 1:
            line('u8', nm, off, '[%d][0x%x]' % (n, st), ' ?: %s first in each' % cpp(t))
            pos = off + n * st
            continue
        if '::' in t and not nested:                                      # a type inside another class: see its header
            t, count = ('void*', '') if t[-1] == '*' else ('u8', '[0x%x]' % wd)
            line(t, nm, off, count, note)
            pos = off + wd
            continue
        t = 's32' if t == 'int' else 'Vec' if t == 'tagVec' else cpp(t)
        line(t, nm, off, '[%d]' % n if n > 1 else '', note)
        pos = off + max(n, 1) * wd
    if end < 1 << 30 and pos < end and (not own_table or ms) and not (end - pos < 16 and any(x[2] == 'Vec' for x in used) and end % 16 == 0):
        line('u8', 'field_0x%02x pad' % pos, pos, '[0x%x]' % (end - pos))
    if own_table:
        out.append('    /* 0x%02X: virtual table */' % end)
        end = tail
    size = 'unknown' if end == 1 << 30 else '0x%X%s' % (end, '' if c['size'][2] == '!' else ' or more')
    return out, used, size


def merge_template(name, d):
    """cManager<T>: the instances laid over each other."""
    t = name.split('<')[0]
    inst = [k for k in d['classes'] if k.startswith(t + '<')]
    if not inst:
        return None
    big = max(inst, key=lambda k: d['classes'][k]['users'])
    out = dict(d['classes'][big], kids=sorted(inst), users=sum(d['classes'][k]['users'] for k in inst))
    fs, ms = {}, {}
    for k in inst:
        arg = k[len(t) + 1:-1].strip()

        def gen(x):
            return re.sub(r'\b%s\b' % re.escape(arg), 'T', x) if isinstance(x, str) else x
        for f in d['classes'][k]['methods']:
            g = (f[0], f[1], f[2], name + '::' + gen(f[3][len(k) + 2:])) + f[4:8] + (gen(f[8]),) + (f[9], [gen(x) for x in f[10]], gen(f[11]), f[12])
            o = fs.get(g[3])
            if not o or (o[7] in (None, 'maybe') and g[7] not in (None, 'maybe')) or (g[8] and not o[8]):
                fs[g[3]] = g
        for m in d['classes'][k]['members']:
            m = [m[0], dict(m[1]), m[2], list(m[3]), (gen(m[4][0]), m[4][1]) if m[4] else None, m[5]]
            o = ms.get(m[0])
            if o:
                for q, n in m[1].items():
                    o[1][q] = o[1].get(q, 0) + n
                o[3] += m[3]
                o[4] = o[4] if o[4] and (not m[4] or o[4][0] == 'T') else m[4]
            else:
                ms[m[0]] = m
    out['methods'], out['members'] = list(fs.values()), [ms[k] for k in sorted(ms)]
    out['bases'] = []
    d['classes'][name] = out
    return out


def brief(name, d=None):
    """A few lines for tools/card.py."""
    d = d or data()
    c = d['classes'].get(name)
    if not c:
        return []
    out = ['%s  size %s' % (' : '.join('%s' % x for x in chain(name, d)), sz(c)) +
           '   bases end at ' + ', '.join('%s %s' % (b, sz(d['classes'][b])) for b in chain(name, d)[1:]) * bool(chain(name, d)[1:])]
    ms = flat(c, d)
    ms = sorted(sorted(ms, key=lambda m: -len(m[4]))[:24])
    if ms:
        out.append('most used members: ' + ', '.join('0x%x %s%s%s' % (m[0], m[1], '[]' if m[2] else '', '' if m[3] else '?') for m in ms))
    return out


def table():
    if not os.path.exists(CSV):
        return []
    with open(CSV, newline='') as f:
        return list(csv.DictReader(f))


def write(d):
    old = {r['class']: r for r in table() if r['how'].startswith('hand')}
    n = 0
    with open(CSV, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['class', 'base', 'size', 'sure', 'users', 'how'])
        for k in sorted(d['classes'], key=lambda k: (k.lower(), k)):
            c = d['classes'][k]
            if not c['users'] and k not in old or k.startswith('_STL'):
                continue
            if not c['methods'] and not c['bases'] and not (c.get('size') and c['size'][2] == '!') and k not in old:
                continue
            s = c.get('size')
            w.writerow([k, ' '.join(c['bases']), '0x%x' % s[0] if s else '', 'yes' if s and s[2] == '!' else 'no', c['users'],
                        old[k]['how'] if k in old else s[1] if s else ''])
            n += 1
    print('%s: %d classes' % (os.path.relpath(CSV, ROOT), n))


def tree(d, only):
    kids = collections.defaultdict(list)
    for c, b in d['base'].items():
        kids[b].append(c)

    def go(c, n):
        print('%s%s  %s' % ('  ' * n, c, sz(d['classes'].get(c, {}))))
        leaf = [k for k in sorted(kids[c]) if not kids[k]]
        if leaf:
            print('  ' * (n + 1) + ' '.join(leaf))
        for k in sorted(kids[c]):
            if kids[k]:
                go(k, n + 1)
    for c in [only] if only else sorted(k for k in kids if k not in d['base']):
        go(c, 0)


def main(argv):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('name', nargs='?')
    for o in ('--all', '--fields', '--top', '--tree', '--write', '--build'):
        p.add_argument(o, action='store_true')
    p.add_argument('--at')
    p.add_argument('-n', type=int, default=40)
    a = p.parse_args(argv)
    d = data(a.build)
    if a.top or not (a.name or a.tree or a.write or a.build):
        cs = sorted(d['classes'], key=lambda k: -d['classes'][k]['users'])
        print('%-24s %6s  %-8s %7s %7s  %s' % ('class', 'users', 'size', 'methods', 'members', 'bases'))
        for k in cs[:a.n]:
            c = d['classes'][k]
            print('%-24s %6d  %-8s %7d %7d  %s' % (k, c['users'], sz(c), len(c['methods']), len(flat(c, d)), ' : '.join(chain(k, d)[1:])))
    if a.tree:
        tree(d, a.name)
    elif a.write:
        write(d)
    elif a.name:
        k = a.name
        if k.endswith('<T>'):
            merge_template(k, d)
        if k not in d['classes']:
            near = [x for x in d['classes'] if k.lower() in x.lower()]
            print('no class %s%s' % (k, '; near: ' + ' '.join(sorted(near)[:20]) if near else ''))
            return 1
        if a.fields:
            lines, _, size = fields(k, d)
            print('\n'.join(lines + ['    /* size ' + size + ' */']))
            return 0
        show_at(k, int(a.at, 0), d) if a.at else show(k, d, a)
    return 0


if __name__ == '__main__':
    import cap
    cap.limit('classes')
    sys.exit(main(sys.argv[1:]))
