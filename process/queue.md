# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
Every file of the game has a source. What is open: the last functions (`grep -rn INCLUDE_ASM src`), the data that waits for them, names and marks.
The agent is `decomp-wall` for functions, `decomp-worker` for names and style. One part per lane; the parts of both sections run side by side.

## 1. The last functions (drafts in `process/parked/`, notes in their heads and in `process/leads/<unit>.md`)

At most 25 forms per agent beyond the noted ones; a fresh agent sees more than a tired one. First the last twelve entries of `process/idioms.md`: they solved ten of the last nineteen
(a store repeated in an `if`, equal arms, one variable with two lives, an empty `do { } while (0);`, a source set again after its copy, `-da -fsched-verbose-5` for the scheduler's table).

| part | functions | state |
| --- | --- | --- |
| W9 | cEffSrp `srp_polyline_draw`, `srp_polyline_draw_tnd` (one cause: 16 instructions, the registers of two addresses of otPri), then the data | lane 1 |
| W8 | cEffPar `ame_draw` (93.8%, order and scratch registers), then the data | lane 2 |
| W3 | cRoomResult `move`, cMissionAccomplishment `exit`, then the data of both, then names, marks and `extern` lines of the two files | lane 3 |
| W4 | cEvent `evtSet`, cPlMain `eplAlgLoad`, then the data | lane 4 |
| W10 | otw `initializeGame`: written and right; `tools/objcmp.py` gives a LO16 without a HI16 the wrong upper half. The one exact correction is decided (follow the base register), with tests in `selftest.py` | lane 7 |

## 2. Names, marks, style

| part | what | state |
| --- | --- | --- |
| N9 | the forced places (`FAKE`) outside the menus with `loops.py`, `gcse.py`, `lreg.py`; notes in `leads/forced_places.md` | lane 5 |
| N10 | cGame, cCamera, cVram, cEffEsp, libgs, mc: guessed names, plain numbers | lane 6 |
| N1 | enemies and rooms: guessed names, marks, numbers, style | lane 8 |
| N2 | players: marks, numbers, style | lane 9 |
| N7 | menus: step numbers, names in cOption, cGallery, cTitle, `FAKE` places | lane 10 |
| N11 | all other shared files, one by one: plain numbers, names, comments | lane 11 |
| N8 | a stranger's rebuild from a fresh clone, docs, list of the tools that go at the finish; draft of the final README in `.lanes/12/scratch/README_final.md` (**not published before the user has seen it**) | lane 12 |
| N12 | `HEAP_6` to `HEAP_PLAYER`, `HEAP_7` to `HEAP_EM_PLAYER` (cEmCtrl, cEnemy, cPl, cPlCtrl, cPlWep, cMemory), `EFF_CORE_40` to `EFF_CORE_EVENT_MDL` (cEffEsp, cEffEmi, cEffSys): by script, lands alone | open, when lanes 5, 6, 8 and 9 are free |
| N13 | last reading: 60 functions over the whole game as a stranger, by an agent that wrote none of them; what it finds goes through all files | open, after the others |

- `tools/members.py --rename` skips some uses (`LOOK` lines) and must not run while `land.sh` runs: it writes back old copies.
- **F8**: `r00a`, `cPl15`, `cEPl15` differ in the place of one relocation entry each. The check proves at every run that all else is equal. Left as it is (`STATE.md`); the final README says it openly.
