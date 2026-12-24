# State

**Where we are: 97.93% (24 December 2026, late evening): 5,475 of 5,507 functions; 32 more are assembly as a whole and count apart, all done.** Twelve lanes at work; `process/queue.md` says who does what.
Every file of the game has a source. Open: the 32 last functions, each tried before and short of a match by little, and the data that waits for them;
beside them the finish work: names for members, `GUESS` and `FAKE` marks, headers, one style.

**Next steps**
1. After a cut: `tools/lane.sh status`; a lane with changed files gets its part again ("Your lane holds unfinished work: look at it first").
2. The queue: last functions, then names of the menus. At 100%: `tools/verify.sh --clean`, tell the user, propose the finish (`process/playbook.md`).

`decomp-wall` does large functions of a class very well, also many of them; `decomp-worker` for files of many small ones. What stays at 75 to 99% after ten forms is parked at once.
A finished agent can leave a search running in its lane; `permute.py` ends by itself after some minutes. A renamed member is announced to the lanes that use it.

## What is known (measured during the set-up, 24 December 2026)

- Goal in numbers: **5,507 distinct game functions, 1,786,288 bytes** (without the 32 of whole assembly; measured at the start: main 4,068 / 1,101,584; modules 1,472 / 687,308). Libraries of
  Sony and CRI and the compiler's runtime stay assembly and do not count. About 37% of the size of our *Resident Evil 4*.
- Main program `SLUS_212.97` (2,956,308 bytes) and 80 modules from `LINKDATA/LINKDATA.AFS`; hashes in `config/checksums.sha1`.
- 98.2% (main) and 99.6% (modules) of the game functions have their real name, class and parameter types.
- Source files: main 167, modules 137 (`process/notes/units.md`: sizes, owners of the classes, sisters, how sure the borders are).
- 516 groups of near-copies hold 2,322 functions. `cPlNN` and `cEPlNN` are one source for two modules.
- Compiler: SN GCC 2.95.3 build 1.36; C++ `-O2 -G0 -fno-exceptions` with the changed copy (both rules needed: 67 of 67 sample functions,
  56 without), C `-O2 -G0` unchanged. Settled, `docs/compiler.md`.
- The source of *Resident Evil 4* is no starting point (0.4% of the code is alike), only its tools and what it taught about the compiler.
  As a reference: its C sound library and `pen_cloth`.
- `tools/verify.sh` passes: 78 of 81 files identical. `cPl15`, `cEPl15`, `r00a`: one relocation entry each stands in another place (4 bytes, everything else equal). Studied twice, not explained;
  decided: no exception by name, the check compares everything else of the three, the final `README.md` says it.

## Decisions

- Every distinct game function counts once, main and modules together.
- Every lane lands its own work.
- Effort medium for normal parts, high for hard ones; tested at the start of the mass work (`process/playbook.md` §4).
- Assembly helpers, the ten cases of `process/leads/small_system.md` (24 December 2026): 1 to 7 yes; 8 yes, only for caplib, not for the libraries; 9 and 10 yes, but the 85% rule stays as it is:
  all 13 functions stand by name in one list with the fixed text (hash) of their statement. Whole assembly counts apart (32 functions, all in caplib), everything is named in `README.md`.
- `include/TxtReader2.h` may stay: the game holds only the strings of this unused class, the bodies are written to fit them (GUESS, not counted). The final `README.md` must say so.

## Approvals by the user

| what | state |
| --- | --- |
| Compiler builds from the public collection `decompme/compilers` | allowed for *Resident Evil 4*; the same build is already in `tools/compilers/`. Nothing to download |
| The changed copy of the compiler (`tools/late_loads.py`), said openly in `README.md` | **allowed** (24 December 2026). Do not ask again. Tested: both rules are needed |
| Small assembly helpers that the original programmers wrote themselves | **allowed** (24 December 2026). Do not ask again; the main session decides every further case within these limits: (1) only where the game's code shows that C++ cannot produce it, never as a shortcut for a function that is hard to match; (2) a function that is assembly as a whole counts apart, not in the C++ number; (3) in a larger function only the few special instructions are assembly, the rest is C++: it counts as C++ and is listed too; (4) `README.md` names every one of them |
| Publishing on GitHub, every landing at once | allowed |

## Progress log (one line per checkpoint)

- 2026-12-24: set up; foundation; 17.5% at noon. Docker's memory ran full with 10 lanes (class index built per lane): mended. 50.4% at 3:30 pm with 12 lanes (2 hours of standstill between).
- 2026-12-24, 4:45 pm: 75.5%. 12 lanes; the pilot of the players worked, 7 of 21 complete; every enemy written; handed over.
- 2026-12-24, evening: 93.2%. Players nearly done; the assembly helpers decided and built in (counted apart: 32 functions); a wrong return type (`pl_AttackCk`) and a missing getter had held up several functions.
- 2026-12-24, late evening: 97.9%. Every file has a source now; all players but one function; `tools/lreg.py` had measured with `-O1` (mended), so older notes on registers are to be measured again.
