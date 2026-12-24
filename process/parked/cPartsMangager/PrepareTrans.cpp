/* PrepareTrans__13cPartsManager, 4,496 bytes, 99.11%: one pair of registers in the third loop over the parts is left.
   Put GetRefMeshNo() into cOriginParts (cOriginParts.h): u8 GetRefMeshNo() { return refMeshNo; }
   Stuck: in the loop "if (numDraw[i] && originParts[i]->drawSwitch)" the game gives $s1 to the address of numDraw[i] and $s2 to i, here it is the other
   way round (in the fourth loop, the transparent ones, it is right). Priorities here (lreg.py --flags -O2): i 0.825 (11 uses, length 40), the address 0.500 (6, 24).
   It turns when i has two uses less (7: 0.350) or the address one or two more. The i of the first loop of SetOT has the same fault: it also needs two uses less (13 to 9).
   So look for one cause in both functions: something in the loop over the parts that are not transparent.
   What is known: inst = drawList[i][0] in front of the loop is real (i * 0x78 is worked out there). The table of gcse must have 545 to 551 places (1,083 to 1,098
   instructions): SetMatrixPointers() with a reference gives 17 of them, a u8 getter 4 (GetRefMeshNo, one for numRefWeight does the same); both are guesses of that size.
   Excluded: which variables of the two last loops are shared (256 forms: all shared is best), the order of the statements behind getNumRefBone() (numInst first is right),
   i alive behind the loop (asm probes: 88 to 98%), i shared with one of the loops in front, helpers with a reference for tagNo, num, no, rest, count, the head of the packet. */
/* The places of a model's four matrices. */
static inline void SetMatrixPointers(cObj *obj, int &matNo)
{
    obj->worldScreenMat = GetSpramMat(matNo++);
    obj->worldClipMat = GetSpramMat(matNo++);
    obj->lightColorMat = GetSpramMat(matNo++);
    obj->lightDirMat = GetSpramMat(matNo++);
}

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
        SetMatrixPointers(obj, matNo);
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
        SetMatrixPointers(obj, matNo);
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
            refMeshNo = originParts[i]->GetRefMeshNo();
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
            u8 refMeshNo = originParts[i]->GetRefMeshNo();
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
            numInst = numInstTbl[numBone - 1];
            matOfs = ctbl[numBone - 1].matOfs;
            numTag = originParts[i]->numPartsTag;
            cInstanceParts *inst = drawList[i][0];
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
                    inst = drawList[i][no]; inst->PrepareTrans(boneMat, mats);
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
            numInst = numInstTbl[numBone - 1];
            matOfs = ctbl[numBone - 1].matOfs;
            numTag = originParts[i]->numPartsTagAlpha;
            cInstanceParts *inst = drawListAlpha[i][0];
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
                    inst = drawListAlpha[i][no]; inst->PrepareTrans(boneMat, mats);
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
