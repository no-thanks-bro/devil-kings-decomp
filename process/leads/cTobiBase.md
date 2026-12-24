# cTobiBase

Done: up to `Xavi_move_sub`, but for `Init`, `ShotInitSub` (not begun), `Iwa_move`, `Pl07_lightning_move`, `Taiho_move` (`process/parked/cTobiBase/`). Open from `Denjin_move` on (not begun).
cTobiCtrl: all but `tbMove`, `Tobi_CheckWork`, `Tobi_Standby`, `Tobi_SetEmArray`, `Tobi_ChangeData` (`process/parked/cTobiCtrl/`) and the three functions of its static object.
`v[0] = v[2] = 0.0f;` is how this file sets its vectors (`swc1` of one zero); an aggregate initialiser is `por; sq`, one with a value that is not constant makes a copy.
Each `..._move()` begins with `VEC old; copyVec(old, pos);`, also where nothing reads it. The sounds go through `EmCtrl.dmSeBankNo`. What a shot becomes when it hits: `set_plAtkWork(&atk, range, atk.type, kind, atk.hitNum)`.
The constructor of `TOBI_ATTACK_DATA` is still open: `Shot_Init` only copies `data.atk` and hands on `&data.mat`, `Tobi_Shot` passes the reference on; neither shows how it is made.
`cTobiBase.h` has the members and the enums STATE, MOVE (the order of the switch in `Move_Base`) and WALL. A scale is `cParts::scale[..]`: `cEnemy::scale` hides it. An effect hangs on `partsMat(getPartsPtr(PARTS_ROOT))`; `child` gives another order.
The numbers of the shots (`EM_ID_TAMA_TOP + n`) have no names yet for the most part: they come from the players and enemies that call `Tobi_Standby`.
