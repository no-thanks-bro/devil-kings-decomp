#ifndef CBLOCKROOT_H
#define CBLOCKROOT_H

#include "types.h"

struct UNIT_ROOT_DATA;
struct UNIT_ROOT_POS;
struct _PLAYER_PARAM;

struct UNIT_ROOT_DATA
{
    u8 field_0x00; /* 0x000 ? */
    u8 field_0x01[0x1];        /* 0x001 */
    u16 field_0x02;            /* 0x002 */
    f32 field_0x04;            /* 0x004 ? */
    UNIT_ROOT_POS *field_0x08; /* 0x008 */
    /* size 0xC or more */
};

struct UNIT_ROOT_POS
{
    f32 field_0x00; /* 0x000 */
    f32 field_0x04; /* 0x004 */
    /* size 0x8 or more */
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
