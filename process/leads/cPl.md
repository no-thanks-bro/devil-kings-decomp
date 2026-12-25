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
Names that nobody can prove yet, with what is known: `cPl::field_0x1628`, `field_0x167e`, `camParam` (only written); `CPL_JNT_TBL` and `PL_SEQ_FOOT_...` (which side); `ATK_KIND_0` to `3`, `7` to `9`, `15`, `22`, `23` by the step they lead to in `cPl::Dm_ck()`.

## Second part of the names: found, nothing renamed yet

- **Ground:** the bits of `floorFlag` / `cAtmPoly::flag` are `FLOOR_...` and `ATARI_...` in `AtariCtrl.h`. Read from the entry `ATM` of the files `st0/r0xx.dat` on the disc (list of 0x60-byte polygons): 8 is 74% of room 1 (snow),
  4 is 97% of room 0xc (rain) and 72% of 4, 0x100 is only in the rooms for which `seqFootEffect()` has an effect. Names still local: `WALL_BATTLE_END` (0x400). Plain numbers left: `cCamera.cpp` (0x10000, 0x20000: what stops the camera), `cEmGroupInfo`, `cEmCtrl`,
  `cEm06`, `cEnemyHuman`, `cTobiBase`, `RoomBase`, r006, r007, r009 (0x1000, 0x2000, 0x100000, 0x200000).
- **Kinds of effects:** named. Plain numbers left in `cEvent.cpp` (99, 5, 6, 180) and `r001.cpp` (180).
- **`ATK_KIND_n`**, only `cEmBase.cpp` 1000 to 1110 read: 1 is what `MEGUMI` and a blow that makes dizzy become; 0 and 1 may turn into `HIZA_TUKI` / `SIRI_MOTI`; 2 and 7 share one group of voices, 0 and 9 another. To read next: the switches from 1271, 1358, 1436, 1569, 1659, `cEnemy.cpp` 150 to 250, `cPl::Dm_ck()`.
- Not begun: the GUESS marks and plain numbers of `cPl00` to `cPl20` and `cPlWep*`, the reading of 20 functions. Members still `field_0x...` in the headers of the players are all marked as unused or only written, but for `cPl.h` 432 to 462 (not looked at).
