# cTobiBase

Done: the start of the file up to `Tobi_EndCk`, but for `Init`, `ShotInitSub` (not begun) and the three attack checks with a zero in `$f20` (`process/parked/cTobiBase/`).
`cTobiBase.h` has the members and the enums STATE, MOVE (the order of the switch in `Move_Base`) and WALL. A scale is `cParts::scale[..]`: `cEnemy::scale` hides it. An effect hangs on `partsMat(getPartsPtr(PARTS_ROOT))`; `child` gives another order.
The numbers of the shots (`EM_ID_TAMA_TOP + n`) have no names yet for the most part: they come from the players and enemies that call `Tobi_Standby`.
