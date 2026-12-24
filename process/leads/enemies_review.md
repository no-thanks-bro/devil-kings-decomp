# Review of the enemies, damage, rooms, shots: verdicts on the GUESS marks

Read so far: the uses of the names in `Damage.h`, `cEmBase.h`, `cEnemyHuman.h`, `cEnemy.h`, `cEmGroupInfo.h`, `cEmCtrl.h`.
**Nothing is applied in the source yet.** Rename with word boundaries over `src include process/parked`, members with `tools/members.py --rename`.

## Damage.h
- Rename: `ATK_FLAG_01/02/04` -> `PASS_ENEMY/PASS_PL/PASS_FRIEND` (attack_ck: no hit at all; `NO_ENEMY/NO_FRIEND` hit with power 0); `80` -> `NO_GUARD`;
  `8000` -> `NO_COMBO`; `20000` -> `SHIELD_BREAK` (cEm16::Guard_ck); `40000` -> `KILL`; `FEW_HP` -> `WEAK` (40 points, no reeling).
  `08`: set by special blows, shots, bombs; no reader found.
- `ATK_KIND_13` -> `PIYO` (poison of cEm17, ignored by a dizzy one); `ATK_KIND_23` -> `HIZA_TUKI_FAR` (the same with dmZmove 5, nothing sets it).
- `ATK_TYPE_ROOM` (19) = `cEmBase::EM_ATK_TYPE_B`: a strong blow of an enemy, also bombs and machines. The name is wrong.
- `gauge` becomes `basaraUpTime` of the one that is hit (also `PL_ATTACK_SKILL::gauge`); `hitNum` chooses the sound in `getlAttackHitCode` (also in cPlWep).
- Proven, only the mark goes: NO_MARK, NO_PIYO, KIND_PUSH, TYPE_TAMA, SE_SWORD, SE_SPEAR (EFF_SLASH / EFF_THRUST), flySpeedY2.
## cEmBase.h, cEmBase.cpp
- Proven: EM_ATK_TYPE_DASH, DMFLG_KNEEL, SIT, PIYO, AIR, turnStep, atkUpTime, atkPowerAdd, voiceOfs (table of zeros, never read), EFF_ATK_UP, EFF_DM_UKI.
- `DMFLG_KNEEL_2/SIT_2` -> `KNEEL_WAIT/SIT_WAIT` (em_r1_dm_hiza_tuki_end, siri_moti_end). `DMFLG_LOW`: also in back, noke, kusi, megumi, hikiyose: it reels but
  stands or kneels; em_oba_hit_ck reads it. AIR, DOWN, NO_STAND, BASARA_UP_* can be written as sums of the single bits.
- wallKind: 0 = walls for enemies (0x2000), else those for the player (0x1000). EFF_DM_BLOOD: one in eight light attacks, blood is not shown. EFF_DM_KAITEN: only deleted.
- Open, keep the mark: MOT_DM_BOUND_AO, the arms and legs after PARTS_BODY, EM_SCALE_BUSYOU.
## cEnemyHuman.h, cEnemy.h
- `EMBASEFLG_1000000` -> `BUKA_ATK` (set while bukaAtkOn; cEPl13 always); `2000000`: set by cEm24, no reader found.
- `targetTime` -> `guardWait` (read only before R1_GUARD); `dmComboAdd` -> `dmRepeat` (the reeling motion starts once more, EFF_DM_REPEAT).
- `EMFLG_1P/2P` -> the player himself / his weapons and horse; `EMPL_2` likewise the weapons of an EMPL (wepEmflg in cEmCtrl).
- `EMFLG_EVENT` -> `NO_HIT` (hidden ones, a horse without rider; read in Damage.cpp), `EM_INFO_EVENT` with it. `EMFLG_NO_DEVIL` -> things and horses, no target.
- Proven: HAJIKI, NO_PUSH, NO_PUSHED, NO_DEL, STAY, ATK_UP, guardTime, battleWait, NO_PIYO, OBJECT, EVENT_WAIT, EM_ID_NONE. Not settled: spStart, EMBASEFLG_YARARE.
## cEmGroupInfo.h, cEmCtrl.h
- `EM_INFO_MODEL` is `EM_INFO_NO_DEL` (both 0x80): delete it. `ROOT_TARGET` says the opposite: with it a member keeps to its way although it has a target.
- `feverCount` -> `feverWait`. `friendNaviNum`: friendly units still on the map at the end (cRoomResult: 100 exp each).
- Proven: NO_LAST_MSG, EVENT_WAIT, offFrame, UNIT_STOPPED (cancelled or beaten), GROUP_LEFT, GROUP_KEEP (never set), msgNo, attackWait, attackInterval, attackRate, dmEmTime, dmEmId, epTexNoFreeNum.
- Possible slips of the game: offFrame is stored from gameFrameCnt and compared with gameTimerCnt; start/stopUnitDieTimer use unit 0 whatever unitNo is.
## Still to do
- The marks in SET_YARARE, bukaAtkStart, epTexData, efmArray, naviDraw (bits 1, 2, 4, 8 from the rooms; read in CockpitParts_Map), cEm06 to cEm35, cEmWep013, cTobiBase, cYarare, RoomBase, r000, r001, r008, r00b, r00d.
- Plain numbers: `dm.atk.type` 0, 3 to 14 (cPl::CPL_ATK_TYPE), 24; `emType` cases; `atk.se` 24 to 26; kinds in cPlMain; `0x1800000` and `0x80000000` in em_oba_hit_ck.
- One enum in `AtariCtrl.h` for the masks of cAtariData, now repeated in some 20 files: 0x1000 / 0x2000 walls for player / enemies, 0x100000 / 0x200000 the same for the ground, 0x10000 camera, 0x2000000 shots.
  The bits of floorFlag (0x10 water) stand in four files too.
- Step 3 (30 functions read as a stranger) is not begun.
