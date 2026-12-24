#ifndef CBLOCKROOT_H
#define CBLOCKROOT_H

#include "types.h"

/* A point of a way through the stage. */
struct UNIT_ROOT_POS
{
    f32 x; /* 0x0 */
    f32 z; /* 0x4 */
};

/* The way that a unit follows. */
struct UNIT_ROOT_DATA
{
    u8 no;              /* 0x0 */
    u16 posNum;         /* 0x2 */
    f32 speed;          /* 0x4: how far a unit that has no models goes in a frame */
    UNIT_ROOT_POS *pos; /* 0x8 */
};

/* The file with the ways of a stage: this, one entry for each way, the points. */
struct UNIT_ROOT_FILE
{
    u16 num;              /* 0x00: how many ways */
    u8 field_0x02[0xE];   /* 0x02: not used by any function */
};

struct UNIT_ROOT_INFO
{
    u8 no;         /* 0x0 */
    u16 posNum;    /* 0x2 */
    u32 posOffset; /* 0x4: from the start of the file */
};

/* The ways of the units through the stage. */
class cBlockRoot
{
public:
    cBlockRoot();
    ~cBlockRoot();
    void Initialize();
    void Release();
    /* Returns 1 if the stage has no file. */
    int FileRead_URoot();
    /* The point no of num, on the ground; returns 0 if there is none. */
    int get_RootPoint_Base(UNIT_ROOT_POS *pos, u16 no, u16 num, f32 *out);
    int get_RootPoint(UNIT_ROOT_DATA *root, u16 no, f32 *out);
    /* The number of the point that is nearest to pos; returns 1 if there is no way. */
    int get_NearRootPoint(UNIT_ROOT_DATA *root, f32 *pos, u16 &no);
    /* The height of the ground at pos; returns 0 if there is no ground. */
    int CheckHit(f32 &y, f32 *pos);
    /* Looks for the way no; returns 1 if there is none. */
    int SetBase_RootData(UNIT_ROOT_DATA *root, u8 no);

    void *data;           /* 0x0: the memory of the file */
    UNIT_ROOT_FILE *file; /* 0x4: the same */
    UNIT_ROOT_INFO *info; /* 0x8 */
    UNIT_ROOT_POS *pos;   /* 0xC: the points of all ways; nothing reads it */
};

extern cBlockRoot cBR; /* 0x4883B0 */

#endif
