# The screens of the menus (cPlayerSelect; its sisters cStageSelect, cWeaponSelect, cGallery, cOption)

- A screen is a list of parts, `SSWk ssWk[]`; a table of `SS_W_DATA` says for each part its picture kind, type and data; `ss_w_prog_typeNN()` moves the parts of a type.
  Offsets: part n is at `0x540 + n * 0xE0`; `BGWk` is 0x5C bytes; `SSBlackOut` is the fade at the start and the end. The type numbers are per screen: compare before you copy.
- The parts are described in `SSWk.h`; `SS_W_DATA` is this screen's own row type (`SSPolyData` in others).
- Matches as written: `ss_w_SetCenter`, `get/set_UV`, `get/set_XYWH`, `DrawOn/Off`, `update`, `Poly`, `SetTex` (the empty cases for the kinds without a texture stand in the source),
  `FadeOut_Alpha`, `SetupDark`, `move_widthXY`, types 00, 01, 10, 50: start with `tools/sisters.py`.
- Forms: `VEC rgba; rgba = table[i];` is the loop that ends with `bne -1`. A direction test (`speed > 0`) is `if`/`else` with the same body twice, not `? :`.
  `1 << n` in a variable (`int bit`) gives `sllv; and`, in the condition `srav; andi 1`. A shifted bit of a loop goes into the third part of the `for`: `i++, bit <<= 1`.
  A counter in the register of the parameter = the parameter is the counter (`for (kind = 0; ...)`, SetupDiffParts). Two stores next to each other mostly come out in the other order.
  A frame 0x10 too large = a `VEC` that nothing uses (type10). `ldl/ldr` copies `x` and `y` of a part as one struct of two floats (type03): `wk->pos = ...`; `pos`, `speed`, `add` of `SSWk` are such an `SS_XY` (all three are copied whole somewhere), `BGWk::pos[4]` too.
- `static` in a function (`control_battle_counter` + 1 and + 2 are the `no` of `move` and `move_free_PL`): the tables behind them are defined behind these functions.
- Not all tables of a screen are in its own file: `..._data` files in `ID` hold the part tables, `ps_letter_...`, `CPU_...`.
- cStageSelect and cWeaponSelect are in the build, with the members of cRoomResult (`work`, `bg`, `flash`, `poly4F..4GT`, `orderNow/Next`, `loadId`, `blackOut`, `isStopEvent`);
  their `work[]` begins at 0x580 and 0x540. cGallery and cOption have no `SSWk` and no `ss_w_...()`: nothing here fits them.
  `sisters.py` needs over a minute for each function: copy the texts of a class into the file, rename the class, and compile once with `try.py --all`.
- Same name, other code: `ss_w_SetTex` (cStageSelect: only the two kinds with a texture), `move_ss_work` (cWeaponSelect, 96% with the text of cRoomResult), type00 and type01 of cStageSelect, type01 of cWeaponSelect. `move_XY` there has no `ss_w_update` at its end.
- `BlackOut` matches in all three; cWeaponSelect sets `isBusy`, cStageSelect always stops the stream of the events.
- Two registers for the same 1 (`step` and `disp`): `int next = 1; wk->step = next; wk->disp = 1;` (type09). `int bit = 1; bit <<= f();` keeps the 1 over the call (type02).
  `no = a.x = table[i];` in one statement gives the extra copy (SetupCPURanking). A function whose last `if` has no `return 0` behind it: PickupPadData.
  A table of `u16 [][2]`, not of structs, when the address is made twice (SetupOmikujiType). An empty `case` for the end value turns the tree of tests (BlackOut).
- cPlayerSelect and cPlayerSelect_data: complete. For the other `_data` files: a table of colours is `f32 x[][4]`, not `VEC x[]` (`VEC` is aligned to 16, the section gets 8 bytes too long);
  `cObj.h`, `cScrSet.h`, `AtariCtrl.h` come before the header of the screen when that brings `cGame.h` (else the string says "cobj.h"). The order of `.bss`: `static` ones of functions first.
- What `init`, `release`, `select_PL` showed, for the same functions of the sisters: one `s16 i` for all short loops, `j` for the outer one of two; `wk = ssWk;` early in `init` and again in front of each loop; the loops over
  the parts end with `if (use == 1) { ... } else { break; }`; the search for the next character is `if (!found) { next } else { ...; break; }`; two equal calls stay apart when what follows both stands once behind the `if`
  (`moveStep`, then `diffStep`). `ControlAsyncLoad` goes through `SSWk *load = &loadWk;`. type51 uses `wk->number.` everywhere, no pointer. type07 reads column and row into two `u8` first.
  In a row of stores the last store of each value (0 or 1) comes out first: turn the row round.
- cWeaponSelect: complete, with its data (the part tables are in cWeaponSelect_data). FAKE places are left: a `goto` in `select_TECH`, `select_WEAPON` and type10 (a group of statements that stands once, in front of the last
  branch or inside another `case`), the index of type09. Tried: the group written twice (87, 77, 61%), as a guard with `return` (84, 76%), all tests in one `&&` (86%), behind the `switch` (86%); type10 with `if (item != EMPTY) { .. } else { off }` is
  nearest (92.1%): the compiler does not join the two. type09: 20 types and orders of the index, one for both lines always lacks one copy (94.4%).
  `routine[]` are the steps of the choice (`routine[0]` = SELECT_..., `[1]` its part), `cursors[]` where each cursor stands, `itemTop` the first of the 12 items on the screen. Work 80 and 81: the pictures of the buttons.
  `move` at its end and in the way back of SELECT_EQUIP draws `msg[0..1]` with `ws_msg_pos_data[posNo]` and `ws_letter_color_data` (the same loop twice).
- Showed there, good for cStageSelect too: a row of stores: the last store of each value comes out first, then the rest in order. An array index used in two loops of one function: `wk = &work[N + i];` in one, `work[N + i].` in the other
  (the store offsets tell: `0x9` against `0x549`). A value tested and then used: test the member itself, then copy it (`if (item[slot] != EMPTY) { item = item[slot]; ...`). `getStatus() < 2` with `sltiu`: `status == STATUS_NONE || status == STATUS_STOP`.
  A loop that starts with 0x20000 in the counter begins at 1. A `beql` to the other arm: turn `if (x == NONE)` round.
- What showed there: `if (x == END) end = 1; else end = 0;` gives `xori; movn`, a comparison as a value `sltiu`. An empty `case 0: break;` in front keeps the test `slti 2; bnel` (type04). Two tests of neighbouring bytes: `if` in `if`, as `&&` they become one load of 2 bytes (type03).
  `value = a; value += b;` where the sum stays in the register of the load (type51). A picture chosen by a table: the whole index in both lines, no local (type08).
- cStageSelect against cWeaponSelect, tried: only `BGmove_XY` is the same. Its types 01, 03, 04, 06 have other sizes and calls (type03 calls move_XY(), type04 FadeOut_Alpha(), type06 SetupDark() six times): read them on their own, do not copy.
- `move` of cStageSelect: the `do { } while (0)` must end in front of `if (special != 0xFF)` and begin at `playSE` or earlier. Without it 77%; the stage set in both arms 92.9%; `switch`, `while`, `? :`, other types are not it.
- cStageSelect: complete, with its data. `init`: the cases 1, 3, 4, 5 all begin `step = X; bit = 1;`, only the first uses it (FAKE in the others).
  `goto end` in SetupNextBattleCountry and `goto map_start` in `init` stay: a counter set to its end, a second test behind the inner loop, a longer condition of the outer one (64 to 70%), one body
  for both cases with an `if` in it, a fall through into an `if` (98.1 to 98.8%) are not it.
- Forms there: a loop over the countries is `for (bit = 1, i = 0; ...; i++, bit <<= 1)` or `i = 0, bit = 1`: the first load of the two decides. `list[num] = i; num++;` in two statements keeps `num` as a number, `list[num++]` makes a pointer.
  `moveStep++` where it is known to be 0 stores the 1 of the test before it. The request of an effect: `EFFECT_REQUEST()`, the case `SS_ON` first.
- Showed in cStageSelect, for the sisters: a member `pad` (JOY_WORK) and a `padRepeat` in each screen. The scale of a table goes through a local (`scaleW = *data++; wk->targetW = wk->w * scaleW;`, type09).
  A loop that goes to a colour: `to = data->to[1].rgba;` in front, `f32 end = *to++;` behind the `+=` (FlashColorProcessing). `u16 stick` gives `or stick, on` (ss_auto_repeat).
  `stage` of the battle: `Game.selectRoom = stage; Game.set_roomNo(stage); Game.selectStage = stage;`. Equal stores in both arms of an `if` (`step = X; moveStep = 0; subStep = 0;`), not one store of a `? :`.
- What the last functions of cWeaponSelect showed, good for the sisters: `no * 6 + MSG_X + n` gives `n + MSG_X` first and then the sum (`MSG_X + n + no * 6` does not). A row `request = 1; action = 1; kind = 0; timer = 0;` of a `BGWk`.
  `if (a) { if (b) { ... } else { NG } } else { NG }`: write the sound in every `else`, the compiler joins them. `Setup...()` or the three zeros of `plusWeapon` stand written out at each exit of `select_WEAPON`.
  A wrong button is asked with four tests and `||` (`ld` and a mask shifted by 24). `(u8)(wk->kind - 24)` straight in the index keeps the value of the `switch` in its register (type52).
  Two registers for 2: `int select = 2; routine[1] = select; ... wk->disp = 2;`. An early function-wide `VEC` that is not used explains a frame 0x10 too large.
- Names for all screens: `LORD_...` and `SELECT_PLAYER` in `cGame.h`, `STAGE_...` in `cRoom.h`; `BG_STEP_...`, `BG_ACTION_MOVE`, `BG_SLIDE_...`, `SS_PAUSE_START / FADE / FADE_END` in `SSCommon.h`. cRoomResult and cMissionAccomplishment do not use the last three groups and `SELECT_PLAYER` yet.
  `SS_STEP_...`, `SS_LIGHT_...`, `SS_REPEAT_...` (steps of the parts, `SSCommon.h`) fit cRoomResult and cMissionAccomplishment too; a type with steps of its own has an enum in its class.
- What a picture of a menu shows need not be guessed: `python process/notes/idview.py 0x123 scratch/x.png` draws all pictures of a file (0x11D title, 0x123 cStageSelect, 0x125/0x127 cPlayerSelect, 0x129 cWeaponSelect, 0x12D cMemoryCard, 0x131 cOption, 0x133 to 0x13D cGallery); `dataNo` in the table of the parts is the id. All ten menus are done (0x12B cRoomResult, 0x12F cMissionAccomplishment). A `TEX_...` for setNoLoadTexture() is the texture number of the file + 0x13F.
  Texts: `process/notes/msgview.py`; a `#MSG` file = number of texts at +8, table (place, length) at +0x14, codes of 16 bits; the `#ASC` file behind it (128 codes from +8) gives the letters.
