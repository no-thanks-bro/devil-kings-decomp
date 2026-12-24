/* GetSObjPrimMemory__12cOriginPartsP12cOriginPartsP16PRIM_MEMORY_INFOPiii: 38.33%.
   Stuck: isFree gets $t2, needs $t1 (the original also uses $t1 as scratch of the mult, so isFree is set after the load of isUsed).
   Excluded: order of the declarations, isFree = 1 before / behind the test, a local for isUsed, ?:.
   Next idea: the inner loop as an inline function; the permuter.
*/
int cOriginParts::GetSObjPrimMemory(cOriginParts *parts, PRIM_MEMORY_INFO *info, int *numUse, int blockSize, int max)
{
    int isFree = 1;
    int no = -1;
    int num;
    int i, j;

    if (parts->primInfo)
        return 1;
    if (*numUse >= max)
        return 0;

    num = parts->primSize / blockSize + 1;
    for (i = 0; i < max; i++) {
        if (info[i].isUsed)
            continue;
        if (i + num - 1 > max) {
            isFree = 0;
            break;
        }
        for (j = 0; j < num - 1; j++) {
            if (info[i + j + 1].isUsed) {
                isFree = 0;
                break;
            } else {
                isFree = 1;
            }
        }
        if (isFree == 1) {
            no = i;
            break;
        }
        i += j;
    }
    if (isFree != 1 || no == -1)
        return 0;

    parts->primInfo = &info[no];
    parts->primInfo->isFollowing = 0;
    parts->primInfo->isUsed = 1;
    parts->primInfo->isCreated[0] = 0;
    parts->primInfo->isCreated[1] = 0;
    parts->primInfo->useSize[0] = 0;
    parts->primInfo->useSize[1] = 0;
    parts->primInfo->followingNum = num - 1;
    parts->primInfo->parts = parts;
    (*numUse)++;
    for (i = no + 1; i < no + num; i++) {
        info[i].isFollowing = 1;
        info[i].isUsed = 1;
        info[i].isCreated[0] = 0;
        info[i].isCreated[1] = 0;
        info[i].useSize[0] = 0;
        info[i].useSize[1] = 0;
        info[i].followingNum = 0;
        info[i].parts = parts;
        (*numUse)++;
    }
    return 1;
}
