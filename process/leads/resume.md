# Left at the usage limit, 25 December 2026; handed out again the same day, 9 am

## Common rules for every part here

- Every function matches. Names and comments only, unless the part says otherwise; every function stays MATCH, all data equal.
- A comment is rewritten only after you have read the code it speaks of. Plain English by the word list at the top of `style.md` (it holds for the steps too: "attack", "stunned", "charges up", not "blow", "dizzy", "gathering strength"). Short, factual,
  present tense, about the game only, never about our work. Leave good ones alone; shorten, do not lengthen; take out one that only repeats the name. No blind replacement: a script shows places, you decide each one.
- `GUESS` stays unless proven, `FAKE` keeps its mark and its facts. What stays unclear goes to `open.md`. A name or comment says only what the code or the disc shows.
- Steps of a state machine: a short comment behind the `case`, the same words for the same step (`steps.md`). Every real fall through is marked `/* fall through */`. No new enum for the steps of one function; those that exist stay.
- Head comment for every file of `src/`: one to three lines at the very top, what the file is for (a player: who he is and what he fights with; a room: which battle and what is special in it). Good ones stay.
- Some files have CRLF line ends: scripts must keep them.
- Who has which files is in `process/queue.md`. In files of others change only single wrong lines. Sync just before landing, land in small groups. `tools/members.py --rename` must not run while `land.sh` runs.
- Slow commands: split independent parts and run them at the same time in one call, at most 3 at once, compile jobs included (12 lanes share the PC). Own scripts end within about a minute. Skip no check.
- No personal details in any file. No other decompilation or source of this game or another Capcom game except our own `../archive/resident-evil-4`, read only; no web search for names of the game.
- If it is too much for good work, stop at a clean border, land, and say where. When done, delete your part's points from this file.
- Report in a few lines: what is done, wrong statements corrected, what is left, the RESULT line, MAIN: yes/no.


Read with `process/queue.md`. Delete a point when it is done. Lanes 1, 2, 3, 5, 6, 10, 12 hold nothing unfinished; lane 4 has 76 changed files, lane 9 its test copy. Lane 8 is empty too.

**Rulings of the main session.** The step enums the menus already have stay; no new ones.

**N43e, lane 3** (nothing corrected yet). 300 of 2,522 rewritten header comments checked: 5 wrong, 4 narrower.
- `RoomBase.h` `EFF_R001_SNOW_PAR_2`: snow that r001 starts at the beginning; only the cutscene code in `cEvent.cpp` deletes it by name. `cPl.h` `PL_SEQ_AIR`: the player himself, when he is hit (cPlMain 612, 630, 662).
- `cBlockRoot.h` `get_RootPoint_Base`: the point is stored in `out`. `libgs.h` `bitblt`: the texture's GS address is added (libgs.cpp 1038, 1179), not relative to the file.
- `SSWk.h`, `SSWkMemoryCard.h`, `SSCommon.h` `dataNo`: not in the texture file but in the other file of the screen (check in the loader).
- `cEnemyHuman.h` `moveArea`: distance within which the enemy goes for a target. `cPartsMangager.h` `ResetSpramMat`: matrix 0 stays reserved. `cScrSet.h` `SCR_BLOCK_DATA`: the GUESS says nothing.
  `cEffSys.h` `EFF_COM_UMA_JUMP`: effect at the front feet when a horse jumps or falls dead.
- Then: changed comments whose old text leaned on its neighbour ("and ...", "the same ..."), then B and C (the open headers, three wrong names). Scripts in the lane's `scratch/`: pairs.py, samp.py, grepn.py, v.py.

**N47, lane 11** (nothing corrected yet). `scratch/atk.py N` lists a player's comments beside his motions and hit frames. cPl00 to cPl12 compared, weapons and enemies open. Wrong in the comments:
- cPl01: every one of the eight steps of `r1_l2Attack` launches a projectile, the swords have no hit frames there; style 1: case 0 hits only from frame 36, cases 2 (0 to 24) and 10 (0 to 10) still hit; `MOT_ROKU` (150) is in no file of his.
- cPl02 and cPl03 `r1_spCombo`: the enemies stand still at the start and again after the last hit, not for it (cPl02: hits end at 520, still 530 to 628; cPl03: 441, still 460 to 563).
- cPl02: style 2 case 4 has two blows (32 to 44, 66 to 68); style 3: the loop (case 2) does not hit, the way back hits in 0 to 7; style 4: motions 170 to 172 are in neither of his files.
- cPl05: style 2 only the body hits (84 to 95); style 3 the weapon hits in case 4 (14 to 20), not in 6; `r1_l2Attack` one trigger at frame 21; style 0 case 8 still hits up to 21.
**N47.** `scratch/atk.py N` lists a player's comments beside his motions and hit frames. cPl00 to cPl05 done; cPl06 and 07 half, cPl08 to 12, weapons and enemies open. What a weapon hits with (itself, a hand or a foot) is set in `attackPosScale` and `attack` of its `cPlWep` file.
- cPl06 style 0: hidden only in frames 4 to 9 (code not read yet).
- `scratch/v.py` needs `scratch/com.py` (lane 3 has it) and reads only `include/`.

**N45, lane 7** (point 1 landed). `process/notes/samenames.py` is new and not landed; its lists are in the lane's `scratch/s_*.txt`. To do: cEffPar own `LEFT` ... and plain register numbers (N48 may have done it); cTobiBase `EFF_COM_...`;
0x21D, 0xC0, 0x138, 0xC5 under several names; `...EffTime` to `...EffTimer` in cPl03, cPl04, cEnemyHuman; one `BLOCK_SIZE` and one 60 for the grid, in a small header without inline functions; plain numbers: `.bank` 0 to 7 and `hp` 5000
in cPlMain, `eff_disp` 4095, `plCameraReq` 14 and 15, `get_RyuhaBatton(3)`; near-copies r00f / r012, r008 / r00a, r004 / r00e; `repeatTimer` of cGallery is `padRepeatTimer`.

**N49, lane 6** (only read). `EVENT_FILE_ALL` (0x19A6) equals `FILE_NONE`: look where `plEventFileCode` is set. `src/filename.inc` names every file by number. "In every file" claims: cCamera.h, cEvent.h, cScroll.h, cWorldLight.h, emlTsb.h.
Numbers to look up on the disc: `EFF_DM_KAITEN`, `MOT_168`, `EFF_SP_COMBO_HAND`, `ATK_KIND_HIZA_TUKI_FAR`, `KIND_TACTICS_2`.

**F9, lane 9** (nothing landed; the lane holds unfinished work). `scratch/finish_test/` is the finished copy; its clean build passed, made before the last two functions. Not run: selftest, the tool tests, `check_headers`, `get_compilers.sh`, `dk.sh --build`.
Never call `dk.sh` in that copy without the stand-in `stub/docker`: a clone calls itself `devilkings-main`. Next: tool tests, write `process/finish.patch` anew (without README.md), is `tools/push.sh` needed for the last push?
Make `scratch/README_final.md` anew (it still names two missing functions). Small things: `include/cPartsManager.h` is included nowhere, `docker/dk-exec` serves a script that does not exist, `.gitignore` has double and unused entries.

**One wording.** The word list at the top of `style.md` holds everywhere, also for the steps: "attack", "attacks", "stunned", "charges up" in place of "blow", "strikes", "dizzy", "gathering strength". Bring `steps.md` and the step comments into line, each place judged, not by a blind replacement.

**N43b, lane 4** (not built, not landed). 432 comments rewritten in 74 files, 144 fall throughs marked. Before landing: take out the wrong mark in CockpitParts_Counter.cpp in front of `case ACTION_STOP:` (behind the wrapped `switch (SetAction_Reverse(... false)) {`);
scroll.cpp "No square in this place of" is "No cell in this entry of"; cScrSet.cpp has a double blank line before `SKY_SPEED_NUM`; check the half from cMovie.cpp to sub_floor.cpp against the code, it was written after a short look only.
Then about 100 head comments (`scratch/heads.py` lists them) and the comments left alone (libgs, main, mc, sub_vram, cVram, cRoom, cPlSub, otw, pad). `scratch/vs.py show | apply` works on `src/`; `e1.txt`, `e2.txt` are applied already.

**N43c, lane 5** (landed 1bed192: weapons, heads of cPl00 to cPl10). To do: insert the heads of cEPl06 to cEPl20, r000 to r012, MovePolygon from the lane's `scratch/heads.txt` (cEPl06.cpp has CRLF line ends, the script stopped there); then the comments of the rooms and of cPl00 to cPl10, cEPl00, 13, 14.
Check a sample of the heads: the names of cPl00 to cPl10 come from the stage messages. `include/cPlWep0700.h`: "a second one" is an arrow. `scratch/v5.py`, `scratch/ft.py`.
**From N43c (done), for lanes 3 and 10.** The English name of each player: pictures 16 to 31 of the menu file 0x125, in the order of the class numbers (0 to 15), and the texts 0 to 0x14 of 0x517 (`msgview.py 0x517 0x51A`):
11 Q-Ball, 12 Zaan, 13 Iron OX, 14 Bramble, 15 Venus, 16 Orwik, 17 Kahz, 18 Irdene, 19 Arslan, 20 Muri. The headers of the rooms still say "friends", "beaten", "scene";
`r000.h`: the three units that come out of the gate (`FLAG_ENEMY_DIE_0`, `FLAG_ENEMY_PANEL`) are messengers on the way to Shingen.

**N48, lane 12** (part A landed b2a4c8e). B and C (enemies, cTobiBase, cPlCtrl) from the start; strike out the cEffPar / cEffSrp line in `style.md`. `scratch/v12.py show | apply`.

**N43d, lane 8** (landed 182fc56: cPl, cPlMain, cEnemy, cEnemyHuman, cEmCtrl, cEmGroupInfo; check a sample against the code). To do: cEmBase.cpp from the start, the menus (cMemoryCard, cGallery, cOption, cTitle, cTitle_sub, cPlayerSelect, cRoomResult, `_data`), all head comments,
`cManager` / `cUnit` in tools/classflow.py (65, 67, 280). `include/cEnemy.h` 444 `basaraUpTime`: while it runs, hits on this character do more damage to it. `scratch/show.py`, `ctx.py`, `app.py`.
