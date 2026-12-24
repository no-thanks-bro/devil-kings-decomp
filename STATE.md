# State

**Where we are: phase 0 (the foundation) of `process/queue.md` runs; nothing decompiled yet (0%). Parts F1, F2,
F3 and F4 are at work in lanes 1 to 4** (since 24 December 2026). Next: F5 and F6.

## What is known (measured during the set-up, 24 December 2026)

- Goal in numbers: **5,540 distinct game functions, 1,788,892 bytes** (main 4,068 / 1,101,584; modules 1,472 / 687,308). Libraries of
  Sony and CRI and the compiler's runtime stay assembly and do not count. About 37% of the size of our *Resident Evil 4*.
- Main program `SLUS_212.97` (2,956,308 bytes) and 80 modules from `LINKDATA/LINKDATA.AFS`; hashes in `config/checksums.sha1`.
- 98.2% (main) and 99.6% (modules) of the game functions have their real name, class and parameter types.
- 516 groups of near-copies hold 2,322 functions. `cPlNN` and `cEPlNN` are one source for two modules.
- Compiler: SN GCC 2.95.3 build 1.36, `-O2 -G0`, one setting. Small open questions: part F2.
- The source of *Resident Evil 4* is no starting point (0.4% of the code is alike), only its tools and what it taught about the compiler.
  As a reference: its C sound library and `pen_cloth`.
- `tools/verify.sh --clean` passes in 16 seconds: 35 of 81 files identical, all from assembly.

## Decisions

- Every distinct game function counts once, main and modules together.
- Every lane lands its own work.
- Effort medium for normal parts, high for hard ones; tested at the start of the mass work (`process/playbook.md` §4).

## Approvals by the user

| what | state |
| --- | --- |
| Compiler builds from the public collection `decompme/compilers` | allowed for *Resident Evil 4*; the same build is already in `tools/compilers/`. Nothing to download |
| The changed copy of the compiler (`tools/late_loads.py`), said openly in `README.md` | **allowed** (24 December 2026): it is the default profile. Do not ask again. Part F2 tests both of its rules on more functions and keeps only what this game needs; if none is needed, back to the unchanged compiler |
| Small assembly helpers that the original programmers wrote themselves | **ask once**, when the first one is needed (short, without jargon; go on with other parts meanwhile). The user has said they will say yes; after that yes the main session decides every further case and never asks again. Write the yes here |
| Publishing on GitHub, every landing at once | allowed |

## Progress log (one line per checkpoint)

- 2026-12-24: set up.
