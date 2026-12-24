/* 52.63%: ours has no register for `&block` (0x130) of its own; the original makes it in $v1, copies it to $s2 and takes it again after the loop.
   With a local pointer 63%. Next: cBlock::release() and a getter for num as inline functions that take the block. */
void cScrSet::scrMdlTagRelease()
{
    u32 i;

    for (i = 0; i < block.num; i++)
        scrMdlWorkRelease(i);
    for (i = 0; i < FAR_MDL_MAX; i++) {
        if (farMdl[i]) {
            DELETE_CHECKED(farMdl[i], cMemory::HEAP_ROOM, 3025);
        }
        farMdl[i] = NULL;
    }
    Memory.freeHeap(modelFile, cMemory::HEAP_ROOM, 0, SOURCE_FILE, 3031);
    if (motionFile)
        Memory.freeHeap(motionFile, cMemory::HEAP_ROOM, 0, SOURCE_FILE, 3033);
    block.release();
    scrMdlSysRelease();
}
