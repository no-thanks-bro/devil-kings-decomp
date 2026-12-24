/* 92.11%, order and registers around the inline cBlock::init(), which is right for the unit cEmGroupInfo: the original loads 14 (the heap)
   first, then 60 into one register ($v1). Excluded: num from the members or from the parameters, the heap from the member.
   Next: the statements in front of it (the three members of wind). */
int cScrSet::scrModelSet_Data(u16 roomNo)
{
    memset(&wind, 0, sizeof(wind));
    wind.state = SCR_WIND::STATE_NORMAL;
    wind.stagePower = 10.0f;
    wind.stageSpeed = 1.0f;
    scrMdlSysInit();
    block.init(cMemory::HEAP_DEFAULT, BLOCK_NUM, BLOCK_NUM, 200.0f);
    for (int i = 0; i < FAR_MDL_MAX; i++)
        farMdl[i] = NULL;
    scrSetModelLoad(roomNo);
    if (!scrSetModel_Data(roomNo))
        return 0;
    scrMdlSysInitStage();
    return 1;
}
