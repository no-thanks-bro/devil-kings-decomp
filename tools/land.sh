#!/usr/bin/env bash
# Land this lane's work on main: check, commit, rebase, check again if main moved, publish.
# The only way anything reaches main. Every lane does it for itself, so there is no separate
# "build agent" that finished work has to wait for.
#
#   .lanes/<N>/tools/land.sh "<what was done>"       from a lane
#   tools/land.sh --main "<what>" <paths...>         the main session: commits only these paths
#                                                    (docs and planning; nothing is built)
#
# The credit line at the end of each commit is the one of process/coauthor.txt; it is added where it is missing.
# Env:
#      ALLOW_PROTECTED=1                only when the task itself says to change a protected file
#
# Last line: "RESULT: LANDED <hash> | <message>"  or  "RESULT: NOT LANDED - <why>" (work stays
# in the lane; fix it and run this again).
set -u
export TZ=UTC
cd "$(dirname "${BASH_SOURCE[0]}")/.."
ROOT="$(pwd -P)"; MAIN="$(cd "$(git rev-parse --git-common-dir)/.." && pwd -P)"
LOCK="$MAIN/.git/land.lock"; HELD=0
PROTECTED='^(CLAUDE\.md|\.claude/|config/(checksums\.sha1|not_rebuilt\.txt)|tools/(verify|land|lane|push|check_personal)\.sh|tools/(check_rules|check_files|objcmp|progress|selftest)\.py|docker/)'
release() { [ $HELD = 1 ] && rm -rf "$LOCK"; HELD=0; }
trap release EXIT
no() { echo "RESULT: NOT LANDED - $*"; exit 1; }
take() {   # one landing at a time; a lock older than 30 minutes belongs to a dead run
    local i=0
    until mkdir "$LOCK" 2>/dev/null; do
        [ -n "$(find "$LOCK" -maxdepth 0 -mmin +30 2>/dev/null)" ] && rm -rf "$LOCK"
        i=$((i + 1)); [ $i -le 300 ] || no "waited 10 minutes for another landing; run it again"
        sleep 2
    done; HELD=1
}
CREDIT="$(head -1 process/coauthor.txt 2>/dev/null || true)"
msgargs() { ARGS=(-m "$1"); [ -n "$CREDIT" ] && ARGS+=(-m "$CREDIT"); return 0; }
uncredited() {   # the commits of the lane without the credit line
    local c; [ -n "$CREDIT" ] || return 0
    for c in $(git rev-list "$(git merge-base main HEAD)..HEAD"); do git log -1 --format=%B "$c" | grep -qxF "$CREDIT" || echo "$c"; done
}

if [ "${1:-}" = --main ]; then
    [ "$ROOT" = "$MAIN" ] || no "--main is for the main folder"
    [ $# -ge 3 ] || no "usage: tools/land.sh --main \"<what>\" <paths...>"
    what="$2"; shift 2
    for p in "$@"; do case "$p" in src/*|include/*|src|include|config/*|config) no "code lands from a lane, not from the main folder ($p)" ;; esac; done
    take; git add -A -- "$@" || no "git add failed"
    msgargs "$what"
    git commit -q --only "${ARGS[@]}" -- "$@" || no "git commit failed (see above)"
    release; tools/push.sh | tail -1
    echo "RESULT: LANDED $(git rev-parse --short HEAD) | $what"; exit 0
fi

[ "$ROOT" != "$MAIN" ] || no "run a lane's own copy: .lanes/<N>/tools/land.sh"
[ $# -eq 1 ] && [ -n "$1" ] || no "usage: tools/land.sh \"<what was done>\""
what="$1"; branch="$(git rev-parse --abbrev-ref HEAD)"
case "$branch" in lane/*) ;; *) no "this folder is on '$branch', not on a lane branch" ;; esac

# Files that this landing would set back to a state main had before: the sign of old files put on top
# of a newer main (after "git reset --soft main", for example), which takes back what others landed.
undone() {
    local base old; base="$1"
    old="$(git rev-parse -q --verify "$base~60" || git rev-list --max-parents=0 HEAD | tail -1)"
    { git log --raw --no-abbrev --no-renames --format= "$old..$base"; echo =; git diff --raw --no-abbrev --no-renames "$base" "$2"
    } | awk -F'\t' '/^=$/ {now = 1; next} !/^:/ {next} {split($1, x, " ")}
        !now {was[$2 "\t" x[3]] = 1; next}
        $2 !~ /^(README\.md|docs\/progress-|process\/parked\/)/ && ($2 "\t" x[4]) in was {print $2}'
}
check() { out="$(tools/verify.sh 2>&1)"; rc=$?; echo "$out" | tail -25; [ $rc -eq 0 ]; }
git add -A
if ! git diff --cached --quiet; then
    tree="$(git write-tree)"
    check || no "the check failed in the lane"
    git add -A; [ "$(git write-tree)" = "$tree" ] || no "files were changed during the check; run it again"
    msgargs "$what"
    git commit -q "${ARGS[@]}" || no "git commit failed (a PERSONAL CHECK FAIL names the file and line)"
fi
[ "$(git rev-list --count main..HEAD)" -gt 0 ] || no "nothing to land"
if [ -n "$(uncredited)" ]; then
    export CREDIT
    git rebase -q "$(git merge-base main HEAD)" --exec 'git log -1 --format=%B | grep -qxF "$CREDIT" || git log -1 --format=%B | git interpret-trailers --trailer "$CREDIT" | git commit -q --amend -F -' ||
        no "could not add the credit line to the commits"
fi
# A rebase continued by hand stores the local time zone, which the push refuses: store UTC.
if git log --format=%cd --date=format:%z main..HEAD | grep -qvx -F '+0000'; then
    git rebase -q --force-rebase "$(git merge-base main HEAD)" || no "could not store the commit times in UTC"
fi
bad="$(git diff --name-only main...HEAD | grep -E "$PROTECTED" || true)"
[ -z "$bad" ] || [ "${ALLOW_PROTECTED:-0}" = 1 ] || no "protected files changed: $(echo $bad)"

# Optimistic: check outside the lock, land only if main has not moved meanwhile. After two
# misses the lock is held during the check, so a lane can never starve.
for try in 1 2 3; do
    [ $try = 3 ] && take
    base="$(git rev-parse main)"
    if [ "$(git merge-base main HEAD)" != "$base" ]; then
        git rebase -q main || { f="$(git diff --name-only --diff-filter=U | tr '\n' ' ')"; git rebase --abort
            no "conflict with main in: $f(run 'git rebase main' in the lane, resolve, 'git rebase --continue', land again)"; }
        check || no "the check fails on top of the current main: another lane changed something this work uses"
    elif [ -z "${out:-}" ]; then check || no "the check failed in the lane"; fi
    [ $try = 3 ] || take
    [ "$(git rev-parse main)" = "$base" ] && break
    release
done
u="$(undone "$(git merge-base main HEAD)" HEAD)"
[ -z "$u" ] || [ "${ALLOW_UNDO:-0}" = 1 ] || { echo "$u" | head -20
    no "$(echo "$u" | wc -l) files (above) would go back to an older state and undo what others landed. To join commits use 'git reset --soft \$(git merge-base main HEAD)', never 'main'; if it is meant: ALLOW_UNDO=1"; }
# The number in README.md changes only here, under the lock, so lanes never conflict on it.
prog="$(echo "$out" | grep '^progress:' | tail -1)"; apart="$(echo "$out" | grep '^apart:' | tail -1)"
case "$prog" in *functions*)
    tools/dk.sh python3 tools/progress_svg.py "$prog" "$apart" >/dev/null || no "tools/progress_svg.py failed"
    git add README.md docs/progress-dark.svg docs/progress-light.svg
    git diff --cached --quiet || git commit -q --amend --no-edit || no "could not add the progress display" ;;
esac
git -C "$MAIN" merge -q --ff-only "$branch" || no "main could not take the commit (uncommitted changes in the main folder touch the same files?)"
release
tools/push.sh | tail -1
echo "RESULT: LANDED $(git rev-parse --short HEAD) | $what | ${prog#progress: }${apart:+ | $apart}"
