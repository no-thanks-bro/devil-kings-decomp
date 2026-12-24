#include "cOriginParts.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "include_asm.h"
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

/* The size of the strips of a part, in units of 16 bytes: the tags at the start, and how many vertices are sent at once. */
enum
{
    VERTEX_MAX = 34,    /* two of them are the last ones of the packet before */
    VERTEX_MAX_W2 = 35,
    VERTEX_MAX_SCR = 42,
    VERTEX_STEP = 32,
    VERTEX_STEP_W2 = 33,
    VERTEX_STEP_SCR = 40
};

/* Where the vector unit 1 has the matrices and where the packets put their data. */
enum
{
    VU1_ADDR_HEAD = 0xD4,
    VU1_ADDR_HEAD_SCR = 0x18
};

#define DMA_ADDR(addr) ((u64)((u32)(addr) & 0x0FFFFFFF) << 32)
#define DMA_REF(addr, num) (DMA_ADDR(addr) | (u32)((num) | DMATAG_REF))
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
    /* The number was forgotten: this is the address of the array, never NULL. */
    if (top->next != NULL) {
        (*end)->next[no] = parts;
        *end = parts;
    } else {
        top->next[no] = parts;
        *end = parts;
    }
}

/* Returns the one behind it. */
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
    field_0x178 = 0;
    primSize = 0;
    inDrawList[0] = 0;
    inDrawList[1] = 0;
    partsKind = 0;
    isSet = 0;
    numPartsTag = 0;
    numPartsTagAlpha = 0;
    numStrip = 0;
    texEachPicture = 0;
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

INCLUDE_ASM(GetSObjPrimMemory__12cOriginPartsP12cOriginPartsP16PRIM_MEMORY_INFOPiii);

void cOriginParts::SetDrawListScrBlk(cOriginParts *parts, int no)
{
    if (!parts->inDrawList[no]) {
        OriginPartsListPushBack(g_pOriginPartsListTopScrBlk, &g_pOriginPartsListEndScrBlk[no], parts, no);
        parts->inDrawList[no] = 1;
    }
}

/* Gives back the memory of the parts that the last picture drew and this one does not. */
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

INCLUDE_ASM(PreparePrimMemory__12cOriginPartsPv);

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
    primSize = data.getPacketSize() * (data.getVertexNum() / step + 1) + 14;
}

INCLUDE_ASM(CalcUsePrimMemorySizeTest__12cOriginParts);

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

/* The chain sends the two programs of the vector unit, then calls the packets of the part. */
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

INCLUDE_ASM(CreateDmaPrimData__12cOriginPartsiii);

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
        tex->tex0Field.CLD = 1;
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

INCLUDE_ASM(SetClutData__12cOriginPartsP14PARTS_ENV_TAGSi);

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
    env->test.DATA = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    env->test.ADDR = SCE_GS_TEST_1;
    env->tex0.DATA = VRAM_TEX0(texNo);
    env->tex0.ADDR = SCE_GS_TEX0_1;
    env->tex1.DATA = SCE_GS_SET_TEX1(0, 0, 1, 5, 1, 0, -200);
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

INCLUDE_ASM(CreateDmaPrimDataW2__12cOriginPartsiii);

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
    env->test.DATA = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    env->test.ADDR = SCE_GS_TEST_1;
    if (clut == 0)
        SetClutData(env, clutNo);
    else
        SetClutData(env, clut);
    env->tex1.DATA = SCE_GS_SET_TEX1(0, 0, 1, 5, 1, 0, -200);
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

INCLUDE_ASM(CreateDmaPrimDataScrollBlock__12cOriginPartsiii);

INCLUDE_ASM(CreateDmaDataScrollBlock__12cOriginPartsii);

INCLUDE_ASM(CreateDmaPrimDataScrollBlockTest__12cOriginPartsiii);

INCLUDE_ASM(CreateDmaDataScrollBlockTest__12cOriginPartsii);

INCLUDE_ASM(CreateDmaDataScrObj__12cOriginPartsUlP17PARTS_ENV_NC_TAGSii);

INCLUDE_ASM(CreateDmaPrimDataScrObj__12cOriginPartsiii);

INCLUDE_ASM(CreateDmaDataScrObjTest__12cOriginPartsUlP17PARTS_ENV_NC_TAGSii);

INCLUDE_ASM(CreateDmaPrimDataScrObjTest__12cOriginPartsiii);

INCLUDE_ASM(CreateDmaDataScrObjW2__12cOriginPartsUlP17PARTS_ENV_NC_TAGSii);

INCLUDE_ASM(CreateDmaPrimDataScrObjW2__12cOriginPartsiii);

INCLUDE_ASM(CreateDmaDataScrObjW2Test__12cOriginPartsUlP17PARTS_ENV_NC_TAGSii);

INCLUDE_ASM(CreateDmaPrimDataScrObjW2Test__12cOriginPartsiii);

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
