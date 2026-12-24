#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cEffSys.h"
#include "cEffEfm.h"
#include "cEffEmi.h"
#include "cEffEsp.h"
#include "cEffLine.h"
#include "cEffPar.h"
#include "cEffSrp.h"
#include "cFilter.h"
#include "cGame.h"
#include "cMemory.h"
#include "cObjLoad.h"
#include "cPartsMangager.h"
#include "cRoom.h"
#include "cVram.h"
#include "global.h"
#include "hdd.h"
#include "include_asm.h"
#include "libc.h"
#include "libgs.h"
#include "otw.h"
#include "stdio.h"

#define SOURCE_FILE "D:/muhon/prog/cEffSys.cpp"

/* The memory of all effects of one kind. */
template <class T, int NUM>
struct EFF_WORK
{
    T work[NUM];
};

u32 cEFF_SYSTEM::plLefEffCall(u32 part, u32 floorFlag)
{
    if (floorFlag & 0x1)
        return PlLegEffTbl[0].no[part];
    if (floorFlag & 0x2)
        return PlLegEffTbl[1].no[part];
    if (floorFlag & 0x4)
        return PlLegEffTbl[2].no[part];
    if (floorFlag & 0x8)
        return PlLegEffTbl[3].no[part];
    if (floorFlag & 0x10)
        return PlLegEffTbl[4].no[part];
    if (floorFlag & 0x20)
        return PlLegEffTbl[5].no[part];
    if (floorFlag & 0x40)
        return PlLegEffTbl[6].no[part];
    if (floorFlag & 0x80)
        return PlLegEffTbl[7].no[part];
    if (floorFlag & 0x100)
        return PlLegEffTbl[8].no[part];
    if (floorFlag & 0x200)
        return PlLegEffTbl[9].no[part];
    return EFF_NONE;
}

u32 cEFF_SYSTEM::emLefEffCall(u32 part, u32 floorFlag)
{
    if (floorFlag & 0x1)
        return EmLegEffTbl[0].no[part];
    if (floorFlag & 0x2)
        return EmLegEffTbl[1].no[part];
    if (floorFlag & 0x4)
        return EmLegEffTbl[2].no[part];
    if (floorFlag & 0x8)
        return EmLegEffTbl[3].no[part];
    if (floorFlag & 0x10)
        return EmLegEffTbl[4].no[part];
    if (floorFlag & 0x20)
        return EmLegEffTbl[5].no[part];
    if (floorFlag & 0x40)
        return EmLegEffTbl[6].no[part];
    if (floorFlag & 0x80)
        return EmLegEffTbl[7].no[part];
    if (floorFlag & 0x100)
        return EmLegEffTbl[8].no[part];
    if (floorFlag & 0x200)
        return EmLegEffTbl[9].no[part];
    return EFF_NONE;
}

void cEFF_SYSTEM::efm_load()
{
    efmMdlNum = sizeof(efm_mdl_tbl) / sizeof(efm_mdl_tbl[0]);
    for (int i = 0; i < efmMdlNum; i++)
        ObjLoad.mdbLoad(efm_mdl_tbl[i].mdbNo);
    efmMdlTbl = efm_mdl_tbl;
}

void cEFF_SYSTEM::effCoreTexFree()
{
    if (texFile)
        Memory.freeHeap(texFile, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 330);
}

INCLUDE_ASM(efmTexFree__11cEFF_SYSTEM);

void cEFF_SYSTEM::initGame()
{
    emiFileNum = 0;
    for (int i = 0; i < EMI_FILE_MAX; i++) {
        emiFile[i].data = NULL;
        emiFile[i].fileNo = EMI_FILE_NONE;
    }
    if (Game.roomPart.room < 18) {
        EmLegEffTbl[2].no[0] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].em.no[0];
        EmLegEffTbl[2].no[1] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].em.no[1];
        EmLegEffTbl[2].no[2] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].em.no[2];
        PlLegEffTbl[2].no[0] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].pl.no[0];
        PlLegEffTbl[2].no[1] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].pl.no[1];
        PlLegEffTbl[2].no[2] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].pl.no[2];
    }
    efm_load();

    esp = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 540) EFF_WORK<cEFF_ESP, ESP_MAX>)->work;
    srp = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 541) EFF_WORK<cEFF_SRP, SRP_MAX>)->work;
    line = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 542) EFF_WORK<cEFF_LINE, LINE_MAX>)->work;
    emi = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 543) EFF_WORK<cEFF_EMI, EMI_MAX>)->work;
    par = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 544) EFF_WORK<cEFF_PAR, PAR_MAX>)->work;
    efm = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 545) EFF_WORK<cEFF_EFM, EFM_MAX>)->work;
    light = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 546) EFF_WORK<cEFF_LIGHT, LIGHT_MAX>)->work;
    blur = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 547) EFF_WORK<cEFF_BLUR, BLUR_MAX>)->work;
    anmTbl = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 550) EFF_WORK<ANM_TBL, ANM_MAX>)->work;
    emiTbl = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 551) EFF_WORK<EMI_TBL, EMI_TBL_MAX>)->work;
    init_room_jump();

    texNo = VinfoSub[VRAM_EFF].texNo;
    clutNo = VinfoSub[VRAM_EFF].loadClutNo;
    texAddr = VinfoSub[VRAM_EFF].texAddr;
    texFile = (u8 *)FileReadAlloc(FILE_EFF_CORE_TEX, cMemory::HEAP_DEFAULT, NULL);
    if (texFile)
        vram_set(FILE_EFF_CORE_TEX, texFile, 0);
    effect_sys.effCoreTexFree();
    anmFile = (u8 *)FileReadAlloc(FILE_EFF_CORE_ANM, cMemory::HEAP_EFFECT, NULL);
    if (anmFile)
        anm_set(anmFile, 0);

    loadEmiData(FILE_EMI_COMMON);
    loadEmiData(FILE_EMI_ROOM + Game.get_pRoom()->get_scr_no());
    if (Game.get_pRoom()->get_scr_no() == 18) {
        loadEmiData(FILE_EMI_ROOM + 15);
        loadEmiData(FILE_EMI_ROOM - 1);
    }
    if (Game.get_pRoom()->get_scr_no() < 32)
        farClip = far_clip_tbl[Game.get_pRoom()->get_scr_no()];
    else
        farClip = 450.0f;
}

void cEFF_SYSTEM::initIdEffect()
{
    emiFileNum = 0;
    for (int i = 0; i < EMI_FILE_MAX; i++) {
        emiFile[i].data = NULL;
        emiFile[i].fileNo = EMI_FILE_NONE;
    }

    esp = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 663) EFF_WORK<cEFF_ESP, ESP_MAX>)->work;
    srp = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 664) EFF_WORK<cEFF_SRP, SRP_MAX>)->work;
    line = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 665) EFF_WORK<cEFF_LINE, LINE_MAX>)->work;
    emi = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 666) EFF_WORK<cEFF_EMI, EMI_MAX>)->work;
    par = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 667) EFF_WORK<cEFF_PAR, PAR_MAX>)->work;
    efm = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 668) EFF_WORK<cEFF_EFM, EFM_MAX>)->work;
    light = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 669) EFF_WORK<cEFF_LIGHT, LIGHT_MAX>)->work;
    blur = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 670) EFF_WORK<cEFF_BLUR, BLUR_MAX>)->work;
    anmTbl = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 673) EFF_WORK<ANM_TBL, ANM_MAX>)->work;
    emiTbl = (new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 674) EFF_WORK<EMI_TBL, EMI_TBL_MAX>)->work;
    init_room_jump();

    texNo = VinfoSub[VRAM_EFF].texNo;
    clutNo = VinfoSub[VRAM_EFF].loadClutNo;
    texAddr = VinfoSub[VRAM_EFF].texAddr;
    texFile = (u8 *)FileReadAlloc(FILE_EFF_CORE_TEX, cMemory::HEAP_DEFAULT, NULL);
    if (texFile)
        vram_set(FILE_EFF_CORE_TEX, texFile, 0);
    effect_sys.effCoreTexFree();
    anmFile = (u8 *)FileReadAlloc(FILE_EFF_CORE_ANM, cMemory::HEAP_EFFECT, NULL);
    if (anmFile)
        anm_set(anmFile, 0);

    emiFile[emiFileNum].data = (u8 *)FileReadAlloc(FILE_EMI_ID, cMemory::HEAP_EFFECT, NULL);
    emiFile[emiFileNum].fileNo = FILE_EMI_ID;
    if (emiFile[emiFileNum].data) {
        emitter_set(emiFile[emiFileNum].data, 0);
        emiFileNum++;
    }
}

void cEFF_SYSTEM::loadEmiData(u32 fileNo)
{
    for (u32 i = 0; i < emiFileNum; i++) {
        if (emiFile[i].fileNo == fileNo)
            return;
    }
    emiFile[emiFileNum].fileNo = fileNo;
    emiFileNum++;
}

void cEFF_SYSTEM::allLoadEmiData()
{
    for (u32 i = 0; i < emiFileNum; i++) {
        if (!canReadAlloc(emiFile[i].fileNo, cMemory::HEAP_EFFECT, NULL)) {
            scePrintf("CAN NOT READ [%s]\n", Filename[emiFile[i].fileNo]);
            return;
        }
        emiFile[i].data = (u8 *)FileReadAlloc(emiFile[i].fileNo, cMemory::HEAP_EFFECT, NULL);
        if (emiFile[i].data)
            emitter_set(emiFile[i].data, 0);
    }
}

int cEFF_SYSTEM::getWorkSize()
{
    return 0xF1844; /* GUESS: this object and its effects in an older form; nothing asks for it */
}

void cEFF_SYSTEM::init_room_jump()
{
    initEspList();
    initSrpList();
    initEmiList();
    initLineList();
    initParList();
    initEfmList();
    initLightList();
    initBlurList();
}

void cEFF_SYSTEM::clear_data()
{
    eff_all_del();
    filter_sys.BlurEffEnd();
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_EFM *p = efmList[i].getFirst(); p; p = p->next)
            p->end();
    }
    memset(&anmTbl, 0, sizeof(anmTbl));
    memset(&emiTbl, 0, sizeof(emiTbl));
}

void cEFF_SYSTEM::clear_data_id()
{
    eff_all_del();
    filter_sys.BlurEffEnd();
    memset(&anmTbl, 0, sizeof(anmTbl));
    memset(&emiTbl, 0, sizeof(emiTbl));
}

void cEFF_SYSTEM::vram_set(int fileNo, u8 *file, u32 flag)
{
    if (flag == 0) {
        cVram_work.Mem2vram_addr_id(fileNo, (u32 *)file, classVRAM::VRAM_SEND_1, texAddr, clutNo, VRAM_EFF, 0);
        texAddr += Vinfo[texNo].size;
    }
}

void cEFF_SYSTEM::anm_set(u8 *file, u32)
{
    u8 *top = file;
    u32 num = ((ANM_FILE *)file)->num;
    file += sizeof(u16) * 2;
    u8 oldTexNo = 0;
    u32 page = 0;
    u8 no = texNo;

    ANM_TBL *anm;
    for (u32 i = 0; i < num; i++, file += sizeof(ANM_FILE_ENTRY)) {
        u16 anmNo = ((ANM_FILE_ENTRY *)file)->no;
        anm = &anmTbl[anmNo];
        ANM_HEAD *head = (ANM_HEAD *)((((ANM_FILE_ENTRY *)file)->ofsLow | ((ANM_FILE_ENTRY *)file)->ofsHigh << 16) + (u32)top);

        anm->use = 1;
        anm->no = anmNo;
        anm->pat = (ANM_PAT *)(head + 1);
        anm->head = head;
        if (oldTexNo != head->texNo) {
            oldTexNo = head->texNo;
            if (page != 0) {
                page = 0;
                clutNo++;
            }
        }
        no = texNo + anm->head->texNo;
        anm->texNo = no;
        anm->clutNo = clutNo;
        anm->texAddr = ((sceGsTex0 *)&Vinfo[anm->texNo].tex0)->TBP0;
        if (anm->head->flag & ANM_CLUT_256) {
            anm->clutAddr = Get_clut_addr(VRAM_EFF, anm->clutNo);
            clutNo += anm->head->clutNum;
        } else {
            anm->clutPage = page;
            anm->clutAddr = Get_clut_addr16(VRAM_EFF, anm->clutNo, anm->clutPage);
            page += anm->head->clutNum;
            if (page >> 2) {
                page -= 4;
                clutNo++;
            }
        }
    }
    texNo = no;

    /* The last entry has no file: one picture, nearly the whole texture. */
    static ANM_HEAD dummyHead;
    static ANM_PAT dummyPat;
    dummyHead.flag = 1;
    dummyHead.patNum = 1;
    dummyHead.width = 1.0f;
    dummyHead.height = 1.0f;
    dummyPat.uv[0] = 0.05f;
    dummyPat.uv[1] = 0.05f;
    dummyPat.uv[2] = 0.95f;
    dummyPat.uv[3] = 0.95f;
    anm = &anmTbl[ANM_NONE];
    anm->no = ANM_NONE;
    anm->use = 1;
    anm->head = &dummyHead;
    anm->pat = &dummyPat;
    anmTbl[ANM_NONE - 1].use = 1;
}

void cEFF_SYSTEM::emitter_set(u8 *file, u32)
{
    EMI_FILE *emiFile = (EMI_FILE *)file;

    u32 num = emiFile->num;
    u32 *ofs = emiFile->ofs;

    for (u32 i = 0; i < num; i++) {
        EMI_HEAD *head = (EMI_HEAD *)(file + *ofs++);
        EMI_TBL *emi = &emiTbl[head->no];

        emi->data = head;
        emi->no = head->no;
        emi->use = 1;
    }
}

void cEFF_SYSTEM::eff_trans()
{
    u32 i;
    u8 *parPkt = parPacket[(u8)Sys.bufferNo];

    for (i = 0; i < GROUP_MAX; i++) {
        for (cEFF_LINE *p = lineList[i].getFirst(); p; p = p->next) {
            if (p->packetSize[Sys.bufferNo]) {
                if (effect_sys.emiTbl[p->no].data->flag & EMI_FILTER)
                    cOtw_tag.set_fil_ot((u32 *)&p->tagPtr->packet[Sys.bufferNo], (u32 *)&p->tagPtr->packet[Sys.bufferNo], OT_FILTER_NUM - 1);
                else
                    cOtw_tag.set_ot0((u32 *)&p->tagPtr->packet[Sys.bufferNo], (u32 *)&p->tagPtr->packet[Sys.bufferNo], p->otPri[Sys.bufferNo] + 1);
            }
        }
    }
    for (i = 0; i < GROUP_MAX; i++) {
        for (cEFF_SRP *p = srpList[i].getFirst(); p; p = p->next) {
            if (p->packetSize[Sys.bufferNo]) {
                EMI_HEAD *head = effect_sys.emiTbl[p->no].data;

                switch (p->tagKind) {
                case cEFF_SRP::TAG_SRP:
                    if (head->flag & EMI_FILTER)
                        cOtw_tag.set_fil_ot((u32 *)&p->srpTag->packet[Sys.bufferNo], (u32 *)&p->srpTag->packet[Sys.bufferNo], OT_FILTER_NUM - 1);
                    else
                        cOtw_tag.set_ot0((u32 *)&p->srpTag->packet[Sys.bufferNo], (u32 *)&p->srpTag->packet[Sys.bufferNo], p->otPri[Sys.bufferNo] + 1);
                    break;
                case cEFF_SRP::TAG_TND: {
                    EFF_TND_TAG *tag = p->tndTag;

                    if (head->flag & EMI_FILTER)
                        cOtw_tag.set_fil_ot((u32 *)&tag->packet[Sys.bufferNo], (u32 *)&tag->packet[Sys.bufferNo], OT_FILTER_NUM - 1);
                    else
                        cOtw_tag.set_ot0((u32 *)&tag->packet[Sys.bufferNo], (u32 *)&tag->packet[Sys.bufferNo], p->otPri[Sys.bufferNo] + 1);
                    break;
                }
                }
            }
        }
    }
    for (i = 0; i < GROUP_MAX; i++) {
        for (cEFF_ESP *p = espList[i].getFirst(); p; p = p->next) {
            if (p->packetSize[Sys.bufferNo]) {
                EMI_HEAD *head = effect_sys.emiTbl[p->no].data;

                if (p->getCoreFlg() & EFF_CORE_ID)
                    cOtw_tag.set_ot_id((u32 *)&p->getTagPtr()->packet[Sys.bufferNo], (u32 *)&p->getTagPtr()->packet[Sys.bufferNo], p->otPri[Sys.bufferNo]);
                else if (head->flag & EMI_FILTER)
                    cOtw_tag.set_fil_ot((u32 *)&p->getTagPtr()->packet[Sys.bufferNo], (u32 *)&p->getTagPtr()->packet[Sys.bufferNo], OT_FILTER_NUM - 1);
                else
                    cOtw_tag.set_ot0((u32 *)&p->getTagPtr()->packet[Sys.bufferNo], (u32 *)&p->getTagPtr()->packet[Sys.bufferNo], p->otPri[Sys.bufferNo] + 1);
            }
        }
    }
    for (i = 0; i < GROUP_MAX; i++) {
        for (cEFF_PAR *p = parList[i].getFirst(); p; p = p->next) {
            if (p->packetSize[Sys.bufferNo]) {
                if (effect_sys.emiTbl[p->no].data->flag & EMI_FILTER)
                    cOtw_tag.set_fil_ot((u32 *)parPkt, (u32 *)parPkt, OT_FILTER_NUM - 1);
                else
                    cOtw_tag.set_ot0((u32 *)parPkt, (u32 *)parPkt, p->otPri[Sys.bufferNo] + 1);
                parPkt += p->packetSize[Sys.bufferNo];
            }
        }
    }
}

void cEFF_SYSTEM::eff_tag_set()
{
    u32 i;
    u8 *packet = parPacket[(u8)Sys.bufferNo];
    u8 *end = packet + PAR_PACKET_SIZE - 4;

    for (i = 0; i < GROUP_MAX; i++) {
        cEFF_LINE *p = lineList[i].getFirst();

        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00_DISP)) {
            for (; p; p = p->next) {
                p->packetSize[Sys.bufferNo] = 0;
                p->draw((u32 *)packet, (u32 *)end);
            }
        } else {
            for (; p; p = p->next)
                p->packetSize[Sys.bufferNo] = 0;
        }
    }
    for (i = 0; i < GROUP_MAX; i++) {
        cEFF_SRP *p = srpList[i].getFirst();

        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00_DISP)) {
            for (; p; p = p->next) {
                p->packetSize[Sys.bufferNo] = 0;
                p->draw((u32 *)packet, (u32 *)end);
            }
        } else {
            for (; p; p = p->next)
                p->packetSize[Sys.bufferNo] = 0;
        }
    }
    for (i = 0; i < GROUP_MAX; i++) {
        cEFF_ESP *p = espList[i].getFirst();

        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00_DISP)) {
            for (; p; p = p->next) {
                p->packetSize[Sys.bufferNo] = 0;
                p->draw((u32 *)packet, (u32 *)end);
            }
        } else {
            for (; p; p = p->next)
                p->packetSize[Sys.bufferNo] = 0;
        }
    }
    for (i = 0; i < GROUP_MAX; i++) {
        cEFF_PAR *p = parList[i].getFirst();

        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00_DISP)) {
            for (; p; p = p->next) {
                p->packetSize[Sys.bufferNo] = 0;
                packet += p->draw((u32 *)packet, (u32 *)end);
            }
        } else {
            for (; p; p = p->next)
                p->packetSize[Sys.bufferNo] = 0;
        }
    }
    for (i = 0; i < GROUP_MAX; i++) {
        cEFF_EFM *p = efmList[i].getFirst();

        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00_DISP)) {
            for (; p; p = p->next)
                p->draw((u32 *)packet, (u32 *)end);
        }
    }
}

cEFF_ESP *cEFF_SYSTEM::getEspWork()
{
    return espFree.getLast();
}

cEFF_PAR *cEFF_SYSTEM::getParWork()
{
    return parFree.getLast();
}

cEFF_LIGHT *cEFF_SYSTEM::getLightWork()
{
    return lightFree.getLast();
}

cEFF_BLUR *cEFF_SYSTEM::getBlurWork()
{
    return blurFree.getLast();
}

cEFF_LINE *cEFF_SYSTEM::getLineWork()
{
    return lineFree.getLast();
}

cEFF_SRP *cEFF_SYSTEM::getSrpWork()
{
    return srpFree.getLast();
}

cEFF_EMI *cEFF_SYSTEM::getEmiWork()
{
    return emiFree.getLast();
}

void cEFF_SYSTEM::eff_move()
{
    eff_all_move();
    eff_tag_set();
}

void cEFF_SYSTEM::eff_all_move()
{
    emi_move();
    efm_move();
    esp_move();
    srp_move();
    line_move();
    light_move();
    blur_move();
    par_move();
    kiseki_move();
}

void cEFF_SYSTEM::esp_move()
{
    espNum = 0;
    for (u32 i = 0; i < GROUP_MAX; i++) {
        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00)) {
            cEFF_ESP *p = espList[i].getFirst();

            while (p) {
                p->dieCk();
                if (!p->move()) {
                    espTagFree.add(p->getTagPtr());
                    p->setTagPtr(NULL);
                    p = delEspWorkSub(p, i);
                } else {
                    p = p->next;
                }
                espNum++;
            }
        } else {
            for (cEFF_ESP *p = espList[i].getFirst(); p; p = p->next)
                copyMtx(*p->getMyMat(), *p->getMyMatOld());
        }
    }
}

cEFF_ESP *cEFF_SYSTEM::esp_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    if (!data)
        return NULL;
    ANM_TBL *anm = &anmTbl[data->anmNo];
    if (!anm->use)
        return NULL;

    cEFF_ESP *p = getEspWork();
    if (!p) {
        if (!(coreFlg & EFF_CORE_PRIORITY))
            return NULL;
        esp_pri_kill();
        p = getEspWork();
        if (!p)
            return NULL;
    }

    EFF_ESP_3D_TAG *tag = espTagFree.getLast();
    if (tag) {
        p->setTagPtr(tag);
        espTagFree.del(tag);
        tag->prev = NULL;
        tag->next = NULL;
    } else {
        return NULL;
    }

    addEspWorkSub(p, group);
    cEFF_ESP *prev = p->prev;
    cEFF_ESP *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    p->espSet(data, pos, ang, mat, obj, coreFlg, kind, group);
    return p;
}

void cEFF_SYSTEM::line_move()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00)) {
            cEFF_LINE *p = lineList[i].getFirst();

            while (p) {
                p->dieCk();
                if (!p->move()) {
                    lineTagFree.add(p->tagPtr);
                    p->tagPtr = NULL;
                    p = delLineWorkSub(p, i);
                } else {
                    p = p->next;
                }
            }
        } else {
            for (cEFF_LINE *p = lineList[i].getFirst(); p; p = p->next)
                copyMtx(*p->getMyMat(), *p->getMyMatOld());
        }
    }
}

cEFF_LINE *cEFF_SYSTEM::line_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    if (!data)
        return NULL;

    cEFF_LINE *p = getLineWork();
    if (!p) {
        if (!(coreFlg & EFF_CORE_PRIORITY))
            return NULL;
        line_pri_kill();
        p = getLineWork();
        if (!p)
            return NULL;
    }

    EFF_LINE_TAG *tag = lineTagFree.getLast();
    if (tag) {
        p->tagPtr = tag;
        lineTagFree.del(tag);
        tag->prev = NULL;
        tag->next = NULL;
    } else {
        return NULL;
    }

    addLineWorkSub(p, group);
    cEFF_LINE *prev = p->prev;
    cEFF_LINE *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    p->lineSet(data, pos, ang, mat, obj, coreFlg, kind, group);
    return p;
}

void cEFF_SYSTEM::emi_move()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00)) {
            cEFF_EMI *p = emiDatList[i].getFirst();

            while (p) {
                p->dieCk();
                if (!p->move())
                    p = delEmiDatWorkSub(p, i);
                else
                    p = p->next;
            }

            p = emiCtrlList[i].getFirst();

            while (p) {
                p->dieCk();
                if (!p->move())
                    p = delEmiCtrlWorkSub(p, i);
                else
                    p = p->next;
            }
        }
    }
}

/* Puts an emitter into the list of its group. */
inline void addEmiWork(cEFF_SYSTEM *sys, cEFF_EMI *p, u8 group, u16 isCtrl)
{
    if (isCtrl == 0)
        sys->addEmiDatWorkSub(p, group);
    else
        sys->addEmiCtrlWorkSub(p, group);
}

cEFF_EMI *cEFF_SYSTEM::emi_set(u32 no, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, EFF_KIND kind, u16 flag, u8 group)
{
    if (coreFlg & EFF_CORE_10)
        group = 2;
    if (flag & EMI_SET_20)
        coreFlg |= EFF_CORE_40;
    if (Flg_ck(Sys.stopFlag, group + STOP_EFF00))
        return NULL;

    if ((flag & EMI_SET_CTRL) == 0) {
        if (!emiTbl[no].use)
            return NULL;
    }
    if (flag & EMI_SET_KEEP) {
        for (u32 i = 0; i < KEEP_MAX; i++) {
            if (keep[i].no != KEEP_FREE && keep[i].no == no && keep[i].mat == mat && keep[i].obj == obj && keep[i].kind == kind) {
                keep[i].use = 1;
                return NULL;
            }
        }
        for (u32 i = 0; i < KEEP_MAX; i++) {
            if (keep[i].no == KEEP_FREE) {
                keep[i].no = no;
                keep[i].mat = mat;
                keep[i].obj = obj;
                keep[i].kind = kind;
                keep[i].use = 1;
                break;
            }
        }
    }
    if (coreFlg & (EFF_CORE_ID | EFF_CORE_40 | EFF_CORE_10 | EFF_CORE_PRIORITY))
        coreFlg |= EFF_CORE_PRIORITY;
    if (kind == EFF_KIND_99)
        coreFlg |= EFF_CORE_PRIORITY;

    cEFF_EMI *p = getEmiWork();
    if (!p) {
        if (!(coreFlg & EFF_CORE_PRIORITY))
            return NULL;
        emi_pri_kill();
        p = getEmiWork();
        if (!p)
            return NULL;
    }

    addEmiWork(this, p, group, flag & EMI_SET_CTRL);
    cEFF_EMI *prev = p->prev;
    cEFF_EMI *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    p->emiSet(no, pos, ang, mat, obj, coreFlg, kind, flag, group, NULL, NULL);
    return p;
}

cEFF_EMI *cEFF_SYSTEM::emi_set_tnd(u32 no, f32 *pos, f32 *ang, MTX *mat, f32 *pos2, MTX *mat2, cObj *obj, u16 coreFlg, EFF_KIND kind, u16 flag, u8 group)
{
    if (flag & EMI_SET_20)
        coreFlg |= EFF_CORE_40;
    if ((flag & EMI_SET_CTRL) == 0) {
        if (!emiTbl[no].use)
            return NULL;
    }
    if (coreFlg & (EFF_CORE_ID | EFF_CORE_40 | EFF_CORE_10 | EFF_CORE_PRIORITY))
        coreFlg |= EFF_CORE_PRIORITY;
    if (kind == EFF_KIND_99)
        coreFlg |= EFF_CORE_PRIORITY;

    cEFF_EMI *p = getEmiWork();
    if (!p) {
        if (!(coreFlg & EFF_CORE_PRIORITY))
            return NULL;
        emi_pri_kill();
        p = getEmiWork();
        if (!p)
            return NULL;
    }

    addEmiWork(this, p, group, flag & EMI_SET_CTRL);
    cEFF_EMI *prev = p->prev;
    cEFF_EMI *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    flag |= EMI_SET_TND;
    p->emiSet(no, pos, ang, mat, obj, coreFlg, kind, flag, group, pos2, mat2);
    return p;
}

cEFF_EMI *cEFF_SYSTEM::emi_set_cockpit(u32 no, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u32 priority, u16 coreFlg, EFF_KIND kind, u16 flag, u8 group)
{
    if ((flag & EMI_SET_CTRL) == 0) {
        if (!emiTbl[no].use)
            return NULL;
    }
    coreFlg |= EFF_CORE_ID;
    if (coreFlg & (EFF_CORE_ID | EFF_CORE_40 | EFF_CORE_10 | EFF_CORE_PRIORITY))
        coreFlg |= EFF_CORE_PRIORITY;
    if (kind == EFF_KIND_99)
        coreFlg |= EFF_CORE_PRIORITY;

    cEFF_EMI *p = getEmiWork();
    if (!p) {
        if (!(coreFlg & EFF_CORE_PRIORITY))
            return NULL;
        emi_pri_kill();
        p = getEmiWork();
        if (!p)
            return NULL;
    }

    if ((flag & EMI_SET_CTRL) == 0)
        addEmiDatWorkSub(p, group);
    else
        addEmiCtrlWorkSub(p, group);
    cEFF_EMI *prev = p->prev;
    cEFF_EMI *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    if (priority)
        p->otPriID = priority;
    else
        p->otPriID = 0;
    p->emiSet(no, pos, ang, mat, obj, coreFlg, kind, flag, group, NULL, NULL);
    return p;
}

void cEFF_SYSTEM::srp_move()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00)) {
            cEFF_SRP *p = srpList[i].getFirst();

            while (p) {
                p->dieCk();
                if (!p->move()) {
                    switch (p->getTagKind()) {
                    case cEFF_SRP::TAG_SRP: {
                        EFF_SRP_TAG *tag = p->getSrpTag();

                        srpTagFree.add(tag);
                        p->clearTag();
                        break;
                    }
                    case cEFF_SRP::TAG_TND: {
                        EFF_TND_TAG *tag = p->getTndTag();

                        tndTagFree.add(tag);
                        p->clearTag();
                        break;
                    }
                    default:
                        p->clearTag();
                        break;
                    }
                    p = delSrpWorkSub(p, i);
                } else {
                    p = p->next;
                }
            }
        } else {
            for (cEFF_SRP *p = srpList[i].getFirst(); p; p = p->next)
                copyMtx(*p->getMyMat(), *p->getMyMatOld());
        }
    }
}

cEFF_SRP *cEFF_SYSTEM::srp_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u16 group, f32 *pos2, MTX *mat2)
{
    if (!data)
        return NULL;
    ANM_TBL *anm = &anmTbl[data->anmNo];
    if (!anm->use)
        return NULL;

    cEFF_SRP *p = getSrpWork();
    if (!p) {
        if (!(coreFlg & EFF_CORE_PRIORITY))
            return NULL;
        srp_pri_kill();
        p = getSrpWork();
        if (!p)
            return NULL;
    }

    EFF_SRP_TAG *srpTag;
    if (data->linkNum / 8 > 16 && (srpTag = srpTagFree.getLast()) != NULL) {
        p->tagKind = cEFF_SRP::TAG_SRP;
        p->linkMax = 32;
        p->srpTag = srpTag;
        srpTagFree.del(srpTag);
        srpTag->prev = NULL;
        srpTag->next = NULL;
    } else {
        EFF_TND_TAG *tndTag = tndTagFree.getLast();
        if (tndTag) {
            p->tagKind = cEFF_SRP::TAG_TND;
            p->linkMax = 16;
            p->tndTag = tndTag;
            tndTagFree.del(tndTag);
            tndTag->prev = NULL;
            tndTag->next = NULL;
        } else {
            return NULL;
        }
    }

    addSrpWorkSub(p, group);
    cEFF_SRP *prev = p->prev;
    cEFF_SRP *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    p->srpSet(data, pos, ang, mat, obj, coreFlg, kind, group, pos2, mat2);
    return p;
}

cEFF_PAR *cEFF_SYSTEM::par_set(u32 no, u16 coreFlg, u16)
{
    if (!emiTbl[no].use)
        return NULL;

    cEFF_PAR *p = getParWork();
    if (!p)
        return NULL;
    addParWorkSub(p, 2);
    cEFF_PAR *prev = p->prev;
    cEFF_PAR *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    p->parSet(no, coreFlg, EFF_KIND_180, 2);
    return p;
}

void cEFF_SYSTEM::par_move()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00)) {
            cEFF_PAR *p = parList[i].getFirst();

            while (p) {
                p->dieCk();
                if (!p->move()) {
                    p = delParWorkSub(p, i);
                } else {
                    p = p->next;
                }
            }
        } else {
            for (cEFF_PAR *p = parList[i].getFirst(); p; p = p->next)
                copyMtx(*p->getMyMat(), *p->getMyMatOld());
        }
    }
}

void cEFF_SYSTEM::initEspList()
{
    int i;

    espFree.clear();
    for (i = 0; i < ESP_MAX; i++)
        espFree.add(&esp[i]);
    for (i = 0; i < GROUP_MAX; i++)
        espList[i].clear();

    espTagFree.clear();
    for (i = 0; i < ESP_MAX; i++) {
        EFF_ESP_3D_TAG *tag = &espTag[i];

        for (int j = 0; j < 2; j++)
            initEffPacket<0>(&tag->packet[j]);
        tag->next = NULL;
        tag->prev = NULL;
        espTagFree.add(tag);
    }
}

void cEFF_SYSTEM::initParList()
{
    int i;

    parFree.clear();
    for (i = 0; i < PAR_MAX; i++)
        parFree.add(&par[i]);
    for (i = 0; i < GROUP_MAX; i++)
        parList[i].clear();
}

void cEFF_SYSTEM::initLineList()
{
    int i;

    lineFree.clear();
    for (i = 0; i < LINE_MAX; i++)
        lineFree.add(&line[i]);
    for (i = 0; i < GROUP_MAX; i++)
        lineList[i].clear();

    lineTagFree.clear();
    for (i = 0; i < LINE_MAX; i++) {
        EFF_LINE_TAG *tag = &lineTag[i];

        for (int j = 0; j < 2; j++)
            initEffPacketLine(&tag->packet[j]);
        tag->next = NULL;
        tag->prev = NULL;
        lineTagFree.add(tag);
    }
}

void cEFF_SYSTEM::initSrpList()
{
    int i;

    for (i = 0; i < KEEP_MAX; i++)
        keep[i].no = KEEP_FREE;

    srpFree.clear();
    for (i = 0; i < SRP_MAX; i++)
        srpFree.add(&srp[i]);
    for (i = 0; i < GROUP_MAX; i++)
        srpList[i].clear();

    srpTagFree.clear();
    tndTagFree.clear();
    for (i = 0; i < SRP_TAG_MAX; i++) {
        EFF_SRP_TAG *tag = &srpTag[i];

        for (int j = 0; j < 2; j++)
            initEffPacket<1>(&tag->packet[j]);
        tag->next = NULL;
        tag->prev = NULL;
        srpTagFree.add(tag);
    }
    for (i = 0; i < TND_TAG_MAX; i++) {
        EFF_TND_TAG *tag = &tndTag[i];

        for (int j = 0; j < 2; j++)
            initEffPacket<1>((EFF_PACKET_SRP *)&tag->packet[j]);
        tag->next = NULL;
        tag->prev = NULL;
        tndTagFree.add(tag);
    }
}

void cEFF_SYSTEM::initEmiList()
{
    int i;

    emiFree.clear();
    for (i = 0; i < EMI_MAX; i++)
        emiFree.add(&emi[i]);
    for (i = 0; i < GROUP_MAX; i++)
        emiDatList[i].clear();
    for (i = 0; i < GROUP_MAX; i++)
        emiCtrlList[i].clear();
}

void cEFF_SYSTEM::initLightList()
{
    int i;

    lightFree.clear();
    for (i = 0; i < LIGHT_MAX; i++)
        lightFree.add(&light[i]);
    for (i = 0; i < GROUP_MAX; i++)
        lightList[i].clear();
}

void cEFF_SYSTEM::initBlurList()
{
    int i;

    blurFree.clear();
    for (i = 0; i < BLUR_MAX; i++)
        blurFree.add(&blur[i]);
    for (i = 0; i < GROUP_MAX; i++)
        blurList[i].clear();
}

INCLUDE_ASM(addEspWorkSub__11cEFF_SYSTEMP8cEFF_ESPUi);

INCLUDE_ASM(addLightWorkSub__11cEFF_SYSTEMP10cEFF_LIGHTUi);

INCLUDE_ASM(addBlurWorkSub__11cEFF_SYSTEMP9cEFF_BLURUi);

INCLUDE_ASM(addParWorkSub__11cEFF_SYSTEMP8cEFF_PARUi);

INCLUDE_ASM(addLineWorkSub__11cEFF_SYSTEMP9cEFF_LINEUi);

INCLUDE_ASM(addSrpWorkSub__11cEFF_SYSTEMP8cEFF_SRPUi);

INCLUDE_ASM(addEmiDatWorkSub__11cEFF_SYSTEMP8cEFF_EMIUi);

INCLUDE_ASM(addEmiCtrlWorkSub__11cEFF_SYSTEMP8cEFF_EMIUi);

INCLUDE_ASM(delEspWorkSub__11cEFF_SYSTEMP8cEFF_ESPUi);

INCLUDE_ASM(delLightWorkSub__11cEFF_SYSTEMP10cEFF_LIGHTUi);

INCLUDE_ASM(delBlurWorkSub__11cEFF_SYSTEMP9cEFF_BLURUi);

INCLUDE_ASM(delParWorkSub__11cEFF_SYSTEMP8cEFF_PARUi);

INCLUDE_ASM(delLineWorkSub__11cEFF_SYSTEMP9cEFF_LINEUi);

INCLUDE_ASM(delSrpWorkSub__11cEFF_SYSTEMP8cEFF_SRPUi);

INCLUDE_ASM(delEmiDatWorkSub__11cEFF_SYSTEMP8cEFF_EMIUi);

INCLUDE_ASM(delEmiCtrlWorkSub__11cEFF_SYSTEMP8cEFF_EMIUi);

INCLUDE_ASM(esp_del__11cEFF_SYSTEMUiUiPA3_A3_fP4cObjSc);

INCLUDE_ASM(line_del__11cEFF_SYSTEMUiUiPA3_A3_fP4cObjSc);

INCLUDE_ASM(srp_del__11cEFF_SYSTEMUiUiPA3_A3_fP4cObjSc);

INCLUDE_ASM(par_del__11cEFF_SYSTEMUiUiP4cObjSc);

INCLUDE_ASM(emi_del__11cEFF_SYSTEMUiUiPA3_A3_fP4cObjSc);

INCLUDE_ASM(eff_del__11cEFF_SYSTEMUiUiPA3_A3_fP4cObjSc);

INCLUDE_ASM(eff_del_fire__11cEFF_SYSTEMUiUiPA3_A3_fP4cObj);

INCLUDE_ASM(eff_all_del__11cEFF_SYSTEM);

INCLUDE_ASM(esp_disp__11cEFF_SYSTEMUcUiUiPA3_A3_fP4cObj);

INCLUDE_ASM(line_disp__11cEFF_SYSTEMUcUiUiPA3_A3_fP4cObj);

INCLUDE_ASM(par_disp__11cEFF_SYSTEMUcUiUi);

INCLUDE_ASM(srp_disp__11cEFF_SYSTEMUcUiUiPA3_A3_fP4cObj);

INCLUDE_ASM(emi_disp__11cEFF_SYSTEMUcUiUiPA3_A3_fP4cObj);

INCLUDE_ASM(eff_disp__11cEFF_SYSTEMUcUiUiPA3_A3_fP4cObj);

INCLUDE_ASM(eff_event_disp__11cEFF_SYSTEMUc);

INCLUDE_ASM(pl_kage_disp__11cEFF_SYSTEMUc);

INCLUDE_ASM(kiseki_move__11cEFF_SYSTEM);

INCLUDE_ASM(getEfmWork__11cEFF_SYSTEM);

INCLUDE_ASM(efm_move__11cEFF_SYSTEM);

INCLUDE_ASM(efm_set__11cEFF_SYSTEMP8EMI_DATAPfT2PA3_A3_fP4cObjUsUsUc);

INCLUDE_ASM(initEfmList__11cEFF_SYSTEM);

INCLUDE_ASM(addEfmWorkSub__11cEFF_SYSTEMP8cEFF_EFMUi);

INCLUDE_ASM(delEfmWorkSub__11cEFF_SYSTEMP8cEFF_EFMUi);

INCLUDE_ASM(efm_del__11cEFF_SYSTEMUiUiPA3_A3_fP4cObjSc);

INCLUDE_ASM(efm_disp__11cEFF_SYSTEMUcUiUiPA3_A3_fP4cObj);

INCLUDE_ASM(light_move__11cEFF_SYSTEM);

INCLUDE_ASM(light_set__11cEFF_SYSTEMP8EMI_DATAPfT2PA3_A3_fP4cObjUsUsUc);

INCLUDE_ASM(light_del__11cEFF_SYSTEMUiUiPA3_A3_fP4cObjSc);

INCLUDE_ASM(light_disp__11cEFF_SYSTEMUcUiUiPA3_A3_fP4cObj);

INCLUDE_ASM(blur_move__11cEFF_SYSTEM);

INCLUDE_ASM(blur_set__11cEFF_SYSTEMP8EMI_DATAPfT2PA3_A3_fP4cObjUsUsUc);

INCLUDE_ASM(blur_del__11cEFF_SYSTEMUiUiPA3_A3_fP4cObjSc);

INCLUDE_ASM(blur_disp__11cEFF_SYSTEMUcUiUiPA3_A3_fP4cObj);

INCLUDE_ASM(emi_pri_kill__11cEFF_SYSTEM);

INCLUDE_ASM(esp_pri_kill__11cEFF_SYSTEM);

INCLUDE_ASM(line_pri_kill__11cEFF_SYSTEM);

INCLUDE_ASM(srp_pri_kill__11cEFF_SYSTEM);

INCLUDE_ASM(func_00152790);

INCLUDE_ASM(_GLOBAL_$I$D__muhon_prog_cEffSys.cppT4aaaa);

INCLUDE_ASM(_GLOBAL_$D$D__muhon_prog_cEffSys.cppCZbaaa);
