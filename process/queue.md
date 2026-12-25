# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
Every file of the game has a source and was read in full once by an agent that did not write it (N20 to N38, N40, N42 are done).
The agent is `decomp-wall` for functions, `decomp-worker` for names and style. One part per lane; the parts of all sections run side by side.

## 1. The last functions

All done (25 December 2026). The cause of the last three: a member set to itself, end of `process/idioms.md`.

## 2. Forced places (`FAKE`, 29; six more marks go by the rulings in work): `leads/forced_places.md`; the main session decides which marks go

| part | files | state |
| --- | --- | --- |
| N22f | cPl, cPl04, cPl08, r007, r009, cEmGroupInfo, CockpitParts_Counter, cPartsMangager, cParts.h | lane 2 |

## 3. The final look

| part | what | state |
| --- | --- | --- |
| N41 | every comment that claims "nothing uses it" checked against the whole game | lane 6 |
| N43b | comments of `src/` (engine) in plain English, a head comment for every file | lane 4 |
| N43c | the same: cPl00 to cPl10, weapons, partners, rooms, db modules | lane 5 |
| N43d | the same: cPl, cPlMain, cEmBase, cEnemy*, cEmCtrl, cEmGroupInfo, menus | lane 8 |
| N43e | 100 of the rewritten header comments checked against the code, then the remaining headers | lane 3 |
| N44e | steps of the enemies and rooms | lane 1 |
| N44f | cStageSelect, cWeaponSelect, cMissionAccomplishment: marks, shared names, steps | lane 10 |
| N45 | rulings on marks, one name for the same thing across files | lane 7 |
| N47 | the comments on attacks checked against the motion data (`process/notes/seqview.py`); cPl11 to cPl20 in plain English | lane 11 |
| N48 | cEffSrp, cEffPar: names, English; the enemies cEm02 to cEm35, cEmWep*, cTobi* in plain English | lane 12 |
| F9 | rehearsal of the finish in a copy, the README draft | lane 9 |
| N46 | the last check: 40 other functions and 100 comments at random, by an agent that saw none of it; the numbers against the first round (64 of 104 clear at once) | open, at the very end |

## 4. Notes

- The draft of the final README: `scratch/README_final.md`, made by `scratch/readme_final.py` (run it again at the end). **Not published before the user has seen and approved it.** The user was asked about a licence.
- At the finish follow the head of `process/finish.patch` (drop the lanes first; on Windows with `core.autocrlf=false`).
- `tools/members.py --rename` skips some uses (`LOOK` lines) and must not run while `land.sh` runs.
