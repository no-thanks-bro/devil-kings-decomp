The first third (up to `em_atk_eff_call`) is drafted; the drafts that do not match yet are in `process/parked/cEmBase/`, their head comments say what is stuck. `Dm_ck` (7,228 bytes) is not drafted.
The steps (rno0, rno1), attack types and weapons (`EM_ID_WEP000` + number) have their enums in `cEmBase.h` and `cEnemy.h`; `mot_no_ret_...` return `u8`. Two bits of one flag word: `(flag & A) || (flag & B)` becomes one 64-bit test, as in the game.
A test `type == 6 || type == 7` stays two tests through `getEmType()`; 0.030000001 is `0.3f * 0.1f`.
