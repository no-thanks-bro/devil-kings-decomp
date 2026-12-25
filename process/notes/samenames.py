"""One number under several names, or with and without a name, where it means the same thing.

    python3 process/notes/samenames.py names      (a) one number under two names at the same argument, member or variable
    python3 process/notes/samenames.py plain      (b) a plain number where another place uses a name
    python3 process/notes/samenames.py twice      (c) macros and inline functions that are defined in more than one file
    python3 process/notes/samenames.py pair A B   constants of two sister files with one number and two names

A word behind the first one: only the places (function:argument, .member) that contain it. The meaning has to be judged by eye."""
import collections
import re
import sys

ARGS, sys.argv = sys.argv, sys.argv[:1] + ["form"]
import contextlib, io, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
with contextlib.redirect_stdout(io.StringIO()):
    import style
sys.argv = ARGS

CODE = {p: style.blank(t) for p, t in style.TEXT.items()}
VAL = collections.defaultdict(dict)
for p in CODE:
    for i, en, n, v in style.enums(style.TEXT[p]):
        VAL[n][p] = v
    for m in re.finditer(r"^#define (\w+)[ \t]+(-?\(?-?(?:0[xX][0-9a-fA-F]+|\d+)\)?)[ \t]*$", CODE[p], re.M):
        VAL[m.group(1)][p] = eval(m.group(2))
WORDS = {"if", "for", "while", "switch", "return", "sizeof", "defined", "case", "void"}


def value(p, x):
    """(is a name, number) of an expression, or None."""
    x = x.strip()
    if re.match(r"-?(0[xX][0-9a-fA-F]+|\d+)[uUlL]?$", x):
        return False, int(x.rstrip("uUlL"), 0) if not re.match(r"-?0\d", x) else 0
    m = re.match(r"(?:\w+::)?([A-Z]\w*)$", x)
    if m and m.group(1) in VAL:
        v = VAL[m.group(1)]
        k = v.get(p, None) if p in v else (list(set(v.values()))[0] if len(set(v.values())) == 1 else None)
        if k is not None:
            return True, k
    return None


def split(s):
    out, d, a = [], 0, 0
    for i, c in enumerate(s):
        if c in "([{":
            d += 1
        elif c in ")]}":
            d -= 1
        elif c == "," and not d:
            out.append(s[a:i])
            a = i + 1
    return out + [s[a:]]


def places():
    for p, t in CODE.items():
        for m in re.finditer(r"\b(\w+)\s*\(", t):
            if m.group(1) in WORDS:
                continue
            d, i = 1, m.end()
            while d and i < len(t):
                d += (t[i] == "(") - (t[i] == ")")
                i += 1
            if i - m.end() > 1500:
                continue
            for n, a in enumerate(split(t[m.end():i - 1])):
                for part in a.split("|"):
                    v = value(p, part)
                    if v:
                        yield "%s():%d" % (m.group(1), n), v, part.strip(), p, t.count("\n", 0, m.start()) + 1
        for m in re.finditer(r"([\w.>\[\]()-]*?)(\w+)((?:\[[^\]]*\])*)\s*(==|!=|=|&|\|=|&=|<|>=|>|<=|\^=)\s*(~?-?[\w:]+(?: \| [\w:]+)*)\s*(?=[;)&|]|\n)", t):
            for part in m.group(5).split("|"):
                v = value(p, part.strip(" ~"))
                if v:
                    k = m.group(3) if re.match(r"\[\d\]$", m.group(3)) else ""
                    yield ".%s%s %s" % (m.group(2), k, "&" if m.group(4) in ("&", "|=", "&=", "^=") else "="), v, part.strip(" ~"), p, t.count("\n", 0, m.start()) + 1
        for m in re.finditer(r"\bswitch \((?:[\w.>()-]*?)(\w+)((?:\[\d\])?)\) \{", t):
            d, i = 1, m.end()
            while d and i < len(t):
                d += (t[i] == "{") - (t[i] == "}")
                if d == 1 and t.startswith("case ", i):
                    x = re.match(r"case ([\w:]+)\s*:", t[i:])
                    v = value(p, x.group(1)) if x else None
                    if v:
                        yield ".%s%s =" % (m.group(1), m.group(2)), v, x.group(1), p, t.count("\n", 0, i) + 1
                i += 1


def table():
    tab = collections.defaultdict(lambda: collections.defaultdict(list))
    for key, (named, v), text, p, line in places():
        tab[key, v][re.sub(r".*::", "", text) if named else "#"].append("%s:%d" % (p.split("/")[-1], line))
    return tab


def show(plain, word):
    n = 0
    for (key, v), d in sorted(table().items()):
        if word and word not in key:
            continue
        names = [k for k in d if k != "#"]
        if len(names) > 1 if not plain else names and "#" in d:
            n += 1
            print("%s %s: %s" % (key, v, "; ".join("%s %d (%s)" % (k, len(d[k]), " ".join(d[k][:6 if k == "#" else 2])) for k in (d if plain else names))))
    print(n, "places")


def twice():
    by = collections.defaultdict(list)
    for p, t in CODE.items():
        src = style.TEXT[p]
        for m in re.finditer(r"^[ \t]*#define (\w+)(\([^)]*\))?[ \t]+((?:.*\\\n)*.*)$", t, re.M):
            if re.search(r"\w", m.group(3)) and (m.group(2) or not re.match(r"\S+$", m.group(3))):
                par = re.findall(r"\w+", m.group(2) or "")
                body = re.sub(r"\s+|\\", "", src[m.start(3):m.end(3)].split("/*")[0])
                for i, a in enumerate(par):
                    body = re.sub(r"\b%s\b" % a, "@%d" % i, body)
                by[body].append("%s:%d %s" % (p, t.count("\n", 0, m.start()) + 1, m.group(1)))
                by["name " + m.group(1)].append("%s:%d %s" % (p, t.count("\n", 0, m.start()) + 1, m.group(1)))
        for m in re.finditer(r"^((?:static )?(?:inline|__inline__)[^\n(;]*?(\w+)\([^)]*\))\s*(?:const )?\{(.*?)\n?\}", t, re.M | re.S):
            for k in ("name " + m.group(2), re.sub(r"\s+", "", m.group(3))):
                by[k].append("%s:%d %s()" % (p, t.count("\n", 0, m.start()) + 1, m.group(2)))
    n = 0
    for k, l in sorted(by.items()):
        if len(set(l)) > 1 and len(set(x.split(":")[0] for x in l)) > 1:
            n += 1
            print("%s\n    %s" % (k[:140], "; ".join(l[:12])))
    print(n, "places")


def pair(a, b):
    def get(p):
        out, en = [], -1
        for i, e, n, v in style.enums(style.TEXT[p]):
            out.append((n, v, i))
        return out
    x, y = get(a), get(b)
    nx, ny = {n for n, _, _ in x}, {n for n, _, _ in y}
    for n, v, i in x:
        if n not in ny:
            print("%s:%d %s = %s   %s" % (a, i, n, v, " ".join(m for m, w, _ in y if w == v and m not in nx)))
    for n, v, i in x:
        for m, w, j in y:
            if n == m and v != w:
                print("another number: %s %s %s" % (n, v, w))
    print("only in", b + ":", " ".join("%s=%s" % (n, v) for n, v, _ in y if n not in nx))


if __name__ == "__main__":
    what = ARGS[1:]
    if not what or what[0] not in ("names", "plain", "twice", "pair"):
        sys.exit(__doc__)
    if what[0] == "pair":
        pair(what[1], what[2])
    elif what[0] == "twice":
        twice()
    else:
        show(what[0] == "plain", (what + [""])[1])
