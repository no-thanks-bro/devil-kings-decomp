# cEffPar

- 19 of 21 match. Parked: `fire_init` (456 bytes, 95%), `ame_draw` (2,000). Then the data (`.rodata` is only the includes and one jump table).
- The three draws share their head: `PAR_POINT_HEAD` / `PAR_PACKET_HEAD`, and `f32 (*worldScreen)[4] = CamWork.worldScreen;` as a local behind `copyVec()` (it decides the registers of the whole head). Loops: `int i;` at the top, `j` and `k` in their `for`, `vif` in front of `p`.
- The places in the scratchpad: one pointer `VEC *vec = (VEC *)SCRATCHPAD;` with `vec[1]`, `vec[3]`; pointers of their own give `lui`/`ori` at each call. Only what the game reads through a register for `sq`/`lq` has its own pointer.
- `fire_main_move`, `ame_main_move`: `CamWork.get_pos()`, `get_ang()`, `posOld`, `get_target()`, `targetOld` copied in this order, `camPos[3] = 1.0f` behind them, `f32 *eye = camPos;` as the argument.
- A value with two signs (`startPos` of the rain): `if` and `else` with a store each, not `?:`.
- Next in the queue: cEffEfm, not begun; `xxxDel()`, `xxxDisp()`, `move()`, `init_spd()` from `src/cEffLine.cpp`.
- `fire_init`: layerNum must stay the last store. Details in its parked file.
- `lreg.py` prints only saved registers. For scratch registers read the block in `.sched` and `.lreg` (`cc1plus -da`); `gcse.py` shows no difference for these functions.
- `ame_draw` stands at 92.2%: besides `worldScreen` it has `cEFF_SYSTEM *sys = &effect_sys;` as a local. It needs two instructions more in front of `gcse`; numbers in its parked file.
