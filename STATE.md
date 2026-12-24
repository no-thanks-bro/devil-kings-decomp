# State

**Where we are: 28.0% (24 December 2026, afternoon): 2,244 of 5,540 functions.** Rooms, sound library, memory, files, 2D and text classes, movement, scenery, collision,
game and scenario are written. `process/queue.md` says which part each of the lanes 1 to 12 has. The agents were at work when a usage limit came: their unlanded work is in `.lanes/N`
(`tools/lane.sh status`). Wake them (playbook section 6), or give the same part to a new agent in the same lane, which begins with the lane's own changes.
`decomp-wall` does large class functions very well (cEmBase: 13 of 13, 17 KB, no forced place): use it for large and hard functions at once, `decomp-worker` for files of small ones.

## What is known (measured during the set-up, 24 December 2026)

- Goal in numbers: **5,540 distinct game functions, 1,788,892 bytes** (main 4,068 / 1,101,584; modules 1,472 / 687,308). Libraries of
  Sony and CRI and the compiler's runtime stay assembly and do not count. About 37% of the size of our *Resident Evil 4*.
- Main program `SLUS_212.97` (2,956,308 bytes) and 80 modules from `LINKDATA/LINKDATA.AFS`; hashes in `config/checksums.sha1`.
- 98.2% (main) and 99.6% (modules) of the game functions have their real name, class and parameter types.
- Source files: main 167, modules 137 (`process/notes/units.md`: sizes, owners of the classes, sisters, how sure the borders are).
- 516 groups of near-copies hold 2,322 functions. `cPlNN` and `cEPlNN` are one source for two modules.
- Compiler: SN GCC 2.95.3 build 1.36; C++ `-O2 -G0 -fno-exceptions` with the changed copy (both rules needed: 67 of 67 sample functions,
  56 without), C `-O2 -G0` unchanged. Settled, `docs/compiler.md`.
- The source of *Resident Evil 4* is no starting point (0.4% of the code is alike), only its tools and what it taught about the compiler.
  As a reference: its C sound library and `pen_cloth`.
- `tools/verify.sh` passes: 78 of 81 files identical, all from assembly. `cPl15`, `cEPl15`, `r00a`: one relocation entry each stands
  in another place; decided: no exception list, looked at again when their function is matched (`process/leads/modules.md`).

## Decisions

- Every distinct game function counts once, main and modules together.
- Every lane lands its own work.
- Effort medium for normal parts, high for hard ones; tested at the start of the mass work (`process/playbook.md` §4).

## Approvals by the user

| what | state |
| --- | --- |
| Compiler builds from the public collection `decompme/compilers` | allowed for *Resident Evil 4*; the same build is already in `tools/compilers/`. Nothing to download |
| The changed copy of the compiler (`tools/late_loads.py`), said openly in `README.md` | **allowed** (24 December 2026). Do not ask again. Tested: both rules are needed |
| Small assembly helpers that the original programmers wrote themselves | **ask once**, when the first one is needed (short, without jargon; go on with other parts meanwhile). The user has said they will say yes; after that yes the main session decides every further case and never asks again. Write the yes here |
| Publishing on GitHub, every landing at once | allowed |

## Progress log (one line per checkpoint)

- 2026-12-24: set up; foundation; 17.5%, 17 forced places, 91 guesses. Docker's memory ran full with 10 lanes (class index built per lane): mended.
