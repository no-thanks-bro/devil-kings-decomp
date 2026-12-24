# cEffPar

- 18 of 21 match. Parked: `fire_init` (456 bytes, 95%), `fire_draw` (1,264), `ame_draw` (2,000). Then the data (`.rodata` is only the includes and one jump table).
- `fire_draw` and `ame_draw` share one open point, the head of the packet; `fire_draw_sprite` matches and is the model for their loops (`int i;` at the top, `j` and `k` in their `for`, `vif` in front of `p`).
- The places in the scratchpad: one pointer `VEC *vec = (VEC *)SCRATCHPAD;` with `vec[1]`, `vec[3]`; pointers of their own give `lui`/`ori` at each call. Only what the game reads through a register for `sq`/`lq` has its own pointer.
- `fire_main_move`, `ame_main_move`: `CamWork.get_pos()`, `get_ang()`, `posOld`, `get_target()`, `targetOld` copied in this order, `camPos[3] = 1.0f` behind them, `f32 *eye = camPos;` as the argument.
- A value with two signs (`startPos` of the rain): `if` and `else` with a store each, not `?:`.
- Next in the queue: cEffEfm, not begun; `xxxDel()`, `xxxDisp()`, `move()`, `init_spd()` from `src/cEffLine.cpp`.
- `fire_draw`: the head needs `buf + 2` as a value of its own that is copied into `vif`; proven with a volatile `vif`, the honest form is not found. `fire_init`: layerNum must stay the last store. Details in their parked files.
- `lreg.py` prints only saved registers. For scratch registers read the block in `.sched` and `.lreg` (`cc1plus -da`); `gcse.py` shows no difference for these functions.
