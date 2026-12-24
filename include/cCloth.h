#ifndef CCLOTH_H
#define CCLOTH_H

#include "types.h"

class cEnemy;

struct CLOTH_INFO
{
    int field_0x00; /* 0x000 */
    void *field_0x04;    /* 0x004 */
    int field_0x08;      /* 0x008 ? */
    int field_0x0c;      /* 0x00C ? */
    int field_0x10;      /* 0x010 ? */
    int field_0x14;      /* 0x014 ? */
    int field_0x18;      /* 0x018 */
    int field_0x1c;      /* 0x01C ? */
    u8 field_0x20[0x8];  /* 0x020 */
    int field_0x28;      /* 0x028 ? */
    u8 field_0x2c[0x8];  /* 0x02C */
    void *field_0x34;    /* 0x034 ? */
    int field_0x38;      /* 0x038 ? */
    f32 field_0x3c;      /* 0x03C */
    f32 field_0x40;      /* 0x040 */
    int field_0x44;      /* 0x044 */
    f32 field_0x48;      /* 0x048 */
    f32 field_0x4c;      /* 0x04C ? */
    f32 field_0x50;      /* 0x050 ? */
    u8 field_0x54[0x8];  /* 0x054 */
    int field_0x5c;      /* 0x05C */
    u8 field_0x60[0x5C]; /* 0x060 */
    int field_0xbc;      /* 0x0BC ? */
    u8 field_0xc0[0x5C]; /* 0x0C0 */
    int field_0x11c;     /* 0x11C ? */
    /* size 0x120 or more */
};

void PenClothSet(cEnemy *, CLOTH_INFO *, f32);
void PenClothReset(cEnemy *, CLOTH_INFO *);
void PenClothMove3(cEnemy *, CLOTH_INFO *, u32);
int penClothAtCkParallel(f32 *, f32 *, cEnemy *, CLOTH_INFO *);

#endif
