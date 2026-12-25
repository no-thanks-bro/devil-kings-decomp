# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
Every file of the game has a source and was read in full once by an agent that did not write it (N20 to N38, N40, N42 are done).
The agent is `decomp-wall` for functions, `decomp-worker` for names and style. One part per lane; the parts of all sections run side by side.

## 1. The last functions

All done (25 December 2026). The cause of the last three: a member set to itself, end of `process/idioms.md`.

## 2. The final look (rules and leftovers for every part: `leads/resume.md`)

| part | files | state |
| --- | --- | --- |
| N43b | the engine files of `src/`: land the 432 comments of the lane after a check, then heads and the rest | lane 4 |
| N43c | cEPl*, r000 to r012, db*, MovePolygon, cLogo, cBootPadCheck, newDelete: heads, comments | lane 5 |
| N43d | cEmBase, cPl, cPlMain, cEnemy*, cEmCtrl, cEmGroupInfo, all menus: heads, comments | lane 8 |
| N43e | `include/`: the wrong comments found, then the open headers | lane 3 |
| N47a | cPl00 to cPl05: attacks against the motion data, comments, wording | lane 11 |
| N47b | cPl06 to cPl12: the same; the rulings on marks | lane 2 |
| N47c | cPl13 to cPl20: comments, heads, wording | lane 10 |
| N44g | cPlWep*: steps, wording, attacks; the new weapon and item names | lane 1 |
| N48 | cEm02 to cEm35, cEmWep*, cTobiBase, cPlCtrl: comments, heads, wording | lane 12 |
| N45 | one name for the same thing across files | lane 7 |
| N49 | the places marked `GUESS`, claims about the disc | lane 6 |
| F9 | rehearsal of the finish in a copy, the README draft | lane 9 |
| N46 | the last check: 40 other functions and 100 comments at random, by an agent that saw none of it (first round: 64 of 104 clear at once) | open, at the very end |

## 3. Notes


- The draft of the final README: `scratch/README_final.md`, made by `scratch/readme_final.py` (run it again at the end). **Not published before the user has seen and approved it.** The user was asked about a licence.
- At the finish follow the head of `process/finish.patch` (drop the lanes first; on Windows with `core.autocrlf=false`).
- `tools/members.py --rename` skips some uses (`LOOK` lines) and must not run while `land.sh` runs.
