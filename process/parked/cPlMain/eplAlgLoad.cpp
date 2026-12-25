/* cPl::eplAlgLoad(), 90.4%: the same instructions, $v0 and $v1 exchanged in the head of the second to fourth list. The last open function of the file; its data is done (.data and .rodata compared: equal).
   The game: lw $v1, 0($a2) (the number of rows) and addu $v0 (the address of kaihiTbl[i]). Both live in one block, refs 4, length 5, exactly equal, so the one born
   first (the number) gets $v0. In the first list i * 4 is made in the same block, has 6 refs and takes $v0: there it is right.
   Needed: 6 refs for the address, or a life one instruction shorter than that of the number (an instruction between lw and addu that vanishes later).
   A third local value does not turn it (the sorting of three was gone through by hand).
   Needed as they are: the inline function with `file` by reference (the copy of it in front of each loop), a variable of its own for each number.
   Excluded: other places of p++, j = 0 and * 8 (also in the test of the loop), references or pointers to the list, the whole list as an inline function, a struct { rowNum, row[] } over the file,
   a pointer of its own for each list (one daddu more), a setter for the list, the four lists as one array [4][2] (35%).
   `do { } while (0)` around the store of the list gives the right registers, but the order of the whole function goes (58%). tools/gcse.py: the kept addresses are in the game's order, nothing to gain.
   permute.py, 6 minutes, 3,289 versions: nothing better.
   Scheduler's table (-da -fsched-verbose-5, x.i.sched, block 4): lw 4, p += 4 and addu 3, sll, store and j = 0 all 2. The sll goes before the store also when it stands behind it in the source,
   so both lives stay equal. One more instruction of rank 3 in front of the addu would do, or the store in front of the sll.
   15 more forms, 25 December, none better: p + 1 stored and p++ in the head of the loop (66%), ++p stored, the number read through an inline with p by reference (82%), j of its own for each loop (61%),
   the whole list as an inline with the list by reference and p given back (47%) or p by reference (11%), with the array and i (13%, by reference 10%), num * 8 behind the store (same as the draft),
   num *= 8 behind the store (46%: one variable, no $v1), the list stored twice in a row or again in the head of the loop (same: nothing is read between them, so the first store is dead at once),
   each list inside do { } while (0) (47%), an empty do { } while (0) in front of the lists 2 to 4 (same), a test of the number that leaves no trace, `if (num) *p = num;` (30%).
   The last one gives the address $v0 and the number $v1 in all lists: a block that ends right behind the lw is enough. But it upsets the kept addresses and the order.
   Next: such an end of the block that gcse does not notice; an empty do { } while (0) behind the store with num * 8 in the test of the loop (lists 2 to 4 only; list 1 has its sll in front of the store). */
static inline void addAddress(u32 &adr, u32 *&file) { adr += (u32)file; }

void cPl::eplAlgLoad()
{
    u32 *file = (u32 *)FileReadAlloc(plKind + 4012, cMemory::HEAP_EM_PLAYER, NULL);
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
        atkTbl2[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num1694; j++, p++)
            addAddress(((u32 *)atkTbl2[i])[j], file);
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
