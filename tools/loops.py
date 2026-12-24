#!/usr/bin/env python3
"""Which constants and addresses the compiler takes out of a loop, and why.

  loops.py SRC FUNC [--variants FILE] [--flags "-O2"]

The pass "loop" runs twice. In each run it goes through the constants of a loop in their order and moves one out when
    T * savings * life >= number of instructions in the loop       (T falls by 3 with each one that is moved)
What the first run leaves behind can be moved by the second, behind the others: so one instruction more or less in the
loop changes which constants are moved and in which order, and with it their saved registers. An instruction more that is
gone at the end: a getter, a local of another width (u32 for a u8), an index in place of a pointer.
Prints for the function (or for each version, the format of try.py --variants) every loop with its instructions and what
was moved out of it.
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
from gcse import ROOT, section  # noqa: E402


def report(source, name, flags):
    with tempfile.TemporaryDirectory(dir=os.path.join(ROOT, 'build')) as d:
        with open(os.path.join(d, 'x.cpp'), 'w', encoding='utf-8', newline='\n') as f:
            f.write(source)
        text = subprocess.run([sys.executable, 'tools/cc.py', os.path.join(d, 'x.cpp'), '-E'], cwd=ROOT, capture_output=True)
        with open(os.path.join(d, 'x.i'), 'wb') as f:
            f.write(text.stdout)
        r = subprocess.run(['wibo', os.path.join(ROOT, late_loads.COPY), '-quiet'] + flags.split() +
                           ['-G0', '-g', '-fno-exceptions', '-ds', '-dL', '-dumpbase', 'x.i', 'x.i', '-o', 'x.s'],
                           cwd=d, capture_output=True)
        if r.returncode:
            return 'does not compile'
        with open(os.path.join(d, 'x.i.loop'), errors='replace') as f:
            part = section(f.read(), name)
        with open(os.path.join(d, 'x.i.cse'), errors='replace') as f:
            before = section(f.read(), name)
    value = {}
    for no, body in re.findall(r'\(set \(reg\S* (\d+)\)\s+(\(.*?)\) (?:-?\d+ \{|-1 )', before, re.S):
        body = re.sub(r'\(const_int (-?\d+) \[[^]]*\]\)', r'\1', ' '.join(body.split()))
        value.setdefault(no, body[:70])
    lines = []
    for m in re.finditer(r'^Loop from \d+ to \d+: (\d+) real insns|^Insn (\d+): regno (\d+) \(life (\d+)\),(.*)$', part, re.M):
        if m[1]:
            lines.append('  loop of %s instructions' % m[1])
        else:
            saved = re.search(r'savings (\d+)', m[5])
            lines.append('    %-6s r%s life %s savings %s  %s' % ('moved' if 'moved to' in m[5] else 'stays', m[3], m[4],
                                                                  saved[1] if saved else '?', value.get(m[3], '')))
    return '\n'.join(lines) or '  no loop'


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
        sys.exit('loops.py: %s has no line %s' % (a.src, line))
    with ThreadPoolExecutor(8) as pool:
        texts = [source.replace(line, parts[0] + parts[i + 1]) for i in range(1, len(parts), 2)]
        for key, text in zip(parts[1::2], pool.map(lambda t: report(t, name, a.flags), texts)):
            print('%s:\n%s' % (key, text))


if __name__ == '__main__':
    main()
