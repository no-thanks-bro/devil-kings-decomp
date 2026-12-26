#!/usr/bin/env python3
"""The compiler of the game's C++: a copy of SN's build 1.36 with two rules switched off.

    python3 tools/late_loads.py        makes the copy when it is not there (configure.py and cc.py do it too)

Build 1.36 is the only one that was tried on this game, and it is not exactly the one of the game. These two rules
do not show in the game's code; docs/compiler.md names the functions that prove it. The copy has five bytes changed for them; nothing else is different.

1. Late loads (fixed_scalar_and_varying_struct_p in GCC's alias.c): a store to a member through a pointer cannot
   change a plain variable. Build 1.36 therefore loads such a variable before the store, or keeps the value it has.
   The game's code loads the variable after the store in every place found so far. The first three bytes of this
   function are replaced by "return 0".
2. One constant of two widths (combine_movables in GCC's loop.c): inside a loop, a constant for a byte or a 16-bit
   member shares the register of the same constant for an int. The game's code has two registers in every place found
   so far. Two bytes make the jump "not an integer: not joined" unconditional. Constants of the same width are joined as before.

The original, tools/compilers/ee-gcc2.95.3-136/, is only read. The copy is build/compilers/late_loads/cc1plus.exe,
outside of git like the original. Both are checked by their sha1, the copy at every use.
"""
import hashlib
import os
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FROM = "tools/compilers/ee-gcc2.95.3-136/lib/gcc-lib/ee/2.95.3/cc1plus.exe"
COPY = "build/compilers/late_loads/cc1plus.exe"         # the profile in config/compiler.json names it
SHA1_FROM = "2e7192cd633a2a04f2a78fe84e4ac0fdbd6867ad"
SHA1_COPY = "850921e25a937f4fb32969f6366b12e3c43a6a24"
START = bytes.fromhex("538b5c240c55568b7424108b6b08578b46048b7e08f6c480")     # of the function: push ebx; mov ebx, [esp+12]; ...
RETURN_0 = bytes.fromhex("31c0c3")                                            # xor eax, eax; ret
WIDTHS = bytes.fromhex("83b888e45f00010f8598000000")                          # cmp mode_class[eax*4], MODE_INT; jne not_joined
NEVER = bytes.fromhex("83b888e45f000190e998000000")                           # cmp ...; nop; jmp not_joined


def changed(data):
    """The contents of the original -> those of the copy. Raises ValueError."""
    if hashlib.sha1(data).hexdigest() != SHA1_FROM:
        raise ValueError("%s is not build 1.36 (sha1)" % FROM)
    for old, new in ((START, RETURN_0), (WIDTHS, NEVER)):
        if data.count(old) != 1:
            raise ValueError("a place to change is not there exactly once")
        i = data.index(old)
        data = data[:i] + new + data[i + len(new):]
    if hashlib.sha1(data).hexdigest() != SHA1_COPY:
        raise ValueError("the copy is not as expected (sha1)")
    return data


def read(path):
    try:
        with open(path, "rb") as f:
            return f.read()
    except OSError:
        return b""


def make(root=ROOT):
    """The copy, made anew when it is missing or damaged -> its path in the repo. Raises ValueError."""
    dst = os.path.join(root, COPY)
    if hashlib.sha1(read(dst)).hexdigest() != SHA1_COPY:
        data = changed(read(os.path.join(root, FROM)))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        fd, tmp = tempfile.mkstemp(dir=os.path.dirname(dst))        # several may do this at the same time
        with os.fdopen(fd, "wb") as f:
            f.write(data)
        os.chmod(tmp, 0o755)
        os.replace(tmp, dst)
    return COPY


if __name__ == "__main__":
    if sys.argv[1:]:
        sys.exit(__doc__)
    try:
        print(make())
    except ValueError as e:
        sys.exit("late_loads.py: %s" % e)
