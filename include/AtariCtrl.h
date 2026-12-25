#ifndef ATARICTRL_H
#define ATARICTRL_H

#include "cMemory.h"
#include "types.h"
#include "vec.h"

class cObj;
class cScrSetMdl;

/* cAtmPoly::flag. The kind of ground: every kind has its own dust and its own sound of a step. */
enum
{
    FLOOR_EARTH = 0x1,
    FLOOR_2 = 0x2,           /* sounds like earth, but the dust is another */
    FLOOR_MUD = 0x4,
    FLOOR_SNOW = 0x8,
    FLOOR_WATER = 0x10,
    FLOOR_20 = 0x20,         /* only a few small places in the rooms 1 and 4 */
    FLOOR_40 = 0x40,         /* no dust, a sound of its own; most of it in the castles */
    FLOOR_80 = 0x80,         /* no dust and no sound */
    FLOOR_GRASS = 0x100,     /* GUESS: what grows there; a blow throws it up, in each room another effect */
    FLOOR_SHORE = 0x200,     /* only in room 4, beside the water; sounds like water, but with dust */
    FLOOR_WAVES = 0x800      /* all the water of room 7: there are always waves around the player, also when he stands */
};

/* The same: whom it stops, or who can stand on it. HitCheck() and GetPosY() look only for the kinds they are given. */
enum
{
    ATARI_BATTLE_END = 0x400,   /* GUESS: with ATARI_WALL_PL: the end of the battlefield, shows a sign */
    ATARI_WALL_PL = 0x1000,     /* for the player; also a slope that is too steep for him */
    ATARI_WALL = 0x2000,        /* for the enemies */
    ATARI_CAMERA = 0x10000,     /* for the camera */
    ATARI_GROUND_PL = 0x100000, /* for the player */
    ATARI_GROUND = 0x200000,    /* for the enemies */
    ATARI_SHOT = 0x2000000      /* stops shots */
};

/* The most polygons one line can hit, and the most squares it can go through. */
enum
{
    ATARI_HIT_MAX = 32,
    ATARI_LINE_BLOCK_MAX = 32
};

/* The squares of the stage that a line goes through. */
struct A_BLOCK_DATA
{
    void add(int blockNo) { no[num++] = blockNo; }

    u16 num;                      /* 0x00 */
    u16 no[ATARI_LINE_BLOCK_MAX]; /* 0x02: z * the number in a row + x */
    /* size 0x42 */
};

/* A polygon with four corners that stops what moves. */
struct cAtmPoly
{
    u32 flag;   /* 0x00: what it is and whom it stops */
    VEC pos[4]; /* 0x10 */
    VEC normal; /* 0x50 */
    /* size 0x60 */
};

/* The file of a stage: this, then for each square the polygons that stand in it. */
struct ATARI_FILE
{
    u16 field_0x00; /* 0x00: not used by any function */
    u16 blockNum;  /* 0x02 */
    u16 blockNumX; /* 0x04 */
    u16 blockNumZ; /* 0x06 */
    u8 field_0x08[8]; /* 0x08: not used by any function */
    /* size 0x10 */
};

struct ATARI_FILE_BLOCK
{
    u16 num;        /* 0x00 */
    cAtmPoly *poly; /* 0x04: in the file the distance from its start */
};

/* The same for one object, around its own origin. */
struct ATARI_OBJ
{
    u16 field_0x00;   /* 0x00: not used by any function */
    u16 polyNum; /* 0x02 */
    u8 field_0x04[8]; /* 0x04: not used by any function */
    f32 radius;       /* 0x0C: of a circle around everything */
    cAtmPoly poly[1]; /* 0x10: polyNum of them */
};

/* The objects that stand in a square. */
struct ATARI_OBJ_BLOCK
{
    u16 num;          /* 0x00 */
    cScrSetMdl **obj; /* 0x04 */
};

/* A polygon that was hit. */
struct cHitPoly
{
    u32 flag;       /* 0x00 */
    VEC normal;     /* 0x10 */
    cAtmPoly *poly; /* 0x20 */
    /* size 0x30 */
};

class cAtariData
{
public:
    cAtariData();
    ~cAtariData();
    void cAtari_Init(u8 *);
    void cAtari_Release();
    void setFileData(u8 *);
    int CheckBlock(A_BLOCK_DATA &, u16);
    int CheckSenbun(f32 *, f32 *, f32, f32, f32, f32);
    void SearchBlockNo2(A_BLOCK_DATA &, f32 *, f32 *);
    void SearchBlockNo(A_BLOCK_DATA &, f32 *, f32 *);
    int HitCheckPolygon(VEC &, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
    void HitCheckBlock(f32 *, f32 *, u32, u16);
    void HitCheckBlockSavePolyDataPointer(f32 *, f32 *, u32, u16, cAtmPoly **);
    void RotateObj(MTX, f32 *, f32 *, f32 *);
    int HitCheckBlock_Poly(f32 *from, f32 *to, u32 kind, u8 *data, f32 *pos, f32 *ang, u32 objKind);
    void HitCheckBlock_Obj2(f32 *, f32 *, u32, u16, u32, int *, cObj **);
    void HitCheckBlock_Obj2SavePolyPointer(f32 *, f32 *, u32, u16, u32, int *, cObj **, cAtmPoly **);
    int SortDivide(f32 *, u16, u16);
    u16 SortSub(MTX, cHitPoly *, f32 *, u16, u16, f32);
    void QuickSort(MTX, cHitPoly *, f32 *, u16, u16);
    void SortData(f32 *);
    u32 *HitCheck(u32 &, f32 *, f32 *, u32, u32, u32, int *, cObj **);
    u32 *HitCheckPointerSave(u32 &, f32 *, f32 *, u32, u32, cAtmPoly **, u32, int *, cObj **);
    int HitCheckBlock_Poly_One(f32 *, f32 *, u32, u8 *, f32 *, f32 *);
    int HitCheckBlock_Obj2_One(f32 *, f32 *, u32, u16);
    int HitCheckBlock_Obj2_OneSavePolyDataPointer(f32 *, f32 *, u32, u16, cAtmPoly **);
    int HitCheckBlock_One(f32 *, f32 *, u32, u16);
    int HitCheckBlock_OneSavePolyPointer(f32 *, f32 *, u32, u16, cAtmPoly **);
    int HitCheck(f32 *, f32 *, u32, u32);
    int HitCheckPointerSaveBool(f32 *, f32 *, u32, u32, cAtmPoly **);
    int getKoten(u32 *, u32, f32 *);
    int getHosen(u32 *, u32, f32 *);
    int getFlag(u32 *, u32, u32 &);
    f32 getHankei(void *);
    int Get_BlockPoint(u16, u16, f32 *, f32);
    void Check_BlockAndBlock(A_BLOCK_DATA &, u16);
    void Set_BlockArray();
    /* Cuts the stage into squares, each with a list of the objects that stand in it. */
    void initBlock(u32 numX, u32 numZ)
    {
        blockSize = 200.0f;
        blockHeap = cMemory::HEAP_DEFAULT;
        blockNumX = numX;
        blockNumZ = numZ;
        blockNum = blockNumX * blockNumZ;
        block = new (cMemory::HEAP_DEFAULT, 1, "D:/muhon/prog/AtariCtrl.h", 259) ATARI_OBJ_BLOCK[blockNum];
    }

    u16 hitNum;                      /* 0x000 */
    VEC hitPos[ATARI_HIT_MAX];       /* 0x010: the nearest first */
    cHitPoly hitPoly[ATARI_HIT_MAX]; /* 0x210 */
    int hitObjNum;                   /* 0x810 */
    cObj *hitObj[10];                /* 0x814 */
    u8 *fileData;                    /* 0x83C */
    ATARI_FILE *file;                /* 0x840: the same */
    ATARI_FILE_BLOCK *fileBlock;     /* 0x844 */
    cAtmPoly *filePoly;              /* 0x848 */
    ATARI_OBJ *objData;              /* 0x84C: of the object that is looked at */
    cMemory::HEAP_KIND blockHeap;    /* 0x850 */
    u16 blockNumX;                   /* 0x854 */
    u16 blockNumZ;                   /* 0x856 */
    u16 blockNum;                    /* 0x858 */
    f32 blockSize;                   /* 0x85C */
    ATARI_OBJ_BLOCK *block;          /* 0x860 */
    int checkNo;                     /* 0x864: counts the checks, so that no object is looked at twice in one */
    /* size 0x870 */
};

extern cAtariData cAD; /* 0x3CDC80 */

#endif
