#ifndef CBLOCKROOT_H
#define CBLOCKROOT_H

#include "types.h"

/* A point of a route through the stage. */
struct UNIT_ROOT_POS
{
    f32 x; /* 0x0 */
    f32 z; /* 0x4 */
};

/* A route for a unit. */
struct UNIT_ROOT_DATA
{
    u8 no;              /* 0x0 */
    u16 posNum;         /* 0x2 */
    f32 speed;          /* 0x4: distance per frame for a unit without models */
    UNIT_ROOT_POS *pos; /* 0x8 */
};

/* The route file of a stage: this header, one entry for each route, then the points. */
struct UNIT_ROOT_FILE
{
    u16 num;              /* 0x00: number of routes */
    u8 field_0x02[0xE];   /* 0x02: not used */
};

struct UNIT_ROOT_INFO
{
    u8 no;         /* 0x0 */
    u16 posNum;    /* 0x2 */
    u32 posOffset; /* 0x4: offset from the start of the file */
};

/* The routes of the units through the stage. */
class cBlockRoot
{
public:
    cBlockRoot();
    ~cBlockRoot();
    void Initialize();
    void Release();
    /* Returns 1 if the stage has no file. */
    int FileRead_URoot();
    /* Stores point no of the num points in pos in out, placed on the ground; returns 0 if there is none. */
    int get_RootPoint_Base(UNIT_ROOT_POS *pos, u16 no, u16 num, f32 *out);
    int get_RootPoint(UNIT_ROOT_DATA *root, u16 no, f32 *out);
    /* Stores the number of the point nearest to pos; returns 1 if there is no route. */
    int get_NearRootPoint(UNIT_ROOT_DATA *root, f32 *pos, u16 &no);
    /* Stores the height of the ground at pos in y; returns 0 if there is no ground. */
    int CheckHit(f32 &y, f32 *pos);
    /* Finds route no; returns 1 if there is none. */
    int SetBase_RootData(UNIT_ROOT_DATA *root, u8 no);

    void *data;           /* 0x0: the loaded file */
    UNIT_ROOT_FILE *file; /* 0x4: the same address */
    UNIT_ROOT_INFO *info; /* 0x8 */
    UNIT_ROOT_POS *pos;   /* 0xC: the points of all routes; never read */
};

extern cBlockRoot cBR; /* 0x4883B0 */

#endif
