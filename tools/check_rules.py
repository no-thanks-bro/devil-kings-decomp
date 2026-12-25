#!/usr/bin/env python3
"""Mechanical rules for src/ and include/ (tools/verify.sh runs this; protected file).

    python3 tools/check_rules.py [--list]

FAIL (nothing lands):
  - asm. `asm` stands only
      in include/include_asm.h (the macros for functions that are not written yet);
      in include/vu0*.h, inside an `inline` function;
      in include/eectrl.h: the inline functions of CONTROL below, each with exactly the instructions
      listed there. These are the only places of the game with system control instructions, which the
      compiler cannot produce (sync, sync.p, ei, bc0t / bc0f, the state of the vector unit 1);
      in the helpers of ORDINARY below, which hold ordinary instructions because the game's programmers
      wrote them that way (the compiler never makes this code): each by its name, in its file, with exactly
      the statement listed there, operands included. No others;
      in a function of config/vector_functions.csv: a function that is as a whole one block of vector
      code. It has one asm statement and no control flow, and in the game at least 85% of its
      instructions are vector or 128-bit ones. tools/progress.py reports these functions apart;
      in a function of WHOLE below: as a whole one block too, written by hand in the game, but with fewer vector
      instructions than that. Each by its name, in its file, with exactly the statement whose hash is listed
      there; one asm statement and no control flow. No others. Reported apart in the same way.
    Everywhere only instructions of the vector unit and the 128-bit ones, which the compiler cannot
    produce, with the moves to and from them (lq, sq, mfc1, mtc1) and a pointer moved on by quadwords; in the functions of the list also the
    few of a loop (LOOP). No addresses, symbols, directives or .word / .byte / .incbin;
  - words of the working process (agent, batch, lane, parked, queue, scores in %) and notes about a comparison with
    the game's code ("next idea", "ours", "not tried", "the game stores", names of registers): the code
    must read as if only the game existed, so that no clean-up is needed at the end;
  - addresses of the original kept as comments in bulk (dumps) and very large data arrays
    (game data belongs to the disc, not into the repo);
  - an invented function without its mark. The linker took out functions that nobody used, but not their literals; what stands in
    the source for such a one is made up around them and says so in front: `/* GUESS: the game removed this function; ... */`.
    Told by this: main's symbol table has the names of all its functions, so an ordinary function in src/ whose name is not in it was
    removed; and a static or inline function outside of a class that nothing uses leaves no code (in a header or in a file that
    still has an INCLUDE_ASM it may wait for its user: only listed). One exception, for a static function in src/modules/: from a
    module the linker removed nothing, so the game can have the code of one without a user. That is shown by tools/try.py's
    comparison and by nothing in the text: the file has as many functions as the game's file, in the same order, and the function
    is a MATCH at the address that this gives, in every module with the file (in_game()).
COUNT (reported, never silently): `FAKE` comments - code written only to match, which nobody
would have written like that. Every such place carries `/* FAKE: why */`. And the `GUESS` ones.
--list shows every place with its number.

It also runs outside of the container. Without the game's files (a worktree has them only inside) the checks that need
them are left out, and a line says so.
"""
import collections
import csv
import hashlib
import importlib
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
RAW_OK = re.compile(r"^include/(include_asm\.h|macro\.inc)$")
HELPERS = re.compile(r"^include/vu0\w*\.h$")
VECTOR_LIST = os.path.join(ROOT, "config", "vector_functions.csv")
VECTOR_PART = 0.85
ASM = re.compile(r"\b(?:__asm__|__asm|asm)\b")
# what the compiler cannot produce, and the moves that go with it
VECTOR = re.compile(r"(?:v[a-z][a-z0-9]*(?:\.[xyzw]+)?|[ls]qc2|qm[tf]c2(?:\.n?i)?|c[tf]c2(?:\.n?i)?|p[a-z][a-z0-9]+|prot3w)$")
MOVES = {"lq", "sq", "mfc1", "mtc1", "nop"}
STEP = re.compile(r"addiu\s+(%\d),\s*\1,\s*(\d+)$")
LOOP = {"add", "addi", "beqz", "bnez", "b"}
OPERAND = re.compile(r"(?:%\d|-?(?:0x[0-9a-fA-F]+|\d+)|\$?(?:vf|vi)\d+[xyzw]*|\$\d+|ACC|Q|I|R"
                     r"|(?:-?(?:0x[0-9a-fA-F]+|\d+))?\((?:%\d|\$\d+)\))$")
CONTROL_FILE = "include/eectrl.h"
CONTROL = {
    "ExitHandler": "sync; ei",
    "breakpoint": "break 0",
}
# name: (file, the whole statement; every string is one line)
ORDINARY = {
    # the stack pointer itself is changed: the compiler never moves it but at the start and the end of a function
    "changeStack": ("include/eectrl.h", '__asm__ volatile("move $8, %0\\n"\n"sw $29, 0($8)\\n"\n"move $29, %1" : : "r"(save), "r"(stack) : "$8")'),
    "restoreStack": ("include/eectrl.h", '__asm__ volatile("move $29, %0" : : "r"(stack))'),
}
# name: (file, SHA-1 of the whole statement without white space and comments: statement_hash())
WHOLE = {
    # the float goes in and out through ordinary registers ($8 or $2 by number), a large part of so short a function
    "capVu0Sqrt": ("src/caplib.cpp", "4ecc98ca6b7e40fb1249f1de6fe63db4dc2d976d"),
    # as capVu0Sqrt
    "capVu0ScaleVector": ("src/caplib.cpp", "e5f23f3dcc686963630b7c9a1c09588d3da9eca3"),
    # as capVu0Sqrt
    "capVu0ScaleVectorXYZ2": ("src/caplib.cpp", "31f1edd7133cf6815b9a7b87498c05356349a222"),
    # as capVu0Sqrt
    "Seed_set": ("src/caplib.cpp", "7a91a5a615574f098517169334d107f651a8465e"),
    # as capVu0Sqrt
    "Rand_set0_1": ("src/caplib.cpp", "21aef5c85775bf67a9dd8f521d92717d0383c455"),
    # tests the sign of a float in $8 and counts in the integer registers of the vector unit
    "Adjust_theta": ("src/caplib.cpp", "0a63be899e12a6a76fba7be6e7cbe61a894a522d"),
    # clears the register of its result, which is also that of y, before it reads y; literal registers and empty delay slots all through
    "capVu0Atan2": ("src/caplib.cpp", "854d7ecbec98b05e9e3258ddd979ae882b09f7bd"),
    # a j to a label inside, empty delay slots, and the sine calculated in literal vector registers
    "capVu0Sin": ("src/caplib.cpp", "b4d5c963de19facb42c02ab4c4f381517896005c"),
    # as capVu0Sin
    "capVu0Cos": ("src/caplib.cpp", "b99f5180acd4af2071ad3e6454a32f5833c1a096"),
    # as capVu0Sin
    "capVu0SinCos": ("src/caplib.cpp", "a152165a7d4fed7d65a179d5fc89266b124d510b"),
    # the same j; calls capVu0ecossin with $ra kept in $6 and takes the result from vector registers
    "capVu0UnitRotMatrixZ": ("src/caplib.cpp", "f0abc83a1c1b6435167a2756ec98fef6fd36b8c7"),
    # as capVu0UnitRotMatrixZ
    "capVu0UnitRotMatrixX": ("src/caplib.cpp", "47bccdd353a146b17426f3831a85ad1793e28e07"),
    # as capVu0UnitRotMatrixZ
    "capVu0UnitRotMatrixY": ("src/caplib.cpp", "0b1ad2d6fbe452955a61898c152909f44f284c4c"),
}
PROCESS = re.compile(r"\b(sub-?agents?|batch(es)? ?\d+|lane[ /]?\d+|parked|mis-?match(es)?|"
                     r"claude|opus|best \d+(\.\d+)?%|\d+(\.\d+)?% match|"
                     # a source text compared with the game's code
                     r"next idea|ours|(not|never|already|also) tried|the game stores|(order|regs?|registers?|flow|code) only|permut(er|e\.py)|"
                     r"m2c|gcse|decomp(iled?|ilation|iler)?|un-?matched|\d+ of \d+ instructions?|instructions?,? \d+ in the game|"
                     r"the game has \d+ instructions?)\b|"
                     r"\$(?:[astvk]\d|f\d\d?|zero|at|ra|sp|fp|gp)\b|\b\d+(\.\d+)? ?%[,:] (?:order|regs|flow|code|calls|referent|\d+ of \d+)\b", re.I)
RAW = re.compile(r"\.(word|byte|half|dword|incbin)\b", re.I)
FAKE = re.compile(r"\bFAKE\b")
GUESS = re.compile(r"\bGUESS\b")
KEYWORDS = {"if", "for", "while", "switch", "do", "return", "sizeof"}
MARK = ("write in front of it `/* What it does. GUESS: the game removed this function; known is only <its text, table or number>. */`")
WAITS = re.compile(r"^\s*INCLUDE_ASM\b", re.M)


def comments(text):
    for m in re.finditer(r"/\*.*?\*/|//[^\n]*", text, re.S):
        yield text.count("\n", 0, m.start()) + 1, m.group(0)


def blank(text, strings=True):
    """The text with comments (and the inside of strings) as spaces; the length stays."""
    def f(m):
        s = m.group(0)
        if s[0] == "/":
            return re.sub(r"[^\n]", " ", s)
        return s[0] + re.sub(r"[^\n]", " ", s[1:-1]) + s[-1] if strings else s
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', f, text, flags=re.S)


def closing(code, i, a="(", b=")"):
    n = 0
    for k in range(i, len(code)):
        n += (code[k] == a) - (code[k] == b)
        if n == 0:
            return k
    return len(code)


def definitions(code):
    """Function definitions of blanked code: (name, start of the head, start of the body, its end, is it inside a class?)."""
    # a macro is no part of the head of the function behind it
    code = re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group(0)), code, flags=re.M)
    out, head, skip, around = [], 0, 0, []
    for x in re.finditer(r"[;{}]", code):
        i = x.start()
        if i < skip:
            continue
        if x.group(0) == "{":
            h = code[head:i]
            cls = re.search(r"\b(?:class|struct|union|enum|namespace)\s+\w+\s*$", h)
            m = re.search(r"([~\w]+)\s*\([^{}]*\)\s*(?:const\s*)?(?::[^{};]*)?$", h, re.S)
            if m and not cls:
                e = closing(code, i, "{", "}")
                out.append((m.group(1), head, i, e, any(around)))
                skip = head = e + 1
                continue
            else:
                around.append(bool(re.search(r"\b(?:class|struct|union)\b[^;()]*$", h)))
        elif x.group(0) == "}" and around:
            around.pop()
        head = i + 1
    return out


def functions(code):
    """The same without the last part."""
    return [d[:4] for d in definitions(code)]


def macro(code, m):
    """The name of the macro that is only the asm statement at m ('' = none)."""
    x = re.search(r"^#define (\w+)\(\w+\) \Z", code[:m.start()], re.M)
    line = code[m.start():].split("\n", 1)[0].rstrip()
    k = line.find("(")
    return x.group(1) if x and k > 0 and closing(line, k) == len(line) - 1 else ""


def ordinary_bad(text, code, m, name):
    """The same for a helper of ORDINARY: the whole statement must be the one of the list."""
    k = code.find("(", m.end())
    got = blank(text[m.start():closing(code, k) + 1], False) if k >= 0 else ""
    return "" if re.sub(r"\s+", "", got) == re.sub(r"\s+", "", ORDINARY[name][1]) else "%s has another text than its entry in ORDINARY" % name


def statement_hash(text, code, m):
    """SHA-1 of the asm statement at m: with its operands and clobbers, without white space and comments ('' = none)."""
    k = code.find("(", m.end())
    if k < 0:
        return ""
    return hashlib.sha1(re.sub(r"\s+", "", blank(text[m.start():closing(code, k) + 1], False)).encode()).hexdigest()


def whole_bad(text, code, m, name):
    """The same for a function of WHOLE: the statement must have the hash of the list."""
    return "" if statement_hash(text, code, m) == WHOLE[name][1] else "%s has another text than its entry in WHOLE" % name


def control_bad(text, code, m, name):
    """The same for include/eectrl.h: the text must be the one of the list."""
    k = code.find("(", m.end())
    if name not in CONTROL:
        return "%s is not one of the control functions" % name
    if k < 0 or code[m.end():k].strip() not in ("", "volatile", "__volatile__"):
        return "not an asm statement"
    part = blank(text[k + 1:closing(code, k)], False)
    x = re.match(r'\s*((?:"(?:\\.|[^"\\])*"\s*)+)(?::\s*:\s*:\s*"\$\d+"(?:\s*,\s*"\$\d+")*\s*)?$', part)
    lines = "".join(re.findall(r'"((?:\\.|[^"\\])*)"', x.group(1))).split("\\n") if x else []
    if "; ".join(re.sub(r"\s+", " ", y.strip()) for y in lines) != CONTROL[name]:
        return "%s has other instructions than its entry in CONTROL" % name
    return ""


def asm_bad(text, code, m, loop):
    """What is wrong with one asm statement ('' = nothing)."""
    k = code.find("(", m.end())
    if k < 0 or code[m.end():k].strip() not in ("", "volatile", "__volatile__"):
        return "not an asm statement"
    e = closing(code, k)
    stop = code.find(":", k, e)
    part = text[k + 1:stop if stop > 0 else e]
    body = blank(part, False)
    lines = "".join(re.findall(r'"((?:\\.|[^"\\])*)"', body, re.S)).replace("\\n", "\n").replace("\\t", " ")
    if re.sub(r'"(?:\\.|[^"\\])*"', "", body, flags=re.S).strip():
        return "the text is not a plain string"
    real = 0
    for line in re.split(r"[\n;]", lines):
        line = line.strip()
        if not line or (loop and re.match(r"\d+:$", line)):
            continue
        step = STEP.match(line)
        if step and int(step.group(2)) % 16 == 0:
            real += "sq " in lines and not re.search(r"\blq\b", lines)     # a copy with lq and sq alone is on the list of ORDINARY
            continue
        op, _, rest = line.partition(" ")
        ok = VECTOR.match(op)
        real += bool(ok)
        if not (ok or op in MOVES or (loop and op in LOOP)):
            return "`%s` is not a vector or 128-bit instruction" % line
        for x in filter(None, (y.strip() for y in rest.split(","))):
            if not OPERAND.match(x) and not (loop and re.match(r"\d+[bf]$", x)):
                return "operand `%s` in `%s`" % (x, line)
    if not real and not (loop and re.search(r"\blq\b", lines)):
        return "no vector instruction: the compiler can produce this"
    return ""


def vector_list():
    if not os.path.exists(VECTOR_LIST):
        return []
    with open(VECTOR_LIST, newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def vector_part(img, f):
    """Share of vector and 128-bit instructions in a function of the game (nop and jr ra not counted)."""
    ws = [w for w in (img.word(a) for a in range(f.addr, f.addr + f.size, 4)) if w not in (0, 0x03E00008)]
    return sum(w >> 26 in (0x12, 0x36, 0x3E, 0x1C) or (w >> 26 in (0x1E, 0x1F) and w >> 21 & 31 != 29)
               for w in ws) / max(1, len(ws))


def check_list(rows):
    """The list itself against the game's code."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import image
    for r in rows:
        try:
            img = image.load(r["image"])
        except OSError:
            return
        f = img.func(int(r["addr"], 16))
        n = "config/vector_functions.csv: %s " % r["name"]
        if not f:
            yield n + "is not the start of a function"
        elif f.name != r["name"] and not f.name.startswith(r["name"] + "__"):
            yield n + "has another name in the game: " + f.name
        elif vector_part(img, f) < VECTOR_PART:
            yield n + "is ordinary code with vector parts: only %d%%" % (100 * vector_part(img, f))


def is_whole(row):
    """Is this row of config/functions.csv a function of WHOLE?"""
    name = row["name"].split("__")[0]
    return row["image"] == "main" and name in WHOLE and WHOLE[name][0] == "src/%s.cpp" % row["unit"]


def check_whole(rows):
    """The list WHOLE against config/functions.csv: each name is one function of the game in its file."""
    n = collections.Counter(r["name"].split("__")[0] for r in rows if is_whole(r) and r["kind"] == "game")
    for name in WHOLE:
        if n[name] != 1:
            yield "tools/check_rules.py: %s of WHOLE is %d functions of %s in the game, not one" % (name, n[name], WHOLE[name][0])


def check_asm(rel, text, listed):
    """Rules for asm in one file -> texts."""
    code = blank(text)
    found = [m for m in ASM.finditer(code)]
    if not found:
        return
    funcs = functions(code)
    unit = os.path.splitext(rel.split("/", 1)[1])[0]
    seen = {}
    for m in found:
        at = "%s:%d: " % (rel, text.count("\n", 0, m.start()) + 1)
        f = next((f for f in funcs if f[2] < m.start() < f[3]), None)
        name = f[0] if f else macro(code, m)
        if name in ORDINARY and ORDINARY[name][0] == rel and (name == "MAKE_ABS") == (f is None):
            seen[name] = seen.get(name, 0) + 1
            w = "a second asm statement in %s" % name if seen[name] > 1 else ordinary_bad(text, code, m, name)
            if f and not re.search(r"\binline\b", code[f[1]:f[2]]):
                w = "asm in %s, which is not an inline function" % name
            if w:
                yield at + w
            continue
        if not f:
            yield at + "asm outside of a function"
            continue
        if rel == CONTROL_FILE:
            w = control_bad(text, code, m, f[0])
            if not re.search(r"\binline\b", code[f[1]:f[2]]):
                w = "%s is not an inline function" % f[0]
            if w:
                yield at + w
            continue
        whole = f[0] in WHOLE and WHOLE[f[0]][0] == rel
        if HELPERS.match(rel):
            if not re.search(r"\binline\b", code[f[1]:f[2]]):
                yield at + "asm in %s, which is not an inline function" % f[0]
        elif not whole and (unit, f[0]) not in listed:
            yield at + "asm in %s: put it into a small named inline function in include/vu0*.h" % f[0]
            continue
        else:
            seen[f] = seen.get(f, 0) + 1
            if seen[f] == 2 or re.search(r"\b(if|for|while|do|switch|goto)\b|\?", code[f[2]:f[3]]):
                yield at + "%s is not as a whole one asm block" % f[0]
        w = whole_bad(text, code, m, f[0]) if whole else asm_bad(text, code, m, not HELPERS.match(rel))
        if w:
            yield at + w


def game_names():
    """The names of main's functions as the compiler writes them, None without the game's files."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import image
    try:
        names = [f.name for f in image.load("main").funcs]
    except OSError:
        return None
    with open(os.path.join(ROOT, "config", "symbols.csv"), newline="", encoding="utf-8") as f:
        names += [r["name"] for r in csv.DictReader(f) if r["image"] == "main"]
    return names


def known(names):
    """The beginnings of these names that tell a function: `Whole`, `Whole__2cX`."""
    out = set()
    for n in names:
        out.update(n[:m.start()] for m in re.finditer(r"__|$", n))
        for m in re.finditer(r"__C?(\d+)", n):          # a member: the length of the name of its class and that name
            out.add("%s__%s" % (n[:m.start()], n[m.start(1):m.end() + int(m.group(1))]))
    return out


def in_game(rel, name, path=None):
    """Does the game have the code of this static function of a module's file? Compiled and compared at its own address: see the top.
    path: another version of the file, compared in its place (tools/selftest.py)."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    T = importlib.import_module("try")
    images = T.module_file(os.path.join(ROOT, rel))
    for im in images:
        try:
            _, obj = T.build(os.path.join(ROOT, rel), None, None, im, "")
            at = T.places(rel, im, None, None, im, "", obj=obj)          # {} when the file has more or fewer functions than the game's
            ours = [n for n in at if n == name or n.startswith(name + "__")]
            if len(ours) != 1:
                return False
            _, res, _, errs = T.evaluate(path or os.path.join(ROOT, rel), ours, im, home=rel if path else None)
        except T.cc.CompileError:
            return False
        if errs or len(res) != 1 or not res[0].match or res[0].addr != at[ours[0]]:
            return False
    return bool(images)


def invented(files, names, shown=in_game):
    """Functions that the game does not have. files: {path: text} -> (texts of those without a mark, [those that may wait for a user])
    shown(path, name): does the comparison show that the game has this static function?"""
    code = {p: blank(t) for p, t in files.items()}
    names = None if names is None else known(names)
    word = collections.Counter()
    for c in code.values():
        word.update(re.findall(r"\w+", c))
    bad, wait = [], []
    for p, c in sorted(code.items()):
        own = None
        for name, a, b, _, inside in definitions(c):
            head = c[a:b]
            at = "%s:%d: %s " % (p, files[p].count("\n", 0, a + len(head) - len(head.lstrip())) + 1, name)
            if GUESS.search(files[p][a:b]) or FAKE.search(files[p][a:b]) or inside or name in KEYWORDS:
                continue
            if re.search(r"\b(?:static|inline)\b", head):
                own = own or collections.Counter(re.findall(r"\w+", c))
                n = word if p.startswith("include/") or re.search(r"\binline\b", head) else own
                if n[name] == 1:
                    if p.startswith("include/") or WAITS.search(files[p]):
                        wait.append(at + "has no user yet")
                    elif p.startswith("src/modules/") and not re.search(r"\binline\b", head) and names is None:
                        wait.append(at + "has no user; whether the game has it is not checked")
                    elif not (p.startswith("src/modules/") and not re.search(r"\binline\b", head) and shown(p, name)):
                        bad.append(at + "is static or inline and nothing in the source uses it: use it, or take it out. Only if its text or table is in the "
                                   "game: " + MARK)
            elif names is not None and re.match(r"src/[^/]*$", p) and name[0] != "~" and not re.search(r"\boperator\b", head):
                cls = re.search(r"(?<![\w:>])(\w+)\s*::\s*%s\s*\(" % name, head)
                full = "%s__%d%s" % ("" if cls.group(1) == name else name, len(cls.group(1)), cls.group(1)) if cls else name
                if full not in names and not re.search(r"^\s*static\b[^;{}]*\b%s\s*\(" % name, c[:a], re.M):
                    bad.append(at + "is not in the game's symbol table. Did the game remove it (only its text or table is left)? Then " + MARK +
                               ". Is its code in the game without a name? Then it is `static`, or needs a line `main,0xADDR,name` in config/symbols.csv")
    return bad, wait


def main():
    if sys.argv[1:2] in (["-h"], ["--help"]):
        print(__doc__)
        return 0
    bad, marks, files = [], {"FAKE": [], "GUESS": []}, {}
    rows = vector_list()
    listed = {(r["unit"], r["name"]) for r in rows}
    bad += check_list(rows)
    with open(os.path.join(ROOT, "config", "functions.csv"), newline="", encoding="utf-8") as f:
        bad += check_whole(list(csv.DictReader(f)))
    for top in ("src", "include"):
        for d, _, inside in os.walk(os.path.join(ROOT, top)):
            for f in sorted(inside):
                if not f.endswith((".c", ".cpp", ".h", ".hpp", ".inc")):
                    continue
                p = os.path.join(d, f)
                rel = os.path.relpath(p, ROOT).replace(os.sep, "/")
                with open(p, encoding="utf-8") as g:
                    t = files[rel] = g.read()
                if not RAW_OK.match(rel):
                    for i, line in enumerate(t.split("\n"), 1):
                        if RAW.search(line):
                            bad.append("%s:%d: raw asm data" % (rel, i))
                    bad += check_asm(rel, t, listed)
                for m in re.finditer(r"\{(\s*(0x[0-9A-Fa-f]+|-?\d+)\s*,){256,}", t):
                    bad.append("%s:%d: very large data array" % (rel, t.count("\n", 0, m.start()) + 1))
                for i, c in comments(t):
                    if PROCESS.search(c):
                        bad.append("%s:%d: a note about the work, not about the game, in a comment" % (rel, i))
                    for k, x in (("FAKE", FAKE), ("GUESS", GUESS)):
                        if x.search(c):
                            marks[k].append("%s:%d" % (rel, i))
    names = game_names()
    if names is None:
        print("rules: without the game's files: config/vector_functions.csv, the names of removed functions and static functions without a user are not checked")
    more, wait = invented(files, names)
    bad += more
    for b in bad[:40]:
        print("RULE", b)
    if "--list" in sys.argv:
        for k, v in marks.items():
            print("\n".join("%s %d %s" % (k, i, x) for i, x in enumerate(v, 1)))
        print("\n".join("WAITS " + w for w in wait))
    print("rules: %d violations, %d FAKE places, %d GUESS places" % (len(bad), len(marks["FAKE"]), len(marks["GUESS"])))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
