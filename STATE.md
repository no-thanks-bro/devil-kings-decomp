# State

**Where we are: 75.5% (24 December 2026, 4:45 pm): 4,774 of 5,540 functions.** Handed over on the user's word; the work stands still until the user says "continue".
Complete or nearly so: rooms, sound library, memory, files, 2D and text classes, movement, scenery, collision, game and scenario, camera, all enemies and their controller, the battle display,
the class of the players (`cPl`), saving and loading, 7 of the 21 players. Begun: 6 more players, the menus, the results, effects, things thrown and shot. `process/queue.md` has every open piece.

**Next steps, in this order**
1. `tools/lane.sh status` (twelve lanes, all clean at the handoff), `tools/lane.sh sync N` for each, `tools/verify.sh`.
2. Fill the 12 lanes from the top of `process/queue.md`: first the players (7 or 8 lanes), then cRoomResult, cWeaponSelect, cGallery, cTobiBase, cEffPar.
   Prompt of an agent: its lane with the full folder, the part, "Follow `process/agent_brief.md`", the leads to read, which headers it owns, what the other lanes work on, "work only from
   what is landed on main", assembly only by the rule in the table below: a function that needs a helper is named in the report, and the main session says yes or no.
3. Assembly helpers are allowed since the handoff (table below): give section 4 of the queue to one `decomp-wall` agent early, because the data of effect files waits for it.
4. When everything is written: section 5 of the queue with 3 to 5 lanes.

`decomp-wall` does large functions of a class very well, also many of them; `decomp-worker` for files of many small ones. What stays at 75 to 99% after eight forms is parked at once.
A finished agent can leave searches running in its lane: stop it (`TaskStop`) before the next one starts there. A renamed member is announced to the lanes that use it.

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
- `tools/verify.sh` passes: 78 of 81 files identical. `cPl15`, `cEPl15`, `r00a`: one relocation entry each stands
  in another place; decided: no exception list, looked at again when their function is matched (`process/leads/modules.md`).

## Decisions

- Every distinct game function counts once, main and modules together.
- Every lane lands its own work.
- Effort medium for normal parts, high for hard ones; tested at the start of the mass work (`process/playbook.md` §4).
- Assembly helpers, the ten cases of `process/leads/small_system.md` (24 December 2026): 1 to 7 yes; 8 yes, only for caplib, not for the libraries; 9 and 10 yes, but the 85% rule stays as it is:
  all 13 functions stand by name in one list with the fixed text (hash) of their statement. Whole assembly counts apart (33 functions of caplib at most), everything is named in `README.md`.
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
