# cGame, main, main_sub: what is left (cRoom and cScenario are complete)

- cGame: only `get_ryuhaNo` (parked). `GAME_SAVE_DATA` (0x2574 bytes) stands in `Game` twice: `save` as on the memory card, `data` as it is now.
- main: only `Main_Get_Vsync__Fi` and `func_001F8E18` are left (they end with `sync; ei`), in main_sub `SetSpadStack` / `ResetSpadStack` (they set `$sp`): small assembly helpers. Behind them the data of main (it defines `c_ps2`, `Memory` and most of the globals of main.h, global.h).
- Sony's structs of the picture (`sceGsDBuffDc`, `sceGsDispEnv`, the drawing environment) are in libgraph.h, the registers in eeregs.h; `*(u64 *)&x.frame1 = SCE_GS_SET_FRAME(...)` beside bit fields is right.
- `Scenario` is a `cScenario` with `operator->` to the room (GUESS). A screen's header (`cTitle.h` ...) has only the virtual functions and the size: members with `headers.py --merge`.
