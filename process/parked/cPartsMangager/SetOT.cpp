/* SetOT__13cPartsManager, 1,372 bytes, 76.4%: 341 instructions of 343, the same work in the same order.
   Stuck, two decisions of the register allocator:
   1. In the first loop i lies on the stack. Its priority must be below 0.227 (that of bufferNo * 0x60), here it is 0.325 (13 uses, length 120).
      It is so when the i of the first loop is still alive behind the loop: with `int i` at the top for the first loop only, and a probe
      `numPrtsInfo = i;` at the end of the function, 89.6% match (the probe itself is 4 instructions too many). What used i there is not known.
   2. tags has $s1 in both loops, j $s2 in the first and $s0 in the second. Priorities here: first loop j 1.26, the pointer into drawList 0.79,
      tags 0.68; second loop 1.36, 0.80, 0.75. Either tags wants $s1 (a copy to or from a value in $s1), or j has fewer uses.
   Excluded: which variables the two loops share (48 forms), i and j at the top, a pointer to trans[bufferNo], Sys without the pointer, the body of
   the inner loops in both arms of an `if` on GetUseMaterialNo() (the calls are not joined), counting and comparing through references and small inline
   functions (140 forms), tags through a second variable or a wrapper (68 forms); permute.py: a `u16 i` pushes i to the stack (81.6%), but adds instructions.
   In the first loop fogA is stored before fogB (with the probe above; without it the score is a little lower).
   The same fault stands in the third loop of PrepareTrans, where i behind the loop is excluded. So i has two uses less there (9 in place of 13: 0.225), or the loop is longer
   while the registers are given: look for one cause in both. i = 0 at the top of the function changes nothing (6 forms).
   Excluded as well: helpers (by value and by reference) for the fog, the priority, the next element of drawList, the calls of set_ot0() (20 forms). */
void cPartsManager::SetOT()
{
    SYSTEM_WORK *sys = &Sys;
    PARTS_PRIM_HEAD *head;
    cInstanceParts *parts;
    u8 numTag;
    int bufferNo = sys->bufferNo;

    sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    FlushCache(0);
    sceGsSyncPath(1, 0);
    f32 fogA = WorldLight.fogA;
    f32 fogB = WorldLight.fogB;
    sentVramNo = -1;
    for (int i = 0; i < numOriginParts; i++) {
        if (numDraw[i] && originParts[i]->drawSwitch) {
            originParts[i]->getNumRefBone();
            numTag = originParts[i]->numPartsTag;
            parts = drawList[i][0];
            for (int j = 0; j < numTag; j++, parts = drawList[i][j]) {
                PARTS_TAGS *tags = originParts[i]->GetPartsTag(j);
                parts->obj->GetUseMaterialNo();
                head = (PARTS_PRIM_HEAD *)originParts[i]->GetPrim(sys->bufferNo);
                head->fogB[3] = fogB;
                head->fogA[3] = fogA;
                cOtw_tag.set_ot0(tags->trans[bufferNo].tag[0].w, tags->trans[bufferNo].tag[5].w, originParts[i]->drawPriorityOffset + DRAW_PRIORITY);
            }
            if (realTimeSendFlag && originParts[i]->texEachPicture) {
                int vramNo = GetVramNoFromPRTSInfo(i);
                if (vramNo >= 0) {
                    VRAM_INFO *info = &Vinfo[vramNo];
                    if (info->callImage[0].w[0]) {
                        ChangeTbpT32(vramNo, VinfoSub[VRAM_RTRANS0].addr);
                        cOtw_tag.set_ot0(info->callImage[0].w, info->callImage[1].w, originParts[i]->drawPriorityOffset + DRAW_PRIORITY);
                        cOtw_tag.set_ot0(info->callClut[0].w, info->callClut[1].w, originParts[i]->drawPriorityOffset + DRAW_PRIORITY);
                        sentVramNo = vramNo;
                    }
                }
            }
        }
    }
    for (int i = 0; i < numOriginParts; i++) {
        if (numDrawAlpha[i] && originParts[i]->drawSwitch) {
            originParts[i]->getNumRefBone();
            numTag = originParts[i]->numPartsTagAlpha;
            parts = drawListAlpha[i][0];
            for (int j = 0; j < numTag; j++, parts = drawListAlpha[i][j]) {
                PARTS_TAGS *tags = originParts[i]->GetPartsTagAlpha(j);
                parts->obj->GetUseMaterialNo();
                head = (PARTS_PRIM_HEAD *)originParts[i]->GetPrim(sys->bufferNo);
                head->fogB[3] = fogB;
                head->fogA[3] = fogA;
                cOtw_tag.set_fil_ot(tags->trans[bufferNo].tag[0].w, tags->trans[bufferNo].tag[5].w, FILTER_PRIORITY);
            }
            if (realTimeSendFlag && realTimeSendFlag[i] && originParts[i]->numPartsTag == 0 && originParts[i]->numPartsTagAlpha != 0) {
                int vramNo = GetVramNoFromPRTSInfo(i);
                if (vramNo > 0) {
                    VRAM_INFO *info = &Vinfo[vramNo];
                    if (info->callImage[0].w[0]) {
                        ChangeTbpT32(vramNo, VinfoSub[VRAM_RTRANS0].addr);
                        cOtw_tag.set_fil_ot(info->callImage[0].w, info->callImage[1].w, FILTER_PRIORITY);
                        cOtw_tag.set_fil_ot(info->callClut[0].w, info->callClut[1].w, FILTER_PRIORITY);
                    }
                }
            }
        }
    }
}
