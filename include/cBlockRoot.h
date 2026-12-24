#ifndef CBLOCKROOT_H
#define CBLOCKROOT_H

#include "types.h"

struct _PLAYER_PARAM;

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

class cBlockRoot
{
public:
    cBlockRoot();
    ~cBlockRoot();
    void Initialize();
    void Release();
    int FileRead_URoot();
    int get_RootPoint_Base(UNIT_ROOT_POS *, u16, u16, f32 *);
    int get_RootPoint(UNIT_ROOT_DATA *, u16, f32 *);
    int get_NearRootPoint(UNIT_ROOT_DATA *, f32 *, u16 &);
    int CheckHit(f32 &, f32 *);
    int SetBase_RootData(UNIT_ROOT_DATA *, u8);

    _PLAYER_PARAM *field_0x00; /* 0x000 ? */
    void *field_0x04;          /* 0x004 ? */
    void *field_0x08;          /* 0x008 ? */
    _PLAYER_PARAM *field_0x0c; /* 0x00C ? */
    /* size 0x10 or more */
};

extern cBlockRoot cBR; /* 0x4883B0 */

#endif
