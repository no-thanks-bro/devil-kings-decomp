/* 95.35%, order only: `ori $a1, 0xE000` (the size for sceHiMemInit) stands one place before `sw 0x7AC`, ours has it
   after. Excluded: every order of the three statements before the call with every form of the double assignment (108
   versions), the search of permute.py (45,000). Also excluded: inline functions for the heap, the list,
   the start or the call, start and size set inside of the call, locals for both (about 200 forms). Next: another type or helper for the start of a heap. */
void cMemory::initMemory()
{
    work[HEAP_DEFAULT].now = work[HEAP_DEFAULT].start = (u8 *)(DEFAULT_HEAP_END - stack_size);
    work[HEAP_DEFAULT].size = DEFAULT_HEAP_SIZE;
    work[HEAP_DEFAULT].list.next = work[HEAP_DEFAULT].list.prev = 0;
    sceHiMemInit(work[HEAP_DEFAULT].start, work[HEAP_DEFAULT].size);
    work[HEAP_FIXED].start = work[HEAP_FIXED].now = work[HEAP_DEFAULT].start - FIXED_HEAP_SIZE;
    work[HEAP_FIXED].size = FIXED_HEAP_SIZE;
    work[HEAP_FIXED].list.next = work[HEAP_FIXED].list.prev = 0;
    memset(work[HEAP_FIXED].start, 0, work[HEAP_FIXED].size);
    setupUserHeapAllExceptFixedArea();
    initialized = 1;
}
