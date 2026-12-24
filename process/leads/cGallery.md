# The gallery (cGallery) and the options (cOption)

- Both complete, with their data. They have no `SSWk` and no `ss_w_...()`: `cGallery` keeps its pictures in `poly[64]`; `cOption` is built like `cCockpit_Pause` (`src/CockpitParts_Pause.cpp`), down to the names of its tables.
- GUESS: the names `PROFILE_POLY_...`, `LIST_POLY_BAR_BACK`, `ILLUST_POLY_NUM_BACK` come from how the pictures are switched on and off, not from the pictures themselves; `cMsgManager::getMsgDat()` is an inline function that only the code of `release()` suggests.
- FAKE: two `goto` in cOption, `execute()` (the jump back) and `move_Confirm()` (the two ways to cancel). Tried in place of them: `while (1)`, `for (;;)`, `do while`, a flag, the block written twice or three times.
