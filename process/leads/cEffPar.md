# cEffPar

- 18 of 21 match. Parked: `fire_init` (456 bytes, 95%), `fire_draw` (1,264), `ame_draw` (2,000). Then the data (`.rodata` is only the includes and one jump table).
- `fire_draw` and `ame_draw` share one open point, the head of the packet; `fire_draw_sprite` matches and is the model for their loops (`int i;` at the top, `j` and `k` in their `for`, `vif` in front of `p`).
- The places in the scratchpad: one pointer `VEC *vec = (VEC *)SCRATCHPAD;` with `vec[1]`, `vec[3]`; pointers of their own give `lui`/`ori` at each call. Only what the game reads through a register for `sq`/`lq` has its own pointer.
- `fire_main_move`, `ame_main_move`: `CamWork.get_pos()`, `get_ang()`, `posOld`, `get_target()`, `targetOld` copied in this order, `camPos[3] = 1.0f` behind them, `f32 *eye = camPos;` as the argument.
- A value with two signs (`startPos` of the rain): `if` and `else` with a store each, not `?:`.
- Next in the queue: cEffEfm, not begun; `xxxDel()`, `xxxDisp()`, `move()`, `init_spd()` from `src/cEffLine.cpp`.
- `fire_draw`, `ame_draw`: why the constants of the head are one register off is worked out, with numbers, in the comment of their parked files; the same rule (refs / length) decides in the parked
  functions of cEffSrp, where also "one instruction more" is missing in the life of a register.

