#ifndef ATARICTRL_H
#define ATARICTRL_H

#include "cMemory.h"
#include "types.h"
#include "vec.h"

class cObj;
class cScrSetMdl;

/* cAtmPoly::flag: the kind of ground. Each kind has its own dust and footstep sound. */
enum
{
    FLOOR_EARTH = 0x1,
    FLOOR_2 = 0x2,           /* sounds like earth, but with a different dust */
    FLOOR_MUD = 0x4,
    FLOOR_SNOW = 0x8,
    FLOOR_WATER = 0x10,
    FLOOR_20 = 0x20,         /* only a few small spots in rooms 1 and 4 */
    FLOOR_40 = 0x40,         /* no dust, a sound of its own; mostly in the castles */
    FLOOR_80 = 0x80,         /* no dust and no sound */
    FLOOR_GRASS = 0x100,     /* GUESS: what grows there; attacks throw it up, with a different effect in each room */
    FLOOR_SHORE = 0x200,     /* only in room 4, beside the water; sounds like water, but raises dust */
    FLOOR_WAVES = 0x800      /* all the water of room 7: there are always waves around the player, even when he stands still */
};

/* cAtmPoly::flag: who is blocked by the polygon or can stand on it. HitCheck() and GetPosY() test only the kinds that they are given. */
enum
{
    ATARI_BATTLE_END = 0x400,   /* GUESS: with ATARI_WALL_PL: the border of the battlefield, shows a sign */
    ATARI_WALL_PL = 0x1000,     /* wall for the player; also a slope that is too steep for him */
    ATARI_WALL = 0x2000,        /* wall for the enemies */
    ATARI_CAMERA = 0x10000,     /* wall for the camera */
    ATARI_CEILING = 0x20000,    /* above the camera (cCamera::HitCheckCeiling); neither ground nor wall for it */
    ATARI_GROUND_PL = 0x100000, /* ground for the player */
    ATARI_GROUND = 0x200000,    /* ground for the enemies */
    ATARI_SEE_THROUGH = 0x400000, /* polygon of an object: the object becomes transparent when it hides the player (cCamera::CheckSeeThrough) */
    ATARI_SHOT = 0x2000000      /* blocks projectiles */
};

/* The maximum number of polygons that a line can hit, and of grid cells that it can cross. */
enum
{
    ATARI_HIT_MAX = 32,
    ATARI_LINE_BLOCK_MAX = 32
};

/* The side length of a grid cell. */
#define ATARI_BLOCK_SIZE 200.0f

/* The grid cells that a line crosses. */
struct A_BLOCK_DATA
{
    void add(int blockNo) { no[num++] = blockNo; }

    u16 num;                      /* 0x00 */
    u16 no[ATARI_LINE_BLOCK_MAX]; /* 0x02: z * cells per row + x */
    /* size 0x42 */
};

/* A collision polygon with four corners. */
struct cAtmPoly
{
    u32 flag;   /* 0x00: the kind of ground, and who is blocked */
    VEC pos[4]; /* 0x10 */
    VEC normal; /* 0x50 */
    /* size 0x60 */
};

/* The collision file of a stage: this header, then the polygons of each grid cell. */
struct ATARI_FILE
{
    u16 field_0x00; /* 0x00: not used */
    u16 blockNum;  /* 0x02 */
    u16 blockNumX; /* 0x04 */
    u16 blockNumZ; /* 0x06 */
    u8 field_0x08[8]; /* 0x08: not used */
    /* size 0x10 */
};

struct ATARI_FILE_BLOCK
{
    u16 num;        /* 0x00 */
    cAtmPoly *poly; /* 0x04: in the file an offset from its start */
};

/* The collision data of one object, relative to its origin. */
struct ATARI_OBJ
{
    u16 field_0x00;   /* 0x00: not used */
    u16 polyNum; /* 0x02 */
    u8 field_0x04[8]; /* 0x04: not used */
    f32 radius;       /* 0x0C: radius of a circle around the whole object */
    cAtmPoly poly[1]; /* 0x10: polyNum of them */
};

/* The objects in a grid cell. */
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
    void cAtari_Init(u8 *data);
    void cAtari_Release();
    void setFileData(u8 *data);
    int CheckBlock(A_BLOCK_DATA &line, u16 no);
    int CheckSenbun(f32 *from, f32 *to, f32 x0, f32 z0, f32 x1, f32 z1);
    void SearchBlockNo2(A_BLOCK_DATA &line, f32 *from, f32 *to);
    void SearchBlockNo(A_BLOCK_DATA &line, f32 *from, f32 *to);
    int HitCheckPolygon(VEC &out, f32 *from, f32 *to, f32 *p0, f32 *p1, f32 *p2, f32 *p3, f32 *normal);
    void HitCheckBlock(f32 *from, f32 *to, u32 kind, u16 no);
    void HitCheckBlockSavePolyDataPointer(f32 *from, f32 *to, u32 kind, u16 no, cAtmPoly **last);
    void RotateObj(MTX corner, f32 *normal, f32 *pos, f32 *ang);
    /* kind: which polygons are tested; objKind: for which of them the object is recorded too; kind2 is only tested for 0. */
    int HitCheckBlock_Poly(f32 *from, f32 *to, u32 kind, u8 *data, f32 *pos, f32 *ang, u32 objKind);
    void HitCheckBlock_Obj2(f32 *from, f32 *to, u32 kind, u16 no, u32 objKind, int *objNum, cObj **obj);
    void HitCheckBlock_Obj2SavePolyPointer(f32 *from, f32 *to, u32 kind, u16 no, u32 objKind, int *objNum, cObj **obj, cAtmPoly **last);
    int SortDivide(f32 *dist, u16 first, u16 last);
    u16 SortSub(MTX pos, cHitPoly *poly, f32 *dist, u16 first, u16 last, f32 middle);
    void QuickSort(MTX pos, cHitPoly *poly, f32 *dist, u16 first, u16 last);
    void SortData(f32 *from);
    u32 *HitCheck(u32 &num, f32 *from, f32 *to, u32 kind, u32 kind2, u32 objKind, int *objNum, cObj **obj);
    u32 *HitCheckPointerSave(u32 &num, f32 *from, f32 *to, u32 kind, u32 kind2, cAtmPoly **last, u32 objKind, int *objNum, cObj **obj);
    int HitCheckBlock_Poly_One(f32 *from, f32 *to, u32 kind, u8 *data, f32 *pos, f32 *ang);
    int HitCheckBlock_Obj2_One(f32 *from, f32 *to, u32 kind, u16 no);
    int HitCheckBlock_Obj2_OneSavePolyDataPointer(f32 *from, f32 *to, u32 kind, u16 no, cAtmPoly **last);
    int HitCheckBlock_One(f32 *from, f32 *to, u32 kind, u16 no);
    int HitCheckBlock_OneSavePolyPointer(f32 *from, f32 *to, u32 kind, u16 no, cAtmPoly **last);
    int HitCheck(f32 *from, f32 *to, u32 kind, u32 kind2);
    int HitCheckPointerSaveBool(f32 *from, f32 *to, u32 kind, u32 kind2, cAtmPoly **last);
    int getKoten(u32 *result, u32 no, f32 *out);
    int getHosen(u32 *result, u32 no, f32 *out);
    int getFlag(u32 *result, u32 no, u32 &out);
    f32 getHankei(void *data);
    int Get_BlockPoint(u16 from, u16 no, f32 *pos, f32 radius);
    void Check_BlockAndBlock(A_BLOCK_DATA &around, u16 no);
    void Set_BlockArray();
    /* Divides the stage into grid cells, each with a list of the objects in it. */
    void initBlock(u32 numX, u32 numZ)
    {
        blockSize = ATARI_BLOCK_SIZE;
        blockHeap = cMemory::HEAP_DEFAULT;
        blockNumX = numX;
        blockNumZ = numZ;
        blockNum = blockNumX * blockNumZ;
        block = new (cMemory::HEAP_DEFAULT, 1, "D:/muhon/prog/AtariCtrl.h", 259) ATARI_OBJ_BLOCK[blockNum];
    }

    u16 hitNum;                      /* 0x000 */
    VEC hitPos[ATARI_HIT_MAX];       /* 0x010: the nearest one first */
    cHitPoly hitPoly[ATARI_HIT_MAX]; /* 0x210 */
    int hitObjNum;                   /* 0x810 */
    cObj *hitObj[10];                /* 0x814 */
    u8 *fileData;                    /* 0x83C */
    ATARI_FILE *file;                /* 0x840: the same file as above */
    ATARI_FILE_BLOCK *fileBlock;     /* 0x844 */
    cAtmPoly *filePoly;              /* 0x848 */
    ATARI_OBJ *objData;              /* 0x84C: data of the object that is tested now */
    cMemory::HEAP_KIND blockHeap;    /* 0x850 */
    u16 blockNumX;                   /* 0x854 */
    u16 blockNumZ;                   /* 0x856 */
    u16 blockNum;                    /* 0x858 */
    f32 blockSize;                   /* 0x85C */
    ATARI_OBJ_BLOCK *block;          /* 0x860 */
    int checkNo;                     /* 0x864: number of the current check, so that no object is tested twice in it */
    /* size 0x870 */
};

extern cAtariData cAD; /* 0x3CDC80 */

#endif
