# cPl

Complete with its data. What the 21 players share is in `players.md`; here is what they get from this class. The steps have names for every value of `rno1` (`PL_RNO1_...`), taken from the jump table of `r0_move`.
Each step begins alike: `resetWepMove(); motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, blend, flag); resetWepMove(); resetAttackStep(); plPadInputClear();`; a step hit out of a blow asks `plStatusOld & PL_STATUS_ATTACK`.
A random voice: `u32 seNo;`, set in both arms of the `if`, one `plSeReq3D` behind it, written out in each `case` (`r1_lDamage`). An empty loop that starts at n - 1 is `getPartsPtr(n)`; one that starts at a member and tests first is `getPartsPtr(jntNo[..])`.

## For the players

- **What a player replaces:** the pure ones `r0_init()` and `CreateWeapon()`, then its blows (`r1_lAttack` ...) and styles (`r1_Attack_ryuha0..9`). The damage, jump, ride and dodge steps are finished here.
- **Into a step:** `rno1 = PL_RNO1_...; rno2 = 0;` (`rno3` for a place in the place). Back to standing: `pl_to_normal()`, out of a blow taken `dm_to_normal()`.
- **What a step calls:** `motFramePassCheck(f)`, `checkPadChangeAction(&seq)`, `getPlPadStat(&seq)`, `setWepZanzouEff(1)`, `setWepAtkSe(n)`, `plSeReq3D(bank, no, pos)`, `set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_...)`, `plCameraReq(no, kind)` (0 = where the camera file says, else at the player), `plRyuhaGaugeDown(idx)`.
- **Names in `cPl.h`:** motions `PL_MOT_...`, parts `PL_PARTS_...`, `jntNo[CPL_JNT_TBL_...]`, sequence bits `PL_SEQ_...`, pad `PL_PAD_BIT_...`.
- **Every frame:** `plDataProc` (counters, life, gauge, combo). `plMoveJoyCk` turns to the stick; the worn things are in `plEquipDataSet` and `plEquip_Proc`.
- **Data order:** three tables by character (`scale_tbl`, `kabe_r_tbl`, `atari_r_tbl`) stand behind the literals: file scope, not `static const` in the function.
- `TxtReader2.h` (behind `cEmCtrl.h`): a class of which only the strings are in the game; needed also by cEmCtrl, main, dbModel, dbEff and TxtReader_x1 to x3. Its bodies are invented to fit the strings.
Names that nobody can prove yet, with what is known: `cPl::field_0x1628`, `field_0x167e`, `camParam` (only written); the legs of `CPL_JNT_TBL` and `PL_SEQ_FOOT_...` (which side; the hands are proven by `seqAtkRBitChk()`: the right one has `plWep[0]`).

## Second part of the names: found, nothing renamed yet

- **Ground:** the bits of `floorFlag` / `cAtmPoly::flag` are `FLOOR_...` and `ATARI_...` in `AtariCtrl.h`. Read from the entry `ATM` of the files `st0/r0xx.dat` on the disc (list of 0x60-byte polygons): 8 is 74% of room 1 (snow),
  4 is 97% of room 0xc (rain) and 72% of 4, 0x100 is only in the rooms for which `seqFootEffect()` has an effect. Plain numbers left: `cCamera.cpp` (0x10000, 0x20000: what stops the camera), `cEmGroupInfo`, `cEmCtrl`,
  `cEm06`, `cEnemyHuman`, `cTobiBase`, `RoomBase`, r006, r007, r009 (0x1000, 0x2000, 0x100000, 0x200000).
- **Kinds of effects:** named. Plain numbers left in `cEvent.cpp` (99, 5, 6, 180) and `r001.cpp` (180).
- **`ATK_KIND_...`**: named by the step they lead to in `cEmBase::em_dm_ck` and `cPl::Dm_ck()`.
- Parts of the body: `PL_PARTS_...` in `cPl.h`, from `jntNo`, the same for all 21 players. Parts without a name yet: 4, 5, 9, 10, 14, 15, 18, 21 to 24, 29, 30. The right and left side stay a guess.
- Left: the players' effects marked GUESS (`EFF_SP_LOOP` ...) need a look at the picture; the character numbers in `cPl.cpp` and `cPlMain.cpp` (`get_PlId() == 13`) are plain, `cPl13` is the character 13; the motion 9 (between the guard and the way back from it); bit 0x100 of `coreFlg` (cPl05); the groups 0, 1 (with `EFF_KIND_EVENT`) and 2 of the effects; braces of initialisers are written `{0, 0}` and `{ 0, 0 }` in about equal numbers in the whole source.

## Read in full by a second reader

`cPl.h`, `cPl.cpp`, `cPlMain.cpp`, cPl00 to cPl06, cEPl00 to cEPl06. Not yet: 07 to 20 (07 to 13 are in work). What to look for there: a comment on each style (what it does), numbers of motions and steps in the headers (as in `cPl01.h`),
`setMotionSpeed(this, x)` (`cEnemy.h`) in place of the ternary with `FLAG_REVERSE`, locals named after a former use, `/* not used */`.
Tried, does not match: `isSpCombo()` in `Dm_ck()`; `rno2 = 1; ... attackStep = 1;` without the local `step` (`r1_umalAttack`).
Used in 00 to 06, for the others too: `PL_CK_RYUHA0..4` of `cPl.h` in place of a player's own `CK_RYUHA...` with the same values (cPl14); locals `motionNo`, `ofs`, `effAng`, `color`; `setDefaultWepAttack(u8 no)`: 0 = right hand, 1 = left hand;
motions in the header's class where a `get_..._motNo()` needs them (cPl01, cPl03, cPl04). The effect 0xC0 is a ball of fire that falls and strikes (`cEffEfm.cpp`): cPl05 in its super combo, cPl02 with `PL_EQUIPFLG_SHINGEN`.
