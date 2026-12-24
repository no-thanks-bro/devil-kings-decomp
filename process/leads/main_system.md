# cGame, main, main_sub: what is left (cRoom and cScenario are complete)

- cGame: only `get_ryuhaNo` (parked). `GAME_SAVE_DATA` (0x2574 bytes) stands in `Game` twice: `save` as on the memory card, `data` as it is now.
- main: `Main_Get_Vsync`, `func_001F8E18` end with `sync; ei`, `SetSpadStack` / `ResetSpadStack` in main_sub set `$sp`: they need small assembly helpers. Open: `main`, `func_001F8E38` (the start), `Main_draw_ot`, the three `MainGs...` / `MainSetRect`, `Vram_info_init`, `InitContainer`.
- For those: `VinfoSub` / `Vinfo` (libgs.h) need a struct (an entry of `Vinfo` has 0xE0 bytes; `VinfoSub` + 0xC, 0x30, 0x54, 0x78, 0xA4, 0x1BC are addresses in the GS memory); `capGsDBuffDc` is Sony's sceGsDBuffDc with `disp` of 0x38 bytes; its three packets begin at 0x70, 0x1E0, 0x350.
- `Scenario` is a `cScenario` with `operator->` to the room (GUESS). A screen's header (`cTitle.h` ...) has only the virtual functions and the size: members with `headers.py --merge`.
