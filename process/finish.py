#!/usr/bin/env python3
"""Makes process/finish.patch anew, and a rehearsal copy of the finished repository. On the host, in any checkout:

    python process/finish.py DIR [--patch FILE]

DIR must not exist. It becomes a clone of the last commit on main, without a remote, without the files of REMOVED and with the
edits of the patch (the committed one of this checkout, or FILE). What the patch changed is then written as the new
process/finish.patch, behind the head of the old one. Last, every line of the copy is shown that still speaks of our way of
working: judge each. Never call tools/dk.sh in the copy as it is: it would take the container devilkings-main.

"CONFLICT": the places have git's marks. Mend them in DIR, then:  python process/finish.py DIR --again
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PATCH = os.path.join(HERE, 'process', 'finish.patch')
REMOVED = ['process', 'CLAUDE.md', 'STATE.md', '.claude', 'tools/land.sh', 'tools/lane.sh', 'tools/push.sh', 'tools/agent_cost.py',
           'tools/check_personal.sh']
# README.md is written by hand for the finish. src/ and include/ speak of landings and queues of the game: read those hits with care.
WORDS = (r'\blanes?\b|\b(sub-?)?agents?\b|\bland(s|ed|ing)?\b|\bpark(ed|ing)?\b|\bclaude\b|\bopus\b|STATE\.md|\bplaybook|\bprocess/|\bleads? file|'
         r'main session|\ba session\b|protected file|check_personal|agent_cost|coauthor|usage limit|\bbatch ?[0-9]|dk\.ps1')
GAME = r'^(src|include)/|landing pad|README\.md'


def git(*a, cwd, ok=(0,)):
    p = subprocess.run(['git', '-c', 'core.autocrlf=false', *a], cwd=cwd, capture_output=True)
    if p.returncode not in ok:
        sys.exit('git %s: %s' % (a[0], p.stderr.decode('utf-8', 'replace')))
    return p


def main():
    args = sys.argv[1:]
    if not args or args[0].startswith('-'):
        sys.exit(__doc__)
    copy, again = os.path.abspath(args[0]), '--again' in args
    old = os.path.abspath(args[args.index('--patch') + 1]) if '--patch' in args else PATCH
    if not again:
        if os.path.exists(copy):
            sys.exit('%s exists already' % args[0])
        common = git('rev-parse', '--path-format=absolute', '--git-common-dir', cwd=HERE).stdout.decode().strip()
        git('clone', '-q', '--no-hardlinks', '--single-branch', '--branch', 'main', os.path.dirname(common), copy, cwd=HERE)
        git('remote', 'remove', 'origin', cwd=copy)
        git('rm', '-r', '-q', *REMOVED, cwd=copy)
        p = git('apply', '--index', '--3way', old, cwd=copy, ok=(0, 1))
        if p.returncode:
            print(p.stderr.decode('utf-8', 'replace'))
            sys.exit('CONFLICT: mend it in the copy, then call this again with --again')
    names = git('diff', 'HEAD', '--name-only', '--diff-filter=AM', cwd=copy).stdout.decode().split()
    if git('grep', '-lE', '^(<<<<<<<|>>>>>>>) ', '--', *names, cwd=copy, ok=(0, 1)).stdout:
        sys.exit('CONFLICT: there are still marks in the copy')
    diff = git('diff', '--no-color', '--full-index', 'HEAD', '--', *[n for n in names if n != 'README.md'], cwd=copy).stdout
    with open(PATCH, 'rb') as f:
        head = f.read().partition(b'diff --git ')[0]
    with open(PATCH, 'wb') as f:
        f.write(head + diff)
    print('on %s: %d files, +%d -%d' % ((git('log', '-1', '--format=%h', cwd=copy).stdout.decode().strip(), len(names)) + tuple(
        len(re.findall(rb'(?m)^\%s(?!\%s\%s)' % (c, c, c), diff)) for c in (b'+', b'-'))))
    for x in git('grep', '-nIiE', WORDS, cwd=copy, ok=(0, 1)).stdout.decode('utf-8', 'replace').splitlines():
        if not re.search(GAME, x):
            print('LOOK ' + x[:200])


main()
