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

/* The matrices of a piece of a model, and registers of the drawing hardware, as they lie in the packet. */
struct G_MATS
{
    MTX worldScreen; /* 0x000 */
    MTX worldClip;   /* 0x040 */
    MTX lightDir;    /* 0x080 */
    MTX lightColor;  /* 0x0C0 */
    QWORD reg[5];    /* 0x100: a tag, how to blend, what SetClutTag() writes */
    /* size 0x150 */
};

/* The matrices of a model of the scenery, as the program of the vector unit reads them. */
struct G_MATS_SCROLL
{
    MTX worldScreen; /* 0x000: from the model to the screen */
    MTX worldClip;   /* 0x040: from the model to the box that is cut */
    MTX lightDir;    /* 0x080: only used where the texture moves: PrepareTransScrollBlockST() puts its way here */
    MTX lightColor;  /* 0x0C0: only the ambient colour, the last row, is used */
    MTX clipScreen;  /* 0x100: from the box that is cut to the screen */
    VEC wind;        /* 0x140: seen from the model */
    f32 field_0x150; /* 0x150: never set, and not used by the vector unit */
    f32 alphaFogRate; /* 0x154: these two are the ones of cScroll or of cScrSet */
    f32 alphaFogZ;    /* 0x158 */
    /* size 0x160 or more */
};

/* So many quadwords are taken for a G_MATS_SCROLL and the tag in front of it. */
enum { G_MATS_SCROLL_QWC = 23 };

/* The registers of the GS for a part. dmaTag calls the strips and comes back to retTag. */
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

/* The same with a palette that can be chosen. */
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

/* The tags of the drawing chain for one picture. */
struct PARTS_TRANS_TAGS
{
    QWORD tag[6];
    /* size 0x60 */
};

struct PARTS_TAGS
{
    PARTS_TRANS_TAGS trans[2]; /* 0x000: one for each of the two pictures */
    QWORD *matrix[2];          /* 0x0C0: the matrices in a packet of their own (G_MATS, G_MATS_SCROLL behind the first tag) */
    /* size 0xD0 */
} __attribute__((aligned(16)));

/* The start of the strips of a part. */
struct PARTS_PRIM_HEAD
{
    QWORD dmaTag;      /* 0x00 */
    int field_0x10;    /* 0x10: always 1; goes to the vector unit */
    int id;            /* 0x14: counts the parts */
    int field_0x18[2]; /* 0x18: never set; goes to the vector unit */
    VEC fogA;          /* 0x20: only the last one is set: cWorldLight::fogA */
    VEC fogB;          /* 0x30: the same */
    /* size 0x40 */
};

/* A block of the memory for the strips of the scenery. A part that needs more takes several blocks in a row. */
class PRIM_MEMORY_INFO
{
public:
    int GetUsePrimMemoryInfoNumScrollBlock();
    int GetUsePrimMemorySizeScrollBlock();
    int GetUsePrimMemorySizeScrollObj();

    /* The place behind the size units that were just filled. */
    QWORD *AddPrim(int size)
    {
        QWORD *next = prim;
        next += size;
        useSize[Sys.bufferNo] += size;
        prim = next;
        return next;
    }

    QWORD *primStart[2]; /* 0x00: one for each of the two pictures */
    QWORD *prim;         /* 0x08: where the next packet goes */
    int isCreated[2];    /* 0x0C */
    int isUsed;          /* 0x14 */
    int useSize[2];      /* 0x18: in units of 16 bytes */
    int isFollowing;     /* 0x20: not the first block of its part */
    int followingNum;    /* 0x24: in the first block of a part */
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
    static int GetSObjPrimMemory(cOriginParts *, PRIM_MEMORY_INFO *, int *, int, int);
    static void SetDrawListScrBlk(cOriginParts *, int);
    static void ReturnSObjPrimMemoryScrBlk();
    static void SetDrawListScrObj(cOriginParts *, int);
    static void ReturnSObjPrimMemoryScrObj();
    static void ReturnSObjPrimMemory(cOriginParts *, int *);
    static void ResetStatics();
    static void ReleasePrimMemoryInfo();
    static void PreparePrimMemory(void *);
    static void ResetPrimMemory(PRIM_MEMORY_INFO *, int *, int, int);
    void CalcUsePrimMemorySize();
    void CalcUsePrimMemorySizeTest();
    void SetData(int, u32 *, u32 *);
    void SetPartsTag(PARTS_TAGS *, int);
    void SetPartsTagAlpha(PARTS_TAGS *, int);
    void ClearPartsTag();
    void ClearPartsTagAlpha();
    void SetPartsTagScroll(PARTS_TAGS *, int);
    void SetPartsTagScrollObj(PARTS_TAGS *, int);
    void PrepareMdbInfo();
    u32 getVertexPtr();
    u32 getNormalPtr();
    u32 getStPtr();
    u32 getColorPtr();
    u32 getWeightPtr();
    int getVertexNum();
    int getTextureNo();
    void PrepareRefMesnNo();
    int getRefBoneNo(int);
    u8 getNumRefBone(int);
    u8 getNumRefBone();
    u8 GetRefMeshNo() { return refMeshNo; }
    void PrepareRefBoneNo();
    void InitDMATag(PARTS_TAGS *, QWORD *, QWORD *, QWORD *, QWORD *, int);
    QWORD *CreateDmaPrimData(int, int, int);
    QWORD *SetClutTag(QWORD *, int);
    void SetClutData(PARTS_ENV_TAGS *, int);
    void CreateDmaData(u64, int, int, int, int, int);
    QWORD *CreateDmaPrimDataW2(int, int, int);
    void CreateDmaDataW2(u64, int, int, int, int, int);
    QWORD *CreateDmaPrimDataScrollBlock(int, int, int);
    void CreateDmaDataScrollBlock(int, int);
    QWORD *CreateDmaPrimDataScrollBlockTest(int, int, int);
    void CreateDmaDataScrollBlockTest(int, int);
    void CreateDmaDataScrObj(u64, PARTS_ENV_NC_TAGS *, int, int);
    QWORD *CreateDmaPrimDataScrObj(int, int, int);
    void CreateDmaDataScrObjTest(u64, PARTS_ENV_NC_TAGS *, int, int);
    QWORD *CreateDmaPrimDataScrObjTest(int, int, int);
    void CreateDmaDataScrObjW2(u64, PARTS_ENV_NC_TAGS *, int, int);
    QWORD *CreateDmaPrimDataScrObjW2(int, int, int);
    void CreateDmaDataScrObjW2Test(u64, PARTS_ENV_NC_TAGS *, int, int);
    QWORD *CreateDmaPrimDataScrObjW2Test(int, int, int);
    void PrepareTransScrollBlock(cObj *, G_MATS_SCROLL *);
    void PrepareTransScrollObj(cObj *, G_MATS_SCROLL *);
    void PrepareTransScrollBlockST(cObj *, G_MATS_SCROLL *, f32, f32);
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
    /* The place behind the size units that were just filled. */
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

    int isSet;                  /* 0x000: SetData() was called */
    u32 *mdb;                   /* 0x004: the file of the model */
    int stripNo;                /* 0x008 */
    u32 *texFile;               /* 0x00C */
    u32 vramNo;                 /* 0x010: what cVram gave for the texture */
    u8 textureNo;               /* 0x014: counted from vramNo */
    int texFileNo;              /* 0x018: number of the texture file on the disc */
    QWORD *env;                 /* 0x01C: PARTS_ENV_TAGS or PARTS_ENV_NC_TAGS */
    QWORD *prim[2];             /* 0x020: the strips, for each of the two pictures */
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
    u32 colorPtr;               /* 0x16C: 0 = one colour */
    int numStrip;               /* 0x170 */
    int numRefBone;             /* 0x174 */
    int managerNo;              /* 0x178: its place in cPartsManager::originParts */
    int drawSwitch;             /* 0x17C: 1 = it is drawn; 0 when there was no memory left for its strips */
    u8 refMeshNo;               /* 0x180: MDB_MESH_TBL::mesh, NO_REF_MESH */
    u8 inDrawList[2];           /* 0x181: for each of the two pictures */
    u8 refBoneNo[33];           /* 0x183: the joints that move it; at most 23 in the files (GUESS: the size) */
    int isWeighted;             /* 0x1A4 */
    u8 numRefWeight;            /* 0x1A8: how many joints can move a vertex */
    PRIM_MEMORY_INFO *primInfo; /* 0x1AC */
    int primSize;               /* 0x1B0: of all its strips, in units of 16 bytes */
    int texEachPicture;         /* 0x1B4: the texture is loaded for each picture anew */
    int field_0x1b8;            /* 0x1B8: only set, to the fourth argument of CreateDmaData() */
    u8 clutNo;                  /* 0x1BC */
    int drawPriorityOffset;     /* 0x1C0 */
    s8 partsKind;               /* 0x1C4: which part of a combined model it is */
    cOriginParts *next[2];      /* 0x1C8: in the list of what is drawn, for each of the two pictures */
    /* size 0x1D0 */
};

enum
{
    SOBJ_PRIM_MAX = 440,  /* blocks for the scenery with joints */
    SOBJ_PRIM_SIZE = 20,  /* units of 16 bytes in each */
    SBLK_PRIM_MAX = 1024, /* blocks for the scenery without */
    SBLK_PRIM_SIZE = 8
};

extern int Obj_id; /* counts the packets */
extern u8 Test_id_;
extern vector<cOriginParts *> g_originPartsPointerTblScrBlk[2]; /* not used */
extern vector<cOriginParts *> g_originPartsPointerTblScrObj[2];
extern cOriginParts g_originPartsListTopScrBlk; /* only its member next is used */
extern cOriginParts g_originPartsListTopScrObj;
extern PRIM_MEMORY_INFO gPrimMemoryInfoSObj[SOBJ_PRIM_MAX];
extern PRIM_MEMORY_INFO gPrimMemoryInfoSBlk[SBLK_PRIM_MAX];
extern cOriginParts *g_pOriginPartsListTopScrBlk;
extern cOriginParts *g_pOriginPartsListTopScrObj;
extern cOriginParts *g_pOriginPartsListEndScrBlk[2];
extern cOriginParts *g_pOriginPartsListEndScrObj[2];

void InitOriginPartsList();
int GetOriginPartsListSize(cOriginParts *, int);
void OriginPartsListPushBack(cOriginParts *, cOriginParts **, cOriginParts *, int);
cOriginParts *OriginPartsListErase(cOriginParts *, cOriginParts **, cOriginParts *, int);

#endif
