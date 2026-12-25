# Left at the usage limit, 25 December 2026, about 5:15 am

Read with `process/queue.md`. Delete a point when it is done. Lanes 2, 3, 6, 10 hold nothing unfinished. Lanes 4, 5, 8, 12 (N43b, N43c, N43d, N48) had not reported when this was written: look at `git status` and `git log` there first.

**Rulings of the main session.** `move_act_wait` (cEmGroupInfo): the `goto` is original, the mark goes. `move_Inmortal_end` (CockpitParts_Counter): the mark stays, the text says the test is most likely `now == ACTION_OUT`.
`plCameraReq` (cPl), `SetOT` (cPartsMangager), r007 / r009 `room_TimeEffect`: marks stay, with the evidence of the fourth pass in the text. The step enums the menus already have stay; no new ones.

**N43e, lane 3** (nothing corrected yet). 300 of 2,522 rewritten header comments checked: 5 wrong, 4 narrower.
- `RoomBase.h` `EFF_R001_SNOW_PAR_2`: snow that r001 starts at the beginning; only the cutscene code in `cEvent.cpp` deletes it by name. `cPl.h` `PL_SEQ_AIR`: the player himself, when he is hit (cPlMain 612, 630, 662).
- `cBlockRoot.h` `get_RootPoint_Base`: the point is stored in `out`. `libgs.h` `bitblt`: the texture's GS address is added (libgs.cpp 1038, 1179), not relative to the file.
- `SSWk.h`, `SSWkMemoryCard.h`, `SSCommon.h` `dataNo`: not in the texture file but in the other file of the screen (check in the loader).
- `cEnemyHuman.h` `moveArea`: distance within which the enemy goes for a target. `cPartsMangager.h` `ResetSpramMat`: matrix 0 stays reserved. `cScrSet.h` `SCR_BLOCK_DATA`: the GUESS says nothing.
  `cEffSys.h` `EFF_COM_UMA_JUMP`: effect at the front feet when a horse jumps or falls dead.
- Then: changed comments whose old text leaned on its neighbour ("and ...", "the same ..."), then B and C (the open headers, three wrong names). Scripts in the lane's `scratch/`: pairs.py, samp.py, grepn.py, v.py.

**N47, lane 11** (nothing corrected yet). `scratch/atk.py N` lists a player's comments beside his motions and hit frames. cPl00 to cPl05 compared, cPl06 and 07 half, cPl08 to 12, weapons and enemies open. Wrong in the comments:
- cPl01: every one of the eight steps of `r1_l2Attack` launches a projectile, the swords have no hit frames there; style 1: case 0 hits only from frame 36, cases 2 (0 to 24) and 10 (0 to 10) still hit; `MOT_ROKU` (150) is in no file of his.
- cPl02 and cPl03 `r1_spCombo`: the enemies stand still at the start and again after the last hit, not for it (cPl02: hits end at 520, still 530 to 628; cPl03: 441, still 460 to 563).
- cPl02: style 2 case 4 has two blows (32 to 44, 66 to 68); style 3: the loop (case 2) does not hit, the way back hits in 0 to 7; style 4: motions 170 to 172 are in neither of his files.
- cPl05: style 2 only the body hits (84 to 95); style 3 the weapon hits in case 4 (14 to 20), not in 6; `r1_l2Attack` one trigger at frame 21; style 0 case 8 still hits up to 21. cPl06 style 0: hidden only in frames 4 to 9 (code not read yet).
- `scratch/v.py` needs `scratch/com.py` (lane 3 has it) and reads only `include/`.

**N45, lane 7** (point 1 landed). `process/notes/samenames.py` is new and not landed; its lists are in the lane's `scratch/s_*.txt`. To do: cEffPar own `LEFT` ... and plain register numbers (N48 may have done it); cTobiBase `EFF_COM_...`;
0x21D, 0xC0, 0x138, 0xC5 under several names; `...EffTime` to `...EffTimer` in cPl03, cPl04, cEnemyHuman; one `BLOCK_SIZE` and one 60 for the grid, in a small header without inline functions; plain numbers: `.bank` 0 to 7 and `hp` 5000
in cPlMain, `eff_disp` 4095, `plCameraReq` 14 and 15, `get_RyuhaBatton(3)`, motions 151 to 168 in cPlWep0100; near-copies r00f / r012, r008 / r00a, r004 / r00e; `repeatTimer` of cGallery is `padRepeatTimer`.

**N49, lane 6** (only read). `EVENT_FILE_ALL` (0x19A6) equals `FILE_NONE`: look where `plEventFileCode` is set. `src/filename.inc` names every file by number. "In every file" claims: cCamera.h, cEvent.h, cScroll.h, cWorldLight.h, emlTsb.h.
Numbers to look up on the disc: `EFF_DM_KAITEN`, `MOT_168`, `EFF_SP_COMBO_HAND`, `ATK_KIND_HIZA_TUKI_FAR`, `KIND_TACTICS_2`.

**F9, lane 9** (nothing landed; the lane holds unfinished work). `scratch/finish_test/` is the finished copy; its clean build passed, made before the last two functions. Not run: selftest, the tool tests, `check_headers`, `get_compilers.sh`, `dk.sh --build`.
Never call `dk.sh` in that copy without the stand-in `stub/docker`: a clone calls itself `devilkings-main`. Next: tool tests, write `process/finish.patch` anew (without README.md), is `tools/push.sh` needed for the last push?
Make `scratch/README_final.md` anew (it still names two missing functions). Small things: `include/cPartsManager.h` is included nowhere, `docker/dk-exec` serves a script that does not exist, `.gitignore` has double and unused entries.
