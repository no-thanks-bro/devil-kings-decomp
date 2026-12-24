#ifndef CEFFCOM_H
#define CEFFCOM_H

#include "types.h"
#include "vec.h"

struct EMI_DATA;
class cObj;
class cParts;

class cEFF_COM
{
public:
    void dieCk();
    void eff_def_init();
    void eff_param_set(EMI_DATA *);
    void eff_rotMatrix(MTX &, MTX &, VEC &);
    cEFF_COM *getMyMat();
    int getMyMatUniq();
    cEFF_COM *getMyMatOld();
    int getMyMatOldPos();
    inline cEFF_COM(); /* inline, not written yet */
    virtual ~cEFF_COM() {}
    virtual void eff_common_member_set(u32, u8, cObj *, u16, u16, f32 *, MTX *, f32 *, u8);
    int ckEffBeFlg(u32 a) { return field_0x138 & a; }
    void onEffBeFlg(u32 a) { field_0x138 |= a; }
    inline void offEffBeFlg(u32); /* inline, not written yet */
    void setRno01(u8 a, u8 b)
    {
        rno0 = a;
        rno1 = b;
        rno2 = 0;
        rno3 = 0;
    }
    void setRno0123(u8 a, u8 b, u8 c, u8 d)
    {
        rno0 = a;
        rno1 = b;
        rno2 = c;
        rno3 = d;
    }
    void setRno12(u8 a, u8)
    {
        rno1 = a;
        rno2 = 0;
    }
    u16 getCoreFlg() { return coreFlg; }

    int field_0x00[2];     /* 0x000 */
    int field_0x08;        /* 0x008 */
    f32 field_0x0c;        /* 0x00C ? */
    int field_0x10;        /* 0x010 ? */
    u8 field_0x14[0x8];    /* 0x014 */
    f32 field_0x1c;        /* 0x01C ? */
    f32 field_0x20;        /* 0x020 */
    f32 field_0x24;        /* 0x024 */
    f32 field_0x28;        /* 0x028 */
    f32 field_0x2c;        /* 0x02C */
    f32 field_0x30;        /* 0x030 */
    f32 field_0x34;        /* 0x034 */
    f32 field_0x38;        /* 0x038 */
    f32 field_0x3c;        /* 0x03C */
    f32 field_0x40;        /* 0x040 */
    f32 field_0x44;        /* 0x044 ? */
    f32 field_0x48;        /* 0x048 */
    f32 field_0x4c;        /* 0x04C */
    f32 field_0x50;        /* 0x050 */
    f32 field_0x54;        /* 0x054 */
    f32 field_0x58;        /* 0x058 */
    f32 field_0x5c;        /* 0x05C ? */
    f32 field_0x60;        /* 0x060 */
    f32 field_0x64;        /* 0x064 */
    f32 field_0x68;        /* 0x068 */
    f32 field_0x6c;        /* 0x06C */
    f32 field_0x70;        /* 0x070 */
    f32 field_0x74;        /* 0x074 */
    f32 field_0x78;        /* 0x078 */
    f32 field_0x7c;        /* 0x07C */
    VEC field_0x80;        /* 0x080 ? */
    u8 field_0x90[0x80];   /* 0x090 */
    VEC field_0x110;       /* 0x110 */
    f32 field_0x120;       /* 0x120 */
    f32 field_0x124;       /* 0x124 */
    f32 field_0x128;       /* 0x128 */
    f32 field_0x12c;       /* 0x12C */
    f32 field_0x130;       /* 0x130 */
    u16 field_0x134;       /* 0x134 ? */
    u16 field_0x136;       /* 0x136 */
    int field_0x138;       /* 0x138 */
    u16 coreFlg;           /* 0x13C */
    u8 rno0;              /* 0x13E */
    u8 rno1;              /* 0x13F ? */
    u8 rno2;              /* 0x140 ? */
    u8 rno3;              /* 0x141 ? */
    u8 field_0x142[0x1];   /* 0x142 */
    u8 field_0x143;        /* 0x143 */
    u8 field_0x144;        /* 0x144 */
    u8 field_0x145;        /* 0x145 */
    s16 field_0x146;       /* 0x146 ? */
    EMI_DATA *field_0x148; /* 0x148 */
    u8 field_0x14c;        /* 0x14C */
    s8 field_0x14d;        /* 0x14D ? */
    u8 field_0x14e;        /* 0x14E */
    u8 field_0x14f;        /* 0x14F */
    cObj *field_0x150;     /* 0x150 */
    cParts *field_0x154;   /* 0x154 */
    u8 field_0x158;        /* 0x158 */
    u8 field_0x159;        /* 0x159 ? */
    u16 field_0x15a;       /* 0x15A ? */
    /* 0x15C: virtual table */
    /* size 0x160 */
};

#endif
