/* 62.86%, first draft, 345 instructions for 350: the original keeps no address of Sys in a register (made anew behind each call).
   Not tried further. */
void cScrSet::scrMdlTagSetMdl(cScrSetMdl *mdl, int no, u64 attr)
{
    SCR_WIND *w = &wind;
    u32 bufferNo = Sys.bufferNo;
    cMdb mdb(mdl->mdbData);
    cOriginParts *parts;
    PARTS_TAGS *tags;
    G_MATS_SCROLL *mats;
    MTX mat;
    VEC windDir;
    int num = mdl->GetNumOriginParts();

    for (int i = 0; i < num; i++) {
        parts = mdl->GetOriginPartsPointer(i);
        tags = mdl->cObj::GetPartsTagPointer(i);
        if (cOriginParts::GetSObjPrimMemory(parts, &gPrimMemoryInfoSObj, (int *)&cOriginParts::m_numUseSObjPrimInfo, 20, 440) == 1) {
            if (mdb.isWeightedModel() == 1 && mdb.isVertexColorModel() == 1) {
                parts->SetPartsTagScrollObj(tags, 23);
                switch (mdl->GetAlphaType()) {
                case 0:
                    parts->CreateDmaDataScrObjW2(attr, &envTags[bufferNo][envNo], mdl->fogUse, 1);
                    break;
                case 1:
                    parts->CreateDmaDataScrObjW2(SCR_ALPHA_SUB, &envTags[bufferNo][envNo], mdl->fogUse, 1);
                    break;
                }
                SetGlobalMatrix2DMA(tags->matrix[bufferNo], &tags->trans[bufferNo]);
                if (Flg_ck(Sys.stopFlag, STOP_ALPHA_FOG) || mdl->IsAlphaFog())
                    parts->InitDMATag(tags, Vu1_sc_vc_w2_type0, Vu1_sc_vc_w2_type0_e, Vu1_sc_vc_w2_type1, Vu1_sc_vc_w2_type1_e, 0);
                else
                    parts->InitDMATag(tags, Vu1_sc_vc_w2_type0, Vu1_sc_vc_w2_type0_e, Vu1_sc_vc_w2_type1, Vu1_sc_vc_w2_type1_e, 0);
                mats = (G_MATS_SCROLL *)(tags->matrix[bufferNo] + 1);
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixY(mat, mat, Adjust_theta(PI - mdl->ang[1]));
                sceVu0ApplyMatrix(windDir, mat[0], w->now);
                mats->wind[0] = windDir[0];
                mats->wind[1] = windDir[1];
                mats->wind[2] = windDir[2];
            } else {
                parts->SetPartsTagScrollObj(tags, 23);
                switch (mdl->GetAlphaType()) {
                case 0:
                    parts->CreateDmaDataScrObj(attr, &envTags[bufferNo][envNo], mdl->fogUse, 1);
                    break;
                case 1:
                    parts->CreateDmaDataScrObj(SCR_ALPHA_SUB, &envTags[bufferNo][envNo], mdl->fogUse, 1);
                    break;
                }
                SetGlobalMatrix2DMA(tags->matrix[bufferNo], &tags->trans[bufferNo]);
                if (Flg_ck(Sys.stopFlag, STOP_ALPHA_FOG))
                    parts->InitDMATag(tags, Vu1_sc_type0, Vu1_sc_type0_e, Vu1_sc_type1, Vu1_sc_type1_e, 0);
                else if (mdl->IsAlphaFog())
                    parts->InitDMATag(tags, Vu1_sc_alpha_type0, Vu1_sc_alpha_type0_e, Vu1_sc_alpha_type1, Vu1_sc_alpha_type1_e, 0);
                else
                    parts->InitDMATag(tags, Vu1_sc_type0, Vu1_sc_type0_e, Vu1_sc_type1, Vu1_sc_type1_e, 0);
                mats = (G_MATS_SCROLL *)(tags->matrix[bufferNo] + 1);
            }
            mats->field_0x154 = field_0xaf8;
            mats->clipDist = clipDist;
            parts->PrepareTransScrollObj(mdl, mats);
            cOriginParts::SetDrawListScrObj(parts, Sys.bufferNo);
            parts->Set2OTScrollBlock(&tags->trans[Sys.bufferNo], 0);
            parts->field_0x17c = 1;
            envNo++;
        } else {
            parts->field_0x17c = 0;
        }
    }
    mdl->Show();
}
