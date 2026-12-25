# Enemies, damage, rooms: what is still open

The verdicts of the review are in the source (names of `Damage.h`, `cEmBase.h`, `cEnemyHuman.h`, `cEnemy.h`, `cEmGroupInfo.h`, `cEmCtrl.h`, the marks of the enemies and rooms).
- Marks that stay, nothing in the game proves them: MOT_DM_BOUND_AO, MOT_DM_FLY, which part is which (PARTS_BODY..., UMA_PARTS_ROOT...), EM_SCALE_BUSYOU, EFF_DM_BLOOD, EmPlWepSlctTbl, EFF_PAR_SPARK, sp_act, POWER_TYPE.
- EMFLG 0x10000 has two uses: EMFLG_ON_MAT and, in cEmGroupInfo, EMFLG_EVENT_ROOT. It is also set for every soldier with a name (cEmGroupInfo::move_act_wait) and for cEm26: what for is not settled, ON_MAT may be the wrong name.
- Possible slips of the game: offFrame is stored from gameFrameCnt and compared with gameTimerCnt; start/stopUnitDieTimer use unit 0 whatever unitNo is; cTobiCtrl tests `getId() & 0x3D1`.
- Plain numbers left: `0x10000` in cCamera (ATARI_CAMERA), `emType == 26` in cEvent (EM_TYPE_KIBA), `type` 8 to 15 of the generals in cEm08, `getId() == 4` in cEnemy, `scrNo == 4`.
- Reading 30 functions as a stranger is not begun.
