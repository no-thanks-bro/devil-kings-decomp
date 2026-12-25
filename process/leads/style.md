# One style in all files: what is left

Look again with `python3 process/notes/style.py form | words | consts | values | local | members`; whole words get another name with
`process/notes/rename.py`. The order of the includes is not free (it decides the order of the inline functions).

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
- cMissionAccomplishment, cRoomResult, cWeaponSelect: `padRepeatStep`, `padRepeatTimer` are `repeatStep`, `repeatTimer` in cPlayerSelect, cStageSelect, cMemoryCard,
  cGallery. cPlayerSelect: `repeatPad` is `padRepeat` in the others.
- cGallery, cOption, cPlayerSelect, cWeaponSelect, cMemoryCard: `SE_CURSOR`, `SE_OK`, `SE_CANCEL`, `SE_NG` have the same numbers (0, 4, 2, 10) in each file: one enum in
  a header of the menus. `ORDER_NONE`, `WORK_MAX`, `BG_MAX` too, and the texture `NUMBER_...` of cPlayerSelect and cStageSelect.
- cOption: its own `MIN`, `MAX` go.
- cEmGroupInfo, cEmCtrl: `STAGE_BLOCK_SIZE` is `BLOCK_SIZE` of cScroll.h; AtariCtrl.h `ATARI_BLOCK_SIZE` too. cEmGroupInfo::BLOCK_NUM, cEnemyHuman.cpp and cScroll::BLOCK_NUM_X: the same 60.
- cMissionAccomplishment, cRoomResult: include_asm.h (cRoomResult), and lines over 170 characters; also in cPl15, cPlayerSelect, cWeaponSelect.
- r00f, r012: r00f.h and r012.h have the same flags and models for the same place; r008 and r00a the same fires, r004 and r00e the same gears: near-copies, keep the names alike.
- "Nothing is thrown" has two numbers: `cPl::tobiNo` has `TOBI_NONE` (0x7FFFFFFF), `cEmBase::tobiNo` the -1 of `Tobi_Standby()`. They cannot get one name.
- `cPl::wepKind`: which of the six weapons of a character. The combo counts more with 3 (every character) and 5 (five of them); a name for that kind is not proven.
  The motion 9 (`cPl::r1_guardLoop`) and the bit 40 of the worn items (item 66) have no name: nothing plays the one, nothing asks for the other.
