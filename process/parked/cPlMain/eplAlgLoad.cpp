/* cPl::eplAlgLoad(), 90.4%: the same instructions, $v0 and $v1 exchanged in the head of the second to fourth list.
   The game: lw $v1, 0($a2) (the number of rows) and addu $v0 (the address of kaihiTbl[i]); both are local, refs 4, length 5, so the one
   with the lower number goes first, and ours makes the number of rows first. In the first list it is right.
   Needed as they are: the inline function with `file` by reference (the copy of it in front of each loop), a variable of its own for each number.
   Excluded: other places of p++, j = 0 and * 8, references or pointers to the list, the whole list as an inline function.
   Next: a form that makes the address of the list before it reads the number, or lets it live one instruction less. */
static inline void addAddress(u32 &adr, u32 *&file) { adr += (u32)file; }

void cPl::eplAlgLoad()
{
    u32 *file = (u32 *)FileReadAlloc(plKind + 4012, cMemory::HEAP_7, NULL);
    u32 *p = file;
    u32 i;
    u32 j;

    field_0x167e = *p++;
    kaihiTime = *p++;
    noKaihi = 0;
    for (i = 0; i < 2; i++) {
        u32 atkNum = *p++ * 8;
        atkTbl[i] = (EMPL_ACTION **)p;
        for (j = 0; j < atkNum; j++, p++)
            addAddress(((u32 *)atkTbl[i])[j], file);
        u32 num1694 = *p++ * 8;
        field_0x1694[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num1694; j++, p++)
            addAddress(((u32 *)field_0x1694[i])[j], file);
        u32 kaihiNum = *p++ * 8;
        kaihiTbl[i] = (EMPL_ACTION **)p;
        for (j = 0; j < kaihiNum; j++, p++)
            addAddress(((u32 *)kaihiTbl[i])[j], file);
        u32 flyKaihiNum = *p++ * 8;
        flyKaihiTbl[i] = (EMPL_ACTION **)p;
        for (j = 0; j < flyKaihiNum; j++, p++)
            addAddress(((u32 *)flyKaihiTbl[i])[j], file);
    }
}
