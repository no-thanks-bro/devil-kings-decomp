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
Names that nobody can prove yet, with what is known: `cPl::field_0x1628`, `field_0x167e`, `camParam` (only written); `CPL_JNT_TBL` and `PL_SEQ_FOOT_...` (which side); `EFF_KIND_99` (players' effects: a blow that hits the player removes all of them), `EFF_KIND_180` (r008); `ATK_KIND_0` to `3`, `7` to `9`, `15`, `22`, `23` by the step they lead to in `cPl::Dm_ck()`.
