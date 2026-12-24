#ifndef CSCROLL_H
#define CSCROLL_H

#include "types.h"
#include "cOriginParts.h"
#include "vector.h"

union QWORD;
class cObj;
class cObjScroll;

/* The ground of a room, in blocks that are drawn near the camera. */
class cScroll
{
public:
    enum
    {
        OBJ_MAX = 0x1324
    };

    cScroll();
    ~cScroll();
    int GetClipBlockBitsPointer(int, int, int);
    void InitScrArray();
    void ClearScrArray();
    void Release();
    void SetDMATagsScroll(PARTS_TAGS *, cOriginParts *);
    void PrepareTrans(cObj *, cOriginParts *, PARTS_TAGS *);
    void SetOT(cOriginParts *, PARTS_TAGS *);
    void SetGlobalMatrix2DMA(QWORD *, PARTS_TRANS_TAGS *);
    int Initialize(u32, u32, int);
    int InitializeTest(u32, u32, int);
    void SetClipDistGame();
    void SetClipDistEvent();
    void MoveOld(); /* return type ? */
    void Move();
    void CalcDrawObject();
    void MoveTest();
    int CheckClipData(int, int);
    void SetEvClip(int no);
    int GetDrawBlockIndexByIndex(int no, int x, int z);
    cOriginParts *TransOld();
    void Trans();
    void TransTest();
    int IsDrawPosition(f32 *);
    void db_ScrTrans();
    /* Empties the list and gives it room for all models. */
    void InitVector()
    {
        objList.clear();
        objList.reserve(OBJ_MAX);
    }

    u8 field_0x00[0x1C];               /* 0x000 */
    int clipGame;                      /* 0x01C: 0 while an event has its own distance of view */
    f32 fogOfs;                        /* 0x020 GUESS: is added to the fog of the ground */
    f32 field_0x24;                    /* 0x024: two of the distances of the room (AFG) */
    f32 field_0x28;                    /* 0x028 */
    f32 field_0x02c;                   /* 0x02C: how far the models of the scenery are seen */
    f32 field_0x030;                   /* 0x030: the same for those whose texture moves */
    u8 field_0x34[0x19C];              /* 0x034 */
    u8 field_0x1d0[0x3624];            /* 0x1D0 */
    int field_0x37f4[12];              /* 0x37F4 ? */
    int field_0x3824[19];              /* 0x3824 ? */
    int field_0x3870;                  /* 0x3870 ? */
    vector<cObjScroll *> objList;      /* 0x3874 */
    void *clipData[8];                 /* 0x3884: the parts CLP of the room's file */
    int evClip;                        /* 0x38A4 */
    /* size 0x38A8 or more */
};

extern cScroll *g_rScr;

extern u8 scrClipTblBit[0x4]; /* 0x2BA3C4 ? */
extern int pgScrOriginParts; /* 0x2BA3C8 ? */
extern int pgScrPartsTags; /* 0x2BA3CC ? */
extern u8 g_scrObjClipDist[0x98]; /* 0x2BA3D0 ? */
extern u8 scrClipTblOfs[0x1B88]; /* 0x2BA468 ? */
extern cScroll g_Scroll; /* 0x64D180 */
extern cOriginParts gScrOriginParts[600]; /* 0x650A28 */
extern u8 gScrPartsTags[0x1E780]; /* 0x694A00 ? */

#endif
