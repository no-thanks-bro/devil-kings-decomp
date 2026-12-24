#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "cEvent.h"
#include "cGame.h"
#include "cObjLoad.h"
#include "cPartsMangager.h"
#include "cScroll.h"
#include "caplib.h"
#include "global.h"
#include "hdd.h"
#include "otw.h"
#include "vu1_prog.h"
#include "include_asm.h"

#define SOURCE_FILE "D:/muhon/prog/cScrSet.cpp"

#define RAD(degrees) ((degrees) * 0.017453292f)
#define PI 3.1415927f

/* Says when something is freed that did not come from this heap. */
#define DELETE_CHECKED(p, kind, line)                                   \
    {                                                                   \
        Memory.set_heapKindCheckFlag(1);                                \
        Memory.freeHeapKindCheck(p, kind, 0, SOURCE_FILE, line);        \
        Memory.set_heapKindCheckFlag(0);                                \
        delete p;                                                       \
    }

int uvsLoadTbl[SCR_STAGE_MAX] = {
    5280, -1, 5281, -1, 5282, 5283, -1, -1, 5284, -1,
    5285, 5286, -1, 5287, 5288, 5289, 5291, -1, 5290, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

f32 windState[SCR_STAGE_MAX + 1][2] = {
    { 16.0f, 1.0f }, { 26.0f, 0.8f }, { 20.0f, 0.8f }, { 11.0f, 0.6f }, { 11.5f, 0.9f },
    { 9.3f, 0.8f }, { 10.0f, 0.6f }, { 10.0f, 0.6f }, { 15.0f, 0.7f }, { 10.0f, 1.0f },
    { 15.0f, 0.7f }, { 9.8f, 0.9f }, { 10.0f, 0.7f }, { 10.0f, 1.0f }, { 6.6f, 0.8f },
    { 16.0f, 0.8f }, { 9.8f, 0.9f }, { 16.0f, 1.0f }, { 16.0f, 0.8f }, { 10.0f, 1.0f },
    { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f },
    { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f },
    { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f },
    { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f }, { 10.0f, 1.0f },
    { 10.0f, 1.0f },
};

vector<cOriginParts *> originPartsListTbl[SCR_MODEL_MAX];
PARTS_ENV_NC_TAGS envTags[2][SCR_ENV_MAX];

void cScrSet::SetUvScroll(f32 u, f32 v, int first, int last, f32 speed)
{
    int no = 0;

    for (u32 i = 0; i < uvMdlNum; i++) {
        if (uvMdl[i]) {
            if (no >= first && no <= last)
                uvMdl[i]->SetScrollUVParam(u * speed, v * speed);
            else
                uvMdl[i]->SetScrollUVParam(0.0f, 0.0f);
        }
        no++;
    }
}

void cScrSet::CalcUvScroll()
{
    for (u32 i = 0; i < uvMdlNum; i++) {
        if (uvMdl[i])
            uvMdl[i]->CalcUvScroll();
    }
}

void cScrSet::InitVector()
{
    for (int i = 0; i < SCR_MODEL_MAX; i++) {
        originPartsListTbl[i].clear();
        originPartsListTbl[i].reserve(30);
    }
}

cScrSet::cScrSet()
{
    int i;

    modelTbl = NULL;
    texture = 0;
    for (i = 0; i < ORIGIN_PARTS_MAX; i++)
        originParts[i] = NULL;
    for (i = 0; i < PARTS_TAGS_MAX; i++)
        partsTags[i] = NULL;
}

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

int cScrSet::scrSetModelLoad(u16 roomNo)
{
    motionFile = FileReadAlloc(SCR_FILE_COMMON_MOTION, cMemory::HEAP_ROOM, NULL);
    pkMtnALLOffsetToPhysicalAddress(motionFile);
    modelFile = (SCR_MODEL_FILE *)FileReadAlloc(SCR_FILE_MODEL + roomNo, cMemory::HEAP_ROOM, NULL);
    if (modelFile == NULL) {
        modelNum = 0;
        modelTbl = NULL;
        return 0;
    }
    modelNum = modelFile->num;
    modelTbl = modelFile->model;
    for (u32 i = 0; i < modelNum; i++) {
        modelTbl[i].mdb += (u32)modelFile;
        if (modelTbl[i].sequence)
            modelTbl[i].sequence += (u32)modelFile;
        if (modelTbl[i].motion)
            modelTbl[i].motion += (u32)modelFile;
    }
    texture = (int)Game.get_pRoom()->scrTex[1];
    return 1;
}

void cScrSet::SetBGFog(int on)
{
    if (farMdl[FAR_MDL_VIEW])
        farMdl[FAR_MDL_VIEW]->SetFogUse(on);
    if (farMdl[FAR_MDL_SKY])
        farMdl[FAR_MDL_SKY]->SetFogUse(on);
}

INCLUDE_ASM(scrSetModel_DataTest__7cScrSetUs);

INCLUDE_ASM(scrSetModel_DataOld__7cScrSetUs);

int cScrSet::scrSetModel_Data(u16 roomNo)
{
    return scrSetModel_DataTest(roomNo);
}

void cScrSet::scrWaitMdlInit()
{
    cScrSetMdlWait *mdl;

    for (vector<cScrSetMdl *>::iterator it = waitMdl.begin(); it != waitMdl.end(); ++it) {
        mdl = dynamic_cast<cScrSetMdlWait *>(*it);
        cMdb mdb(modelTbl[mdl->modelNo].mdb);
        mdl->setupModel_MdbT(modelTbl[mdl->modelNo].mdb, 0);
        grPartsManager->SetDrawData(mdl);
        mdl->setupModel_T32T(SCR_FILE_TEXTURE + Game.get_pRoom()->get_scr_no(), modelTbl[mdl->modelNo].mdb, texture,
            VinfoSub[VRAM_SCR].texAddr, VinfoSub[VRAM_SCR].loadClutNo, VRAM_SCR);
        mdl->PartsWorldCalc();
        mdl->Hide();
        mdl->SetScrMdlType(cScrSetMdl::TYPE_JOINTS);
        if (mdl->getMotionPtr())
            mdl->motion.init(mdl, mdl->getMotionPtr());
    }
}

void cScrSet::scrMdlSysInitStage()
{
    VEC dir = { 0.0f, 0.0f, 0.0f, 0.0f };
    MTX mat;
    SCR_UV_SCROLL_TBL *file;

    if (uvMdlNum != 0 && uvsLoadTbl[Game.get_pRoom()->get_scr_no()] != -1) {
        memset(&uvScroll, 0, sizeof(uvScroll));
        file = (SCR_UV_SCROLL_TBL *)FileReadAlloc(uvsLoadTbl[Game.get_pRoom()->get_scr_no()], cMemory::HEAP_ROOM, NULL);
        if (file) {
            uvScroll = *file;
            for (int i = 0; i < SCR_UV_SCROLL_TBL::UV_SCROLL_MAX; i++) {
                SCR_UV_SCROLL *uv = &uvScroll.data[i];
                dir[0] = 1.0f;
                dir[1] = 0.0f;
                dir[2] = 0.0f;
                dir[3] = 0.0f;
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixY(mat, mat, RAD(uv->angle));
                sceVu0ApplyMatrix(dir, mat[0], dir);
                if (i == 0) {
                    if (uv->last < uv->first)
                        break;
                    for (int j = uv->first; j <= uv->last; j++) {
                        if (uvMdl[j])
                            uvMdl[j]->SetScrollUVParam(dir[0] * uv->speed, dir[2] * uv->speed);
                    }
                } else {
                    if (uv->first == 0 && uv->last == 0)
                        break;
                    if (uv->last < uv->first)
                        break;
                    for (int j = uv->first; j <= uv->last; j++) {
                        if (uvMdl[j])
                            uvMdl[j]->SetScrollUVParam(dir[0] * uv->speed, dir[2] * uv->speed);
                    }
                }
            }
        }
    }
    wind.stagePower = windState[Game.get_pRoom()->get_scr_no()][0];
    wind.stageSpeed = windState[Game.get_pRoom()->get_scr_no()][1];
}

void cScrSet::scrMdlSysInit()
{
    for (int i = 0; i < ORIGIN_PARTS_MAX; i++) {
        originParts[i] = new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 1660) cOriginParts;
        memset(originParts[i], 0, sizeof(cOriginParts));
    }
    for (int i = 0; i < PARTS_TAGS_MAX; i++) {
        partsTags[i] = new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 1667) PARTS_TAGS;
        memset(partsTags[i], 0, sizeof(PARTS_TAGS));
    }
    field_0xaf0 = 0;
    field_0xae8 = 0;
    field_0xaec = 0;
    uvU = 0.0f;
    uvV = 0.0f;
    farMdlDisp = 1;
    field_0xaf8 = 1.4f;
    clipDist = 350.0f;
}

void cScrSet::scrMdlSysRelease()
{
    for (int i = 0; i < ORIGIN_PARTS_MAX; i++)
        DELETE_CHECKED(originParts[i], cMemory::HEAP_ROOM, 1695);
    for (int i = 0; i < PARTS_TAGS_MAX; i++)
        DELETE_CHECKED(partsTags[i], cMemory::HEAP_ROOM, 1701);
    InitVector();
}

cScrSetMdl *cScrSet::createScrSet()
{
    return new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 1857) cScrSetMdl;
}

cScrSetMdlWait *cScrSet::createScrSetWait()
{
    return new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 1871) cScrSetMdlWait;
}

cScrSetMdlST *cScrSet::createScrSetSt()
{
    return new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 1885) cScrSetMdlST;
}

void cScrSet::ReqWind()
{
    SCR_WIND *w = &wind;

    w->state = SCR_WIND::STATE_GUST_START;
    w->field_0x4c = 3.5f;
    w->power = wind.stagePower * 1.6f;
    w->speed = (int)(wind.stageSpeed * 4.0f);
    w->step = 1.0f;
    w->phase = 0;
    w->count = 0;
    w->dir[0] = 1.0f;
    w->dir[1] = 0.0f;
    w->dir[2] = 0.0f;
    w->dir[3] = 1.0f;
}

void cScrSet::MoveWind()
{
    SCR_WIND *w = &wind;
    f32 angle = w->step * w->phase;

    switch (w->state) {
    case SCR_WIND::STATE_START:
        w->now[0] = 0.0f;
    case SCR_WIND::STATE_NORMAL:
        w->power = wind.stagePower * 1.6f * 0.125f;
        w->speed = (int)((int)(wind.stageSpeed * 4.0f) * 0.75f);
        w->step = 1.0f;
        w->dir[0] = 1.0f;
        w->dir[1] = 0.0f;
        w->dir[2] = 0.0f;
        w->dir[3] = 1.0f;
        w->now[0] = w->dir[0] * w->power * sinf(RAD(angle));
        w->phase += w->speed;
        if (angle > 360.0f)
            w->phase = 0;
        break;
    case SCR_WIND::STATE_GUST_START:
        w->now[0] = w->dir[0] * (w->power * sinf(RAD(angle)));
        w->phase += w->speed;
        if (angle >= 90.0f) {
            w->base[0] = w->now[0];
            w->phase = 180;
            w->power = wind.stagePower * 1.6f * 0.125f;
            w->speed = (int)(wind.stageSpeed * 4.0f) * 4;
            w->state = SCR_WIND::STATE_GUST;
        }
        break;
    case SCR_WIND::STATE_GUST:
        w->now[0] = w->dir[0] * w->power * sinf(RAD(angle)) + w->base[0];
        w->phase += w->speed;
        if (angle > 360.0f) {
            w->power *= 0.8f;
            w->phase = 0;
            w->count++;
            if (w->count == 5) {
                w->phase = 90;
                w->power = wind.stagePower * 1.6f;
                w->speed = (int)((int)(wind.stageSpeed * 4.0f) * 0.25f);
                w->state = SCR_WIND::STATE_GUST_END;
            }
        }
        break;
    case SCR_WIND::STATE_GUST_END:
        w->now[0] = w->dir[0] * (w->power * sinf(RAD(angle)));
        w->phase += w->speed;
        if (angle > 180.0f)
            w->state = SCR_WIND::STATE_NORMAL;
        break;
    }
}

INCLUDE_ASM(scrMdlTagSetMdl__7cScrSetP10cScrSetMdliUl);

INCLUDE_ASM(scrMdlTagSetMdlTest__7cScrSetP10cScrSetMdliUl);

INCLUDE_ASM(scrMdlTagSetMdlST__7cScrSetP10cScrSetMdliUlff);

INCLUDE_ASM(scrMdlTagSetMdlSTTest__7cScrSetP10cScrSetMdliUlff);

void cScrSet::scrMdlTransMdl(cScrSetMdl *mdl)
{
    int num = mdl->GetNumOriginParts();
    u32 bufferNo = Sys.bufferNo;

    for (int i = 0; i < num; i++) {
        cOriginParts *parts = mdl->GetOriginPartsPointer(i);
        if (parts->field_0x17c == 1) {
            PARTS_TAGS *tags = mdl->cObj::GetPartsTagPointer(i);
            if (mdl->otZ != cObj::OTZ_ALPHA)
                cOtw_tag.set_ot0((u32 *)&tags->trans[bufferNo], (u32 *)&tags->trans[bufferNo].tag[5], mdl->otZ);
            else
                cOtw_tag.set_fil_ot((u32 *)&tags->trans[bufferNo], (u32 *)&tags->trans[bufferNo].tag[5], 6);
        }
    }
    mdl->Hide();
}

void cScrSet::scrMdlTransMdlTest(cScrSetMdl *mdl)
{
    u32 bufferNo = Sys.bufferNo;
    cOriginParts *parts = mdl->GetOriginPartsPointer(0);

    if (parts->field_0x17c == 1) {
        PARTS_TAGS *tags = mdl->cObj::GetPartsTagPointer(0);
        if (mdl->otZ != cObj::OTZ_ALPHA)
            cOtw_tag.set_ot0((u32 *)&tags->trans[bufferNo], (u32 *)&tags->trans[bufferNo].tag[5], mdl->otZ);
        else
            cOtw_tag.set_fil_ot((u32 *)&tags->trans[bufferNo], (u32 *)&tags->trans[bufferNo].tag[5], 6);
    }
}

INCLUDE_ASM(scrMdlTagSet__7cScrSet);

void cScrSet::scrMdlTagSetTest()
{
    VEC pos;
    cScrSetMdl *mdl;
    int x;
    int z;
    f32 rotSpeed;

    if (!Flg_ck(Sys.stopFlag, STOP_BG))
        MoveWind();
    copyVec(pos, CamWork.get_pos());
    x = (int)(pos[0] / 200.0f);
    z = (int)(pos[2] / 200.0f);
    if (!Flg_ck(Sys.stopFlag, STOP_BG))
        CalcUvScroll();
    envNo = 0;
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        int no = g_rScr->GetDrawBlockIndexByIndex(i, x, z);
        if (no >= 0) {
            for (mdl = block.first[no]; mdl; mdl = mdl->next) {
                if (!mdl->forcedHide && mdl->CheckClipViewVolume(mdl->pos, 20.5f))
                    mdl->inSight = 1;
                else
                    mdl->inSight = 0;
                if (mdl->inSight) {
                    if (mdl->flag & cScrSetMdl::FLAG_JOINTS) {
                        if (!Flg_ck(Sys.stopFlag, STOP_SCENARIO)) {
                            if (mdl->state & cObj::OBJ_SIGNAL)
                                mdl->PartsWorldCalc();
                        } else {
                            if (mdl->state & cObj::OBJ_SIGNAL)
                                mdl->PauseProcessing();
                        }
                        if (!Event.playing)
                            mdl->CameraHitAlphaMove();
                        else
                            mdl->ResetAlpha();
                        EmCtrl.emArrayPushBack(mdl);
                    } else {
                        if (!Event.playing)
                            mdl->CameraHitAlphaMove();
                        else
                            mdl->ResetAlpha();
                        mdl->scrMdlTagSetMdlTest(this, mdl, 1, uvU, uvV);
                        mdl->CalcOtZ();
                    }
                } else {
                    mdl->Hide();
                    mdl->CameraHitAlphaReset();
                }
            }
        }
    }

    /* how fast the sky turns in each stage */
    f32 skySpeed[20] = {
        0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f,
        0.0003f, 0.0003f, 0.0003f, 0.00015f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f,
    };
    if (Game.get_pRoom()->get_scr_no() >= 20)
        rotSpeed = 0.0003f;
    else
        rotSpeed = skySpeed[Game.get_pRoom()->get_scr_no()];
    mdl = farMdl[FAR_MDL_VIEW];
    if (mdl) {
        if (!Flg_ck(Sys.stopFlag, STOP_BG)) {
            mdl->pos[0] = pos[0];
            mdl->pos[2] = pos[2];
            mdl->pos[3] = pos[3];
            f32 (*mat)[4] = mdl->getWMat2();
            mat[3][0] = pos[0];
            mat[3][2] = pos[2];
            mat[3][3] = pos[3];
        }
        mdl->CalcOtZ();
        mdl->scrMdlTagSetMdlTest(this, mdl, 0, 0.0f, 0.0f);
    }
    mdl = farMdl[FAR_MDL_SKY];
    if (mdl) {
        if (!Flg_ck(Sys.stopFlag, STOP_BG)) {
            mdl->pos[0] = pos[0];
            mdl->pos[2] = pos[2];
            mdl->pos[3] = pos[3];
            f32 (*mat)[4] = mdl->getWMat2();
            mat[3][0] = pos[0];
            mat[3][2] = pos[2];
            mat[3][3] = pos[3];
            mdl->ang[1] += rotSpeed;
            mdl->ang[1] = Adjust_theta(mdl->ang[1]);
            if (mdl->ang[1] >= PI * 2.0f)
                mdl->ang[1] = 0.0f;
        }
        mdl->PartsWorldCalc();
        mdl->CalcOtZ();
        mdl->scrMdlTagSetMdlTest(this, mdl, 0, 0.0f, 0.0f);
    }
}

void cScrSet::scrMdlTrans()
{
    VEC pos;
    cScrSetMdl *mdl;
    int x;
    int z;

    if (farMdlDisp) {
        mdl = farMdl[FAR_MDL_VIEW];
        if (mdl) {
            mdl->otZ = cObj::OTZ_MAX;
            scrMdlTransMdl(mdl);
        }
        mdl = farMdl[FAR_MDL_SKY];
        if (mdl) {
            mdl->otZ = cObj::OTZ_MAX;
            scrMdlTransMdl(mdl);
        }
    }
    copyVec(pos, CamWork.get_pos());
    x = (int)(pos[0] / 200.0f);
    z = (int)(pos[2] / 200.0f);
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        int no = g_rScr->GetDrawBlockIndexByIndex(i, x, z);
        if (no >= 0) {
            for (mdl = block.first[no]; mdl; mdl = mdl->next) {
                if (mdl->isShow() == true)
                    scrMdlTransMdl(mdl);
            }
        }
    }
    cOriginParts::ReturnSObjPrimMemoryScrObj();
}

void cScrSet::scrMdlTransTest()
{
    VEC pos;
    cScrSetMdl *mdl;
    int x;
    int z;

    if (farMdlDisp) {
        mdl = farMdl[FAR_MDL_VIEW];
        if (mdl) {
            mdl->otZ = cObj::OTZ_MAX;
            scrMdlTransMdlTest(mdl);
        }
        mdl = farMdl[FAR_MDL_SKY];
        if (mdl) {
            mdl->otZ = cObj::OTZ_MAX;
            scrMdlTransMdlTest(mdl);
        }
    }
    copyVec(pos, CamWork.get_pos());
    x = (int)(pos[0] / 200.0f);
    z = (int)(pos[2] / 200.0f);
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        int no = g_rScr->GetDrawBlockIndexByIndex(i, x, z);
        if (no >= 0) {
            for (mdl = block.first[no]; mdl; mdl = mdl->next) {
                if (mdl->isShow() == true)
                    scrMdlTransMdlTest(mdl);
            }
        }
    }
    cOriginParts::ReturnSObjPrimMemoryScrObj();
}

void cScrSet::scrMdlTrans(u32 no)
{
    for (cScrSetMdl *mdl = block.first[no]; mdl; mdl = mdl->next)
        mdl->Hide();
}

void cScrSet::scrMdlWorkRelease(u32 no)
{
    cScrSetMdl *mdl;
    cScrSetMdl *next;

    for (mdl = block.first[no]; mdl; mdl = next) {
        next = mdl->next;
        DELETE_CHECKED(mdl, cMemory::HEAP_ROOM, 3008);
    }
}

void cScrSet::scrMdlTagRelease()
{
    for (u32 i = 0; i < block.getNum(); i++)
        scrMdlWorkRelease(i);
    for (u32 i = 0; i < FAR_MDL_MAX; i++) {
        if (farMdl[i]) {
            DELETE_CHECKED(farMdl[i], cMemory::HEAP_ROOM, 3025);
        }
        farMdl[i] = NULL;
    }
    Memory.freeHeap(modelFile, cMemory::HEAP_ROOM, 0, SOURCE_FILE, 3031);
    if (motionFile)
        Memory.freeHeap(motionFile, cMemory::HEAP_ROOM, 0, SOURCE_FILE, 3033);
    block.release();
    scrMdlSysRelease();
}

void cScrSet::SetDMATags(PARTS_TAGS *tags, cOriginParts *parts)
{
    SetGlobalMatrix2DMA(tags->matrix[Sys.bufferNo], &tags->trans[Sys.bufferNo]);
    parts->InitDMATag(tags, Vu1_sc_vc_type0, Vu1_sc_vc_type0_e, Vu1_sc_vc_type1, Vu1_sc_vc_type1_e, 0);
}

void cScrSet::PrepareTrans(cObj *obj, cOriginParts *parts, PARTS_TAGS *tags)
{
    parts->PrepareTransScrollBlock(obj, (G_MATS_SCROLL *)(tags->matrix[Sys.bufferNo] + 1));
}

void cScrSet::PrepareTransST(cObj *obj, cOriginParts *parts, PARTS_TAGS *tags, f32 u, f32 v)
{
    parts->PrepareTransScrollBlockST(obj, (G_MATS_SCROLL *)(tags->matrix[Sys.bufferNo] + 1), u, v);
}

/* The first tag sends the packet with the matrices, the second one goes on behind itself. */
void cScrSet::SetGlobalMatrix2DMA(QWORD *packet, PARTS_TRANS_TAGS *tags)
{
    tags->tag[0].d[0] = (u64)((u32)packet & 0x0FFFFFFF) << 32 | 0x30000017; /* ref, 23 quadwords */
    tags->tag[0].w[2] = 0;
    tags->tag[0].w[3] = 0;
    packet->w[0] = 0;
    packet->w[1] = 0;
    packet->w[2] = 0x01000404; /* stcycl */
    packet->w[3] = 0x6C160000; /* unpack v4_32, 22 quadwords to address 0 */
    tags->tag[1].d[0] = 0x10000000; /* cnt */
    tags->tag[1].w[2] = 0;
    tags->tag[1].w[3] = 0;
}

void cScrSet::setArray(cScrSetMdl *mdl)
{
    cBlock<cScrSetMdl> *b = &block;
    int z = (int)(mdl->pos[2] / b->size);
    int x = (int)(mdl->pos[0] / b->size);
    cScrSetMdl *tail = b->last[z * b->numX + x];

    if (tail) {
        tail->next = mdl;
        mdl->prev = tail;
        b->last[z * b->numX + x] = mdl;
        mdl->next = NULL;
    } else {
        b->first[z * b->numX + x] = mdl;
        b->last[z * b->numX + x] = mdl;
        mdl->next = NULL;
        mdl->prev = NULL;
    }
}
