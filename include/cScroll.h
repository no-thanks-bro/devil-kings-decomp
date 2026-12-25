#ifndef CSCROLL_H
#define CSCROLL_H

#include "types.h"
#include "cOriginParts.h"
#include "vector.h"

struct PARTS_TAGS;
struct PARTS_TRANS_TAGS;
union QWORD;
class cObj;
class cObjScroll;
class cOriginParts;

/* The side length of a grid cell of the stage. */
#define BLOCK_SIZE 200.0f

/* The ground file of a room. */
struct SCR_FILE
{
    char id[4];    /* 0x00: "scd" */
    int field_0x04[2]; /* 0x04: not used, 0 in every file */
    int modelNum;  /* 0x0C */
    int field_0x10; /* 0x10: not used, 0 in every file */
    u32 modelOfs;  /* 0x14: offset of SCR_FILE_GROUND [modelNum] from the start of the file */
};

struct SCR_FILE_GROUND
{
    f32 pos[3];  /* 0x00 */
    f32 ang[3];  /* 0x0C */
    f32 scale[3]; /* 0x18: the game uses the first value for all three axes */
    int no;      /* 0x24: index of the entry */
    u8 field_0x28[0x20]; /* 0x28: not used, 0 in every file */
    u32 mdbOfs;  /* 0x48: offset from the start of the file */
    u8 field_0x4c[4]; /* 0x4C: not used, never filled: 0xCC in every file */
    /* size 0x50 */
};

/* Grid cells that are not drawn during an event. */
struct CLIP_DATA
{
    int x;
    int z;
};

struct CLIP_TABLE
{
    int num;
    CLIP_DATA data[1]; /* num of them */
};

/* The ground of a room, divided into blocks that are drawn near the camera. */
class cScroll
{
public:
    enum
    {
        BLOCK_NUM_X = 60,
        BLOCK_NUM_Z = 60,
        DRAW_BLOCK_NUM = 27, /* number of blocks that are drawn */
        CLIP_TABLE_MAX = 8,
        OBJ_MAX = 0x1324
    };

    char *GetClipBlockBitsPointer(int dir, int side, int no);
    cScroll();
    ~cScroll();
    void InitScrArray();
    void ClearScrArray();
    void Release();
    void SetDMATagsScroll(PARTS_TAGS *tags, cOriginParts *parts);
    void PrepareTrans(cObj *obj, cOriginParts *parts, PARTS_TAGS *tags);
    void SetOT(cOriginParts *parts, PARTS_TAGS *tags);
    void SetGlobalMatrix2DMA(QWORD *packet, PARTS_TRANS_TAGS *tags);
    int Initialize(u32 scrFile, u32 texFile, int texNo);
    int InitializeTest(u32 scrFile, u32 texFile, int texNo);
    void SetClipDistGame();
    void SetClipDistEvent();
    void MoveOld();
    void Move();
    void CalcDrawObject();
    void MoveTest();
    int CheckClipData(int x, int z);
    void SetEvClip(int no);
    int GetDrawBlockIndexByIndex(int no, int x, int z);
    void TransOld();
    void Trans();
    void TransTest();
    int IsDrawPosition(f32 *pos); /* 1 = the square with this place is NOT drawn */
    void db_ScrTrans();
    /* Empties the list and reserves memory for all models. */
    void InitVector()
    {
        objList.clear();
        objList.reserve(OBJ_MAX);
    }

    int drawDir;  /* 0x00: the direction of the camera, in eighths of a circle */
    int drawSide; /* 0x04: the quarter of the grid cell that contains the camera */
    int field_0x08; /* 0x08: only set to 0 */
    int field_0x0c; /* 0x0C: only set to 0 */
    int field_0x10; /* 0x10: only set to 0 */
    int field_0x14; /* 0x14: only set to 0 */
    int field_0x18; /* 0x18: only set to 0 */
    int clipGame;  /* 0x1C: 0 while an event uses its own draw distance */
    /* Distant objects become transparent: from the depth alphaFogZ on, by alphaFogRate (of 128) per unit of depth.
       This is the depth on the screen, which decreases with the distance. */
    f32 alphaFogOfs;  /* 0x20: added to alphaFogZ */
    f32 alphaFogZ;    /* 0x24 */
    f32 alphaFogRate; /* 0x28 */
    f32 clipDist;  /* 0x2C: draw distance of the scenery models */
    f32 clipDistST; /* 0x30: the same for models with a scrolling texture */
    cObjScroll *block[BLOCK_NUM_Z * BLOCK_NUM_X]; /* 0x34: the ground block of each grid cell */
    vector<cObjScroll *> objList;                 /* 0x3874 */
    CLIP_TABLE *clipTable[CLIP_TABLE_MAX];        /* 0x3884 */
    int clipNo;                                   /* 0x38A4: the current entry, -1 = none */
    /* size 0x38A8 */
};

extern cScroll *g_rScr;

extern cScroll g_Scroll;

#endif
