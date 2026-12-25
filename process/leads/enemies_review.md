# Enemies, damage, rooms: what is still open

The verdicts of the review are in the source (names of `Damage.h`, `cEmBase.h`, `cEnemyHuman.h`, `cEnemy.h`, `cEmGroupInfo.h`, `cEmCtrl.h`, the marks of the enemies and rooms).
- Marks that stay, nothing in the game proves them: MOT_DM_BOUND_AO, MOT_DM_FLY, which part is which (PARTS_BODY..., UMA_PARTS_ROOT...), EM_SCALE_BUSYOU, EFF_DM_BLOOD, EmPlWepSlctTbl, EFF_PAR_SPARK, sp_act, POWER_TYPE.
- EMFLG 0x10000 is settled: EMFLG_ALWAYS_MOVE (cEmCtrl::em_clip_ck moves it unseen); 0x8000 is EMFLG_MOVED (EmMoveCore ran in this frame).
- Possible slips of the game: offFrame is stored from gameFrameCnt and compared with gameTimerCnt; start/stopUnitDieTimer use unit 0 whatever unitNo is; cTobiCtrl tests `getId() & 0x3D1`.; 0x3D1 is EM_ID_TAMA_PL08_SNOWBALL, so perhaps `==` was meant; cEmGroupInfo looks at 27 blocks, clipBlock holds 25.
- Plain numbers left: `0x10000` in cCamera (ATARI_CAMERA), `emType == 26` in cEvent (EM_TYPE_KIBA), armies in cEffSys and cRoom, players 16 to 21 in cPlWep1600 and cPlSeq (LORD_...), `scrNo == 4`, sound and message numbers, the block size 200.0f.
- Read as a stranger: cEmBase, cEmCtrl, cEm06, cEm20, cEm24, cEm35, cEmWep010, cEmGroupInfo, cEnemyHuman, cTobiBase, r005, r007, r009, r00c, a few functions each; not read so: cEm02, cEm17, cEm26, Damage, cYarare, the other rooms.
