`CreateEm` matches. Its `new` calls prove the sizes of every player, enemy and weapon class; `load` says which table has the numbers of the files.
`PlayerFixData`, `EmPlayerFixData` (0x2AD1A8) and `Em_motion_data_tbl` (0x2AA4E0, had no name in the game) are declared in `cEmCtrl.h`; `EmDataLoad` reads all three. `PL_WEP_DATA` has its file numbers from 0x04 on.
`cEm17()` sets `workType` to 0, `cEmWep000()` to 2, `cTobiBase()` to -1; the other enemies and weapons leave it at -1 (`cEnemy()`).
A repeated piece with an id or a flag as argument is a `static inline` function: a local variable instead gives other registers (EnemyInit, Em_initialize).
Stack places follow the declarations: EmSetDataLoad and getEmPlId need i, j and group at the top, and one pointer that walks units and groups of the file.
A row of `= 0` at the end of a function: the last one in the source comes out first (Em_array_init, Em_initialize).
The file is complete with its data. The hit data in `SET_YARARE` is an `ATK_CK_WORK`. `cEnemy.h` only names `cYarare`: its class must come behind `cObjMove`.
Part N30: cEmGroupInfo and RoomBase are read in full. Of cEmCtrl.cpp only the header and the size of a square (`STAGE_BLOCK_SIZE`) are done; the reading is still open. For it: the messages of a battle have names (`RoomBase::COMMON_MSG`, texts: `process/notes/roommsg.py ROOM 0 975`); the sounds 0xC9 and 0xCF there are `SE_FEVER` and `SE_BOSS_DIE` / `SE_KILL_COUNT` of the other two files (one bank, `seBankNo`: one shared list would be better). `cEm35.cpp` and `cPl.cpp` still have `/ 200.0f` for the square.
