The first third (up to `em_atk_eff_call`) matches except `Dm_ck` (7,228 bytes, the hit check).
The steps (rno0, rno1), attack types and weapons (`EM_ID_WEP000` + number) have their enums in `cEmBase.h` and `cEnemy.h`; `mot_no_ret_...` return `u8`. Two bits of one flag word: `(flag & A) || (flag & B)` becomes one 64-bit test, as in the game.
The first part of a model is `getPartsPtr(PARTS_ROOT)`, not `child` (the empty loop leaves its mark). A test `type == 6 || type == 7` stays two tests through `getEmType()`; 0.030000001 is `0.3f * 0.1f`; pi / 18 is `PI / 180.0f * 10.0f`.
