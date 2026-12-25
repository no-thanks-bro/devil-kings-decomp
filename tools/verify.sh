#!/usr/bin/env bash
# The full check of this checkout. Exit 0 only when everything holds.
#
#   tools/verify.sh            incremental: rules, configure, build, hashes, every C function, the headers
#   tools/verify.sh --clean    the same from an empty build/ and asm/ (the full proof);
#                              nothing comes from the store of finished results (tools/store.py)
#
# Prints "progress: ..." (from the build), "store: ..." (how many results were taken from it) and, last, "VERIFY PASS - files: <n> of 81 identical, ..."
# (which names the files of config/not_rebuilt.txt) or "VERIFY FAIL - <why>".
# The whole check runs in build/tree/, a copy of this checkout made at the start (tools/tree.py: every file
# compared by content), so an edit during the check does not mix two states. tools/land.sh checks its snapshot of the
# lane in the same way, in a checkout of its own (build/land/).
# The expected hashes are config/checksums.sha1, written once from the disc by
# tools/extract.py. Neither that file nor this script is ever changed to make a check pass.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."
fail() { echo "VERIFY FAIL - $*"; exit 1; }
if [ "${1:-}" != --inside ]; then
    export DK_TIMEOUT="${DK_TIMEOUT:-1800}"
    case "${1:-}" in
    "")      out="$(tools/dk.sh python3 tools/tree.py bash tools/verify.sh --inside 2>&1)"; rc=$? ;;
    --clean) out="$(tools/dk.sh python3 tools/tree.py --clean bash tools/verify.sh --inside 2>&1)"; rc=$? ;;
    -h|--help) sed -n '2,/^set -u/p' tools/verify.sh | sed '$d; s/^# \{0,1\}//'; exit 0 ;;
    *)       fail "unknown option $1" ;;
    esac
    echo "$out"
    last="$(echo "$out" | tail -1)"
    [ $rc -eq 0 ] && case "$last" in "VERIFY PASS - "*) exit 0 ;; esac
    case "$last" in "VERIFY FAIL - "*) exit 1 ;; esac
    fail "the check did not come to its end (exit $rc)"
fi

case "$(pwd -P)" in /work/build/tree|/work/build/land/build/tree) ;; *) fail "--inside is only for this script itself and tools/land.sh" ;; esac
rm -f build/store_count; export STORE_COUNT="$PWD/build/store_count"
t0=$EPOCHREALTIME; t1=$t0; took=""
lap() { local t=$EPOCHREALTIME; took="$took $1 $(( (${t/./} - ${t1/./}) / 100000 ))"; t1=$t; }     # in tenths of a second
python3 tools/check_rules.py || fail "code rules (see above)"
lap rules
# The outputs go first: a link that fails must never leave an old, good file to be hashed.
rm -rf build/out || fail "could not empty build/out"
if [ ! -e build/split/stamp ]; then      # from nothing: the modules do not have to wait for the assembly of the main program
    { python3 configure.py --modules && nice -n 15 ninja -j 8 -k 20 -f build/modules.ninja; } >build/modules.log 2>&1 & modules=$!
    python3 tools/split.py || fail "tools/split.py"
    wait $modules || { grep -v '^\[' build/modules.log | tail -60; fail "the build of the modules"; }
    lap from_nothing
fi
python3 configure.py || fail "configure.py"
lap configure
ninja -j 8 -k 20 >build/ninja.log 2>&1 || { grep -v '^\[' build/ninja.log | tail -60; fail "the build"; }
tail -1 build/ninja.log
lap build
# build/out/ mirrors disc/: every file listed in config/checksums.sha1 is built and hashed. The ones of
# config/not_rebuilt.txt are compared part by part; only the place of one relocation entry may differ. They are not
# counted as identical and are named on the last line.
files="$(python3 tools/check_files.py)" || { echo "$files"; fail "a rebuilt file differs from the game's or is missing"; }
files="$(echo "$files" | tail -1)"
lap hashes
python3 tools/progress.py || fail "tools/progress.py (a function that is C does not match, or is not compared: the lines above say what to add where; or the count is broken)"
lap functions
# What the compiled sources do not show: a header that is not complete by itself, a comment with a wrong place or size.
headers="$(python3 tools/check_headers.py)" || { echo "$headers"; fail "a header contradicts the game (tools/check_headers.py, the lines above)"; }
lap headers; t1=$t0; sum="$took"; took=""; lap all
echo "timing in tenths of a second:$took =$sum"
python3 tools/store.py --summary build/store_count
echo "VERIFY PASS - $files"
