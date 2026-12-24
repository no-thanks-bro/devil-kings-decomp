/* cPl::eplAlgLoad(), 90.4%: the same instructions, $v0 and $v1 exchanged in the head of the second to fourth list. The last open function of the file; its data is done.
   The game: lw $v1, 0($a2) (the number of rows) and addu $v0 (the address of kaihiTbl[i]). Both live in one block, refs 4, length 5, exactly equal, so the one born
   first (the number) gets $v0. In the first list i * 4 is made in the same block, has 6 refs and takes $v0: there it is right.
   Needed: 6 refs for the address, or a life one instruction shorter than that of the number (an instruction between lw and addu that vanishes later).
   A third local value does not turn it (the sorting of three was gone through by hand).
   Needed as they are: the inline function with `file` by reference (the copy of it in front of each loop), a variable of its own for each number.
   Excluded: other places of p++, j = 0 and * 8 (also in the test of the loop), references or pointers to the list, the whole list as an inline function, a struct { rowNum, row[] } over the file,
   a pointer of its own for each list (one daddu more), a setter for the list, the four lists as one array [4][2] (35%).
   `do { } while (0)` around the store of the list gives the right registers, but the order of the whole function goes (58%). tools/gcse.py: the kept addresses are in the game's order, nothing to gain.
   permute.py, 6 minutes, 3,289 versions: nothing better.
   Next: what uses the address of the list a second time and vanishes in combine. */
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
