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
| N54 | headers cPl00 to cPl20: every comment; members with a number as name; purpose of db* | lane 1 |
| F10 | the 21 places marked `FAKE`, second look | lane 2 |
| N52a | headers of rooms, enemies, shared code: every comment | lane 3 |
| N46c | independent test of the engine | lane 4 |
| N55 | headers and tables of the large menus: every comment | lane 5 |
| N56 | names of effects and motions against the viewers | lane 6 |
| N45 | one name for the same thing across files | lane 7 |
| N52b | engine headers without those of lane 11: every comment | lane 8 |
| F9 | rehearsal of the finish, README draft (only in `scratch/` of the lane) | lane 9 |
| N53 | cGallery, cRoomResult, cTitle, cMemoryCard, cOption: every comment | lane 10 |
| N52c | test of cEvent, cRoom, cCamera, mc; 63 headers of drawing and moving | lane 11 |
| N57 | enemies: every comment, heads of their long functions | lane 12 |
| N58 | heads of the long functions of the engine (CockpitParts_*, cOriginParts, sub_*, cEff*, cScrSet, ...) | open |
| N59 | heads of the long functions of players, rooms, menus, cPl, cPlMain, RoomBase | open |
| N60 | last test: 40 functions, 100 comments at random over everything, by a new reader; then `verify.sh --clean` | open, at the very end |

## 3. Notes


- The draft of the final README: `scratch/README_final.md`, made by `scratch/readme_final.py` (run it again at the end). **Not published before the user has seen and approved it.** The user was asked about a licence.
- At the finish follow the head of `process/finish.patch` (drop the lanes first; on Windows with `core.autocrlf=false`).
- `tools/members.py --rename` skips some uses (`LOOK` lines) and must not run while `land.sh` runs.
