/* The effect system: loads the files, starts, stops and deletes effects, and runs and draws their lists. */
#include "cEnemy.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSrp.h"
#include "cEffPar.h"
#include "cEffEfm.h"
#include "cEffLine.h"
#include "cEffEmi.h"
#include "cEffEsp.h"
#include "cEffSys.h"
#include "cFilter.h"
#include "cGame.h"
#include "cMemory.h"
#include "cObjLoad.h"
#include "cPartsMangager.h"
#include "cRoom.h"
#include "cVram.h"
#include "global.h"
#include "hdd.h"
#include "libc.h"
#include "libgs.h"
#include "otw.h"
#include "stdio.h"

#define SOURCE_FILE "D:/muhon/prog/cEffSys.cpp"

/* The effects of the feet of a player: one row for each kind of ground. */
LEG_EFF_TBL PlLegEffTbl[LEG_EFF_MAX] = {
    { { 5, 6, 578 } },
    { { 49, 50, 578 } },
    { { 170, 173, 578 } },
    { { 696, 698, cEFF_SYSTEM::EFF_NONE } },
    { { cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE } },
    { { 683, 256, 578 } },
    { { cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE } },
    { { cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE } },
    { { cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE } },
    { { 258, 259, 578 } },
};

/* The effects of the feet of an enemy: one row for each kind of ground. */
LEG_EFF_TBL EmLegEffTbl[LEG_EFF_MAX] = {
    { { 52, 6, 578 } },
    { { 508, 50, 578 } },
    { { 261, 173, 578 } },
    { { 697, 698, cEFF_SYSTEM::EFF_NONE } },
    { { cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE } },
    { { 683, 256, 578 } },
    { { cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE } },
    { { cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE } },
    { { cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE } },
    { { 258, 259, 578 } },
};

/* The mud effects of each room: for the enemies, then for the players. */
NUKARUMI_TBL nukarumi_tbl[18] = {
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 706, 708, 578 } }, { { 707, 708, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 521, 173, 278 } }, { { 520, 173, 278 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
    { { { 261, 173, 578 } }, { { 170, 173, 578 } } },
};

/* cEFF_SYSTEM::farClip of each room. */
f32 far_clip_tbl[] = {
    350.0f, 250.0f, 390.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f,
    450.0f, 450.0f, 450.0f, 400.0f, 400.0f, 450.0f, 370.0f, 430.0f,
    420.0f, 350.0f, 430.0f, 450.0f, 450.0f, 450.0f, 450.0f, 450.0f,
    450.0f, 450.0f, 450.0f, 450.0f, 450.0f, 450.0f, 450.0f, 450.0f,
    450.0f, 450.0f, 450.0f, 450.0f, 450.0f, 450.0f, 450.0f, 450.0f,
    450.0f,
};

EFM_MDL_TBL efm_mdl_tbl[22] = {
    { 2633, 3739, 0 },
    { 2634, 3935, 0 },
    { 2635, 3935, 0 },
    { 2636, 3935, 0 },
    { 2637, 3645, 1 },
    { 2638, 3729, 0 },
    { 2639, 3729, 0 },
    { 2640, 3937, 0 },
    { 2641, 3649, 1 },
    { 2642, 3650, 1 },
    { 2643, 3651, 1 },
    { 2643, 3651, 1 },
    { 2634, 3935, 1 },
    { 2634, 3654, 1 },
    { 2634, 3655, 1 },
    { 2634, 3656, 1 },
    { 2635, 3654, 1 },
    { 2635, 3655, 1 },
    { 2635, 3656, 1 },
    { 2636, 3654, 1 },
    { 2636, 3655, 1 },
    { 2636, 3656, 1 },
};

cEFF_SYSTEM effect_sys;

/* The memory of all effects of one kind. */
template <class T, int NUM>
struct EFF_WORK
{
    T work[NUM];
};

u32 cEFF_SYSTEM::plLefEffCall(u32 part, u32 floorFlag)
{
    if (floorFlag & FLOOR_EARTH)
        return PlLegEffTbl[LEG_EFF_EARTH].no[part];
    if (floorFlag & FLOOR_2)
        return PlLegEffTbl[LEG_EFF_2].no[part];
    if (floorFlag & FLOOR_MUD)
        return PlLegEffTbl[LEG_EFF_MUD].no[part];
    if (floorFlag & FLOOR_SNOW)
        return PlLegEffTbl[LEG_EFF_SNOW].no[part];
    if (floorFlag & FLOOR_WATER)
        return PlLegEffTbl[LEG_EFF_WATER].no[part];
    if (floorFlag & FLOOR_20)
        return PlLegEffTbl[LEG_EFF_20].no[part];
    if (floorFlag & FLOOR_40)
        return PlLegEffTbl[LEG_EFF_40].no[part];
    if (floorFlag & FLOOR_80)
        return PlLegEffTbl[LEG_EFF_80].no[part];
    if (floorFlag & FLOOR_GRASS)
        return PlLegEffTbl[LEG_EFF_GRASS].no[part];
    if (floorFlag & FLOOR_SHORE)
        return PlLegEffTbl[LEG_EFF_SHORE].no[part];
    return EFF_NONE;
}

u32 cEFF_SYSTEM::emLefEffCall(u32 part, u32 floorFlag)
{
    if (floorFlag & FLOOR_EARTH)
        return EmLegEffTbl[LEG_EFF_EARTH].no[part];
    if (floorFlag & FLOOR_2)
        return EmLegEffTbl[LEG_EFF_2].no[part];
    if (floorFlag & FLOOR_MUD)
        return EmLegEffTbl[LEG_EFF_MUD].no[part];
    if (floorFlag & FLOOR_SNOW)
        return EmLegEffTbl[LEG_EFF_SNOW].no[part];
    if (floorFlag & FLOOR_WATER)
        return EmLegEffTbl[LEG_EFF_WATER].no[part];
    if (floorFlag & FLOOR_20)
        return EmLegEffTbl[LEG_EFF_20].no[part];
    if (floorFlag & FLOOR_40)
        return EmLegEffTbl[LEG_EFF_40].no[part];
    if (floorFlag & FLOOR_80)
        return EmLegEffTbl[LEG_EFF_80].no[part];
    if (floorFlag & FLOOR_GRASS)
        return EmLegEffTbl[LEG_EFF_GRASS].no[part];
    if (floorFlag & FLOOR_SHORE)
        return EmLegEffTbl[LEG_EFF_SHORE].no[part];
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

/* The textures of the models that belong to an army. */
enum
{
    FILE_T32_EFM_MAEDA = 3654,
    FILE_T32_EFM_HOUJO = 3657,
    FILE_T32_EFM_AKECHI = 3660,
    FILE_T32_EFM_DEFAULT = 3935
};

/* Loads the models that effects use, with the textures of the army that is the enemy here, sends the textures to the video memory and frees
   their files. Also creates the EFM_MAX models that efm_set() hands out. */
void cEFF_SYSTEM::efmTexFree()
{
    efmObjFree.clear();
    for (int i = 0; i < EFM_MDL_MAX; i++)
        efmMdl[i] = NULL;

    switch (Game.get_pRoom()->armyTeki) {
    case ARMY_HOUJO:
        efm_mdl_tbl[1].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[2].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[3].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[12].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[13].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[14].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[15].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[16].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[17].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[18].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[19].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[20].t32No = FILE_T32_EFM_HOUJO;
        efm_mdl_tbl[21].t32No = FILE_T32_EFM_HOUJO;
        break;
    case ARMY_AKECHI:
        efm_mdl_tbl[1].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[2].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[3].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[12].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[13].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[14].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[15].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[16].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[17].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[18].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[19].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[20].t32No = FILE_T32_EFM_AKECHI;
        efm_mdl_tbl[21].t32No = FILE_T32_EFM_AKECHI;
        break;
    case ARMY_MAEDA:
        efm_mdl_tbl[1].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[2].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[3].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[12].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[13].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[14].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[15].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[16].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[17].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[18].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[19].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[20].t32No = FILE_T32_EFM_MAEDA;
        efm_mdl_tbl[21].t32No = FILE_T32_EFM_MAEDA;
        break;
    default: /* a slip: 1 to 3 are not set back, they keep the textures of the last of the three armies above */
        efm_mdl_tbl[12].t32No = FILE_T32_EFM_DEFAULT;
        efm_mdl_tbl[13].t32No = FILE_T32_EFM_DEFAULT;
        efm_mdl_tbl[14].t32No = FILE_T32_EFM_DEFAULT;
        efm_mdl_tbl[15].t32No = FILE_T32_EFM_DEFAULT;
        efm_mdl_tbl[16].t32No = FILE_T32_EFM_DEFAULT;
        efm_mdl_tbl[17].t32No = FILE_T32_EFM_DEFAULT;
        efm_mdl_tbl[18].t32No = FILE_T32_EFM_DEFAULT;
        efm_mdl_tbl[19].t32No = FILE_T32_EFM_DEFAULT;
        efm_mdl_tbl[20].t32No = FILE_T32_EFM_DEFAULT;
        efm_mdl_tbl[21].t32No = FILE_T32_EFM_DEFAULT;
        break;
    }

    u16 effTex = 1; /* models with this texture file send it to the area of the effects (VRAM_EFF), the others to that
                       of the enemies; no entry has it */
    for (int i = 0; i < efmMdlNum; i++) {
        cEfm *obj = new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 439) cEfm;
        ObjLoad.t32Load(effect_sys.efmMdlTbl[i].t32No, cMemory::HEAP_DEFAULT);
        u32 mdb = (u32)ObjLoad.getMdbPtr(effect_sys.efmMdlTbl[i].mdbNo);
        void *t32 = ObjLoad.getT32Ptr(effect_sys.efmMdlTbl[i].t32No);
        obj->setupModel_MdbT(mdb, 0);
        grPartsManager->SetDrawData(obj);
        if (effect_sys.efmMdlTbl[i].t32No == effTex) {
            if (VinfoSub[VRAM_EFF].texAddr < VinfoSub[VRAM_EFF].addr + VinfoSub[VRAM_EFF].size)
                obj->setupModel_T32T(effect_sys.efmMdlTbl[i].t32No, mdb, (u32)t32, 0xFFFFFFFF, 0xFFFFFFFF, VRAM_EFF);
        } else {
            if (VinfoSub[VRAM_EM].texAddr < VinfoSub[VRAM_EM].addr + VinfoSub[VRAM_EM].size)
                obj->setupModel_T32T(effect_sys.efmMdlTbl[i].t32No, mdb, (u32)t32, 0xFFFFFFFF, 0xFFFFFFFF, VRAM_EM);
        }
        cVram_work.FreeTexture(t32, effect_sys.efmMdlTbl[i].t32No);
        efmMdl[i] = obj;
    }

    for (int i = 0; i < EFM_MAX; i++) {
        cEfm *obj = new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 479) cEfm;
        u32 mdb = (u32)ObjLoad.getMdbPtr(effect_sys.efmMdlTbl[0].mdbNo);
        void *t32 = ObjLoad.getT32Ptr(effect_sys.efmMdlTbl[0].t32No);
        obj->setupModel_MdbT(mdb, 0);
        grPartsManager->SetDrawData(obj);
        if (effect_sys.efmMdlTbl[0].t32No == effTex) {
            if (VinfoSub[VRAM_EFF].texAddr < VinfoSub[VRAM_EFF].addr + VinfoSub[VRAM_EFF].size)
                obj->setupModel_T32T(effect_sys.efmMdlTbl[0].t32No, mdb, (u32)t32, 0xFFFFFFFF, 0xFFFFFFFF, VRAM_EFF);
        } else {
            if (VinfoSub[VRAM_EM].texAddr < VinfoSub[VRAM_EM].addr + VinfoSub[VRAM_EM].size)
                obj->setupModel_T32T(effect_sys.efmMdlTbl[0].t32No, mdb, (u32)t32, 0xFFFFFFFF, 0xFFFFFFFF, VRAM_EM);
        }
        cVram_work.FreeTexture(t32, effect_sys.efmMdlTbl[0].t32No);
        efmObjFree.add(obj);
    }
}

/* Start of a battle: memory for the effects, the textures and animations that all rooms use, then the effects of this room. */
void cEFF_SYSTEM::initGame()
{
    emiFileNum = 0;
    for (int i = 0; i < EMI_FILE_MAX; i++) {
        emiFile[i].data = NULL;
        emiFile[i].fileNo = EMI_FILE_NONE;
    }
    if (Game.roomPart.room < STAGE_KAIGAIBAN) {
        EmLegEffTbl[LEG_EFF_MUD].no[0] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].em.no[0];
        EmLegEffTbl[LEG_EFF_MUD].no[1] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].em.no[1];
        EmLegEffTbl[LEG_EFF_MUD].no[2] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].em.no[2];
        PlLegEffTbl[LEG_EFF_MUD].no[0] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].pl.no[0];
        PlLegEffTbl[LEG_EFF_MUD].no[1] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].pl.no[1];
        PlLegEffTbl[LEG_EFF_MUD].no[2] = nukarumi_tbl[Game.get_pRoom()->get_scr_no()].pl.no[2];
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
    if (Game.get_pRoom()->get_scr_no() == STAGE_KAIGAIBAN) {
        loadEmiData(FILE_EMI_ROOM + STAGE_YAMAZAKI);
        loadEmiData(FILE_EMI_ROOM - 1);
    }
    if (Game.get_pRoom()->get_scr_no() < STAGE_TEST)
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
    return 0xF1844; /* GUESS: the size of this object and its effects at an earlier time; nothing asks for it */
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
        cVram_work.Mem2vram_addr_id(fileNo, (u32 *)file, classVRAM::VRAM_SEND_T32, texAddr, clutNo, VRAM_EFF, 0);
        texAddr += Vinfo[texNo].size;
    }
}

/* Adds the animations of a file to anmTbl and gives each one its texture and palette in the video memory. Palettes of 16 colours share the
   space of one with 256: page (0 to 3) is the part in use. */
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

    /* The last entry has no file: one image, nearly the whole texture. */
    static ANM_HEAD dummyHead;
    static ANM_PAT dummyPat;
    dummyHead.flag = ANM_LOOP;
    dummyHead.patNum = 1;
    dummyHead.centerX = 1.0f;
    dummyHead.centerY = 1.0f;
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

/* Adds the packets that eff_tag_set() has built to the drawing order: effects of the displays, effects drawn with the filters (EMI_FILTER),
   all others by their depth. The particles have no packets of their own; theirs follow each other in parPacket. */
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

/* Builds the packets of all effects for this frame. A group that is hidden (STOP_EFF00_DISP) gets the size 0, so that eff_trans() leaves it out. */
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

/* Adds an emitter to the list of its group. */
inline void addEmiWork(cEFF_SYSTEM *sys, cEFF_EMI *p, u8 group, u16 isCtrl)
{
    if (isCtrl == 0)
        sys->addEmiDatWorkSub(p, group);
    else
        sys->addEmiCtrlWorkSub(p, group);
}

/* Starts the effect no at pos with the angles ang, or attached to the matrix mat; each of the three can be NULL. obj and kind are what
   eff_del() finds it by. coreFlg: EFF_CORE_..., flag: EMI_SET_..., group: what it is stopped and hidden with. Returns NULL if it was not
   started. */
cEFF_EMI *cEFF_SYSTEM::emi_set(u32 no, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, EFF_KIND kind, u16 flag, u8 group)
{
    if (coreFlg & EFF_CORE_10)
        group = 2;
    if (flag & EMI_SET_EVENT_MDL)
        coreFlg |= EFF_CORE_EVENT_MDL;
    if (Flg_ck(Sys.stopFlag, group + STOP_EFF00))
        return NULL;

    if ((flag & EMI_SET_CTRL) == 0) {
        if (!emiTbl[no].use)
            return NULL;
    }
    if (flag & EMI_SET_KEEP) {
        /* it runs already: only note that it is still wanted */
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
    if (coreFlg & (EFF_CORE_ID | EFF_CORE_EVENT_MDL | EFF_CORE_10 | EFF_CORE_PRIORITY))
        coreFlg |= EFF_CORE_PRIORITY;
    if (kind == EFF_KIND_PL_ATTACK)
        coreFlg |= EFF_CORE_PRIORITY;

    cEFF_EMI *p = getEmiWork();
    if (!p) {
        if (!(coreFlg & EFF_CORE_PRIORITY))
            return NULL;
        /* takes the slot of a less important effect */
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

cEFF_EMI *cEFF_SYSTEM::emi_set_tnd(u32 no, f32 *pos, f32 *ang, MTX *mat, f32 *farPos, MTX *farMat, cObj *obj, u16 coreFlg, EFF_KIND kind, u16 flag, u8 group)
{
    if (flag & EMI_SET_EVENT_MDL)
        coreFlg |= EFF_CORE_EVENT_MDL;
    if ((flag & EMI_SET_CTRL) == 0) {
        if (!emiTbl[no].use)
            return NULL;
    }
    if (coreFlg & (EFF_CORE_ID | EFF_CORE_EVENT_MDL | EFF_CORE_10 | EFF_CORE_PRIORITY))
        coreFlg |= EFF_CORE_PRIORITY;
    if (kind == EFF_KIND_PL_ATTACK)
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
    p->emiSet(no, pos, ang, mat, obj, coreFlg, kind, flag, group, farPos, farMat);
    return p;
}

cEFF_EMI *cEFF_SYSTEM::emi_set_cockpit(u32 no, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u32 priority, u16 coreFlg, EFF_KIND kind, u16 flag, u8 group)
{
    if ((flag & EMI_SET_CTRL) == 0) {
        if (!emiTbl[no].use)
            return NULL;
    }
    coreFlg |= EFF_CORE_ID;
    if (coreFlg & (EFF_CORE_ID | EFF_CORE_EVENT_MDL | EFF_CORE_10 | EFF_CORE_PRIORITY))
        coreFlg |= EFF_CORE_PRIORITY;
    if (kind == EFF_KIND_PL_ATTACK)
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

/* Starts a ribbon. If it has more than 16 links and one of the few large packets is free it gets that (32 links), otherwise a small one (16). */
cEFF_SRP *cEFF_SYSTEM::srp_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u16 group, f32 *farPos, MTX *farMat)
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
    p->srpSet(data, pos, ang, mat, obj, coreFlg, kind, group, farPos, farMat);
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
    p->parSet(no, coreFlg, EFF_KIND_ROOM, 2);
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
            initEffPacket<0, 4>(&tag->packet[j].head);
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
            initEffPacket<1, 128>(&tag->packet[j].head);
        tag->next = NULL;
        tag->prev = NULL;
        srpTagFree.add(tag);
    }
    for (i = 0; i < TND_TAG_MAX; i++) {
        EFF_TND_TAG *tag = &tndTag[i];

        for (int j = 0; j < 2; j++)
            initEffPacket<1, 128>(&tag->packet[j].head); /* as for a long ribbon; drawing sets the length again */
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

void cEFF_SYSTEM::addEspWorkSub(cEFF_ESP *p, u32 group)
{
    espFree.del(p);
    espList[group].add(p);
}

void cEFF_SYSTEM::addLightWorkSub(cEFF_LIGHT *p, u32 group)
{
    lightFree.del(p);
    lightList[group].add(p);
}

void cEFF_SYSTEM::addBlurWorkSub(cEFF_BLUR *p, u32 group)
{
    blurFree.del(p);
    blurList[group].add(p);
}

void cEFF_SYSTEM::addParWorkSub(cEFF_PAR *p, u32 group)
{
    parFree.del(p);
    parList[group].add(p);
}

void cEFF_SYSTEM::addLineWorkSub(cEFF_LINE *p, u32 group)
{
    lineFree.del(p);
    lineList[group].add(p);
}

void cEFF_SYSTEM::addSrpWorkSub(cEFF_SRP *p, u32 group)
{
    srpFree.del(p);
    srpList[group].add(p);
}

void cEFF_SYSTEM::addEmiDatWorkSub(cEFF_EMI *p, u32 group)
{
    emiFree.del(p);
    emiDatList[group].add(p);
}

void cEFF_SYSTEM::addEmiCtrlWorkSub(cEFF_EMI *p, u32 group)
{
    emiFree.del(p);
    emiCtrlList[group].add(p);
}

cEFF_ESP *cEFF_SYSTEM::delEspWorkSub(cEFF_ESP *p, u32 group)
{
    cEFF_ESP *next = p->next;

    espList[group].del(p);
    espFree.add(p);
    return next;
}

cEFF_LIGHT *cEFF_SYSTEM::delLightWorkSub(cEFF_LIGHT *p, u32 group)
{
    cEFF_LIGHT *next = p->next;

    lightList[group].del(p);
    lightFree.add(p);
    return next;
}

cEFF_BLUR *cEFF_SYSTEM::delBlurWorkSub(cEFF_BLUR *p, u32 group)
{
    cEFF_BLUR *next = p->next;

    blurList[group].del(p);
    blurFree.add(p);
    return next;
}

cEFF_PAR *cEFF_SYSTEM::delParWorkSub(cEFF_PAR *p, u32 group)
{
    cEFF_PAR *next = p->next;

    parList[group].del(p);
    parFree.add(p);
    return next;
}

cEFF_LINE *cEFF_SYSTEM::delLineWorkSub(cEFF_LINE *p, u32 group)
{
    cEFF_LINE *next = p->next;

    lineList[group].del(p);
    lineFree.add(p);
    return next;
}

cEFF_SRP *cEFF_SYSTEM::delSrpWorkSub(cEFF_SRP *p, u32 group)
{
    cEFF_SRP *next = p->next;

    srpList[group].del(p);
    srpFree.add(p);
    return next;
}

cEFF_EMI *cEFF_SYSTEM::delEmiDatWorkSub(cEFF_EMI *p, u32 group)
{
    cEFF_EMI *next = p->next;

    emiDatList[group].del(p);
    emiFree.add(p);
    return next;
}

cEFF_EMI *cEFF_SYSTEM::delEmiCtrlWorkSub(cEFF_EMI *p, u32 group)
{
    cEFF_EMI *next = p->next;

    emiCtrlList[group].del(p);
    emiFree.add(p);
    return next;
}

void cEFF_SYSTEM::esp_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_ESP *p = espList[i].getFirst(); p; p = p->next)
            p->espDel(no, kind, mat, obj, time);
    }
}

void cEFF_SYSTEM::line_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_LINE *p = lineList[i].getFirst(); p; p = p->next)
            p->lineDel(no, kind, mat, obj, time);
    }
}

void cEFF_SYSTEM::srp_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_SRP *p = srpList[i].getFirst(); p; p = p->next)
            p->srpDel(no, kind, mat, obj, time);
    }
}

void cEFF_SYSTEM::par_del(u32 no, u32 kind, cObj *obj, s8 time)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_PAR *p = parList[i].getFirst(); p; p = p->next)
            p->parDel(no, kind, obj, time);
    }
}

void cEFF_SYSTEM::emi_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_EMI *p = emiDatList[i].getFirst(); p; p = p->next)
            p->emiDel(no, kind, mat, obj, time);
        for (cEFF_EMI *p = emiCtrlList[i].getFirst(); p; p = p->next)
            p->emiDel(no, kind, mat, obj, time);
    }
}

void cEFF_SYSTEM::eff_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
{
    if (Flg_ck(Sys.sysFlag, SYS_MOT_EVENT) && kind != EFF_NONE)
        kind = EFF_KIND_EVENT;
    emi_del(no, kind, mat, obj, time);
    srp_del(no, kind, mat, obj, time);
    esp_del(no, kind, mat, obj, time);
    efm_del(no, kind, mat, obj, time);
    line_del(no, kind, mat, obj, time);
    light_del(no, kind, mat, obj, time);
    blur_del(no, kind, mat, obj, time);
    par_del(no, kind, obj, time);
}

void cEFF_SYSTEM::eff_del_fire(u32 no, u32 kind, MTX *mat, cObj *obj)
{
    if (Flg_ck(Sys.sysFlag, SYS_MOT_EVENT) && kind != EFF_NONE)
        kind = EFF_KIND_EVENT;
    emi_del(no, kind, mat, obj, 0);
    srp_del(no, kind, mat, obj, 0);
    esp_del(no, kind, mat, obj, 30);
    efm_del(no, kind, mat, obj, 0);
    line_del(no, kind, mat, obj, 0);
    light_del(no, kind, mat, obj, 0);
    blur_del(no, kind, mat, obj, 0);
    par_del(no, kind, obj, 0);
}

void cEFF_SYSTEM::eff_all_del()
{
    for (u32 i = 0; i < EFF_NONE; i++)
        effect_sys.eff_del(i, EFF_NONE, NULL, NULL, 0);
}

void cEFF_SYSTEM::esp_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_ESP *p = espList[i].getFirst(); p; p = p->next)
            p->espDisp(on, no, kind, mat, obj);
    }
}

void cEFF_SYSTEM::line_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_LINE *p = lineList[i].getFirst(); p; p = p->next)
            p->lineDisp(on, no, kind, mat, obj);
    }
}

void cEFF_SYSTEM::par_disp(u8 on, u32 no, u32 kind)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_PAR *p = parList[i].getFirst(); p; p = p->next)
            p->parDisp(on, no, kind);
    }
}

void cEFF_SYSTEM::srp_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_SRP *p = srpList[i].getFirst(); p; p = p->next)
            p->srpDisp(on, no, kind, mat, obj);
    }
}

void cEFF_SYSTEM::emi_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_EMI *p = emiDatList[i].getFirst(); p; p = p->next)
            p->emiDisp(on, no, kind, mat, obj);
        for (cEFF_EMI *p = emiCtrlList[i].getFirst(); p; p = p->next)
            p->emiDisp(on, no, kind, mat, obj);
    }
}

void cEFF_SYSTEM::eff_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
{
    emi_disp(on, no, kind, mat, obj);
    srp_disp(on, no, kind, mat, obj);
    esp_disp(on, no, kind, mat, obj);
    efm_disp(on, no, kind, mat, obj);
    line_disp(on, no, kind, mat, obj);
    light_disp(on, no, kind, mat, obj);
    blur_disp(on, no, kind, mat, obj);
    par_disp(on, no, kind);
}

void cEFF_SYSTEM::eff_event_disp(u8 on)
{
    eff_disp(on, EFF_NONE, EFF_KIND_1, NULL, NULL);
    eff_disp(on, EFF_NONE, EFF_KIND_2, NULL, NULL);
}

void cEFF_SYSTEM::pl_kage_disp(u8 on)
{
    eff_disp(on, PL_EFF_KAGE_BODY, EFF_NONE, NULL, NULL);
    eff_disp(on, PL_EFF_KAGE_LIMB, EFF_NONE, NULL, NULL);
    eff_disp(on, PL_EFF_KAGE_BODY_2, EFF_NONE, NULL, NULL);
}

/* Ends the effects started with EMI_SET_KEEP that were not requested in this frame. */
void cEFF_SYSTEM::kiseki_move()
{
    for (u32 i = 0; i < KEEP_MAX; i++) {
        if (keep[i].no != KEEP_FREE) {
            if (keep[i].use == 1) {
                keep[i].use = 0;
            } else {
                effect_sys.eff_del(keep[i].no, keep[i].kind, keep[i].mat, keep[i].obj, 0);
                keep[i].no = KEEP_FREE;
            }
        }
    }
}

cEFF_EFM *cEFF_SYSTEM::getEfmWork()
{
    return efmFree.getLast();
}

void cEFF_SYSTEM::efm_move()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00)) {
            cEFF_EFM *p = efmList[i].getFirst();

            while (p) {
                p->dieCk();
                if (!p->move())
                    p = delEfmWorkSub(p, i);
                else
                    p = p->next;
            }
        } else {
            for (cEFF_EFM *p = efmList[i].getFirst(); p; p = p->next) {
                p->dieCk();
                p->stop_move();
                copyMtx(*p->getMyMat(), *p->getMyMatOld());
            }
        }
    }
}

cEFF_EFM *cEFF_SYSTEM::efm_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    if (!data)
        return NULL;

    cEFF_EFM *p = getEfmWork();
    if (!p)
        return NULL;
    addEfmWorkSub(p, group);
    cEFF_EFM *prev = p->prev;
    cEFF_EFM *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    p->efmSet(data, pos, ang, mat, obj, coreFlg, kind, group);
    return p;
}

void cEFF_SYSTEM::initEfmList()
{
    int i;

    efmFree.clear();
    for (i = 0; i < EFM_MAX; i++)
        efmFree.add(&efm[i]);
    for (i = 0; i < GROUP_MAX; i++)
        efmList[i].clear();
}

void cEFF_SYSTEM::addEfmWorkSub(cEFF_EFM *p, u32 group)
{
    efmFree.del(p);
    efmList[group].add(p);
}

cEFF_EFM *cEFF_SYSTEM::delEfmWorkSub(cEFF_EFM *p, u32 group)
{
    cEFF_EFM *next = p->next;

    efmList[group].del(p);
    efmFree.add(p);
    return next;
}

void cEFF_SYSTEM::efm_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_EFM *p = efmList[i].getFirst(); p; p = p->next)
            p->efmDel(no, kind, mat, obj, time);
    }
}

void cEFF_SYSTEM::efm_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_EFM *p = efmList[i].getFirst(); p; p = p->next)
            p->efmDisp(on, no, kind, mat, obj);
    }
}

void cEFF_SYSTEM::light_move()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00)) {
            cEFF_LIGHT *p = lightList[i].getFirst();

            while (p) {
                p->dieCk();
                if (!p->move())
                    p = delLightWorkSub(p, i);
                else
                    p = p->next;
            }
        } else {
            for (cEFF_LIGHT *p = lightList[i].getFirst(); p; p = p->next)
                copyMtx(*p->getMyMat(), *p->getMyMatOld());
        }
    }
}

cEFF_LIGHT *cEFF_SYSTEM::light_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    if (!data)
        return NULL;

    cEFF_LIGHT *p = getLightWork();
    if (!p)
        return NULL;
    addLightWorkSub(p, group);
    cEFF_LIGHT *prev = p->prev;
    cEFF_LIGHT *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    p->lightSet(data, pos, ang, mat, obj, coreFlg, kind, group);
    return p;
}

void cEFF_SYSTEM::light_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_LIGHT *p = lightList[i].getFirst(); p; p = p->next)
            p->lightDel(no, kind, mat, obj, time);
    }
}

void cEFF_SYSTEM::light_disp(u8, u32, u32, MTX *, cObj *)
{
}

void cEFF_SYSTEM::blur_move()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        if (!Flg_ck(Sys.stopFlag, i + STOP_EFF00)) {
            cEFF_BLUR *p = blurList[i].getFirst();

            while (p) {
                p->dieCk();
                if (!p->move())
                    p = delBlurWorkSub(p, i);
                else
                    p = p->next;
            }
        } else {
            for (cEFF_BLUR *p = blurList[i].getFirst(); p; p = p->next)
                copyMtx(*p->getMyMat(), *p->getMyMatOld());
        }
    }
}

cEFF_BLUR *cEFF_SYSTEM::blur_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group)
{
    if (!data)
        return NULL;

    cEFF_BLUR *p = getBlurWork();
    if (!p)
        return NULL;
    addBlurWorkSub(p, group);
    cEFF_BLUR *prev = p->prev;
    cEFF_BLUR *next = p->next;
    p->eff_def_init();
    p->prev = prev;
    p->next = next;
    p->blurSet(data, pos, ang, mat, obj, coreFlg, kind, group);
    return p;
}

void cEFF_SYSTEM::blur_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time)
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_BLUR *p = blurList[i].getFirst(); p; p = p->next)
            p->blurDel(no, kind, mat, obj, time);
    }
}

void cEFF_SYSTEM::blur_disp(u8, u32, u32, MTX *, cObj *)
{
}

/* When all slots are taken: ends one emitter without EFF_CORE_PRIORITY. */
void cEFF_SYSTEM::emi_pri_kill()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_EMI *p = emiCtrlList[i].getFirst(); p; p = p->next) {
            if (!(p->getCoreFlg() & EFF_CORE_PRIORITY)) {
                p->end();
                delEmiCtrlWorkSub(p, i);
                return;
            }
        }
        for (cEFF_EMI *p = emiDatList[i].getFirst(); p; p = p->next) {
            if (!(p->getCoreFlg() & EFF_CORE_PRIORITY)) {
                p->end();
                delEmiDatWorkSub(p, i);
                return;
            }
        }
    }
}

void cEFF_SYSTEM::esp_pri_kill()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_ESP *p = espList[i].getFirst(); p; p = p->next) {
            if (!(p->getCoreFlg() & EFF_CORE_PRIORITY)) {
                p->end();
                espTagFree.add(p->getTagPtr());
                p->setTagPtr(NULL);
                delEspWorkSub(p, i);
                return;
            }
        }
    }
}

void cEFF_SYSTEM::line_pri_kill()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_LINE *p = lineList[i].getFirst(); p; p = p->next) {
            if (!(p->getCoreFlg() & EFF_CORE_PRIORITY)) {
                p->end();
                lineTagFree.add(p->tagPtr);
                p->tagPtr = NULL;
                delLineWorkSub(p, i);
                return;
            }
        }
    }
}

void cEFF_SYSTEM::srp_pri_kill()
{
    for (u32 i = 0; i < GROUP_MAX; i++) {
        for (cEFF_SRP *p = srpList[i].getFirst(); p; p = p->next) {
            if (!(p->getCoreFlg() & EFF_CORE_PRIORITY)) {
                p->end();
                switch (p->getTagKind()) {
                case cEFF_SRP::TAG_SRP:
                    srpTagFree.add(p->getSrpTag());
                    p->clearTag();
                    break;
                case cEFF_SRP::TAG_TND:
                    tndTagFree.add(p->getTndTag());
                    p->clearTag();
                    break;
                default:
                    p->clearTag();
                    break;
                }
                delSrpWorkSub(p, i);
                return;
            }
        }
    }
}
