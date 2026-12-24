#!/usr/bin/env python3
"""How much of the game is matching C. Prints two lines:

    progress: 22.338% of game code in matching C (494,816 / 2,215,120 bytes; 1489 / 4974 functions)
    apart: 4 / 12 functions that are as a whole assembly (312 / 1,308 bytes), not in the number above

The second one: the functions of config/vector_functions.csv and of the list WHOLE in tools/check_rules.py. They stand
in the source as one asm block (tools/check_rules.py checks both lists), so they are not C and count in neither side of the first line.

    tools/dk.sh python3 tools/progress.py [--done | --units]
      --done    the finished functions instead, one image:addr per line (copies too)
      --units   a table per unit instead

Counted: the rows of config/functions.csv (image,addr,size,name,unit,kind,dup_of) with kind `game`
and no dup_of, each once (the first image that has the function). It is done when a unit of the build
compiles it from C for that image and tools/try.py's comparison says MATCH.

What is C comes from build/manifest.json, written by configure.py:
    {"units": [{"src": "src/modules/cPl00.cpp",            only units that are linked into the build
                "images": ["cPl00", "cEPl00"],       every image this source is built for
                "functions": {"init_10": "cPl00:0x1f2b8"}}]}   optional: functions that no table
                                                  names under the name used in the source
Every function of such a unit's object counts, except those still included as assembly (tools/try.py
leaves them out), and except copies of inline functions whose place in
main is in another unit. Assembly sources never count.

And the other way round: every function that the game has in such a unit must be compared or be an INCLUDE_ASM. The
game's table does not name static functions, so each needs a line in config/symbols.csv; without it nothing would
compare the function, and in a source that is not complete not even the hash of the whole file would show a wrong
literal in it (tools/deadstrip.py takes its addresses from the game). The message is the line to add.

A result is kept (build/progress_cache.json and the store of tools/store.py) under a hash of all that it depends on, see inputs(). A comparison
that reads any other file of the repo says so and is not kept.

Exit 1 when a function that is C does not match or is not compared (named on stderr) or a table is missing.
"""
import collections
import concurrent.futures as cf
import csv
import functools
import hashlib
import importlib
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import store  # noqa: E402

WORKERS = min(8, os.cpu_count() or 1)
VECTOR = os.path.join(ROOT, "config", "vector_functions.csv")
FUNCTIONS = os.path.join(ROOT, "config", "functions.csv")
MANIFEST = os.path.join(ROOT, "build", "manifest.json")
MEMO = os.path.join(ROOT, "build", "progress_cache.json")


def ref(image, addr):
    return "%s:0x%x" % (image, int(addr, 16) if isinstance(addr, str) else addr)


def unit_range(src, _memo={}):
    """Where the code of a unit of main starts and ends."""
    if not _memo:
        import split
        _memo.update({u: d[".text"] for u, d in split.units()})
    return _memo.get(os.path.splitext(src)[0].split("/", 1)[-1], (0, 1 << 32))


def inline_range(src, image):
    """Where the inline functions of a unit start and end, behind the libraries: those that the build takes from this source."""
    import modbuild
    import split
    unit = os.path.splitext(src)[0].split("/")[-1]
    return split.tail(unit) if image == "main" else modbuild.tail(image, unit)


KNOWN = tuple(os.path.join(ROOT, *x.split("/")) for x in (     # what a comparison may read: inputs() covers it
    "config/functions.csv", "config/symbols.csv", "config/module_sections.csv", "config/module_units.csv", "config/units.csv",
    "config/sections.csv", "config/compiler.json", "tools/", "disc/", "build/image_cache/"))
OTHER = set()               # other files of the repo that were read


def watch(event, args):
    if event == "open" and WATCHING and isinstance(args[0], str):
        p = os.path.abspath(args[0])
        if p.startswith(ROOT + os.sep) and not p.startswith(KNOWN + (sys.modules["cc"].CACHE,)) and p not in SOURCES:
            OTHER.add(os.path.relpath(p, ROOT))


SOURCES = set()             # read only for whether they are complete
WATCHING = []               # not empty during a comparison


def inputs(src, image):
    """Hash of all that decides a comparison, but for the object: the scripts, the programs, the game's file and
    what config/ says about this source and this image."""
    import cc
    import deadstrip
    import image as im
    unit = os.path.splitext(src)[0].split("/")[-1]
    return store.digest(store.scripts("progress", "try"), store.container(), image, src, deadstrip.partial(src),
                        file_hash(im.MAIN if image == "main" else os.path.join(im.MODDIR, image + ".rel")),
                        [store.rows(t, image) for t in ("functions.csv", "symbols.csv", "module_sections.csv")],
                        store.rows("module_units.csv", unit, "unit"), (unit_range(src), inline_range(src, image)) if image == "main" else "",
                        json.dumps(cc.config().get("units", {}).get(src, {}), sort_keys=True))


@functools.lru_cache(None)
def file_hash(path):
    return hashlib.sha256(store.read(path)).hexdigest()


def compiled(job):
    """(source, image) -> (key, path of the object, '') or (None, None, why not)"""
    import cc
    try:
        c = cc.compile(os.path.join(ROOT, job[0]), image=job[1])
        return c.key, c.obj, ""
    except cc.CompileError as e:
        return None, None, "does not compile: %s" % str(e).split("\n")[0]


@functools.lru_cache(1)
def loaded(path):
    return importlib.import_module("try").Object(path)


def unit_result(job):
    """One source for one image -> [[ref, matches, text]], [texts of the functions not compared]; from the store or compared now."""
    k, job = job
    kept = []

    def make():
        out, lost, other = comparison(job)
        if other:
            print("progress.py: not kept, it depends on %s too" % other[0], file=sys.stderr)
            kept.append((out, lost))
            return None
        return json.dumps([out, lost]).encode()
    data = store.result("compare", k, make)
    return (*json.loads(data), True) if data else (*kept[0], False)


def comparison(job):
    """-> [[ref, matches, text]], [texts of the functions not compared], [what it depends on that is not in the key]"""
    src, image, names, key, obj = job
    if watch not in HOOKS:
        HOOKS.append(watch)
        sys.addaudithook(watch)
    T = importlib.import_module("try")
    import cc
    path = os.path.join(ROOT, src)
    SOURCES.add(path)
    specs = ["%s@%s" % (n, r) for n, r in names.items() if r.split(":")[0] == image]
    ready = cc.Result(obj, key, True, "", [], "", None), loaded(obj)
    WATCHING.append(1)
    try:
        _, res, _, errs = T.evaluate(path, specs, image, every=True, ready=ready)
    finally:
        WATCHING.pop()
    if not ready[1].clean():
        OTHER.add("the source in another form")
    known = {r.name for r in res}
    lost = ["%s: no function of %s is known for it" % (n, image) for n in ready[1].funcs if n not in known]
    # a copy of an inline function that belongs to another unit is not in the build: tools/deadstrip.py
    # removes it, and checks that the unit has all its functions and no other
    weak, (lo, hi) = {s[0] for s in ready[1].syms if s[4] == 2}, inline_range(src, image)
    if image == "main":
        a, e = unit_range(src)
        if e < 1 << 32:
            lost = not_compared(ready[1], T.original(image), [r for r in res if a <= r.addr < e], a, e) or lost
            res = [r for r in res if a <= r.addr < e or lo <= r.addr < hi]
    else:
        res = [r for r in res if r.name not in weak or lo <= r.addr < hi]
    out = [[ref(image, r.addr), r.match, "" if r.match else T.head(r)] for r in res]
    out += [[src, False, e] for e in errs]
    return out, lost, sorted(OTHER)


HOOKS = []


def not_compared(obj, org, res, a, e):
    """What to do about each function that the game has from a to e and that is neither in res nor an INCLUDE_ASM.
    The object has its functions in the game's order, so the neighbours tell which static function it is."""
    at = {r.name: r.addr for r in res}
    at.update({n: org.resolve(n) for n in obj.marks})
    have = {x: n for n, x in at.items()}
    static = {s[0] for s in obj.syms if s[4] == 0}
    place = {n: f[:2] for n, f in {**obj.funcs, **obj.marks}.items()}
    ours = [n for n in sorted(place, key=place.get) if n in at or n in static]
    every, out, group = [n for n in ours if n not in at], [], []
    for f in [f for f in org.img.funcs if a <= f.addr < e] + [None]:
        if f and f.addr not in have:
            group.append(f)
            continue
        cut = len(ours) if not f else ours.index(have[f.addr]) if have[f.addr] in ours else 0
        names = [n for n in ours[:cut] if n not in at]
        for k, g in enumerate(group):
            what = "the game's function main:0x%x (%d bytes) is " % (g.addr, g.size)
            if len(names) == len(group):
                out.append(what + "%s of the source; add this line to config/symbols.csv:  main,0x%x,%s" % (names[k], g.addr, names[k]))
            else:
                out.append(what + "one of these static functions of the source: %s; add the line  main,0x%x,<its name>  to config/symbols.csv" % (
                    " ".join(names or every) or "(it has none)", g.addr))
        ours, group = ours[cut + 1:], []
    return out


def collect(manifest, count_asm=False, memo_path=MEMO):
    """-> ({ref: unit source} of the matching C functions, [texts of misses], [texts of the functions not compared])."""
    import cc
    try:
        with open(memo_path) as f:
            memo = json.load(f)
    except (OSError, ValueError):
        memo = {}
    jobs = [(u["src"], im, u.get("functions", {})) for u in manifest["units"] for im in u["images"]
            if count_asm or not u["src"].endswith((".s", ".S"))]
    same = {}               # the images for which a source is compiled in the same way
    for s, im, _ in jobs:
        try:
            same[s, im] = s, json.dumps(cc.settings(os.path.join(ROOT, s), image=im)[::2])
        except cc.CompileError:
            same[s, im] = s, im
    first = {k: j for j, k in reversed(same.items())}
    with cf.ThreadPoolExecutor(WORKERS) as ex:
        objs = dict(zip(first, ex.map(compiled, first.values())))
    got, todo, new = {}, [], {}
    for s, im, names in jobs:
        key, obj, why = objs[same[s, im]]
        if not key:
            got[s, im] = [[s, False, why]], []
            continue
        k = store.digest(key, inputs(s, im), json.dumps(names, sort_keys=True))
        if k in memo:
            got[s, im] = new[k] = memo[k]
        else:
            todo.append((k, (s, im, names, key, obj)))
    if len(todo) < 4:
        res = [unit_result(j) for j in todo]
    else:
        with cf.ProcessPoolExecutor(WORKERS) as ex:
            res = list(ex.map(unit_result, todo, chunksize=2))
    for (k, j), (out, un, keep) in zip(todo, res):
        got[j[:2]] = out, un
        if keep:
            new[k] = out, un
    done, bad, lost = {}, [], []
    for s, im, _ in jobs:
        for r, ok, text in got[s, im][0]:
            if ok:
                done[r] = s
            else:
                bad.append(text)
        lost += ["%s: %s" % (s, n) for n in got[s, im][1]]
    if set(new) != set(memo):
        cc.put(memo_path, json.dumps(new).encode())
    return done, bad, lost


def count(rows, done):
    """-> [done bytes, all bytes, done functions, all functions], {unit: the same four}."""
    tot, units = [0, 0, 0, 0], collections.defaultdict(lambda: [0, 0, 0, 0])
    for r in rows:
        if r["kind"] != "game" or r.get("dup_of"):
            continue
        n = int(r["size"], 0)
        for t in (tot, units[r.get("unit") or r["image"]]):
            t[1] += n
            t[3] += 1
            if ref(r["image"], r["addr"]) in done:
                t[0] += n
                t[2] += 1
    return tot, units


def line(t):
    return "progress: %.3f%% of game code in matching C (%s / %s bytes; %d / %d functions)" % (
        100.0 * t[0] / t[1] if t[1] else 0.0, format(t[0], ","), format(t[1], ","), t[2], t[3])


def split_vector(rows):
    """-> (the rows of C functions, the rows of the functions that are as a whole assembly)."""
    import check_rules
    v = set()
    if os.path.exists(VECTOR):
        with open(VECTOR, newline="", encoding="utf-8") as f:
            v = {ref(r["image"], r["addr"]) for r in csv.DictReader(f)}
    both = [], []
    for r in rows:
        both[ref(r["image"], r["addr"]) in v or check_rules.is_whole(r)].append(r)
    return both


def apart(t):
    return "apart: %d / %d functions that are as a whole assembly (%s / %s bytes), not in the number above" % (
        t[2], t[3], format(t[0], ","), format(t[1], ","))


def main():
    if len(sys.argv) > 1 and sys.argv[1] not in ("--done", "--units"):
        print(__doc__)
        return 0 if sys.argv[1] in ("-h", "--help") else 2
    for p in (FUNCTIONS, MANIFEST):
        if not os.path.exists(p):
            print("progress.py: %s is missing" % os.path.relpath(p, ROOT), file=sys.stderr)
            return 1
    with open(FUNCTIONS, newline="", encoding="utf-8") as f:
        rows = list(csv.DictReader(f))
    with open(MANIFEST, encoding="utf-8") as f:
        done, bad, lost = collect(json.load(f))
    rows, vector = split_vector(rows)
    tot, units = count(rows, done)
    if "--done" in sys.argv:
        print("\n".join(sorted(done)))
    elif "--units" in sys.argv:
        print("%-28s %9s %9s %11s %7s" % ("unit", "done", "bytes", "functions", ""))
        for u, t in sorted(units.items(), key=lambda x: (-x[1][0] / max(1, x[1][1]), x[0])):
            print("%-28s %9s %9s %5d/%-5d %6.2f%%" % (u, format(t[0], ","), format(t[1], ","), t[2], t[3], 100.0 * t[0] / max(1, t[1])))
    else:
        print(line(tot))
        print(apart(count(vector, done)[0]))
    for t in bad:
        print("C, but not matching: " + t, file=sys.stderr)
    for t in lost:
        print("C, but not compared: " + t, file=sys.stderr)
    return 1 if bad or lost else 0


if __name__ == "__main__":
    sys.exit(main())
