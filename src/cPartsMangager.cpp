/* All pieces of models: loads the clothes and armour of the soldiers, and collects in each frame what is drawn with which
   matrices. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "cEvent.h"
#include "cEmBase.h"
#include "cEmWep.h"
#include "cFilter.h"
#include "cWorldLight.h"
#include "cInstanceParts.h"
#include "cOriginParts.h"
#include "cPl.h"
#include "cPlWep.h"
#include "cPartsMangager.h"
#include "eeregs.h"
#include "eekernel.h"
#include "global.h"
#include "hdd.h"
#include "cObjLoad.h"
#include "libc.h"
#include "libdma.h"
#include "libgraph.h"
#include "libgs.h"
#include "otw.h"
#include "stdio.h"
#include "vu1_prog.h"

#define SOURCE_FILE "D:/muhon/prog/cPartsMangager.cpp"

enum
{
    MATRIX_PACKET_SIZE = 217, /* in units of 16 bytes */
    PRIM_OBJ_START0 = 0x13F9D, /* in units of 16 bytes from m_pstPrimStart, one for each frame buffer */
    PRIM_OBJ_START1 = 0x84C0,
    PRIM_OBJ_MEMORY_MAX = 0xB1190,
    DRAW_PRIORITY = 39,
    BG_PRIORITY_OFFSET = -5
};
#define ALPHA_BLEND 0x800000002AUL /* the GS register ALPHA */

cOriginParts gOriginParts[cPartsManager::ORIGIN_PARTS_MAX];
cPartsManager gPartsManager;
cOriginParts *pgOriginParts = gOriginParts;
cPartsManager *grPartsManager = &gPartsManager;

/* The names of the files, for the developers' machines. */
const char *partsFilePath[cPartsManager::PARTS_KIND_NUM][2] = {
    { "/muhon/room/Em/Parts/tea/", "/muhon/room/Em/Parts/tea/" },
    { "/muhon/room/Em/Parts/ude/", "/muhon/room/Em/Parts/ude/" },
    { "/muhon/room/Em/Parts/kao/", "/muhon/room/Em/Parts/kao/" },
    { "/muhon/room/Em/Parts/kat/", "/muhon/room/Em/Parts/kat/" },
    { "/muhon/room/Em/Parts/kot/", "/muhon/room/Em/Parts/kot/" },
    { "/muhon/room/Em/Parts/mae/", "/muhon/room/Em/Parts/mae/" },
    { "/muhon/room/Em/Parts/sun/", "/muhon/room/Em/Parts/sun/" },
    { "/muhon/room/Em/Parts/k01/", "/muhon/room/Em/Parts/k01/" },
    { "/muhon/room/Em/Parts/k02/", "/muhon/room/Em/Parts/k02/" },
    { "/muhon/room/Em/Parts/ata/", "/muhon/room/Em/Parts/ata/" },
    { "/muhon/room/Em/Parts/mom/", "/muhon/room/Em/Parts/mom/" },
    { "/muhon/room/Em/Parts/dou/", "/muhon/room/Em/Parts/dou/" },
    { "/muhon/room/Em/Parts/other00/", "/muhon/room/Em/Parts/other00/" },
    { "/muhon/room/Em/Parts/other01/", "/muhon/room/Em/Parts/other01/" },
    { "/muhon/room/Em/Parts/other02/", "/muhon/room/Em/Parts/other02/" },
    { "/muhon/room/Em/Parts/other03/", "/muhon/room/Em/Parts/other03/" },
    { "/muhon/room/Em/Parts/other04/", "/muhon/room/Em/Parts/other04/" },
    { "/muhon/room/Em/Parts/other05/", "/muhon/room/Em/Parts/other05/" },
    { "/muhon/room/Em/Parts/other06/", "/muhon/room/Em/Parts/other06/" },
    { "/muhon/room/Em/Parts/other07/", "/muhon/room/Em/Parts/other07/" },
};
const char *partsFileName[cPartsManager::PARTS_KIND_NUM] = {
    "tea_",
    "ude_",
    "kao_",
    "kat_",
    "kot_",
    "mae_",
    "sun_",
    "k01_",
    "k02_",
    "ata_",
    "mom_",
    "dou_",
    "other00_",
    "other01_",
    "other02_",
    "other03_",
    "other04_",
    "other05_",
    "other06_",
    "other07_",
};
const char *partsFileMdlExtension[] = { ".pmp" };
const char *partsFileTexExtension[] = { ".t32" };
/* The number of the first file of each kind on the disc. These files are empty there: the pieces come with the packs
   of cObjLoad. The kinds from PARTS_KIND_UNIQ on have no pieces; their number is that of the first kind. */
int partsFileOfs[cPartsManager::PARTS_KIND_NUM] = {
    3156, 3166, 3203, 3223, 3246, 3284, 3325, 3364, 3416, 3456, 3515, 3568,
    3156, 3156, 3156, 3156, 3156, 3156, 3156, 3156
};
int partsTexOfs[cPartsManager::PARTS_KIND_NUM] = {
    4080, 4180, 4280, 4380, 4480, 4580, 4680, 4780, 4880, 4980, 5080, 5180,
    4080, 4080, 4080, 4080, 4080, 4080, 4080, 4080
};
/* By the number of joints of a piece: where in its packet of matrices the part behind the joints begins, and its size. */
struct PARTS_MATRIX_SIZE
{
    int matOfs;
    int matNum;
};
PARTS_MATRIX_SIZE ctbl[40] = {
    { 0x20, 0xA8 },
    { 0x38, 0x93 },
    { 0x48, 0x7E },
    { 0x50, 0x69 },
    { 0x50, 0x54 },
    { 0x60, 0x54 },
    { 0x54, 0x3F },
    { 0x60, 0x3F },
    { 0x6C, 0x3F },
    { 0x78, 0x3F },
    { 0x58, 0x2A },
    { 0x60, 0x2A },
    { 0x68, 0x2A },
    { 0x70, 0x2A },
    { 0x78, 0x2A },
    { 0x80, 0x2A },
    { 0x88, 0x2A },
    { 0x90, 0x2A },
    { 0x98, 0x2A },
    { 0xA0, 0x2A },
    { 0x54, 0x15 },
    { 0x58, 0x15 },
    { 0x5C, 0x15 },
    { 0x60, 0x15 },
    { 0x64, 0x15 },
    { 0x68, 0x15 },
    { 0x6C, 0x15 },
    { 0x70, 0x15 },
    { 0x74, 0x15 },
    { 0x78, 0x15 },
    { 0x7C, 0x15 },
    { 0x80, 0x15 },
    { 0x84, 0x15 },
    { 0x88, 0x15 },
    { 0x8C, 0x15 },
    { 0x90, 0x15 },
    { 0x94, 0x15 },
    { 0x98, 0x15 },
    { 0x9C, 0x15 },
    { 0xA0, 0x15 },
};
/* By the number of joints: how many models fit into one packet. */
int numInstTbl[39] = {
    8, 7, 6, 5, 4, 4, 3, 3, 3, 3,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};
u32 *pPartsMdlTbl[cPartsManager::PARTS_KIND_MAX][cPartsManager::PARTS_FILE_MAX] __attribute__((aligned(128)));
u32 *pPartsTexTbl[cPartsManager::PARTS_KIND_MAX][cPartsManager::PARTS_FILE_MAX];

/* Creates the pieces of all loaded models. */
void cPartsManager::RelateOriginPartsWithMdb()
{
    int no = 0;

    for (int i = 0; i < cObjLoad::MDB_LIST_MAX; i++) {
        u32 data = (u32)ObjLoad.mdbList[i];
        if (data) {
            cMdb mdb(data);
            int num = mdb.getStripNum();
            for (int j = 0; j < num; j++) {
                if (mdb.getStripAddr(j)) {
                    grPartsManager->SetOriginParts(no, &pgOriginParts[no]);
                    pgOriginParts[no].SetData(j, (u32 *)data, NULL);
                    if (mdb.IsCombinationModel() == 1) {
                        pgOriginParts[no].partsKind = mdb.getPartsKindByStripNo(j);
                        pgOriginParts[no].clutNo = mdb.getClutNo(mdb.getPartsKindByStripNo(j));
                    }
                    pgOriginParts[no].PrepareRefBoneNo();
                    pgOriginParts[no].PrepareRefMesnNo();
                    pgOriginParts[no].PrepareMdbInfo();
                    no++;
                }
            }
        }
    }
}

void cPartsManager::LoadPartsDataDBM(cObj *obj, cMemory::HEAP_KIND heap, int type)
{
    cMdb mdb(obj->mdbData);

    if (mdb.IsCombinationModel()) {
        for (int i = 0; i < PARTS_KIND_NUM; i++) {
            char name[256];
            int no = mdb.getPartsNo(i);
            if (no >= 0) {
                sceSnprintf(name, sizeof(name), "%s%s%03d%s", partsFilePath[i][type], partsFileName[i], no, partsFileMdlExtension[0]);
                if (pPartsMdlTbl[i][no] == NULL)
                    pPartsMdlTbl[i][no] = (u32 *)FileReadAlloc(name, heap, NULL);
            }
        }
    }
}

void cPartsManager::LoadPartsData(cObj *obj, cMemory::HEAP_KIND heap, int type)
{
    cMdb mdb(obj->mdbData);

    if (mdb.IsCombinationModel()) {
        for (int i = 0; i < PARTS_KIND_NUM; i++) {
            int no = mdb.getPartsNo(i);
            if (no >= 0 && pPartsMdlTbl[i][no] == NULL)
                pPartsMdlTbl[i][no] = (u32 *)FileReadAlloc(partsFileOfs[i] + no, heap, NULL);
        }
    }
}

void cPartsManager::LoadPartsDataSingle(int kind, cObj *obj, cMemory::HEAP_KIND heap, int type)
{
    cMdb mdb(obj->mdbData);

    if (mdb.IsCombinationModel()) {
        int no = mdb.getPartsNo(kind);
        if (no < 0)
            return;
        if (pPartsMdlTbl[kind][no] == NULL)
            pPartsMdlTbl[kind][no] = (u32 *)FileReadAlloc(partsFileOfs[kind] + no, heap, NULL);
    }
}

void cPartsManager::ReleasePartsData(cObj *obj, cMemory::HEAP_KIND heap)
{
    cMdb mdb(obj->mdbData);

    if (mdb.IsCombinationModel()) {
        for (int i = 0; i < PARTS_KIND_NUM; i++) {
            int no = mdb.getPartsNo(i);
            if (no >= 0 && pPartsMdlTbl[i][no]) {
                Memory.freeHeap(pPartsMdlTbl[i][no], heap, 0, SOURCE_FILE, 585);
                pPartsMdlTbl[i][no] = NULL;
            }
        }
    }
}

void cPartsManager::LoadPartsData(u32 *mdbData, cMemory::HEAP_KIND heap, int type)
{
    cMdb mdb((u32)mdbData);

    if (mdb.IsCombinationModel()) {
        for (int i = 0; i < PARTS_KIND_NUM; i++) {
            int no = mdb.getPartsNo(i);
            if (no >= 0 && pPartsMdlTbl[i][no] == NULL)
                pPartsMdlTbl[i][no] = (u32 *)FileReadAlloc(partsFileOfs[i] + no, heap, NULL);
        }
    }
}

void cPartsManager::LoadPartsDataSingle(int kind, u32 *mdbData, cMemory::HEAP_KIND heap, int type)
{
    cMdb mdb((u32)mdbData);

    if (mdb.IsCombinationModel()) {
        int no = mdb.getPartsNo(kind);
        if (no < 0)
            return;
        if (pPartsMdlTbl[kind][no] == NULL)
            pPartsMdlTbl[kind][no] = (u32 *)FileReadAlloc(partsFileOfs[kind] + no, heap, NULL);
    }
}

void cPartsManager::ReleasePartsData(u32 *mdbData, cMemory::HEAP_KIND heap)
{
    cMdb mdb((u32)mdbData);

    if (mdb.IsCombinationModel()) {
        for (int i = 0; i < PARTS_KIND_MAX; i++) {
            int no = mdb.getPartsNo(i);
            if (no >= 0 && pPartsMdlTbl[i][no]) {
                Memory.freeHeap(pPartsMdlTbl[i][no], heap, 0, SOURCE_FILE, 689);
                pPartsMdlTbl[i][no] = NULL;
            }
        }
    }
}

void cPartsManager::LoadPartsTextureDBM(u32 *mdbData, cMemory::HEAP_KIND heap, int type)
{
    cMdb mdb((u32)mdbData);

    if (mdb.IsCombinationModel()) {
        for (u32 i = 0; i < PARTS_KIND_NUM; i++) {
            char name[256];
            int no = mdb.getPartsNo(i);
            if (no >= 0) {
                sceSnprintf(name, sizeof(name), "%s%s%03d%s", partsFilePath[i][type], partsFileName[i], no, partsFileTexExtension[0]);
                if (pPartsTexTbl[i][no] == NULL)
                    pPartsTexTbl[i][no] = (u32 *)FileReadAlloc(name, heap, NULL);
            }
        }
    }
}

/* The file that contains the texture of a piece; texNo -1 = none. */
void cPartsManager::GetPartsTexNo(int kind, int no, int *texKind, int *texNo)
{
    if (kind >= PARTS_KIND_UNIQ) {
        *texKind = 0;
        *texNo = -1;
        return;
    }
    PARTS_TEX_NO *list = (PARTS_TEX_NO *)((u8 *)texUniqList + texUniqList[kind]) + no;
    *texKind = list->kind;
    *texNo = list->texNo;
}

void cPartsManager::LoadPartsTexture(u32 *mdbData, cMemory::HEAP_KIND heap, int type)
{
    cMdb mdb((u32)mdbData);
    int texKind = 0;
    int texNo = 0;

    if (mdb.IsCombinationModel()) {
        for (int i = 0; i < PARTS_KIND_NUM; i++) {
            int no = mdb.getPartsNo(i);
            if (no >= 0) {
                GetPartsTexNo(i, no, &texKind, &texNo);
                if (texNo != -1) {
                    if (texKind == i && texNo == no) {
                        if (pPartsTexTbl[i][no] == NULL)
                            pPartsTexTbl[i][no] = (u32 *)FileReadAlloc(partsTexOfs[i] + no, heap, NULL);
                    } else {
                        if (pPartsTexTbl[texKind][texNo] == NULL)
                            pPartsTexTbl[texKind][texNo] = (u32 *)FileReadAlloc(partsTexOfs[texKind] + texNo, heap, NULL);
                        pPartsTexTbl[i][no] = pPartsTexTbl[texKind][texNo];
                    }
                }
            }
        }
    }
}

void cPartsManager::ReleasePartsTexure(u32 *mdbData, cMemory::HEAP_KIND heap)
{
    cMdb mdb((u32)mdbData);

    if (mdb.IsCombinationModel()) {
        for (int i = 0; i < PARTS_KIND_MAX; i++) {
            int no = mdb.getPartsNo(i);
            if (no >= 0 && pPartsTexTbl[i][no]) {
                Memory.freeHeap(pPartsTexTbl[i][no], heap, 0, SOURCE_FILE, 968);
                pPartsTexTbl[i][no] = NULL;
            }
        }
    }
}

void cPartsManager::RoomInit()
{
    sentVramNo = -1;
    if (Flg_ck(Sys.debugFlag, DBG_EM_PACK_OFF)) {
        for (int i = 0; i < PARTS_KIND_MAX; i++) {
            for (int j = 0; j < PARTS_FILE_MAX; j++)
                pPartsTexTbl[i][j] = NULL;
        }
    }
    realTimeSendFlag = NULL;
    RelateOriginPartsWithMdb();
}

void cPartsManager::InitPRTSInfo()
{
    memset(prtsInfo, -1, sizeof(prtsInfo));
    numPrtsInfo = 0;
}

void cPartsManager::SetPRTSInfo(int partsNo)
{
    int vramNo = originParts[partsNo]->vramNo;

    if (numPrtsInfo != 0) {
        for (int i = 0; i < numPrtsInfo; i++) {
            if (prtsInfo[i].vramNo == vramNo && prtsInfo[i].partsNo != partsNo)
                prtsInfo[i].vramNo = -1;
        }
        if (prtsInfo[numPrtsInfo].vramNo == -1 && prtsInfo[numPrtsInfo].partsNo == -1) {
            prtsInfo[numPrtsInfo].partsNo = partsNo;
            prtsInfo[numPrtsInfo].vramNo = vramNo;
            numPrtsInfo++;
        }
    } else {
        prtsInfo[0].partsNo = partsNo;
        prtsInfo[0].vramNo = vramNo;
        numPrtsInfo = 1;
    }
}

int cPartsManager::GetVramNoFromPRTSInfo(int partsNo)
{
    int vramNo = -1;

    for (int i = 0; i < numPrtsInfo; i++) {
        if (prtsInfo[i].partsNo == partsNo) {
            vramNo = prtsInfo[i].vramNo;
            break;
        }
    }
    return vramNo;
}

/* If several pieces use the same texture, only the last one sends it. */
void cPartsManager::PrepareRealTimeSendFlag()
{
    realTimeSendFlag = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1117) u8[numOriginParts];
    memset(realTimeSendFlag, 0, numOriginParts);
    for (int i = 0; i < numOriginParts; i++) {
        if (originParts[i]->texEachFrame) {
            for (int j = 0; j < i; j++) {
                if (originParts[j]->vramNo == originParts[i]->vramNo && originParts[j]->texEachFrame)
                    realTimeSendFlag[j] = 0;
            }
            realTimeSendFlag[i] = 1;
        } else {
            realTimeSendFlag[i] = 0;
        }
    }
}

void cPartsManager::LoadTextureUniqList()
{
    texUniqList = NULL;
    texUniqList = (int *)FileReadAlloc(FILE_PARTS_TEX_UNIQ, cMemory::HEAP_DEFAULT, NULL);
}

void cPartsManager::Release()
{
    Reset();
}

int sprMatCt = 0;
MTX proxyMat[200] __attribute__((aligned(64)));

enum
{
    SPR_MAT_MAX = 250
};

void ResetSpramMat()
{
    sprMatCt = 1;
}

/* The next free matrix. A slip: the -1 is subtracted from the address and not from the index, as it is below. Never called. */
MTX *GetSpramMat()
{
    if (sprMatCt < SPR_MAT_MAX) {
        sprMatCt++;
        return (MTX *)(sprMatCt * sizeof(MTX) + SCRATCHPAD - 1);
    }
    sprMatCt++;
    return &proxyMat[sprMatCt - 1 - SPR_MAT_MAX];
}

MTX *GetSpramMat(int no)
{
    if (no < SPR_MAT_MAX)
        return &((MTX *)SCRATCHPAD)[no];
    return &proxyMat[no - SPR_MAT_MAX];
}

/* Gives a model the pieces that were created from its file. */
void cPartsManager::SetDrawData(cObj *obj)
{
    u32 data = obj->mdbData;
    cMdb mdb(data);
    u32 num = mdb.getStripNum();

    obj->ClearOriginPartsArray();
    for (int i = 0; i < numOriginParts; i++) {
        for (u32 j = 0; j < num; j++) {
            if ((u32)pgOriginParts[i].mdb == data && pgOriginParts[i].stripNo == (int)j) {
                obj->SetOriginParts(&pgOriginParts[i]);
                pgOriginParts[i].managerNo = i;
            }
        }
    }
}

cPartsManager::cPartsManager()
{
}

cPartsManager::~cPartsManager()
{
}

void cPartsManager::Init()
{
    Reset();
}

void cPartsManager::Reset()
{
    for (int i = 0; i < ORIGIN_PARTS_MAX; i++) {
        if (originParts[i]) {
            originParts[i]->Init();
            originParts[i] = NULL;
        }
        numDraw[i] = 0;
        numDrawAlpha[i] = 0;
    }
    numOriginParts = 0;
    numInstanceParts = 0;
    if (realTimeSendFlag) {
        Memory.set_heapKindCheckFlag(0);
        delete[] realTimeSendFlag;
        realTimeSendFlag = NULL;
    }
    for (int i = 0; i < ORIGIN_PARTS_MAX; i++)
        pgOriginParts[i].Init();
    if (Flg_ck(Sys.debugFlag, DBG_EM_PACK_OFF)) {
        for (int i = 0; i < PARTS_KIND_MAX; i++) {
            for (int j = 0; j < PARTS_FILE_MAX; j++) {
                if (pPartsMdlTbl[i][j]) {
                    Memory.freeHeap(pPartsMdlTbl[i][j], cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1485);
                    pPartsMdlTbl[i][j] = NULL;
                }
            }
        }
    }
    for (int i = 0; i < PARTS_KIND_MAX; i++) {
        for (int j = 0; j < PARTS_FILE_MAX; j++)
            pPartsTexTbl[i][j] = NULL;
    }
    if (texUniqList) {
        Memory.freeHeap(texUniqList, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1511);
        texUniqList = NULL;
    }
}

void cPartsManager::SetOriginParts(int no, cOriginParts *parts)
{
    if (originParts[no] == NULL) {
        numOriginParts++;
        originParts[no] = parts;
    }
}

/* The model obj uses the piece no in this frame. */
void cPartsManager::AddInstanceParts(int no, cObj *obj, int alpha)
{
    if (alpha == 0) {
        if (numDraw[no] == DRAW_MAX - 1)
            return;
        drawList[no][numDraw[no]] = &instanceParts[numInstanceParts];
        numDraw[no]++;
    } else {
        if (numDrawAlpha[no] == DRAW_MAX - 1)
            return;
        drawListAlpha[no][numDrawAlpha[no]] = &instanceParts[numInstanceParts];
        numDrawAlpha[no]++;
    }
    (instanceParts + numInstanceParts)->obj = obj;
    (instanceParts + numInstanceParts)->originParts = originParts[no];
    numInstanceParts++;
}

/* Two tags refer to the matrices: the first to the part after the joints, the second to the start of the packet. */
void cPartsManager::SetGlobalMatrix2DMA(u8 refMeshNo, u8 numBone, QWORD *matrix, PARTS_TRANS_TAGS *tags)
{
    if (refMeshNo == cOriginParts::NO_REF_MESH)
        return;

    int matOfs = ctbl[numBone - 1].matOfs;
    int matNum = ctbl[numBone - 1].matNum;
    QWORD *mats = &matrix[matOfs] + 2;

    tags->tag[0].d[0] = ((matNum + 1) | DMATAG_REF) | DMA_ADDR(mats);
    tags->tag[0].w[2] = 0;
    tags->tag[0].w[3] = 0;
    mats->w[0] = 0;
    mats->w[1] = 0;
    mats->w[2] = VIF_SET_STCYCL(4, 4);
    mats->w[3] = VIF_SET_UNPACK_V4_32(matOfs + 1, matNum);
    tags->tag[1].d[0] = ((matOfs + 2) | DMATAG_REF) | DMA_ADDR(matrix);
    tags->tag[1].w[2] = 0;
    tags->tag[1].w[3] = 0;
    matrix->w[0] = 0;
    matrix->w[1] = 0;
    matrix->w[2] = VIF_SET_STCYCL(4, 4);
    matrix->w[3] = VIF_SET_UNPACK_V4_32(0, matOfs + 1);
}

/* How many models are drawn in this frame, and how many of them are effects. */
int g_numDrawCObj = 0;
int g_numDrawEfm = 0;
PARTS_TRANS_TAGS testTag; /* not used. GUESS: the type */

/* GUESS: the addresses of a model's four matrices, as a function of its own. */
static inline void SetMatrixPointers(cObj *obj, int &matNo)
{
    obj->worldScreenMat = GetSpramMat(matNo++);
    obj->worldClipMat = GetSpramMat(matNo++);
    obj->lightColorMat = GetSpramMat(matNo++);
    obj->lightDirMat = GetSpramMat(matNo++);
}

/* Creates the packets of all models: how often each piece is drawn, and with which matrices. */
void cPartsManager::PrepareTrans()
{
    int bufferNo = Sys.bufferNo;
    int num;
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
    /* adds every model to the lists of its pieces */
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

    /* the opaque pieces */
    for (int i = 0; i < numOriginParts; i++) {
        originParts[i]->ClearPartsTag();
        if (numDraw[i] && !(cOriginParts::m_usePrimObjMemorySize * (int)sizeof(QWORD) > PRIM_OBJ_MEMORY_MAX)) {
            originParts[i]->drawSwitch = 1;
            if (originParts[i]->texEachFrame)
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
    /* the transparent ones */
    for (int i = 0; i < numOriginParts; i++) {
        originParts[i]->ClearPartsTagAlpha();
        if (numDrawAlpha[i] && !(cOriginParts::m_usePrimObjMemorySize * (int)sizeof(QWORD) > PRIM_OBJ_MEMORY_MAX)) {
            originParts[i]->drawSwitch = 1;
            if (originParts[i]->texEachFrame)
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
    int no = 0;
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
                packet[1].w[1] = numBone * 4; /* rows of the matrices of one model */
                packet[1].w[2] = matOfs + 1; /* where the G_MATS begin */
                packet[1].w[3] = 0x80;
                boneMat = (MTX *)&packet[2];
                G_MATS *mats = (G_MATS *)(&packet[matOfs] + 3);
                for (; no < numDraw[i]; no++) {
                    inst = drawList[i][no];
                    inst->PrepareTrans(boneMat, mats);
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
                packet[1].w[1] = numBone * 4; /* rows of the matrices of one model */
                packet[1].w[2] = matOfs + 1; /* where the G_MATS begin */
                packet[1].w[3] = 0x80;
                boneMat = (MTX *)&packet[2];
                G_MATS *mats = (G_MATS *)(&packet[matOfs] + 3);
                for (; no < numDrawAlpha[i]; no++) {
                    inst = drawListAlpha[i][no];
                    inst->PrepareTrans(boneMat, mats);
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

/* Puts the packets into the drawing chain, and the textures that are sent again every frame. */
void cPartsManager::SetOT()
{
    SYSTEM_WORK *sys = &Sys;
    PARTS_PRIM_HEAD *head;
    PARTS_TAGS *tags;
    cInstanceParts *parts;
    u8 numTag;
    u8 numBone;
    u8 numInst; /* GUESS: not used; the loops begin like those of PrepareTrans(), but which table is read here for nothing is not sure */
    int bufferNo = sys->bufferNo;

    sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(1, 0);
    f32 fogA = WorldLight.fogA;
    f32 fogB = WorldLight.fogB;
    sentVramNo = -1;
    int no = 0;
    for (int i = 0; i < numOriginParts; i++) {
        if (numDraw[i] && originParts[i]->drawSwitch) {
            no = 0;
            numBone = originParts[i]->getNumRefBone();
            numInst = numInstTbl[numBone - 1];
            numTag = originParts[i]->numPartsTag;
            parts = drawList[i][0];
            for (int j = 0; j < numTag; j++, parts = drawList[i][no]) {
                tags = originParts[i]->GetPartsTag(j);
                parts->obj->GetUseMaterialNo();
                head = (PARTS_PRIM_HEAD *)originParts[i]->GetPrim(sys->bufferNo);
                head->fogA[3] = fogA;
                head->fogB[3] = fogB;
                cOtw_tag.set_ot0(tags->trans[bufferNo].tag[0].w, tags->trans[bufferNo].tag[5].w, originParts[i]->drawPriorityOffset + DRAW_PRIORITY);
                no++;
            }
            if (realTimeSendFlag && originParts[i]->texEachFrame) {
                int vramNo = GetVramNoFromPRTSInfo(i);
                if (vramNo >= 0) {
                    VRAM_INFO *info = &Vinfo[vramNo];
                    if (info->callImage[0].w[0]) {
                        ChangeTbpT32(vramNo, VinfoSub[VRAM_RTRANS0].addr);
                        cOtw_tag.set_ot0(info->callImage[0].w, info->callImage[1].w, originParts[i]->drawPriorityOffset + DRAW_PRIORITY);
                        cOtw_tag.set_ot0(info->callClut[0].w, info->callClut[1].w, originParts[i]->drawPriorityOffset + DRAW_PRIORITY);
                        sentVramNo = vramNo;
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
            numTag = originParts[i]->numPartsTagAlpha;
            parts = drawListAlpha[i][0];
            for (int j = 0; j < numTag; j++, parts = drawListAlpha[i][no]) {
                tags = originParts[i]->GetPartsTagAlpha(j);
                parts->obj->GetUseMaterialNo();
                head = (PARTS_PRIM_HEAD *)originParts[i]->GetPrim(sys->bufferNo);
                head->fogA[3] = fogA;
                head->fogB[3] = fogB;
                cOtw_tag.set_fil_ot(tags->trans[bufferNo].tag[0].w, tags->trans[bufferNo].tag[5].w, OT_FILTER_MODEL);
                no++;
            }
            if (realTimeSendFlag && realTimeSendFlag[i] && originParts[i]->numPartsTag == 0 && originParts[i]->numPartsTagAlpha != 0) {
                int vramNo = GetVramNoFromPRTSInfo(i);
                if (vramNo > 0) { /* skips texture 0, unlike above */
                    VRAM_INFO *info = &Vinfo[vramNo];
                    if (info->callImage[0].w[0]) {
                        ChangeTbpT32(vramNo, VinfoSub[VRAM_RTRANS0].addr);
                        cOtw_tag.set_fil_ot(info->callImage[0].w, info->callImage[1].w, OT_FILTER_MODEL);
                        cOtw_tag.set_fil_ot(info->callClut[0].w, info->callClut[1].w, OT_FILTER_MODEL);
                    }
                }
            }
        }
    }
}

/* The models of a cutscene are drawn after the other models, with their weapons. */
void cPartsManager::PrepareBGEvent()
{
    for (u32 i = 0; i < Event.modelNum; i++) {
        cEnemyHuman *em = Event.model[i].em;
        if (em) {
            if (Event.model[i].selfMove) {
                cPl *pl = (cPl *)em;
                pl->SetDrawPriorityOffset(BG_PRIORITY_OFFSET);
                for (int j = 0; j < cPl::WEP_MAX; j++) {
                    cPlWep *wep = pl->get_pPlWep()[j];
                    if (wep)
                        wep->SetDrawPriorityOffset(BG_PRIORITY_OFFSET);
                }
            } else {
                cEmBase *owner = (cEmBase *)em;
                owner->SetDrawPriorityOffset(BG_PRIORITY_OFFSET);
                if (owner->wep00Ptr)
                    owner->wep00Ptr->SetDrawPriorityOffset(BG_PRIORITY_OFFSET);
                if (owner->wep01Ptr)
                    owner->wep01Ptr->SetDrawPriorityOffset(BG_PRIORITY_OFFSET);
            }
        }
    }
}

void cPartsManager::RetBGEvent()
{
    for (u32 i = 0; i < Event.modelNum; i++) {
        cEnemyHuman *em = Event.model[i].em;
        if (em) {
            if (Event.model[i].selfMove) {
                cPl *pl = (cPl *)em;
                pl->SetDrawPriorityOffset(0);
                for (int j = 0; j < cPl::WEP_MAX; j++) {
                    cPlWep *wep = pl->get_pPlWep()[j];
                    if (wep)
                        wep->SetDrawPriorityOffset(0);
                }
            } else {
                cEmBase *owner = (cEmBase *)em;
                owner->SetDrawPriorityOffset(0);
                if (owner->wep00Ptr)
                    owner->wep00Ptr->SetDrawPriorityOffset(0);
                if (owner->wep01Ptr)
                    owner->wep01Ptr->SetDrawPriorityOffset(0);
            }
        }
    }
    filter_sys.on = 1;
}
