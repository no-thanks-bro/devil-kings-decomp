# cComboRewardCtrl: two functions left

`Item_mdbPtrSet` and `Item_t32Load` (saved in `process/parked/cComboRewardCtrl/`) have all instructions, only the
saved registers of `fileNo` and `i` are exchanged, in the one just the other way round than in the other. All data of the file
is written and equal; it goes in by itself when both match. The enum entries `FILE_MDB_BOMB` and `FILE_T32_BOMB` are for these two.
