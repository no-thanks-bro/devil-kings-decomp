# State

**Where we are: 50.4% (24 December 2026, 3:30 pm): 3,629 of 5,540 functions.** Written: rooms, sound library, memory, files, 2D and text classes, movement, scenery, collision,
game and scenario, camera, all base classes of the enemies, the enemy controller for the most part, half of the enemies, the centre of the effects, most of the battle display.
In work: `process/queue.md` says which part each of the lanes 1 to 12 has. Left after that: the 21 players with their weapons (18% of the game; lane 11 does the pilot and writes `process/leads/players.md`), menus, results, effects.
If agents were cut off, their unlanded work is in `.lanes/N` (`tools/lane.sh status`): wake them (playbook section 6), or give the same part to a new agent in the same lane.
`decomp-wall` does large class functions very well: use it for large functions at once, `decomp-worker` for files of small ones. Functions that stay at 75 to 97% after one agent wait for the end (row B22): a whole session solved 1 of 4.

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
- `include/TxtReader2.h` may stay: the game holds only the strings of this unused class, the bodies are written to fit them (GUESS, not counted). The final `README.md` must say so.

## Approvals by the user

| what | state |
| --- | --- |
| Compiler builds from the public collection `decompme/compilers` | allowed for *Resident Evil 4*; the same build is already in `tools/compilers/`. Nothing to download |
| The changed copy of the compiler (`tools/late_loads.py`), said openly in `README.md` | **allowed** (24 December 2026). Do not ask again. Tested: both rules are needed |
| Small assembly helpers that the original programmers wrote themselves | **ask once**, when the first one is needed (short, without jargon; go on with other parts meanwhile). The user has said they will say yes; after that yes the main session decides every further case and never asks again. Write the yes here |
| Publishing on GitHub, every landing at once | allowed |

## Progress log (one line per checkpoint)

- 2026-12-24: set up; foundation; 17.5% at noon. Docker's memory ran full with 10 lanes (class index built per lane): mended. 50.4% at 3:30 pm with 12 lanes (2 hours of standstill between).
