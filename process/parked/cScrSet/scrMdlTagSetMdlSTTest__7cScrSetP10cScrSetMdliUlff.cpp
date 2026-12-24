/* 75.69%, first draft, two instructions too many (addiu, daddu). Not tried further; scrMdlTagSetMdlST is nearly right. */
void cScrSet::scrMdlTagSetMdlSTTest(cScrSetMdl *mdl, int no, u64 attr, f32 u, f32 v)
{
    u32 bufferNo = Sys.bufferNo;
    cOriginParts *parts;
    PARTS_TAGS *tags;
    G_MATS_SCROLL *mats;

    parts = mdl->GetOriginPartsPointer(0);
    tags = mdl->cObj::GetPartsTagPointer(0);
    if (cOriginParts::GetSObjPrimMemory(parts, &gPrimMemoryInfoSObj, (int *)&cOriginParts::m_numUseSObjPrimInfo, 20, 440) == 1) {
        parts->SetPartsTagScrollObj(tags, 23);
        switch (mdl->GetAlphaType()) {
        case 0:
            parts->CreateDmaDataScrObjTest(attr, &envTags[bufferNo][envNo], mdl->fogUse, 1);
            break;
        case 1:
            parts->CreateDmaDataScrObjTest(SCR_ALPHA_SUB, &envTags[bufferNo][envNo], mdl->fogUse, 1);
            break;
        }
        envNo++;
        SetGlobalMatrix2DMA(tags->matrix[bufferNo], &tags->trans[bufferNo]);
        if (Flg_ck(Sys.stopFlag, STOP_ALPHA_FOG))
            parts->InitDMATag(tags, Vu1_sc_vc_type0, Vu1_sc_vc_type0_e, Vu1_sc_vc_type1, Vu1_sc_vc_type1_e, 0);
        else
            parts->InitDMATag(tags, Vu1_sc_vc_type0, Vu1_sc_vc_type0_e, Vu1_sc_vc_type1, Vu1_sc_vc_type1_e, 0);
        mats = (G_MATS_SCROLL *)(tags->matrix[bufferNo] + 1);
        if (g_rScr->clipGame) {
            mats->field_0x154 = field_0xaf8;
            mats->clipDist = clipDist;
        } else {
            mats->field_0x154 = 0.0f;
            mats->clipDist = 100000.0f;
        }
        PrepareTransST(mdl, parts, tags, u, v);
        cOriginParts::SetDrawListScrObj(parts, Sys.bufferNo);
        parts->Set2OTScrollBlock(&tags->trans[Sys.bufferNo], 0);
        parts->field_0x17c = 1;
    } else {
        parts->field_0x17c = 0;
    }
    mdl->Show();
}
