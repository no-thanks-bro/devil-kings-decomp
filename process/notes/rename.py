"""Whole words get another name: python3 process/notes/rename.py OLD=NEW [OLD=NEW ...] FILE [FILE ...]   (globs; none = src and include)

Strings stay as they are. A NEW that stands in a file already is named and nothing is written, unless --join is given."""
import glob
import re
import sys

args = sys.argv[1:]
join = "--join" in args
args = [a for a in args if a != "--join"]
names = dict(a.split("=") for a in args if "=" in a)
files = [f for a in args if "=" not in a for f in glob.glob(a)] or [f for d in ("src/*.*", "src/modules/*.*", "include/*.h") for f in glob.glob(d)]
pat = re.compile(r'"(?:\\.|[^"\\\n])*"|\b(' + "|".join(names) + r")\b")
done = {}
for f in files:
    t = open(f, encoding="utf-8", newline="").read()
    for new in names.values():
        if not join and re.search(r"\b%s\b" % new, t) and re.search(r"\b(%s)\b" % "|".join(o for o, n in names.items() if n == new), t):
            sys.exit("%s: %s is there already" % (f, new))
    n = pat.sub(lambda m: names[m.group(1)] if m.group(1) else m.group(), t)
    if n != t:
        done[f] = n
for f, n in done.items():
    open(f, "w", encoding="utf-8", newline="").write(n)
    print(f)
