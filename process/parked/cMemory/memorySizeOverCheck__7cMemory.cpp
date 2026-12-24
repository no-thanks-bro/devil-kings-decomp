/* 97.71%, order only: in the calls for STACK SIZE and OTHER REQUESTED SIZE the string goes to $a0 after `$a2 = $v0`, ours has
   it before; the other four calls are right. Excluded: types of `other`, total before the call, locals for the text or
   the factor, permute.py (37,000). Next: another form of the macro MB for those two. */
void cMemory::memorySizeOverCheck()
{
    int i;
    int other;

    total_size = 0;
    heap_total_size = 0;
    scePrintf("========================================\n");
    scePrintf("PROGRAM SIZE           : [%dbytes(%sMB)]\n", program_size, MB(program_size));
    total_size += program_size;
    scePrintf("STACK SIZE             : [%dbytes(%sMB)]\n", stack_size, MB(stack_size));
    total_size += stack_size;
    other = program_rest + other_size;
    scePrintf("OTHER REQUESTED SIZE   : [%dbytes(%sMB)]\n", other, MB(other));
    total_size += other;
    for (i = 0; i < HEAP_NUM; i++)
        heap_total_size += work[i].size;
    scePrintf("USER DEFINED HEAP SIZE : [%dbytes(%sMB)]\n", heap_total_size, MB(heap_total_size));
    total_size += heap_total_size;
    scePrintf("TOTAL SIZE             : [%dbytes(%sMB)]\n", total_size, MB(total_size));
    scePrintf("REST  SIZE             : [%dbytes(%sMB)]\n", MEMORY_SIZE - total_size, MB((f32)MEMORY_SIZE - total_size));
    scePrintf("========================================\n");
}
