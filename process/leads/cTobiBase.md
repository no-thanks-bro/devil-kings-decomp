# cTobiBase, cTobiCtrl

Both files are complete, with their data and static objects. Nothing is open.
`cTobiBase.h` has the members and the enums STATE, MOVE (the order of the switch in `Move_Base`) and WALL. A scale is `cParts::scale[..]`: `cEnemy::scale` hides it. An effect hangs on `partsMat(getPartsPtr(PARTS_ROOT))`.
Unproven in the source: the small getters `getSeBankNo()`, `getPos()`, `getAng()` in front of `ShotInitSub`. They turn the order of its stack places (table of `gcse`, 757); getters with other names and in other classes would do the same.

## The constructor of `TOBI_ATTACK_DATA`: solved
The type has none of its own. The cause was in `ATK_CK_WORK::init()` (Damage.h): the `memset` stands in it directly, not in an inline function `clearHit()`.
Evidence, `data` at place 0 of the stack = through a register (cEm02, cEm18, cEm20, `arrow_atk_set`, cPl00, cPl07 `ryuha1`), elsewhere = through `$sp` (`bomb_atk_set__5cEm24`,
`em06_r1_move_fly_atk`, cPl07 `ryuha3`, `r1_l2Attack`): the one form explains both. No effect: an empty constructor, a base class, a derived `atk`, a class for `mat`, a destructor, an
initialiser list, `ATK_CK_WORK()` with the statements but still `clearHit()`. Not told apart: `ATK_CK_WORK() { init(); }` and the statements in the constructor itself.
