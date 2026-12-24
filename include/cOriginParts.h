#ifndef CORIGINPARTS_H
#define CORIGINPARTS_H

#include "types.h"
#include "libgs.h"
#include "vec.h"

struct G_MATS_SCROLL;
struct PARTS_ENV_NC_TAGS;
struct PARTS_ENV_TAGS;
struct PARTS_TAGS;
struct PARTS_TRANS_TAGS;
class cObj;
class cOriginParts;

struct G_MATS
{
    VEC field_0x00; /* 0x000 ? */
    VEC field_0x10;     /* 0x010 ? */
    VEC field_0x20;     /* 0x020 ? */
    VEC field_0x30;     /* 0x030 ? */
    VEC field_0x40;     /* 0x040 ? */
    VEC field_0x50;     /* 0x050 ? */
    VEC field_0x60;     /* 0x060 ? */
    VEC field_0x70;     /* 0x070 ? */
    VEC field_0x80;     /* 0x080 ? */
    VEC field_0x90;     /* 0x090 ? */
    VEC field_0xa0;     /* 0x0A0 ? */
    VEC field_0xb0;     /* 0x0B0 ? */
    VEC field_0xc0;     /* 0x0C0 ? */
    VEC field_0xd0;     /* 0x0D0 ? */
    VEC field_0xe0;     /* 0x0E0 ? */
    VEC field_0xf0;     /* 0x0F0 ? */
    int field_0x100[2]; /* 0x100 ? */
    int field_0x108;    /* 0x108 ? */
    int field_0x10c;    /* 0x10C ? */
    VEC field_0x110;    /* 0x110 */
    QWORD field_0x120;  /* 0x120 */
    /* size 0x130 or more */
};

struct G_MATS_SCROLL
{
    MTX field_0x00; /* 0x000 */
    MTX field_0x40;  /* 0x040 */
    MTX field_0x80;  /* 0x080 */
    MTX field_0xc0;  /* 0x0C0 */
    VEC field_0x100; /* 0x100 ? */
    VEC field_0x110; /* 0x110 ? */
    VEC field_0x120; /* 0x120 ? */
    VEC field_0x130; /* 0x130 ? */
    /* size 0x140 or more */
};

struct PARTS_ENV_NC_TAGS
{
    int field_0x00[2]; /* 0x000 ? */
    int field_0x08;    /* 0x008 ? */
    int field_0x0c;    /* 0x00C ? */
    int field_0x10[2]; /* 0x010 ? */
    int field_0x18;    /* 0x018 ? */
    int field_0x1c;    /* 0x01C ? */
    int field_0x20[2]; /* 0x020 ? */
    int field_0x28[2]; /* 0x028 ? */
    int field_0x30[2]; /* 0x030 ? */
    int field_0x38[2]; /* 0x038 ? */
    int field_0x40[2]; /* 0x040 ? */
    int field_0x48[2]; /* 0x048 ? */
    int field_0x50[2]; /* 0x050 ? */
    int field_0x58[2]; /* 0x058 ? */
    int field_0x60[2]; /* 0x060 ? */
    int field_0x68[2]; /* 0x068 ? */
    int field_0x70[2]; /* 0x070 ? */
    int field_0x78[2]; /* 0x078 ? */
    int field_0x80[2]; /* 0x080 ? */
    int field_0x88;    /* 0x088 ? */
    int field_0x8c;    /* 0x08C ? */
    /* size 0x90 or more */
};

struct PARTS_ENV_TAGS
{
    int field_0x00[2]; /* 0x000 ? */
    int field_0x08;    /* 0x008 ? */
    int field_0x0c;    /* 0x00C ? */
    int field_0x10;    /* 0x010 ? */
    int field_0x14;    /* 0x014 ? */
    int field_0x18;    /* 0x018 ? */
    int field_0x1c;    /* 0x01C ? */
    VEC field_0x20;    /* 0x020 */
    VEC field_0x30;    /* 0x030 */
    int field_0x40[2]; /* 0x040 ? */
    int field_0x48;    /* 0x048 ? */
    int field_0x4c;    /* 0x04C ? */
    VEC field_0x50;    /* 0x050 */
    int field_0x60[2]; /* 0x060 ? */
    int field_0x68[2]; /* 0x068 ? */
    int field_0x70[2]; /* 0x070 ? */
    int field_0x78[2]; /* 0x078 ? */
    int field_0x80[2]; /* 0x080 ? */
    int field_0x88;    /* 0x088 ? */
    int field_0x8c;    /* 0x08C ? */
    int field_0x90[2]; /* 0x090 ? */
    int field_0x98;    /* 0x098 ? */
    int field_0x9c;    /* 0x09C ? */
    /* size 0xA0 or more */
};

struct PARTS_TRANS_TAGS
{
    int field_0x00[2]; /* 0x000 ? */
    int field_0x08;    /* 0x008 ? */
    int field_0x0c;    /* 0x00C ? */
    int field_0x10[2]; /* 0x010 ? */
    int field_0x18;    /* 0x018 ? */
    int field_0x1c;    /* 0x01C ? */
    /* size 0x20 or more */
};

struct PARTS_TAGS
{
    PARTS_TRANS_TAGS field_0x00; /* 0x000 */
    int field_0x20[2];   /* 0x020 ? */
    int field_0x28;      /* 0x028 ? */
    int field_0x2c;      /* 0x02C ? */
    int field_0x30[2];   /* 0x030 ? */
    int field_0x38;      /* 0x038 ? */
    int field_0x3c;      /* 0x03C ? */
    int field_0x40[2];   /* 0x040 ? */
    int field_0x48;      /* 0x048 ? */
    int field_0x4c;      /* 0x04C ? */
    u32 field_0x50;      /* 0x050 */
    u8 field_0x54[0x4];  /* 0x054 */
    int field_0x58;      /* 0x058 ? */
    int field_0x5c;      /* 0x05C ? */
    u8 field_0x60[0x60]; /* 0x060 */
    QWORD *field_0xc0;   /* 0x0C0 */
    u8 field_0xc4[0x4];  /* 0x0C4 */
    /* size 0xC8 or more */
};

class PRIM_MEMORY_INFO
{
public:
    int GetUsePrimMemoryInfoNumScrollBlock();
    int GetUsePrimMemorySizeScrollBlock();
    int GetUsePrimMemorySizeScrollObj();

    int field_0x00;           /* 0x000 ? */
    int field_0x04;           /* 0x004 ? */
    u8 field_0x08[0x4];       /* 0x008 */
    int field_0x0c;           /* 0x00C ? */
    int field_0x10;           /* 0x010 ? */
    int field_0x14;           /* 0x014 */
    int field_0x18;           /* 0x018 ? */
    int field_0x1c;           /* 0x01C ? */
    int field_0x20;           /* 0x020 ? */
    int field_0x24;           /* 0x024 ? */
    cOriginParts *field_0x28; /* 0x028 ? */
    int field_0x2c;           /* 0x02C ? */
    int field_0x30;           /* 0x030 ? */
    u8 field_0x34[0x4];       /* 0x034 */
    int field_0x38;           /* 0x038 ? */
    int field_0x3c;           /* 0x03C ? */
    int field_0x40;           /* 0x040 */
    int field_0x44;           /* 0x044 ? */
    int field_0x48;           /* 0x048 ? */
    int field_0x4c;           /* 0x04C ? */
    int field_0x50;           /* 0x050 ? */
    cOriginParts *field_0x54; /* 0x054 ? */
    /* size 0x58 or more */
};

class cOriginParts
{
public:
    cOriginParts();
    ~cOriginParts();
    void InitVector();
    void Init();
    static int GetSObjPrimMemory(cOriginParts *, PRIM_MEMORY_INFO *, int *, int, int);
    static void SetDrawListScrBlk(cOriginParts *, int);
    static void ReturnSObjPrimMemoryScrBlk();
    static void SetDrawListScrObj(cOriginParts *, int);
    void ReturnSObjPrimMemoryScrObj();
    static void ReturnSObjPrimMemory(cOriginParts *, int *);
    void ResetStatics();
    static void ReleasePrimMemoryInfo();
    void PreparePrimMemory(void *);
    void ResetPrimMemory(PRIM_MEMORY_INFO *, int *, int, int);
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
    int getVertexPtr();
    int getNormalPtr();
    int getStPtr();
    int getColorPtr();
    int getWeightPtr();
    int getVertexNum();
    int getTextureNo();
    void PrepareRefMesnNo();
    int getRefBoneNo(int);
    int getNumRefBone(int);
    int getNumRefBone();
    void PrepareRefBoneNo();
    void InitDMATag(PARTS_TAGS *, QWORD *, QWORD *, QWORD *, QWORD *, int);
    int CreateDmaPrimData(int, int, int);
    int SetClutTag(QWORD *, int);
    void SetClutData(PARTS_ENV_TAGS *, int);
    void CreateDmaData(u64, int, int, int, int, int);
    int CreateDmaPrimDataW2(int, int, int);
    void CreateDmaDataW2(u64, int, int, int, int, int);
    int CreateDmaPrimDataScrollBlock(int, int, int);
    void CreateDmaDataScrollBlock(int, int);
    int CreateDmaPrimDataScrollBlockTest(int, int, int);
    void CreateDmaDataScrollBlockTest(int, int);
    void CreateDmaDataScrObj(u64, PARTS_ENV_NC_TAGS *, int, int);
    int CreateDmaPrimDataScrObj(int, int, int);
    void CreateDmaDataScrObjTest(u64, PARTS_ENV_NC_TAGS *, int, int);
    int CreateDmaPrimDataScrObjTest(int, int, int);
    void CreateDmaDataScrObjW2(u64, PARTS_ENV_NC_TAGS *, int, int);
    int CreateDmaPrimDataScrObjW2(int, int, int);
    void CreateDmaDataScrObjW2Test(u64, PARTS_ENV_NC_TAGS *, int, int);
    int CreateDmaPrimDataScrObjW2Test(int, int, int);
    void PrepareTransScrollBlock(cObj *, G_MATS_SCROLL *);
    void PrepareTransScrollObj(cObj *, G_MATS_SCROLL *);
    void PrepareTransScrollBlockST(cObj *, G_MATS_SCROLL *, f32, f32);
    void Set2OTScrollBlock(PARTS_TRANS_TAGS *, int);

    static cOriginParts *m_pstPrim;
    static cOriginParts *m_pstPrimStart;
    static cOriginParts *m_pstPrimEnd;
    static int m_usePrimMemorySize;
    static int m_pstPrimScroll;
    static int m_pstPrimScrollStart;
    static int m_pstPrimScrollEnd;
    static int m_usePrimScrollMemorySize;
    static int m_pstPrimScrollObj;
    static int m_pstPrimScrollObjStart;
    static int m_pstPrimScrollObjEnd;
    static int m_usePrimScrollObjMemorySize;
    static int m_pstPrimScrollObjTest;
    static cOriginParts *m_pstPrimScrollObjStartTest;
    static int m_pstPrimScrollObjEndTest;
    static int m_usePrimScrollObjMemorySizeTest;
    static PARTS_ENV_TAGS *m_pstPrimObj;
    static int m_pstPrimObjStart;
    static int m_pstPrimObjEnd;
    static int m_usePrimObjMemorySize;
    static PRIM_MEMORY_INFO m_numUseSObjPrimInfo;
    static PRIM_MEMORY_INFO m_numUseSBlkPrimInfo;

    int field_0x00;             /* 0x000 */
    u32 *field_0x04;            /* 0x004 ? */
    int field_0x08;             /* 0x008 */
    int field_0x0c;             /* 0x00C */
    int field_0x10;             /* 0x010 */
    u8 field_0x14;              /* 0x014 */
    u8 field_0x15[0x3];         /* 0x015 */
    int *field_0x18;            /* 0x018 ? */
    int field_0x1c;             /* 0x01C */
    void *field_0x20;           /* 0x020 */
    f32 field_0x24;             /* 0x024 */
    PARTS_TAGS *field_0x28;     /* 0x028 ? */
    f32 field_0x2c;             /* 0x02C */
    f32 field_0x30;             /* 0x030 */
    int field_0x34;             /* 0x034 */
    int field_0x38[21];         /* 0x038 ? */
    int field_0x8c;             /* 0x08C ? */
    PARTS_TAGS *field_0x90[25]; /* 0x090 ? */
    int field_0xf4;             /* 0x0F4 ? */
    void *field_0xf8[24];       /* 0x0F8 */
    int field_0x158;            /* 0x158 */
    int field_0x15c;            /* 0x15C */
    int field_0x160;            /* 0x160 */
    int field_0x164;            /* 0x164 */
    int field_0x168;            /* 0x168 */
    int field_0x16c;            /* 0x16C */
    int field_0x170;            /* 0x170 */
    int numRefBone;             /* 0x174 ? */
    int field_0x178;            /* 0x178 ? */
    int field_0x17c;            /* 0x17C */
    u8 field_0x180;             /* 0x180 */
    u8 field_0x181;             /* 0x181 */
    u8 field_0x182;             /* 0x182 ? */
    u8 field_0x183[33];         /* 0x183 */
    int field_0x1a4;            /* 0x1A4 */
    u8 field_0x1a8;             /* 0x1A8 */
    u8 field_0x1a9[0x3];        /* 0x1A9 */
    void *field_0x1ac;          /* 0x1AC */
    int field_0x1b0;            /* 0x1B0 */
    int field_0x1b4;            /* 0x1B4 */
    int field_0x1b8;            /* 0x1B8 ? */
    u8 field_0x1bc;             /* 0x1BC */
    u8 field_0x1bd[0x3];        /* 0x1BD */
    int field_0x1c0;            /* 0x1C0 */
    s8 field_0x1c4;             /* 0x1C4 */
    u8 field_0x1c5[0x3];        /* 0x1C5 */
    cOriginParts *field_0x1c8;  /* 0x1C8 */
    int field_0x1cc;            /* 0x1CC ? */
    /* size 0x1D0 */
};

extern int Obj_id; /* 0x2ACE10 ? */
extern u8 Test_id_; /* 0x2ACE14 */
extern u8 g_originPartsPointerTblScrBlk[0x20]; /* 0x585238 ? */
extern u8 g_originPartsPointerTblScrObj[0x20]; /* 0x585258 ? */
extern cOriginParts g_originPartsListTopScrBlk; /* 0x585278 */
extern cOriginParts g_originPartsListTopScrObj; /* 0x585448 */
extern PRIM_MEMORY_INFO gPrimMemoryInfoSObj; /* 0x585618 */
extern PRIM_MEMORY_INFO gPrimMemoryInfoSBlk; /* 0x58A1B8 */
extern cOriginParts *g_pOriginPartsListTopScrBlk; /* 0x5951B8 */
extern cOriginParts *g_pOriginPartsListTopScrObj; /* 0x5951BC */
extern cOriginParts *g_pOriginPartsListEndScrBlk; /* 0x5951C0 */
extern cOriginParts *g_pOriginPartsListEndScrObj[14]; /* 0x5951C8 */

void InitOriginPartsList();
int GetOriginPartsListSize(cOriginParts *, int);
void OriginPartsListPushBack(cOriginParts *, cOriginParts **, cOriginParts *, int);
int OriginPartsListErase(cOriginParts *, cOriginParts **, cOriginParts *, int);

#endif
