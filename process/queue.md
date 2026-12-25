# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
Every file of the game has a source and was read in full once by an agent that did not write it (N20 to N38, N40, N42 are done).
The agent is `decomp-wall` for functions, `decomp-worker` for names and style. One part per lane; the parts of all sections run side by side.

## 1. The last functions (drafts in `process/parked/`, notes in their heads and in `process/leads/<unit>.md`)

At most 30 forms per agent beyond the noted ones; a fresh agent sees more than a tired one. First the end of `process/idioms.md`.

| part | functions | state |
| --- | --- | --- |
| W16 | cEffSrp `srp_polyline_draw`, `srp_polyline_draw_tnd` (one cause; a form with all registers and one instruction too many, 99.65%), then the data | lane 12 |
| W15 | cMissionAccomplishment `exit` (97.85%, case 0), then the data (`leads/cMissionAccomplishment.md`) | lane 4 |

## 2. Forced places (`FAKE`, 28): `leads/forced_places.md`; the main session decides which marks go

| part | files | state |
| --- | --- | --- |
| N22d | cWeaponSelect, cStageSelect | lane 10 |
| N22e | Damage, cPlMain, cMotion2, mc, cEvent, cVram, sub_mori, main, cRoomResult | lane 7 |
| N22f | cPl, cPl04, cPl08, r007, r009, cEmGroupInfo, CockpitParts_Counter, cPartsMangager, cParts.h | lane 2 |

## 3. The final look

| part | what | state |
| --- | --- | --- |
| N39b, c | 80 functions at random from the main program, players, enemies, rooms: 52 clear at once, 28 with a fault; the kinds of faults corrected everywhere | done |
| N39d | the same for the menus, `docs/`, the tools | lane 8 |
| N41 | every comment that claims "nothing uses it" checked against the whole game (`process/notes/claims.py`) | lane 6 |
| N30c | `CreateEm`, `CreateEm_ZakoWep` line by line | lane 1 |
| N43a | the comments of `include/` in plain English, with a list of words at the top of `leads/style.md` | lane 3 |
| N43b | the same for `src/`: engine; players and weapons; enemies, rooms, menus (after N44) | open |
| N44 | the steps of the state machines explained behind each `case`, one wording (`leads/steps.md`): cPl, cPlMain, cEmBase, cEnemy, cEnemyHuman, cEmGroupInfo | lane 9 |
| N44b | cPl00 to cPl10 | lane 5 |
| N44c | the first points of `leads/open.md` (joint names), cPl11 to cPl20 | lane 11 |
| N44d | cEm*, cEmWep*, weapons, cTobiBase, rooms, menus | open |
| N45 | "By file" in `leads/style.md`; `/* fall through */` in the files nobody edited; a head comment of one or two lines for every file of `src/` | open, when the others are done |
| N46 | the last check: 40 other functions at random, by an agent that saw none of it; the numbers against N39 | open, at the very end |

## 4. Notes

- The draft of the final README: `scratch/README_final.md`, made by `scratch/readme_final.py` (run it again at the end). **Not published before the user has seen and approved it.** The user was asked about a licence.
- At the finish follow the head of `process/finish.patch` (drop the lanes first; on Windows with `core.autocrlf=false`).
- `tools/members.py --rename` skips some uses (`LOOK` lines) and must not run while `land.sh` runs.
