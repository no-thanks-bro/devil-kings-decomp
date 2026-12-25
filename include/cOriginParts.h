#ifndef CORIGINPARTS_H
#define CORIGINPARTS_H

#include "types.h"
#include "cMdb.h"
#include "libgs.h"
#include "global.h"
#include "vec.h"
#include "vector.h"

struct G_MATS_SCROLL;
struct PARTS_ENV_NC_TAGS;
struct PARTS_ENV_TAGS;
struct PARTS_TAGS;
struct PARTS_TRANS_TAGS;
class cObj;
class cOriginParts;

/* The matrices of a piece of a model, and GS registers, in the layout of the packet. */
struct G_MATS
{
    MTX worldScreen; /* 0x000 */
    MTX worldClip;   /* 0x040 */
    MTX lightDir;    /* 0x080 */
    MTX lightColor;  /* 0x0C0 */
    QWORD reg[5];    /* 0x100: a GIF tag, the blending, two entries of SetClutTag(); reg[4].w: the alpha of the model */
    /* size 0x150 */
};

/* The matrices of a scenery model, as the program of the vector unit reads them. */
struct G_MATS_SCROLL
{
    MTX worldScreen; /* 0x000: from the model to the screen */
    MTX worldClip;   /* 0x040: from the model to the clipping box */
    MTX lightDir;    /* 0x080: only read by Vu1_sc_vc, for a scrolling texture: PrepareTransScrollBlockST() stores its offset here */
    MTX lightColor;  /* 0x0C0: only the last row, the ambient colour, is used */
    MTX clipScreen;  /* 0x100: from the clipping box to the screen */
    VEC wind;        /* 0x140: in the space of the model */
    f32 field_0x150; /* 0x150: not used, not even by the vector unit */
    f32 alphaFogRate; /* 0x154: this and the next member are copied from cScroll or cScrSet */
    f32 alphaFogZ;    /* 0x158 */
    /* size 0x160 */
};

/* Size of G_MATS_SCROLL and the tag in front of it, in quadwords. */
enum { G_MATS_SCROLL_QWC = 23 };

/* The GS registers of a piece. dmaTag calls the strips, which return to retTag. */
struct PARTS_ENV_NC_TAGS
{
    QWORD dmaTag;        /* 0x00 */
    QWORD gifTag;        /* 0x10 */
    sceGifPackAd test;   /* 0x20 */
    sceGifPackAd tex1;   /* 0x30 */
    sceGifPackAd tex0;   /* 0x40 */
    sceGifPackAd fogcol; /* 0x50 */
    sceGifPackAd alpha;  /* 0x60 */
    sceGifPackAd clamp;  /* 0x70 */
    QWORD retTag;        /* 0x80 */
    /* size 0x90 */
} __attribute__((aligned(16)));

/* The same with a selectable palette. */
struct PARTS_ENV_TAGS
{
    QWORD dmaTag;          /* 0x00 */
    QWORD gifTag;          /* 0x10 */
    sceGifPackAd test;     /* 0x20 */
    sceGifPackAd tex0Load; /* 0x30: loads the palettes of the texture */
    sceGifPackAd tex1;     /* 0x40 */
    sceGifPackAd tex0;     /* 0x50 */
    sceGifPackAd fogcol;   /* 0x60 */
    sceGifPackAd alpha;    /* 0x70 */
    sceGifPackAd clamp;    /* 0x80 */
    QWORD retTag;          /* 0x90 */
    /* size 0xA0 */
};

/* The DMA tags for one frame buffer. */
struct PARTS_TRANS_TAGS
{
    QWORD tag[6];
    /* size 0x60 */
};

struct PARTS_TAGS
{
    PARTS_TRANS_TAGS trans[2]; /* 0x000: one for each frame buffer */
    QWORD *matrix[2];          /* 0x0C0: the packet with the matrices (those of the joints and the G_MATS, or a tag followed by G_MATS_SCROLL) */
    /* size 0xD0 */
} __attribute__((aligned(16)));

/* The header of the strips of a piece. */
struct PARTS_PRIM_HEAD
{
    QWORD dmaTag;      /* 0x00 */
    int field_0x10;    /* 0x10: 1, or not set; the programs of the vector unit load it, but do not use it */
    int id;            /* 0x14: a running number, or not set; some programs load it, none uses it */
    int field_0x18[2]; /* 0x18: padding, also sent to the vector unit */
    VEC fogA;          /* 0x20: only the last component is set: cWorldLight::fogA */
    VEC fogB;          /* 0x30: only the last component is set: cWorldLight::fogB */
    /* size 0x40 */
};

/* A block of the memory for the strips of the scenery. A piece that needs more takes several consecutive blocks. */
class PRIM_MEMORY_INFO
{
public:
    int GetUsePrimMemoryInfoNumScrollBlock();
    int GetUsePrimMemorySizeScrollBlock();
    int GetUsePrimMemorySizeScrollObj();

    /* Advances prim by size units and returns it. */
    QWORD *AddPrim(int size)
    {
        QWORD *next = prim;
        next += size;
        useSize[Sys.bufferNo] += size;
        prim = next;
        return next;
    }

    QWORD *primStart[2]; /* 0x00: one for each frame buffer */
    QWORD *prim;         /* 0x08: write position for the next packet */
    int isCreated[2];    /* 0x0C */
    int isUsed;          /* 0x14 */
    int useSize[2];      /* 0x18: in units of 16 bytes */
    int isFollowing;     /* 0x20: 1 = not the first block of its piece */
    int followingNum;    /* 0x24: in the first block of a piece: number of blocks that follow */
    cOriginParts *parts; /* 0x28 */
    /* size 0x2C */
};

class cOriginParts
{
public:
    enum
    {
        PARTS_TAG_MAX = 25,
        STRIP_MAX = 24,
        NO_REF_MESH = 0xFF
    };

    cOriginParts();
    ~cOriginParts();
    static void InitVector();
    void Init();
    static int GetSObjPrimMemory(cOriginParts *parts, PRIM_MEMORY_INFO *info, int *numUse, int blockSize, int max);
    static void SetDrawListScrBlk(cOriginParts *parts, int no);
    static void ReturnSObjPrimMemoryScrBlk();
    static void SetDrawListScrObj(cOriginParts *parts, int no);
    static void ReturnSObjPrimMemoryScrObj();
    static void ReturnSObjPrimMemory(cOriginParts *parts, int *numUse);
    static void ResetStatics();
    static void ReleasePrimMemoryInfo();
    static void PreparePrimMemory(void *mem);
    static void ResetPrimMemory(PRIM_MEMORY_INFO *info, int *numUse, int size, int num);
    void CalcUsePrimMemorySize();
    void CalcUsePrimMemorySizeTest();
    void SetData(int no, u32 *data, u32 *);
    void SetPartsTag(PARTS_TAGS *tag, int size);
    void SetPartsTagAlpha(PARTS_TAGS *tag, int size);
    void ClearPartsTag();
    void ClearPartsTagAlpha();
    void SetPartsTagScroll(PARTS_TAGS *tag, int size);
    void SetPartsTagScrollObj(PARTS_TAGS *tag, int size);
    void PrepareMdbInfo();
    u32 getVertexPtr();
    u32 getNormalPtr();
    u32 getStPtr();
    u32 getColorPtr();
    u32 getWeightPtr();
    int getVertexNum();
    int getTextureNo();
    void PrepareRefMesnNo();
    int getRefBoneNo(int no);
    u8 getNumRefBone(int meshNo);
    u8 getNumRefBone();
    u8 GetRefMeshNo() { return refMeshNo; }
    void PrepareRefBoneNo();
    void InitDMATag(PARTS_TAGS *tags, QWORD *prog0, QWORD *prog0End, QWORD *prog1, QWORD *prog1End, int);
    QWORD *CreateDmaPrimData(int, int abe, int fge);
    QWORD *SetClutTag(QWORD *p, int no);
    void SetClutData(PARTS_ENV_TAGS *env, int no);
    void CreateDmaData(u64 alpha, int, int no, int a, int abe, int fge);
    QWORD *CreateDmaPrimDataW2(int, int fge, int abe);
    void CreateDmaDataW2(u64 alpha, int clut, int no, int a, int fge, int abe);
    QWORD *CreateDmaPrimDataScrollBlock(int, int fge, int abe);
    void CreateDmaDataScrollBlock(int fge, int abe);
    QWORD *CreateDmaPrimDataScrollBlockTest(int, int fge, int abe);
    void CreateDmaDataScrollBlockTest(int fge, int abe);
    void CreateDmaDataScrObj(u64 alpha, PARTS_ENV_NC_TAGS *env, int fge, int abe);
    QWORD *CreateDmaPrimDataScrObj(int, int fge, int abe);
    void CreateDmaDataScrObjTest(u64 alpha, PARTS_ENV_NC_TAGS *env, int fge, int abe);
    QWORD *CreateDmaPrimDataScrObjTest(int, int fge, int abe);
    void CreateDmaDataScrObjW2(u64 alpha, PARTS_ENV_NC_TAGS *env, int fge, int abe);
    QWORD *CreateDmaPrimDataScrObjW2(int, int fge, int abe);
    void CreateDmaDataScrObjW2Test(u64 alpha, PARTS_ENV_NC_TAGS *env, int fge, int abe);
    QWORD *CreateDmaPrimDataScrObjW2Test(int, int fge, int abe);
    void PrepareTransScrollBlock(cObj *obj, G_MATS_SCROLL *mats);
    void PrepareTransScrollObj(cObj *obj, G_MATS_SCROLL *mats);
    void PrepareTransScrollBlockST(cObj *obj, G_MATS_SCROLL *mats, f32 u, f32 v);
    void Set2OTScrollBlock(PARTS_TRANS_TAGS *, int);

    PARTS_TAGS *GetPartsTag(u32 no)
    {
        if (no >= numPartsTag)
            return NULL;
        return partsTag[no];
    }
    PARTS_TAGS *GetPartsTagAlpha(u32 no)
    {
        if (no >= numPartsTagAlpha)
            return NULL;
        return partsTagAlpha[no];
    }
    QWORD *GetPrim(int no)
    {
        QWORD *data = NULL;
        if (no < 2)
            data = prim[no];
        return data;
    }
    /* Advances the position by size units and returns it. */
    static QWORD *AddPrimObj(int size)
    {
        QWORD *next = m_pstPrimObj;
        next += size;
        m_usePrimObjMemorySize += size;
        m_pstPrimObj = next;
        m_pstPrimObjEnd = next;
        return next;
    }
    static QWORD *AddPrimScroll(int size)
    {
        QWORD *next = m_pstPrimScroll;
        next += size;
        m_usePrimScrollMemorySize += size;
        m_pstPrimScroll = next;
        m_pstPrimScrollEnd = next;
        return next;
    }
    static QWORD *AddPrimScrollObj(int size)
    {
        QWORD *next = m_pstPrimScrollObj;
        next += size;
        m_usePrimScrollObjMemorySize += size;
        m_pstPrimScrollObj = next;
        m_pstPrimScrollObjEnd = next;
        return next;
    }

    static QWORD *m_pstPrim;
    static QWORD *m_pstPrimStart;
    static QWORD *m_pstPrimEnd;
    static int m_usePrimMemorySize;
    static QWORD *m_pstPrimScroll;
    static QWORD *m_pstPrimScrollStart;
    static QWORD *m_pstPrimScrollEnd;
    static int m_usePrimScrollMemorySize;
    static QWORD *m_pstPrimScrollObj;
    static QWORD *m_pstPrimScrollObjStart;
    static QWORD *m_pstPrimScrollObjEnd;
    static int m_usePrimScrollObjMemorySize;
    static QWORD *m_pstPrimScrollObjTest;
    static QWORD *m_pstPrimScrollObjStartTest;
    static QWORD *m_pstPrimScrollObjEndTest;
    static int m_usePrimScrollObjMemorySizeTest;
    static QWORD *m_pstPrimObj;
    static QWORD *m_pstPrimObjStart;
    static QWORD *m_pstPrimObjEnd;
    static int m_usePrimObjMemorySize;
    static int m_numUseSObjPrimInfo;
    static int m_numUseSBlkPrimInfo;

    int isSet;                  /* 0x000: 1 = SetData() was called */
    u32 *mdb;                   /* 0x004: the model file */
    int stripNo;                /* 0x008 */
    u32 *texFile;               /* 0x00C */
    u32 vramNo;                 /* 0x010: the texture index returned by cVram */
    u8 textureNo;               /* 0x014: relative to vramNo */
    int texFileNo;              /* 0x018: number of the texture file on the disc */
    QWORD *env;                 /* 0x01C: PARTS_ENV_TAGS or PARTS_ENV_NC_TAGS */
    QWORD *prim[2];             /* 0x020: the strips, for each frame buffer */
    PARTS_TAGS *partsTag[PARTS_TAG_MAX];      /* 0x028 */
    u32 numPartsTag;            /* 0x08C */
    PARTS_TAGS *partsTagAlpha[PARTS_TAG_MAX]; /* 0x090 */
    u32 numPartsTagAlpha;       /* 0x0F4 */
    MDB_STRIP *strip[STRIP_MAX]; /* 0x0F8 */
    int vertexNum;              /* 0x158 */
    u32 vertexPtr;              /* 0x15C */
    u32 normalPtr;              /* 0x160 */
    u32 stPtr;                  /* 0x164 */
    u32 weightPtr;              /* 0x168 */
    u32 colorPtr;               /* 0x16C: 0 = a single colour */
    int numStrip;               /* 0x170 */
    int numRefBone;             /* 0x174 */
    int managerNo;              /* 0x178: index in cPartsManager::originParts */
    int drawSwitch;             /* 0x17C: 1 = it is drawn; 0 if there was no memory left for its strips */
    u8 refMeshNo;               /* 0x180: MDB_MESH_TBL::mesh, NO_REF_MESH */
    u8 inDrawList[2];           /* 0x181: one for each frame buffer */
    u8 refBoneNo[33];           /* 0x183: the joints that move it; at most 29 in the files (GUESS: the size) */
    int isWeighted;             /* 0x1A4 */
    u8 numRefWeight;            /* 0x1A8: number of joints that can move a vertex */
    PRIM_MEMORY_INFO *primInfo; /* 0x1AC */
    int primSize;               /* 0x1B0: size of all strips, in units of 16 bytes */
    int texEachFrame;           /* 0x1B4: 1 = the texture is loaded again in every frame */
    int field_0x1b8;            /* 0x1B8: only set, to the fourth argument of CreateDmaData() */
    u8 clutNo;                  /* 0x1BC */
    int drawPriorityOffset;     /* 0x1C0 */
    s8 partsKind;               /* 0x1C4: its kind in a combined model */
    cOriginParts *next[2];      /* 0x1C8: the next one in the drawing list, for each frame buffer */
    /* size 0x1D0 */
};

enum
{
    SOBJ_PRIM_MAX = 440,  /* blocks for the scenery models: cScrSet */
    SOBJ_PRIM_SIZE = 20,  /* units of 16 bytes in each */
    SBLK_PRIM_MAX = 1024, /* blocks for the ground: cScroll */
    SBLK_PRIM_SIZE = 8
};

extern int Obj_id; /* packet counter */
extern u8 Test_id_;
extern vector<cOriginParts *> g_originPartsPointerTblScrBlk[2]; /* not used */
extern vector<cOriginParts *> g_originPartsPointerTblScrObj[2];
extern cOriginParts g_originPartsListTopScrBlk; /* only its member next is used, as the head of a list */
extern cOriginParts g_originPartsListTopScrObj;
extern PRIM_MEMORY_INFO gPrimMemoryInfoSObj[SOBJ_PRIM_MAX];
extern PRIM_MEMORY_INFO gPrimMemoryInfoSBlk[SBLK_PRIM_MAX];
extern cOriginParts *g_pOriginPartsListTopScrBlk;
extern cOriginParts *g_pOriginPartsListTopScrObj;
extern cOriginParts *g_pOriginPartsListEndScrBlk[2];
extern cOriginParts *g_pOriginPartsListEndScrObj[2];

void InitOriginPartsList();
int GetOriginPartsListSize(cOriginParts *top, int no);
void OriginPartsListPushBack(cOriginParts *top, cOriginParts **end, cOriginParts *parts, int no);
cOriginParts *OriginPartsListErase(cOriginParts *top, cOriginParts **end, cOriginParts *parts, int no);

#endif
