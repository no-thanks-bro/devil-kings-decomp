#!/usr/bin/env python3
"""Why two values that are kept over a loop lie on each other's place on the stack (-O2 only).

  gcse.py SRC FUNC [--variants FILE] [--flags "-O2"]

The pass "gcse" gives each expression it keeps (an address, x + 1, a + b) a register, in the order of its hash table;
those that find no register get their place on the stack in that order. Prints for the function (or for each version of
it, the format of try.py --variants): instructions in front of the pass, size of the table, the expressions in order.

  size of the table = (instructions + 2) / 2, made odd (a little more when labels are counted)
  place of `register r + number c`:  (13258 + r + c) mod size      frame address: r = 1; the first parameter: r = 116
  place of `float register a + b`:   (13906 + a + b) mod size
So the order changes with the number of instructions and with the numbers of the registers, that is with the variables
declared in front: also with those that are declared at the top of the function instead of in their block.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import late_loads  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def section(text, name):
    for part in re.split(r'\n;; Function ', text):
        if re.search(r'\b%s\b' % re.escape(name), part.split('\n')[0]):
            return part
    sys.exit('gcse.py: no function "%s"' % name)


def report(source, name, flags):
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, 'build')) as d:
        with open(os.path.join(d, 'x.cpp'), 'w', encoding='utf-8', newline='\n') as f:
            f.write(source)
        text = subprocess.run([sys.executable, 'tools/cc.py', os.path.join(d, 'x.cpp'), '-E'], cwd=ROOT, capture_output=True)
        with open(os.path.join(d, 'x.i'), 'wb') as f:
            f.write(text.stdout)
        r = subprocess.run(['wibo', os.path.join(ROOT, late_loads.COPY), '-quiet'] + flags.split() +
                           ['-G0', '-g', '-fno-exceptions', '-dG', '-ds', '-dumpbase', 'x.i', 'x.i', '-o', 'x.s'],
                           cwd=d, capture_output=True)
        if r.returncode:
            return 'does not compile'
        with open(os.path.join(d, 'x.i.gcse'), errors='replace') as f:
            part = section(f.read(), name)
        with open(os.path.join(d, 'x.i.cse'), errors='replace') as f:
            count = len(re.findall(r'^\((?:jump_|call_)?insn', section(f.read(), name), re.M))
    m = re.search(r'Expression hash table \((\d+) b', part)
    if not m:
        return 'nothing is kept'
    table = part[m.start():part.index('\nPRE')]
    exprs = {a: (h, ' '.join(b.split())) for a, h, b in
             re.findall(r'^Index (\d+) \(hash value (\d+)\)\n(.*?)(?=^Index|\Z)', table, re.S | re.M)}
    seen = []
    for e, _ in re.findall(r'\(expression (\d+)\) in bb \d+, reaching reg is (\d+)', part):
        if e not in seen:
            seen.append(e)
    lines = ['%s instructions, table of %s' % (count, m[1])]
    for e in seen:
        h, t = exprs[e]
        t = re.sub(r'\(reg[^ ]* (\d+)(?: \w+)?\)', r'r\1', t)
        lines.append('    %4s  %s' % (h, re.sub(r'\(const_int (-?\d+) \[[^]]*\]\)', r'\1', t)[:100]))
    return '\n'.join(lines)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('src')
    p.add_argument('func', help='mangled name')
    p.add_argument('--variants')
    p.add_argument('--flags', default='-O2')
    a = p.parse_args()
    with open(a.src, encoding='utf-8') as f:
        source = f.read()
    name = a.func.split('__')[0]
    if not a.variants:
        print(report(source, name, a.flags))
        return
    with open(a.variants, encoding='utf-8') as f:
        parts = re.split(r'^//== (\S+)\n', f.read(), flags=re.M)
    line = 'INCLUDE_ASM(%s);' % a.func
    if line not in source:
        sys.exit('gcse.py: %s has no line %s' % (a.src, line))
    with ThreadPoolExecutor(8) as pool:
        texts = [source.replace(line, parts[0] + parts[i + 1]) for i in range(1, len(parts), 2)]
        for key, text in zip(parts[1::2], pool.map(lambda t: report(t, name, a.flags), texts)):
            print('%s: %s' % (key, text))


if __name__ == '__main__':
    main()
