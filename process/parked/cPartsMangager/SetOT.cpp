/* SetOT__13cPartsManager, 1,372 bytes, 76.4%: 341 instructions of 343, the same work in the same order.
   Stuck: in the first loop the game keeps i on the stack and bufferNo * 0x60 in $s7; here i gets a register and the product goes to
   the stack. In both loops tags has $s1 and the index of the list $s2 or $s0, here the other way round.
   Excluded: which variables the two loops share (48 forms), i and j at the top, a pointer to trans[bufferNo], Sys without the
   pointer; permute.py: a `u16 i` pushes i to the stack (81.6%), but adds instructions.
   Next idea: fewer uses of i in the first loop: a pointer to drawList[i] or to the entry of originParts. */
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
