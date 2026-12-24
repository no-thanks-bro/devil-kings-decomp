/* PreparePrimMemory__12cOriginPartsPv: 94.77%.
   Stuck: only the order of two stores and of two lui (m_pstPrimScrollObj against ...Start), 4 places. Excluded: 24 orders of the
   assignments. Next idea: the two parts (Obj, Blk) use a different order; the permuter.
*/
/* Divides mem: the scenery without joints for the second picture, for the first one, then the one with joints. */
void cOriginParts::PreparePrimMemory(void *mem)
{
    int i;

    ResetStatics();
    m_pstPrim = (QWORD *)mem;
    m_pstPrimStart = (QWORD *)mem;
    m_pstPrimEnd = (QWORD *)mem;

    ResetPrimMemory(gPrimMemoryInfoSObj, &m_numUseSObjPrimInfo, SOBJ_PRIM_SIZE, SOBJ_PRIM_MAX);
    m_pstPrimScrollObj = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2 + SOBJ_PRIM_MAX * SOBJ_PRIM_SIZE;
    m_pstPrimScrollObjStart = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2 + SOBJ_PRIM_MAX * SOBJ_PRIM_SIZE;
    m_pstPrimScrollObjEnd = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2 + SOBJ_PRIM_MAX * SOBJ_PRIM_SIZE;
    m_usePrimScrollObjMemorySize = 0;
    for (i = 0; i < SOBJ_PRIM_MAX; i++) {
        gPrimMemoryInfoSObj[i].primStart[0] = m_pstPrimScrollObj;
        m_pstPrimScrollObj += SOBJ_PRIM_SIZE;
        m_usePrimScrollObjMemorySize += SOBJ_PRIM_SIZE;
        m_pstPrimScrollObjEnd = m_pstPrimScrollObj;
    }
    m_pstPrimScrollObj = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2;
    m_pstPrimScrollObjStart = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2;
    m_pstPrimScrollObjEnd = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2;
    m_usePrimScrollObjMemorySize = 0;
    for (i = 0; i < SOBJ_PRIM_MAX; i++) {
        gPrimMemoryInfoSObj[i].primStart[1] = m_pstPrimScrollObj;
        m_pstPrimScrollObj += SOBJ_PRIM_SIZE;
        m_usePrimScrollObjMemorySize += SOBJ_PRIM_SIZE;
        m_pstPrimScrollObjEnd = m_pstPrimScrollObj;
    }

    ResetPrimMemory(gPrimMemoryInfoSBlk, &m_numUseSBlkPrimInfo, SBLK_PRIM_SIZE, SBLK_PRIM_MAX);
    m_pstPrimScroll = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE;
    m_pstPrimScrollStart = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE;
    m_pstPrimScrollEnd = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE;
    m_usePrimScrollMemorySize = 0;
    for (i = 0; i < SBLK_PRIM_MAX; i++) {
        gPrimMemoryInfoSBlk[i].primStart[0] = m_pstPrimScroll;
        m_pstPrimScroll += SBLK_PRIM_SIZE;
        m_usePrimScrollMemorySize += SBLK_PRIM_SIZE;
        m_pstPrimScrollEnd = m_pstPrimScroll;
    }
    m_pstPrimScroll = m_pstPrimStart;
    m_pstPrimScrollStart = m_pstPrimStart;
    m_pstPrimScrollEnd = m_pstPrimStart;
    m_usePrimScrollMemorySize = 0;
    for (i = 0; i < SBLK_PRIM_MAX; i++) {
        gPrimMemoryInfoSBlk[i].primStart[1] = m_pstPrimScroll;
        m_pstPrimScroll += SBLK_PRIM_SIZE;
        m_usePrimScrollMemorySize += SBLK_PRIM_SIZE;
        m_pstPrimScrollEnd = m_pstPrimScroll;
    }
}
