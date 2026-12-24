/* 75.76%, the same instructions, three registers go round: fileNo gets $s0 and needs $s2, i needs $s1, i * 4 needs $s0.
   lreg.py: fileNo 14 refs / length 46 = 913, i 13 / 68 = 573; with a doubled length (as for a variable set to a constant
   once) fileNo would be 456 and right. The opposite of Item_mdbPtrSet: solve both together. Excluded: types, place of the
   declarations, a first value 0, the call or the store in each case, permute.py for 5 minutes (83.6% with u8 or u16 i and the test turned round:
   ITEM_KIND_MAX > i). */
void cComboRewardCtrl::Item_t32Load()
{
    u32 fileNo;

    ObjLoad.t32Load(FILE_T32_ITEM, cMemory::HEAP_DEFAULT);
    ObjLoad.t32Load(FILE_T32_WEAPON, cMemory::HEAP_DEFAULT);
    ObjLoad.t32Load(FILE_T32_EXP, cMemory::HEAP_DEFAULT);
    ObjLoad.t32Load(FILE_T32_RARE, cMemory::HEAP_DEFAULT);
    for (u32 i = 0; i < ITEM_KIND_MAX; i++) {
        switch (i) {
        case ITEM_WEAPON:
            fileNo = FILE_T32_WEAPON;
            break;
        case ITEM_LIFE:
        case ITEM_LIFE_BIG:
        case ITEM_GAUGE:
        case ITEM_GAUGE_BIG:
        case ITEM_LIFE_GAUGE:
            fileNo = FILE_T32_ITEM;
            break;
        case ITEM_EXP_100:
        case ITEM_EXP_10:
        case ITEM_EXP_50:
        case ITEM_EXP_500:
            fileNo = FILE_T32_EXP;
            break;
        case ITEM_RARE:
            fileNo = FILE_T32_RARE;
            break;
        case ITEM_BOMB:
            fileNo = FILE_T32_BOMB;
            break;
        }
        t32File[i].data = ObjLoad.getT32Ptr(fileNo);
        t32No[i] = fileNo;
    }
}
