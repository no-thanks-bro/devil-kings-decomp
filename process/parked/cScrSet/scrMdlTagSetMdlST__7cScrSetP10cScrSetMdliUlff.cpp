/* 99.02%: the upper half of the address of Sys is in $v0, the original has it in $v1. Excluded: the order of `num` and `bufferNo`.
   Next: permute.py. */
void cScrSet::scrMdlTagSetMdlST(cScrSetMdl *mdl, int no, u64 attr, f32 u, f32 v)
{
    int num = mdl->GetNumOriginParts();
    u32 bufferNo = Sys.bufferNo;
    cOriginParts *parts;
    PARTS_TAGS *tags;
    G_MATS_SCROLL *mats;

    for (int i = 0; i < num; i++) {
        parts = mdl->GetOriginPartsPointer(i);
        tags = mdl->cObj::GetPartsTagPointer(i);
        if (cOriginParts::GetSObjPrimMemory(parts, &gPrimMemoryInfoSObj, (int *)&cOriginParts::m_numUseSObjPrimInfo, 20, 440) == 1) {
            parts->SetPartsTagScrollObj(tags, 23);
            switch (mdl->GetAlphaType()) {
            case 0:
                parts->CreateDmaDataScrObj(attr, &envTags[bufferNo][envNo], mdl->fogUse, 1);
                break;
            case 1:
                parts->CreateDmaDataScrObj(SCR_ALPHA_SUB, &envTags[bufferNo][envNo], mdl->fogUse, 1);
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
    }
    mdl->Show();
}
