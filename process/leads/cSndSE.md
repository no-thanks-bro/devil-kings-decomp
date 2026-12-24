# cSndSE: complete but `dispBankLoadInfo` (parked)

- `bankLoadRequest(file, cSndSE::FILE_PHD_NEXT, cSndSE::FILE_TSB_NEXT)`: `src/cPlCtrl.cpp` still has its own names for the two (BANK_ANY_PLACE, BANK_ANY_SIZE).
- `dispBankLoadInfo`: the KB text comes from a small inline function around `Debug.ftoa()` (without it far from the game). `memorySizeOverCheck` of cMemory uses `ftoa` in the same way.
