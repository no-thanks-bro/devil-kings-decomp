/* The pieces of models as they are in the file: creates the packets with which the vector unit draws them, and manages
   their memory. */
#include "cOriginParts.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "libc.h"
#include "libdma.h"

QWORD *cOriginParts::m_pstPrim = NULL;
QWORD *cOriginParts::m_pstPrimStart = NULL;
QWORD *cOriginParts::m_pstPrimEnd = NULL;
int cOriginParts::m_usePrimMemorySize = 0;
QWORD *cOriginParts::m_pstPrimScroll = NULL;
QWORD *cOriginParts::m_pstPrimScrollStart = NULL;
QWORD *cOriginParts::m_pstPrimScrollEnd = NULL;
int cOriginParts::m_usePrimScrollMemorySize = 0;
QWORD *cOriginParts::m_pstPrimScrollObj = NULL;
QWORD *cOriginParts::m_pstPrimScrollObjStart = NULL;
QWORD *cOriginParts::m_pstPrimScrollObjEnd = NULL;
int cOriginParts::m_usePrimScrollObjMemorySize = 0;
QWORD *cOriginParts::m_pstPrimScrollObjTest = NULL;
QWORD *cOriginParts::m_pstPrimScrollObjStartTest = NULL;
QWORD *cOriginParts::m_pstPrimScrollObjEndTest = NULL;
int cOriginParts::m_usePrimScrollObjMemorySizeTest = 0;
QWORD *cOriginParts::m_pstPrimObj = NULL;
QWORD *cOriginParts::m_pstPrimObjStart = NULL;
QWORD *cOriginParts::m_pstPrimObjEnd = NULL;
int cOriginParts::m_usePrimObjMemorySize = 0;
int cOriginParts::m_numUseSObjPrimInfo = 0;
int cOriginParts::m_numUseSBlkPrimInfo = 0;
int Obj_id = 0xC0;
u8 Test_id_ = 0x81;

vector<cOriginParts *> g_originPartsPointerTblScrBlk[2];
vector<cOriginParts *> g_originPartsPointerTblScrObj[2];
cOriginParts g_originPartsListTopScrBlk;
cOriginParts g_originPartsListTopScrObj;
PRIM_MEMORY_INFO gPrimMemoryInfoSObj[SOBJ_PRIM_MAX];
PRIM_MEMORY_INFO gPrimMemoryInfoSBlk[SBLK_PRIM_MAX];
cOriginParts *g_pOriginPartsListTopScrBlk;
cOriginParts *g_pOriginPartsListTopScrObj;
cOriginParts *g_pOriginPartsListEndScrBlk[2];
cOriginParts *g_pOriginPartsListEndScrObj[2];

/* How many vertices are sent to the vector unit at once. W2: the models with one vector of weights for a vertex; SCR: the scenery. */
enum
{
    VERTEX_MAX = 34,    /* two of them are the last ones of the previous packet */
    VERTEX_MAX_W2 = 35,
    VERTEX_MAX_SCR = 42,
    VERTEX_STEP = 32,
    VERTEX_STEP_W2 = 33,
    VERTEX_STEP_SCR = 40
};

/* Where the vector unit 1 gets the PARTS_PRIM_HEAD. */
enum
{
    VU1_ADDR_HEAD = 0xD4,
    VU1_ADDR_HEAD_SCR = 0x18
};

/* The flag EOP of a GIF tag: the packet ends here. Added to the number of vertices. */
enum { SCE_GIF_EOP = 0x8000 };

#define DMA_REF(addr, num) ((u32)((num) | DMATAG_REF) | DMA_ADDR(addr))
/* The GS registers of a texture. */
#define VRAM_TEX0(no) (*(u64 *)&Vinfo[no].tex0Field)
#define VRAM_MXL(no) ((*(u32 *)&Vinfo[no].tex1 & 0x1C) >> 2)
#define clearQword(p) (*(u128 *)(p) = 0)

int PRIM_MEMORY_INFO::GetUsePrimMemoryInfoNumScrollBlock()
{
    int num = 0;
    for (int i = 0; i < SBLK_PRIM_MAX; i++) {
        if (gPrimMemoryInfoSBlk[i].isUsed)
            num++;
    }
    return num;
}

int PRIM_MEMORY_INFO::GetUsePrimMemorySizeScrollBlock()
{
    int size = 0;
    for (int i = 0; i < SBLK_PRIM_MAX; i++) {
        if (gPrimMemoryInfoSBlk[i].isUsed)
            size += gPrimMemoryInfoSBlk[i].useSize[Sys.bufferNo];
    }
    return size;
}

int PRIM_MEMORY_INFO::GetUsePrimMemorySizeScrollObj()
{
    int size = 0;
    for (int i = 0; i < SOBJ_PRIM_MAX; i++) {
        if (gPrimMemoryInfoSObj[i].isUsed)
            size += gPrimMemoryInfoSObj[i].useSize[Sys.bufferNo];
    }
    return size;
}

void InitOriginPartsList()
{
    g_pOriginPartsListTopScrBlk = &g_originPartsListTopScrBlk;
    g_pOriginPartsListTopScrObj = &g_originPartsListTopScrObj;
    g_pOriginPartsListEndScrBlk[0] = g_pOriginPartsListTopScrBlk;
    g_pOriginPartsListEndScrBlk[1] = g_pOriginPartsListTopScrBlk;
    g_pOriginPartsListEndScrObj[0] = g_pOriginPartsListTopScrObj;
    g_pOriginPartsListEndScrObj[1] = g_pOriginPartsListTopScrObj;
    g_pOriginPartsListTopScrBlk->next[0] = NULL;
    g_pOriginPartsListTopScrObj->next[0] = NULL;
    g_pOriginPartsListTopScrBlk->next[1] = NULL;
    g_pOriginPartsListTopScrObj->next[1] = NULL;
}

int GetOriginPartsListSize(cOriginParts *top, int no)
{
    int size = 0;
    for (cOriginParts *parts = top->next[no]; parts; parts = parts->next[no])
        size++;
    return size;
}

void OriginPartsListPushBack(cOriginParts *top, cOriginParts **end, cOriginParts *parts, int no)
{
    /* A slip: the index is missing. This is the address of the array, never NULL. */
    if (top->next != NULL) {
        (*end)->next[no] = parts;
        *end = parts;
    } else {
        top->next[no] = parts;
        *end = parts;
    }
}

/* Returns the element after it. */
cOriginParts *OriginPartsListErase(cOriginParts *top, cOriginParts **end, cOriginParts *parts, int no)
{
    cOriginParts *prev;
    cOriginParts *cur = top->next[no];

    prev = top;
    while (cur) {
        if (cur == parts) {
            if (cur == *end)
                *end = prev;
            prev->next[no] = cur->next[no];
            cur->next[no] = NULL;
            break;
        }
        prev = cur;
        cur = cur->next[no];
    }
    return prev->next[no];
}

void cOriginParts::InitVector()
{
    InitOriginPartsList();
}

void cOriginParts::Init()
{
    mdb = NULL;
    stripNo = 0;
    env = NULL;
    managerNo = 0;
    primSize = 0;
    inDrawList[0] = 0;
    inDrawList[1] = 0;
    partsKind = 0;
    isSet = 0;
    numPartsTag = 0;
    numPartsTagAlpha = 0;
    numStrip = 0;
    texEachFrame = 0;
    drawSwitch = 1;
    numRefBone = 0;
    field_0x1b8 = 0;
    clutNo = 0;
    drawPriorityOffset = 0;
    vramNo = 0;
    texFileNo = 0;
    texFile = NULL;
    next[0] = NULL;
    next[1] = NULL;
    memset(partsTag, 0, sizeof(partsTag));
    memset(partsTagAlpha, 0, sizeof(partsTagAlpha));
    memset(strip, 0, sizeof(strip));
}

/* Finds enough consecutive free blocks in info for the strips of parts; they stay with it (primInfo). blockSize is the size of a block, max
   their number. Returns 0 if there is no space. */
int cOriginParts::GetSObjPrimMemory(cOriginParts *parts, PRIM_MEMORY_INFO *info, int *numUse, int blockSize, int max)
{
    int isFree = 1;
    int no = -1;
    int j;

    if (parts->primInfo)
        return 1;
    if (*numUse >= max)
        return 0;

    int num = parts->primSize / blockSize + 1;
    for (int i = 0; i < max; i++) {
        if (info[i].isUsed)
            continue;
        /* a slip: > instead of >=, so info[max] can be read */
        if (i + num - 1 > max) {
            isFree = 0;
            break;
        }
        for (j = 0; j < num - 1; j++) {
            isFree = 1;
            if (info[i + j + 1].isUsed) {
                isFree = 0;
                break;
            }
        }
        if (isFree == 1) {
            no = i;
            break;
        }
        i += j;
    }
    if (isFree != 1 || no == -1)
        return 0;

    parts->primInfo = &info[no];
    parts->primInfo->isFollowing = 0;
    parts->primInfo->isUsed = 1;
    parts->primInfo->isCreated[0] = 0;
    parts->primInfo->isCreated[1] = 0;
    parts->primInfo->useSize[0] = 0;
    parts->primInfo->useSize[1] = 0;
    parts->primInfo->followingNum = num - 1;
    parts->primInfo->parts = parts;
    (*numUse)++;
    for (int i = no + 1; i < no + num; i++) {
        info[i].isFollowing = 1;
        info[i].isUsed = 1;
        info[i].isCreated[0] = 0;
        info[i].isCreated[1] = 0;
        info[i].useSize[0] = 0;
        info[i].useSize[1] = 0;
        info[i].followingNum = 0;
        info[i].parts = parts;
        (*numUse)++;
    }
    return 1;
}

void cOriginParts::SetDrawListScrBlk(cOriginParts *parts, int no)
{
    if (!parts->inDrawList[no]) {
        OriginPartsListPushBack(g_pOriginPartsListTopScrBlk, &g_pOriginPartsListEndScrBlk[no], parts, no);
        parts->inDrawList[no] = 1;
    }
}

/* Frees the memory of the pieces that were drawn in the last frame but are not drawn in this one. */
void cOriginParts::ReturnSObjPrimMemoryScrBlk()
{
    int no = Sys.bufferNo;
    int oldNo = no ^ 1;
    cOriginParts *parts;
    cOriginParts *old;

    for (parts = g_pOriginPartsListTopScrBlk->next[no]; parts; parts = parts->next[no]) {
        for (old = g_pOriginPartsListTopScrBlk->next[oldNo]; old; old = old->next[oldNo]) {
            if (parts == old) {
                old->inDrawList[oldNo] = 0;
                OriginPartsListErase(g_pOriginPartsListTopScrBlk, &g_pOriginPartsListEndScrBlk[oldNo], old, oldNo);
                break;
            }
        }
    }
    old = g_pOriginPartsListTopScrBlk->next[oldNo];
    while (old) {
        old->inDrawList[oldNo] = 0;
        ReturnSObjPrimMemory(old, &m_numUseSBlkPrimInfo);
        old = OriginPartsListErase(g_pOriginPartsListTopScrBlk, &g_pOriginPartsListEndScrBlk[oldNo], old, oldNo);
    }
}

void cOriginParts::SetDrawListScrObj(cOriginParts *parts, int no)
{
    if (!parts->inDrawList[no]) {
        OriginPartsListPushBack(g_pOriginPartsListTopScrObj, &g_pOriginPartsListEndScrObj[no], parts, no);
        parts->inDrawList[no] = 1;
    }
}

void cOriginParts::ReturnSObjPrimMemoryScrObj()
{
    int no = Sys.bufferNo;
    int oldNo = no ^ 1;
    cOriginParts *parts;
    cOriginParts *old;

    for (parts = g_pOriginPartsListTopScrObj->next[no]; parts; parts = parts->next[no]) {
        for (old = g_pOriginPartsListTopScrObj->next[oldNo]; old; old = old->next[oldNo]) {
            if (parts == old) {
                old->inDrawList[oldNo] = 0;
                OriginPartsListErase(g_pOriginPartsListTopScrObj, &g_pOriginPartsListEndScrObj[oldNo], old, oldNo);
                break;
            }
        }
    }
    old = g_pOriginPartsListTopScrObj->next[oldNo];
    while (old) {
        old->inDrawList[oldNo] = 0;
        ReturnSObjPrimMemory(old, &m_numUseSObjPrimInfo);
        old = OriginPartsListErase(g_pOriginPartsListTopScrObj, &g_pOriginPartsListEndScrObj[oldNo], old, oldNo);
    }
}

void cOriginParts::ReturnSObjPrimMemory(cOriginParts *parts, int *numUse)
{
    if (parts->primInfo) {
        PRIM_MEMORY_INFO *info = parts->primInfo + 1;
        for (int i = 0; i < parts->primInfo->followingNum; i++, info++) {
            info->isUsed = 0;
            info->isCreated[0] = 0;
            info->isCreated[1] = 0;
            info->prim = NULL;
            info->useSize[0] = 0;
            info->useSize[1] = 0;
            info->followingNum = 0;
            info->parts = NULL;
            (*numUse)--;
        }
        parts->primInfo->isUsed = 0;
        parts->primInfo->isCreated[0] = 0;
        parts->primInfo->isCreated[1] = 0;
        parts->primInfo->prim = NULL;
        parts->primInfo->useSize[0] = 0;
        parts->primInfo->useSize[1] = 0;
        parts->primInfo->followingNum = 0;
        parts->primInfo->parts = NULL;
        parts->primInfo = NULL;
        (*numUse)--;
    }
}

void cOriginParts::ResetStatics()
{
    m_pstPrim = NULL;
    m_pstPrimStart = NULL;
    m_pstPrimEnd = NULL;
    m_usePrimMemorySize = 0;
    m_pstPrimScroll = NULL;
    m_pstPrimScrollStart = NULL;
    m_pstPrimScrollEnd = NULL;
    m_usePrimScrollMemorySize = 0;
    m_pstPrimScrollObj = NULL;
    m_pstPrimScrollObjStart = NULL;
    m_pstPrimScrollObjEnd = NULL;
    m_usePrimScrollObjMemorySize = 0;
    m_pstPrimScrollObjTest = NULL;
    m_pstPrimScrollObjStartTest = NULL;
    m_pstPrimScrollObjEndTest = NULL;
    m_usePrimScrollObjMemorySizeTest = 0;
    m_pstPrimObj = NULL;
    m_pstPrimObjStart = NULL;
    m_pstPrimObjEnd = NULL;
    m_usePrimObjMemorySize = 0;
}

void cOriginParts::ReleasePrimMemoryInfo()
{
    memset(gPrimMemoryInfoSObj, 0, sizeof(gPrimMemoryInfoSObj));
    memset(gPrimMemoryInfoSBlk, 0, sizeof(gPrimMemoryInfoSBlk));
}

/* Divides mem: the ground for frame buffer 1, then for 0, then the scenery models in the same order. */
void cOriginParts::PreparePrimMemory(void *mem)
{
    int i;

    ResetStatics();
    m_pstPrim = (QWORD *)mem;
    m_pstPrimStart = (QWORD *)mem;
    m_pstPrimEnd = (QWORD *)mem;

    ResetPrimMemory(gPrimMemoryInfoSObj, &m_numUseSObjPrimInfo, SOBJ_PRIM_SIZE, SOBJ_PRIM_MAX);
    m_pstPrimScrollObjStart = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2 + SOBJ_PRIM_MAX * SOBJ_PRIM_SIZE;
    m_pstPrimScrollObj = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2 + SOBJ_PRIM_MAX * SOBJ_PRIM_SIZE;
    m_pstPrimScrollObjEnd = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2 + SOBJ_PRIM_MAX * SOBJ_PRIM_SIZE;
    m_usePrimScrollObjMemorySize = 0;
    for (i = 0; i < SOBJ_PRIM_MAX; i++) {
        gPrimMemoryInfoSObj[i].primStart[0] = m_pstPrimScrollObj;
        AddPrimScrollObj(SOBJ_PRIM_SIZE);
    }
    m_pstPrimScrollObj = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2;
    m_pstPrimScrollObjStart = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2;
    m_pstPrimScrollObjEnd = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE * 2;
    m_usePrimScrollObjMemorySize = 0;
    for (i = 0; i < SOBJ_PRIM_MAX; i++) {
        gPrimMemoryInfoSObj[i].primStart[1] = m_pstPrimScrollObj;
        AddPrimScrollObj(SOBJ_PRIM_SIZE);
    }

    ResetPrimMemory(gPrimMemoryInfoSBlk, &m_numUseSBlkPrimInfo, SBLK_PRIM_SIZE, SBLK_PRIM_MAX);
    m_pstPrimScrollStart = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE;
    m_pstPrimScroll = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE;
    m_pstPrimScrollEnd = m_pstPrimStart + SBLK_PRIM_MAX * SBLK_PRIM_SIZE;
    m_usePrimScrollMemorySize = 0;
    for (i = 0; i < SBLK_PRIM_MAX; i++) {
        gPrimMemoryInfoSBlk[i].primStart[0] = m_pstPrimScroll;
        AddPrimScroll(SBLK_PRIM_SIZE);
    }
    m_pstPrimScroll = m_pstPrimStart;
    m_pstPrimScrollStart = m_pstPrimStart;
    m_pstPrimScrollEnd = m_pstPrimStart;
    m_usePrimScrollMemorySize = 0;
    for (i = 0; i < SBLK_PRIM_MAX; i++) {
        gPrimMemoryInfoSBlk[i].primStart[1] = m_pstPrimScroll;
        AddPrimScroll(SBLK_PRIM_SIZE);
    }
}

void cOriginParts::ResetPrimMemory(PRIM_MEMORY_INFO *info, int *numUse, int size, int num)
{
    *numUse = 0;
    for (int i = 0; i < num; i++) {
        info[i].isUsed = 0;
        info[i].primStart[0] = NULL;
        info[i].primStart[1] = NULL;
        info[i].isCreated[0] = 0;
        info[i].isCreated[1] = 0;
        info[i].prim = NULL;
        info[i].isFollowing = 0;
        info[i].useSize[0] = size;
        info[i].useSize[1] = size;
        info[i].followingNum = 0;
        info[i].parts = NULL;
    }
}

void cOriginParts::CalcUsePrimMemorySize()
{
    int step = VERTEX_STEP_SCR;
    cMdbStrip data(strip[stripNo]);
    primSize = data.getPacketSize() * (data.getVertexNum() / step + 1) + (sizeof(PARTS_ENV_NC_TAGS) + sizeof(PARTS_PRIM_HEAD)) / 16 + 1;
}

/* Adds room for num packets. */
static inline void AddPrimSize(int &size, int num)
{
    size += num;
}

/* Room for all strips of the model, each with its own registers. */
void cOriginParts::CalcUsePrimMemorySizeTest()
{
    int size = sizeof(PARTS_PRIM_HEAD) / 16;
    cMdb file((u32)mdb);
    for (u32 i = 0; i < file.getStripNum(); i++) {
        int step = VERTEX_STEP_SCR;
        cMdbStrip data(strip[i]);
        /* GUESS: the single numbers. The game shows only that there are eight of them, 12 together. */
        AddPrimSize(size, 1);
        AddPrimSize(size, 1);
        AddPrimSize(size, 1);
        AddPrimSize(size, 1);
        AddPrimSize(size, 2);
        AddPrimSize(size, 2);
        AddPrimSize(size, 2);
        AddPrimSize(size, 2);
        AddPrimSize(size, data.getPacketSize() * (data.getVertexNum() / step + 1));
        AddPrimSize(size, 1);
    }
    primSize = size;
}

cOriginParts::cOriginParts()
{
}

cOriginParts::~cOriginParts()
{
}

void cOriginParts::SetData(int no, u32 *data, u32 *)
{
    if (isSet == 1)
        return;

    stripNo = no;
    mdb = data;
    cMdb file((u32)data);
    u32 num = file.getStripNum();
    for (u32 i = 0; i < num; i++) {
        strip[numStrip] = (MDB_STRIP *)file.getStripAddr(i);
        numStrip++;
    }

    cMdbStrip cur(strip[stripNo]);
    textureNo = cur.getTextureNo();
    vertexNum = cur.getVertexNum();
    vertexPtr = cur.getVertexPtr();
    normalPtr = cur.getNormalPtr();
    stPtr = cur.getStPtr();
    weightPtr = cur.getWeightPtr();
    colorPtr = cur.getColorPtr();
    isSet = 1;
}

void cOriginParts::SetPartsTag(PARTS_TAGS *tag, int size)
{
    tag->matrix[Sys.bufferNo] = m_pstPrimObj;
    AddPrimObj(size);
    if (numPartsTag < PARTS_TAG_MAX) {
        partsTag[numPartsTag] = tag;
        numPartsTag++;
    }
}

void cOriginParts::SetPartsTagAlpha(PARTS_TAGS *tag, int size)
{
    tag->matrix[Sys.bufferNo] = m_pstPrimObj;
    AddPrimObj(size);
    if (numPartsTagAlpha < PARTS_TAG_MAX) {
        partsTagAlpha[numPartsTagAlpha] = tag;
        numPartsTagAlpha++;
    }
}

void cOriginParts::ClearPartsTag()
{
    numPartsTag = 0;
}

void cOriginParts::ClearPartsTagAlpha()
{
    numPartsTagAlpha = 0;
}

void cOriginParts::SetPartsTagScroll(PARTS_TAGS *tag, int size)
{
    tag->matrix[Sys.bufferNo] = m_pstPrimScrollObjTest;
    m_pstPrimScrollObjTest += size;
    m_pstPrimScrollObjEndTest = m_pstPrimScrollObjTest;
    m_usePrimScrollObjMemorySizeTest += size;
}

void cOriginParts::SetPartsTagScrollObj(PARTS_TAGS *tag, int size)
{
    tag->matrix[Sys.bufferNo] = m_pstPrimScrollObjTest;
    m_pstPrimScrollObjTest += size;
    m_pstPrimScrollObjEndTest = m_pstPrimScrollObjTest;
    m_usePrimScrollObjMemorySizeTest += size;
}

void cOriginParts::PrepareMdbInfo()
{
    cMdb file((u32)mdb);
    isWeighted = file.cMdb::isWeightedModel();
    numRefWeight = file.cMdb::getNumRefWeight();
}

u32 cOriginParts::getVertexPtr()
{
    cMdbStrip data(strip[stripNo]);
    return data.getVertexPtr();
}

u32 cOriginParts::getNormalPtr()
{
    cMdbStrip data(strip[stripNo]);
    return data.getNormalPtr();
}

u32 cOriginParts::getStPtr()
{
    cMdbStrip data(strip[stripNo]);
    return data.getStPtr();
}

u32 cOriginParts::getColorPtr()
{
    cMdbStrip data(strip[stripNo]);
    return data.getColorPtr();
}

u32 cOriginParts::getWeightPtr()
{
    cMdbStrip data(strip[stripNo]);
    return data.getWeightPtr();
}

int cOriginParts::getVertexNum()
{
    cMdbStrip data(strip[stripNo]);
    return data.getVertexNum();
}

int cOriginParts::getTextureNo()
{
    cMdbStrip data(strip[stripNo]);
    return data.getTextureNo();
}

void cOriginParts::PrepareRefMesnNo()
{
    cMdb file((u32)mdb);
    cMdbStrip data(strip[stripNo]);
    if (!file.isExistMeshTbl()) {
        refMeshNo = NO_REF_MESH;
        return;
    }
    refMeshNo = data.getRefMeshNo();
}

int cOriginParts::getRefBoneNo(int no)
{
    cMdb file((u32)mdb);
    MDB_MESH_TBL *tbl = (MDB_MESH_TBL *)file.getMeshTblPtr();
    cMdbStrip data(strip[stripNo]);
    int meshNo = data.getRefMeshNo();
    int boneNo;

    if (!file.isExistMeshTbl())
        return 0xFF;
    if (file.IsCombinationModel())
        boneNo = file.getRefBoneNo(stripNo, no);
    else
        boneNo = ((u8 *)tbl + tbl->mesh[meshNo].boneNo)[no];
    return boneNo;
}

u8 cOriginParts::getNumRefBone(int meshNo)
{
    cMdb file((u32)mdb);
    MDB_MESH_TBL *tbl = (MDB_MESH_TBL *)file.getMeshTblPtr();
    u8 num;

    if (!file.isExistMeshTbl())
        return 0xFF;
    if (file.IsCombinationModel())
        num = file.getNumRefBone(stripNo);
    else
        num = tbl->mesh[meshNo].boneNum;
    return num;
}

u8 cOriginParts::getNumRefBone()
{
    return numRefBone;
}

void cOriginParts::PrepareRefBoneNo()
{
    cMdbStrip data(strip[stripNo]);
    int meshNo = data.getRefMeshNo();
    if (meshNo == NO_REF_MESH)
        return;

    int num = getNumRefBone(meshNo);
    numRefBone = num;
    for (int i = 0; i < num; i++)
        refBoneNo[i] = getRefBoneNo(i);
}

/* The chain sends the program of the vector unit (prog0) and the commands that start it and divide its memory into
   two buffers (prog1), then calls the packets of the piece. */
void cOriginParts::InitDMATag(PARTS_TAGS *tags, QWORD *prog0, QWORD *prog0End, QWORD *prog1, QWORD *prog1End, int)
{
    PARTS_TRANS_TAGS *trans = &tags->trans[Sys.bufferNo];

    trans->tag[2].d[0] = ((prog0End - prog0) | DMATAG_REF) | DMA_ADDR(prog0);
    trans->tag[2].w[2] = 0;
    trans->tag[2].w[3] = 0;
    trans->tag[3].d[0] = ((prog1End - prog1) | DMATAG_REF) | DMA_ADDR(prog1);
    trans->tag[3].w[2] = 0;
    trans->tag[3].w[3] = 0;
    trans->tag[4].d[0] = DMA_ADDR(env) | DMATAG_CALL;
    trans->tag[4].w[2] = 0;
    trans->tag[4].w[3] = 0;
    trans->tag[5].d[0] = DMATAG_END;
    trans->tag[5].w[2] = 0;
    trans->tag[5].w[3] = VIF_FLUSH;
}

/* A tag of the drawing chain, followed by the two commands for the vector unit. */
static inline void SetDmaTag(QWORD *p, u64 tag, u32 vif0, u32 vif1)
{
    p->d[0] = tag;
    p->w[2] = vif0;
    p->w[3] = vif1;
}

/* Creates the packets of a piece: its strips go, VERTEX_MAX vertices at once, from the model straight to the vector unit. */
QWORD *cOriginParts::CreateDmaPrimData(int, int abe, int fge)
{
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)m_pstPrimObj;
    QWORD *p;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD, 3);
    head->field_0x10 = 1;
    head->id = Obj_id;
    Obj_id++;
    p = AddPrimObj(sizeof(*head) / 16);

    int num = vertexNum;
    u32 vertex = vertexPtr;
    u32 normal = normalPtr;
    u32 st = stPtr;
    u32 weight = weightPtr;
    u32 color = colorPtr;

    do {
        u32 n;
        if (num >= VERTEX_MAX)
            n = VERTEX_MAX;
        else
            n = num;
        SetDmaTag(p, DMATAG_CNT | 2, VIF_SET_STCYCL(4, 4), VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2));
        p = AddPrimObj(1);
        p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = AddPrimObj(1);
        p->d[0] = SCE_GIF_SET_TAG(n, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = AddPrimObj(1);

        int pitch = color ? 6 : 5;
        int no = 0;
        p->d[0] = DMA_REF(vertex, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n);
        p = AddPrimObj(1);
        p->d[0] = DMA_REF(normal, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n);
        p = AddPrimObj(1);
        if (color) {
            p->d[0] = DMA_REF(color, n);
            p->w[2] = VIF_SET_STCYCL(1, pitch);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n);
            p = AddPrimObj(1);
        }
        p->d[0] = DMA_REF(st, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n);
        p = AddPrimObj(1);
        p->d[0] = DMA_REF(weight, n * 2);
        p->w[2] = VIF_SET_STCYCL(2, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n * 2);
        p = AddPrimObj(1);

        num -= VERTEX_STEP;
        vertex += VERTEX_STEP * sizeof(VEC);
        normal += VERTEX_STEP * sizeof(VEC);
        st += VERTEX_STEP * sizeof(VEC);
        weight += VERTEX_STEP * 2 * sizeof(VEC);
        if (color)
            color += VERTEX_STEP * sizeof(VEC);

        p->d[0] = DMATAG_REF;
        p->w[2] = VIF_MSCNT;
        p->w[3] = VIF_SET_STCYCL(4, 4);
        p = AddPrimObj(1);
    } while (num > 0);

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    p = AddPrimObj(1);
    return p;
}

/* Makes the two entries that a texture with 16 colours needs: first all its palettes are loaded, then one is chosen. */
QWORD *cOriginParts::SetClutTag(QWORD *p, int no)
{
    VRAM_INFO *tex = &Vinfo[vramNo + textureNo];

    if (tex->tex0Field.PSM == SCE_GS_PSMT8) {
        p->d[0] = tex->tex0;
        p->d[1] = SCE_GS_TEX0_1;
        p++;
        p->d[0] = tex->tex0;
        p->d[1] = SCE_GS_TEX0_1;
    } else if (tex->tex0Field.PSM == SCE_GS_PSMT4) {
        tex->tex0Field.PSM = SCE_GS_PSMT8;
        tex->tex0Field.CLD = CLD_LOAD;
        p->d[0] = tex->tex0;
        p->d[1] = SCE_GS_TEX0_1;
        p++;
        tex->tex0Field.PSM = SCE_GS_PSMT4;
        if (no < 0)
            tex->tex0Field.CSA = clutNo;
        else
            tex->tex0Field.CSA = no;
        tex->tex0Field.CLD = 4;
        p->d[0] = tex->tex0;
        p->d[1] = SCE_GS_TEX0_1;
    }
    return p + 1;
}

void cOriginParts::SetClutData(PARTS_ENV_TAGS *env, int no)
{
    int texNo = vramNo + textureNo;

    if (Vinfo[texNo].tex0Field.PSM == SCE_GS_PSMT8) {
        env->tex0Load.DATA = VRAM_TEX0(texNo);
        env->tex0Load.ADDR = SCE_GS_TEX0_1;
        env->tex0.DATA = VRAM_TEX0(texNo);
        env->tex0.ADDR = SCE_GS_TEX0_1;
    } else if (Vinfo[texNo].tex0Field.PSM == SCE_GS_PSMT4) {
        Vinfo[texNo].tex0Field.PSM = SCE_GS_PSMT8;
        Vinfo[texNo].tex0Field.CSA = 0;
        Vinfo[texNo].tex0Field.CLD = CLD_LOAD;
        env->tex0Load.DATA = VRAM_TEX0(texNo);
        env->tex0Load.ADDR = SCE_GS_TEX0_1;
        Vinfo[texNo].tex0Field.PSM = SCE_GS_PSMT4;
        Vinfo[texNo].tex0Field.CSA = no;
        Vinfo[texNo].tex0Field.CLD = 4;
        env->tex0.DATA = VRAM_TEX0(texNo);
        env->tex0.ADDR = SCE_GS_TEX0_1;
    }
}

void cOriginParts::CreateDmaData(u64 alpha, int, int no, int a, int abe, int fge)
{
    if (!mdb)
        return;

    int texNo = vramNo + textureNo;
    field_0x1b8 = a;
    PARTS_ENV_NC_TAGS *env = (PARTS_ENV_NC_TAGS *)m_pstPrimObj;
    this->env = (QWORD *)env;
    env->dmaTag.d[0] = DMATAG_CNT | 7;
    env->dmaTag.w[2] = VIF_FLUSH;
    env->dmaTag.w[3] = VIF_DIRECT | 7;
    env->gifTag.d[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    env->gifTag.w[2] = SCE_GIF_REG_AD;
    env->gifTag.w[3] = 0;
    env->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    env->test.ADDR = SCE_GS_TEST_1;
    env->tex0.DATA = VRAM_TEX0(texNo);
    env->tex0.ADDR = SCE_GS_TEX0_1;
    env->tex1.DATA = SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_LINEAR, 1, 0, -200);
    env->tex1.ADDR = SCE_GS_TEX1_1;
    env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
    env->fogcol.ADDR = SCE_GS_FOGCOL;
    env->alpha.DATA = alpha;
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;

    QWORD *p = AddPrimObj(sizeof(*env) / 16);
    prim[no] = p;
    env->dmaTag.d[0] = DMA_ADDR(p) | (DMATAG_CALL | 7);
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;

    p = CreateDmaPrimData(stripNo, abe, fge);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
}

/* CreateDmaPrimData() with one vector of weights for a vertex instead of two. */
QWORD *cOriginParts::CreateDmaPrimDataW2(int, int fge, int abe)
{
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)m_pstPrimObj;
    QWORD *p;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD, 3);
    head->field_0x10 = 1;
    head->id = Obj_id;
    Obj_id++;
    p = AddPrimObj(sizeof(*head) / 16);

    int num = vertexNum;
    u32 vertex = vertexPtr;
    u32 normal = normalPtr;
    u32 st = stPtr;
    u32 weight = weightPtr;
    u32 color = colorPtr;

    do {
        u32 n;
        if (num >= VERTEX_MAX_W2)
            n = VERTEX_MAX_W2;
        else
            n = num;

        p->d[0] = DMATAG_CNT | 1;
        p->w[2] = VIF_SET_STCYCL(4, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 1);
        p = AddPrimObj(1);
        p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = AddPrimObj(1);

        int pitch = color ? 5 : 4;
        int no = 0;
        p->d[0] = DMA_REF(vertex, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 6), n);
        p = AddPrimObj(1);
        p->d[0] = DMA_REF(normal, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 6), n);
        p = AddPrimObj(1);
        if (color) {
            p->d[0] = DMA_REF(color, n);
            p->w[2] = VIF_SET_STCYCL(1, pitch);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 6), n);
            p = AddPrimObj(1);
        }
        p->d[0] = DMA_REF(st, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 6), n);
        p = AddPrimObj(1);
        p->d[0] = DMA_REF(weight, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 6), n);
        p = AddPrimObj(1);

        num -= VERTEX_STEP_W2;
        vertex += VERTEX_STEP_W2 * sizeof(VEC);
        normal += VERTEX_STEP_W2 * sizeof(VEC);
        st += VERTEX_STEP_W2 * sizeof(VEC);
        weight += VERTEX_STEP_W2 * sizeof(VEC);
        if (color)
            color += VERTEX_STEP_W2 * sizeof(VEC);

        p->d[0] = DMATAG_REF;
        p->w[2] = VIF_MSCNT;
        p->w[3] = VIF_SET_STCYCL(4, 4);
        p = AddPrimObj(1);
    } while (num > 0);

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    p = AddPrimObj(1);
    return p;
}

void cOriginParts::CreateDmaDataW2(u64 alpha, int clut, int no, int a, int fge, int abe)
{
    if (!mdb)
        return;

    cMdb file((u32)mdb);
    field_0x1b8 = a;
    QWORD *p = m_pstPrimObj;
    this->env = p;
    PARTS_ENV_TAGS *env = (PARTS_ENV_TAGS *)p;
    env->dmaTag.d[0] = DMATAG_CNT | 8;
    env->dmaTag.w[2] = VIF_FLUSH;
    env->dmaTag.w[3] = VIF_DIRECT | 8;
    env->gifTag.d[0] = SCE_GIF_SET_TAG(7, 1, 0, 0, 0, 1);
    env->gifTag.w[2] = SCE_GIF_REG_AD;
    env->gifTag.w[3] = 0;
    env->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    env->test.ADDR = SCE_GS_TEST_1;
    if (clut == 0)
        SetClutData(env, clutNo);
    else
        SetClutData(env, clut);
    env->tex1.DATA = SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_LINEAR, 1, 0, -200);
    env->tex1.ADDR = SCE_GS_TEX1_1;
    env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
    env->fogcol.ADDR = SCE_GS_FOGCOL;
    env->alpha.DATA = alpha;
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;

    p = AddPrimObj(sizeof(*env) / 16);
    prim[no] = p;
    env->dmaTag.d[0] = DMA_ADDR(p) | (DMATAG_CALL | 8);
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;

    p = CreateDmaPrimDataW2(stripNo, fge, abe);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
}

/* CreateDmaPrimData() for the ground, which has no weights; the vector unit gets the tag of a strip and the one of a
   fan, which it uses for triangles that it has to clip. */
QWORD *cOriginParts::CreateDmaPrimDataScrollBlock(int, int fge, int abe)
{
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)primInfo->prim;
    QWORD *p;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD_SCR, 3);
    head->field_0x10 = 1;
    head->id = Test_id_;
    Test_id_++;
    int num = vertexNum;
    u32 vertex = vertexPtr;
    u32 normal = normalPtr;
    u32 st = stPtr;
    u32 color = colorPtr;
    p = primInfo->AddPrim(sizeof(*head) / 16);

    do {
        u32 n;
        if (num >= VERTEX_MAX_SCR)
            n = VERTEX_MAX_SCR;
        else
            n = num;

        p->d[0] = DMATAG_CNT | 2;
        p->w[2] = VIF_SET_STCYCL(4, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2);
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);

        p->d[0] = DMA_REF(vertex, n);
        p->w[2] = VIF_SET_STCYCL(1, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 2, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(normal, n);
        p->w[2] = VIF_SET_STCYCL(1, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 3, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(color, n);
        p->w[2] = VIF_SET_STCYCL(1, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 4, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(st, n);
        p->w[2] = VIF_SET_STCYCL(1, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 5, n);
        p = primInfo->AddPrim(1);

        num -= VERTEX_STEP_SCR;
        vertex += VERTEX_STEP_SCR * sizeof(VEC);
        normal += VERTEX_STEP_SCR * sizeof(VEC);
        st += VERTEX_STEP_SCR * sizeof(VEC);
        color += VERTEX_STEP_SCR * sizeof(VEC);

        p->d[0] = DMATAG_REF;
        p->w[2] = VIF_MSCNT;
        p->w[3] = VIF_SET_STCYCL(4, 4);
        p = primInfo->AddPrim(1);
    } while (num > 0);

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    p = primInfo->AddPrim(1);
    return p;
}

/* The packet of a piece of the ground: its GS registers, then a call of its strips. The strips never change and are created once for each
   frame buffer; after that only the colour of the fog is written again. */
void cOriginParts::CreateDmaDataScrollBlock(int fge, int abe)
{
    PARTS_ENV_NC_TAGS *env;
    QWORD *p;

    if (primInfo->isCreated[Sys.bufferNo] == 1) {
        this->env = primInfo->primStart[Sys.bufferNo];
        p = this->env;
        env = (PARTS_ENV_NC_TAGS *)p;
        env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
        env->fogcol.ADDR = SCE_GS_FOGCOL;
        return;
    }

    this->env = primInfo->primStart[Sys.bufferNo];
    p = this->env;
    primInfo->prim = p;
    if (!mdb)
        return;

    env = (PARTS_ENV_NC_TAGS *)p;
    env->dmaTag.d[0] = DMATAG_CNT | 7;
    env->dmaTag.w[2] = VIF_FLUSH;
    env->dmaTag.w[3] = VIF_DIRECT | 7;
    env->gifTag.d[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    env->gifTag.w[2] = SCE_GIF_REG_AD;
    env->gifTag.w[3] = 0;
    env->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    env->test.ADDR = SCE_GS_TEST_1;
    int texNo = vramNo + textureNo;
    env->tex0.DATA = VRAM_TEX0(texNo);
    env->tex0.ADDR = SCE_GS_TEX0_1;
    u32 mxl = VRAM_MXL(texNo);
    env->tex1.DATA = SCE_GS_SET_TEX1(0, mxl, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_NEAREST, 1, 0, -110);
    env->tex1.ADDR = SCE_GS_TEX1_1;
    env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
    env->fogcol.ADDR = SCE_GS_FOGCOL;
    env->alpha.DATA = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0x80);
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;

    p = primInfo->AddPrim(sizeof(*env) / 16);
    env->dmaTag.d[0] = DMA_ADDR(p) | (DMATAG_CALL | 7);
    prim[Sys.bufferNo] = p;
    p = CreateDmaPrimDataScrollBlock(stripNo, fge, abe);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;
    primInfo->isCreated[Sys.bufferNo] = 1;
}

/* All strips of the model in one chain, each behind its own texture. */
QWORD *cOriginParts::CreateDmaPrimDataScrollBlockTest(int, int fge, int abe)
{
    cMdb file((u32)mdb);
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)primInfo->prim;
    QWORD *p;
    int num;
    u32 vertex;
    u32 normal;
    u32 st;
    u32 color;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD_SCR, 3);
    p = primInfo->AddPrim(sizeof(*head) / 16);

    for (u32 i = 0; i < file.getStripNum(); i++) {
        cMdbStrip data(strip[i]);
        int texNo = vramNo + data.getTextureNo();

        p->d[0] = DMATAG_CNT | 3;
        p->w[2] = VIF_FLUSH;
        p->w[3] = VIF_DIRECT | 3;
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
        p->w[2] = SCE_GIF_REG_AD | SCE_GIF_REG_AD << 4;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);
        p->d[0] = VRAM_TEX0(texNo);
        p->d[1] = SCE_GS_TEX0_1;
        p = primInfo->AddPrim(1);
        u32 mxl = VRAM_MXL(texNo);
        p->d[0] = SCE_GS_SET_TEX1(0, mxl, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_NEAREST, 1, 0, -110);
        p->d[1] = SCE_GS_TEX1_1;
        p = primInfo->AddPrim(1);

        num = data.getVertexNum();
        vertex = data.getVertexPtr();
        normal = data.getNormalPtr();
        color = data.getColorPtr();
        st = data.getStPtr();

        do {
            u32 n;
            if (num >= VERTEX_MAX_SCR)
                n = VERTEX_MAX_SCR;
            else
                n = num;

            p->d[0] = DMATAG_CNT | 2;
            p->w[2] = VIF_SET_STCYCL(4, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2);
            p = primInfo->AddPrim(1);
            p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
            p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
            p->w[3] = 0;
            p = primInfo->AddPrim(1);
            p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
            p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
            p->w[3] = 0;
            p = primInfo->AddPrim(1);

            p->d[0] = DMA_REF(vertex, n);
            p->w[2] = VIF_SET_STCYCL(1, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 2, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(normal, n);
            p->w[2] = VIF_SET_STCYCL(1, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 3, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(color, n);
            p->w[2] = VIF_SET_STCYCL(1, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 4, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(st, n);
            p->w[2] = VIF_SET_STCYCL(1, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 5, n);
            p = primInfo->AddPrim(1);

            num -= VERTEX_STEP_SCR;
            vertex += VERTEX_STEP_SCR * sizeof(VEC);
            normal += VERTEX_STEP_SCR * sizeof(VEC);
            st += VERTEX_STEP_SCR * sizeof(VEC);
            color += VERTEX_STEP_SCR * sizeof(VEC);

            p->d[0] = DMATAG_REF;
            p->w[2] = VIF_MSCNT;
            p->w[3] = VIF_SET_STCYCL(4, 4);
            p = primInfo->AddPrim(1);
        } while (num > 0);
    }

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    p = primInfo->AddPrim(1);
    return p;
}

/* CreateDmaDataScrollBlock() for a whole model as one piece. This is the version in use. */
void cOriginParts::CreateDmaDataScrollBlockTest(int fge, int abe)
{
    PARTS_ENV_NC_TAGS *env;
    QWORD *p;

    if (primInfo->isCreated[Sys.bufferNo] == 1) {
        this->env = primInfo->primStart[Sys.bufferNo];
        p = this->env;
        env = (PARTS_ENV_NC_TAGS *)p;
        env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
        env->fogcol.ADDR = SCE_GS_FOGCOL;
        return;
    }

    this->env = primInfo->primStart[Sys.bufferNo];
    p = this->env;
    primInfo->prim = p;
    if (!mdb)
        return;

    env = (PARTS_ENV_NC_TAGS *)p;
    env->dmaTag.d[0] = DMATAG_CNT | 7;
    env->dmaTag.w[2] = VIF_FLUSH;
    env->dmaTag.w[3] = VIF_DIRECT | 7;
    env->gifTag.d[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    env->gifTag.w[2] = SCE_GIF_REG_AD;
    env->gifTag.w[3] = 0;
    env->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    env->test.ADDR = SCE_GS_TEST_1;
    int texNo = vramNo + textureNo;
    env->tex0.DATA = VRAM_TEX0(texNo);
    env->tex0.ADDR = SCE_GS_TEX0_1;
    u32 mxl = VRAM_MXL(texNo);
    env->tex1.DATA = SCE_GS_SET_TEX1(0, mxl, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_NEAREST, 1, 0, -110);
    env->tex1.ADDR = SCE_GS_TEX1_1;
    env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
    env->fogcol.ADDR = SCE_GS_FOGCOL;
    env->alpha.DATA = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0x80);
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;

    p = primInfo->AddPrim(sizeof(*env) / 16);
    env->dmaTag.d[0] = DMA_ADDR(p) | (DMATAG_CALL | 7);
    prim[Sys.bufferNo] = p;
    p = CreateDmaPrimDataScrollBlockTest(stripNo, fge, abe);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;
    primInfo->isCreated[Sys.bufferNo] = 1;
}

/* The packet of a piece of a scenery model: the GS registers go to env and are written in every frame, the strips are created once for each
   frame buffer and then only called. alpha: the blending register; fge: with fog; abe: with blending. */
void cOriginParts::CreateDmaDataScrObj(u64 alpha, PARTS_ENV_NC_TAGS *env, int fge, int abe)
{
    QWORD *p = primInfo->primStart[Sys.bufferNo];

    if (!mdb)
        return;

    this->env = (QWORD *)env;
    env->dmaTag.w[2] = VIF_FLUSH;
    env->dmaTag.w[3] = VIF_DIRECT | 7;
    env->gifTag.d[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    env->gifTag.w[2] = SCE_GIF_REG_AD;
    env->gifTag.w[3] = 0;
    env->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    env->test.ADDR = SCE_GS_TEST_1;
    int texNo = vramNo + textureNo;
    env->tex0.DATA = VRAM_TEX0(texNo);
    env->tex0.ADDR = SCE_GS_TEX0_1;
    u32 mxl = VRAM_MXL(texNo);
    env->tex1.DATA = SCE_GS_SET_TEX1(0, mxl, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_NEAREST, 1, 0, -110);
    env->tex1.ADDR = SCE_GS_TEX1_1;
    env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
    env->fogcol.ADDR = SCE_GS_FOGCOL;
    env->alpha.DATA = alpha;
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;

    if (primInfo->isCreated[Sys.bufferNo] == 1) {
        env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
        return;
    }

    p = primInfo->primStart[Sys.bufferNo];
    primInfo->prim = p;
    prim[Sys.bufferNo] = p;
    env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
    p = CreateDmaPrimDataScrObj(stripNo, fge, abe);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
    primInfo->isCreated[Sys.bufferNo] = 1;
}

/* Creates the strips of one piece: VERTEX_MAX_SCR vertices at once go from the model straight to the vector unit (position, normal, colour,
   texture coordinates). The next group starts only VERTEX_STEP_SCR further on, as a strip needs its last vertices again. Returns the end of
   the packet. */
QWORD *cOriginParts::CreateDmaPrimDataScrObj(int, int fge, int abe)
{
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)primInfo->prim;
    QWORD *p;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD_SCR, 3);
    head->field_0x10 = 1;
    head->id = Test_id_;
    Test_id_++;
    int num = vertexNum;
    u32 vertex = vertexPtr;
    u32 normal = normalPtr;
    u32 st = stPtr;
    u32 color = colorPtr;
    p = primInfo->AddPrim(sizeof(*head) / 16);

    do {
        u32 n;
        if (num >= VERTEX_MAX_SCR)
            n = VERTEX_MAX_SCR;
        else
            n = num;

        p->d[0] = DMATAG_CNT | 2;
        p->w[2] = VIF_SET_STCYCL(4, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2);
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);

        p->d[0] = DMA_REF(vertex, n);
        p->w[2] = VIF_SET_STCYCL(1, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 2, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(normal, n);
        p->w[2] = VIF_SET_STCYCL(1, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 3, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(color, n);
        p->w[2] = VIF_SET_STCYCL(1, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 4, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(st, n);
        p->w[2] = VIF_SET_STCYCL(1, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 5, n);
        p = primInfo->AddPrim(1);

        num -= VERTEX_STEP_SCR;
        vertex += VERTEX_STEP_SCR * sizeof(VEC);
        normal += VERTEX_STEP_SCR * sizeof(VEC);
        st += VERTEX_STEP_SCR * sizeof(VEC);
        color += VERTEX_STEP_SCR * sizeof(VEC);

        p->d[0] = DMATAG_REF;
        p->w[2] = VIF_MSCNT;
        p->w[3] = VIF_SET_STCYCL(4, 4);
        p = primInfo->AddPrim(1);
    } while (num > 0);

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    p = primInfo->AddPrim(1);
    return p;
}

/* CreateDmaDataScrObj() for a whole model as one piece. */
void cOriginParts::CreateDmaDataScrObjTest(u64 alpha, PARTS_ENV_NC_TAGS *env, int fge, int abe)
{
    QWORD *p = primInfo->primStart[Sys.bufferNo];

    if (!mdb)
        return;

    this->env = (QWORD *)env;
    env->dmaTag.w[2] = VIF_FLUSH;
    env->dmaTag.w[3] = VIF_DIRECT | 7;
    env->gifTag.d[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    env->gifTag.w[2] = SCE_GIF_REG_AD;
    env->gifTag.w[3] = 0;
    env->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    env->test.ADDR = SCE_GS_TEST_1;
    int texNo = vramNo + textureNo;
    env->tex0.DATA = VRAM_TEX0(texNo);
    env->tex0.ADDR = SCE_GS_TEX0_1;
    u32 mxl = VRAM_MXL(texNo);
    env->tex1.DATA = SCE_GS_SET_TEX1(0, mxl, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_NEAREST, 1, 0, -110);
    env->tex1.ADDR = SCE_GS_TEX1_1;
    env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
    env->fogcol.ADDR = SCE_GS_FOGCOL;
    env->alpha.DATA = alpha;
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;

    if (primInfo->isCreated[Sys.bufferNo] == 1) {
        env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
        return;
    }

    p = primInfo->primStart[Sys.bufferNo];
    primInfo->prim = p;
    prim[Sys.bufferNo] = p;
    env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
    p = CreateDmaPrimDataScrObjTest(stripNo, fge, abe);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
    primInfo->isCreated[Sys.bufferNo] = 1;
}

/* All strips of the model in one chain, the last one first, each behind its own texture. */
QWORD *cOriginParts::CreateDmaPrimDataScrObjTest(int, int fge, int abe)
{
    cMdb file((u32)mdb);
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)primInfo->prim;
    QWORD *p;
    int num;
    u32 vertex;
    u32 normal;
    u32 st;
    u32 color;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD_SCR, 3);
    p = primInfo->AddPrim(sizeof(*head) / 16);

    for (u32 i = file.getStripNum() - 1; i != (u32)-1; i--) {
        cMdbStrip data(strip[i]);
        int texNo = vramNo + data.getTextureNo();

        p->d[0] = DMATAG_CNT | 3;
        p->w[2] = VIF_FLUSH;
        p->w[3] = VIF_DIRECT | 3;
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
        p->w[2] = SCE_GIF_REG_AD | SCE_GIF_REG_AD << 4;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);
        p->d[0] = VRAM_TEX0(texNo);
        p->d[1] = SCE_GS_TEX0_1;
        p = primInfo->AddPrim(1);
        u32 mxl = VRAM_MXL(texNo);
        p->d[0] = SCE_GS_SET_TEX1(0, mxl, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_NEAREST, 1, 0, -110);
        p->d[1] = SCE_GS_TEX1_1;
        p = primInfo->AddPrim(1);

        num = data.getVertexNum();
        vertex = data.getVertexPtr();
        normal = data.getNormalPtr();
        color = data.getColorPtr();
        st = data.getStPtr();

        do {
            u32 n;
            if (num >= VERTEX_MAX_SCR)
                n = VERTEX_MAX_SCR;
            else
                n = num;

            p->d[0] = DMATAG_CNT | 2;
            p->w[2] = VIF_SET_STCYCL(4, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2);
            p = primInfo->AddPrim(1);
            p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
            p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
            p->w[3] = 0;
            p = primInfo->AddPrim(1);
            p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
            p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
            p->w[3] = 0;
            p = primInfo->AddPrim(1);

            p->d[0] = DMA_REF(vertex, n);
            p->w[2] = VIF_SET_STCYCL(1, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 2, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(normal, n);
            p->w[2] = VIF_SET_STCYCL(1, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 3, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(color, n);
            p->w[2] = VIF_SET_STCYCL(1, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 4, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(st, n);
            p->w[2] = VIF_SET_STCYCL(1, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 5, n);
            p = primInfo->AddPrim(1);

            num -= VERTEX_STEP_SCR;
            vertex += VERTEX_STEP_SCR * sizeof(VEC);
            normal += VERTEX_STEP_SCR * sizeof(VEC);
            st += VERTEX_STEP_SCR * sizeof(VEC);
            color += VERTEX_STEP_SCR * sizeof(VEC);

            p->d[0] = DMATAG_REF;
            p->w[2] = VIF_MSCNT;
            p->w[3] = VIF_SET_STCYCL(4, 4);
            p = primInfo->AddPrim(1);
        } while (num > 0);
        if (i == 0)
            break;
    }

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    p = primInfo->AddPrim(1);
    return p;
}

/* CreateDmaDataScrObj() for a model whose vertices also have weights (cScrSetMdl::TYPE_W2). */
void cOriginParts::CreateDmaDataScrObjW2(u64 alpha, PARTS_ENV_NC_TAGS *env, int fge, int abe)
{
    QWORD *p = primInfo->primStart[Sys.bufferNo];

    if (!mdb)
        return;

    this->env = (QWORD *)env;
    cMdb file((u32)mdb);
    env->dmaTag.w[2] = VIF_FLUSH;
    env->dmaTag.w[3] = VIF_DIRECT | 7;
    env->gifTag.d[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    env->gifTag.w[2] = SCE_GIF_REG_AD;
    env->gifTag.w[3] = 0;
    env->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    env->test.ADDR = SCE_GS_TEST_1;
    int texNo = vramNo + textureNo;
    env->tex0.DATA = VRAM_TEX0(texNo);
    env->tex0.ADDR = SCE_GS_TEX0_1;
    u32 mxl = VRAM_MXL(texNo);
    env->tex1.DATA = SCE_GS_SET_TEX1(0, mxl, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_NEAREST, 1, 0, -110);
    env->tex1.ADDR = SCE_GS_TEX1_1;
    env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
    env->fogcol.ADDR = SCE_GS_FOGCOL;
    env->alpha.DATA = alpha;
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;

    if (primInfo->isCreated[Sys.bufferNo] == 1) {
        env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
        return;
    }

    p = primInfo->primStart[Sys.bufferNo];
    primInfo->prim = p;
    prim[Sys.bufferNo] = p;
    env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
    p = CreateDmaPrimDataScrObjW2(stripNo, fge, abe);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
    primInfo->isCreated[Sys.bufferNo] = 1;
}

/* CreateDmaPrimDataScrObj() with the weights as a fifth vector for each vertex. */
QWORD *cOriginParts::CreateDmaPrimDataScrObjW2(int, int fge, int abe)
{
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)primInfo->prim;
    QWORD *p;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD_SCR, 3);
    head->field_0x10 = 1;
    head->id = Test_id_;
    Test_id_++;
    int num = vertexNum;
    u32 vertex = vertexPtr;
    u32 normal = normalPtr;
    u32 st = stPtr;
    u32 weight = weightPtr;
    u32 color = colorPtr;
    p = primInfo->AddPrim(sizeof(*head) / 16);

    do {
        u32 n;
        if (num >= VERTEX_MAX_SCR)
            n = VERTEX_MAX_SCR;
        else
            n = num;

        p->d[0] = DMATAG_CNT | 2;
        p->w[2] = VIF_SET_STCYCL(4, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2);
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);

        p->d[0] = DMA_REF(vertex, n);
        p->w[2] = VIF_SET_STCYCL(1, 5);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 2, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(normal, n);
        p->w[2] = VIF_SET_STCYCL(1, 5);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 3, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(color, n);
        p->w[2] = VIF_SET_STCYCL(1, 5);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 4, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(st, n);
        p->w[2] = VIF_SET_STCYCL(1, 5);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 5, n);
        p = primInfo->AddPrim(1);
        p->d[0] = DMA_REF(weight, n);
        p->w[2] = VIF_SET_STCYCL(1, 5);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 6, n);
        p = primInfo->AddPrim(1);

        num -= VERTEX_STEP_SCR;
        vertex += VERTEX_STEP_SCR * sizeof(VEC);
        normal += VERTEX_STEP_SCR * sizeof(VEC);
        st += VERTEX_STEP_SCR * sizeof(VEC);
        color += VERTEX_STEP_SCR * sizeof(VEC);
        weight += VERTEX_STEP_SCR * sizeof(VEC);

        p->d[0] = DMATAG_REF;
        p->w[2] = VIF_MSCNT;
        p->w[3] = VIF_SET_STCYCL(4, 4);
        p = primInfo->AddPrim(1);
    } while (num > 0);

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    p = primInfo->AddPrim(1);
    return p;
}

/* CreateDmaDataScrObjW2() for a whole model as one piece. */
void cOriginParts::CreateDmaDataScrObjW2Test(u64 alpha, PARTS_ENV_NC_TAGS *env, int fge, int abe)
{
    QWORD *p = primInfo->primStart[Sys.bufferNo];

    if (!mdb)
        return;

    this->env = (QWORD *)env;
    cMdb file((u32)mdb);
    env->dmaTag.w[2] = VIF_FLUSH;
    env->dmaTag.w[3] = VIF_DIRECT | 7;
    env->gifTag.d[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    env->gifTag.w[2] = SCE_GIF_REG_AD;
    env->gifTag.w[3] = 0;
    env->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GREATER, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    env->test.ADDR = SCE_GS_TEST_1;
    int texNo = vramNo + textureNo;
    env->tex0.DATA = VRAM_TEX0(texNo);
    env->tex0.ADDR = SCE_GS_TEX0_1;
    u32 mxl = VRAM_MXL(texNo);
    env->tex1.DATA = SCE_GS_SET_TEX1(0, mxl, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_NEAREST, 1, 0, -110);
    env->tex1.ADDR = SCE_GS_TEX1_1;
    env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
    env->fogcol.ADDR = SCE_GS_FOGCOL;
    env->alpha.DATA = alpha;
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;

    if (primInfo->isCreated[Sys.bufferNo] == 1) {
        env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
        return;
    }

    p = primInfo->primStart[Sys.bufferNo];
    primInfo->prim = p;
    prim[Sys.bufferNo] = p;
    env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
    p = CreateDmaPrimDataScrObjW2Test(stripNo, fge, abe);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
    primInfo->isCreated[Sys.bufferNo] = 1;
}

/* CreateDmaPrimDataScrObjTest() with the weights as a fifth vector for each vertex. */
QWORD *cOriginParts::CreateDmaPrimDataScrObjW2Test(int, int fge, int abe)
{
    cMdb file((u32)mdb);
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)primInfo->prim;
    QWORD *p;
    u32 vertex;
    u32 normal;
    u32 st;
    u32 color;
    u32 weight;
    int num;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD_SCR, 3);
    p = primInfo->AddPrim(sizeof(*head) / 16);

    for (u32 i = file.getStripNum() - 1; i != (u32)-1; i--) {
        cMdbStrip data(strip[i]);
        int texNo = vramNo + data.getTextureNo();

        p->d[0] = DMATAG_CNT | 3;
        p->w[2] = VIF_FLUSH;
        p->w[3] = VIF_DIRECT | 3;
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
        p->w[2] = SCE_GIF_REG_AD;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);
        p->d[0] = VRAM_TEX0(texNo);
        p->d[1] = SCE_GS_TEX0_1;
        p = primInfo->AddPrim(1);
        u32 mxl = VRAM_MXL(texNo);
        p->d[0] = SCE_GS_SET_TEX1(0, mxl, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_NEAREST, 1, 0, -110);
        p->d[1] = SCE_GS_TEX1_1;
        p = primInfo->AddPrim(1);

        num = data.getVertexNum();
        vertex = data.getVertexPtr();
        normal = data.getNormalPtr();
        color = data.getColorPtr();
        weight = data.getWeightPtr();
        st = data.getStPtr();

        do {
            u32 n;
            if (num >= VERTEX_MAX_SCR)
                n = VERTEX_MAX_SCR;
            else
                n = num;

            p->d[0] = DMATAG_CNT | 2;
            p->w[2] = VIF_SET_STCYCL(4, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2);
            p = primInfo->AddPrim(1);
            p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
            p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
            p->w[3] = 0;
            p = primInfo->AddPrim(1);
            p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
            p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
            p->w[3] = 0;
            p = primInfo->AddPrim(1);

            p->d[0] = DMA_REF(vertex, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 2, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(normal, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 3, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(color, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 4, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(st, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 5, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(weight, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 6, n);
            p = primInfo->AddPrim(1);

            num -= VERTEX_STEP_SCR;
            vertex += VERTEX_STEP_SCR * sizeof(VEC);
            normal += VERTEX_STEP_SCR * sizeof(VEC);
            st += VERTEX_STEP_SCR * sizeof(VEC);
            color += VERTEX_STEP_SCR * sizeof(VEC);
            weight += VERTEX_STEP_SCR * sizeof(VEC);

            p->d[0] = DMATAG_REF;
            p->w[2] = VIF_MSCNT;
            p->w[3] = VIF_SET_STCYCL(4, 4);
            p = primInfo->AddPrim(1);
        } while (num > 0);
        if (i == 0)
            break;
    }

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    p = primInfo->AddPrim(1);
    return p;
}

void cOriginParts::PrepareTransScrollBlock(cObj *obj, G_MATS_SCROLL *mats)
{
    f32 (*world)[4] = obj->getWMat2();

    capVu0MulMatrix2(mats->worldScreen, CamWork.worldScreen, world);
    WorldLight.LightMatSetScr(mats->lightDir, mats->lightColor, world, obj->pos);
    capVu0MulMatrix2(mats->worldClip, T_Wc, world);
    copyMtx(mats->clipScreen, T_Iwc);
}

void cOriginParts::PrepareTransScrollObj(cObj *obj, G_MATS_SCROLL *mats)
{
    f32 (*world)[4] = obj->getWMat2();

    capVu0MulMatrix2(mats->worldScreen, CamWork.worldScreen, world);
    WorldLight.LightMatSetScr(mats->lightDir, mats->lightColor, world, obj->pos);
    capVu0MulMatrix2(mats->worldClip, T_Wc, world);
    copyMtx(mats->clipScreen, T_Iwc);
}

/* u and v: how far the texture has moved. */
void cOriginParts::PrepareTransScrollBlockST(cObj *obj, G_MATS_SCROLL *mats, f32 u, f32 v)
{
    MTX mat;
    VEC trans;
    f32 (*world)[4] = obj->getWMat2();

    capVu0MulMatrix2(mats->worldScreen, CamWork.worldScreen, world);
    WorldLight.LightMatSetScr(mats->lightDir, mats->lightColor, world, obj->pos);
    sceVu0UnitMatrix(mats->lightDir);
    trans[0] = u;
    trans[1] = v;
    trans[2] = 0.0f;
    trans[3] = 1.0f;
    sceVu0UnitMatrix(mat);
    sceVu0TransMatrix(mat, mat, trans);
    capVu0MulMatrix2(mats->lightDir, mats->lightDir, mat);
    capVu0MulMatrix2(mats->worldClip, T_Wc, world);
}

void cOriginParts::Set2OTScrollBlock(PARTS_TRANS_TAGS *, int)
{
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)prim[Sys.bufferNo];
    head->fogA[3] = WorldLight.fogA;
    head->fogB[3] = WorldLight.fogB;
}
