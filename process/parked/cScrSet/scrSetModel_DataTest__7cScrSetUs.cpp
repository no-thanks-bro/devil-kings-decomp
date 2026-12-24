/* 62.24%, first draft: ours has 43 instructions more, 107 blocks for 93. Not tried further. Look at the first loop first (push_back on
   originPartsListTbl[i], its address made from i twice), then at the loop condition of the models (the next entry is in $fp from the start).
   scrSetModel_DataOld is nearly the same function: it asks cMdb::getStripNum() for the number of the parts. */
int cScrSet::scrSetModel_DataTest(u16 roomNo)
{
    SCR_SET_FILE *file;
    SCR_SET_DATA *data;
    cScrSetMdl *mdl;
    u32 num;
    u32 i;
    u32 j;
    u32 partsNo = 0;
    u32 tagNo;

    for (int k = 0; k < MDL_MAX; k++)
        uvMdl[k] = NULL;
    for (int k = 0; k < MDL_MAX; k++)
        this->mdl[k] = NULL;
    file = (SCR_SET_FILE *)FileReadAlloc(SCR_FILE_SET + roomNo, cMemory::HEAP_DEFAULT, NULL);
    if (file == NULL || modelTbl == NULL)
        return 0;
    num = file->num;
    data = file->data;
    uvMdlNum = file->uvMdlNum;
    mdlNum = file->mdlNum;
    for (i = 0; i < modelNum; i++) {
        originPartsListTbl[i].clear();
        if (modelTbl[i].hasJoints) {
            modelTbl[i].mdbPtr = ObjLoad.mdbPtrSet(modelTbl[i].mdb);
            if (modelTbl[i].motion)
                pkMtnALLOffsetToPhysicalAddress((void *)modelTbl[i].motion);
        } else {
            originPartsListTbl[i].push_back(originParts[partsNo]);
            partsNo++;
        }
    }
    tagNo = 0;
    for (i = 0; i < num; i++, data++) {
        if (modelTbl[data->modelNo].hasJoints) {
            mdl = createScrSetWait();
            waitMdl.push_back(mdl);
            mdl->flag |= cScrSetMdl::FLAG_JOINTS;
            void *motion;
            if (modelTbl[data->modelNo].useCommonMotion == 1)
                motion = motionFile;
            else
                motion = (void *)modelTbl[data->modelNo].motion;
            if (motion)
                mdl->setMotionPtr(motion);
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
            for (j = 0; j < originPartsListTbl[data->modelNo].size(); j++) {
                originPartsListTbl[data->modelNo][j]->SetData(j, (u32 *)modelTbl[data->modelNo].mdb, 0);
                mdl->SetOriginParts(originPartsListTbl[data->modelNo][j]);
                mdl->cObj::SetPartsTag(partsTags[tagNo++]);
                originPartsListTbl[data->modelNo][j]->CalcUsePrimMemorySizeTest();
            }
        }
        if (!modelTbl[data->modelNo].hasJoints) {
            mdl->setupModel_MdbT(modelTbl[data->modelNo].mdb, 0);
            mdl->setupModel_T32TScroll(SCR_FILE_TEXTURE + Game.get_pRoom()->get_scr_no(), modelTbl[data->modelNo].mdb, texture,
                VinfoSub[VRAM_SCR].texAddr, VinfoSub[VRAM_SCR].loadClutNo, VRAM_SCR);
            mdl->PartsWorldCalc();
            mdl->Hide();
            cMdb mdb(modelTbl[data->modelNo].mdb);
            if (!mdb.isWeightedModel() || !mdb.isVertexColorModel())
                mdl->SetScrMdlType(cScrSetMdl::TYPE_NORMAL);
            else
                mdl->SetScrMdlType(cScrSetMdl::TYPE_W2);
        } else {
            mdl->SetScrMdlType(cScrSetMdl::TYPE_JOINTS);
        }
    }
    for (i = 0; i < block.num; i++) {
        int no = 0;
        for (mdl = block.first[i]; mdl; mdl = mdl->next)
            mdl->blockNo = no++;
    }
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1021);
    SetBGFog(0);
    return 1;
}
