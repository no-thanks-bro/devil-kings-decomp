/* cPl::eplAlgLoad(), 33%: the first form only.
   Stuck: four loops, each with a copy of the address of the file, whose start is read again in every round.
   Excluded: inline functions for one loop (lower).
   Next: compare with the other loaders of files of the computer's players. */
void cPl::eplAlgLoad()
{
    u32 *file = (u32 *)FileReadAlloc(plKind + 4012, cMemory::HEAP_7, NULL);
    u32 *p = file;
    u32 i;
    u32 j;
    u32 num;

    field_0x167e = *p++;
    noKaihi = 0;
    kaihiTime = *p++;
    for (i = 0; i < 2; i++) {
        num = *p++ * 8;
        atkTbl[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num; j++, p++)
            ((u32 *)atkTbl[i])[j] += (u32)file;
        num = *p++ * 8;
        field_0x1694[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num; j++, p++)
            ((u32 *)field_0x1694[i])[j] += (u32)file;
        num = *p++ * 8;
        kaihiTbl[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num; j++, p++)
            ((u32 *)kaihiTbl[i])[j] += (u32)file;
        num = *p++ * 8;
        flyKaihiTbl[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num; j++, p++)
            ((u32 *)flyKaihiTbl[i])[j] += (u32)file;
    }
}
