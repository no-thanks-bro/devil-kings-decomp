#ifndef CSCRSET_H
#define CSCRSET_H

#include "cMemory.h"
#include "cScrSetMdl.h"
#include "cBlock.h"
#include "cOriginParts.h"
#include "types.h"
#include "vector.h"

union QWORD;
struct _PLAYER_PARAM;
class cObj;
class cScrSetMdl;

/* The scenery of a room. */
class cScrSet
{
public:
    cScrSet();
    void SetUvScroll(f32, f32, int, int, f32);
    void CalcUvScroll();
    void InitVector();
    int scrModelSet_Data(u16);
    int scrSetModelLoad(u16);
    void SetBGFog(int);
    int scrSetModel_DataTest(u16);
    int scrSetModel_DataOld(u16);
    int scrSetModel_Data(u16);
    void scrWaitMdlInit();
    void scrMdlSysInitStage();
    void scrMdlSysInit();
    void scrMdlSysRelease();
    int createScrSet();
    int createScrSetWait();
    int createScrSetSt();
    void ReqWind();
    void MoveWind();
    void scrMdlTagSetMdl(cScrSetMdl *, int, u64);
    void scrMdlTagSetMdlTest(cScrSetMdl *, int, u64);
    void scrMdlTagSetMdlST(cScrSetMdl *, int, u64, f32, f32);
    void scrMdlTagSetMdlSTTest(cScrSetMdl *, int, u64, f32, f32);
    void scrMdlTransMdl(cScrSetMdl *);
    void scrMdlTransMdlTest(cScrSetMdl *);
    void scrMdlTagSet();
    void scrMdlTagSetTest();
    void scrMdlTrans();
    void scrMdlTransTest();
    void scrMdlTrans(u32); /* return type ? */
    void scrMdlWorkRelease(u32);
    void scrMdlTagRelease();
    void SetDMATags(PARTS_TAGS *, cOriginParts *);
    void PrepareTrans(cObj *, cOriginParts *, PARTS_TAGS *);
    void PrepareTransST(cObj *, cOriginParts *, PARTS_TAGS *, f32, f32);
    void SetGlobalMatrix2DMA(QWORD *, PARTS_TRANS_TAGS *);
    void setArray(cScrSetMdl *);
    virtual ~cScrSet() {}
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeMdl(cScrSetMdl *mdl) { Memory.freeHeap(mdl, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/cScrSet.h", 0); }

    int field_0x00;                  /* 0x000 */
    int field_0x04;                  /* 0x004 */
    f32 field_0x08;                  /* 0x008 ? */
    f32 field_0x0c;                  /* 0x00C ? */
    u8 field_0x10[0x120];            /* 0x010 */
    cBlock<cScrSetMdl> field_0x130;  /* 0x130 */
    int field_0x150;                 /* 0x150 */
    int field_0x154[167];            /* 0x154 */
    int field_0x3f0[31];             /* 0x3F0 ? */
    int field_0x46c;                 /* 0x46C ? */
    cScrSetMdl *mdl[207];            /* 0x470 */
    int field_0x7ac;                 /* 0x7AC */
    int field_0x7b0;                 /* 0x7B0 */
    int field_0x7b4;                 /* 0x7B4 */
    u32 mdlNum;                      /* 0x7B8: how many of mdl[] the room has */
    int field_0x7bc[201];            /* 0x7BC */
    f32 field_0xae0;                 /* 0xAE0 */
    f32 field_0xae4;                 /* 0xAE4 */
    int field_0xae8;                 /* 0xAE8 ? */
    int field_0xaec;                 /* 0xAEC ? */
    int field_0xaf0;                 /* 0xAF0 ? */
    _PLAYER_PARAM *field_0xaf4;      /* 0xAF4 ? */
    f32 field_0xaf8;                 /* 0xAF8 */
    f32 field_0xafc;                 /* 0xAFC */
    cScrSetMdl *field_0xb00;         /* 0xB00 */
    cScrSetMdl *field_0xb04[8];      /* 0xB04 */
    int field_0xb24;                 /* 0xB24 ? */
    cOriginParts *field_0xb28;       /* 0xB28 ? */
    cOriginParts *field_0xb2c[1503]; /* 0xB2C ? */
    int field_0x22a8[31];            /* 0x22A8 ? */
    int field_0x2324;                /* 0x2324 ? */
    int field_0x2328;                /* 0x2328 */
    int field_0x232c[3039];          /* 0x232C */
    int field_0x52a8[31];            /* 0x52A8 ? */
    int field_0x5324;                /* 0x5324 ? */
    int field_0x5328;                /* 0x5328 */
    int field_0x532c;                /* 0x532C */
    f32 field_0x5330;                /* 0x5330 */
    int field_0x5334;                /* 0x5334 ? */
    int field_0x5338;                /* 0x5338 ? */
    f32 field_0x533c;                /* 0x533C */
    f32 field_0x5340;                /* 0x5340 ? */
    u8 field_0x5344[0xC];            /* 0x5344 */
    f32 field_0x5350;                /* 0x5350 ? */
    u8 field_0x5354[0xC];            /* 0x5354 */
    int field_0x5360;                /* 0x5360 */
    u8 field_0x5364[0x4];            /* 0x5364 */
    f32 field_0x5368;                /* 0x5368 */
    f32 field_0x536c;                /* 0x536C ? */
    f32 field_0x5370;                /* 0x5370 */
    f32 field_0x5374;                /* 0x5374 ? */
    int field_0x5378;                /* 0x5378 */
    f32 field_0x537c;                /* 0x537C ? */
    f32 field_0x5380;                /* 0x5380 */
    f32 field_0x5384;                /* 0x5384 */
    u8 field_0x5388[0x8];            /* 0x5388 */
    /* 0x5390: virtual table */
    /* size 0x53A0 */
};

extern cScrSet *pScrSetWork;

extern u8 uvsLoadTbl[0xA0]; /* 0x2ADED0 ? */
extern u8 windState[0x148]; /* 0x2ADF70 ? */
extern vector<cOriginParts *> originPartsListTbl; /* 0x601DB0 */
extern PARTS_ENV_NC_TAGS envTags; /* 0x602DC0 */

#endif
