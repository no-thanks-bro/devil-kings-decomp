# One style in all files: what is left

**The words of the comments** (left: what stands in many comments; right: the word to use). Decide each place by itself, never replace blindly.

| instead of | write |
| --- | --- |
| picture (time) | frame |
| picture (on the screen) | image; the whole of it: the screen; in a file: texture |
| sheet | layer, or texture page |
| square (drawn) | quad |
| square (of the stage) | cell of the grid |
| band | strip (triangles), ribbon (a trail in the air), bar (behind a text) |
| matrix / place of a joint, `parts` | joint |
| blow | attack (who strikes), hit (who is struck) |
| strikes | attacks |
| row (of blows) | combo; row stays for tables |
| beaten | defeated; of a stage: cleared |
| life | health |
| sucks the life out | drains the health |
| style (`ryuha`) | special attack |
| gathers strength (`tame`) | charges up (`charges at` is an attack: running at the target) |
| gets out of the way (`kaihi`) | dodges |
| throws a blow back (`hajiki`) | parries, deflects; `hajikare`: is deflected |
| reels | flinches |
| dazed, dizzy (`piyo`) | stunned |
| thrown far away (`huttobi`) | knocked away |
| pulled near (`hikiyose`) | pulled in |
| something thrown or shot (`tobi`) | projectile |
| friends | allies |
| the computer | the AI |
| lord, officer, commander, leader | as they are: ruler of a territory, named captain, head of a unit or group |
| country | territory |
| way (that is followed) | route |
| scene | cutscene; `event`: scripted event |
| anew, in each frame | again, every frame |
| place | position (in space), index (in a table), slot (that is free or taken) |
| a bit for each X | bit mask, one bit per X |
| how far / long / many / fast | distance, range / length, duration / number / speed |
| hangs on | is attached to |
| stands, lies (data) | is stored, is |
| step (of a function's state) | state; step (of an attack) stays |
| has begun, is over | started, finished |
| it, he, the one, this and the next | name the thing: the player, the enemy, the first two |
| lets X do | makes X do |

Kept: colour, defence (British spelling), packet, DMA tag, palette, super combo, gauge, scenery, room, stage, group, unit, flag.

Look again with `python3 process/notes/style.py form | words | consts | values | local | members`; whole words get another name with
`process/notes/rename.py`. The order of the includes is not free (it decides the order of the inline functions).

**How far the comments are read (headers)**
- Done: all headers of the engine, menus' base (SSCommon, SSWk, cId*, cMsgManager), cockpit base (cCockpit, cCockpitParts), sound, libraries, effects, scenery, rooms' base (RoomBase,
  cRoom, cEvent), cGame, cEnemy, cEnemyHuman, cEmBase, cPl, cPlCtrl, cPlMain, cTobiBase, cTobiCtrl, cEm02 to cEm35, cEmWep*, cPlWep*, CockpitParts_*, db*.
- Also read: cEmCtrl, cEmGroupInfo, cEm*, cPl00 to cPl20, cEPl*, the menu screens, r000 to r012, CockpitParts_*, cPlWep*, dbLog, dbTest. Their rewriting followed the old text;
  against the code only the unclear places were checked (cPl* by the lanes of the players). emlMemMap.h and move.h have no comments to read.
- Not touched: cPlWep0300, 0301, 0700 (one line), 0900, 0907, 1000, 1100, 1507, cEmWep*, dbBGMTest, dbEvCamera, dbEvent, dbFlagEdit, dbLight, dbMovieTest, dbSETest, dbScrSet, dbSetEff,
  dbSetGene, dbVibTool.
- `cFILTER::behindOt` is the right name, but its values are "1 = drawn early".
- Not clear, not changed in meaning: `PLAYER_STATUS::stageRest`; `cWorldLight` fog2; `SEQ`/`EMI_DATA::sizeRandAxis` ("size changes by up to so much, sizeRandAxis").

**Forms that hold everywhere**
- A slip of the original programmers: `/* a slip: what is wrong */`, at the head of a comment `A slip: ...`. Not "mistake of the game", "was meant", "forgotten".
- `types.h`: `MIN`, `MAX`, `ABS` (for whole numbers and floats: `< 0`), `FABS` (`> 0.0f`), `ALIGN`. `vec.h`: `PI`, `RAD_TO_DEG`. `libgraph.h`: `SCREEN_LEFT`,
  `SCREEN_TOP`. `stageGrid.h`: `BLOCK_SIZE`, `BLOCK_LINE_NUM`. `libgraph.h`: `SCREEN_WIDTH`, `SCREEN_HEIGHT`, `CLD_LOAD`. `cPl.h`: `RYUHA_MAX` (10), `RYUHA_USE_MAX` (2). `eeregs.h`: `SPR`. `libdma.h`: `DMA_ADDR`. `cMemory.h`: `DELETE_CHECKED`. `RoomBase.h`: `POS_END`.
  `MAX(a, b)` compares `a > b`; where the game has `a < b`, swap the arguments.
- `cEffSys.h`: `EFF_COM_...` the effects that more than one file starts (super combo, landing, shadows, guard, horse).
- Frames that count: `...Timer`. Rooms: `stageSeFrame` = when the sound was started, `...SeTimer` = the place in its cycle in the last frame.
- Japanese words: `docs/names.md`, not in a comment.

**By file, once its lane is done**
- The menus share `SE_CURSOR`, `SE_CANCEL`, `SE_OK`, `SE_NG`, `WORK_MAX`, `BG_MAX`, `ORDER_NONE` and `SS_REPEAT_...`, `SS_STICK_MIN` (SSCommon.h). Still twice: the texture
  `NUMBER_...` of cPlayerSelect and cStageSelect.
- cRoomResult, cPlayerSelect: lines over 170 characters.
- r00f and r012, r008 and r00a, r004 and r00e are near-copies: compared, the names agree. `FLAG_WIN`, `FLAG_HIT`, `MSG_AIM`, `BIG_GEAR_NUM`, `SMALL_GEAR_NUM` have another number in each room.
- "Nothing is thrown" has two numbers: `cPl::tobiNo` has `TOBI_NONE` (0x7FFFFFFF), `cEmBase::tobiNo` the -1 of `Tobi_Standby()`. They cannot get one name.
- `cPl::wepKind`: which of the six weapons of a character. The combo counts more with 3 (every character) and 5 (five of them); a name for that kind is not proven.
  The motion 9 (`cPl::r1_guardLoop`) and the bit 40 of the worn items (item 66) have no name: nothing plays the one, nothing asks for the other.

**Same number or same code twice, left as it is** (`process/notes/samenames.py names | plain | twice`)
- Numbers of units that have no name in their room (`unitDispSet(6, 1)` in r002, r003, r005, r006, r008, r009): only the number tells them apart. `plSeReq3D(PL_SE_BANK_USERYUHA, n)` and
  `plCameraReq(3)` to `(12)`: another meaning for each player. The layouts of the menus (`wk->kind`, `wk->type`): the numbers of their tables.
- `setDmCnt(10)` and `GUARD_DM_CNT`: not shown that it is the same time.
- `EM_ID_PARTNER` (cEPl00, cEPl14) and `EM_MATSU`, `EM_TOSHIIE` (r00d): the same ids, seen from two sides.
- cPl18: the effect 0x45D has two names for two uses.
- cEvent: the 3 in `setMotion()` of the horse is `MOT_UMA_MOVE` of cEm35.cpp, which is local there.
- `get_RyuhaBatton(n)`, `get_ryuhaIdx(n)`: plain numbers of the special attack in cPl01 to cPl07, cPl10, cPl12, cPl14; `RYUHA3` to `RYUHA5` in cPl09 and cPl15.
- cPlMain `.bank` 0 to 7: the code of the bank inside the sequence of a motion, not `PL_SE_BANK`.
- `SEQ_ATK_SE` in cEmBase.cpp and cEm17.cpp; `SECTOR_SIZE` in hdd.cpp and sub_debug.cpp; `EM_PL_MAX` in cEmCtrl.h and cRoom.h: still defined twice.
- `GAUGE_SET`, `PL_LEVEL_PARAM`, `CURSOR_EFFECT_START`, `NUMBER_KIND` of cPlayerSelect and cStageSelect: alike, not equal.
- The inline functions `SetVector` (CockpitParts_Event, cMotion2) and `setVec` (CockpitParts_Counter, cCamera): a shared header would change the order of the inline functions.
- `SetClutNo()`: the numbers belong to the model. cFilter `SCE_GS_SET_TEST(0, 0, ...)`: the test is off, the 0 means nothing.
- cEffEfm, cEffEmi `setRno01(1, 0)`; cEffLine, the limit 3; cPl01 tame level 2 and `TAME_LEVEL_MAX` of cPl12; cEm20 `wallKind = 1`; the voice volume 100: plain numbers, the meaning is not certain.
