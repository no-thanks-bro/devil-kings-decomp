#!/usr/bin/env python3
"""Checks the tools that decide what counts, and those around them: cc.py, try.py, wall.py, variants.py, sisters.py, nearest.py, bakeoff.py,
progress.py, check_rules.py, check_headers.py, deadstrip.py, tree.py, store.py, split.py, permute.py, land.sh. About ten real functions are turned back into assembly
source, go through the `selftest` profile and must match; then each is broken on purpose and the class must be right.

    tools/dk.sh python3 tools/selftest.py [-v]          ends with SELFTEST OK (about a minute)

Everything it writes is under build/selftest/ (never tracked: it holds game code).
"""
import csv
import hashlib
import importlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORK = os.path.join(ROOT, "build", "selftest")
os.environ["TRY_LOG"] = os.path.join(WORK, "attempts.jsonl")
os.environ["CC_CACHE"] = os.path.join(WORK, "cache")
os.environ["CC_CONFIG"] = os.path.join(WORK, "compiler.json")
os.environ["RESULT_STORE"] = os.path.join(WORK, "store")
sys.path.insert(0, os.path.join(ROOT, "tools"))
VERBOSE = "-v" in sys.argv
COUNT = [0, 0]
MODULE, SISTER = "cPl00", "cEPl00"        # two modules with functions in common
REAL = {}         # config/compiler.json as it is


def check(what, ok, info=""):
    COUNT[not ok] += 1
    if VERBOSE or not ok:
        print("%s %s%s" % ("ok  " if ok else "FAIL", what, "" if ok and not VERBOSE else "  " + str(info)[:400]))
    return ok


def disassemble(img, f, syms):
    """Assembly source of one original function (objdump's text with labels and symbols)."""
    p = os.path.join(WORK, "f.bin")
    with open(p, "wb") as fh:
        fh.write(img.read(f.addr, f.size))
    txt = subprocess.run(["mips-linux-gnu-objdump", "-D", "-z", "-b", "binary", "-m", "mips:5900", "-EL", "-M",
                          "no-aliases,gpr-names=numeric,fpr-names=numeric", p], capture_output=True, text=True).stdout
    txt = re.sub(r"\bc[01]_\w+$", lambda m: {"c1_fcsr": "$31", "c0_taglo": "$28"}.get(m[0], m[0]), txt, flags=re.M)
    ins = {int(m[1], 16): (m[2], m[3]) for m in re.finditer(r"^\s*([0-9a-f]+):\t[0-9a-f]{8} \t(\S+)\t?([^\n]*)$", txt, re.M)}
    labels, out = set(), []
    for off, (op, arg) in sorted(ins.items()):
        arg = arg.split(" <")[0].strip()
        r = img.reloc_at.get(f.addr + off)
        m = re.search(r"0x([0-9a-f]+)$", arg)
        if r and r[0] in (0, 1, 2):
            t = syms(r, f.addr + off)
            if r[0] == 2:
                arg = t
            elif r[0] == 1:
                arg = re.sub(r"[^,]+$", "%%hi(%s)" % t, arg)
            else:
                arg = re.sub(r"[^,(]+(\(\$\d+\))?$", lambda q: "%%lo(%s)%s" % (t, q[1] or ""), arg)
        elif m and re.match(r"b(?!reak)", op):
            to = int(m[1], 16)
            labels.add(to)
            arg = arg[:m.start()] + ".L%s_%X" % (f.name, to)
        elif m and op in ("j", "jal"):
            arg = arg[:m.start()] + "0x%x" % ((int(m[1], 16)))
        out.append((off, op, arg))
    s = ["/* %s */" % f.name, ".globl %s" % f.name, ".type %s, @function" % f.name, "%s:" % f.name]
    for off, op, arg in out:
        if off in labels:
            s.append(".L%s_%X:" % (f.name, off))
        s.append("    %s %s" % (op, arg))
    return s + [".size %s, . - %s" % (f.name, f.name)]


FAKE = r"""#!/usr/bin/env python3
import re, sys
*flags, src, dst = sys.argv[1:]
t = open(src, encoding="latin-1").read()
assert "-O2" in flags and not any(f.startswith("-D") for f in flags)
out = [".set noreorder", ".set noat", ".set nomacro", ".text"] + ["nop"] * ("-O1" in flags)
for fn, body in re.findall(r'__fn\("(\w+)"\);(.*?)(?:\n}| })', t, re.S):
    out += [".globl " + fn, ".type %s, @function" % fn, fn + ":"]
    out += re.findall(r'__op\("([^"]*)"\);', body) + [".size %s, . - %s" % (fn, fn)]
open(dst, "w").write("\n".join(out) + "\n")
"""
HEAD = [".set noreorder", ".set noat", ".set nomacro", ".text"]


def write(name, lines):
    p = os.path.join(WORK, name)
    with open(p, "w", encoding="latin-1") as f:
        f.write("\n".join(lines) + "\n")
    return p


def main():
    if sys.argv[1:2] in (["-h"], ["--help"]):
        print(__doc__)
        return 0
    t0 = time.time()
    shutil.rmtree(WORK, ignore_errors=True)
    os.makedirs(WORK)
    with open(os.path.join(ROOT, "config", "compiler.json")) as f:
        cfg = json.load(f)
    REAL.update(json.loads(json.dumps(cfg)))
    cfg["units"] = {"build/selftest/pair.s": {"images": {MODULE: "-DEM=10", SISTER: "-DEM=11"}}}
    # a stand-in compiler with three steps, so that C++ sources, units and a compiler directory are tested
    os.makedirs(os.path.join(WORK, "fakecc"))
    with open(os.path.join(WORK, "fakecc", "cc1plus"), "w") as f:
        f.write(FAKE)
    os.chmod(f.name, 0o755)
    asm = cfg["profiles"]["selftest"]
    cfg["profiles"]["fake"] = {"path": "../../build/selftest/fakecc", "cppflags": "-undef -nostdinc", "cflags": "-O2",
        "asflags": asm["asflags"], "steps": [
            {"name": "cpp", "run": "host", "ext": ".ii", "cmd": ["cpp", "-x", "c", "-std=gnu99", "{cppflags}", "{in}", "-o", "{out}"]},
            {"name": "cc1plus", "run": "native", "ext": ".s", "cmd": ["{dir}/cc1plus", "{cflags}", "{in}", "{out}"]}, asm["steps"][1]]}
    cfg["default"] = "fake"
    cfg["units"]["build/selftest/unit.cpp"] = {"add": "-DUNIT -fslow"}
    with open(os.environ["CC_CONFIG"], "w") as f:
        json.dump(cfg, f)
    import cc
    import image
    import objcmp
    import wall
    try_ = importlib.import_module("try")
    code = Functions(image, objcmp, wall)
    code.run(try_, cc)
    copy_of_the_source()
    keys()
    sharing()
    compiler_copy()
    assembler_threads()
    permuting()
    saving()
    splitting()
    build()
    landing()
    print("%d checks, %d failed, %.1f s" % (sum(COUNT), COUNT[1], time.time() - t0))
    print("SELFTEST FAILED" if COUNT[1] else "SELFTEST OK")
    return 1 if COUNT[1] else 0


def landing():
    """tools/land.sh in a repository of its own: what begins with '-' is no message, and nothing is landed."""
    repo = os.path.join(WORK, "landing")
    os.makedirs(os.path.join(repo, "tools"))
    shutil.copy(os.path.join(ROOT, "tools", "land.sh"), os.path.join(repo, "tools"))
    env = dict(os.environ, GIT_AUTHOR_NAME="t", GIT_AUTHOR_EMAIL="t@localhost", GIT_COMMITTER_NAME="t", GIT_COMMITTER_EMAIL="t@localhost",
               GIT_CONFIG_GLOBAL="/dev/null", GIT_CONFIG_SYSTEM="/dev/null")

    def sh(*cmd, cwd=repo):
        p = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True, stdin=subprocess.DEVNULL)
        return p.returncode, p.stdout + p.stderr
    for cmd in (("init", "-q", "-b", "main"), ("add", "-A"), ("commit", "-q", "-m", "one"), ("worktree", "add", "-q", "-b", "lane/1", "lane")):
        sh("git", *cmd)
    lane = os.path.join(repo, "lane")
    put(lane, "new.txt", "work\n")
    before = sh("git", "log", "--all", "--format=%H")
    for args in (["--help"], ["-h"], ["--mian", "text"], ["- text"]):
        rc, out = sh("bash", "tools/land.sh", *args, cwd=lane)
        check("land.sh %s: the description, nothing landed" % args[0], rc == 1 and "snapshot taken: " not in out and "Land this lane's work" in out
              and out.strip().split("\n")[-1].startswith("RESULT: NOT LANDED"), (rc, out[-300:]))
    rc, out = sh("bash", "tools/land.sh", "--main", "--help", "tools/land.sh")
    check("land.sh --main --help: nothing landed", rc == 1 and "RESULT: NOT LANDED" in out and sh("git", "log", "--all", "--format=%H") == before, out[-300:])
    rc, out = sh("bash", "tools/land.sh", "a message", cwd=lane)      # there is no container here, so it stops at the check
    check("land.sh with a message begins to land", rc == 1 and "snapshot taken" in out, (rc, out[-300:]))


def put(root, name, text, like=None):
    """Write a file; with like (an os.stat), it keeps that time, so that only its contents tell the change."""
    p = os.path.join(root, name)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w") as f:
        f.write(text)
    if like:
        os.utime(p, ns=(like.st_atime_ns, like.st_mtime_ns))
    return os.stat(p)


def copy_of_the_source():
    """tools/tree.py: the copy that is built follows every change of the source, seen by content alone."""
    import tree
    a, b = os.path.join(WORK, "tree_from"), os.path.join(WORK, "tree_to")
    conf = json.dumps({"default": "p", "profiles": {"p": {"path": "ours"}, "q": {"path": "other"}}, "units": {}})
    files = {"configure.py": "x = 1\n", "src/a.cpp": "int a;\n", "src/modules/m.cpp": "int m;\n", "include/a.h": "#define A 1\n",
             "tools/t.py": "V = 1\n", "tools/__pycache__/t.pyc": "-", "config/compiler.json": conf, "disc/G": "game",
             "tools/compilers/ours/cc1": "one", "tools/compilers/other/cc1": "two",
             "config/checksums.sha1": hashlib.sha1(b"game").hexdigest() + "  G\n"}
    st = {n: put(a, n, t) for n, t in files.items()}
    first = tree.sync(a, b)
    check("tree.py: a new copy", os.path.exists(os.path.join(b, "disc/G")) and "tools/compilers/ours/cc1" in first and "src/modules/m.cpp" in first
          and not [n for n in first if "other" in n or "pycache" in n], first)
    check("tree.py: nothing changed", tree.sync(a, b) == [])
    for what, n, text in (("a header", "include/a.h", "#define A 2\n"), ("a source", "src/a.cpp", "int b;\n"),
                          ("the compiler", "tools/compilers/ours/cc1", "ONE"),
                          ("a compiler setting", "config/compiler.json", conf.replace('"units"', '"UNITS"'))):
        before = os.stat(os.path.join(b, n)).st_mtime_ns
        put(a, n, text, st[n])
        got = tree.sync(a, b)
        check("tree.py: %s changed, same size and time" % what, got == [n] and tree.read(os.path.join(b, n)) == text.encode()
              and os.stat(os.path.join(b, n)).st_mtime_ns > before, got)
    put(b, ".ninja_log", "x")
    ahead = os.stat(os.path.join(b, "include/a.h")).st_mtime_ns + 5 * 10 ** 9
    os.utime(os.path.join(b, ".ninja_log"), ns=(ahead, ahead))
    put(a, "include/a.h", "#define A 3\n", st["include/a.h"])
    tree.sync(a, b)
    check("tree.py: later than the last build although the clock was set back", os.stat(os.path.join(b, "include/a.h")).st_mtime_ns > ahead)
    value = [sys.executable, "-c", "import sys; sys.path.insert(0, %r); import t; print(t.V)" % os.path.join(b, "tools")]
    run = [subprocess.run(value, capture_output=True, text=True).stdout.strip()]
    put(a, "tools/t.py", "V = 2\n", st["tools/t.py"])
    old = os.stat(os.path.join(b, "tools/t.py"))
    tree.sync(a, b)
    os.utime(os.path.join(b, "tools/t.py"), ns=(old.st_atime_ns, old.st_mtime_ns))
    run.append(subprocess.run(value, capture_output=True, text=True).stdout.strip())
    check("tree.py: a changed tool runs in its new form", run == ["1", "2"], run)
    for n in ("src/a.cpp", "disc/G"):
        x = tree.read(os.path.join(b, n))
        put(b, n, "oops")
        tree.sync(a, b)
        check("tree.py: a damaged copy is repaired: " + n, tree.read(os.path.join(b, n)) == x)
    os.remove(os.path.join(a, "src/modules/m.cpp"))
    check("tree.py: a removed file", tree.sync(a, b) == ["src/modules/m.cpp"] and not os.path.exists(os.path.join(b, "src/modules/m.cpp")))
    put(a, "disc/G", "lame")
    put(b, "disc/G", "lame")
    try:
        tree.sync(a, b)
        check("tree.py: a wrong file of the disc is an error", False)
    except SystemExit as e:
        check("tree.py: a wrong file of the disc is an error", "disc/G" in str(e), e)


def permuting():
    """tools/permute.py reads C as well as C++, and comments inside a function."""
    env = {k: v for k, v in os.environ.items() if k not in ("CC_CONFIG", "CC_CACHE", "RESULT_STORE")}
    for what, src, func in (("a C file", "src/emlRpcQueue.c", "mlRpcQueueSend"),
                            ("comments inside a function", "src/PhdMerge.cpp", "PhdMerge__FPvPPvi")):
        p = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "permute.py"), src, "-f", func, "--print"], cwd=ROOT, env=env,
                           stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=300)
        last = (p.stdout.strip().split("\n") or [""])[-1]
        check("permute.py: " + what, p.returncode == 0 and "100.00% in the whole file, 100.00% here, cost 0" in last, p.stdout[-400:])
    import permute
    got = permute.uncommented('a /* x\ny */ = "/* no */"; // z\nb')
    check("permute.py: comments go, literals and lines stay", got == 'a  \n = "/* no */";  \nb', repr(got))
    import random
    import cppforms
    ctx = cppforms.Context("struct cObj { int y; };\n")
    for what, body in (("a value that changes something is no link of a chain", "y = p->y += 8;"), ("chains", "y = p->y = 8;")):
        f = cppforms.Function("void f(cObj* p)\n{\n    int y;\n    %s\n    p->y = y;\n}\n" % body, ctx)
        try:
            new = {g.text() for g in (cppforms.change(f, random.Random(k), 1, ["chain"]) for k in range(40)) if g}
        except ValueError as e:
            new = e
        check("cppforms.py: " + what, new == set() if "+=" in body else new and not isinstance(new, ValueError), new)


def saving():
    """tools/image.py: save() writes when, and only when, the content is another."""
    import image
    p = os.path.join(WORK, "saved")
    t = put(WORK, "saved", "one").st_mtime_ns
    image.save(p, "one")
    check("image.save: the same content leaves the file", os.stat(p).st_mtime_ns == t)
    os.utime(p, ns=(1, 1))
    image.save(p, b"two")
    check("image.save: another content of the same length", open(p).read() == "two" and os.stat(p).st_mtime_ns > 1)


def splitting():
    """tools/split.py: its keys change with everything asm/ is made from; a section is divided at any place."""
    import image
    import split
    m, units, old = image.load("main"), split.units, split.keys()
    check("split.py: the same keys again", split.keys() == old)
    for s in (".data", ".text"):
        rows = units()
        d = next(d for u, d in rows if s in d)
        d[s] = (d[s][0] + 4, d[s][1])
        split.units = lambda: rows
        new = split.keys()
        check("split.py: another start of a unit in %s" % s, new[1] != old[1] and (new[0] != old[0]) == (s == ".text"))
    split.units = units
    for what, o, n, v in (("size of a function", m.funcs[5], "size", 4), ("address of a symbol", m.symbols[9], "addr", 4), ("name of a function", m.funcs[7], "name", "x"),
                          ("the program", m, "data", m.data[:5000] + b"?" + m.data[5001:])):
        x = getattr(o, n)
        setattr(o, n, x + v if n in ("size", "addr") else v)
        check("split.py: another " + what, split.keys()[0] != old[0])
        setattr(o, n, x)
    check("split.py: as before", split.keys() == old)
    whole = bytes(range(1, 9)) + b"abc\0\0\0\0\0" + b"xy\0\0" + bytes([9, 0, 0, 0])
    text = """.include "macro.inc"

.section .rodata, "a"

/* Generated by x */

nonmatching D_00001004
dlabel D_00001004
    /* 4 00001004 01020304 */ .word 0x04030201
    /* 8 00001008 05060708 */ .word 0x08070605
enddlabel D_00001004

.align 3
dlabel D_0000100C
    /* C 0000100C */ .asciz "abc"
    /* 61626300 */
.align 3
dlabel D_00001014
    /* 14 00001014 */ .asciz "xy"
    /* 78790000 */
.align 2
    /* 18 00001018 09000000 */ .word 0x00000009
enddlabel D_00001014
"""
    for n in range(0, len(whole) + 1, 4):                       # two units, divided at every word
        places = [(u, a, b) for u, a, b in (("u", 0x1004, 0x1004 + n), ("v", 0x1004 + n, 0x1004 + len(whole))) if a < b]
        got = b""
        for u, t in split.cut(text, places, lambda a, b: whole[a - 0x1004:b - 0x1004]).items():
            put(WORK, "cut.s", t)
            r = subprocess.run("mips-ps2-decompals-as -EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -I include %s/cut.s -o %s/cut.o && "
                               "mips-ps2-decompals-objcopy -O binary -j .rodata %s/cut.o %s/cut.bin" % ((WORK,) * 4), shell=True, cwd=ROOT, capture_output=True, text=True)
            size = dict((x, b - a) for x, a, b in places)[u]
            got += (tree_read(os.path.join(WORK, "cut.bin")) or b"")[:size].ljust(size, b"\0") if not r.returncode else r.stderr.encode()
        check("split.py: a section divided after %d bytes" % n, got == whole, (got, t))
    text = '.section .bss, "wa"\n/* Generated by x */\ndlabel a\n    /* 00001000 */ .space 0x20\n'
    got = split.cut(text, [("u", 0x1000, 0x1008), ("v", 0x1008, 0x1020)], None)
    check("split.py: a variable without contents divided", ".space 0x8" in got["u"] and ".space 0x18" in got["v"] and "dlabel" not in got["v"], got)


def tree_read(p):
    import tree
    return tree.read(p)


def keys():
    """The key of a comparison (tools/progress.py) changes with everything that decides it, and with nothing else."""
    root = os.path.join(WORK, "keys")
    for n in ("config", "tools", "src", "include"):
        shutil.copytree(os.path.join(ROOT, n), os.path.join(root, n), ignore=shutil.ignore_patterns("compilers", "__pycache__"))
    os.symlink(os.path.join(ROOT, "disc"), os.path.join(root, "disc"))
    with open(os.path.join(ROOT, "config", "module_sections.csv"), newline="") as f:
        rows = [x["image"] + " " + x["unit"] for x in csv.DictReader(f)]
    a, unit = rows[0].split()
    b, other = next((x.split() for x in rows if x.split()[1] == unit and x.split()[0] != a), rows[-1].split())     # one file in two modules
    jobs = [("src/x.cpp", "main"), ("src/modules/%s.cpp" % unit, a), ("src/modules/%s.cpp" % other, b)]
    for n, _ in jobs:
        put(root, n, "int x;\n")

    def key():
        code = "import sys, json; sys.path.insert(0, 'tools'); import progress as P; print(json.dumps([P.inputs(*x) for x in json.loads(sys.argv[1])]))"
        p = subprocess.run([sys.executable, "-c", code, json.dumps(jobs)], cwd=root, capture_output=True, text=True,
                           env={k: v for k, v in os.environ.items() if not k.startswith("CC_")})
        return json.loads(p.stdout) if p.returncode == 0 else p.stderr[-600:]
    first = key()
    check("keys: one for each source and image", len(set(first)) == 3 and key() == first, first)
    for what, f, old, new, want in (
            ("a new name in main", "config/symbols.csv", None, "main,0x100000,new_name", [0]),
            ("a new name in a module", "config/symbols.csv", None, a + ",0x100,new_name", [1]),
            ("a place in a module", "config/module_sections.csv", "\n%s,%s," % (b, other), "\n%s,%s,0x4" % (b, other), [2]),
            ("the modules of a source", "config/module_units.csv", "\n%s," % unit, "\n%s,x" % unit, [1, 2] if unit == other else [1]),
            ("the comparing script", "tools/objcmp.py", "", "\n", [0, 1, 2]),
            ("a script it needs", "tools/wall.py", "", "\n", [0, 1, 2]),
            ("a script it does not need", "tools/card.py", "", "\n", []),
            ("a table it does not need", "config/classes.csv", None, "x", [])):
        p = os.path.join(root, f)
        t = tree_read(p).decode("utf-8")
        with open(p, "w", encoding="utf-8", newline="") as fh:
            if old is None:                         # one more row, filled up to the width of the table
                fh.write(t + new + "," * (t.split("\n")[0].count(",") - new.count(",")) + "\n")
            else:
                fh.write(t.replace(old, new, 1) if old else t + new)
        got = key()
        check("keys: " + what, [i for i, (a, b) in enumerate(zip(first, got)) if a != b] == want, got)
        with open(p, "w", encoding="utf-8", newline="") as fh:
            fh.write(t)
    check("keys: as before", key() == first)


SLOW = """#!/usr/bin/env python3
import sys, time
t = open(sys.argv[-2]).read()
time.sleep(0.7 if "slow" in t else 0)
open(sys.argv[-1], "w").write(".text\\n" + "nop\\n" * len(t.split()))
"""


def writers(home, n):
    """Many entries under few keys, written and read at the same time by several processes -> wrong ones read."""
    os.environ["RESULT_STORE"] = home
    import store
    store.home.cache_clear()
    bad = 0
    for i in range(150):
        k = store.digest(i % 5)
        store.put("test", k, (k * 3000).encode() + bytes([n]))
        got = store.get("test", k)
        bad += got is None or got[:-1] != (k * 3000).encode()
    return bad


def sharing():
    """tools/store.py: a result is taken only when everything that decides it is the same."""
    import concurrent.futures as cf
    import store
    root, home = os.path.join(WORK, "share"), os.path.join(WORK, "share", "store")
    for n in ("tools", "config"):
        shutil.copytree(os.path.join(ROOT, n), os.path.join(root, n), ignore=shutil.ignore_patterns("compilers", "__pycache__"))
    exe = os.path.join(root, "tools/compilers/slow/cc1plus")
    put(root, "tools/compilers/slow/cc1plus", SLOW)
    os.chmod(exe, 0o755)
    conf = json.loads(tree_read(os.environ["CC_CONFIG"]))
    prof = dict(conf["profiles"]["fake"], path="slow")
    put(root, "config/compiler.json", json.dumps({"default": "slow", "profiles": {"slow": prof}, "units": {}}))
    put(root, "src/a.cpp", '#include "a.h"\nint x;\n')
    put(root, "src/a.h", "int one;\n")
    runs = [0]

    def cc(*more, store_at=home):
        """One compile in a working copy without results of its own -> (made, taken, damaged), the object."""
        runs[0] += 1
        out, log = os.path.join(root, "out%d.o" % runs[0]), os.path.join(root, "count%d" % runs[0])
        env = dict({k: v for k, v in os.environ.items() if not k.startswith("CC_")},
                   CC_CACHE=os.path.join(root, "own%d" % runs[0]), RESULT_STORE=store_at, STORE_COUNT=log)
        p = subprocess.run([sys.executable, "tools/cc.py", "src/a.cpp", "-o", out, *more], cwd=root, env=env, capture_output=True, text=True)
        n = (tree_read(log) or b"").decode().split()
        return tuple(n.count(x) for x in ("made", "taken", "damaged")), tree_read(out) if p.returncode == 0 else p.stderr[-500:]
    made, taken = (1, 0, 0), (0, 1, 0)
    n, first = cc()
    check("store: the first compile is made", n == made and first[:4] == b"\x7fELF", (n, first[:300]))
    check("store: another working copy takes it", cc() == (taken, first))
    for what, f, change in (("header", "src/a.h", "int one, two;\n"), ("compiler", "tools/compilers/slow/cc1plus", SLOW + "# changed\n"),
                            ("script", "tools/ps2as.py", None), ("compiler setting", "config/compiler.json", None)):
        p = os.path.join(root, f)
        old = tree_read(p).decode()
        put(root, f, change or (old + "\n# changed\n" if f.endswith(".py") else old.replace('"cflags": "-O2"', '"cflags": "-O2 -x"')))
        os.chmod(p, 0o755)
        a, b = cc()[0], cc()[0]
        put(root, f, old)
        os.chmod(p, 0o755)
        check("store: a changed %s is compiled anew, and that is shared too" % what, (a, b) == (made, taken), (a, b))
        check("store: the %s as before gives the first object" % what, cc() == (taken, first))
    check("store: a changed flag is compiled anew", cc("--add", "-O2 -DY")[0] == made and cc("--add", "-fz")[0] == made)
    every = {p: tree_read(p) for p in tree_files(os.path.join(home, "v1", "cc"))}
    for what, damage in (("one other byte", lambda b: b[:200] + bytes([b[200] ^ 1]) + b[201:]), ("cut off", lambda b: b[:len(b) // 2]),
                         ("empty", lambda b: b""), ("the entry of another key", lambda b: next(x for x in every.values() if x != b))):
        for p, b in every.items():
            with open(p, "wb") as f:
                f.write(damage(b))
        a, b = cc(), cc()
        check("store: a damaged entry (%s) is noticed and made anew" % what, a == ((1, 0, 1), first) and b == (taken, first), (a[0], b[0]))
    size = len(tree_files(home))
    check("store: switched off, nothing is taken or left", cc(store_at="off") == ((1, 0, 0), first) and len(tree_files(home)) == size)
    put(root, "src/a.h", "int slow;\n")
    with cf.ThreadPoolExecutor(6) as ex:
        got = list(ex.map(lambda _: cc(), range(6)))
    check("store: six at the same time compile once", sorted(x[0] for x in got) == [taken] * 5 + [made] and len({x[1] for x in got}) == 1,
          [x[0] for x in got])
    with cf.ProcessPoolExecutor(6) as ex:
        bad = list(ex.map(writers, [os.path.join(root, "store2")] * 6, range(6)))
    check("store: several write and read the same entries", not any(bad), bad)
    old = os.environ["RESULT_STORE"]
    os.environ["RESULT_STORE"] = os.path.join(root, "store3")
    store.home.cache_clear()
    for i in range(10):
        store.put("test", "%02d" % i, os.urandom(10000))
        os.utime(store.path("test", "%02d" % i), (1000 + i, 1000 + i))
    store.get("test", "00")
    store.tidy(80000, 0)
    left = sorted(os.path.basename(p) for p in tree_files(os.path.join(store.home(), "test")))
    check("store: over the limit the entries that were not used for the longest time go", left == ["00", "05", "06", "07", "08", "09"], left)
    os.environ["RESULT_STORE"] = old
    store.home.cache_clear()


def tree_files(top):
    return [os.path.join(d, f) for d, _, fs in os.walk(top) for f in fs]


def compiler_copy():
    """tools/late_loads.py: only the right compiler is changed, by five bytes in two places, and a damaged copy is made anew."""
    import late_loads as L
    good = L.read(os.path.join(ROOT, L.FROM))
    if not good:
        return print("SKIP late_loads.py: %s is not there" % L.FROM)
    new = L.changed(good)
    diff = [i for i, (x, y) in enumerate(zip(good, new)) if x != y]
    check("late_loads.py: five bytes in two places", len(new) == len(good) and diff == [0x78A20, 0x78A21, 0x78A22, 0x13B276, 0x13B277], diff[:9])
    try:
        L.changed(good[:-1] + bytes([good[-1] ^ 1]))
        check("late_loads.py: another compiler", False, "accepted")
    except ValueError as e:
        check("late_loads.py: another compiler", "sha1" in str(e), e)
    root = os.path.join(WORK, "late")
    os.makedirs(os.path.dirname(os.path.join(root, L.FROM)))
    shutil.copyfile(os.path.join(ROOT, L.FROM), os.path.join(root, L.FROM))
    for what in ("missing", "damaged"):
        p = os.path.join(root, L.make(root))
        check("late_loads.py: the copy was " + what, L.read(p) == new and L.read(os.path.join(root, L.FROM)) == good)
        with open(p, "r+b") as f:
            f.write(b"XX")
    check("late_loads.py: the C++ files use it", any(L.COPY in s["cmd"] for s in REAL["profiles"][REAL["default"]]["steps"]), REAL["default"])


def assembler_threads():
    """The assembler reads its source without wibo's threads, where the end of a read can be missed (tools/ps2as.py)."""
    import ps2as
    prof = REAL["profiles"][REAL["default"]]
    exe = next(x for s in prof["steps"] for x in s["cmd"] if x.endswith("Ps2EeAs.exe")).replace(
        "{dir}", os.path.join(ROOT, "tools", "compilers", prof["path"]))
    src, dst = os.path.join(WORK, "threads.s"), os.path.join(WORK, "threads.o")
    with open(src, "w") as f:
        f.write("\t.text\n\tnop\n")
    p = subprocess.run(["wibo", exe, "-o", dst, src], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                       env=dict(os.environ, WIBO_DEBUG="1"), preexec_fn=ps2as.few_files, timeout=60)
    log = p.stdout.decode("latin-1")
    check("ps2as.py: the source is read without a thread", p.returncode == 0 and os.path.exists(dst) and
          "using no-op backend" in log and "backend initialized" not in log, log[-600:])


def build():
    """The real build: what a change makes it do again (ninja -n), and that a damaged file is found."""
    import late_loads
    import tree
    p = subprocess.run([sys.executable, "tools/tree.py", "bash", "-c", "python3 configure.py && ninja"], cwd=ROOT, capture_output=True, text=True,
                       env={k: v for k, v in os.environ.items() if not k.startswith(("CC_", "RESULT_STORE"))})      # not the stand-in compiler of the tests above
    if p.returncode:
        return check("the build", False, "it fails: run tools/verify.sh\n" + (p.stdout + p.stderr)[-1500:])
    root = os.path.join(ROOT, "build", "tree")
    tree.lock()

    def sh(*cmd):
        p = subprocess.run(cmd, cwd=root, capture_output=True, text=True)
        return p.returncode, p.stdout
    check("build: nothing to do", "no work to do" in sh("ninja", "-n")[1])
    with open(os.path.join(root, "build/manifest.json")) as f:
        jobs = sum(len(u["images"]) for u in json.load(f)["units"])
    rels = sorted(os.listdir(os.path.join(root, "build/out/modules")))
    for n, least in (("tools/cc.py", jobs), ("tools/ps2as.py", jobs), ("config/compiler.json", jobs), ("tools/deadstrip.py", jobs),
                     ("tools/mkrel.py", len(rels)), ("include/include_asm.h", 1), ("tools/image.py", 1), ("config/functions.csv", jobs),
                     (tree.listing(root, "tools/compilers")[0], jobs), (late_loads.COPY, jobs)):
        p = os.path.join(root, n)
        st = os.stat(p)
        os.utime(p)
        got = sh("ninja", "-n")[1].count("\n")
        os.utime(p, ns=(st.st_atime_ns, st.st_mtime_ns))
        check("build: a change of %s is seen" % n, got >= least, "%d steps, expected %d" % (got, least))
    check("build: as before", "no work to do" in sh("ninja", "-n")[1])
    for n in ("build/out/modules/" + rels[0], "build/out/SLUS_212.97"):
        p = os.path.join(root, n)
        with open(p, "r+b") as f:
            f.seek(0x1000)
            x = f.read(1)
            f.seek(0x1000)
            f.write(bytes([x[0] ^ 1]))
        e, o = sh("python3", "tools/check_files.py")
        check("check_files.py: a damaged output: " + n, e == 1 and "WRONG " + n[10:] in o, o)
        os.remove(p)
        e, o = sh("python3", "tools/check_files.py")
        check("check_files.py: a missing output: " + n, e == 1 and "MISSING " + n[10:] in o, o)
    sh("ninja")
    e, o = sh("python3", "tools/check_files.py")
    check("build: a missing output is made again", e == 0, o)
    one_moved_entry(root, sh)


def one_moved_entry(root, sh):
    """check_files.py with a module of config/not_rebuilt.txt: one relocation stands in another place. Nothing more may differ."""
    with open(os.path.join(root, "config/not_rebuilt.txt")) as f:
        listed = [x.strip() for x in f if x.startswith("modules/")]
    if not listed:
        return
    for name in listed:
        one_moved_entry_of(root, sh, name, len(listed))


def one_moved_entry_of(root, sh, name, number):
    import image
    import mkrel
    path = os.path.join(root, "build/out", name)
    with open(path, "rb") as f:
        good = f.read()
    e, o = sh("python3", "tools/check_files.py")
    check("check_files.py: %s is named and not counted" % name, e == 0 and re.search(
        r"files: (\d+) of (\d+) identical, %d with one relocation entry in another place \(.*%s" % (number, re.escape(name)), o), o)
    w = struct.unpack_from("<15I", good)
    end, = struct.unpack_from("<I", good, w[3])
    kind = {v: k for k, v in mkrel.STEP_TYPE.items()}
    own = [(a, kind[t], 0) for a, t in image.decode_local(good, w[13])[0]]
    with open(os.path.join(root, "disc", name), "rb") as f:
        game = [(a, kind[t], 0) for a, t in image.decode_local(f.read(), w[13])[0]]

    def flip(at):
        d = bytearray(good)
        d[at] ^= 1
        return bytes(d)

    def with_own(rel, d=good):
        d = bytearray(d[:w[13]] + mkrel.steps(rel))
        struct.pack_into("<I", d, 44, len(d))
        return bytes(d)

    def without_symbol():                       # the last symbol is not in the table; everything behind it moves up
        d = bytearray(good[:w[13] - 12] + good[w[13]:])
        for i, v in ((4, w[4] - 1), (8, w[8] - 12), (11, len(d)), (13, w[13] - 12), (14, w[14] - 12)):
            struct.pack_into("<I", d, 4 * i, v)
        return bytes(d)
    far = next(i for i in range(len(own) - 9) if own[i:i + 9] == game[i:i + 9])       # a place that is right
    second = own[:far] + own[far + 1:far + 9] + [own[far]] + own[far + 9:]
    imports = [good[a:a + 12] for a in range(w[1], w[3], 12)]
    with open(os.path.join(root, "disc", name), "rb") as f:
        d = f.read()
    game_imports = [d[a:a + 12] for a in range(w[1], w[3], 12)]
    k = next(i for i in range(len(imports) - 9) if imports[i:i + 9] == game_imports[i:i + 9])

    def with_imports(x, d=good):
        return d[:w[1]] + b"".join(x) + d[w[3]:]
    text = next(r[0] for r in own if r[1] == mkrel.LO16) + 4
    for what, d, why in (
            ("a changed byte of code", flip(text), "the image differs"),
            ("a changed byte of a variable", flip(end - 1), "the image differs"),
            ("a changed name", flip(end + 1), "the names differ"),
            ("a changed relocation of an imported symbol", flip(w[1]), "not the same ones"),
            ("a changed symbol", flip(w[3] + 16), "the symbols differ"),
            ("a missing symbol", without_symbol(), "the header differs"),
            ("a changed word of the header", flip(24), "the header differs"),
            ("a second moved entry", with_own(second), "more than one relocation"),
            ("a second moved entry among the imported ones", with_imports(imports[:k] + imports[k + 1:k + 9] + [imports[k]] + imports[k + 9:]), "more than one relocation"),
            ("a missing relocation", with_own(own[:far] + own[far + 1:]), "not the same ones"),
            ("a relocation of another type", with_own(own[:far] + [(own[far][0], mkrel.R32 if own[far][1] != mkrel.R32 else mkrel.R26, 0)] + own[far + 1:]),
             "not the same ones"),
            ("a wrong size in the header", flip(44), "the size in the header"),
            ("a byte behind the end", with_own(own) + b"\0", "the size in the header"),
            ("the game's own order", with_own(game, with_imports(game_imports)), "is identical now, take it out")):
        with open(path, "wb") as f:
            f.write(d)
        e, o = sh("python3", "tools/check_files.py")
        line = next((x for x in o.split("\n") if name in x and not x.startswith(("files:", " "))), "")
        check("check_files.py: %s with %s" % (name, what), e == 1 and why in line, o)
    os.remove(path)
    e, o = sh("python3", "tools/check_files.py")
    check("check_files.py: %s is missing" % name, e == 1 and "MISSING " + name in o, o)
    with open(path, "wb") as f:
        f.write(good)
    os.utime(path)
    e, o = sh("python3", "tools/check_files.py")
    check("check_files.py: %s as before" % name, e == 0, o)
    # a module of the list that cannot be linked: the whole build fails
    script = os.path.join(root, "build/modules", os.path.basename(name)[:-4] + ".ld")
    with open(script) as f:
        text = f.read()
    with open(script, "w") as f:
        f.write(text + "}\n")
    e, o = sh("ninja")
    check("build: %s cannot be linked" % name, e != 0, o)
    with open(script, "w") as f:
        f.write(text)
    e, o = sh("ninja")
    check("build: %s can be linked again" % name, e == 0, o)


class Functions:
    def __init__(self, image, objcmp, wall):
        self.image, self.objcmp, self.wall = image, objcmp, wall
        self.org = {n: objcmp.Original(n) for n in ("main", MODULE)}

    def sym(self, org):
        def one(r, at):
            if r[1] is None:                    # a %hi without a %lo
                return "0x%X" % ((org.img.word(at) & 0xFFFF) << 16)
            if isinstance(r[1], str):
                return r[1] + ("+%d" % r[2] if r[2] else "")
            n = org.at.get(r[1] + r[2])
            g = org.img.func(r[1] + r[2])
            return n or (g.name if g else "D_%08X" % (r[1] + r[2]))
        return one

    def choose(self, org, n):
        """n functions with calls, globals and branches, 0x60 to 0x180 bytes, spread over the image."""
        img, out = org.img, []
        for f in img.funcs[::7 if img.name == "main" else 1]:
            if not 0x60 <= f.size <= 0x180:
                continue
            ws = org.words(f)
            kinds = [r[1] for r in img.relocs(f)]
            if kinds.count("R_MIPS_26") >= 2 and kinds.count("R_MIPS_LO16") >= 1 and \
                    any(self.wall.branch(w) for w in ws) and not any(w & 0xFC1FFFFF == 8 and w != 0x03E00008 for w in ws):
                out.append(f)
        return out[::max(1, len(out) // n)][:n]

    def run(self, T, cc):
        self.T, self.cc, self.src = T, cc, {}
        for name, org in self.org.items():
            fs = self.choose(org, 5)
            for f in fs:
                self.src[f.name] = (org, f, disassemble(org.img, f, self.sym(org)))
            p = write("same_%s.s" % name, HEAD + sum((self.src[f.name][2] for f in fs), []))
            c, res, data, errs = T.evaluate(p, [f.name for f in fs], name)
            check("%s: %d functions taken" % (name, len(fs)), len(fs) == 5 and len(res) == 5 and not errs, errs)
            for r in res:
                check("%s %s matches" % (name, r.name), r.match and not r.unnamed, T.head(r))
        self.breaks()
        self.lone_low()
        self.lone_low_paths()
        self.local_data()
        self.near_copies()
        self.log_and_cli()
        self.cache()
        self.variants()
        self.cplusplus()
        self.bakeoff()
        self.progress()
        self.rules()
        self.deadstrip()
        self.module_stubs()
        self.names_and_sisters()

    # ---- one deliberate mistake each
    def judge(self, what, name, lines, want, text=""):
        org, f, _ = self.src[name]
        c, res, _, errs = self.T.evaluate(write("broken.s", HEAD + lines), [name], org.name)
        r = res[0] if res else None
        return check("%s: %s in %s" % (want, what, name), r and not r.match and r.score < 100 and r.cls == want
                     and text in r.detail, self.T.head(r) if r else errs)

    def breaks(self):
        W = self.wall
        for name, (org, f, s) in self.src.items():
            body = lambda pat: [k for k, l in enumerate(s) if re.match(pat, l)]
            calls = body(r"    jal [A-Za-z_]")
            other = next(l[8:] for n, (o, _, t) in self.src.items() if o is org and n != name
                         for l in t if l.startswith("    jal ") and not any(l[8:] == s[k][8:] for k in calls))
            t = list(s)
            t[calls[0]] = "    jal " + other
            self.judge("another callee", name, t, "referent", other)
            los = body(r"    \w+ .*%lo\((?!D_)[A-Za-z_]\w*\)")
            if los:
                g = re.search(r"%lo\((\w+)\)", s[los[0]])[1]
                self.judge("another global", name, [re.sub(r"\(%s([)+])" % g, r"(errno\1", l) for l in s], "referent", g)
                self.judge("a member of the right global", name, [l.replace("(%s)" % g, "(%s+4)" % g) for l in s], "referent", g + "+0x4")
            imm = [k for k in body(r"    (lw|sw|lbu|lhu|sb|lwc1|addiu) .*,\d+(\(\$(?!29)\d+\))?$") if "$29" not in s[k]]
            if imm:
                t = list(s)
                t[imm[0]] = re.sub(r",(\d+)(\(|$)", lambda m: ",%d%s" % (int(m[1]) + 4, m[2]), t[imm[0]])
                self.judge("another member offset", name, t, "referent", "immediate")
            t = list(s)
            t[calls[0]] = "    nop"
            self.judge("a call left out", name, t, "calls", "-" + s[calls[0]][8:].split("+")[0])
            a = next(((x, y) for x in calls for y in calls if s[x] != s[y]), None)
            if a:
                t = list(s)
                t[a[0]], t[a[1]] = t[a[1]], t[a[0]]
                self.judge("two calls exchanged", name, t, "calls", "other order")
            br = body(r"    (beq|bne|beql|bnel|blez|bgtz|bltz|bgez) ")
            flip = {"beq": "bne", "bne": "beq", "beql": "beq", "bnel": "bne", "blez": "bgtz", "bgtz": "blez",
                    "bltz": "bgez", "bgez": "bltz"}
            if br:
                t = list(s)
                t[br[0]] = re.sub(r"\w+", lambda m: flip[m[0]], t[br[0]], count=1)
                self.judge("a branch turned round", name, t, "flow")
                t = list(s)
                t[br[0]] = re.sub(r"\.L\S+$", ".Lnew", t[br[0]])
                t.insert(br[0] + 2, ".Lnew:")
                self.judge("a branch to another block", name, t, "flow", "block")
            k = body(r"    jal ")[-1]
            self.judge("an instruction added", name, s[:k] + ["    andi $4,$4,0xff"] + s[k:], "code", "+andi")
            mv = [k for k in body(r"    (daddu|addiu|lw|lui) ") if "$29" not in s[k] and "%" not in s[k]]
            if mv:
                self.judge("an instruction missing", name, s[:mv[0]] + s[mv[0] + 1:], "code", "-")
            regs = [l for l in s if re.search(r"\$(16|17)\b", l)]
            if any("$17" in l for l in regs) and any("$16" in l for l in regs):
                swap = lambda l: re.sub(r"\$(16|17)\b", lambda m: "$17" if m[1] == "16" else "$16", l)
                self.judge("two registers exchanged", name, [swap(l) for l in s], "regs", "registers")
            pair = next((k for k in range(5, len(s) - 2) if self.free(s[k], s[k + 1])), None)
            if pair:
                t = list(s)
                t[pair], t[pair + 1] = t[pair + 1], t[pair]
                self.judge("two instructions exchanged", name, t, "order", "order")

    @staticmethod
    def free(a, b):
        op = lambda l: l.split()[0] if l.startswith("    ") else ""
        plain = ("lw", "sw", "addiu", "daddu", "lui", "sq", "sd", "lq", "ld", "swc1", "lwc1", "mov.s", "andi")
        return op(a) in plain and op(b) in plain and op(a) != op(b)

    # ---- strings, constants and jump tables that the object holds itself
    def local_data(self):
        T, org = self.T, self.org["main"]
        img, W = org.img, self.wall
        for f in img.funcs:
            ws = org.words(f)
            jr = [i for i, w in enumerate(ws) if w & 0xFC1FFFFF == 8 and w != 0x03E00008]
            tabs = {r[2] for r in img.relocs(f) if r[1] == "R_MIPS_LO16" and isinstance(r[2], int)
                    and f.addr <= img.word(r[2]) < f.addr + f.size}
            if len(jr) == 1 and len(tabs) == 1 and f.size < 0x200:
                break
        tab = tabs.pop()
        n = 0
        while f.addr <= img.word(tab + 4 * n) < f.addr + f.size:
            n += 1
        s = disassemble(img, f, self.sym(org))
        s = [l.replace("D_%08X" % tab, ".Ltab") for l in s]
        offs = [img.word(tab + 4 * k) - f.addr for k in range(n)]
        at = {}
        k = off = 0
        for k, l in enumerate(s):
            if l.startswith("    "):
                at.setdefault(off, k)
                off += 4
        for o in sorted(set(offs), reverse=True):
            s.insert(at[o], ".Lcase_%X:" % o)
        rod = lambda o: [".section .rodata", ".align 3", ".Ltab:"] + ["    .word .Lcase_%X" % x for x in o] + [".text"]
        run = lambda lines, data=True: T.evaluate(write("table.s", HEAD + lines), [f.name], "main", data=data)
        _, res, data, _ = run(rod(offs) + s)
        check("a jump table of the object matches", res[0].match and data and all(d[0] for d in data), (T.head(res[0]), data))
        k = next(i for i in range(1, n) if offs[i] != offs[0])
        o = list(offs)
        o[0], o[k] = o[k], o[0]
        _, res, data, _ = run(rod(o) + s)
        check("referent: two cases exchanged in the table", not res[0].match and res[0].cls == "referent"
              and "table entry" in res[0].detail and not all(d[0] for d in data), T.head(res[0]))
        # a string
        for g in img.funcs[200:]:
            q = next((r[2] for r in img.relocs(g) if r[1] == "R_MIPS_LO16" and isinstance(r[2], int)
                      and img.section(r[2]) == ".rodata" and re.fullmatch(r"[\w %.:/]{6,30}", img.cstring(r[2]) or "")), None)
            if q and g.size < 0x200 and g.named:
                break
        s = [l.replace("D_%08X" % q, ".Lstr") for l in disassemble(img, g, self.sym(org))]
        for text, good in ((img.cstring(q), True), (img.cstring(q)[:-1] + "?", False)):
            p = write("string.s", HEAD + [".section .rodata", '.Lstr: .asciz "%s"' % text, ".align 3", ".text"] + s)
            _, res, data, _ = T.evaluate(p, [g.name], "main", data=True)
            check("a string of the object: %s" % ("equal" if good else "a wrong letter is a referent miss"),
                  res[0].match == good and data[0][0] == good and (good or res[0].cls == "referent"), T.head(res[0]))
        # a named table and a name nobody knows
        a = next(x for x in img.symbols if x.kind == "global" and img.section(x.addr) == ".data"
                 and any(img.read(x.addr, 16)) and not any(x.addr + k in img.reloc_at for k in range(0, 16, 4)))
        raw = img.read(a.addr, 16)
        for d, good in ((raw, True), (raw[:15] + bytes([raw[15] ^ 1]), False)):
            p = write("named.s", HEAD + s + [".data", ".globl %s" % a.name, "%s: .byte %s" % (a.name, ",".join(map(str, d)))])
            _, res, data, _ = T.evaluate(p, [g.name], "main", data=True)
            check("named data: %s" % ("equal" if good else "a wrong byte"), any(x[0] == good and a.name in x[1] for x in data), data)
        p = write("unnamed.s", HEAD + [l.replace(".Lstr", "sHello") for l in s])
        _, res, _, _ = T.evaluate(p, [g.name], "main")
        check("a name for an unnamed address is accepted and reported", res[0].match and res[0].unnamed == {"sHello": q},
              (T.head(res[0]), res[0].unnamed))

    # ---- a %lo without a %hi in front of it in the relocation table
    def table(self, obj, shn):
        """[(offset, type, symbol)] of a section in the order of the table."""
        s = next(s for s in obj.secs if s[1] == 9 and s[7] == shn)
        return [(o, i & 255, i >> 8) for o, i in struct.iter_unpack("<II", obj.b[s[4]:s[4] + s[5]])]

    def lone_low(self):
        """Real functions with all their data written as one symbol + a distance, so that it has several upper halves."""
        T, C, org = self.T, self.objcmp, self.org["main"]
        img, base, fs = org.img, 0x100000, []
        for f in img.funcs:
            if 0x40 <= f.size <= 0x200:
                rel = [r for r in img.relocs(f) if isinstance(r[2], int)]
                lo = [r[2] for r in rel if r[1] == "R_MIPS_LO16"]
                if len({(a + 0x8000) >> 16 for a in lo}) > 1 and len(lo) > sum(r[1] == "R_MIPS_HI16" for r in rel):
                    fs.append(f)
        old = self.sym(org)
        sym = lambda r, at: old(r, at) if r[0] == 2 or not isinstance(r[1], int) else "D_%08X+%d" % (base, r[1] + r[2] - base)
        run = lambda lines, names: T.evaluate(write("low.s", HEAD + lines), names, "main")
        text = {f.name: disassemble(img, f, sym) for f in fs}
        c, res, _, errs = run(sum(text.values(), []), list(text))
        check("one symbol with several upper halves: %d functions match" % len(fs), len(fs) > 20 and len(res) == len(fs) and not errs
              and all(r.match for r in res), errs or [T.head(r) for r in res if not r.match][:3])
        # one of them alone: a %lo that is not behind its %hi, and another upper half was the last one in the table
        found = None
        for f in fs:
            c, res, _, _ = run(text[f.name], [f.name])
            obj = T.Object(c.obj)
            shn, start, _ = obj.funcs[f.name]
            ws, pend, last = obj.func(f.name)[0], {}, {}
            up = lambda i: (org.target(f.addr + 4 * i)[1] + 0x8000 >> 16) - (base >> 16)     # what the game has there
            his = {(o - start) // 4: ws[(o - start) // 4] >> 16 & 31 for o, t, k in self.table(obj, shn) if t == C.HI16}
            before = lambda i: {his[h]: h for h in sorted(his) if h < i}                     # {register: its last lui}
            for o, t, k in self.table(obj, shn):
                i = (o - start) // 4
                if t == C.HI16:
                    pend.setdefault(k, []).append(i)
                elif t == C.LO16:
                    h = before(i).get(ws[i] >> 21 & 31)
                    if k not in pend and k in last and last[k] not in (up(i), up(max(before(i).values()))) and h is not None and up(h) == up(i):
                        other = next((n for n in before(i).values() if up(n) != up(i)), None)
                        found = found or other is not None and (f, h, i, other)
                    for h in pend.pop(k, []):
                        last[k] = ws[h] & 0xFFFF
            if found:
                break
        if not check("a %lo without a %hi in front of it: a function taken", found):
            return
        f, h, i, other = found
        check("a %%lo without a %%hi in front of it matches: %s" % f.name, res[0].match, T.head(res[0]))
        at = [k for k, l in enumerate(text[f.name]) if l.startswith("    ")]
        reg = re.search(r"\$\d+", text[f.name][at[other]])[0]
        more = lambda n: lambda m: "+%d)" % (int(m[1]) + n)
        place = text[f.name][at[h]].split("%hi")[1]
        same = [j for j in range(len(at)) if j != i and place in text[f.name][at[j]]]           # each %hi and %lo of that address but i
        for what, ns, pat, new in (
                ("a wrong upper half in its %hi", same, r"\+(\d+)\)", more(0x10000)),
                ("a wrong low half", [i], r"\+(\d+)\)", more(4)),
                ("the right low half with another upper half as its base", [i], r"\$\d+(\)?)$|(?<=,)\$\d+(?=,)", lambda m: reg + (m[1] or ""))):
            t = list(text[f.name])
            for n in ns:
                t[at[n]] = re.sub(pat, new, t[at[n]])
            c, res, _, errs = run(t, [f.name])
            r = res[0]
            check("a %%lo without a %%hi in front of it, %s" % what, t != text[f.name] and not errs and not r.match
                  and any(j == i and not ok for _, j, ok, _ in r.rows), T.head(r))
        ref = T.Object(c.obj).func(f.name)[1][i]
        check("its address is then that of the other %hi", ref.off + 0x8000 >> 16 == r.comp[other] & 0xFFFF, ref)

    def lone_low_paths(self):
        """Which %hi a %lo without one in front of it takes: the two upper halves of gX are 0 and 1."""
        C = self.objcmp
        both = ["lui $2,%hi(gX)", "lui $3,%hi(gX+65536)", "addiu $8,$2,%lo(gX)", "addiu $9,$3,%lo(gX+65536)"]
        swap = [both[1], both[0], both[3], both[2]]
        for what, code, want in (
                ("a load", both + ["lw $4,%lo(gX+4)($2)"], 4),
                ("a store after the other order", swap + ["sw $4,%lo(gX+4)($3)"], 0x10004),
                ("base and index", both + ["addu $5,$6,$2", "lw $4,%lo(gX+4)($5)"], 4),
                ("index and base in the same register", both + ["addu $2,$2,$6", "lw $4,%lo(gX+4)($2)"], 4),
                ("a copy", both + ["daddu $5,$2,$0", "lw $4,%lo(gX+4)($5)"], 4),
                ("a copy of a copy", swap + ["or $5,$3,$0", "addu $6,$5,$0", "lw $4,%lo(gX+4)($6)"], 0x10004),
                ("a zero on another way", both + ["daddu $2,$0,$0", "lw $4,%lo(gX+4)($2)"], 4),
                ("the nearest one", both + ["lui $2,%hi(gX+131072)", "lw $4,%lo(gX+4)($2)", "lw $5,%lo(gX+131072)($2)"], 0x20004),
                ("another symbol in the register", both + ["lui $2,%hi(gY)", "addiu $2,$2,%lo(gY)", "lw $4,%lo(gX+4)($2)"], 4),
                ("none in the function: the last one", both + [".globl g", ".type g, @function", "g: lw $4,%lo(gX+4)($2)"], 0x10004),
                ("no lui of that register: the last one", both + ["lw $4,%lo(gX+4)($7)"], 0x10004)):
            p = write("paths.s", HEAD + [".globl f", ".type f, @function", "f:"] + code + ["jr $31", "nop"])
            obj = C.Obj(self.cc.compile(p).obj)
            shn = obj.funcs["f"][0]
            refs = {o: r for o, r in obj.refs(shn).items() if r.sym == "gX" and r.type == C.LO16}
            at = 4 * [l for l in code if not l.startswith(".")].index(next(l for l in code if "%lo(gX+4)" in l))
            check("the address of a %%lo without a %%hi in front of it: %s" % what, refs[at].off == want, refs[at])

    # ---- one source for two modules
    def near_copies(self):
        T, a = self.T, self.org[MODULE]
        b = self.objcmp.Original(SISTER)
        both = [(f, b.func(f.name)) for f in a.img.funcs if f.named and 0x40 < f.size < 0x200 and f.name in b.addr]
        f, g = next((f, g) for f, g in both if g and a.img.masked(f) == b.img.masked(g) and a.img.relocs(f))
        s = disassemble(a.img, f, self.sym(a))
        k = next(i for i, l in enumerate(s) if re.match(r"    addiu \$29,\$29,-\d+$", l) or l.startswith("    lui"))
        alt = re.sub(r"\$\d+,", "$1,", s[k], count=1)
        p = write("pair.s", HEAD + s[:k] + ["#if EM == 11 && defined(BAD)", alt, "#else", s[k], "#endif",
                                            "#ifndef EM", "#error no flags", "#endif"] + s[k + 1:])
        for im, add, good in ((MODULE, "", 1), (SISTER, "", 1), (MODULE, "-DBAD", 1), (SISTER, "-DBAD", 0)):
            _, res, _, errs = T.evaluate(p, [f.name], im, add=add)
            check("one source for two modules: %s %s" % (im, add), res and res[0].match == bool(good), T.head(res[0]) if res else errs)
        o = os.path.join(WORK, "refused.o")
        e, out = self.cli("build/selftest/pair.s", "--image", MODULE, "--same", SISTER, "-o", o, tool="cc.py")
        check("one object for two modules with other settings is refused", e == 1 and not os.path.exists(o) and "Error" not in out, out)

    # ---- the command line, the attempt log, STALLED
    def cli(self, *args, tool="try.py"):
        p = subprocess.run([sys.executable, os.path.join(ROOT, "tools", tool)] + list(args), cwd=ROOT,
                           capture_output=True, text=True)
        return p.returncode, p.stdout + p.stderr

    def log_and_cli(self):
        name, (org, f, s) = next((n, x) for n, x in self.src.items() if x[0].name == MODULE)
        p, ref = os.path.join(WORK, "log.s"), f.ref
        k = max(i for i, l in enumerate(s) if l.startswith("    jal "))
        def go(n, *args):
            write("log.s", HEAD + s[:k] + ["    andi $4,$4,%d" % (i + n) for i in range(1 + (n > 1))] + s[k:])
            return self.cli(p, "-f", ref, *args)
        c, o = go(1)
        check("try.py: a miss", c == 1 and "[code] +andi" in o and "(run 1)" in o and "original" in o, o)
        c, o = go(1)
        check("attempt log: the same text is no new run", "same text as run 1" in o, o)
        o = [go(n)[1] for n in (2, 3, 4)]
        check("attempt log: best so far", "run 4, best" in o[2] and "in run 1" in o[2] and "STALLED" not in o[2], o[2])
        o = go(5)[1]
        check("attempt log: STALLED after 4 runs without a better score", re.search(r"^STALLED: change the approach or park "
              r"\(best \d+\.\d% in run 1\)", o, re.M), o)
        write("log.s", HEAD + s)
        c, o = self.cli(p, "-f", ref)
        check("try.py: MATCH by image:address", c == 0 and o.startswith("MATCH ") and "STALLED" not in o, o)
        c, o = self.cli(p, "-f", "%s@%s" % (name, ref), "--json", "--no-log")
        check("try.py --json", c == 0 and json.loads(o)[0]["match"], o)
        c, o = self.cli(p, "-f", ref, "--diff", "--no-log")
        check("try.py --diff", c == 0 and len(o.split("\n")) > f.size // 4, o)
        c, o = self.cli(os.path.join(WORK, "same_%s.s" % MODULE), "--all", "--image", MODULE, "--data", "--no-log")
        check("try.py --all --data", c == 0 and "5 of 5 functions match" in o, o)
        write("extra.s", HEAD + s + [l.replace(name, "notInTheGame") for l in s])
        c, o = self.cli(os.path.join(WORK, "extra.s"), "--all", "--image", org.name, "--no-log")
        check("try.py --all: a function that the game does not know is a miss", c == 1 and "1 of 2 functions match" in o
              and "notInTheGame: NOT COMPARED" in o, o)
        c, o = self.cli(os.path.join(WORK, "extra.s"), "--all", "--image", org.name, "--no-log", "--json")
        check("try.py --all --json: the same", c == 1 and "notInTheGame: NOT COMPARED" in o, o)
        x = next(g for g in org.img.funcs if g.named and "(" in g.demangled)
        T = self.T
        import types
        obj = types.SimpleNamespace(funcs={x.name: 0})
        check("an unmangled name finds its function", T.pick(obj, org, x.demangled)[1] is x, x.demangled)

    # ---- the cache and the depfile
    def cache(self):
        cc = self.cc
        write("part.inc", ["    .word 1"])
        p = write("cached.s", ['#include "cached.h"', ".text", '.include "build/selftest/part.inc"'])
        write("cached.h", ["/* one */", "nop"])
        a = cc.compile(p)
        write("cached.h", ["/* two: only a comment */", "", "nop"])
        b = cc.compile(p)
        check("cache: hit after a change in a comment", not a.cached and b.cached and a.obj == b.obj, (a[1:3], b[1:3]))
        write("part.inc", ["    .word 2"])
        c = cc.compile(p)
        check("cache: an .include'd file belongs to the key", not c.cached and c.key != a.key)
        write("cached.h", ["break"])
        check("cache: a changed header compiles again", not cc.compile(p).cached)
        o, d = os.path.join(WORK, "x.o"), os.path.join(WORK, "x.d")
        e, out = self.cli(p, "-o", o, "--dep", d, tool="cc.py")
        dep = open(d).read() if os.path.exists(d) else ""
        check("depfile names the header and the .include'd file", e == 0 and os.path.exists(o) and "build/selftest/cached.h" in dep
              and "build/selftest/part.inc" in dep, out + dep)
        t = os.stat(o).st_mtime_ns
        self.cli(p, "-o", o, tool="cc.py")
        check("an unchanged object is not rewritten", os.stat(o).st_mtime_ns == t)
        write("bad.s", ["    frobnicate $1"])
        e, out = self.cli(os.path.join(WORK, "bad.s"), "-f", "main:0x100248", "--no-log")
        check("a compile error is reported", e == 2 and "COMPILE ERROR" in out and "frobnicate" in out, out)

    # ---- templates and variants
    def variants(self):
        name, (org, f, s) = next((n, x) for n, x in self.src.items() if x[0].name == "main")
        import variants as V
        k = next(i for i in range(5, len(s) - 2) if self.free(s[i], s[i + 1]))
        c = max(i for i, l in enumerate(s) if l.startswith("    jal "))
        assert k + 1 < c
        t = "\n".join(HEAD + ["//%% BASE"] + s[:k] + ["@{ORD}"] + s[k + 2:c] + ["@{EXTRA}"] + s[c:]
                      + ["//%% EXTRA and", "    andi $4,$4,255", "//%% EXTRA none", "", "//%%perm ORD", s[k + 1], s[k]])
        out, n, total = V.expand(t + "\n")
        check("variants.py: every combination", n == total == 4 and out.count("//== ") == 4, out)
        check("variants.py: capped", V.expand(t + "\n", cap=3)[1:] == (3, 4))
        p = write("v.s", [out])
        e, o = self.cli("--variants", p, "-f", name, "--image", org.name)
        check("try.py --variants: all scored, the best named", e == 0 and "best: 10_none" in o and o.count("MATCH") == 2
              and all(x in o for x in ("01_and", "10_and", "01_none")), o)
        base = write("unit.s", HEAD + s[:c] + ["    nop"] + s[c:] + ["/* after */"])
        p = write("v2.s", ["//== wrong"] + s[:k] + s[k + 1:] + ["//== broken", "    frobnicate", "//== right"] + s)
        e, o = self.cli(base, "--variants", p, "-f", name, "--image", org.name)
        check("try.py --variants: in place of the function in a unit", e == 0 and "best: right" in o and "ERROR" in o, o)
        sw, n, runs = V.sweep("//== a\nvoid f() {\n    a = 1;\n    b = 2;\n    c = a;\n    p->x = b;\n}\n")
        bad = [v for v in re.split(r"//== .*\n", sw)[1:] if v.index("a = 1") > v.index("c = a") or v.index("b = 2") > v.index("= b;")]
        check("variants.py --sweep: only legal orders", n == 5 and not bad, (n, bad))

    # ---- finding functions in C++ text
    def cplusplus(self):
        T = self.T
        src = ("""// cEm10::move() in a comment { \nstruct cEm10 { void move(int); int get() { return 1; } };
void cEm10::move(int); int x = f(cEm10::move(3));
void
cEm10::move(int a)
{ if (a) { g("}"); } }
cEm10::cEm10() : cEm(1), b(2) { h(); }
static int helper(int a, char *b) { return '{'; }
INCLUDE_ASM("asm/em10", setFindPL__5cEm10);
""")
        get = lambda n: [src[a:b] for a, b in T.spans(src, n)]
        check("C++: a member function is found", get("move__5cEm10i") == [src[src.index("void\n"):src.index("cEm10::cEm10")].rstrip("\n")], get("move__5cEm10i"))
        check("C++: a constructor with initializers", get("__5cEm10") == ["cEm10::cEm10() : cEm(1), b(2) { h(); }"], get("__5cEm10"))
        check("C++: a function inside its class", len(get("get__5cEm10")) == 1 and "return 1" in get("get__5cEm10")[0], get("get__5cEm10"))
        check("C++: a plain function", get("helper__FiPc") == ["static int helper(int a, char *b) { return '{'; }"], get("helper__FiPc"))
        n = T.substitute(src, "setFindPL__5cEm10", "NEW")
        check("C++: a version takes the place of INCLUDE_ASM", "NEW" in n and "INCLUDE_ASM" not in n)
        h = T.text_hash
        check("C++: the hash covers one function, not layout", h(src, ["helper__FiPc"]) == h(src.replace("h();", "k();").replace(
              "int a, char", "int a,  char"), ["helper__FiPc"]) != h(src.replace("'{'", "'}'"), ["helper__FiPc"]))

        # a unit with one function in C++ and one still in assembly, through the three-step profile
        main = [(n, x[1], x[2]) for n, x in self.src.items() if x[0].name == "main"]
        name, f, s = next(x for x in main if re.fullmatch(r"\w+::[a-z]\w*\([\w ,*]*\)", x[1].demangled))
        other = next(x[0] for x in main if x[0] != name)
        d = f.demangled
        cpp = lambda ops: "%s %s\n{\n    __fn(\"%s\");\n%s\n}\n" % ("void", d, name, "\n".join('    __op("%s");' % o.strip() for o in ops))
        ops = [l for l in s if l.startswith((" ", ".L"))]
        top = ("#define INCLUDE_ASM(d, f) { __fn(#f); __op(\".word 0x00DEC0DE\"); __op(\".word 0\"); }\n"
               "#ifndef UNIT\n#error the unit's flags are missing\n#endif\n")
        p = write("unit.cpp", [top + "INCLUDE_ASM(\"asm/x\", %s);\n" % other + cpp(ops)])
        e, o = self.cli(p, "--all")
        check("C++ unit: only what is C is compared", e == 0 and "1 of 1 functions match" in o, o)
        q = write("unit_v.cpp", ["//== worse\n" + cpp(ops[:-1] + ["andi $2,$2,1", ops[-1]]) + "//== right\n" + cpp(ops)])
        write("unit.cpp", [top + "INCLUDE_ASM(\"asm/x\", %s);\nINCLUDE_ASM(\"asm/x\", %s);\n" % (other, name)])
        e, o = self.cli(p, "--variants", q, "-f", name)
        check("C++ unit: versions in place of INCLUDE_ASM", e == 0 and "best: right" in o and "worse " in o and "ERROR" not in o, o)
        e, o = self.cli(p, "-f", other)
        check("C++ unit: a function still in assembly is not a match", e == 1 and "is not in the object" in o, o)
        write("unit.cpp", [top + "INCLUDE_ASM(\"asm/x\", %s);\n" % other + cpp(ops)])
        import progress as P
        done, bad, lost = P.collect({"units": [{"src": "build/selftest/unit.cpp", "images": ["main"]}]}, False, os.path.join(WORK, "p2.json"))
        check("C++ unit: progress counts it", list(done) == ["main:0x%x" % f.addr] and not bad and not lost, (done, bad, lost))

    # ---- INCLUDE_ASM in a file of main, and functions that the game does not have
    @staticmethod
    def assemble(name, lines):
        p, o = write(name + ".s", lines), os.path.join(WORK, name + ".o")
        subprocess.run(["mips-linux-gnu-as", "-EL", "-march=r5900", "-mabi=eabi", "-G0", "-no-pad-sections", "-I", "include", "-o", o, p],
                       cwd=ROOT, check=True)
        with open(o, "rb") as f:
            return f.read()

    @staticmethod
    def stub(n):
        return ".align 3\n.globl %s\n.type %s, @function\n%s:\n    .word 0x00DEC0DE\n    .word 0\n.size %s, 8" % (n, n, n, n)

    def fitted(self, u, body, partial, module=None):
        """tools/deadstrip.py on an object of this assembly -> (its .text, {address: name} of the relocations there)"""
        import deadstrip as D
        z = D.Elf(D.fit(self.assemble("ds", HEAD + body), u.info, lambda a, n: u.m.data[a - u.m.bias:a - u.m.bias + n], partial, module))
        at, lo = z.name.index(".text"), u.info["sections"][".text"][0]
        return bytes(z.body[at]), {lo + o: (i & 255, z.sym_name(z.syms[i >> 8])) for o, i in z.rels.get(at, [])}

    def deadstrip(self):
        """A file of main: as INCLUDE_ASM alone it becomes the game's code; a function that is written must be the game's."""
        import deadstrip as D
        import split
        split.split()
        org = self.org["main"]
        img = org.img

        def plain(f):                               # with calls, and without addresses that have no name
            rel = [org.target(a) for a in range(f[1], f[1] + f[2], 4) if img.reloc_at.get(a)]
            return f[2] < 0x200 and len(rel) > 1 and all(t and t[0] == "a" and org.at.get(t[1]) for t in rel) and img.func(f[1]).named
        u, k = next((u, k) for n, _ in split.units() if n not in ("crt0", "lib", "inline") for u in [split.Unit(n)]
                    for k, f in enumerate(u.info["functions"][:-1]) if k and len(u.info["functions"]) < 40 and plain(f))
        fs = u.info["functions"]
        lo, text = u.info["sections"][".text"][0], disassemble(img, img.func(fs[k][1]), self.sym(org))
        stubs = [self.stub(f[0]) for f in fs]
        written = stubs[:k] + [".align 3"] + text + stubs[k + 1:]
        i = next(i for i, l in enumerate(text) if re.match(r"    (addiu|daddu|lw|sw|sd) ", l))
        wrong = stubs[:k] + [".align 3"] + text[:i] + ["    addiu $2,$2,77"] + text[i + 1:] + stubs[k + 1:]
        for what, body in (("INCLUDE_ASM alone", stubs), ("one written function", written)):
            code, rel = self.fitted(u, body, True)
            off = [hex(a) for f in fs for a in range(f[1], f[1] + f[2], 4) if a not in rel and code[a - lo:a - lo + 4] != img.read(a, 4)]
            check("deadstrip.py --partial: the game's code, %s" % what, not off and len(code) == fs[-1][1] + fs[-1][2] - lo, off)
            check("deadstrip.py --partial: names stay for the linker, %s" % what, all(rel.values()) and bool(rel) == (body is written), rel)
        extra = ['.section ".gnu.linkonce.t.%s", "ax"' % "extra__Fv", self.stub("extra__Fv").replace(".globl", ".weak"), ".text"]
        for what, body, partial, want in (
                ("a wrong function", wrong, True, "differs from the game"),
                ("a missing function", stubs[:k] + stubs[k + 1:], True, "function %d of the file is %s in the game" % (k + 1, fs[k][0])),
                ("an inline function that the game does not have", stubs + extra, True, "does not have: extra__Fv"),
                ("a file that should be complete", stubs, False, " of the file " if u.info["inline"] else "INCLUDE_ASM in a file")):
            try:
                self.fitted(u, body, partial)
                check("deadstrip.py: %s is an error" % what, False)
            except D.Error as x:
                check("deadstrip.py: %s is an error" % what, want in str(x), x)

    # ---- INCLUDE_ASM in a module: the code with the relocations of the module's table
    def module_stubs(self):
        import deadstrip as D
        import modsplit
        import modbuild
        u = next(u for n in self.image.names()[1:] for u in (modsplit.Unit(n, x) for x, _ in modbuild.units(n))
                 if 4 <= len(u.info["functions"]) <= 20 and not u.info["functions"][0][0].startswith("func_")
                 and sum(bool(u.reloc(a)) for f in u.info["functions"] for a in range(f[1], f[1] + f[2], 4)) > 8)
        fs = u.info["functions"]
        names = [f[0] if not f[0].startswith("func_") else "static%d" % k for k, f in enumerate(fs)]
        build = lambda names: self.fitted(u, [self.stub(n) for n in names], True, u)        # noqa: E731
        (code, rel), lo = build(names), fs[0][1]
        want = {a: u.reloc(a)[:2] for f in fs for a in range(f[1], f[1] + f[2], 4) if u.reloc(a)}
        off = [a for f in fs for a in range(f[1], f[1] + f[2], 4) if a not in want and code[a - lo:a - lo + 4] != u.m.read(a, 4)]
        check("deadstrip.py --module: the module's code", not off, off)
        check("deadstrip.py --module: its relocations", len(want) > 8 and rel == want, (rel, want))
        for bad, text in ((names[:-1], "function %d of the file" % len(names)), (["other__Fv"] + names[1:], "function 1 of the file is " + names[0])):
            try:
                build(bad)
                check("deadstrip.py --module: a wrong function is an error", False)
            except D.Error as x:
                check("deadstrip.py --module: a wrong function is an error", text in str(x), x)

    # ---- names that do not exist, and near-copies written from a function that matches
    def names_and_sisters(self):
        import nearest as N
        import similar
        import store
        import types
        org = self.org["main"]
        one = next(f for f in org.img.funcs[300:] if f.named and re.fullmatch(r"\w+::[a-z]\w{8,}\(\)", f.demangled)
                   and sum(g.demangled.lower() == f.demangled.lower() for g in org.img.funcs) == 1)
        short = one.demangled[:-2]
        near = lambda x, **k: [g[0] for g in N.function(x, **k)]                   # noqa: E731
        for what, x in (("a letter left out", short[:-3] + short[-2:]), ("two letters exchanged", short[:-4] + short[-3] + short[-4] + short[-2:]),
                        ("another case", short.split("::")[0] + "::" + short.split("::")[1].upper())):
            check("nearest.py: %s: %s" % (what, x), one.name in near(x), near(x))
        x = "main:0x%x" % (one.addr + 4)
        check("nearest.py: an address inside a function", N.function(x)[0][0] == one.ref, N.function(x))
        e, o = self.cli("main:" + short[:-1], tool="card.py")
        check("card.py: an unknown function: three real names", e == 1 and "did you mean" in o and one.name in o and o.count("\n") == 4, o)
        put(ROOT, "build/selftest/unit.h", "enum { STATE_WALK, STATE_RUN };\nclass cBase {\n    int m_life;\n};\nclass cOne : public cBase {\n    int m_state;\n};\n")
        text = ("x.cpp:5: `struct cOne' has no member named `m_stat'\nx.cpp:6: `STATE_WLK' undeclared (first use this function)\n"
                "x.cpp:7: `struct cOne' has no member named `m_lif'\n")
        got = N.explain(text, "build/selftest/unit.h")
        check("nearest.py: members, those of the base too, and constants in the errors of the compiler",
              [g.split("did you mean ")[1].split()[0] for g in got] == ["m_state", "STATE_WALK", "m_life"], got)
        # a match of one working copy is seen in the others
        res = types.SimpleNamespace(match=True, name=one.name, addr=one.addr)
        body = "void %s()\n{\n    done();\n}\n" % short
        self.T.share("src/x.cpp", "int a;\n\n" + body + "int b;\n", res, "main")
        self.T.share("src/x.cpp", body, types.SimpleNamespace(match=False, name="other", addr=1), "main")
        store.matches.cache_clear()
        far = similar.shared()
        check("try.py, similar.py: the text of a match is shared, that of a miss is not", [d["text"] for d in far.values()] == [body]
              and list(far) == [similar.first_copy(one)] and not similar.shared(set(far)), far)
        import image
        import sisters as S
        org = types.SimpleNamespace(img=None)
        facts, S.facts = S.facts, lambda o, f: f.facts
        ops, similar.opstring = similar.opstring, lambda i, f: "x" * len(f.facts)
        S.FILES[:] = []
        try:
            a, b = (types.SimpleNamespace(name=n, facts=f) for n, f in (
                ("open__5cDoori", [{"int": 3}, {"name": "play__4cSndi"}, {"int": 7}, {"int": 7}, {"float": 0x3F800000}, {"string": "door"}]),
                ("shut__5cGatei", [{"int": 3}, {"name": "stop__4cSndi"}, {"int": 8}, {"int": 9}, {"float": 0x40200000}, {"string": "gate"}])))
            t = 'void cDoor::open(int a) { /* 7 door */ snd.play(3); f(7, 1.0f); g(0x7, "door"); }'
            got = S.candidates(t, org, a, org, b, a.name, "", ("", ""))
        finally:
            S.facts, similar.opstring = facts, ops
        check("sisters.py: names, numbers one after the other, floats and strings",
              got[0] == 'void cGate::shut(int a) { /* 7 door */ snd.stop(3); f(8, 2.5f); g(0x9, "gate"); }', got)
        # and with the real compiler: one sample gives the others, by a number, by members, by another class of parameter. The near-copies are
        # named here (--only), so it does not matter which of them the project has finished; that they are found is checked by itself.
        env = {k: v for k, v in os.environ.items() if k not in ("CC_CONFIG", "CC_CACHE")}
        index = similar.index()
        groups = [{index["fs"][j][0] for _, j in g} for _, g in similar.clusters(index, 0.85)]
        ref = lambda n: similar.first_copy(image.find(n))                               # noqa: E731
        for f, others in (("cFILTER::ReqBlurEffRevSpread", ["cFILTER::ReqBlurEff" + x for x in ("Spread", "Right", "Left")]),
                          ("cRoot::getPoint", ["cRoot::getBlockJump"]), ("cRoot::isExistPoint", ["cRoot::isExistBlockJump"])):
            group = next((g for g in groups if ref(f) in g), set())
            check("similar.py: the near-copies of %s are found" % f, {ref(x) for x in others} <= group, group)
            r = subprocess.run([sys.executable, "tools/sisters.py", f, "--src", "tools/compiler_samples/%s.cpp" % f.split("::")[0], "--only", ",".join(others)],
                               cwd=ROOT, env=env, capture_output=True, text=True)
            got = {x.split()[1] for x in r.stdout.split("\n") if x.startswith("MATCH ")}
            check("sisters.py: %s gives %d others" % (f, len(others)), got == {ref(x) for x in others}, r.stdout + r.stderr)

    # ---- the compiler search
    def bakeoff(self):
        d = os.path.join(WORK, "samples")
        os.makedirs(d)
        n = [x for x in self.src.items() if x[1][0].name == "main"][:3]
        for k, (name, (org, f, s)) in enumerate(n):
            c = next(i for i, l in enumerate(s) if l.startswith("    jal "))
            write("samples/s%d.s" % k, ["/*@ main:0x%x */" % f.addr] + HEAD + s[:c]
                  + (["#ifdef WORSE", "    nop", "#endif"] if k else []) + s[c:])
        e, o = self.cli(d, "--profile", "selftest", "--grid", "-DWORSE|-DBETTER|-DTHIRD", tool="bakeoff.py")
        rows = [l.split() for l in o.split("\n") if re.match(r"\s+\d+ ", l)]
        check("bakeoff.py: ranking", e == 0 and len(rows) == 2 and rows[0][1] == "3/3" and rows[0][-1] == "-DBETTER"
              and "= selftest  -DTHIRD" in o and rows[1][1] == "1/3" and rows[1][-1] == "-DWORSE", o)
        check("bakeoff.py: what tells two candidates apart", "s1.s" in o and "s2.s" in o and "s0.s" not in o, o)

    # ---- the count
    def progress(self):
        import progress as P
        main, em = ([(n, x[1]) for n, x in self.src.items() if x[0].name == i] for i in ("main", MODULE))
        rows = [dict(image=i, addr="0x%x" % f.addr, size=str(f.size), name=n, unit="u", kind="game", dup_of="")
                for i, fs in (("main", main), (MODULE, em)) for n, f in fs]
        rows += [dict(rows[0], addr="0x1", dup_of="main:" + rows[0]["addr"]), dict(rows[1], addr="0x2", kind="lib"),
                 dict(rows[1], addr="0x3")]
        man = {"units": [{"src": "build/selftest/same_main.s", "images": ["main"]},
                         {"src": "build/selftest/same_%s.s" % MODULE, "images": [MODULE]}]}
        memo = os.path.join(WORK, "progress.json")
        for again in (0, 1):
            done, bad, lost = P.collect(man, True, memo)
            t, units = P.count(rows, done)
            size = sum(int(r["size"]) for r in rows[:10])
            want = "progress: %.3f%% of game code in matching C (%s / %s bytes; 10 / 11 functions)" % (
                100.0 * size / (size + int(rows[1]["size"])), format(size, ","), format(size + int(rows[1]["size"]), ","))
            check("progress.py: the line%s" % (" from its cache" if again else ""), P.line(t) == want and not bad and not lost, (P.line(t), want, bad, lost))
        check("progress.py: assembly never counts", P.collect(man, False, memo)[0] == {})
        man["units"][0]["src"] = "build/selftest/broken.s"
        write("broken.s", HEAD + self.src[main[0][0]][2] + [l if "jal" not in l else "    nop" for l in self.src[main[1][0]][2]])
        done, bad, lost = P.collect(man, True, memo)
        check("progress.py: a C function that does not match is an error", len(bad) == 1 and main[1][0] in bad[0] and len(done) == 6, bad)
        self.not_compared(P, rows, main[1])
        old, P.VECTOR = P.VECTOR, write("vector.csv", ["image,addr,unit,name", "main,%s,u,x" % rows[0]["addr"]])
        c, v = P.split_vector(rows)
        P.VECTOR = old
        done = {P.ref(r["image"], r["addr"]) for r in rows}
        n, m = P.count(c, done)[0], P.count(v, done)[0]
        check("progress.py: a function of the vector list counts apart only", len(v) == 1 and [a + b for a, b in zip(n, m)] == P.count(rows, done)[0]
              and P.apart(m).startswith("apart: 1 / 1 "), (n, m))
        import progress_svg as S
        check("progress_svg.py: reads both lines of progress.py", S.parse(P.line(n)) == list(n) and S.parse_apart(P.apart(m)) == [m[2], m[3], m[0], m[1]],
              (P.line(n), P.apart(m)))

    def not_compared(self, P, rows, one):
        """A static function that config/symbols.csv does not name is an error that says which line to add."""
        import io
        from contextlib import redirect_stderr, redirect_stdout
        name, f = one
        src = "build/selftest/static.s"
        text = [re.sub(r"\b%s\b" % re.escape(name), "hidden", l) for l in self.src[name][2] if not l.startswith(".globl")]
        write("static.s", HEAD + text)
        write("manifest.json", [json.dumps({"units": [{"src": src, "images": ["main"]}]})])
        objcmp, unit_range, memo = self.objcmp, P.unit_range, os.path.join(WORK, "static.json")
        names = objcmp.project_names()
        given = names["main"][:]
        line_ = "main,0x%x,hidden" % f.addr

        def count(*more):
            """-> (the result of collect(), the exit code of the script, what it prints)"""
            names["main"][:] = given + list(more)
            self.T._ORG.clear()
            if os.path.exists(memo):
                os.remove(memo)
            shutil.rmtree(os.environ["RESULT_STORE"], ignore_errors=True)
            got = P.collect({"units": [{"src": src, "images": ["main"]}]}, True, memo)
            keep, argv, out = (P.MANIFEST, P.collect), sys.argv, io.StringIO()
            P.MANIFEST, P.collect, sys.argv = os.path.join(WORK, "manifest.json"), lambda m: got, ["progress.py"]
            try:
                with redirect_stderr(out), redirect_stdout(out):
                    code = P.main()
            finally:
                (P.MANIFEST, P.collect), sys.argv = keep, argv
            return got, code, out.getvalue()
        P.unit_range = lambda s: (f.addr, f.addr + f.size) if s == src else unit_range(s)
        try:
            (done, bad, lost), code, out = count()
            check("progress.py: a static function that is not compared", not done and not bad and len(lost) == 1 and lost[0].endswith("config/symbols.csv:  " + line_), (done, bad, lost))
            check("progress.py: that is an error", code == 1 and "C, but not compared: " in out and line_ in out, (code, out))
            (done, bad, lost), code, out = count((f.addr, "hidden"))
            check("progress.py: with its line it is compared", list(done) == [P.ref("main", f.addr)] and not bad and not lost and code == 0, (done, bad, lost, code))
            (done, bad, lost), code, out = count((f.addr, "hidden"), (f.addr + 0x10000, "hidden"))
            check("progress.py: two files with a static function of the same name", list(done) == [P.ref("main", f.addr)] and not bad and not lost, (done, bad, lost))
            k = next(k for k, l in enumerate(text) if re.search(r"\bjal\b", l))
            write("static.s", HEAD + text[:k] + ["    nop"] + text[k + 1:])
            (done, bad, lost), code, out = count((f.addr, "hidden"))
            check("progress.py: a wrong static function", not done and len(bad) == 1 and "hidden" in bad[0] and code == 1, (done, bad, lost, code))
        finally:
            P.unit_range = unit_range
            names["main"][:] = given
            self.T._ORG.clear()

        # which function it is: by the neighbours, or all that it can be
        class Game:
            def resolve(self, n):
                return {"a": 0x100, "asm": 0x140, "z": 0x200}.get(n)
        import types
        org = Game()
        org.img = types.SimpleNamespace(funcs=[types.SimpleNamespace(addr=x, size=16) for x in (0xF0, 0x100, 0x120, 0x130, 0x140, 0x150, 0x200, 0x300)])
        res = [types.SimpleNamespace(name=n, addr=x) for n, x in (("a", 0x100), ("z", 0x200))]

        def names_for(order, static):
            at = {n: (1, 16 * k, 16) for k, n in enumerate(order)}
            obj = types.SimpleNamespace(marks={"asm": at.pop("asm")}, funcs=at, syms=[(n, 0, 16, 2, int(n not in static), 1) for n in order])
            return P.not_compared(obj, org, res, 0x100, 0x300)
        got = names_for(["a", "s1", "inline", "s2", "asm", "s3", "z"], ("s1", "s2", "s3"))
        check("progress.py: static functions by their neighbours", len(got) == 3 and all(g.endswith("  main,%s" % w) for g, w in zip(got, ("0x120,s1", "0x130,s2", "0x150,s3"))), got)
        got = names_for(["a", "s1", "s2", "s4", "asm", "z"], ("s1", "s2", "s4"))
        check("progress.py: static functions that cannot be told apart", len(got) == 3 and all("one of these" in g and "s1 s2 s4" in g for g in got), got)

    def ordinary(self, R, listed):
        """The helpers with ordinary instructions: exactly the text of the list, in its file. Tested with one that is made up here,
        and with every one that the list has."""
        sample = {"HALF": ("include/vu0x.h", 'asm("lwc1 $f4, 0(%1)\\n"\n "mul.s $f4, $f4, $f4\\n"\n "swc1 $f4, 4(%0)" : : "r"(a), "r"(b) : "$f4", "memory")')}
        real, R.ORDINARY = R.ORDINARY, {**sample, **R.ORDINARY}
        for name, (rel, stmt) in sorted(R.ORDINARY.items()):
            made = "#define %s(x) %s\n" if name == "MAKE_ABS" else "inline void %s(int p)\n{\n    %s;\n}\n"
            text = made % (name, stmt)
            other = "include/vu0y.h"
            cases = [("the text of the list", rel, text, ""),
                     ("one changed operand", rel, re.sub(r'(%\d|\$f?\d+), ', "$2, ", text, count=1), "another text"),
                     ("one more instruction", rel, text.replace('" :', '\\naddu $2, $3, $4" :', 1), "another text"),
                     ("other constraints", rel, text.replace(' : "', ' : "m"(q), "', 1), "another text"),
                     ("another name", rel, text.replace(name, "Another"), ""),
                     ("another header", other, text, ""),
                     ("a source file", "src/u.cpp", text, "")]
            if name != "MAKE_ABS":
                cases += [("not inline", rel, text.replace("inline ", ""), "not an inline"),
                          ("a second statement", rel, text.replace(";\n}", ";\n    %s;\n}" % stmt), "a second asm")]
            else:
                cases += [("a macro with more", rel, text.replace("(x) asm", "(x) y; asm"), "outside"),
                          ("a macro with more behind", rel, text.replace("\n", "; y\n"), "outside")]
            if name in real:
                with open(os.path.join(ROOT, rel), encoding="utf-8") as f:
                    t = f.read()
                i = t.index("#define %s(" % name if name == "MAKE_ABS" else " %s(" % name)
                cases.append(("the header's text", rel, t[t.rindex("\n", 0, i) + 1:t.index("\n" if name == "MAKE_ABS" else "\n}\n", i) + 3], ""))
            for what, r, t, want in cases:
                got = list(R.check_asm(r, t, listed))
                ok = not got if what.startswith("the ") else len(got) >= 1 and any(want in g for g in got)
                check("check_rules.py: %s, %s" % (name, what), ok, got)
        rel, stmt = sample["HALF"]
        text = "inline void HALF(int p)\n{\n    %s;\n}\n" % stmt
        for a, b in ((' : "$f4", "memory"', ' : "memory"'), (', "memory"', ""), ("asm(", "asm volatile("), ("4(%0)", "8(%0)"),
                     ('"r"(a), "r"(b)', '"r"(b), "r"(a)'), ("mul.s", "add.s")):
            got = list(R.check_asm(rel, text.replace(a, b, 1), listed))
            check("check_rules.py: a helper with %s for %s" % (b or "nothing", a), a in text and len(got) == 1 and "another text" in got[0], got)
        R.ORDINARY = real

    def whole(self, R, listed):
        """The functions of WHOLE: by name, in their file, with exactly the text of the source. Every one of them, as it stands in src/."""
        for name, (rel, _) in sorted(R.WHOLE.items()):
            with open(os.path.join(ROOT, rel), encoding="utf-8") as f:
                t = f.read()
            _, a, _, e = next(d for d in R.functions(R.blank(t)) if d[0] == name)
            text = t[a:e + 1].lstrip()
            k = text.index("__asm__")
            stmt = text[k:text.index(");", k) + 2]
            for what, r, x, want in (
                    ("the text of the source", rel, text, ""),
                    ("other white space", rel, text.replace("\n    ", "\n\t"), ""),
                    ("one changed register", rel, re.sub(r"\$vf[1-9]\b", "$vf31", text, count=1), "another text"),
                    ("one more instruction", rel, text.replace('__asm__ volatile("', '__asm__ volatile("addu $2, $3, $4\\n"\n"', 1), "another text"),
                    ("one instruction less", rel, re.sub(r'(volatile\()"[^"]*"\s*', r"\1", text, count=1), "another text"),
                    ("another clobber", rel, text.replace(");", ', "memory");', 1), "another text"),
                    ("without volatile", rel, text.replace(" volatile", "", 1), "another text"),
                    ("a name that is not listed", rel, text.replace(name + "(", "Another("), "include/vu0"),
                    ("another file", "src/u.cpp", text, "include/vu0"),
                    ("a file of the modules with the same name", rel.replace("src/", "src/modules/"), text, "include/vu0"),
                    ("a header", "include/x.h", text, "include/vu0"),
                    ("a second statement", rel, text.replace(stmt, stmt + "\n    " + stmt), "one asm block"),
                    ("control flow around it", rel, text.replace("__asm__", "if (gX) __asm__", 1), "one asm block")):
                got = list(R.check_asm(r, x, listed))
                ok = not got if not want else len(got) >= 1 and any(want in g for g in got)
                check("check_rules.py: %s of WHOLE, %s" % (name, what), ok and (what.startswith("the text") or x != text or r != rel), got)
        with open(os.path.join(ROOT, "config", "functions.csv"), newline="", encoding="utf-8") as f:
            rows = list(csv.DictReader(f))
        got = list(R.check_whole(rows))
        check("check_rules.py: WHOLE is in the game", not got, got)
        real, R.WHOLE = R.WHOLE, {**R.WHOLE, "Nothing": ("src/caplib.cpp", ""), "capVu0Acos": ("src/main.cpp", "")}
        got = list(R.check_whole(rows))
        R.WHOLE = real
        check("check_rules.py: a name of WHOLE that the game does not have, or not in that file", len(got) == 2 and "Nothing" in got[0] and "capVu0Acos" in got[1], got)
        import progress as P
        c, v = P.split_vector(rows)
        check("progress.py: each function of the two lists counts apart, once", len(v) == len(R.vector_list()) + len(R.WHOLE) and len(c) + len(v) == len(rows)
              and not any(R.is_whole(r) for r in c) and all(r["kind"] == "game" and not r["dup_of"] for r in v), (len(c), [r["name"] for r in v]))

    def made(self):
        """classes.py: the size of an object whose constructor stands in the code of the function that makes it."""
        import classes
        import classflow as cf
        import demangle
        import image
        img = image.load("main")
        f = next(f for f in img.funcs if f.name == "init1__5cRoom")
        cf.K = K = cf.Known()
        K.vptr = {"cEmGroupInfo": 0x998}
        facts = {k: {} for k in cf.FACTS}
        cf.Walk(img, f, facts).run()
        got = classes.made(facts, K, demangle)
        check("classes.py: the size given to operator new, without a call of the constructor", list(got.get("cEmGroupInfo", ())) == [0x9A0], got)

    def unused_static(self):
        """check_rules.in_game(): a static function without a user is right only when the comparison finds it at its own place,
        in every module that has the file."""
        import types
        import check_rules as R
        T = self.T
        old = {n: getattr(T, n) for n in ("module_file", "build", "places", "evaluate")}
        at = {"task__Fv": 0x100, "other__Fi": 0x140}
        result = lambda **k: types.SimpleNamespace(**{**dict(match=True, addr=0x100), **k})
        for what, name, images, where, res, want in (
                ("right", "task", ["a", "b"], at, {}, True), ("a wrong one", "task", ["a"], at, {"a": result(match=False)}, False),
                ("wrong in the second module", "task", ["a", "b"], at, {"b": result(match=False)}, False),
                ("at another place", "task", ["a"], at, {"a": result(addr=0x140)}, False), ("one too many in the file", "task", ["a"], {}, {}, False),
                ("a name that is not there", "nothing", ["a"], at, {}, False), ("a file of no module", "task", [], at, {}, False)):
            T.module_file = lambda p, images=images: images
            T.build = lambda *k: (None, None)
            T.places = lambda *k, where=where, **kk: where
            T.evaluate = lambda p, ours, im, home=None, res=res: (None, [res.get(im, result())], [], [])
            try:
                got = R.in_game("src/modules/x.cpp", name)
            finally:
                for n, f in old.items():
                    setattr(T, n, f)
            check("check_rules.py: a static function without a user, compared: " + what, got is want, got)

    # ---- where asm may stand
    def rules(self):
        import check_rules as R
        good = 'asm("lqc2 vf20, %1\\n"\n "vadd.xyz vf22, vf20, vf21x\\n"\n "sqc2 vf22, 0x10(%0)" : : "r"(a), "m"(*b) : "memory");'
        inl = "extern \"C\" {\ninline void F(Vec *a, const Vec *b)\n{\n    %s\n}\n}\n"
        fun = "f32 cX::Whole(Vec *a, Vec *b) const\n{\n    f32 r;\n    %s\n    return r;\n}\n"
        listed = {("u", "Whole")}
        for what, rel, text, want in (
                ("helper", "include/vu0x.h", inl % good, ""),
                ("helper that is not inline", "include/vu0x.h", (inl % good).replace("inline ", ""), "not an inline"),
                ("helper in another header", "include/x.h", inl % good, "include/vu0"),
                ("whole function of the list", "src/u.cpp", fun % good, ""),
                ("whole function not in the list", "src/v.cpp", fun % good, "include/vu0"),
                ("two blocks", "src/u.cpp", fun % (good + good), "one asm block"),
                ("control flow around it", "src/u.cpp", fun % ("if (a) " + good), "one asm block"),
                ("block in ordinary code", "src/u.cpp", "void G()\n{\n    int i = 0;\n    %s\n}\n" % good, "include/vu0"),
                ("outside of a function", "src/u.cpp", 'asm("vnop");\n', "outside"),
                ("ordinary instruction", "include/vu0x.h", inl % good.replace("vadd.xyz vf22, vf20, vf21x", "addu $2, $3, $4"), "is not a vector"),
                ("pointer moved on", "include/vu0x.h", inl % good.replace("vadd.xyz vf22, vf20, vf21x", "addiu %0, %0, 16"), ""),
                ("addition", "include/vu0x.h", inl % good.replace("vadd.xyz vf22, vf20, vf21x", "addiu %0, %0, 4"), "is not a vector"),
                ("call", "include/vu0x.h", inl % good.replace("vadd.xyz vf22, vf20, vf21x", "jal F"), "is not a vector"),
                ("symbol", "include/vu0x.h", inl % good.replace("0x10(%0)", "%lo(gX)(%0)"), "operand"),
                ("directive", "include/vu0x.h", inl % good.replace("vadd.xyz", ".set noreorder; vadd.xyz"), "is not a vector"),
                ("nothing for the vector unit", "include/vu0x.h", inl % 'asm("lq $8, 0(%0)\\n sq $8, 0(%1)" : : "r"(a), "r"(b));', "can produce"),
                ("comment and string", "src/u.cpp", '/* asm("x") */ const char *s = "asm(1)";\n', "")):
            got = list(R.check_asm(rel, text, listed))
            check("check_rules.py: " + what, (not got) if not want else (len(got) >= 1 and any(want in g for g in got)), got)
        real, R.CONTROL = R.CONTROL, {"WaitDma": "bc0t 1f; 0:; nop; nop; nop; nop; bc0f 0b; nop; 1:"}
        dma = "inline void WaitDma()\n{\n    asm volatile(\"bc0t 1f\\n\"\n \"0:\\nnop\\nnop\\nnop\\nnop\\nbc0f 0b\\nnop\\n1:\");\n}\n"
        for what, rel, text, want in (
                ("control function", "include/eectrl.h", dma, ""),
                ("control function with clobbers", "include/eectrl.h", dma.replace('1:"', '1:" : : : "$2", "$6"'), ""),
                ("control function in another header", "include/x.h", dma, "include/vu0"),
                ("control function in a source file", "src/u.cpp", dma, "include/vu0"),
                ("control function in a vector header", "include/vu0x.h", dma, "is not a vector"),
                ("control function that is not inline", "include/eectrl.h", dma.replace("inline ", ""), "not an inline"),
                ("control function with one more instruction", "include/eectrl.h", dma.replace("bc0f 0b", "bc0f 0b\\naddu $2, $3, $4"), "other instructions"),
                ("control function with an operand", "include/eectrl.h", dma.replace('1:"', '1:" : : "r"(p)'), "other instructions"),
                ("unknown control function", "include/eectrl.h", dma.replace("WaitDma", "Wait"), "not one of"),
                ("vector block in the control header", "include/eectrl.h", inl % good, "not one of")):
            got = list(R.check_asm(rel, text, listed))
            check("check_rules.py: " + what, (not got) if not want else (len(got) >= 1 and any(want in g for g in got)), got)
        R.CONTROL = real
        self.ordinary(R, listed)
        self.whole(R, listed)
        both = "#define M(x) y(x)\n" + inl % good
        got = list(R.check_asm("include/vu0x.h", both, listed)) + list(R.check_asm("include/vu0x.h", both.replace("inline ", ""), listed))
        check("check_rules.py: a macro in front of a helper", len(got) == 1 and "asm in F, which is not" in got[0], got)
        main = self.src[next(n for n, x in self.src.items() if x[0].name == "main")][1]
        got = list(R.check_list([dict(image="main", addr="0x%x" % main.addr, unit="u", name=main.name)]))
        check("check_rules.py: ordinary code on the list", len(got) == 1 and "ordinary" in got[0], got)
        got = list(R.check_list(R.vector_list()))
        check("check_rules.py: the list", not got, got)
        # notes about the work in a comment
        for c in ("Next idea: the value in a variable of its own", "the game stores the kind first, ours after it", "not tried: a loop", "97.3%, order only",
                  "91 %, 116 of 116", "p gets $s2", "the game has 42 instructions here", "the permuter finds nothing", "parked"):
            check("check_rules.py: the comment `%s`" % c, R.PROCESS.search("/* %s */" % c))
        for c in ("The polygon that was hit the last time is tried first.", "the game has no else here", "50% of the damage", "20%, 40% and 60% of the life", "The game loads the next room.",
                  "in the order of the buttons only", "colours, hours and yours", "FAKE: the compiler makes one address of the three",
                  "the GS register ALPHA for it", "$ in a name"):
            check("check_rules.py: the ordinary comment `%s`" % c, not R.PROCESS.search("/* %s */" % c), R.PROCESS.search("/* %s */" % c))
        # functions that the game does not have
        names = ["Kept__Fi", "Turn__2cXi", "__2cX", "Turn__C2cYi", "plain"]
        body = "(int a)\n{\n    return;\n}\n"
        guess = "/* What it does.\n   GUESS: the game removed this function; known is only its text. */\n"
        for what, rel, text, want, waits in (
                ("a function of the game", "src/u.cpp", "void Kept" + body, "", 0),
                ("a member and a constructor of the game", "src/u.cpp", "void cX::Turn" + body + "cX::cX" + body + "void cY::Turn" + body.replace(")", ") const", 1), "", 0),
                ("a removed function", "src/u.cpp", "void Gone" + body, "symbol table", 0),
                ("a removed function in C", "src/u.c", "void Gone" + body, "symbol table", 0),
                ("a removed member with the name of another class's", "src/u.cpp", "void cZ::Turn" + body, "symbol table", 0),
                ("a removed member with the name of a function", "src/u.cpp", "void cX::Kept" + body, "symbol table", 0),
                ("a removed function with its mark", "src/u.cpp", guess + "void Gone" + body, "", 0),
                ("the mark of the function before", "src/u.cpp", guess + "void Gone" + body + "void Gone2" + body, "Gone2", 0),
                ("a function of a module", "src/modules/u.cpp", "void Gone" + body, "", 0),
                ("a static function with a user", "src/u.cpp", "static void own" + body + "void Kept(int a)\n{\n    own(a);\n}\n", "", 0),
                ("a static function declared first", "src/u.cpp", "static void own(int a);\nvoid Kept(int a)\n{\n    own(a);\n}\nvoid own" + body, "", 0),
                ("a static function without a user", "src/u.cpp", "static void own" + body, "nothing in the source uses it", 0),
                ("the same in a module", "src/modules/u.cpp", "static void own" + body, "nothing in the source uses it", 0),
                ("the same with its mark", "src/modules/u.cpp", guess + "static void own" + body, "", 0),
                ("the same in a file that is not complete", "src/u.cpp", "static void own" + body + "INCLUDE_ASM(Kept__Fi);\n", "", 1),
                ("an inline function of a header without a user", "include/u.h", "inline void own" + body, "", 1),
                ("an inline function of a class", "include/u.h", "class cX {\n    void own" + body + "};\n", "", 0),
                ("a name only in a comment", "src/u.cpp", "static void own" + body + "/* own */\n", "nothing in the source uses it", 0)):
            got, wait = R.invented({rel: text}, names)
            ok = (not got if not want else len(got) == 1 and want in got[0]) and len(wait) == waits
            check("check_rules.py: " + what, ok, (got, wait))
        # a static function without a user whose code the game has: only the comparison shows it
        own, asked = "static void own" + body, []

        def shown(ok):
            return lambda p, n: asked.append((p, n)) or ok
        for what, rel, text, ok, want, ask in (
                ("a static function without a user that the game has", "src/modules/u.cpp", own, True, 0, 1),
                ("the same when the comparison does not show it", "src/modules/u.cpp", own, False, 1, 1),
                ("the same in main, where the linker removes it", "src/u.cpp", own, True, 1, 0),
                ("the same as an inline function", "src/modules/u.cpp", own.replace("static", "static inline"), True, 1, 0),
                ("a text that claims it", "src/modules/u.cpp", "/* The game has this function, MATCH. */\n" + own, False, 1, 1)):
            del asked[:]
            got, wait = R.invented({rel: text}, names, shown(ok))
            check("check_rules.py: " + what, len(got) == want and not wait and asked == [("src/modules/u.cpp", "own")] * ask, (got, wait, asked))
        self.unused_static()
        self.made()
        # check_headers.py: a comment over several lines is no code, and the member in front of it counts
        H = importlib.import_module("check_headers")
        got = H.read("struct A\n{\n    u16 time; /* 0x6C: until MODE_NORMAL;\n                 no effect; */\n    int a[2]; /* 0x70 */\n    /* size 0x78 or more */\n};\n")
        check("check_headers.py: a comment over several lines", [(c.name, c.members, c.size) for c in got] == [
            ("A", [("time", 0x6C, 3), ("a", 0x70, 5)], (0x78, True))], [(c.name, c.members, c.size) for c in got])
        got, wait = R.invented({"src/u.cpp": "void Gone" + body}, None)
        check("check_rules.py: removed functions without the game's files", not got and not wait, (got, wait))


if __name__ == "__main__":
    sys.exit(main())
