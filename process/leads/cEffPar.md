# cEffPar

- Complete: 21 of 21 match, the data comes from the source.
- The three draws share their head: `PAR_POINT_HEAD` / `PAR_PACKET_HEAD`, and `f32 (*worldScreen)[4] = CamWork.worldScreen;` as a local behind `copyVec()` (it decides the registers of the whole head). Loops: `int i;` at the top, `j` and `k` in their `for`, `vif` in front of `p`.
- The places in the scratchpad: one pointer `VEC *vec = (VEC *)SCRATCHPAD;` with `vec[1]`, `vec[3]`; pointers of their own give `lui`/`ori` at each call. Only what the game reads through a register for `sq`/`lq` has its own pointer.
- `fire_main_move`, `ame_main_move`: `CamWork.get_pos()`, `get_ang()`, `posOld`, `get_target()`, `targetOld` copied in this order, `camPos[3] = 1.0f` behind them, `f32 *eye = camPos;` as the argument.
- A value with two signs (`startPos` of the rain): `if` and `else` with a store each, not `?:`.
- `lreg.py` prints only saved registers. For scratch registers read the block in `.sched` and `.lreg` (`cc1plus -da`); `gcse.py` shows no difference for these functions.
- `fire_init` solved: `layerNum = 2` stands again in the `if` for STAGE_ANEGAWA; its second store is deleted late, see `process/idioms.md`.
- `ame_draw`: `VEC ofs = { .. };` (initializer), `effect_sys` through the inline getter `effSys()` at its place in the loop over k, `j` at the top and `i` in its `for`.
- The bit `EFF_NO_DRAW`: `*p = noDraw ? *p | EFF_NO_DRAW : *p;` in `fire_draw` and `ame_draw`; `fire_draw_sprite` needs `setNoDraw()` with both values made first (`movn`), 13 other forms give a branch.
