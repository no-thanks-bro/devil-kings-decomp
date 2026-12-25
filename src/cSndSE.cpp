/* The sound effects: loads the sound banks into the memory of the sound chip, places the listener, sets volume and reverb. */
#include "cSndSE.h"
#include "cMemory.h"

/* In front of the headers that have strings of their own: these come first. */
const char *SndFxTypeNameTbl[cSndSE::SND_TYPE_NUM] = {
    "SND_TYPE_OFF", "SND_TYPE_ROOM", "SND_TYPE_STUDIO_A", "SND_TYPE_STUDIO_B", "SND_TYPE_STUDIO_C", "SND_TYPE_HALL"
};

#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cCamera.h"
#include "cDebug.h"
#include "cPlCtrl.h"
#include "eekernel.h"
#include "emlSystem.h"
#include "global.h"
#include "hdd.h"
#include "quaternion.h"
#include "stdio.h"

/* A size as text, in KB */
#define KB(size) Debug.ftoa((size) / 1024.0f, "0", 8, 2)

#define SOURCE_FILE "D:/muhon/prog/cSndSE.cpp"

cSndSE SndSE;

cSndSE::cSndSE()
{
    isInit = 0;
    masterVolumeRate = 60;
    userVolumeRate = 100;
    sndType[SND_TYPE_OFF] = SND_TYPE_OFF;
    sndType[SND_TYPE_ROOM] = SND_TYPE_ROOM;
    sndType[SND_TYPE_STUDIO_A] = SND_TYPE_STUDIO_A;
    sndType[SND_TYPE_STUDIO_B] = SND_TYPE_STUDIO_B;
    sndType[SND_TYPE_STUDIO_C] = SND_TYPE_STUDIO_C;
    sndType[SND_TYPE_HALL] = SND_TYPE_HALL;
    clearFxAttr(fxAttr);
}

cSndSE::~cSndSE()
{
}

void cSndSE::init()
{
    CseDmc.Init();
    spuMap.magic[0] = 'S';
    spuMap.magic[1] = 'P';
    spuMap.magic[2] = 'U';
    spuMap.magic[3] = 'M';
    spuMap.magic[4] = 'A';
    spuMap.magic[5] = 'P';
    spuMap.magic[6] = 'D';
    spuMap.magic[7] = 'T';
    spuMap.pageNum = 1;
    spuMap.field_0x0c = 0;
    for (int i = 0; i < BANK_NUM; i++)
        spuMap.bankSize[i] = 0;
    CseDmc.RegistMemMap(&spuMap);
    resetBankLoadRequest();
    updateVolumeSE();
    isInit = 1;
}

void cSndSE::main()
{
    if (isInit != 1)
        return;
    if (Flg_ck(Sys.sysFlag, SYS_STAGE)) {
        /* the listener is between the camera and the player */
        cQUATERNION q;
        VEC up;
        MTX rot;
        VEC view;
        VEC angle;
        VEC camUp;
        VEC camPos;
        VEC pos;
        MTX listener;

        cCamera *cam = &CamWork;

        copyVec(view, cam->view);
        copyVec(angle, cam->angle);
        copyVec(camUp, cam->up);
        copyVec(camPos, cam->pos);
        f32 *plPos = *PlCtrl.getPlPos();
        pos[0] = camPos[0] + (plPos[0] - camPos[0]) * (2.0f / 3.0f);
        pos[1] = camPos[1];
        pos[2] = camPos[2] + (plPos[2] - camPos[2]) * (2.0f / 3.0f);
        pos[3] = camPos[3];
        q.quaternion_set(view, angle[2]);
        q.q2m(rot);
        sceVu0ApplyMatrix(up, rot[0], camUp);
        sceVu0CameraMatrix(listener, pos, view, up);
        CseDmc.SetListener(listener);
    } else {
        MTX listener;
        cCamera *cam = &CamWork;

        copyMtx(listener, cam->worldView);
        CseDmc.SetListener(listener);
    }
    CseDmc.Server();
}

u32 cSndSE::bankLoadRequest(u32 bdFileNo, u32 phdFileNo, u32 tsbFileNo)
{
    u32 i;

    for (i = 0; i < BANK_NUM; i++) {
        if (bankData[i].bdFileNo == bdFileNo)
            return i;
    }
    for (i = 0; i < BANK_NUM; i++) {
        if (bankData[i].bdFileNo == FILE_NONE) {
            bankData[i].bdFileNo = bdFileNo;
            if (phdFileNo == FILE_PHD_NEXT)
                bankData[i].phdFileNo = bdFileNo + 1;
            else
                bankData[i].phdFileNo = phdFileNo;
            if (tsbFileNo == FILE_TSB_NEXT)
                bankData[i].tsbFileNo = bdFileNo + 2;
            else
                bankData[i].tsbFileNo = tsbFileNo;
            return i;
        }
    }
    return 0; /* no bank is free */
}

void cSndSE::resetBankLoadRequest()
{
    for (u32 i = 0; i < BANK_NUM; i++) {
        bankData[i].bdFileNo = FILE_NONE;
        bankData[i].phdFileNo = FILE_NONE;
        bankData[i].tsbFileNo = FILE_NONE;
        bankData[i].isLoaded = 0;
        spuMap.bankSize[i] = 0;
    }
    Cse.MemMapChangePage(0);
    CseDmc.Server();
}

int cSndSE::getBankNoFromBDFilecode(u32 fileNo)
{
    for (int i = 0; i < BANK_NUM; i++) {
        if (bankData[i].bdFileNo == fileNo)
            return i;
    }
    return -1;
}

void cSndSE::loadBankData(u32 bankNo, u32 bdFileNo, u8 **bd, u32 phdFileNo, u8 **phd, u32 tsbFileNo, u8 **tsb)
{
    u32 size;
    u8 *phdFile;
    u8 *tsbFile;
    u8 *bdFile;

    phdFile = (u8 *)FileReadAlloc(phdFileNo, cMemory::HEAP_SOUND, NULL);
    CseDmc.RegistPhd(bankNo, phdFile);
    if (phd != NULL)
        *phd = phdFile;

    tsbFile = (u8 *)FileReadAlloc(tsbFileNo, cMemory::HEAP_SOUND, NULL);
    CseDmc.RegistTsb(bankNo, tsbFile);
    if (tsb != NULL)
        *tsb = tsbFile;

    size = 0;
    bdFile = (u8 *)FileReadAlloc(bdFileNo, cMemory::HEAP_DEFAULT, &size);
    CseDmc.SendBd(bankNo, bdFile, size, 0);
    if (bd != NULL)
        *bd = bdFile;
    CseDmc.Server();
    spuMap.bankSize[bankNo] = size;
    Cse.MemMapChangePage(0);
}

void cSndSE::dispBankLoadInfo()
{
    f32 total = 0.0f;

    scePrintf("SEデータ読込み状況\n");
    for (u32 i = 0; i < BANK_NUM; i++) {
        f32 size = spuMap.bankSize[i];
        scePrintf("Bank[%02d][%sKB][%s][%s]\n", i, KB(size),
                  bankData[i].bdFileNo != FILE_NONE ? Filename[bankData[i].bdFileNo] : "not loaded",
                  bankData[i].isLoaded == 1 ? "load OK" : "load NG");
        total += spuMap.bankSize[i];
    }
    scePrintf("total[%sKB]\n", KB(total));
}

int cSndSE::isFinishedLoadSPU()
{
    static u64 now = 0;
    static u64 last = 0;

    now = GetTimerSystemTime();
    CseDmc.Server();
    if (now - last < 24576000) /* a sixth of a second */
        return 0;
    last = now;
    return CseDmc.GetVTransStatus(0) == 0;
}

int cSndSE::loadSoundData()
{
    static u32 bankNo = 0;
    static u32 step = 0;
    static u8 *bd = NULL;

    if (bankNo >= BANK_NUM) {
        bankNo = 0;
        step = 0;
        return 1;
    }
    BANK_DATA *bank = get_bankData(bankNo);
    if (bank->bdFileNo == FILE_NONE) {
        bankNo++;
        return 0;
    }
    if (bank->isLoaded == 1) {
        bankNo++;
        return 0;
    }
    switch (step) {
    case STEP_START:
        step++;
        bd = NULL;
        break;
    case STEP_LOAD:
        loadBankData(bankNo, bank->bdFileNo, &bd, bank->phdFileNo, NULL, bank->tsbFileNo, NULL);
        step++;
        break;
    case STEP_WAIT:
        if (isFinishedLoadSPU()) {
            get_bankData(bankNo)->isLoaded = 1;
            Memory.freeHeap(bd, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 518);
            step = STEP_START;
            bankNo++;
        }
        break;
    }
    return 0;
}

void cSndSE::seReq2D(u32 bankNo, u32 no, int kind)
{
    CseDmc.SeReq2D(bankNo, no, kind);
}

void cSndSE::seReq3D(u32 bankNo, u32 no, f32 *pos, u32 prog, u32 id1, u32 id2, int low)
{
    CseDmc.SeReq3D(bankNo, no, pos, prog, id1, id2, low);
}

void cSndSE::setMasterVolumeRateSE(int rate)
{
    masterVolumeRate = rate;
    updateVolumeSE();
}

void cSndSE::setUserVolumeRateSE(int rate)
{
    userVolumeRate = rate;
    updateVolumeSE();
}

void cSndSE::updateVolumeSE()
{
    f32 rate = (masterVolumeRate / 100.0f) * (userVolumeRate / 100.0f) + 0.0001f;

    f32 volume = rate * CCseDmc::VOLUME_MAX;

    nowVolumeRate = (int)(rate * 100.0f);
    u32 volumeInt = (u32)volume;
    CseDmc.SetMasterVolume(volumeInt);
}

SndEffectAttr cSndSE::getRoomSndFX(u16 no)
{
    return CseDmc.getStageFxTbl(no);
}

void cSndSE::setReverb(SndEffectAttr attr)
{
    CseDmc.SetReverb(&attr);
    fxAttr = attr;
}

void cSndSE::resetReverb()
{
    CseDmc.ResetReverb();
    clearFxAttr(fxAttr);
}

void cSndSE::clearFxAttr(SndEffectAttr &attr)
{
    attr.core = 0;
    attr.depth = 0;
    attr.mode = 0;
}

SndEffectAttr cSndSE::getNowSetSndFX()
{
    return fxAttr;
}

u32 cSndSE::getUseMemoryOfSPUforSndFX(u32 type)
{
    switch (type) {
    case SND_TYPE_OFF:
        return 0x80;
    case SND_TYPE_ROOM:
        return 0x26C0;
    case SND_TYPE_STUDIO_A:
        return 0x1F40;
    case SND_TYPE_STUDIO_B:
        return 0x4840;
    case SND_TYPE_STUDIO_C:
        return 0x6FE0;
    case SND_TYPE_HALL:
        return 0xADE0;
    }
    return 0;
}

void cSndSE::checkSPUMemory()
{
    u32 fxSize = getUseMemoryOfSPUforSndFX(fxAttr.mode);

    dispBankLoadInfo();
    scePrintf("SoundFX type[%d]size[%d]\n", fxAttr.mode, fxSize);

    u32 i = 0;
    u32 bankSize = 0;
    for (i = 0; i < BANK_NUM; i++)
        bankSize += spuMap.bankSize[i];
    u32 total = bankSize + fxSize;
    scePrintf("SPU Total [%d/%d]\n", total, SPU_MEMORY_SIZE);
    if (total > SPU_MEMORY_SIZE && Flg_ck(Sys.debugFlag, DBG_AUTO_LOOP)) {
        char text[256];
        sceSnprintf(text, sizeof(text) - 1, "SPU Total [%d/%d]. OVER !\n", total, SPU_MEMORY_SIZE);
        Debug.autoLoopLog(text);
    }
}

void cSndSE::setSoundMode(CSE_SD_MODE mode)
{
    CseDmc.SetSoundMode(mode);
}

u32 cSndSE::getSoundMode()
{
    return CseDmc.GetSoundMode();
}

void cSndSE::setBankVolume(u32 bankNo, int volume)
{
    mlSysSetBankVolume(bankNo, volume);
}
