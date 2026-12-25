"""The whole source in one style: what differs between the files.

    python3 process/notes/style.py form        long lines, blank lines, braces, tabs, ends of files, include order
    python3 process/notes/style.py words       comments that speak of the work instead of the game
    python3 process/notes/style.py consts      constants with the same name, or the same words in another prefix
    python3 process/notes/style.py local       enums, macros and inlines of a .cpp that a header has too
    python3 process/notes/style.py members     members at the same place in sister classes under different names
    python3 process/notes/style.py values      effects, sounds, voices, armies ... with one number and several names

--brief: only the number per file.
"""
import collections
import glob
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
os.chdir(ROOT)
FILES = sorted(p.replace("\\", "/") for d in ("src", "src/modules", "include") for p in glob.glob(d + "/*.*"))
TEXT = {p: open(p, encoding="utf-8", newline="").read() for p in FILES}


def comments(text):
    """(line, comment) of every comment; strings are skipped."""
    for m in re.finditer(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*', text, re.S):
        if m.group()[0] == "/":
            yield text.count("\n", 0, m.start()) + 1, m.group()


def blank(text):
    """The text without comments and strings, lines kept."""
    def sub(m):
        s = m.group()
        return s if s[0] in "\"'" and len(s) < 4 else re.sub(r"[^\n]", " ", s)
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*', sub, text, flags=re.S)


def form():
    for p, t in TEXT.items():
        lines = t.split("\n")
        code = blank(t).split("\n")
        if t and not t.endswith("\n"):
            yield p, len(lines), "no newline at the end"
        if t.endswith("\n\n"):
            yield p, len(lines), "blank line at the end"
        if "\r" in t:
            yield p, 1, "carriage return"
        for i, l in enumerate(lines, 1):
            c = code[i - 1]
            if len(l) > 170:
                yield p, i, "long: %d" % len(l)
            if l != l.rstrip():
                yield p, i, "trailing space"
            if "\t" in l:
                yield p, i, "tab"
            if not l and i > 1 and not lines[i - 2] and i < len(lines):
                yield p, i, "two blank lines"
            if re.match(r"\s+(if|for|while|switch|else|do)\b.*\)$", c.rstrip()) and i < len(lines) and code[i].strip() == "{":
                yield p, i, "brace on its own line"
            if re.match(r"\s*\}\s*$", c) and i < len(lines) and re.match(r"\s*else\b", code[i]):
                yield p, i, "else on its own line"
            if re.search(r"\b(if|for|while|switch)\(", c):
                yield p, i, "no space after the keyword: " + l.strip()[:60]
            if re.search(r"\)\{", c):
                yield p, i, "no space before the brace"
            if re.search(r"\w \*\s?\w+[;,)=]", c) and re.search(r"\b(int|char|void|c[A-Z]\w+|u8|s16|f32) \* \w", c):
                yield p, i, "star with spaces: " + l.strip()[:60]
            m = re.match(r"( *)\S", l)
            if m and len(m.group(1)) % 4 and not c.startswith(" " * len(m.group(1)) + ":") and c.strip() and \
                    re.match(r"\s*(if|for|return|[\w>.\[\]-]+ = |case|break)", c) and re.search(r"[;{}:]\s*$", code[i - 2] if i > 1 else ";"):
                yield p, i, "indent: " + l.strip()[:60]
        inc = [(i, l) for i, l in enumerate(lines, 1) if l.startswith("#include")]
        if inc and p.endswith(".cpp"):
            own = os.path.basename(p)[:-4] + ".h"
            names = [re.search(r'["<](.*?)[">]', l).group(1) for _, l in inc]
            if own in names and names[0] != own:
                yield p, inc[0][0], "own header is not the first"
            for n, k in collections.Counter(names).items():
                if k > 1:
                    yield p, inc[0][0], "included twice: " + n
        if "include_asm.h" in t and "INCLUDE_ASM" not in t:
            yield p, 1, "include_asm.h for nothing"


WORDS = r"\b(match(?:es|ed|ing)?|compil\w+|decomp\w*|regist\w+|draft\w*|agents?|tools?|tried|tries|\$[a-z]\d|gcc|cse|scratch|" \
        r"todo|fixme|xxx|hack|asm|assembl\w+|disassembl\w+|original|binary|bytes? of code|linker|verified|proven|unknown|unk\w*|" \
        r"symbols?|Claude|decompiler|rebuilt|the target)\b"


def words():
    for p, t in TEXT.items():
        for i, c in comments(t):
            if re.search(r"FAKE|GUESS", c):
                continue
            m = re.search(WORDS, c, re.I)
            if m:
                yield p, i, "%s: %s" % (m.group(), re.sub(r"\s+", " ", c)[:200])


def enums(t):
    """(line, enum, name, value) with the values counted; None where an expression is not known."""
    known = {}
    code = blank(t)
    for m in re.finditer(r"\benum\s*(\w*)\s*\{(.*?)\}", code, re.S):
        val = -1
        pos = m.start(2)
        for item in m.group(2).split(","):
            e = re.match(r"\s*(\w+)\s*(?:=\s*(.*?))?\s*$", item, re.S)
            if e:
                if e.group(2):
                    x = re.sub(r"[A-Za-z_]\w*", lambda k: str(known.get(k.group(), k.group())) if not k.group().startswith("0") else k.group(), e.group(2)) \
                        if not re.match(r"0[xX]", e.group(2)) else e.group(2)
                    try:
                        val = eval(x, {}, {})
                    except Exception:
                        val = None
                elif val is not None:
                    val += 1
                known[e.group(1)] = val
                yield code.count("\n", 0, pos + e.start(1)) + 1, m.group(1), e.group(1), val
            pos += len(item) + 1


def consts():
    names = collections.defaultdict(list)
    for p, t in TEXT.items():
        for i, en, n, v in enums(t):
            names[n].append((p, i, en, v))
        for m in re.finditer(r"^#define (\w+)(\(.*?\))?[ \t]+(\S.*)$", blank(t), re.M):
            names[m.group(1)].append((p, t.count("\n", 0, m.start()) + 1, "#define", m.group(3).strip()))
    for n, l in sorted(names.items()):
        if len(l) > 1:
            yield l[0][0], l[0][1], "%s also in %s" % (n, "; ".join("%s:%d=%s" % (a, b, d) for a, b, c, d in l))


def local():
    head = collections.defaultdict(list)
    for p, t in TEXT.items():
        if p.startswith("include/"):
            for i, en, n, v in enums(t):
                head[re.sub(r"^[A-Z0-9]+_", "", n), v].append(n)
    for p, t in TEXT.items():
        if p.startswith("src/"):
            for i, en, n, v in enums(t):
                yield p, i, "enum %s: %s = %s  %s" % (en, n, v, " ".join(head.get((re.sub(r"^[A-Z0-9]+_", "", n), v), [])[:5]))
            for m in re.finditer(r"^(#define \w+.*|(?:static )?inline .*)$", blank(t), re.M):
                yield p, t.count("\n", 0, m.start()) + 1, m.group(1)[:120]


def values():
    """Numbers that count through the whole game (effects, sounds): where one stands more than once. An effect of a player is a
    number of the whole list, so one number under two names is one picture with two names."""
    for kind, pre in (("effect", r"(?:\w+_)?EFF(?:ECT)?_"), ("sound", r"(?:\w+_)?SE_"), ("voice", r"(?:\w+_)?VOICE_"), ("army", r"(?:\w+_)?ARMY_"),
                      ("lord", r"(?:\w+_)?LORD_"), ("stage", r"(?:\w+_)?STAGE_")):
        by = collections.defaultdict(list)
        for p, t in TEXT.items():
            for i, en, n, v in enums(t):
                if v is not None and v > 0 and re.match(pre, n):
                    by[v].append((p, i, n))
        for v, l in sorted(by.items()):
            if len(l) > 1:
                yield l[0][0], l[0][1], "%s %d: %s" % (kind, v, ", ".join("%s %s" % (os.path.basename(a), n) for a, _, n in l))


def members():
    """Classes with one base: members of the same type at the same place in the list."""
    cls = {}
    for p, t in TEXT.items():
        if p.startswith("include/"):
            for m in re.finditer(r"^(?:class|struct) (\w+)(?: : public (\w+))?[^;{]*\{(.*?)^\}", blank(t), re.S | re.M):
                mem = re.findall(r"^\s+((?:const |unsigned |struct )?\w+ ?\**) ?(\w+)((?:\[.*?\])*);", m.group(3), re.M)
                cls[m.group(1)] = (p, m.group(2), mem)
    base = collections.defaultdict(list)
    for c, (p, b, mem) in cls.items():
        base[b].append(c)
    for b, l in sorted(base.items(), key=lambda k: str(k[0])):
        if b and len(l) > 1:
            for c in l:
                yield cls[c][0], 0, "%s : %s  %s" % (c, b, " ".join(n + a for _, n, a in cls[c][2]))


def main():
    brief = "--brief" in sys.argv
    what = [a for a in sys.argv[1:] if a[0] != "-"]
    if not what or what[0] not in ("form", "words", "consts", "local", "members", "values"):
        sys.exit(__doc__)
    out = list(globals()[what[0]]())
    if brief:
        for p, k in collections.Counter(o[0] for o in out).most_common():
            print(k, p)
    else:
        for o in out:
            print("%s:%d: %s" % o)
    print(len(out), "places")


main()
