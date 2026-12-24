# cTobiBase

Done: up to `Xavi_move_sub`, but for `Init`, `ShotInitSub` (not begun), `Iwa_move`, `Pl07_lightning_move`, `Taiho_move` (`process/parked/cTobiBase/`). Open from `Denjin_move` on (not begun).
cTobiCtrl: all but `tbMove`, `Tobi_Standby`, `Tobi_SetEmArray`, `Tobi_ChangeData` (`process/parked/cTobiCtrl/`) and the three functions of its static object.
`v[0] = v[2] = 0.0f;` is how this file sets its vectors (`swc1` of one zero); an aggregate initialiser is `por; sq`, one with a value that is not constant makes a copy.
Each `..._move()` begins with `VEC old; copyVec(old, pos);`, also where nothing reads it. The sounds go through `EmCtrl.dmSeBankNo`. What a shot becomes when it hits: `set_plAtkWork(&atk, range, atk.type, kind, atk.hitNum)`.
`cTobiBase.h` has the members and the enums STATE, MOVE (the order of the switch in `Move_Base`) and WALL. A scale is `cParts::scale[..]`: `cEnemy::scale` hides it. An effect hangs on `partsMat(getPartsPtr(PARTS_ROOT))`; `child` gives another order.

## The constructor of `TOBI_ATTACK_DATA`: solved
The type has none of its own. The cause was in `ATK_CK_WORK::init()` (Damage.h): the `memset` stands in it directly, not in an inline function `clearHit()`.
Evidence, `data` at place 0 of the stack = through a register (cEm02, cEm18, cEm20, `arrow_atk_set`, cPl00, cPl07 `ryuha1`), elsewhere = through `$sp` (`bomb_atk_set__5cEm24`,
`em06_r1_move_fly_atk`, cPl07 `ryuha3`, `r1_l2Attack`): the one form explains both. No effect: an empty constructor, a base class, a derived `atk`, a class for `mat`, a destructor, an
initialiser list, `ATK_CK_WORK()` with the statements but still `clearHit()`. Not told apart: `ATK_CK_WORK() { init(); }` and the statements in the constructor itself.

## Order to go on
1. `Init`, `ShotInitSub`, then from `Denjin_move` on; 2. the static object and the data; 3. the parked ones (their drafts still use the old names `EM_ID_TAMA_TOP + n`).
All of these were read, none was written or compiled yet. What was seen (assumptions until they match):
- `Init`: `emflg |= em ? em->emflg : EMFLG_ENEMY` as if/else; `capVu0UnitVector(move)`, maxDist 600, gravity 0.02, `switch (getId())`; `attachParent(em, no)` is the group `0x268, 0x26C, 0x214 |= 1`;
  0.8 of XAVI is `80.0f * 0.01f`; the default sets moveKind to 25 (a MOVE without a name). 0x3C2 and 0x3D6 are MOVE_PL14_HAWK_2 with `field_0x66b` = 1, 0x3BF the same with 0.
- `field_0x66b`: for the hawk which effect (0: 0x3CF, 0x3C1; 1: 0x376, 0x377); for the snowball: it hit somebody in this frame.
- `ShotInitSub`: `VEC dir = {0, 0, 0, 1}` and an `MTX` at the top; most cases are `detach_SetPos(); ang[..] = Adjust_theta(..); emi_set(..)`. Its tables in `.rodata` 0x364608 to 0x36489F are local
  arrays in the cases, the last ones `VEC lv[2]` / `[3]` / `[8]` with (x, angle, z), chosen by `VEC *tbl[8]` with `atk.no - 1`, then by `shotKind`. 32 bytes of the stack at 0x90 are not used in case 0x3D8.
- `Bomb_atk(pos, power, range, effect)`: the last one is the number of an effect (0x108, 0x109). `NinBomb_move` passes 0x108 as two ATK_FLAGs: it is `EFF_BAKUHATU_GROUND`.
- `Arrowrain_move`: table `f32[11][2]` at 0x364A48 (x, y in degrees), number `(shotKind - 1) % 10`. `Pl08_snowball_move_sub` is `Xavi_move_sub` with `10.0f * 0.01f` in place of 5.
- `Pl01_l2atk_move` uses `ryuhaIdx` as a counter of 8 frames, `Pl14_hawk_move` as one of 100. `Senbon_move`: -1.8000001 = `-1.5f * 1.2f`.
