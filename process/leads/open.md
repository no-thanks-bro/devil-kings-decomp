# What is open, and why

Everything else the readers left is in the source, in `docs/game.md` and `docs/layout.md`, or was struck out as done. Functions and forced places have their own files here.

To do: `CK_PLFLG_...` of cPl01 and cEPl01 is `CK_...` elsewhere (lane 5).

Without a proof:
- `CreateEm()` has no case for `EM_ID_WEP_PL09 + 11`, `EM_ID_TAMA_19` and `EM_ID_TAMA_PL14_HAWK_2`: it would write through NULL. No code asks for them by name.
- Motion 9 of the players (`cPl03.cpp`, `cPlWep0311.cpp`): only compared with, never started by its number; its place is between the step back (8) and the thrown back blow (10).
- `cPl::field_0x1628`, `field_0x167e`, `camParam`: only written, nothing reads them.
- `CLOTH_INFO::left / right`, `left2 / right2`: NULL in all cloth files, so no file shows which side is which.
- The kinds 0, 1 and 2 of `cEFF_COM::kind`, the groups of the effects 0 to 2: a look at the running effect would be needed.
- `EM_SCALE_BUSYOU`, `sp_act` of `cEPl01`: GUESS in the source; nothing in the game says more.
- Two slips that may be none: the weapons 040 and 043 of the enemies take the textures of 037 and 042 (noted in `cEmCtrl.cpp`); `cTobiCtrl` tests with `&` where `==` was meant.

For the final README:
- It does not link `docs/game.md` (how the game works); `docs/names.md` belongs beside it.
