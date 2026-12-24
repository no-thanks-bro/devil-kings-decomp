/* PrepareTrans__13cPartsManager, 4,496 bytes, 94.6%: 1,124 instructions as in the game; everything up to the third loop over the parts matches.
   Stuck: in the two last loops the game works on with $v0 after getNumRefBone() (numBone - 1); here originParts[i] is loaded
   into $v0 before that and numBone comes back from the stack. i and the address of numDraw[i] have $s2 and $s1 swapped.
   Excluded: the order of the four statements behind the call, numBone as int, s8 or u32, numBone - 1 in a variable, every
   selection of the variables that both loops share (256 forms), permute.py (6 minutes).
   Next idea: an inline function that gives matOfs and numInst for a number of joints. */
void cPartsManager::PrepareTrans()
{
    int bufferNo = Sys.bufferNo;
    int num;
    int no;
    int matOfs;
    u8 numTag;
    u8 count;
    MTX *boneMat;
    u8 numInst;
    u8 refMeshNo;
    u8 numBone;
    int tagNo = 0;
    cOriginParts *parts;

    numInstanceParts = 0;
    for (int i = 0; i < ORIGIN_PARTS_MAX; i++) {
        numDraw[i] = 0;
        numDrawAlpha[i] = 0;
    }
    copyMtx(*GetSpramMat(0), CamWork.worldScreen);
    ResetSpramMat();
    int matNo = 1;
    for (u32 i = 0; i < EmCtrl.emArraySize(); i++) {
        cObj *obj = EmCtrl.emArrayBegin()[i];
        obj->CameraHitAlphaMove();
        obj->worldScreenMat = GetSpramMat(matNo++);
        obj->worldClipMat = GetSpramMat(matNo++);
        obj->lightColorMat = GetSpramMat(matNo++);
        obj->lightDirMat = GetSpramMat(matNo++);
        obj->CalcEtcMat(*GetSpramMat(0));
        obj->CalcWorldLight();
        int num = obj->GetNumOriginParts();
        for (int j = 0; j < num; j++) {
            parts = obj->GetOriginPartsPointer(j);
            parts->drawSwitch = 0;
            if (obj->GetAlphaState() == 1)
                AddInstanceParts(parts->managerNo, obj, 0);
            else
                AddInstanceParts(parts->managerNo, obj, 1);
        }
        g_numDrawCObj++;
    }
    for (u32 i = 0; i < EmCtrl.efmArraySize(); i++) {
        g_numDrawEfm++;
        cObj *obj = EmCtrl.efmArrayBegin()[i];
        obj->worldScreenMat = GetSpramMat(matNo++);
        obj->worldClipMat = GetSpramMat(matNo++);
        obj->lightColorMat = GetSpramMat(matNo++);
        obj->lightDirMat = GetSpramMat(matNo++);
        obj->CalcEtcMat(*GetSpramMat(0));
        obj->CalcWorldLight();
        int num = obj->GetNumOriginParts();
        for (int j = 0; j < num; j++) {
            parts = obj->GetOriginPartsPointer(j);
            parts->drawSwitch = 0;
            AddInstanceParts(parts->managerNo, obj, 1);
        }
        g_numDrawCObj++;
    }

    InitPRTSInfo();
    if (bufferNo)
        cOriginParts::m_pstPrimObjStart = cOriginParts::m_pstPrimStart + PRIM_OBJ_START1;
    else
        cOriginParts::m_pstPrimObjStart = cOriginParts::m_pstPrimStart + PRIM_OBJ_START0;
    cOriginParts::m_pstPrimObjEnd = cOriginParts::m_pstPrimObj = cOriginParts::m_pstPrimObjStart;
    cOriginParts::m_usePrimObjMemorySize = 0;

    for (int i = 0; i < numOriginParts; i++) {
        originParts[i]->ClearPartsTag();
        if (numDraw[i] && !(cOriginParts::m_usePrimObjMemorySize * (int)sizeof(QWORD) > PRIM_OBJ_MEMORY_MAX)) {
            originParts[i]->drawSwitch = 1;
            if (originParts[i]->texEachPicture)
                SetPRTSInfo(i);
            refMeshNo = originParts[i]->refMeshNo;
            numBone = originParts[i]->getNumRefBone();
            numInst = numInstTbl[numBone - 1];
            num = numDraw[i];
            originParts[i]->SetPartsTag(&partsTag[tagNo], MATRIX_PACKET_SIZE);
            SetGlobalMatrix2DMA(refMeshNo, numBone, partsTag[tagNo].matrix[bufferNo], &partsTag[tagNo].trans[bufferNo]);
            if (originParts[i]->isWeighted) {
                switch (originParts[i]->numRefWeight) {
                case 2:
                    originParts[i]->CreateDmaDataW2(ALPHA_BLEND, 0, Sys.bufferNo, 0, 1, 1);
                    originParts[i]->InitDMATag(&partsTag[tagNo], Vu1_lateCTMW2_type0, Vu1_lateCTMW2_type0_e, Vu1_lateCTMW2_type1, Vu1_lateCTMW2_type1_e, 0);
                    break;
                case 3:
                    originParts[i]->CreateDmaData(ALPHA_BLEND, 0, Sys.bufferNo, 1, 1, 1);
                    originParts[i]->InitDMATag(&partsTag[tagNo], Vu1_lateCTM_type0, Vu1_lateCTM_type0_e, Vu1_lateCTM_type1, Vu1_lateCTM_type1_e, 0);
                    break;
                }
            }
            num -= numInst;
            tagNo++;
            while (num > 0) {
                num -= numInst;
                partsTag[tagNo].trans[bufferNo] = partsTag[tagNo - 1].trans[bufferNo];
                partsTag[tagNo].matrix[bufferNo] = partsTag[tagNo - 1].matrix[bufferNo];
                originParts[i]->SetPartsTag(&partsTag[tagNo], MATRIX_PACKET_SIZE);
                SetGlobalMatrix2DMA(refMeshNo, numBone, partsTag[tagNo].matrix[bufferNo], &partsTag[tagNo].trans[bufferNo]);
                tagNo++;
            }
        }
    }
    for (int i = 0; i < numOriginParts; i++) {
        originParts[i]->ClearPartsTagAlpha();
        if (numDrawAlpha[i] && !(cOriginParts::m_usePrimObjMemorySize * (int)sizeof(QWORD) > PRIM_OBJ_MEMORY_MAX)) {
            originParts[i]->drawSwitch = 1;
            if (originParts[i]->texEachPicture)
                SetPRTSInfo(i);
            u8 refMeshNo = originParts[i]->refMeshNo;
            u8 numBone = originParts[i]->getNumRefBone();
            numInst = numInstTbl[numBone - 1];
            num = numDrawAlpha[i];
            if (numDraw[i] == 0) {
                originParts[i]->SetPartsTagAlpha(&partsTag[tagNo], MATRIX_PACKET_SIZE);
                SetGlobalMatrix2DMA(refMeshNo, numBone, partsTag[tagNo].matrix[bufferNo], &partsTag[tagNo].trans[bufferNo]);
                if (originParts[i]->isWeighted) {
                    switch (originParts[i]->numRefWeight) {
                    case 2:
                        originParts[i]->CreateDmaDataW2(ALPHA_BLEND, 0, Sys.bufferNo, 0, 1, 1);
                        originParts[i]->InitDMATag(&partsTag[tagNo], Vu1_lateCTMW2_type0, Vu1_lateCTMW2_type0_e, Vu1_lateCTMW2_type1, Vu1_lateCTMW2_type1_e, 0);
                        break;
                    case 3:
                        originParts[i]->CreateDmaData(ALPHA_BLEND, 0, Sys.bufferNo, 1, 1, 1);
                        originParts[i]->InitDMATag(&partsTag[tagNo], Vu1_lateCTM_type0, Vu1_lateCTM_type0_e, Vu1_lateCTM_type1, Vu1_lateCTM_type1_e, 0);
                        break;
                    }
                }
                num -= numInst;
                tagNo++;
                while (num > 0) {
                    num -= numInst;
                    partsTag[tagNo].trans[bufferNo] = partsTag[tagNo - 1].trans[bufferNo];
                    partsTag[tagNo].matrix[bufferNo] = partsTag[tagNo - 1].matrix[bufferNo];
                    originParts[i]->SetPartsTagAlpha(&partsTag[tagNo], MATRIX_PACKET_SIZE);
                    SetGlobalMatrix2DMA(refMeshNo, numBone, partsTag[tagNo].matrix[bufferNo], &partsTag[tagNo].trans[bufferNo]);
                    tagNo++;
                }
            } else {
                PARTS_TAGS *from = originParts[i]->GetPartsTag(0);
                num -= numInst;
                partsTag[tagNo].trans[bufferNo] = from->trans[bufferNo];
                partsTag[tagNo].matrix[bufferNo] = originParts[i]->GetPartsTag(0)->matrix[bufferNo];
                originParts[i]->SetPartsTagAlpha(&partsTag[tagNo], MATRIX_PACKET_SIZE);
                SetGlobalMatrix2DMA(refMeshNo, numBone, partsTag[tagNo].matrix[bufferNo], &partsTag[tagNo].trans[bufferNo]);
                tagNo++;
                while (num > 0) {
                    PARTS_TAGS *from = originParts[i]->GetPartsTag(0);
                    num -= numInst;
                    partsTag[tagNo].trans[bufferNo] = from->trans[bufferNo];
                    partsTag[tagNo].matrix[bufferNo] = originParts[i]->GetPartsTag(0)->matrix[bufferNo];
                    originParts[i]->SetPartsTagAlpha(&partsTag[tagNo], MATRIX_PACKET_SIZE);
                    SetGlobalMatrix2DMA(refMeshNo, numBone, partsTag[tagNo].matrix[bufferNo], &partsTag[tagNo].trans[bufferNo]);
                    tagNo++;
                }
            }
        }
    }
    for (int i = 0; i < numOriginParts; i++) {
        if (numDraw[i] && originParts[i]->drawSwitch) {
            no = 0;
            numBone = originParts[i]->getNumRefBone();
            matOfs = ctbl[numBone - 1].matOfs;
            numInst = numInstTbl[numBone - 1];
            numTag = originParts[i]->numPartsTag;
            u8 rest = numDraw[i];

            for (int j = 0; j < numTag; j++) {
                PARTS_TAGS *tags = originParts[i]->GetPartsTag(j);
                QWORD *packet = tags->matrix[bufferNo];
                if (rest <= numInst) {
                    packet[1].w[0] = rest;
                    count = rest;
                } else {
                    packet[1].w[0] = numInst;
                    count = numInst;
                }
                packet[1].w[1] = numBone * 4;
                packet[1].w[2] = matOfs + 1;
                packet[1].w[3] = 0x80;
                boneMat = (MTX *)&packet[2];
                G_MATS *mats = (G_MATS *)(&packet[matOfs] + 3);
                for (; no < numDraw[i]; no++) {
                    drawList[i][no]->PrepareTrans(boneMat, mats);
                    boneMat += numBone;
                    mats++;
                    rest--;
                    count--;
                    if (count == 0) {
                        no++;
                        break;
                    }
                }
            }
        }
    }
    for (int i = 0; i < numOriginParts; i++) {
        if (numDrawAlpha[i] && originParts[i]->drawSwitch) {
            no = 0;
            numBone = originParts[i]->getNumRefBone();
            matOfs = ctbl[numBone - 1].matOfs;
            numInst = numInstTbl[numBone - 1];
            numTag = originParts[i]->numPartsTagAlpha;
            u8 rest = numDrawAlpha[i];

            for (int j = 0; j < numTag; j++) {
                PARTS_TAGS *tags = originParts[i]->GetPartsTagAlpha(j);
                QWORD *packet = tags->matrix[bufferNo];
                if (rest <= numInst) {
                    packet[1].w[0] = rest;
                    count = rest;
                } else {
                    packet[1].w[0] = numInst;
                    count = numInst;
                }
                packet[1].w[1] = numBone * 4;
                packet[1].w[2] = matOfs + 1;
                packet[1].w[3] = 0x80;
                boneMat = (MTX *)&packet[2];
                G_MATS *mats = (G_MATS *)(&packet[matOfs] + 3);
                for (; no < numDrawAlpha[i]; no++) {
                    drawListAlpha[i][no]->PrepareTrans(boneMat, mats);
                    boneMat += numBone;
                    mats++;
                    rest--;
                    count--;
                    if (count == 0) {
                        no++;
                        break;
                    }
                }
            }
        }
    }
}
