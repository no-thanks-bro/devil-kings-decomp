#!/usr/bin/env python3
"""The game's assembler: runs SN's ps2eeas and makes up for the one difference to the game's own copy.

    tools/dk.sh python3 tools/ps2as.py PS2EEAS.EXE [ps2eeas options] -o OUT.o IN.s

tools/cc.py calls it as the last step of a compile.

1. Short loops. The R5900 needs a minimum length for a loop, and the assembler fills up shorter ones
   with nops in front of the branch. The game's assembler fills up to 6 instructions (delay slot
   included: over 900 loops of exactly 6 in the game, none shorter, none filled to 7), the one we
   have (1.9.25) up to 7. Every loop that got one nop too many is written again with one less, its
   branch as a word, so that the assembler does not lengthen it a second time.
2. Names. The compiler ends the names of a file's static constructor and destructor functions with
   random letters (`_GLOBAL_$I$D__muhon_prog_main.cppfEcaaa`). They get the game's own name when
   config/functions.csv has one for this source file, otherwise the name without the letters. The function
   that both call has the same name in every file: it gets the file's name behind it,
   `__static_initialization_and_destruction_0$map_obj`, as in config/symbols.csv. The namespace without a name
   (`_GLOBAL_$N$D__muhon_prog_pad.cppZubaaa`) is part of the names in it and gets the
   game's own name too (for a variable: a line in config/symbols.csv).
3. The global pointer. The assembler takes gp as 0x4000 behind the start of the object's small data (.reginfo) and
   writes its gp-relative fields for that. They are written again for gp = 0: then a field holds the
   plain offset, as in the other kinds of relocations.

The assembler reads its source file with an overlapped read, which wibo 1.2.0 gives to a thread of its own.
wibo stores the result of such a read without the lock that the waiting side holds. Now and then, mostly
when the PC is busy, the end of the read is therefore missed and the assembler waits forever, or it sees the end
before the size and says "Could not read file". When wibo cannot open what its threads need, it reads the
file directly, and nothing can be missed: run() allows only as many open files as the assembler itself needs.
"""
import csv
import functools
import os
import re
import resource
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
MIN = 6                                                   # instructions of the shortest loop
OP = {"beq": 4, "bne": 5, "beql": 20, "bnel": 21, "blez": 6, "bgtz": 7, "blezl": 22, "bgtzl": 23}
RI = {"bltz": 0, "bgez": 1, "bltzl": 2, "bgezl": 3}
FILES = 4                                                 # stdin, stdout, stderr and one file at a time
C1 = {"bc1f": 0, "bc1t": 1, "bc1fl": 2, "bc1tl": 3}
C0 = {"bc0f": 0, "bc0t": 1, "bc0fl": 2, "bc0tl": 3}
BRANCH = re.compile(r"^\s*(b|beqz|bnez|beqzl|bnezl|%s)\s+(\S.*?)\s*(#.*)?$" % "|".join([*OP, *RI, *C1, *C0]))
CTOR = re.compile(r"(_GLOBAL_\$([IDF])\$\d?[\w.$]*?([^_./\\]\w*\.(?:cpp|cc|c|C)))[A-Za-z0-9]{6}(?![\w.$])")

SPACE = re.compile(r"(?<=\D)\d+_GLOBAL_\$N\$[\w.$]*?\.cpp[A-Za-z0-9]{6}")


@functools.lru_cache(None)
def ctor_names():
    """{(I or D, source file name): the game's name}"""
    out = {}
    with open(os.path.join(ROOT, "config", "functions.csv"), encoding="utf-8") as f:
        for r in csv.reader(f):
            m = len(r) > 3 and re.match(r"_GLOBAL_\$([ID])\$D__muhon_prog_(.*\.cpp)\w{6}$", r[3])
            if m:
                out[m[1], m[2]] = r[3]
    return out


def names_of(stem):
    """The game's names of the two functions of a source file, which can stand in a folder (CSE/Cse.cpp: CSE_Cse.cpp)."""
    every = ctor_names()
    return [every.get((k, stem + ".cpp")) or next((n for (i, f), n in every.items() if i == k and f.endswith("_" + stem + ".cpp")), "") for k in "ID"]


@functools.lru_cache(None)
def spaces():
    """{source file name: the game's name of its namespace without a name, with the length in front}, from the names of
    its functions, and of its variables in config/symbols.csv"""
    out = {}
    for name in ("functions.csv", "symbols.csv"):
        with open(os.path.join(ROOT, "config", name), encoding="utf-8") as f:
            for m in re.finditer(r"(?<=\D)\d+_GLOBAL_\$N\$D__muhon_prog_([^,\n]*?\.cpp)\w{6}", f.read()):
                out[m[1]] = m[0]
    return out


def rename(text, stem):
    own = dict(zip("ID", names_of(stem)))
    if stem + ".cpp" in spaces():
        text = SPACE.sub(lambda m: spaces()[stem + ".cpp"], text)
    text = re.sub(r"(__static_initialization_and_destruction_0)(?![\w.$])", lambda m: m[1] + "$" + stem, text)
    return CTOR.sub(lambda m: own.get(m[2]) or m[1], text)


def encode(op, args):
    """The branch as a word, for a loop of MIN instructions."""
    a = [x.strip() for x in args.split(",")][:-1]
    a = [{"$sp": "$29", "$fp": "$30"}.get(x, x) for x in a]
    reg = [int(x[1:]) for x in a if re.match(r"\$\d+$", x)]
    if len(reg) != len(a):
        raise ValueError("ps2as: registers of %s %s" % (op, args))
    off = (1 - MIN) & 0xFFFF
    if op in C1:
        return 0x45000000 | C1[op] << 16 | off
    if op in C0:
        return 0x41000000 | C0[op] << 16 | off
    if op in RI:
        return 1 << 26 | reg[0] << 21 | RI[op] << 16 | off
    op = {"b": "beq", "beqz": "beq", "bnez": "bne", "beqzl": "beql", "bnezl": "bnel"}.get(op, op)
    reg += [0] * (2 - len(reg))
    return OP[op] << 26 | reg[0] << 21 | reg[1] << 16 | off


def jump(x):
    op = x >> 26
    return op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or op == 0 and x & 0x3E == 8 or x >> 21 in (0x208, 0x228)


def loops(path):
    """[(label, its section and address, number of the branch to it, length, nops before the branch)]"""
    with open(path, "rb") as f:
        b = f.read()
    shoff, = struct.unpack_from("<I", b, 0x20)
    n, = struct.unpack_from("<H", b, 0x30)
    secs = [struct.unpack_from("<10I", b, shoff + 40 * i) for i in range(n)]
    at = {}
    for s in secs:
        if s[1] == 2:
            st = secs[s[6]][4]
            for p in range(s[4], s[4] + s[5], 16):
                nm, val, _, _, _, shn = struct.unpack_from("<IIIBBH", b, p)
                q = b[st + nm:b.index(b"\0", st + nm)].decode("latin-1")
                if q.startswith("$L"):
                    at.setdefault((shn, val), []).append(q)
    out = []
    for k, s in enumerate(secs):
        if s[1] != 1 or not s[2] & 4:
            continue
        w = struct.unpack_from("<%dI" % (s[5] // 4), b, s[4])
        count = {}
        for i, x in enumerate(w):
            op = x >> 26
            if op in (4, 5, 6, 7, 20, 21, 22, 23) or op == 1 and x >> 16 & 31 < 4 or x >> 21 in (0x208, 0x228):
                t = i + 1 + (((x & 0xFFFF) ^ 0x8000) - 0x8000)
                names = at.get((k, 4 * t), [])
                num = count[t] = count.get(t, -1) + 1
                if t <= i:
                    j = i
                    while j > t and w[j - 1] == 0:
                        j -= 1
                    if j < i and j > t and jump(w[j - 1]):    # the delay slot of a call
                        j += 1
                    # c.cond.s needs one nop before bc1t / bc1f in any case
                    need = int(x >> 21 == 0x228 and j > t and w[j - 1] >> 21 == 0x230 and w[j - 1] & 0x30 == 0x30)
                    out.append((names, num, i - t + 2, i - j, need))
    return out


def named(text):
    """The numbered labels of inline assembly (`0:` ... `0b`) as names of their own, so that loops() finds them."""
    out, seen = [], {}
    for ln in text.split("\n"):
        m = re.match(r"\s*(\d+):\s*$", ln)
        if m:
            seen[m[1]] = seen.get(m[1], -1) + 1
            ln = "$LN%s_%d:" % (m[1], seen[m[1]])
        elif re.match(r"\s*b", ln):
            ln = re.sub(r"(?<![\w$])(\d+)([bf])\s*$", lambda m: "$LN%s_%d" % (m[1], seen.get(m[1], -1) + (m[2] == "f")), ln)
        out.append(ln)
    return "\n".join(out)


def shorten(lines, todo, same):
    """todo: {(label, number of the branch): nops in front of it}; same: {label: the one todo has for its place}"""
    out, seen, reorder = [], {}, True
    for ln in lines:
        q = ln.split("#")[0].split()
        if q[:1] == [".set"] and q[1:2] in (["reorder"], ["noreorder"]):
            reorder = q[1] == "reorder"
        m = BRANCH.match(ln)
        if m:
            label = m[2].split(",")[-1].strip()
            label = same.get(label, label)
            num = seen[label] = seen.get(label, -1) + 1
            if (label, num) in todo:
                k = 0                               # those that inline assembly has itself
                while k < len(out) and out[-1 - k].strip() == "nop":
                    k += 1
                out += ["\tnop"] * (todo.pop((label, num)) - k) + ["\t.word\t0x%08x\t# %s" % (encode(m[1], m[2]), ln.strip())]
                out += ["\tnop"] if reorder else []
                continue
        out.append(ln)
    if todo:
        raise ValueError("ps2as: loops not found in the text: %s" % todo)
    return out


def few_files():
    resource.setrlimit(resource.RLIMIT_NOFILE, (FILES, resource.getrlimit(resource.RLIMIT_NOFILE)[1]))


def run(exe, opts, src, dst):
    p = subprocess.run(["wibo", exe, *opts, "-o", dst, src], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, preexec_fn=few_files)
    log = "\n".join(x for x in p.stdout.decode("latin-1").split("\n")
                    if x.strip() and not re.match(r"ps2eeas version|First pass|Second pass", x))
    if p.returncode or not os.path.exists(dst):
        sys.exit("%s\nps2eeas: exit %d" % (log, p.returncode))
    return log


def plain_gp(path):
    """gp value 0 in .reginfo; the fields against local symbols, which count from it, are changed with it."""
    with open(path, "rb") as f:
        b = bytearray(f.read())
    shoff, = struct.unpack_from("<I", b, 0x20)
    n, = struct.unpack_from("<H", b, 0x30)
    secs = [struct.unpack_from("<10I", b, shoff + 40 * i) for i in range(n)]
    info = [s for s in secs if s[1] == 0x70000006]
    gp = struct.unpack_from("<I", b, info[0][4] + 20)[0] if info else 0
    if not gp:
        return
    struct.pack_into("<I", b, info[0][4] + 20, 0)
    for s in secs:
        if s[1] != 9:
            continue
        for p in range(s[4], s[4] + s[5], 8):
            off, r = struct.unpack_from("<2I", b, p)
            bind = b[secs[s[6]][4] + 16 * (r >> 8) + 12] >> 4
            if r & 255 == 7 and bind == 0:
                at = secs[s[7]][4] + off
                struct.pack_into("<H", b, at, struct.unpack_from("<H", b, at)[0] + gp & 0xFFFF)
    with open(path, "wb") as f:
        f.write(b)


def main(argv):
    if len(argv) < 4:
        sys.exit(__doc__)
    exe, rest = argv[0], argv[1:]
    k = rest.index("-o")
    dst, src = rest[k + 1], rest[k + 2]
    opts = rest[:k] + rest[k + 3:]
    with open(src, encoding="latin-1", newline="") as f:
        text = f.read().replace("\r\n", "\n")
    text = named(rename(text, os.path.splitext(os.path.basename(src))[0]))
    tmp, probe = src + ".fixed.s", dst + ".probe"
    put = lambda t: open(tmp, "w", encoding="latin-1", newline="\n").write(t)
    put(text)
    log = run(exe, opts + ["-L"], tmp, probe)
    todo, same = {}, {}
    while True:
        found = loops(probe)
        # A nop of `.align` inside the loop was counted with the others: then the branch misses its label. One less.
        hit = {(q, x[1]) for x in found for q in x[0]}
        lost = [k for k in todo if k not in hit]
        for k in lost:
            todo[k] -= 1
            if todo[k] < 0:
                sys.exit("ps2as: a branch that misses its label: %s" % (k,))
        new = {}
        for labels, num, length, nops, need in [] if lost else found:
            if length == MIN + 1 and nops > need:
                own = [x for x in labels if re.search(r"(?m)^\s*b\w*\s[^\n]*%s\s*$" % re.escape(x), text)]
                if not own:
                    sys.exit("ps2as: a short loop with the labels %s" % labels)
                same.update((x, own[0]) for x in own)
                if (own[0], num) not in todo:
                    new[own[0], num] = nops - 1
        if not lost and not new:                          # a shorter loop can make the one around it too short
            break
        todo.update(new)
        put("\n".join(shorten(text.split("\n"), dict(todo), same)))
        log = run(exe, opts + ["-L"], tmp, probe)
    if todo:
        bad = [x for x in loops(probe) if x[2] < MIN]
        if bad:
            sys.exit("ps2as: loops too short: %s" % bad)
    log = run(exe, opts, tmp, dst)
    plain_gp(dst)
    os.unlink(probe)
    os.unlink(tmp)
    if log:
        print(log.replace(tmp, src), file=sys.stderr)


if __name__ == "__main__":
    main(sys.argv[1:])
