# What is open, and why

Everything else the readers left is in the source, in `docs/game.md` and `docs/layout.md`, or was struck out as done. Functions and forced places have their own files here.

To do when lane 8 has given back its files (cEmGroupInfo, cPl12, cPl13, cEPl*):
- `PL_PARTS_CHEST` is the head and `PL_PARTS_BODY` the neck (the places of the joints in the models show it; noted in `cPl.h`). Rename in one go over all players, also `CPL_JNT_TBL_CHEST`:
  `CHEST` -> `HEAD`, `PL_PARTS_BODY` -> `PL_PARTS_NECK`; and, if wanted, `ARM` -> `ELBOW`, `FOREARM` -> `WRIST`, `SHIN` -> `KNEE`, `PL_PARTS_WAIST` -> `PL_PARTS_TORSO`. Mind `PARTS_BODY` of the soldiers, which is right.
- `cEmGroupInfo.cpp` has `SE_FEVER` (201) and `SE_BOSS_DIE` (207) of its own: they are `SE_BATTLE_SIGN` and `SE_BATTLE_FEAT` of `cEmCtrl.h`.
- `EM_ID_WEP_PL12_HAND` is a jar on a cord (seen in its model): `EM_ID_WEP_PL12_JAR`.
- In cPl12, cPl13, cEPl01 the names that all other players share: `PL_MOT_L_ATTACK_2..8`, `_JUMP`, `PL_MOT_SP_COMBO`, `EFF_COM_...` of `cEffSys.h`, `PL_SE_...`, `PL_CK_RYUHA0..4`; `CK_PLFLG_...` of cPl01 is `CK_...` elsewhere.

Without a proof:
- `CreateEm()` has no case for `EM_ID_WEP_PL09 + 11`, `EM_ID_TAMA_19` and `EM_ID_TAMA_PL14_HAWK_2`: it would write through NULL. No code asks for them by name.
- Motion 9 of the players (`cPl03.cpp`, `cPlWep0311.cpp`): only compared with, never started by its number; its place is between the step back (8) and the thrown back blow (10).
- `cPl::field_0x1628`, `field_0x167e`, `camParam`: only written, nothing reads them.
- Which side: `SEQ_FOOT_R / _L` of `cPl06`, `SEQ_BARE_STEP_L / _R` of `cPl08`: they start an effect at the player or a sound, not one at a foot. `CLOTH_INFO::left / right`: the tables are only in the files of the cloths, not read yet.
- The kinds 0, 1 and 2 of `cEFF_COM::kind`, the groups of the effects 0 to 2, the effects marked GUESS (`EFF_SP_GROUND` ...): a look at the running effect would be needed.
- `MOT_DM_BOUND_AO`, `MOT_DM_FLY`, `EM_SCALE_BUSYOU`, `EFF_DM_BLOOD`, `EFF_PAR_SPARK`, `sp_act`: GUESS in the source; nothing in the game says more.
- Two slips that may be none: the weapons 040 and 043 of the enemies take the textures of 037 and 042 (noted in `cEmCtrl.cpp`); `cTobiCtrl` tests with `&` where `==` was meant.
