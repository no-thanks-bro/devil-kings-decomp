#ifndef CSETEFF_H
#define CSETEFF_H

#include "types.h"

struct SEF_BLOCK_DATA;
struct SEF_EFF_DATA;

struct SEF_BLOCK_DATA
{
    u16 field_0x00; /* 0x000 ? */
    u8 field_0x02[0x2]; /* 0x002 */
    void *field_0x04;   /* 0x004 ? */
    /* size 0x8 or more */
};

struct SEF_EFF_DATA
{
    int field_0x00; /* 0x000 ? */
    int field_0x04;     /* 0x004 ? */
    u16 field_0x08;     /* 0x008 ? */
    u8 field_0x0a[0x2]; /* 0x00A */
    u32 field_0x0c;     /* 0x00C */
    f32 field_0x10;     /* 0x010 */
    u8 field_0x14[0xC]; /* 0x014 */
    f32 field_0x20;     /* 0x020 */
    /* size 0x24 or more */
};

class cSetEff
{
public:
    cSetEff();
    ~cSetEff();
    void Initialize();
    void Release();
    int clrSetEff();
    int Get_SetEffData(u16);
    int getBlockNo_pos(f32, f32);
    void FileRead();
    int ckEffDraw(int);
    void setEffMove();
    void check_TimerEffect(SEF_BLOCK_DATA *);
    void del_TimerEffect(SEF_EFF_DATA *);
    void set_TimerEffect(SEF_EFF_DATA *);
    void reset_SetEffect();
    void reset_setBlockNo();

    u8 field_0x00[0xB0];       /* 0x000 */
    u16 field_0xb0;            /* 0x0B0 ? */
    u8 field_0xb2[0x2];        /* 0x0B2 */
    int field_0xb4;            /* 0x0B4 ? */
    int field_0xb8[7];         /* 0x0B8 ? */
    int field_0xd4;            /* 0x0D4 ? */
    int field_0xd8;            /* 0x0D8 ? */
    int field_0xdc[8];         /* 0x0DC ? */
    int field_0xfc;            /* 0x0FC */
    int field_0x100;           /* 0x100 */
    SEF_EFF_DATA *field_0x104; /* 0x104 ? */
    int field_0x108[18];       /* 0x108 */
    int field_0x150;           /* 0x150 ? */
    int field_0x154;           /* 0x154 ? */
    int field_0x158;           /* 0x158 */
    int field_0x15c;           /* 0x15C ? */
    int field_0x160;           /* 0x160 */
    int field_0x164;           /* 0x164 */
    int field_0x168;           /* 0x168 */
    int field_0x16c;           /* 0x16C ? */
    int field_0x170;           /* 0x170 ? */
    /* size 0x174 or more */
};

extern cSetEff cSEF; /* 0x617F40 */

#endif
