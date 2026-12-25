#!/usr/bin/env python3
"""The comments that claim something about the use of a name in the whole game, checked against the whole source.

    python process/notes/claims.py [-o DIR]       every claim with its verdict; lists go to DIR (scratch/claims)

    tools/dk.sh python3 process/notes/claims.py --resolve     the uses of the members by class, the callers of the functions
    tools/dk.sh python3 process/notes/claims.py --unused      process/leads/unused.md: what nothing uses and no comment says

A claim: a comment with "nothing reads it", "nobody calls it", "never", "not used", "only set", "always 0" and the like.
The name it is about: what is declared, defined or assigned beside it. A use is that name as a word anywhere in the
code of src/ and include/, whatever class it is said of: the search finds too many, never too few. So:
  ok      the name stands nowhere else, or in no way that contradicts the comment
  local   the comment stands in a function and is about a local of it, and the function has no other use of it
  LOOK    there are other uses of that name; they are listed, a person (or --resolve in the container) decides
  WRONG   the compiler's classes of the uses are known (--resolve) and one of them speaks against the comment: read it
  TEXT    no name could be given to the claim: read it
"""
import collections
import glob
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
NOTE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
WHO = r"(?:nothing|nobody|no one|no function|no code|none)"
VERB = r"(?:reads?|calls?|uses?|sets?|asks?|tests?|looks?|writes?|changes?|needs?|takes?|draws?|shows?|makes?|gives?|fills?|starts?|points?|comes|puts?)"
KINDS = [
    ("noread", re.compile(rf"\b{WHO} (?:\w+ ){{0,3}}(?:reads?|tests?|asks?|looks?)\b|\b(?:never|not) (?:\w+ )?(?:read|tested|asked|looked)\b"
                          r"|\bonly (?:ever )?(?:set|written|counted|cleared|filled|changed|stored)\b|\bset only\b|\bno (?:reader|effect)\b", re.I)),
    ("nowrite", re.compile(rf"\b{WHO} (?:\w+ ){{0,3}}(?:sets?|writes?|changes?|fills?|makes?|gives?|puts?)\b|\bno \w+ (?:sets|gives|has|makes)\b"
                           r"|\b(?:never|not|nowhere) (?:\w+ )?(?:set|written|changed|filled|made|other)\b|\balways\b|\bnever\b|\b(?:it )?is empty\b|\bstays \d", re.I)),
    ("nouse", re.compile(rf"\b{WHO} (?:\w+ ){{0,3}}{VERB}\b|\b(?:never|not|nowhere) (?:\w+ )?(?:used|called|reached|needed|started|drawn|shown|in use)\b"
                         r"|\bunused\b|\bno (?:\w+ ){0,2}(?:users?|callers?|use)\b|\bwithout (?:a )?(?:use|user|caller)\b|\bno longer\b|\bno \w+ (?:uses|calls)\b", re.I)),
    ("only", re.compile(r"\bonly\b.{0,60}\b(?:uses?|calls?|reads?|sets?|asks?|takes?)\b|\b(?:used|called|read|set|asked) only\b|\bthe only\b|\bnothing\b|\bnobody\b", re.I)),
]
KEY = set("""if for while switch return sizeof do else case default break continue goto new delete this true false NULL const static extern
    inline virtual volatile unsigned signed struct class union enum public private protected operator typedef template register
    __attribute__ aligned packed mode TI void int char short long float double bool u8 u16 u32 u64 s8 s16 s32 s64 f32 f64""".split())
DEF = re.compile(r"(~?\w+)\s*\((?!\s*\*)")


def blank(t):
    return NOTE.sub(lambda m: re.sub(r"[^\n]", " ", m.group()), t)


class File:
    def __init__(self, path):
        self.path = path
        self.text = open(os.path.join(ROOT, path), encoding="utf-8", errors="replace").read()
        self.code = blank(self.text)
        self.nl = [m.start() for m in re.finditer("\n", self.text)]
        self.scopes = self._scopes()

    def line(self, p):
        import bisect
        return bisect.bisect_left(self.nl, p) + 1

    def row(self, p):
        a = self.text.rfind("\n", 0, p) + 1
        b = self.text.find("\n", p)
        return a, b if b >= 0 else len(self.text)

    def _scopes(self):
        """(start, end, kind, name) of every brace: type, enum, func, block, data."""
        out, st, c = [], [], re.sub(r"(?m)^[ \t]*#[^\n]*(?:\\\n[^\n]*)*", lambda m: re.sub(r"[^\n]", " ", m.group()), self.code)
        last = 0
        for m in re.finditer(r"[{};]", c):
            ch, p = m.group(), m.start()
            if ch == "{":
                h = " ".join(c[last:p].split())
                h = re.sub(r"^(?:public|private|protected)\s*:\s*", "", h)
                inf = any(k == "func" for k, *_ in st)
                t = re.search(r"\b(class|struct|union|enum)\b(?:\s+__attribute__\s*\(\(.*?\)\))?\s*(\w*)[^=()]*$", h)
                if t:
                    k, n = ("enum" if t.group(1) == "enum" else "type"), t.group(2)
                elif inf:
                    k, n = "block", ""
                elif re.search(r"=\s*$|=\s*\w*$", h) or not h or h[-1] in ",{":
                    k, n = "data", ""
                elif h.startswith(("extern", "namespace")) and "(" not in h:
                    k, n = "outer", ""
                else:
                    d = DEF.search(re.sub(r"__attribute__\s*\(\(.*?\)\)", "", h))
                    k, n = "func", d.group(1) if d else "?"
                st.append((k, n, last, p))
            elif ch == "}" and st:
                k, n, a, b = st.pop()
                out.append((a, b, p, k, n))
            last = p + 1
        out.sort()
        return out

    def around(self, p):
        """(innermost type name, function scope or None, in enum)"""
        ty, fn, en = "", None, False
        for a, b, e, k, n in self.scopes:
            if a > p:
                break
            if b <= p <= e:
                if k in ("type",):
                    ty = n or ty
                    fn = None if fn is None else fn
                if k == "func" and fn is None:
                    fn = (a, e, n)
                en = k == "enum"
        return ty, fn, en


def names_of(stmt, en):
    """What a declaration, definition or assignment is about: (names, sort)"""
    s = " ".join(stmt.split())
    s = re.sub(r"__attribute__\s*\(\(.*?\)\)", "", s)
    s = re.sub(r"^(?:(?:public|private|protected)\s*:|\}|\{|case [^:]*:|default\s*:|else\b)\s*", "", s).strip()
    if s.startswith("#define"):
        m = re.match(r"#define\s+(\w+)", s)
        return ([m.group(1)], "macro") if m else ([], "")
    if en:
        return [m for m in re.findall(r"(?:^|,)\s*(\w+)\s*(?==|,|$)", s)], "constant"
    m = re.match(r"(?:typedef )?(?:class|struct|union|enum)\s+(\w+)", s)
    if m and not re.search(r"\w[\s*&]+\w+\s*(?:\[.*\])?\s*;", s[m.end(1):]) and "(" not in s:
        t = s[m.end():].strip(" ;")
        if not re.match(r"[*&\w]", t):
            return [m.group(1)], "type"
    m = re.search(r"\(\s*\*\s*(\w+)", s)
    if m and "=" not in s[:m.start()]:
        return [m.group(1)], "member"
    a = re.match(r"(?:[\w.\[\]() ]|->|\*)*?(\w+)\s*(?:\[[^=]*\])*\s*(?:[-+*/|&^%]|<<|>>)?=(?!=)", s)
    d = DEF.search(s)
    if d and (not a or d.start() < a.start(1)) and d.group(1) not in KEY:
        return [d.group(1)], "function"
    s = re.sub(r"=\s*[^,;]*", "", s)
    if a and "," not in s:
        return [a.group(1)], "assign" if not re.match(r"(?:\w+[\s*&]+)+\w+\s*(?:\[.*?\])*\s*;?$", s) else "member"
    s = re.sub(r"\[[^\]]*\]|:\s*\d+", "", s).strip(" ;,")
    parts = s.split(",")
    n = [re.search(r"(\w+)\s*$", x) for x in parts]
    n = [x.group(1) for x in n if x and not x.group(1).isdigit() and x.group(1) not in KEY]
    return n, "member"


def target(f, a, b):
    """The statement beside a comment: before it on its line, else what follows."""
    la, lb = f.row(a)
    before = f.code[la:a]
    if before.strip():
        s = before
        i = la
        while not re.search(r"[;{}]", f.code[i - 200 if i > 200 else 0:i][-1:] or ";") and i > 0:      # a statement of several lines
            j = f.code.rfind("\n", 0, i - 1) + 1
            if not f.code[j:i].strip() or re.search(r"[;{}:,]\s*$|^\s*#", f.code[j:i].rstrip("\n")):
                break
            s, i = f.code[j:i] + s, j
        k = [x for x in re.split(r"(?<=;)", s.strip()) if x.strip()]
        return k[-1] if k else s, a
    i = b
    while True:                                             # what follows, over other comments
        m = re.compile(r"\s*").match(f.code, i)
        i = m.end()
        if i >= len(f.code):
            return "", b
        if f.code[i] == "#":
            j = f.code.find("\n", i)
            return f.code[i:j], i
        break
    m = re.compile(r"[^;{}]*[;{}]?").match(f.code, i)
    return m.group(), i


def collect():
    files = [File(os.path.relpath(p, ROOT).replace("\\", "/")) for d in ("src", "include")
             for p in sorted(glob.glob(os.path.join(ROOT, d, "**", "*"), recursive=True)) if p.endswith((".cpp", ".c", ".h"))]
    words = collections.defaultdict(list)
    for f in files:
        for m in re.finditer(r"[A-Za-z_]\w*", f.code):
            words[m.group()].append((f, m.start()))
    out = []
    for f in files:
        for m in NOTE.finditer(f.text):
            if m.group()[0] != "/":
                continue
            t = " ".join(m.group().split())
            kinds = [k for k, r in KINDS if r.search(t)]
            if not kinds:
                continue
            st, p = target(f, m.start(), m.end())
            ty, fn, en = f.around(p)
            ns, sort = names_of(st, en)
            out.append((f, m.start(), t, kinds, ty, fn, ns, sort, p, st))
    return files, words, out


def use_kind(f, p, name):
    a, b = p, p + len(name)
    s = f.code[b:b + 160]
    la, lb = f.row(p)
    m = re.match(r"\s*(?:\[[^\]]*\]|\.\w+)*\s*(?:([-+|&*/^%]|<<|>>)?=(?!=)|(\+\+|--))", s)
    if m:
        return "change" if m.group(1) or m.group(2) else "write"
    if re.search(r"(?:\+\+|--)\s*(?:\w+(?:->|\.))*$", f.code[la:a]):
        return "change"
    if re.search(r"(?:[\w>*&\]]\s+|[*&])$", f.code[la:a]) and re.match(r"\s*(?:\[[^\]]*\]\s*)*[;,:]", s) and not re.search(
            r"\b(?:return|case|else|delete|new|throw)\s*$|[=(+\-?|&<>,/]\s*[*&]?$|[)\]] [*&] ?$", f.code[la:a]):
        ty, fn, en = f.around(p)
        return "decl"
    return "read"


def judge(files, words, c):
    f, pos, t, kinds, ty, fn, ns, sort, p, st = c
    if not ns:
        return "TEXT", []
    hits = []
    infn = fn is not None and sort != "function" and re.match(r"(?:static |const |volatile |register )*[\w:]+[\s*&]+\w+", " ".join(st.split())) and sort == "member"
    for n in ns:
        own = 0
        for g, q in words[n]:
            if g is f and abs(q - p) < len(st) + 400 and f.line(q) in range(f.line(p) - 3, f.line(p + len(st)) + 1):
                own += 1
                continue
            if infn and not (g is f and fn[0] <= q <= fn[1]):
                continue
            k = use_kind(g, q, n)
            if k == "decl" and sort in ("member",):
                continue
            hits.append((g, q, k, n))
    if sort == "function":                                  # its declaration and definition are no uses
        hits = [h for h in hits if not is_proto(*h[:2], h[3])]
    if not hits:
        return "local" if infn else "ok", []
    if VALUE.search(t):
        return ("ok" if settle(c, hits) == "ok" else "LOOK"), hits
    if set(kinds) == {"noread"} and all(h[2] in ("write", "change") for h in hits):
        return "ok", hits
    if set(kinds) == {"nowrite"} and all(h[2] == "read" for h in hits) and "nothing" in t.lower():
        return "ok", hits
    return "LOOK", hits


def is_proto(g, q, n):
    a, _ = g.row(q)
    pre = g.code[a:q]
    if re.search(r"[=(,!?+|&]\s*$|\breturn\s+|->\s*$|\.\s*$|\belse\s+$", pre):
        return False
    if re.search(r"(?:^|[\s*&~])(?:\w+::)*~?$", pre) and re.search(r"\w[\s*&]+(?:\w+::)*~?$|^(?:\w+::)+~?$|^\s*~?$", pre):
        fn = g.around(q)[1]
        return fn is None or q < g.code.find("{", fn[0])
    return False


def resolve():
    """In the container: scratch/claims/uses.json, {name: [[file, line, class, place]]} for the members that claims are about, and
    users.json, {function: [who calls it or points to it]} from the game's code. The class of a use: field_0x.. from the
    compiler (tools/members.py); another name only when a single class has a member of that name."""
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import members
    import image as im
    import refs
    import demangle as dm
    files, words, cl = collect()
    os.environ.setdefault("MEMBERS_JOBS", "3")              # the PC is shared by all lanes
    texts, types, fields, lost = members.index()
    decl = collections.defaultdict(set)
    for (p, c), d in types.decls.items():
        for n in d:
            decl[n].add((p, c))
    funcs, known, uses = set(), set(), []
    for c in cl:
        f, pos, t, kinds, ty, fn, ns, sort, p, st = c
        if sort == "function":
            funcs |= set(ns)
        elif sort in ("member", "assign") and judge(files, words, c)[0] == "LOOK":
            known |= {n for n in ns if n.startswith("field_0x") or len(decl[n]) == 1}
    for n in sorted(known):
        if n.startswith("field_0x"):
            uses += [u for u in fields if u.name == n]
            continue
        key = next(iter(decl[n]))
        for g, q in words[n]:
            if g.path == key[0] and types.decls[key][n].pos == q:
                continue
            fn = g.around(q)[1]
            if not re.search(r"(?:\.|->)\s*$", g.code[max(0, q - 5):q]) and fn and re.search(
                    r"(?<![\w.>])(?!return\b|else\b|case\b|delete\b)[A-Za-z_]\w*(?:\s+[*&]*|[*&]+\s*)%s\b" % n, g.code[fn[0]:q + len(n)]):
                continue                                    # a local variable or a parameter
            uses.append(members.Use(g.path, q, n, key))
    print("%d members, %d functions" % (len(known), len(funcs)))
    line = lambda p, a: texts[p].count("\n", 0, a) + 1
    res = collections.defaultdict(list)
    for n in known:
        res[n] = []
    for u in uses:
        if u.path.startswith("process/"):
            continue
        res[u.name].append([u.path, line(u.path, u.pos), u.owner[1], u.pos])
    for p, a, n, ks in lost:
        if n in known and not p.startswith("process/"):
            res[n].append([p, line(p, a), "?" + ",".join(ks), a])
    d = os.path.join(ROOT, "scratch", "claims")
    os.makedirs(d, exist_ok=True)
    json.dump(res, open(os.path.join(d, "uses.json"), "w"))
    idx = refs.index()
    who = collections.defaultdict(dict)
    for name in im.names():
        img = im.load(name)
        loc = None
        for f in img.funcs:
            q = dm.parse(f.name)
            b = q.base if q else f.name
            b = b.split("::")[-1].split("(")[0]
            if b not in funcs:
                continue
            if name == "main":
                r = idx["idx"].get(f.addr, [])
            else:
                loc = loc or refs.local_index(img)
                r = [(name, a, h) for a, h in loc.get(f.addr, [])] + [x + ("call",) for x in idx["missing"].get(f.name, []) if x[0] != name]
            l = who[b].setdefault(f.demangled, [])
            for n, a, h in r:
                g = im.load(n).in_func(a)
                l.append("%s %s %s" % (n, h, g.demangled if g else im.load(n).label(a)))
    json.dump(who, open(os.path.join(d, "users.json"), "w"))
    print("%d uses, %d not resolved" % (len(uses), len(lost)))


def by_class(files, c, h, uses, lines={}):
    """The hits of a claim about a member that are really of its class, with uses.json."""
    f, pos, t, kinds, ty, fn, ns, sort, p, st = c
    at = {g.path: g for g in files}
    if sort == "assign":                                    # the class of the member in this statement
        own = {k for n in ns for a, l, k, q in uses.get(n, ()) if a == f.path and p - 400 <= q <= p + len(st) + 5 and abs(f.line(q) - f.line(p)) <= 1}
    else:
        own = {ty}
    out = []
    for n in ns:
        if n not in uses:
            return None
        for a, l, k, q in uses[n]:
            if a in at and (k in own or k.startswith("?") and any(o in k for o in own) or k.split("::")[-1] in own or len({x[2] for x in uses[n]}) == 1 and not n.startswith("field_0x")):
                g = at[a]
                j = next((m.start() for m in re.finditer(r"\b%s\b" % n, g.code) if g.line(m.start()) == l), None)
                if j is not None and not (g is f and abs(g.line(j) - f.line(p)) < 1):
                    out.append((g, j, use_kind(g, j, n), n))
    return out


VALUE = re.compile(r"(?:only (?:ever )?set|always|stays) (?:to )?(-?[\d.]+|0x[0-9A-Fa-f]+)\b(?! or)")


def settle(c, h):
    """ok when the real uses do not contradict the comment, WRONG when they do."""
    f, pos, t, kinds, ty, fn, ns, sort, p, st = c
    ks = {x[2] for x in h}
    if not h:
        return "ok"
    m = VALUE.search(t)
    if m:
        def num(x):
            try:
                return float(int(x, 0))
            except ValueError:
                return float(x.rstrip("fF"))
        for g, q, k, n in h:
            if k in ("write", "change"):
                v = re.match(r"\w+\s*(?:\[[^\]]*\])*\s*=\s*(?:\w+(?:\.|->))*[^;]*?(?<![\w.])(-?(?:0x[0-9A-Fa-f]+|[\d.]+f?))\s*[;,]", g.code[q:q + 200])
                if not v or num(v.group(1)) != num(m.group(1)):
                    return "WRONG"
        return "ok" if "only" not in m.group() or ks <= {"write"} else "WRONG"
    if re.search(r"\bnot used\b|\bNot used\b|nothing (?:else )?uses|\bonly (?:set|cleared|counted|written|stored)\b|nothing (?:\w+ )?(?:reads|asks|tests)|never read|function reads", t):
        return "ok" if ks <= {"write", "change"} and not re.search(r"\b[Nn]ot used\b|nothing uses", t) else "WRONG"
    if re.search(r"nothing (?:ever )?(?:sets|changes)|never set|always|stays", t):
        return "ok" if ks <= {"read"} else "WRONG"
    return "LOOK"


def unused():
    """In the container: process/leads/unused.md: functions that nothing calls or points to, and members whose name stands only in
    their declaration, when no comment beside them says so."""
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import members
    import image as im
    import refs
    import demangle as dm
    files, words, cl = collect()
    said = {n for c in cl for n in c[6]}
    noted = set()                                           # (file, line) of the claims, for a comment above a group
    for c in cl:
        noted |= {(c[0].path, c[0].line(c[1]) + i) for i in range(3)}
    where = collections.defaultdict(list)
    for f in files:
        for a, b, e, k, n in f.scopes:
            if k == "func":
                i = f.code.rfind(n, a, b)
                if i >= 0:
                    where[n].append((f.path, f.line(i)))
    idx, funcs = refs.index(), collections.defaultdict(list)
    for name in im.names():
        img = im.load(name)
        loc = refs.local_index(img)
        for f in img.funcs:
            r = idx["idx"].get(f.addr, []) if name == "main" else loc.get(f.addr, [])
            if name != "main":
                r = r + [x for x in idx["missing"].get(f.name, []) if x[0] != name]
            r = [x for x in r if len(x) == 2 and not f.addr <= x[0] < f.addr + f.size or len(x) == 3 and not (
                x[0] == name and f.addr <= x[1] < f.addr + f.size)]      # a function that calls itself
            q = dm.parse(f.name)
            b = (q.base if q else f.name).split("::")[-1].split("(")[0]
            if r or f.name.startswith("_GLOBAL_") or b in said or b not in where:
                continue
            funcs[f.demangled].append(name)
    types = members.Types(members.load())
    mem = collections.defaultdict(list)
    for (p, c), d in sorted(types.decls.items()):
        for n, x in d.items():
            if "(" in x.stmt or n in said or len(words[n]) != 1 or n.startswith(("pad", "field_0x")):
                continue
            g, q = words[n][0]
            if (g.path, g.line(q)) not in noted:
                mem[p + " " + c].append(n)
    out = ["# What nothing uses and no comment says", "",
           "Made by `tools/dk.sh python3 process/notes/claims.py --unused`. Not commented in the source on purpose.", "",
           "## Functions: no call and no pointer in the program or a module (%d)" % len(funcs), "",
           "Virtual functions stand in a table and are not listed. An inline function that the compiler never wrote out has no address either.", ""]
    by = collections.defaultdict(list)
    for n, l in funcs.items():
        b = re.split(r"\(", n)[0].split("::")[-1]
        by[where[b][0][0] if len(where[b]) == 1 else "in several files (%s)" % ", ".join(l[:3])].append(re.split(r"\(", n)[0])
    out += ["- %s (%d): %s" % (k, len(v), ", ".join("`%s`" % n for n in sorted(set(v)))) for k, v in sorted(by.items())]
    out += ["", "## Members: the name stands only in its declaration (%d; those called field_0x.. or pad.. are left out)" % sum(map(len, mem.values())), ""]
    out += ["- %s: %s" % (k, ", ".join("`%s`" % n for n in v)) for k, v in sorted(mem.items())]
    open(os.path.join(ROOT, "process", "leads", "unused.md"), "w", encoding="utf-8", newline="\n").write("\n".join(out) + "\n")
    print("%d functions, %d members" % (len(funcs), sum(map(len, mem.values()))))


def main():
    if "--unused" in sys.argv:
        return unused()
    if "--resolve" in sys.argv:
        return resolve()
    out = os.path.join(ROOT, "scratch", "claims")
    if "-o" in sys.argv:
        out = sys.argv[sys.argv.index("-o") + 1]
    os.makedirs(out, exist_ok=True)
    files, words, cl = collect()
    res = collections.defaultdict(list)
    uses = os.path.join(ROOT, "scratch", "claims", "uses.json")
    uses = json.load(open(uses)) if os.path.exists(uses) else {}
    for c in cl:
        v, h = judge(files, words, c)
        if v == "LOOK" and c[7] in ("member", "assign"):
            r = by_class(files, c, h, uses)
            if r is not None:
                h, v = r, settle(c, r)
        f, pos, t, kinds, ty, fn, ns, sort, p, st = c
        r = "%s:%d [%s] %s %s%s: %s" % (f.path, f.line(pos), "+".join(kinds), sort, ty + "::" if ty else "", ",".join(ns), t)
        r += "".join("\n        %s:%d %s | %s" % (g.path, g.line(q), k, g.text[slice(*g.row(q))].strip()[:150]) for g, q, k, n in h[:12])
        if len(h) > 12:
            r += "\n        ... %d uses" % len(h)
        res[v].append(r)
    for v, l in res.items():
        open(os.path.join(out, v + ".txt"), "w", encoding="utf-8", newline="\n").write("\n".join(l) + "\n")
    print("%d claims: %s" % (len(cl), ", ".join("%s %d" % (v, len(l)) for v, l in sorted(res.items()))))


if __name__ == "__main__":
    main()
