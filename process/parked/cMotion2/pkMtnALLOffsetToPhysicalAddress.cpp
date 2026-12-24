/* 97.73%, 44 of 44 instructions: two stand the other way round. After the NULL test the game has "addiu a2, s2, 8" before
   "lbu v0, 4(s2)"; the scheduler takes the lbu first, because the branch waits for it. So in the game the lbu had to wait
   for something in the same block that is gone later (a copy of the pointer?). MtnOffsetToPhysicalAddress, nearly the same
   text, matches with the lbu first.
   Excluded: 70 forms by hand (inline getters, u8 *, u32 *, order of the locals, if around everything, continue, do while),
   permute.py with 13,252 versions. Next idea: a second name for the pointer that the compiler cannot see through. */
void pkMtnALLOffsetToPhysicalAddress(void *data)
{
    MtnPackage *package = (MtnPackage *)data;

    if (package == NULL)
        return;
    MtnHeader **motion = package->motion;
    for (int i = 0; i < package->num; i++)
    {
        if (motion[i] != NULL)
            motion[i] = (MtnHeader *)((u32)motion[i] + (u32)package);
    }
    for (int i = 0; i < package->num; i++)
    {
        if (motion[i] != NULL)
            MtnOffsetToPhysicalAddress(motion[i]);
    }
}
