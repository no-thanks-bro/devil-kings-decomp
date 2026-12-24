# cGame, main, main_sub, cRoom, cScenario: what is left

- cGame: only `get_ryuhaNo` (parked). `GAME_SAVE_DATA` (0x2574 bytes) stands in `Game` twice: `save` as on the memory card, `data` as it is now.
- main: `Main_Get_Vsync`, `func_001F8E18` end with `sync; ei`, `SetSpadStack` / `ResetSpadStack` in main_sub set `$sp`: they need small assembly helpers. The other functions of main are not begun.
- A screen's header (`cTitle.h` ...) has only the virtual functions and the size (from `new` in cGame.cpp): members with `headers.py --merge`. cRoom.h is complete, cRoom.cpp and cScenario.cpp are not begun.
