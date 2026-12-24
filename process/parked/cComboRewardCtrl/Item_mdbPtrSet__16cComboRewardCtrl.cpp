/* 68.75%, the same instructions, two registers exchanged: fileNo gets $s1 and needs $s0, i the other way round.
   lreg.py: i 13 refs / length 68 = 573, fileNo 15 / 112 = 401; the length of fileNo is doubled because its first value is a
   constant; without that it would be 803 and right. Excluded: place and type of both declarations, int i = 0 before the loop,
   while / do, the call in each case, permute.py for 5 minutes. Next: a first value of fileNo that is no constant for the compiler. */
void cComboRewardCtrl::Item_mdbPtrSet()
{
    u32 fileNo = FILE_MDB_ITEM_BIG;

    for (int i = 0; i < ITEM_KIND_MAX; i++) {
        switch (i) {
        case ITEM_LIFE_BIG:
        case ITEM_GAUGE_BIG:
            fileNo = FILE_MDB_ITEM_BIG;
            break;
        case ITEM_WEAPON:
            fileNo = FILE_MDB_WEAPON;
            break;
        case ITEM_LIFE:
        case ITEM_GAUGE:
        case ITEM_LIFE_GAUGE:
            fileNo = FILE_MDB_ITEM;
            break;
        case ITEM_EXP_100:
        case ITEM_EXP_10:
        case ITEM_EXP_50:
        case ITEM_EXP_500:
            fileNo = FILE_MDB_EXP;
            break;
        case ITEM_RARE:
            fileNo = FILE_MDB_RARE;
            break;
        case ITEM_BOMB:
            fileNo = FILE_MDB_BOMB;
            break;
        }
        mdbFile[i].data = ObjLoad.getMdbPtr(fileNo);
    }
}
