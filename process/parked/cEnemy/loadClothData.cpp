/* 89.5%, one copy: the original keeps the file in $v1 and copies it to $t0 before the loop that adds its address to the
   five pointers; ours uses one register for both, everything else follows from that. Excluded: the address as u32, u8 *,
   clothDataPtr, CLOTH_FILE *, set before or in the loop, set twice, a walking pointer (16 versions). Next: the loop as
   an inline function of the file, or lreg.py on why the two are joined. */
void cEnemy::loadClothData(u32 fileNo)
{
    if (clothInfoTbl == NULL) {
        clothInfoTbl = NULL;
        CLOTH_FILE *file;
        if (check_EmPl())
            file = (CLOTH_FILE *)FileReadAlloc(fileNo, cMemory::HEAP_7, NULL);
        else
            file = (CLOTH_FILE *)FileReadAlloc(fileNo, cMemory::HEAP_6, NULL);
        if (file) {
            clothDataPtr = file;
            u32 num = file->num;
            clothNum = num;
            if (num) {
                CLOTH_INFO *info = file->info;
                for (u32 i = 0; i < clothNum; i++) {
                    u32 base = (u32)file;
                    info[i].field_0x04 += base;
                    info[i].field_0x18 += base;
                    info[i].field_0x1c += base;
                    info[i].field_0x28 += base;
                    info[i].field_0x34 += base;
                }
                clothInfoTbl = info;
                createClothPen();
            }
        }
    }
}
