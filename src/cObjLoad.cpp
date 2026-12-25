/* Loads the models, motions, sequences and textures of a battle. */
#include "cEnemy.h"
#include "cGame.h"
#include "cMemory.h"
#include "cMotion2.h"
#include "cObjLoad.h"
#include "cPartsMangager.h"
#include "cSequence.h"
#include "cVram.h"
#include "global.h"
#include "hdd.h"
#include "libc.h"
#include "libgs.h"

#define SOURCE_FILE "D:/muhon/prog/cObjLoad.cpp"

/* An entry of a pack: several files in one, with a table for each kind. */
struct PACK_ENTRY
{
    u32 fileNo; /* 0x00 */
    u32 offset; /* 0x04 */
    u32 size;   /* 0x08 */
};

struct MDB_PACK
{
    u32 field_0x00;  /* 0x00: not used */
    u32 mdbOffset;   /* 0x04: PACK_ENTRY */
    u32 mdbNum;      /* 0x08 */
    u32 partsOffset; /* 0x0C: PARTS_PTR_TBL */
};

struct MOTION_PACK
{
    u32 field_0x00; /* 0x00: not used */
    u32 pkmOffset; /* 0x04 */
    u32 pkmNum;    /* 0x08 */
    u32 pksOffset; /* 0x0C */
    u32 pksNum;    /* 0x10 */
};

struct T32_PACK
{
    u32 field_0x00;  /* 0x00: not used */
    u32 plOffset;    /* 0x04 */
    u32 plNum;       /* 0x08 */
    u32 emOffset;    /* 0x0C */
    u32 emNum;       /* 0x10 */
    u32 effOffset;   /* 0x14 */
    u32 effNum;      /* 0x18 */
    u32 keepOffset;  /* 0x1C: not sent to the GS immediately */
    u32 keepNum;     /* 0x20 */
    u32 partsOffset; /* 0x24: PARTS_PTR_TBL, and another one with the file numbers */
};

struct PARTS_PTR_TBL
{
    u32 *ptr[cPartsManager::PARTS_KIND_MAX][cPartsManager::PARTS_FILE_MAX];
};

struct PARTS_FILE_TBL
{
    int fileNo[cPartsManager::PARTS_KIND_MAX][cPartsManager::PARTS_FILE_MAX];
};

/* The three files for a player and a room */
enum
{
    PACK_FILE_MDB = 0,
    PACK_FILE_MOTION = 1,
    PACK_FILE_T32 = 2,
    PACK_FILE_NUM = 3
};

int Pack_data_top[22] = {
    0x1593, 0x15CF, 0x160B, 0x1647, 0x1683, 0x16BF, 0x16FB, 0x1737,
    0x1773, 0x17AF, 0x17EB, 0x1827, 0x1863, 0x189F, 0x18DB, 0x1917,
    0x1593, 0x1593, 0x1593, 0x1593, 0x1593, 0x1593
};

cObjLoad ObjLoad;

void cObjLoad::Initialize()
{
    for (int i = 0; i < MDB_NUM + MDB_EXTRA_NUM; i++)
        mdb[i] = NULL;
    for (int i = 0; i < PKM_NUM; i++)
        pkm[i] = NULL;
    for (int i = 0; i < PKS_NUM; i++)
        pks[i] = NULL;
    for (int i = 0; i < T32_NUM; i++)
        t32[i] = NULL;
    for (int i = 0; i < MDB_LIST_MAX; i++)
        mdbList[i] = NULL;
    mdbListNum = 0;
    mdbExtraNo = MDB_NUM;
    for (int i = 0; i < MDB_FLAG_NUM; i++)
        mdbFlag[i] = 0;
    for (int i = 0; i < T32_FLAG_NUM; i++)
        t32Flag[i] = 0;
    for (int i = 0; i < PKM_FLAG_NUM; i++)
        pkmFlag[i] = 0;
    for (int i = 0; i < PKS_FLAG_NUM; i++)
        pksFlag[i] = 0;
    for (int i = 0; i < T32_FLAG_NUM; i++)
        t32EmPlFlag[i] = 0;
}

void cObjLoad::Release()
{
}

int cObjLoad::pksLoad(u32 fileNo)
{
    if (fileNo == FILE_NONE)
        return 0;
    Flg_on(ObjLoad.pksFlag, fileNo - FILE_PKS_TOP);
    return 1;
}

int cObjLoad::pkmLoad(u32 fileNo)
{
    if (fileNo == FILE_NONE)
        return 0;
    Flg_on(ObjLoad.pkmFlag, fileNo - FILE_PKM_TOP);
    return 1;
}

int cObjLoad::t32Load(u32 fileNo, cMemory::HEAP_KIND kind)
{
    if (fileNo == FILE_NONE)
        return 0;
    if (Flg_ck(ObjLoad.t32Flag, fileNo - FILE_T32_TOP))
        return 0;
    t32[fileNo - FILE_T32_TOP] = FileReadAlloc((int)fileNo, kind, NULL);
    Flg_on(ObjLoad.t32Flag, fileNo - FILE_T32_TOP);
    return 1;
}

int cObjLoad::mdbLoad(u32 fileNo)
{
    if (fileNo == FILE_NONE)
        return 0;
    Flg_on(ObjLoad.mdbFlag, fileNo - FILE_MDB_TOP);
    return 1;
}

/* Loads the textures of a battle and sends them to the GS: those of the scenery, then those in the file for the player
   and room. That file is freed at the end, so only the textures copied to HEAP_TEXTURE stay in memory. */
void cObjLoad::t32AllLoad()
{
    Game.get_pRoom()->scrTex[0] = (u32 *)FileReadAlloc(Game.get_pRoom()->get_scr_no() + FILE_SCR_GROUND_TOP, cMemory::HEAP_DEFAULT, NULL);
    cVram_work.Mem2vram_addr_id(Game.get_pRoom()->get_scr_no() + FILE_SCR_GROUND_TOP, Game.get_pRoom()->scrTex[0], classVRAM::VRAM_SEND_T32,
                                VinfoSub[VRAM_SCR].texAddr, VinfoSub[VRAM_SCR].loadClutNo, VRAM_SCR, 0);
    Memory.freeHeap(Game.get_pRoom()->scrTex[0], cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 290);
    if (Game.get_pRoom()->get_scr_no() < STAGE_TEST)
        Game.get_pRoom()->scrTex[1] = (u32 *)FileReadAlloc(Game.get_pRoom()->get_scr_no() + FILE_SCR_TOP, cMemory::HEAP_DEFAULT, NULL);
    else
        Game.get_pRoom()->scrTex[1] = (u32 *)FileReadAlloc(Game.get_pRoom()->get_scr_no() + FILE_SCR_TOP_20, cMemory::HEAP_DEFAULT, NULL);
    cVram_work.Mem2vram_addr_id(Game.get_pRoom()->get_scr_no() + FILE_SCR_TOP, Game.get_pRoom()->scrTex[1], classVRAM::VRAM_SEND_T32,
                                VinfoSub[VRAM_SCR].texAddr, VinfoSub[VRAM_SCR].loadClutNo, VRAM_SCR, 0);
    Memory.freeHeap(Game.get_pRoom()->scrTex[1], cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 311);

    if (Flg_ck(Sys.debugFlag, DBG_EM_PACK_OFF))
        return;

    T32_PACK *pack = (T32_PACK *)FileReadAlloc(Pack_data_top[Game.get_playerNo()] + Game.get_roomNo() * PACK_FILE_NUM + PACK_FILE_T32, cMemory::HEAP_DEFAULT, NULL);
    PACK_ENTRY *entry = (PACK_ENTRY *)((u32)pack + pack->plOffset);
    for (u32 i = 0; i < pack->plNum; i++, entry++) {
        t32[entry->fileNo - FILE_T32_TOP] = (void *)(entry->offset + (u32)pack);
        Flg_on(ObjLoad.t32Flag, entry->fileNo - FILE_T32_TOP);
        cVram_work.Mem2vram_addr_id(entry->fileNo, (u32 *)t32[entry->fileNo - FILE_T32_TOP], classVRAM::VRAM_SEND_T32,
                                    VinfoSub[VRAM_PL].texAddr, VinfoSub[VRAM_PL].loadClutNo, VRAM_PL, 0);
        cVram_work.SetTexFreeEnd(entry->fileNo);
    }
    entry = (PACK_ENTRY *)((u32)pack + pack->emOffset);
    for (u32 i = 0; i < pack->emNum; i++, entry++) {
        t32[entry->fileNo - FILE_T32_TOP] = (void *)(entry->offset + (u32)pack);
        Flg_on(ObjLoad.t32Flag, entry->fileNo - FILE_T32_TOP);
        cVram_work.Mem2vram_addr_id(entry->fileNo, (u32 *)t32[entry->fileNo - FILE_T32_TOP], classVRAM::VRAM_SEND_T32,
                                    VinfoSub[VRAM_EM].texAddr, VinfoSub[VRAM_EM].loadClutNo, VRAM_EM, 0);
        cVram_work.SetTexFreeEnd(entry->fileNo);
    }
    entry = (PACK_ENTRY *)((u32)pack + pack->effOffset);
    for (u32 i = 0; i < pack->effNum; i++, entry++) {
        t32[entry->fileNo - FILE_T32_TOP] = (void *)(entry->offset + (u32)pack);
        Flg_on(ObjLoad.t32Flag, entry->fileNo - FILE_T32_TOP);
        cVram_work.Mem2vram_addr_id(entry->fileNo, (u32 *)t32[entry->fileNo - FILE_T32_TOP], classVRAM::VRAM_SEND_T32,
                                    VinfoSub[VRAM_EFF].texAddr, VinfoSub[VRAM_EFF].loadClutNo, VRAM_EFF, 0);
        cVram_work.SetTexFreeEnd(entry->fileNo);
    }
    entry = (PACK_ENTRY *)((u32)pack + pack->keepOffset);
    for (u32 i = 0; i < pack->keepNum; i++, entry++) {
        void *data = Memory.allocHeap(entry->size, cMemory::HEAP_TEXTURE, 0, 0x80, SOURCE_FILE, 397);
        memcpy(data, (void *)(entry->offset + (u32)pack), entry->size);
        t32[entry->fileNo - FILE_T32_TOP] = data;
        Flg_on(ObjLoad.t32Flag, entry->fileNo - FILE_T32_TOP);
    }

    PARTS_PTR_TBL *tbl = (PARTS_PTR_TBL *)((u32)pack + pack->partsOffset);
    *(PARTS_PTR_TBL *)pPartsTexTbl = *tbl;
    tbl++;
    PARTS_FILE_TBL file = *(PARTS_FILE_TBL *)tbl;
    for (int kind = 0; kind < cPartsManager::PARTS_KIND_MAX; kind++) {
        for (int no = 0; no < cPartsManager::PARTS_FILE_MAX; no++) {
            if (pPartsTexTbl[kind][no]) {
                pPartsTexTbl[kind][no] = (u32 *)((u32)pPartsTexTbl[kind][no] + (u32)pack);
                cVram_work.Mem2vram_addr_id(file.fileNo[kind][no], pPartsTexTbl[kind][no], classVRAM::VRAM_SEND_T32,
                                            VinfoSub[VRAM_EM].texAddr, VinfoSub[VRAM_EM].loadClutNo, VRAM_EM, 0);
                cVram_work.SetTexFreeEnd(file.fileNo[kind][no]);
            }
        }
    }
    Memory.freeHeap(pack, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 440);
}

void cObjLoad::mdbAllLoad()
{
    MDB_PACK *pack = NULL;
    u32 data = 0;
    if (!Flg_ck(Sys.debugFlag, DBG_EM_PACK_OFF)) {
        data = (u32)FileReadAlloc(Pack_data_top[Game.get_playerNo()] + Game.get_roomNo() * PACK_FILE_NUM + PACK_FILE_MDB, cMemory::HEAP_TEXTURE, NULL);
        pack = (MDB_PACK *)data;
        PACK_ENTRY *entry = (PACK_ENTRY *)(data + pack->mdbOffset);
        for (u32 i = 0; i < pack->mdbNum; i++, entry++) {
            mdb[entry->fileNo - FILE_MDB_TOP] = (void *)(entry->offset + data);
            mdbList[mdbListNum] = mdb[entry->fileNo - FILE_MDB_TOP];
            mdbListNum++;
        }
    }
    if (!Flg_ck(Sys.debugFlag, DBG_EM_PACK_OFF)) {
        *(PARTS_PTR_TBL *)pPartsMdlTbl = *(PARTS_PTR_TBL *)(data + pack->partsOffset);
        for (int kind = 0; kind < cPartsManager::PARTS_KIND_MAX; kind++) {
            for (int no = 0; no < cPartsManager::PARTS_FILE_MAX; no++) {
                if (pPartsMdlTbl[kind][no])
                    pPartsMdlTbl[kind][no] = (u32 *)((u32)pPartsMdlTbl[kind][no] + data);
            }
        }
    }
}

void cObjLoad::pkmAllLoad()
{
    if (Flg_ck(Sys.debugFlag, DBG_EM_PACK_OFF))
        return;
    MOTION_PACK *pack = (MOTION_PACK *)FileReadAlloc(Pack_data_top[Game.get_playerNo()] + Game.get_roomNo() * PACK_FILE_NUM + PACK_FILE_MOTION,
                                                      cMemory::HEAP_MOTION, NULL);
    PACK_ENTRY *entry = (PACK_ENTRY *)((u32)pack + pack->pkmOffset);
    for (u32 i = 0; i < pack->pkmNum; i++, entry++) {
        pkm[entry->fileNo - FILE_PKM_TOP] = (void *)(entry->offset + (u32)pack);
        pkMtnALLOffsetToPhysicalAddress(pkm[entry->fileNo - FILE_PKM_TOP]);
    }
    entry = (PACK_ENTRY *)((u32)pack + pack->pksOffset);
    for (u32 i = 0; i < pack->pksNum; i++, entry++) {
        pks[entry->fileNo - FILE_PKS_TOP] = (void *)(entry->offset + (u32)pack);
        pkSeqOffsetToPhysicalAddress(pks[entry->fileNo - FILE_PKS_TOP]);
    }
}

void cObjLoad::pksAllLoad()
{
}

void cObjLoad::noPackDataLoad()
{
    for (int i = 0; i < PKM_NUM; i++) {
        if (Flg_ck(ObjLoad.pkmFlag, i) && !pkm[i]) {
            pkm[i] = FileReadAlloc(i + FILE_PKM_TOP, cMemory::HEAP_MOTION, NULL);
            pkMtnALLOffsetToPhysicalAddress(pkm[i]);
        }
    }
    for (int i = 0; i < PKS_NUM; i++) {
        if (Flg_ck(ObjLoad.pksFlag, i) && !pks[i]) {
            pks[i] = FileReadAlloc(i + FILE_PKS_TOP, cMemory::HEAP_MOTION, NULL);
            pkSeqOffsetToPhysicalAddress(pks[i]);
        }
    }
    for (int i = 0; i < MDB_NUM; i++) {
        if (Flg_ck(ObjLoad.mdbFlag, i) && !mdb[i]) {
            mdb[i] = FileReadAlloc(i + FILE_MDB_TOP, cMemory::HEAP_TEXTURE, NULL);
            mdbList[mdbListNum] = mdb[i];
            mdbListNum++;
        }
    }
}

void cObjLoad::mdbPartsLoad()
{
    if (Flg_ck(Sys.debugFlag, DBG_EM_PACK_OFF)) {
        for (u32 kind = 0; kind < cPartsManager::PARTS_KIND_NUM; kind++) {
            for (u32 i = 0; i < mdbListNum; i++)
                grPartsManager->LoadPartsDataSingle(kind, (u32 *)mdbList[i], cMemory::HEAP_TEXTURE, 0);
        }
    }
}

int cObjLoad::mdbPtrSet(u32 data)
{
    mdb[mdbExtraNo] = (void *)data;
    mdbList[mdbListNum] = mdb[mdbExtraNo];
    int no = mdbExtraNo;
    mdbListNum++;
    mdbExtraNo++;
    return no;
}

void *cObjLoad::getPkmPtr(u32 fileNo)
{
    return pkm[fileNo - FILE_PKM_TOP];
}

void *cObjLoad::getPksPtr(u32 fileNo)
{
    return pks[fileNo - FILE_PKS_TOP];
}

void *cObjLoad::getMdbPtr(u32 fileNo)
{
    return mdb[fileNo - FILE_MDB_TOP];
}

int cObjLoad::ckMdbLoad(u32 fileNo)
{
    if (fileNo == FILE_NONE)
        return 0;
    return mdb[fileNo - FILE_MDB_TOP] != NULL;
}

void *cObjLoad::getT32Ptr(u32 fileNo)
{
    return t32[fileNo - FILE_T32_TOP];
}
