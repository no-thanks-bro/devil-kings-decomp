# State

**Where we are: 100% (reached 25 December 2026, 5:06 am): 5,507 of 5,507 functions; 32 more are assembly as a whole and count apart, all done.** `tools/verify.sh --clean` and `selftest.py` on 4d36f677 (9:56 am): PASS, 304 sources, none incomplete.
78 of 81 files identical, three with one relocation entry in another place; rules 0 violations, 11 FAKE, 82 GUESS. The final look is done, nothing runs, no lane holds anything unlanded. **Open: only the finish, which waits for the user's yes.**

**Next steps**
1. The user has seen the proposal and the README draft (`scratch/README_final.md`) and **put the finish off (25 December 2026): they say when it starts.** Until then start nothing, no agents either.
2. Proposed: no licence, as with *Resident Evil 4* (then the section "Licence" goes out of `scratch/readme_final.py`). Open too: may `docker/Dockerfile` be built once as a test, as `devilkings-buildtest`? It downloads; not without a yes.
3. Then the steps at the head of `process/finish.patch`; rehearsed on 4d36f677, applies without conflicts.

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
  decided: no exception by name. `tools/check_files.py` proves at every check that all else in the three is equal and never counts them as identical; the final `README.md` says it.

## Decisions

- Every distinct game function counts once, main and modules together.
- Every lane lands its own work.
- Effort medium for normal parts, high for hard ones; tested at the start of the mass work (`process/playbook.md` §4).
- Assembly helpers, decided 24 December 2026 (ten cases; the full study is in git: `git show b801ee6:process/leads/small_system.md`). Yes: `setUnitVector`, `addScalarXYZ` (`vu0.h`), `ExitHandler`, `changeStack`,
  `restoreStack`, `breakpoint` (`eectrl.h`) in ordinary C++; caplib as whole assembly (19 functions within the rule of 85%, 13 more by name in one list with the fixed text (hash) of their statement; the rule stays);
  the corrected border of six functions, only for caplib, not for the libraries. Whole assembly counts apart (32 functions, all in caplib), everything is named in `README.md`.
- Comments (25 December 2026): the steps of a state machine are explained behind each `case`, not in a block at the head; every real fall through is marked `/* fall through */`.
- The place of one relocation entry in `r00a`, `cPl15`, `cEPl15`: studied three times, the source is not the cause (`process/leads/modules.md`). Closed.
- `include/TxtReader2.h` may stay: the game holds only the strings of this unused class, the bodies are written to fit them (GUESS, not counted). The final `README.md` must say so.
- `tools/objcmp.py` (25 December 2026): a LO16 without a HI16 in front of it in the table takes the HI16 that its base register comes from, not the last one of the table. Exact, not looser; `selftest.py` proves it.
- Tools and Docker programs that only somebody who rewrites a function needs (`permute.py`, `sisters.py`, asm-differ, objdiff and others) stay in the finished repo (25 December 2026); `docs/tools.md` says what they are for.
- Marks: a jump to a shared end or out of two loops, and the same call in both arms, need no `FAKE`; a test of which only traces are left (an empty `switch`, equal arms, an empty loop) keeps it.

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
- 2026-12-24, 10 pm: 98.75%, handed over at the user's wish. All players' code, rooms, scroll, the drawing of the parts, stage selection complete; the three modules of F8 have a strict check of their own.
- 2026-12-25, 4 am: 99.22%. Eleven of the last 19 functions solved within the first hour; menus, blows, ground, stages and lords have names; the check of the headers has no false reports any more.
- 2026-12-25, 4:15 am: 99.41%, 4 functions left. A stranger's rebuild from a fresh clone works. Marks: 30 `FAKE`, 112 `GUESS` (181 two hours before). Reading in full finds much that patterns do not.
- 2026-12-25, 9:20 am: 100% since 5:06 am. All comments rewritten and every file with a head; four fresh readers test them: the code files hold (0 of 150 wrong outside the enemies and menus), the headers did not and are checked in full. Marks: 21 `FAKE`, 72 `GUESS` (F10 later that morning: 11 `FAKE`; three of them became guesses, see `leads/forced_places.md`).
- 2026-12-25, 9:56 am: the final test by readers who wrote none of it is passed: of 272 comments checked in full 2 wrong, 9 too narrow (all corrected); 54 of 62 functions clear at once; 102 of 105 names fit. Marks: 11 `FAKE`, 82 `GUESS`.
