# The 21 players: cPlNN, cPlWepNNMM, cEPlNN

Pattern, complete with data: `src/modules/cPl00.cpp`, `cPlWep0000.cpp`, `cEPl00.cpp`. Read them first; they are faster than any description.

## In order

1. `newunit.py modules/cPlNN modules/cPlWepNNMM... modules/cEPlNN`; the sources go into both modules by themselves.
2. cPlNN: take over from cPl00 what is equal (table below), draft the rest at once, `try.py SRC --all`, then the misses.
   `sisters.py FUNC` from a finished function writes the ones that differ only in numbers.
3. Its weapons, then cEPlNN. In 13 of 21 `sub_move` only calls `eplSubMove()` (40 bytes); longer in 00 01 03 04 08 10 13 14. Then the data and the includes: `verify.sh` says what is missing.
4. The proof: `try.py ... --all --data --image cPlNN,cEPlNN`, then `verify.sh`: both modules identical.

## Includes of a file

- `#include "cObj.h"` **first** (else the file says "cobj.h"), then its own header, `cScrSet.h`, `AtariCtrl.h`, `cEmCtrl.h`. These five strings are in every file here.
- cPlNN also `cIdDrawManager.h` (`reserve` of cIdObject). **Not** `cCockpit.h`: that adds `fill` of BlurWork, which only cPl09, cPl11, cPl13 and cPl15 have. `cRoom.h` and `cGame.h` do not bring it any more: a file that uses the cockpit includes `cCockpit.h` itself. cPl15 has one more `reserve`.
- cEPl00: `cIdDrawManager.h`, `cCockpit.h`, `cRoom.h`, `cScroll.h`. Of the cEPl files only 00 and 14 have `fill`: leave `cCockpit.h` out of the others.
- Some weapons have `fill` too (0905, 1505), others `isStepOverFw` (1005, 1300, 1500): `newunit.py` lists what a file must have.

## What a player replaces (virtual functions of cPl)

- Every one: constructor, destructor, `CreateWeapon`, `Initialize`, `Release`, `r0_init`, `r1_lAttack`, `r1_lAttackBack`, `r1_lAttackJump`, `r1_hAttackJump`, `r1_Attack_ryuha0`.
- Many: `plCk` (18), `r1_Attack_ryuha1..3` (16), `r1_spCombo` (16), `ryuha4` (14), `r1_l2Attack` and `..Back` (12), `seqFreeChk` (11), `ryuha5` (8). Eight have `AttrWepEffSet` / `AttrWepEffDel` (01 07 09 10 11 12 13 15).
- The number of functions and bytes: 00 15/8,960 ... 16 to 20 10-12/5,200, 09 32/22,300, 01 42/21,700, 07 26/21,600, 15 33/21,300.

**Equal but for addresses** (compared with masked relocations; copy, rename the class):

| function | players |
| --- | --- |
| `CreateWeapon` | 00 05 17 18 19 20 (the others have one or three weapons, or a flag more) |
| `r0_init` | all but 11 and 13 |
| `Release` | all but 00 and 08: only `commonRelease();` |
| `r1_lAttackBack` | 02 03 05 06 07 09 10 11 13 to 20 (00 differs) |
| `r1_lAttackJump` | 00 06 14 / 05 10 / 12 13 / 16 to 20 |
| `r1_l2AttackBack` | 01 02 15 / 04 to 09 11 13 |
| `Initialize` | 16 18 19 / 17 20 (the tables of the data can still differ) |
| `plCk` 19 20, `setDefaultWepAttack` 09 15, `plRyuhaOkCk` 10 11 | |
| weapons: `Release` | all 37 |
| `r0_init` | 30 of 37 (`rno0 = 1;`) |
| `attackPosScale` | 0105 1100 1107 1600 / 0307 0310 0311 0405 0406 0601 0602 0607 0907 1401 1402 1507 (empty) / 0900 1500 / 0905 1505 |
| `Initialize` | 0601 0602 / 0905 1505 / 0907 1507 / 1401 1402 |
| `plWepCk` 0601 0602 1401 1402, `r0_move` 0700 1200 1500, `attack` 0600 1400 (0000 is 99% of them) | |

cPlWep1600 is the weapon of 16 to 20: one file for ten modules.

**Done: 00 to 03, 05 to 08, 12, 16 to 20** with their weapons and cEPl modules, all identical, data too (the place of the table of `cEPlNN` is right without a change;
`cEPl01.cpp` and `cEPl13.cpp` have data of their own, `sp_act`, which stands in front of that of `cPlNN`).
A second pattern: `cPl16.cpp` (attacks by the number of the motion, a table of frames in the function), `cPlWep1600.cpp` (one weapon for several players:
tables of places on the stack, trails by player), `cEPl16.cpp` (the short form; it needs `cIdDrawManager.h` and `cScroll.h`).

**Compiled and MATCH with only the class renamed** (`sisters.py` needs many minutes for these: copy the text, rename, one `try.py --all`):
- `CreateWeapon` of 05: from cPl00 (12: near cPl16, a weapon more; 08: near cPl00, a flag more).
- `r0_init` of 01 to 10, 12, 14, 15 and `Release` of all but 08: from cPl16.
- `r1_lAttackBack` of 02 03 05 06 07 09 10 11 13 14 15: from cPl16 (with `PL_STATUS_L_ATTACK_BACK`).
- `r1_lAttackJump` of 06 14: from cPl00. That of 05, 10, 12, 13 is neither the one of 00 nor of 16.
- `r1_hAttackJump` of 10: from cPl00 with effect 0x405 in place of 0x301 (99.2%, only this number differs). Of 05: from cPl17 (89%) without `plStatus |= PL_STATUS_ATTACK` at the top and the
  `PL_STATUS_SP_COMBO` at the end; `set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H)` in case 3, `timer++` in case 5.
- `r1_lAttack` of 13: cPl18 (76%), its effect hangs on `attackStep == 4` and on `FLOOR_WATER`.

**From cPl05** (`src/modules/cPl05.cpp`): `r1_lAttackJump` of 10 (all of it); `r1_l2AttackBack` of 04 to 09 11 13 (`pl_to_normal();`); a style whose button is held (`holdState`, `holdTime`,
`cPlNN_Keyck_ryuhaN_M` = `(padBit & get_RyuhaBatton(N)) != 0`); a scene of the camera for a style (`PLFLG_CAMERA`, `plCameraReq`, `resetEvtCam`); a row of blows on the ground made by hand (`ryuha3`);
a super combo that lasts (`r1_spPrepare`, `plCk`); effects of the weapon that an event exchanges (`cPlWep0500::plWepCk`).

## A step

`cPl::r0_move()` calls the function of `rno1`; `rno2` is the place in it: `switch (rno2) { case 0: ...; rno2++ (or = 1); /* no break */ case 1: ... }`.
- **Case 0**: `motion.setMotion(motionPtr, NO, NULL, 0, sequencePtr, NO, 0.0f, blend, flag)`, `plPadInputClear()`, `attackStep = 1`, effects, voices.
- **Case 1**: `if (!motStopTimer) { if (motion.moveMotion() == _Motion::STATE_END) {...; pl_to_normal(); } }`, then what happens at a frame,
  `if (motFramePassCheck(20.0f) == 1)`, and at the end `u32 seq = motion.motion[MOTION_HALF_0].seqFlag; checkPadChangeAction(&seq);`.
- **A style (`ryuha`)** begins in front of the `switch` with, in this order: `setAttackType(CPL_ATK_TYPE_RYUHAn); plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK; ckPlFlagBits |= 1 << n;`
  the end takes the bit away again. (Style 4 of cPl00 sets 0x16 and takes 8 away: the game's own slip; do not mend it.) The super combo does the same without `ckPlFlagBits`.
- **Attacks in the air** end behind the `switch` with `if (plStatus & PL_STATUS_SP_COMBO) setAttackType(CPL_ATK_TYPE_SP);`.
- Something thrown: `r1_Attack_ryuha0`, `..4` of cPl00 (`TOBI_ATTACK_DATA`, `Tobi_Standby`, `Tobi_Control`, `Tobi_Shot`, `tobiNo = TOBI_NONE`).
  `TOBI_ATTACK_DATA data;` as one local is right everywhere since `ATK_CK_WORK::init()` writes its `memset` out: no second variable, no cast, no mark.
  The numbers of all shots are in `eEmId` (`EM_ID_TAMA_...`, cEnemy.h), named after the way they fly (`cTobiBase::Init`).

## Forms that match

- The first part: `getPartsPtr(0)->worldMat`, never `child->worldMat` (a `nop` or an early `lw 0x1F4` tells). `worldMat` alone is the matrix of `this`; no cast is needed.
- `if ((stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)`: two branches; without the assignment inside the compiler makes one.
- Order of `plPadInputClear()`, `setAttackType()`, `attackStep`, `rno2` in case 0 differs from function to function: `try.py --variants` with the permutations.
  One register for `rno2 = 1` and a type 1: the type is set first.
- `VEC move = {0.0f, 0.0f, 20.0f, 1.0f};` and four assignments give different stores: try both. `target[0] = pos[0] + target[0];`, not `+=`.
- An effect "this happens at frame N of motion M": `if (motionNo == M && motFramePassCheck(N))`; motionNo is one variable of the function when `setMotion` takes it from a `$s`, else the
  expression stands there twice. `bne` with `lwc1` in its slot instead of `bnel`: the frame was read into a local before the `if`.
- `ryuha0` that is an attack in a row (16 to 20): `plStatus |= PL_STATUS_RYUHA;` stands before `setAttackType()`, no `ckPlFlagBits`.
- `u32 attr = 0;` in front of the vector with an initialiser (`r1_hAttackJump` of 16). `zanzouKind` is written before `zanzouKindSub`, but in `Initialize` behind it.
- `airSpeed = PL_AIR_SPEED;` (0x3F999999 is not `1.2f`). `attackFlag` is `u32`: `&= ~FLAG` loads `lui 0xFFFF; ori`.
- `plWep[0] = dynamic_cast<cPlWep *>(...)`: through `get_pPlWep()[0]`, the next line reads `plWep[0]`.
- A matrix copied float by float: plain assignment of the arrays, `mat = worldMat[0];`, `data.mat = mat;`; four at once is `copyVec`.
- Weapons: one row of the places that strike is `setAttackTbl(this, no, partsNo, range, x, y, z)` of `cPlWep.h`, written out again in each `if` and `case`.
  `hitNum = 1` stands last in `Initialize`. In `attack()` both counters are set to 0 at the top of the function and again in their loops.

- An effect at the ground in front (`GetPosYStEdAttr`, 20 before him): `r1_lAttack` and `r1_hAttackJump` of cPl05, also in 16 to 20.
- A `Keyck` function that ends without a value in the game is `int` all the same: the caller loads the virtual table into `$v1`, and nothing goes from the body into the slot of the first branch.
- The type of the counter: down to 0 with `bgez` = `int i`, with `andi 0xFFFF` = `u16 i`. `x == 0` instead of `!x` for one bit (`xori` tells).
- `ld` of a member of 4 bytes with `andi`: two tests of single bits joined by `&&`.

## Data

In front of the functions: `ATK_PARAM atkParam[]`, then `s16 atkParamNo[CPL_ATK_TYPE_MAX][8]` (row = `CPL_ATK_TYPE`, column = step, value = index into the first); all zero is written `= {0}` and stays in `.data`.
`Initialize` sets both, `attackKind`, `attackFlag`, the parts (`jntNo`), the sounds of hits. Numbers of motions and effects: an `enum` in the file; shared motions: `PL_MOT` in `cPl.h`.

## cPl09 and cPl15

- Done, both with all weapons, cEPl files and data: every function matches; no module is open but for F8 (one relocation in `r1_spCombo__5cPl15`).
- cPl15 (a double jump attack, armor, a second row of light attacks): the table of shots by step in `r1_l2Attack` (frame, part; negative = end): the frame goes into a local before the test.
- A test of `seqFlag` that stands in several `case`s and has one register wrong: one `u32 seq;` at the top of the function, set in each `case` (`r1_sp` of 0905 and 1505).
- `if (motFramePassCheck(5.0f)) { }` with an empty body is in the game (jump and glide attacks of cPl15).
- cPl09 differs from the rules above: `plStatus |= PL_STATUS_RYUHA` stands before `setAttackType` in the ryuha functions; `int step = 1; rno2 = step; attackStep = step;` where `sb rno2` is in the delay slot.
- A cast to the weapon's class goes into a local first (`bunshin = dynamic_cast<...>(...); bunshin->bunshinNo = 0;`, CreateWeapon); `getPartsPtr(...)` into `parts` in front of each call (setShadowDisp).
## cPl04: where it stands (a player with two guns)

`src/modules/cPl04.cpp`: complete, with all weapons, cEPl04 and data. The members, motions, effects and `plWep[]` (two guns, gatling, long gun) have names in `cPl04.h` and the file.
- A test that is always true (`li v0,1; beqz v0`): a flag first, `int f = x->alpha + 8 >= 0; if (f)` (`r1_Attack_ryuha2`).
- `0.19999999f` is `20.0f * 0.01f`. `lwc1 $f20` of a member of a vector just set to 0: a local `f32 blend = 0.0f;` behind the initialiser. The places on the stack
  follow the order of the declarations: `VEC`s that lie in front of `ATK_CK_WORK` stand at the top of the function.

What helped here, for other players:
- A sum of 16 bits compared as `((a + 0x2000) & 0xFFFF)` (`slt`), not `(u16)(a + 0x2000)` (`sltu`).
- `lw 0x130($s2)` for a member of `motion`: `cMotion2 *mot = &motion;` in that block. `addiu a0,s0,0x340` early, or a range of `motionNo` tested one number after the other: the getters `motion.getSeqFlag()`, `getMotionNo()`.
- One 0.0f kept in `$f21` over several `case`s and set again in some of them: a local `f32 blend` that is set to 0 again before the call.
- `lbu; dsrl 7`: `if (padBitTrg & PL_PAD_BIT_ATTACK) return 1; return 0;`, not `!= 0`.
- `plStatus |= ..` stands in front of `setAttackType()` in the styles here. `setPlMotionSpeed()` is in `cPl.h`.
## cPl07 (done, with cPlWep0700 and cEPl07)

- In its styles `plStatus |= PL_STATUS_RYUHA;` (or `SP_COMBO`) stands before `setAttackType()`, and so do `rno2 = 1;` before `attackStep = 1;` (styles 2, 3). `timer <= 0 || timer2 <= 0` first, the loop again in the `else`.
- A key test `sltu v0,zero,v0` is `if (padBit & X) return 1; return 0;`, not `!= 0`.
- What solved the last ones of 01, 07, 08: `get_attackStep() == 5 || get_attackStep() == 6 || ...` (three compares and one body); `get_WepKind()`, `motion.getMotionNo(MOTION_HALF_0)` for the same reason;
  a counter that both arms of an `if` add to stands in both (`timer3++`: then the calls in front of it are joined); a member tested twice: the second time through an inline function.
- `r1_l2AttackBack` is only `pl_to_normal();`. The number 0x7FC (`dmComboTimer`) and 0x7FE (`tameSeTime`) count the effects of its bow here.

## cPl02 (done, with cPlWep0200 and cEPl02)

- What solved the last ones, for the other players: `x % 4 == 0` for a signed timer, `x % 2 == 0` for a `u8` one beside another test (`& 3` joins the two into one `ld`); `a = b = 1;`; a random number for `playVoice` in a local first;
  `get_WepKind() == 3 || get_WepKind() == 4` (the getter keeps two compares; the member gives one range test); two `case`s with the same body written out twice (`beq` for each number).
- `Initialize`: a constant used last is stored first. The order of the last use of each number in the original gives the order of the groups of `attackKind` (here 17, JUMP_L, JUMP_H, styles, SP).
- `atkParam`: 0.08 and 0.04 one bit above = `0.8f * 0.1f`, `0.4f * 0.1f`; 0.9 = `9.0f * 0.1f`.
- A weapon that also strikes with a part of the player: `attackPlPartsNo` (f32!) and `r0_ATK1` of cPlWep0200; cPl04's weapons have near-copies of `r0_ATK0` (99%).
- `r1_l2AttackBack` of 01 and 15, `r1_hAttackJump` with water at frame 5: copy from here.
- A number of a motion over 127 (`200 + attackStep * 2`): through a local `u32` (`addiu 0xC8`), else ours has `-0x38`. `(x & 1) == 0`, not `!(x & 1)`, for the timers of effects.
  Two `case`s with `seq`: one `u32 seq;` at the top of the function when both lie at one place of the stack.
## cPl06 (done, with cPlWep0600, 0601, 0602, 0607 and cEPl06)
## cPl10 (done, with its weapons, cEPl10 and the data)

- `ryuha2`: `motion.getFrame()` into a local, `get_motStopTimer()`, `get_nowAttackType()`: plain getters that turn the size of the table of `gcse` (its numbers were calculated first). `ryuha3`: a `u32 motNo` of its own in each `case`, not one at the top.
## cPl06 (begun: 14 of 22 functions, the data, cPlWep0601, 0602, 0607 and cEPl06 complete)

- `plWep[]`: 0 and 2 come from its equipment, 1 is always `EM_ID_WEP_3`. cPlWep0607 (only in cPl06) takes its player from `PlCtrl.get_pPl()`.
- One register for `attackStep = 1` (int) and `rno2 = 1` or another `u8`: the `int` is set first, else there are two. Stores of a block keep the order `plPadInputClear(); attackStep = 1; rno2 = 1;`.
- A mask that is `lui $a2, 0x4000` is 0x40000000. `seq` of two `case`s in one `$s` register: one variable at the top of the function; the one given to `checkPadChangeAction(&seq)` is another.

## cPl12 (done, with cPlWep1200, cEPl12 and all data)

- 20 of 27 functions matched from the drafts of cPl10 and cPl16. `r1_lAttack` lets the next attack through only when the last one has hit (`timer`), except for the computer.
- Styles 0, 2, 3 and the super combo: `int step = 1; rno2 = step; attackStep = step;`; style 1 without it. `return A;` twice for one number = `if (x || y) return A;` (`bnez` instead of `bnel`).
- A search through a table that ends with `else break;` (not `if (..) break;` first) keeps its test at the top: `b` to the test behind the counter.
- **The copy of a matrix (`data.mat = mat`) with its counter and two pointers in the wrong three registers** (also open in `r1_Attack_ryuha2` of 10): see
  `process/idioms.md`, "two loops that copy a matrix"; here `get_motStopTimer()` instead of the member in the whole function solved it.

## Next: cPl10 (read, nothing written yet)

Order: cPl10, then cPlWep1000, cPlWep1005, cEPl10; `newunit.py` has not been run for them. After it cPl13. The order of the functions is that of `include/cPl10.h`.
Members of cPl that are now called by what they are: `timer3` (0x7FC, was `dmComboTimer`), `timer4` (0x7FE, was `tameSeTime`): counters for any step.

- Copies: `r0_init`, `Release`, `r1_lAttackBack` (cPl16), `r1_lAttackJump` (cPl05), `r1_hAttackJump` (cPl00, effect 0x405). `r1_lAttack`: cPl00, but when `attackStep >= 8` at frame 23
  effect 0x405 on `FLOOR_WATER`, else 0x404; this stands in front of `u32 seq`, `checkPadChangeAction`, and `set_wepAtkAdj` is last.
- `CreateWeapon`: the two weapons as in cPl00, also `wepNo = 0` / `1`; then, if one of the two `ryuhaNo` is 4, five more of `EmCtrl.CreateEm(0x2FA)` into `plWep[2..6]`: `zanzouOn = 0; wepNo = 0; hide = i;`.
- `Initialize`: `scale` 1.06 for all three, `defaultWepNum = 2`; the loops over the flags are `u16`, the ones over kinds and sounds count up with `sltiu` (`u32`).
- The styles 0 to 5 and `ryuha1..3` read `seqFlag` and call `checkPadChangeAction(&seq)` once, behind the `switch`.
- `ryuha1` sucks life (`hpAdd(50)`, `set_SpStatData_1(4, 0.0f)` in front, `sui_end_flag` = it still goes on); `drain_eff_set`: `timer2 %= 4`, at 0 effect 0x408 on `plWep[1]`.
- `ryuha2` throws from both weapons: `TOBI_ATTACK_DATA`, `Tobi_Standby(0x3D7, this, 0)`, `Tobi_Control`, `Tobi_Shot2(tobiNo, data, NULL, 0 or 1, NULL)`; frames 33 to 37 and 27 to 31.
- `ryuha3`: `timer3` = which of the four motions (160 + it), `timer2` = how often the button was hit; `hyaku_eff_set` goes through a table on the stack {motion, frame, effect, s16 part (-1 = `worldMat`)} up to a negative motion.
- `seqFreeChk`: bits 0x2000000 / 0x4000000 are the feet, 0x40000000 the effect of the weapons; `AttrWepEffSet/Del(bit)`: effect 0x488 for `wepKind` 2, 0x490 for 4, bit 4 = in an event (kind 5, group 1).

## cPl14 (done, with cPlWep1400, 1401, 1402 and cEPl14)

- The order that worked: all drafts at once with `funcasm.py FUNC --draft`, copies from cPl00 and cPl16, one `try.py --all`; nearly all of it matched in the second round.
- A second `if (motionNo == N)` right behind the first, with every constant loaded again: `motion.getMotionNo(MOTION_HALF_0)` in both (the member gives one `$s` for the number and shares the constants).
- `r1_hAttackJump`, a 1 shared by `rno2` and `attackStep`, `attackStep` stored last: `plPadInputClear(); attackStep = 1; rno2 = 1;` in front of `speedY = ...` (a store that is the last use of its register moves up).
- `lw a1,0x43C` in the slot of the first test of `check_EmPl()`: `seq = ...seqFlag;` stands in front of the `if`.
- The table `atkParam` is that of cPl06 without its last row; the last number of the row before it differs.
## cPl03 (cPl03, cPlWep0300, 0301, 0307, 0310 to 0312, cEPl03)

Forms that other players can use:
- Drafts of a whole player from cPl00 and cPl16 matched 21 of 32 at once. `plStatus |= ...` before `setAttackType()`: styles 0 and 5; behind it: 1 to 4.
- Loops over weapons: `plWep[i + 5]`, not `plWep[5 + i]` or `get_pPlWep()[..]`. A row of eight `attackFlag[..][0..7]` or `attackKind` without a loop in the game stands written out.
- `if (check_EmPl()) { a; } else { ... }` instead of `if (!check_EmPl())` when the block of the computer is shared with one of the other arm.
- `if (n) { if (n == 1) x = A; }` and `n != 0 && n == 1` are different code (cPlWep0310::plWepCk). `getPartsPtr(no)`: the counter starts at `no - 1` in the game's code.
- A weapon of cloth with a motion of its own (`seqCallfreeChk(seq, PL_SEQ_EFF)`, `hide` = it has begun, `WEP_FLAG_CLOTH_RESET`): cPlWep0310, 0311; one that strikes with a chain of parts: `attack` of 0312.
- In its styles `plStatus |= PL_STATUS_RYUHA;` (also `SP_COMBO`) stands before `setAttackType()`. Case 0 with `sb rno2` in the slot of a call: `case 0: { int step = 1; plPadInputClear(); rno2 = step; attackStep = step; ...}`.
- Its armour: five cPlWep1005 in `plWep[2..6]`, `armorNum` (0xC56), `PLFLG_ARMOR`. An index `u16 no = GameRnd() % 3 * 2;` gives `sll 1; addiu 1; sll 2`, with `u32` ours folds it.
- `rno1++` in `case 2` for a `sb` of the 3 that the `switch` has just loaded. The speed of a motion in `sub_move`: `setMotionSpeed(this, x)` of `cEmBase.h`.

## cPl13 (done, with cPlWep1300 and cEPl13)

- Styles 0 to 3 begin the four modes (wind, forest, fire, mountain), style 9 ends them. `u32 num` given by reference gets its place on the stack last.
- `case 0:` behind a `beqz` switch: `rno2++`, not `rno2 = 1`, when the game uses the 1 of the compare again.
- A test of a mode kept in a local, `u32 mode = flags & MASK; if (mode) switch (mode)`, keeps the branches near.
- `f32 *pos = start;` for a vector whose address stays in an `$s` register; the constant of a product in `$f12` and the random number in `$f0`:
  one variable `rate` for both arguments, `rate = ..; rate += 10.0f; rate *= 10.0f;`. A number twice in `$f` registers over a loop: one of the two is a local.
- `swc1` of a 0.0 register to three members: `v[0] = v[1] = v[2] = 0.0f;`, not an initialiser. `u32 endMotNo = motNo[no];` in front of `setMotion`.
- The rows of `setAttackTbl` in `Initialize` are counted, `setAttackTbl(this, no++, ..)`: proved for 0100, 0301, 0700, 1300; the other weapons with several rows match with it and with plain numbers.

## cPl11 (done, with cPlWep1100, 1107, cEPl11 and the data)

- `r1_Attack_ryuha0` and `r1_l2Attack` differ in the test of the timer: `if (--timer > 0 && timer2 != 0) timer2 = 0; else rno2++;` against one written out with two `rno2++`.
- Its styles 1, 2, 4, 5 and the super combo begin with `int step = 1; rno2 = step; attackStep = step; plPadInputClear(); set_wepAtkAdj(..)`. Two ways to the same `rno2++`: `if (--timer > 0) { if (timer2 == 0) rno2++; else timer2 = 0; } else rno2++;`.
- `VEC v = {0.0f, 15.0f, x, 1.0f}` with a variable in it goes through a copy (`lq`, `sq`); without the copy in the game: four assignments. `f32 frame` between `get_PlId()` and its test stands in the slot of the branch: `int id = get_PlId(); f32 frame = ..; if (id == ..)`.
- `PLFLG_ARMOR` and `armorNum` of cPl: the next blows do nothing; cPl10 and cPl11 set them in style 4. The style cannot be used again while some are left (`plRyuhaOkCk`).

## cPl08: the last two marks

- `r1_l2Attack` (unused `motNo`): without it the table of `gcse` is 91 and needs 2 to 17 register numbers more in front of the first copy with at most 1 instruction more, or 19 to 34 with 2 to 5 more.
  `getMotionPtr()` and `getSequencePtr()` give 4 with 2. About 25 forms tried. Its twin `r1_Attack_ryuha2` matches with these two alone.
- `r1_Attack_ryuha5` (unused `cnt`): `frameCnt` stays in its register only when something stands behind `if (throwSeCnt == 3) { }`; excluded: `switch`, `else { }`, `++` in the test, an inline for the sound, `tobiNo` moved behind it.

## Read in full by a second reader: cPl07 to cPl13 with their headers, cEPl07 to cEPl20

- The heavy attack in the air is `PL_MOT_H_ATTACK_JUMP`, `.._LOOP`, `.._LAND` in all players (cPl03 has other numbers of its own).
- Style 0 is often the second attack once more; the bit that the second attack sets is then taken away in the next frame, because `plCk` asks only for `PL_RNO1_L2_ATTACK` (cPl07, cPl09): slips, noted there.
- `eff_del` with `EFF_KIND_0` for an effect set with `EFF_KIND_PL_ATTACK` finds nothing (cPl07, cPl11); the other way round in cPl08 (`EFF_WEP2`, `4`, `5` in style 1). All `eff_del` of cPl00 to cPl13 and their weapons were compared with where the effect is set; the cEPl files have none.
- "Style 5" is `RYUHA5`, counted from 0. In `cPlWep0905`, `cPlWep1505` and `cPl15.h` "the fourth", "the fifth" mean 4 and 5 too.
- Without a name: what the second weapon of cPl08 is (`wep1On`), `plWep[2]` of cPl07 (seen in one scene only) and of cPl12, the effects and motions marked GUESS or with a number in their names.

## Read in full by a second reader: cPl14 to cPl20, all the weapons and their headers

- cPl15 is cPl09 with other effects, 1505 is a part of 0905, 1507 is 0907, 1400 is 0600, 1500 has 0900 in it: a change in one belongs in the other too.
- `keep_AttackTbl(n)` with less room than places used: 0312, 0400, 0600, 1400. The slips are noted there.
- `cPlWep0310` to `0312` hang on the body (`PL_PARTS_BODY`), 0310 has a cloth, and in 0312 four parts one behind the other strike: that speaks for a cloak, not for the long weapon of `cPl03::WEP_NAGINATA` (a GUESS). A look at the model would prove it.
- `cPlWep0607` is created nowhere. Without a name: motion 9 (0311), part 10 of cPl16, the kinds of `hitSe`.

## One name for one thing in all players (`cPl.h`)

- Motions `PL_MOT_L_ATTACK_2..8`, `PL_MOT_L_ATTACK_JUMP`, `PL_MOT_SP_COMBO`; effects `EFF_COM_LAND`, `_LAND_WATER`, `EFF_COM_SP_COMBO` (0x1F7), `EFF_COM_SP_COMBO_LOOP` (0x190); sounds `PL_SE_...` of the attacks in the air; `PL_CK_RYUHA0..4`.
- Locals: `motionNo` for a motion that is chosen, `nowMotionNo` for the one that runs when both are there, `ofs` for a place seen from the player, `target` for where it lies; `flag` and `on` in `AttrWepEffSet`.
- A slip in a comment: "a slip: ...". Numbers in brackets in a comment on an attack are values of `rno2` (said at `class cPl`); frames are called frames.
- To do when cPl12, cPl13 and cEPl01 are free: the same names there; `CK_PLFLG_...` of cPl01 is `CK_...` in all others.
