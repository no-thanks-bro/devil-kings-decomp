#ifndef ATARICTRL_H
#define ATARICTRL_H

#include "cMemory.h"
#include "types.h"
#include "vec.h"

struct cAtmPoly;
class cObj;

struct A_BLOCK_DATA
{
    u16 field_0x00; /* 0x000 */
    u16 field_0x02;     /* 0x002 */
    u16 field_0x04;     /* 0x004 ? */
    u8 field_0x06[0x2]; /* 0x006 */
    /* size 0x8 or more */
};

struct cAtmPoly
{
    int field_0x00; /* 0x000 */
    u8 field_0x04[0xC]; /* 0x004 */
    f32 field_0x10;     /* 0x010 */
    u8 field_0x14[0xC]; /* 0x014 */
    f32 field_0x20;     /* 0x020 */
    u8 field_0x24[0xC]; /* 0x024 */
    f32 field_0x30;     /* 0x030 */
    u8 field_0x34[0xC]; /* 0x034 */
    f32 field_0x40;     /* 0x040 */
    u8 field_0x44[0xC]; /* 0x044 */
    VEC field_0x50;     /* 0x050 ? */
    /* size 0x60 or more */
};

struct cHitPoly
{
    VEC field_0x00; /* 0x000 ? */
    VEC field_0x10; /* 0x010 ? */
    VEC field_0x20; /* 0x020 ? */
    /* size 0x30 or more */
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
    int HitCheckBlock_Poly(f32 *, f32 *, u32, u8 *, f32 *, f32 *, u32);
    void HitCheckBlock_Obj2(f32 *, f32 *, u32, u16, u32, int *, cObj **);
    void HitCheckBlock_Obj2SavePolyPointer(f32 *, f32 *, u32, u16, u32, int *, cObj **, cAtmPoly **);
    int SortDivide(f32 *, u16, u16);
    int SortSub(MTX, cHitPoly *, f32 *, u16, u16, f32);
    void QuickSort(MTX, cHitPoly *, f32 *, u16, u16);
    void SortData(f32 *);
    cAtariData *HitCheck(u32 &, f32 *, f32 *, u32, u32, u32, int *, cObj **);
    cAtariData *HitCheckPointerSave(u32 &, f32 *, f32 *, u32, u32, cAtmPoly **, u32, int *, cObj **);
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
    /* Cuts the stage into squares, each with a list of the polygons that stand in it. */
    void initBlock(u32 numX, u32 numZ)
    {
        blockHeap = cMemory::HEAP_DEFAULT;
        blockSize = 200.0f;
        blockNumX = numX;
        blockNumZ = numZ;
        blockNum = blockNumX * blockNumZ;
        block = new (cMemory::HEAP_DEFAULT, 1, "D:/muhon/prog/AtariCtrl.h", 259) A_BLOCK_DATA[blockNum];
    }

    u16 field_0x00;        /* 0x000 ? */
    u8 field_0x02[0x2];    /* 0x002 */
    f32 field_0x04[3];     /* 0x004 ? */
    MTX field_0x10;        /* 0x010 */
    u8 field_0x50[0x1C0];  /* 0x050 */
    cHitPoly field_0x210;  /* 0x210 */
    u8 field_0x240[0x5D0]; /* 0x240 */
    int field_0x810;       /* 0x810 */
    cObj *field_0x814;     /* 0x814 */
    u8 field_0x818[0x24];  /* 0x818 */
    u8 *field_0x83c;       /* 0x83C ? */
    u16 *fileData;         /* 0x840 */
    int field_0x844;       /* 0x844 */
    int field_0x848;       /* 0x848 ? */
    u8 *field_0x84c;       /* 0x84C */
    int blockHeap;         /* 0x850 */
    u16 blockNumX;         /* 0x854 */
    u16 blockNumZ;         /* 0x856 */
    u16 blockNum;          /* 0x858 */
    u8 field_0x85a[0x2];   /* 0x85A */
    f32 blockSize;         /* 0x85C */
    A_BLOCK_DATA *block;   /* 0x860 */
    int field_0x864;       /* 0x864 */
    u8 field_0x868[0x8];   /* 0x868 */
    /* size 0x870 or more */
};

extern cAtariData cAD; /* 0x3CDC80 */

#endif
