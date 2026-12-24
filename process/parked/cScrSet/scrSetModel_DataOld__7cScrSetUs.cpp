/* 98.10%: only three stack places (0x40, 0x44, 0x48) are exchanged: &block, i + 1 of the first and of the second loop, in the order of the hash table of
   gcse. It needs a table of 343 (677 to 680 instructions in front of the pass; here 673, gcse.py): 4 more that vanish later. Next: permute.py. */
int cScrSet::scrSetModel_DataOld(u16 roomNo)
{
    SCR_SET_FILE *file;

    file = (SCR_SET_FILE *)FileReadAlloc(SCR_FILE_SET + roomNo, cMemory::HEAP_DEFAULT, NULL);
    if (file == NULL)
        return 0;
    if (modelTbl == NULL)
        return 0;
    u32 num = file->num;
    SCR_SET_DATA *data = file->data;
    uvMdlNum = file->uvMdlNum;
    mdlNum = file->mdlNum;
    u32 partsNo = 0;
    for (u32 i = 0; i < modelNum; i++) {
        originPartsListTbl[i].clear();
        if (modelTbl[i].hasJoints) {
            modelTbl[i].mdbPtr = ObjLoad.mdbPtrSet(modelTbl[i].mdb);
            if (modelTbl[i].motion)
                pkMtnALLOffsetToPhysicalAddress((void *)modelTbl[i].motion);
        } else {
            cMdb mdb(modelTbl[i].mdb);
            int stripNum = mdb.getStripNum();
            for (int j = 0; j < stripNum; j++) {
                originPartsListTbl[i].push_back(originParts[partsNo]);
                partsNo++;
            }
        }
    }
    u32 tagNo = 0;
    for (u32 i = 0; i < num; i++, data++) {
        cScrSetMdl *mdl;
        if (modelTbl[data->modelNo].hasJoints) {
            mdl = createScrSetWait();
            waitMdl.push_back(mdl);
            mdl->flag |= cScrSetMdl::FLAG_JOINTS;
            if (modelTbl[data->modelNo].useCommonMotion == 1) {
                if (motionFile)
                    mdl->setMotionPtr(motionFile);
            } else {
                if (modelTbl[data->modelNo].motion)
                    mdl->setMotionPtr((void *)modelTbl[data->modelNo].motion);
            }
        } else if (data->flag & cScrSetMdl::FLAG_UV_SCROLL) {
            mdl = createScrSetSt();
        } else {
            mdl = createScrSet();
        }
        mdl->flag |= data->flag;
        mdl->state |= cObj::OBJ_ACTIVE | cObj::OBJ_SHOW;
        if (mdl->flag & cScrSetMdl::FLAG_NO_FOG)
            mdl->SetFogUse(0);
        else
            mdl->SetFogUse(1);
        if (mdl->flag & cScrSetMdl::FLAG_ALPHA_SUB)
            mdl->SetAlphaType(1);
        else
            mdl->SetAlphaType(0);
        mdl->pos[0] = data->pos[0];
        mdl->pos[1] = data->pos[1];
        mdl->pos[2] = data->pos[2];
        mdl->pos[3] = 1.0f;
        mdl->ang[0] = Adjust_theta(data->ang[0]);
        mdl->ang[1] = Adjust_theta(data->ang[1]);
        mdl->ang[2] = Adjust_theta(data->ang[2]);
        mdl->ang[3] = 1.0f;
        if (mdl->flag & (cScrSetMdl::FLAG_SKY | cScrSetMdl::FLAG_FAR_VIEW)) {
            if (mdl->flag & cScrSetMdl::FLAG_SKY) {
                farMdl[FAR_MDL_SKY] = mdl;
                mdl->AlphaFogOFF();
            }
            if (mdl->flag & cScrSetMdl::FLAG_FAR_VIEW) {
                farMdl[FAR_MDL_VIEW] = mdl;
                mdl->AlphaFogOFF();
            }
        } else if ((mdl->flag & cScrSetMdl::FLAG_UV_SCROLL) || (mdl->flag & cScrSetMdl::FLAG_NUMBERED)) {
            if ((mdl->flag & cScrSetMdl::FLAG_UV_SCROLL) && data->uvMdlNo != SCR_NO_NUMBER) {
                if (uvMdl[data->uvMdlNo] == NULL)
                    uvMdl[data->uvMdlNo] = mdl;
            }
            if ((mdl->flag & cScrSetMdl::FLAG_NUMBERED) && data->mdlNo != SCR_NO_NUMBER) {
                if (this->mdl[data->mdlNo] == NULL)
                    this->mdl[data->mdlNo] = mdl;
            }
            setArray(mdl);
        } else {
            setArray(mdl);
        }
        mdl->modelNo = data->modelNo;
        mdl->field_0x244 = modelTbl[data->modelNo].sequence;
        if (!modelTbl[data->modelNo].hasJoints) {
            for (u32 j = 0; j < originPartsListTbl[data->modelNo].size(); j++) {
                originPartsListTbl[data->modelNo][j]->SetData(j, (u32 *)modelTbl[data->modelNo].mdb, 0);
                mdl->SetOriginParts(originPartsListTbl[data->modelNo][j]);
                mdl->cObj::SetPartsTag(partsTags[tagNo++]);
                originPartsListTbl[data->modelNo][j]->CalcUsePrimMemorySize();
            }
        }
        if (!modelTbl[data->modelNo].hasJoints) {
            mdl->setupModel_MdbT(modelTbl[data->modelNo].mdb, 0);
            mdl->setupModel_T32T(SCR_FILE_TEXTURE + Game.get_pRoom()->get_scr_no(), modelTbl[data->modelNo].mdb, texture,
                VinfoSub[VRAM_SCR].texAddr, VinfoSub[VRAM_SCR].loadClutNo, VRAM_SCR);
            mdl->PartsWorldCalc();
            mdl->Hide();
            cMdb mdb(modelTbl[data->modelNo].mdb);
            if (!mdb.isWeightedModel())
                mdl->SetScrMdlType(cScrSetMdl::TYPE_NORMAL);
            else if (!mdb.isVertexColorModel())
                mdl->SetScrMdlType(cScrSetMdl::TYPE_NORMAL);
            else
                mdl->SetScrMdlType(cScrSetMdl::TYPE_W2);
        } else {
            mdl->SetScrMdlType(cScrSetMdl::TYPE_JOINTS);
        }
    }
    for (u32 i = 0; i < block.getNum(); i++) {
        int no = 0;
        for (cScrSetMdl *mdl = block.first[i]; mdl; mdl = mdl->next)
            mdl->blockNo = no++;
    }
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1507);
    SetBGFog(0);
    return 1;
}
