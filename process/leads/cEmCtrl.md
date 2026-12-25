`CreateEm` matches. Its `new` calls prove the sizes of every player, enemy and weapon class; `load` says which table has the numbers of the files.
`PlayerFixData`, `EmPlayerFixData` (0x2AD1A8) and `Em_motion_data_tbl` (0x2AA4E0, had no name in the game) are declared in `cEmCtrl.h`; `EmDataLoad` reads all three. `PL_WEP_DATA` has its file numbers from 0x04 on.
`cEm17()` sets `workType` to 0, `cEmWep000()` to 2, `cTobiBase()` to -1; the other enemies and weapons leave it at -1 (`cEnemy()`).
A repeated piece with an id or a flag as argument is a `static inline` function: a local variable instead gives other registers (EnemyInit, Em_initialize).
Stack places follow the declarations: EmSetDataLoad and getEmPlId need i, j and group at the top, and one pointer that walks units and groups of the file.
A row of `= 0` at the end of a function: the last one in the source comes out first (Em_array_init, Em_initialize).
The file is complete with its data. The hit data in `SET_YARARE` is an `ATK_CK_WORK`. `cEnemy.h` only names `cYarare`: its class must come behind `cObjMove`.
Read in full (N30b), CreateEm() by differences. Slips of the game are marked in the source. Facts that hold elsewhere:
- EMFLG_10 (0x10): only cTobiCtrl asks for it; no code sets it and no group in the files of the 21 battles 0x1531 to 0x1545 has it.
- SET_YARARE::kind is EM_FLAG (Damage.cpp); the 4 in r010.cpp is EMFLG_FRIEND.
- The last parameter of cObj::setupModel_MdbT() is a number of joints (0 = as the model has), not a kind.
- cScroll::IsDrawPosition() returns 1 when the square is NOT drawn; its local `draw` says the opposite.
- cCamera.cpp has `0x100000` and `0x20000` for EMFLG_UMA and EMFLG_OBJECT.
- The sounds 0xC9 and 0xCF of seBankNo have names in three files (cEmCtrl, cEmGroupInfo, RoomBase); one shared list would be better.
- The textures 0xE73 and 0xE76 are not used: EM_ID_WEP040 and 043 take those of the weapons 037 and 042. Not proven to be a slip.
- EM_TYPE_5 has no name yet: a strong soldier with EM_ID_WEP016.
