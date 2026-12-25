# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
Every file of the game has a source and was read in full once by an agent that did not write it (N20 to N38, N40, N42 are done).
The agent is `decomp-wall` for functions, `decomp-worker` for names and style. One part per lane; the parts of all sections run side by side.

## 1. The last functions

All done (25 December 2026). The cause of the last three: a member set to itself, end of `process/idioms.md`.

## 2. The final look (rules and leftovers for every part: `leads/resume.md`)

Done: comments and heads of every source file, attacks of all players against the motion data, guesses against the disc, `docs/`. First round of the independent test (N46, readers who wrote none of it):
wrong comments: players .cpp 0 of 60, weapons 0 of 11, rooms 0 of 26, shared code 0 of 53, enemies 2 of 38, five menus 3 of 40, large menus and db 0 of 53, their headers 3 of 27. Limit 5%: above it the group is read in full again.
Clear at once: 18 of 20, 13 of 15, 15 of 25 functions; the usual fault is a long function without a head comment (271 of 849 with 45 lines or more; `tools/dk.sh python3 process/notes/nohead.py x` lists them).

| part | files | state |
| --- | --- | --- |
| N69 | cPl06 to cPl12 second reading; very long engine functions to the end | lane 1 |
| F10 | the 21 places marked `FAKE`, second look | lane 2 |
| N63 | models of the enemies weapons; corrected statements that stand in a second place | lane 3 |
| N68 | small engine files, cPl13 to cPl20: second reading | lane 4 |
| N64a | cStageSelect, cWeaponSelect, cPlayerSelect, cMissionAccomplishment: every comment of the .cpp files, pictures with the repaired viewer | lane 5 |
| N66 | motions of weapons and special enemies; cPlWep*, cEPl*, cPl00 to cPl05: second reading | lane 6 |
| N70 | inside functions of 100 or more lines, src/modules/, cPl*, RoomBase | lane 7 |
| N58b | heads of long functions: the rest of the engine | lane 8 |
| N62 | tools, docs, README draft as a newcomer meets them (rehearsal of the finish passed) | lane 9 |
| N64b | battle display (CockpitParts_*, cCockpit*): what rests on pictures, again with the repaired viewer | lane 10 |
| N65 | claims about the vector unit programs and about the disc files; cEffSrp, cOriginParts, cPartsMangager in full | lane 11 |
| N67 | cPl, cPlMain, cPlCtrl, cPlSub, RoomBase: second reading; hits of enemies in the motion data | lane 12 |
| N60 | last test: 40 functions, 100 comments at random over everything, by a new reader; then `verify.sh --clean` | open, at the very end |

## 3. Notes


- The draft of the final README: `scratch/README_final.md`, made by `scratch/readme_final.py` (run it again at the end). **Not published before the user has seen and approved it.** The user was asked about a licence.
- At the finish follow the head of `process/finish.patch` (drop the lanes first; on Windows with `core.autocrlf=false`).
- `tools/members.py --rename` skips some uses (`LOOK` lines) and must not run while `land.sh` runs.
