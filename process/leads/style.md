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
  cRoom, cEvent), cGame, cEnemy, cEnemyHuman, cEmBase, cPl, cPlCtrl, cPlMain, cTobiBase, cTobiCtrl.
- Open: cEmCtrl.h, cEmGroupInfo.h, cEmWep*.h, cEm02 to cEm35; cPl00 to cPl20, cEPl*, cPlWep*; r000 to r012; CockpitParts_*.h; the screens (cStageSelect, cRoomResult,
  cWeaponSelect, cMissionAccomplishment, cPlayerSelect, cOption, cGallery, cMemoryCard, cTitle, cLogo, cBootPadCheck, cComboReward*); emlMemMap.h, move.h, db*.h.
- Names that are the wrong word (not changed): `cOriginParts::texEachPicture` (each frame), `SSWk::pictureW` (width of the image), `beatenLordFlag` (defeated),
  `cFILTER::behindOt` is right, but its values are "1 = drawn early".
- Not clear, not changed in meaning: `PLAYER_STATUS::stageRest`; `cWorldLight` fog2; `SEQ`/`EMI_DATA::sizeRandAxis` ("size changes by up to so much, sizeRandAxis").

**Forms that hold everywhere**
- A slip of the original programmers: `/* a slip: what is wrong */`, at the head of a comment `A slip: ...`. Not "mistake of the game", "was meant", "forgotten".
- `types.h`: `MIN`, `MAX`, `ABS` (for whole numbers and floats: `< 0`), `FABS` (`> 0.0f`), `ALIGN`. `vec.h`: `PI`, `RAD_TO_DEG`. `libgraph.h`: `SCREEN_LEFT`,
  `SCREEN_TOP`. `cScroll.h`: `BLOCK_SIZE`. `eeregs.h`: `SPR`. `libdma.h`: `DMA_ADDR`. `cMemory.h`: `DELETE_CHECKED`. `RoomBase.h`: `POS_END`.
  `MAX(a, b)` compares `a > b`; where the game has `a < b`, swap the arguments.
- `cEffSys.h`: `EFF_COM_...` the effects that more than one file starts (super combo, landing, shadows, guard, horse).
- Frames that count: `...Timer`. Rooms: `stageSeFrame` = when the sound was started, `...SeTimer` = the place in its cycle in the last frame.
- Japanese words: `docs/names.md`, not in a comment.

**By file, once its lane is done**
- cEffPar, cEffSrp: drop LEFT, RIGHT, TOP, BOTTOM, NEAR_CLIP, SCREEN_X, SCREEN_Y for `EFF_CLIP_...`, `EFF_ASPECT_X/Y` (cEffCom.h); `2048.0f - 256.0f` and
  `2048.0f - 112.0f` are `SCREEN_LEFT`, `SCREEN_TOP`. cEffPar: `include_asm.h` goes when nothing needs it.
- cPl02 to cPl06, cPl14 to cPl20: own names for effects that are in `EFF_COM`: 0x190 `SP_COMBO_LOOP`, 0x1F6 `SP_COMBO_BODY`, 0x1F7 `SP_COMBO`, 0xBE `LAND`,
  0x1AB `LAND_WATER`. Add their numbers to FILES of `process/notes/effcom.py` and run it. 0x21D stands in cPl02, cPl03 and cPl15 under two names.
- cPl03, cPl04: `...EffTime` is `...EffTimer` (as in cPl02, cPl06, cPl14, cPl13); the member tameTime of cPl01 and cPl12 stays alike.
- cTobiBase: `EFF_BAKUHATU`, `EFF_IWA_BROKEN` are in `EFF_COM`.
- cGallery: `repeatTimer` is `padRepeatTimer` in the other menus (lane 8).
- The menus share `SE_CURSOR`, `SE_CANCEL`, `SE_OK`, `SE_NG`, `WORK_MAX`, `BG_MAX`, `ORDER_NONE` and `SS_REPEAT_...`, `SS_STICK_MIN` (SSCommon.h). Still twice: the texture
  `NUMBER_...` of cPlayerSelect and cStageSelect, and `PAD_ARROWS` in four files.
- cOption: its own `MIN`, `MAX` go.
- cEmGroupInfo, cEmCtrl: `STAGE_BLOCK_SIZE` is `BLOCK_SIZE` of cScroll.h; AtariCtrl.h `ATARI_BLOCK_SIZE` too. cEmGroupInfo::BLOCK_NUM, cEnemyHuman.cpp and cScroll::BLOCK_NUM_X: the same 60.
- cMissionAccomplishment, cRoomResult: include_asm.h (cRoomResult), and lines over 170 characters; also in cPl15, cPlayerSelect, cWeaponSelect.
- r00f, r012: r00f.h and r012.h have the same flags and models for the same place; r008 and r00a the same fires, r004 and r00e the same gears: near-copies, keep the names alike.
- "Nothing is thrown" has two numbers: `cPl::tobiNo` has `TOBI_NONE` (0x7FFFFFFF), `cEmBase::tobiNo` the -1 of `Tobi_Standby()`. They cannot get one name.
- `cPl::wepKind`: which of the six weapons of a character. The combo counts more with 3 (every character) and 5 (five of them); a name for that kind is not proven.
  The motion 9 (`cPl::r1_guardLoop`) and the bit 40 of the worn items (item 66) have no name: nothing plays the one, nothing asks for the other.
- `EM_ID_WEP_PL01_SAYA`, `_PL02_ARM`, `_PL06_SAYA`, `_PL07_ARROW`, `_PL14_SAYA`, `_PL16_SHOULDER` (cEnemy.h) for the numbers in cPl01 (637 to 659), cPl02 (`EM_ID_WEP3_R` ...), cPl06
  (`EM_ID_WEP_3`), cPl07 (`EM_ID_WEP_PL07 + 7`), cPl14 and cPl16 (`+ 1`); `PL_ITEM_...` (cPlCtrl.h) for the table `convert_item_no` of cWeaponSelect_data.
