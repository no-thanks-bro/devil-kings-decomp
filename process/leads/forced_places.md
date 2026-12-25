# Forced places (`FAKE`): what was tried on 24 December, on top of the older notes

Match values of `tools/try.py`; "without" = the forced line simply left out.
- cMemory `getHeapRest` (`allocHeap` has the same picture, not tried): `if / else if` for the pitch in one common case 65%, the loop written three times 48%. An inline function for the loop did not compile
  (its types need `cMemory::`): not measured.
- cMotion2 `pkMtnALLOffsetToPhysicalAddress`: without 97.7% (`lbu` and `addiu a2` change places); `package->motion[i]` in the second loop the same; in both 64%; one `i` for both loops 73%; `num` in a local 75%.
- cPl `plCameraReq`: without, or a getter `getCamera()` 87.5%; calls through the pointer (one, both, a reference, set later) 66%; an inline function of the camera that finds the data 71%.
- Damage `attack_ck`: without 96.6%; the same with two tests joined by `||`, `while (1)`, or a getter for `isHit` or the flag; `*getEmflg()` 86%; inline functions with two `return`s 90 to 93%.
- main `MainGsSetDefDBuffDc`: both orders, `a = b = 0xFF`, copied from the other one, `~0`, five inline setters: 97.7 to 98.1%, always one `li` for both.
- sub_mori `cQue::push`: the search inside of `if (priority != TOP)` 87.5%; the block for the top written twice 72 and 86%; `||` 76%; the search as an inline function 46 to 50%; the test in the `for` 44%.
- cOption `move_Confirm`: the end written out for cancel, also as an inline function or with `else if`: 97.4%, the compiler joins only from `playSE` on and leaves `b; li a1,2`, the game has one `bnez`. `else { return 0; }` with one end 83%.
- cPl08 `r1_Attack_ryuha5`: without 97.5% (one `bnel` for `bnez`); `>= 3`, `%= 3`, the sound first, an inline `isFrame()`: worse. `r1_l2Attack`: without 96.8%; the state in a local or `seq` at the top the same; `mat` at the top 85%.
- r007, r009 `room_TimeEffect`: a getter for `gameFrame` 69% (the compiler still makes a `movn`); a local `now` set in each block 94.4% (one copy missing); only `time = N; time += gameFrame;` or `time = N; time = time + gameFrame;` match.
- cEmGroupInfo `move_act_wait`: every real loop (`do`, `while`, `for`, `while (1)`, `continue`) 88.9%, three `nop` too many: the game has no loop there.
- Not looked at: cPl02 `r1_Attack_ryuha2`, `include/cParts.h`.
- cDebug `ftoa`, the `goto end` that all length checks share: `return text;` at each place 81%, also through a local; the first check in the `for` 97.2%.

## 25 December: the files no other lane held (forms with the values of `tools/try.py`)

- sub_vram: solved but for two places (three marks before). The casts were helpers for packets: a static inline `setPoint(&packet.pos[n], xy, z)`, macros that take the packet's address (`SET_PACKET`, `SET_UV`), and a copy of the
  register as a structure (`tex0Field = tex0Field`). Left: the colour (`SET_RGBA`; plain, `(&a)->rgba` or an inline setter 56 to 83%), and the points in `Color_edit_win_disp`
  (`setPoint` for both 97.3%, for one of the two a match; a local for the point or the tile 71 to 88%, one inline function for both points 87%).
- cMemory: `getHeapRest` with the loop written three times 48%, as an inline function (it compiles now) 33%, a second `switch` in one common case 67%, with `default:` 81%, `if / else if` 65%; `allocHeap` three times 59%,
  a second `switch` 66%, with `default:` 82%. The table of the game leads to three different places, so one common case is out.
- cMotion2 `pkMtnALLOffsetToPhysicalAddress`: the loop as an inline function, `continue`, `if (package != NULL) { }`, the base or `num` in a local, `&package->motion[0]`, `while`: all 97.7%, the same two instructions; `u32 i` 93%.
  `permute.py` (3 minutes): nothing better.
- main `MainGsSetDefDBuffDc`: `-1`, `0x1FF`, `0xFFL`, `0xFFU`, a `u8` or `u64` variable, an inline setter, each picture on its own (98.1%), a loop over both (37%): always one `li`. `permute.py`: 98.1%, a chain. `loops.py`, `gcse.py` and `lreg.py` were not used on any of these.
- sub_mori `cQue::push`: `switch`, an empty `if` with `else`, `do { } while (0)` with `break`, the test in the loop, `now = first` in the other arm: 51 to 87.5%. `u16` for `now` and `prev` 94.8% (a hint of `permute.py`): the
  registers fall into place, but the jump still leads to the test `now == first` and not behind it.
- cPartsMangager `SetOT`: without `numInst` 96.2%, `int` 97.4%, without `numBone` too 84%. The value is really worked out; the mark stays.
- CockpitParts_Counter `move_Inmortal_end`: without the test 41%; tests of `rank` 94% and of `ACTION_STOP` 78% leave code; a `switch` on `now` with `case ACTION_OUT` and `default` matches as well, so the test is one of `now`.
- `include/cParts.h`: an `enum`, a local `extern`, a local type, structure or reference, a label, `__FUNCTION__` in `if (0)`, `do { } while (0)`: all are inlined. Only a static variable stops it (measured in a small file).
- Not looked at, other lanes held them: Damage, cEmGroupInfo, cEnemyHuman, the rooms, the players, the menus, libgs.
- cWeaponSelect type09 (`cell`), once more: the index through a cast, `& 3`, set inside of the brackets, in `i`, `no % 4`, a pointer to the row: 49 to 94.4%. The table's address needs its own register there ($a1).
- cMemoryCard, cGallery: a variable that another file uses too must not be declared `extern` in a header that its owner includes: the order of `.bss` follows the first declaration. So `MPoly` is declared in cTitle, and `mcapp.h` has a guard.

## 25 December, second pass: what each forced form does to the compiler

- Solved: sub_vram (one macro for each member of a packet, used everywhere, `SET_POINT(&disp->bar[i].pos[0], ..)`; a long place with a sum of floats first into a local), libgs `Get_clut_addr` (the member read twice).
- No mark any more: cMemory (a jump to the end that three cases share), `room_TimeEffect` of r007 and r009 (`time = 230; time += gameFrame;` has nothing forced in it). A local for `gameFrame` in front of each sum 94%, 24 other forms at most 81%.
- cMotion2 `pkMtnALLOffsetToPhysicalAddress`, mc `mcSetFileWorkArea`: in the scheduler's table `lbu` has rank 4, `addiu` 2; only the edge of a loop between them turns it. A real loop around the first `for` 57%, around both 86%, around the second one, `for (;;)`, the
  pointer set in the `for`, a reference to the array: 97.7%.
- Damage `attack_ck`: the compiler moves all tests at the top of `do { } while (0)` to its end, up to the next loop; so the first `cse` no longer sees the reads of `emflg` in one stretch and `gcse` joins them (`$a0`, `$a1` change places). The inner loop stops that
  after the second test. All tests in one `if` 89 to 96.7%, the first ones in the `while`, nested, a block or a local for `emflg`: 96.6%. Next: what else ends the moving after `isHit`.
- main `MainGsSetDefDBuffDc`: the forced one is a constant of 32 bits, the other one of 8, so they are not joined; every constant written into the field is of 8 bits.
- cEmGroupInfo `move_act_wait`: nine forms of a real loop, all 88 to 89%: it aligns the inner loops (three `nop`) and the counter takes the register of `this`.
- cPl `plCameraReq`: the variable leaves only the `lui` of the address in front of the `if`. `switch`, the other order, a local for the place, `return` first: 51 to 87.5%.
- cPl04 `r1_lAttack`: 24 forms (types, one variable for each block, an inline function, `legNo` for all): 98.3% at best, always the same 8 registers.
- cPl08: in `r1_l2Attack` any value read there matches, `getFrame()` too. In `r1_Attack_ryuha5` a statement must stand behind the inner `if`, else `gcse` has no place for its read of `frameCnt`; eleven forms of the `if` 95 to 97.5%.
- sub_mori `cQue::push`: a flag `top` for both ways into the block: `int top = priority == TOP; if (!top) { search; top = now == first; }` 88.5% (one of the two jumps falls into place), set in both arms 65 to 89%: the comparison leaves an `xor`; `switch` with
  `case TOP` behind the search, `do { } while (0)` with `break`, `prev == ITEM_NONE`: 44 to 77%.
- Traces only, they stay: cEnemyHuman, cPlMain, cPl02, CockpitParts_Counter, cVram.
- cCamera `set_motion_frame`, `data = NULL;`: something sets the pointer again between the reads of `file->track[]` and the four starts of the lists, and nobody reads it. `data = file->track;` matches too. Excluded: the pointer used on as the start of any of the four lists, as `value` or as the cursor, `motion` read again. Ten more forms (`file` set in both arms of an `if`, `file` alone, a helper that copies `track[]`, `data` or a `u8 *` as the start of the lists, a loop, a pointer to `track`): 33 to 71%, 71% is the function without the line.
- libgs `MappingT32`, `tex0 = 0;` in front of `tex0 |= ...`: not marked, the value is used; `tex0 = 0;` in the `default` of the switch matches too.
- Menus, 25 December, `permute.py` (5 minutes each, 1,200 to 2,500 versions) from the version without the forced line. Nothing better than the start: cOption `move_Confirm` with the end written twice (97.4%), cStageSelect `init` without the three `bit = 1` (96.3%),
  cWeaponSelect `select_TECH` with the way back written twice (86.8%), type10 with `if (item != EMPTY) { ...; break; }` that falls through into `case SS_OFF` behind it (88.6%). cStageSelect `move` without `do while (0)` (77%) and type10 with the block twice (60.6%): only senseless forms (`bool` for a room number, `(s8)item`), no match.
  type09 from one `cell` for both lines: the search finds the form that is there (`kind % 4` in the first line) and no other. Not searched: `select_WEAPON`. Not used on any of them: `loops.py`, `gcse.py`, `lreg.py`.
- `tools/permute.py`, 4 minutes each, from the version without the forced line (25 December): cPl `plCameraReq`, cPl08 `r1_Attack_ryuha5`: nothing better in 3,000 versions. cPl08 `r1_l2Attack`: a match only with another unused copy
  (`u16 ret`), so any variable without a use will do. main `MainGsSetDefDBuffDc`: a chain, 98.1%. r007: 94.4%. Damage `attack_ck`: only an equal score. Not run: cMemory, cMotion2, cPl04 `r1_lAttack`, sub_mori, cOption.
- cOption `move_Confirm`: solved, `cancel` is a local that is asked twice.
- sub_mori `cQue::push`, the same idea: `int top = priority == TOP; if (!top) search; if (top || now == first)` 89.9%: `top` is asked again behind the search. `priority` in a local for both tests 84.7%.
- cStageSelect `init`: without `bit = 1` 96.3%, `i = 1` 98.5%, `bit = 1` once in front of the `switch` 96.3%, `request = bit` 76%. `move`: `while (1) { ... break; }` matches too, so it is a loop that runs once; without it, the loop only around `no`,
  the mode, the lord or `extraStage` in a local: 71 to 77%.
- cWeaponSelect (`select_TECH`, `select_WEAPON`, type09, type10): not tried again in this pass. A local asked twice does not fit the first two as they stand: the shared block lies before the last branch, or behind the tests of the pad.

## 25 December, third pass

- Solved: cCamera `set_motion_frame` (`file = NULL;` where it is declared, set again below), cEnemyHuman `hit_mark_eff_call` (`return` behind the condition), cPl02 `r1_Attack_ryuha2` (the remainder in a local that is not used; the division is in the code),
  sub_vram (`GS_COLOR` is four bytes, `RGBA_WORD()` the word; all users of `libgs.h` match with it), cEffSrp (no mark: `work` is one variable for two things; `no` or `n` in its place 99.5 to 99.6%).
- What `do { } while (0)` does: the first `cse` stops at the end of a loop, so an address behind it gets a register of its own. An `if` with an `else` that leaves no code does the same. cStageSelect `move`: `else special = STAGE_NONE;` in place of the loop.
  Without effect there: an empty `else`, a `switch`, the call in the condition, inline functions; `set_roomNo()` in both arms 93%, `else Game.selectRoom = stage;` 95%, `else no = 0;` 96%. Look for the same cause in Damage, cPlMain, cMotion2, mc.
- cStageSelect `init`: the stores of 1 in the cases use the register of `bit`, so `bit = 1` stood in each of them. `1 << i` in the loop, `bit` set at its declaration: 94 to 96%.
- cWeaponSelect type10: the block twice (also as `if / else`, without `action`, `action` set later) 52 to 62%: `this` and `wk` change registers, so the block was there once when the registers were given. `select_TECH`: a flag for the way back 79 to 87%, its test
  stays in the code; the constants of the block are loaded anew, so two ways lead into it. `select_WEAPON`: the choice twice 77%, behind the `switch` 86%. type09: `cell` in both lines as `s8`, `u8`, `int`, `i` 94.4%, `no` 86.5%, in none 92.2%.
- cEvent `evtSet`: the constant 1 must live on behind the load of `list->work`; other orders, `work` set first, `i` outside: 58 to 79%.
- cRoomResult `score_move`: the end twice, also with other names for the bar, 97.4 to 98.1%, `break` 99.2%, `if / else` with one end behind both 94 to 96%.
- cVram `Mem2vram_addr_id`: `fileNo` must come before `kind` (`lreg.py`: 13 uses against 12, without the second test 11). `switch`, two arms, `||`, `&&`, a test of `sent`: 91.5%; a test of another type or of VRAM_EFF stays in the code (98 to 99%).
- cPlMain `setSpComboLight`: no test of the player in the second half of the code; three cases with one `break` are enough. One or two cases, an `if`, nothing: 72.7%.
- r007 `room_TimeEffect`: the share as a local, a constant, an inline function (three), the sum with `int`: 69%; added once at the end 64%.

## 25 December, fourth pass: players, cEmGroupInfo, counters

- cPl08 `r1_l2Attack`: solved. The unused value was one inline getter too few: `setMotion(getMotionPtr(), .., sequencePtr, ..)`; its twin `r1_Attack_ryuha2` has both getters. `getSequencePtr()` alone, or `getWMatUniq()` for the matrix of the hand, matches
  too, both getters together 96.8%: the game proves one more inline call, not which one. The names of all inline functions stand in `config/functions.csv` behind main 0x2a4000: the menu to choose from.
- cPl08 `r1_Attack_ryuha5`, 16 forms: `switch`, `++throwSeCnt == 3`, an inline function for the sound (with or without a value), `frameCnt % 6` in a local, all 97.5%; the test in a local asked twice 95.8%, `do while (0)` 94.2%, `tobiNo = TOBI_NONE` last 94 to 95%;
  `frame = frameCnt;` set anew in front of each of the two questions 99.2% (only the `bnel` is left). `TOBI_ATTACK_DATA` has no destructor in the game.
- cPl04 `r1_lAttack`, 14 forms: getters for the motion, the sequence, the frame, `attackStep`, `motStopTimer` 98.3%, both pointers through getters everywhere 95.2%; a variable for the side that is set for the legs and the arm 97.5%, for both arms 96.9%, for all three 95%. What is stuck: the side read for the
  shot's arm (`lbu v1, side`) is dealt out after the block, so its variable lives in a second block too; the one of the way back is not (`v0`), nor the one of the legs. `permute.py`, 5 minutes from the version without `no`: nothing better in 6,251 versions.
- cPl `plCameraReq`, 10 forms: the pointer used in one call, in both, set above the test, just in front of the `if`, through an inline function (pointer, reference) 62 to 66%; `return` first 85%, `do while (0)` 71%. Evidence for an unused local: the `lui` of
  CamWork stands in front of the question for `kind`, both calls make the address themselves; `cCamera *cam = &CamWork;` at the top is a habit of the game (cObj, cSndSE, pad, YsClip), as `SYSTEM_WORK *sys = &Sys;`.
- cEmGroupInfo `move_act_wait`: evidence for the `goto`. The compiler puts the head of a loop on 8 bytes: 3,149 of 3,232 places in the game that a branch jumps back to are (without copies of blocks and plain `b`). The head of this one, 0x191434, is not, those of
  its inner loops are. The other loops made with `goto` (`act_EvName`, `act_CinemaScopeEv`, `act_MissionPanel`) have the same trace.
- CockpitParts_Counter `move_Inmortal_end`: the test is known: `now == ACTION_OUT`. The register that holds `rank` (4, RANK_MAX) lives to the end though nobody reads it: it was the 4 of a comparison, and ACTION_OUT is the only action with the number 4.
  Tests for ACTION_IN or ACTION_WAIT 74.5%, `ctrl->getAction()` 74.6%, a `switch` over three actions 84.5%, another value in front 41 to 79%.
- cPartsMangager `SetOT`: a table is read with `numBone` for nothing; `numInst`, `matOfs`, both, or `numInst` without the local `numBone` match. So it is the head of the loops of PrepareTrans(), taken over; which of its lines is open.
- r007, r009 `room_TimeEffect`: no new forms.
## 25 December, N22d: cWeaponSelect and cStageSelect, from the control flow

What the compiler does with two equal blocks (seen in `x.i.jump2`): it goes through the code from the front, takes the FIRST one out and jumps to the LATER one. If the last one falls into the end of the function, a `use` behind its call
stops this and both stay. A block that is there once, in FRONT of its second user, was so in all forms tried only with a jump back.
- cWeaponSelect type10, `goto off`: the ground given above (third pass: `this` and `wk` change registers, so the block was there once) was wrong. That came from `item %= 4`: with the block twice, `item` lives past a branch and takes
  a register before `wk`. With `cell = item % 4` in a new variable (`s8`, `u8`, `int`) all registers are right, 89.4%, and only the place is wrong: the block stays in `case SS_ITEM_SET` and goes from `case SS_OFF`; the game has it the other way
  round. The long part in `if (item != ITEM_EMPTY)`, the block in the `else`: 92.1%, both blocks stay. `return` in one or both, the block first in the `if`: no change. An inline function for the block, without `cell`: 60.6%.
- `select_TECH`, `goto back`: the block loads 1, 1, 2 and `this + 0x8000` anew though `$s3`, `$t2` and `$s0` hold them, so it had its label with two ways in before the first `cse`; written twice it uses the old registers (86.8%).
  It is right in every form with one block and two ways: `if (down || up) { if (down) .. else ..; back }` 98.4%, with the first test in a local 98.6%, set in front of all 98.2%, one mask for both 98.4%. What is left is only the question asked twice:
  the game tests `down`, equips, tests `up`, cancels, then the block, then the cursor. The compiler could turn the parts round to that order only if there were no label in the part that equips, and it has several. `do { .. else break; .. } while (0)` 73.9%.
- `select_WEAPON`, `goto select`: the block twice 77.1% (the first copy uses the registers it finds). `case CHOICE_START: case CHOICE_MAIN:` together with `if (routine[1] == CHOICE_START)` inside 92.2%: the body is right, but the dispatch becomes one test
  of a range; the game tests 1, 0 and 2 one by one, so the cases stood apart. The block lies between `CHOICE_MAIN` and `CHOICE_DETAIL`, so it did not stand behind the `switch` either (86%, second pass).
- type09, `cell`: no better in 15 forms. `cell` as one variable for both lines, the table as a structure, as a flat array with `cell * 2` and `cell * 2 + 1`, `cell = wk->kind; cell %= 4;`, the two bytes in locals first, the product in a second step: always 94.4%, the copy
  `daddu v0,v1` is missing. No variable at all, or `cell` set anew before the second line: 92.2%, `andi` twice. So the game worked the index out in two ways that become equal only behind the first `cse`.
- cStageSelect `move`: what is missing must be there in the first `cse` and be gone right after it. Two `if`s with one condition, one inside the other, `Game.selectRoom = stage = special`: 77.2%, joined before it. `else special = stage;`, `= 0`,
  `= convert[stage][1]` (never read): 96.2%, gone too late; `else stage = convert[stage][0]` 94.1%.
- cStageSelect `init`, `bit = 1`: `$t0` is the register of `bit` in the loops of the first cases, and in the last three cases the 1 is in `$t0` too, though `$a0` is free.
- `permute.py`, 4 minutes each: type10 from the block twice with `cell` (4,352 versions): nothing above the 89.4% of the start. `move` without the `else`: 86.7% at best, with a senseless cast to `float`. Not run in this pass: `select_TECH`, `select_WEAPON`, type09, `init`.
Rulings on these places:
- cWeaponSelect `goto leave_list` (was `back`, `select_TECH`), `goto show_weapon` (was `select`, `select_WEAPON`), `goto hide` (was `off`, type10): no `FAKE`; the block stood there once, with two ways in.
- cWeaponSelect type09 (`cell`): stays `FAKE`.
- cStageSelect `init`, the three `bit = 1`: stay `FAKE`.
- cStageSelect `move`, `else special = STAGE_NONE`: stays `FAKE`.

## 25 December, fourth pass: outside of the menus, from the game's assembly

- Solved: mc `mcSetFileWorkArea`: `buf` itself is the cursor and `data = req->data;` is read back (`idioms.md`).
- cPlMain `setSpComboLight`: `switch (id)` with three cases that do nothing, between the two calls. Any three numbers match, with one or two `break`s, with `default` too; in front of `GetInitAmbScr` 72.7%. With something in the cases, it stays in the code: the same values again 71%, the addition in each case 80%; so they were empty. So a three-way choice stood there
  that leaves nothing; the only one in the function is the one of the three lords, which the other arm has with values. This is what is written now.
- cMotion2 `pkMtnALLOffsetToPhysicalAddress`: the sister `MtnOffsetToPhysicalAddress` has the same head, reads `num` first and matches without a loop; so something stood here that is not there. In both schedulings `lbu` (4) wins over
  `addiu` (2), so it needs the edge of a loop, the edge of a block that is gone after the second scheduling, or an unready base; a copy of the parameter as the base is out (both would be alive over the call, in two registers).
  `data` in the test, in the sum or as the base of `motion`, `motion` set twice, two pointers, the entry in a local, `u32 *` with `+=`: 97.7%; the test in front of `package` 50%. `permute.py` (4 minutes): nothing.
- Solved: Damage `attack_ck`: `u32 flag = atk->flag;` in front of the test for ATK_FLAG_PASS_PL (98.42%, all registers right) and `*pl->getEmflg()` for the flags of the player. The compiler moves the tests at the top of a loop to its end, up to the last
  exit before it has counted 30 instructions (`expand_end_loop`). With `pl->emflg` that was the `break` of EMFLG_PL_SELF, number 25; the mark of the loop then stood at the label behind it and `reorg.c` took the jump there for a likely one.
  The inline getter adds a few that leave no code, so the mark stands elsewhere. Without effect: `&&` in one condition 94.7%, `goto` 96.3%, nested 90 to 92%, `while (pl != em)`, `continue` 96.6%, `pl` set in the loop 85 to 87%, `emflg` in a local too 87%.
- main `MainGsSetDefDBuffDc`: `if (rect)` asked twice, `|= 0xFF` for one or both, a copy through `int`, `| 0xFF` on the value of `org`, a cast to `s16`: 97.72%, one `li`.
- cEvent `evtSet`: `loopCnt` from a local 65%, `list->work` in a local, `frame` before `work`, a pointer to the model, `i` declared in front 61.5%, a test of `list` 11%. `permute.py` (4 minutes): 65.4%, `endFrame` first. The constant shares `$v0` with the load behind it in all of them:
  the two lives do not touch, and the one that is dealt out first takes it. Only a second use of the 1 behind the load that leaves no code gives `$v1`: a second store of 1 into `playing`, nothing else in memory is known to be 1.
- cVram `Mem2vram_addr_id`: the uses are countable in the code: `kind` 12, `this` 9 without the counter and 2 for each `count++`. 11 are not enough to be dealt out before `kind`, so `count++` stood at least three times, and the test for VRAM_EM decided
  between two of them (its `li` is in the game). Which test parted the other two cannot be seen: `addOn` leaves
  two instructions (97.8%). Three kinds in a row, `if (VRAM_SYSTEM) { ..; count++; } else if (VRAM_EM) { count++; } else { count++; }`, also as a `switch`, 96.41%: all saved registers right, only the `li` of VRAM_EM at the end of the
  VRAM_SYSTEM block is missing; so the way through that block asks for VRAM_EM too, in an `if` of its own.
- sub_mori `cQue::push`: evidence for a jump into the block: it does not use the address of `item[no]` that the test for PRIORITY_TOP has just made, so two ways led into it before the first `cse`; and the way from the test does not ask
  `now == first`. An inline function for the search with `||` (three forms) 46 to 50%, a flag with `u16` 89.9%. `switch` with `case PRIORITY_TOP:` inside of the `if` gives the right jumps too (94.8%, five registers), which is the same jump by another name.
- cRoomResult `move`, `show`: the block twice 713 instructions, as an inline function 709, the game 517: it was there once. The table leads to two different places and no flag is tested: a flag and falling through into MOVE_CURSOR 97.7%, its test and `= 0` stay.
- cRoomResult `score_move`, `end`: the same condition asked again behind `if / else` 99.40%, all blocks as in the game, but the first way goes through the second question; a flag set to 1 in both places 99.09%, that way leads to the end as in the game,
  but `= 0` and the test stay; the condition in a flag 92 to 94%, the condition the other way round 98.1%. So the game jumps past the question.

## 25 December: rulings of the main session

- cRoomResult `move`, `goto show_tresure` (was `show`): no mark any more. The game's code has the block once and two ways lead into it, so the jump is the game's own.
- cRoomResult `score_move`, `goto count_end` (was `end`): no mark any more. The game jumps past the second question into the block.
- sub_mori `cQue::push`, `goto put_at_head` (was `top`): no mark any more. Two ways led into the block before the first `cse`.
- cPlMain `setSpComboLight`: the mark stays. That a `switch` with three cases stood there is proven, what was in it is not.

## 25 December, F10: once more, with the statement that changes nothing in mind

Solved, the mark is gone:
- cMissionAccomplishment `exit`: a limit of the `u8` from 0 to 255, written like the other limits of the game, matches; `max(n, 0)` and `n > 255 ? 255 : n` too. The same as an `if`: 96.9%. So a limit stood there, its exact form is open.
- cPl04 `r1_lAttack`: `f32 blend = 0.0f;` for the legs and the arm, as in `r1_Attack_ryuha4`; side and number need no `int no`. In front of both calls, or set again before the second one; at the top of the function 98.3%.
- cStageSelect `init`: `bit = 1;` must stand in front of the first line about WORK_HEAD_CONQUEST (behind it 98.1 to 98.8%), where START_AFTER_RESULT has it in front of its loop; without it 98 to 99% for each case. The cases are copies without the loop: a slip.
- r007, r009 `room_TimeEffect`: 9 more forms (offset in a local, `else if`, `+=`, the sum with a constant quotient, `gameFrame` set to itself) 53 to 78%: only number first, then `+=` gives the code, so that is what is written.
FAKE turned into GUESS, a leftover with a trace of its own in the code:
- cStageSelect `move`: `else { room = convert[stage][0]; }`, `room` never read. The table is filled in the game and nothing else uses it. A flag that nobody reads or `room = stage` match as well; `stage = stage` 96%, a macro with `do while (0)` inside of the `if` 77%.
- cPl `plCameraReq`: the pointer matches inside of the `if (!check_EmPl())` only, there at the top or right in front of the calls, also as a reference; in front of it, or a member set to itself, 56 to 88%. The trace is the `lui` in front of the test.
- cPartsMangager `SetOT`: no new form; the trace is the call of getNumRefBone() whose result is only good for that table.
Still FAKE:
- cEffSrp: `x = x < 0 ? 0 : x` (or `MAX(x, 0)`) matches as well, but the game has no such limit in the three other places with these lines, and behind `&= 0x1F` it has no reason; an upper limit of 0x1F stays in the code (96.7 to 98.6%).
- cEvent `evtSet`: the second store must stand between `work =` and `endFrame =`; `playing |= 1`, a limit to 1 match as well. `if (!playing)`, `playing = playing`, a local, the 1 for `loopCnt` 19 to 62%.
- cPl08 `r1_Attack_ryuha5`: an empty test (`if (throwSeCnt) { }`) or an unused `getPartsPtr(0)` match as well; members set to themselves, limits, unused getters of one line 97.5%: what stood there had a value of its own or a jump.
- cVram: the third way as a test for VRAM_SYSTEM 99.1% (`em_sys`, two registers), as a `switch` with VRAM_SYSTEM, VRAM_EM, `default` 99.6% (one `li` missing); `count = count` or a limit 91.5%, 98.7%.
- cMotion2: 28 more forms, among them the whole body in a loop that runs once (84%), `num` or `motion[0]` set to itself, `package` set again: 97.7% at best.
- main `alp`: 13 more, the member set to itself, set twice (98.1%), a limit, the variable at the top (93.5%): always one `li`.
- CockpitParts_Counter: the test must have a store in both arms; `if` with one arm in front or behind 76 to 94%, `? :` 41%.
- cWeaponSelect type09: 190 forms (six types of `cell`, the table as array, row, flat, the value in a local as in cRoomResult): 94.4%.
- Not tried again: cPlMain (ruling), cParts.h.
Ruling of the main session on F10: the pointer in cPl, the table in cPartsMangager and the `else` in cStageSelect are GUESS (ordinary leftovers with a trace); r007 and r009 need no mark; `bit = 1` and the limit in `exit` are GUESS, not bare "slips": written as a programmer would, but not proven. The 11 FAKE that are left stay.
