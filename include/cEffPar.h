#ifndef CEFFPAR_H
#define CEFFPAR_H

#include "types.h"
#include "cEffEsp.h"
#include "vec.h"

class cEFF_COM;
class cObj;

class cEFF_PAR : public cEFF_ESP
{
public:
    struct tagFIRE_WK
    {
        u8 field_0x00[0xC]; /* 0x000 */
        f32 field_0x0c;      /* 0x00C ? */
        u8 field_0x10[0xC];  /* 0x010 */
        f32 field_0x1c;      /* 0x01C ? */
        u8 field_0x20[0x18]; /* 0x020 */
        f32 field_0x38;      /* 0x038 ? */
        f32 field_0x3c;      /* 0x03C ? */
        u8 field_0x40;       /* 0x040 ? */
        u8 field_0x41;       /* 0x041 ? */
        u8 field_0x42[0x2];  /* 0x042 */
        s16 field_0x44;      /* 0x044 ? */
        u8 field_0x46;       /* 0x046 ? */
        u8 field_0x47[0x1];  /* 0x047 */
        /* size 0x48 or more */
    };

    cEFF_PAR *parSet(u32, u16, u16, u8);
    void parDel(u32, u32, cObj *, s8);
    void parDisp(u8, u32, u32);
    int move();
    int par_animation(tagFIRE_WK *);
    void fire_move(cEFF_PAR *);
    void fire_init();
    void fire_main_move();
    int draw(u32 *, u32 *);
    int fire_draw(u32 *, u32 *);
    int fire_draw_sprite(u32 *, u32 *);
    void ame_move(cEFF_PAR *);
    void ame_move2(cEFF_PAR *);
    void ame_move3(cEFF_PAR *);
    void ame_init();
    void ame_init2();
    void ame_init3();
    void ame_main_move();
    int ame_draw(u32 *, u32 *);
    virtual ~cEFF_PAR() {}

    u8 field_0x1f0[0x4];   /* 0x1F0 */
    u8 field_0x1f4;        /* 0x1F4 */
    u8 field_0x1f5[0x3];   /* 0x1F5 */
    void *field_0x1f8;     /* 0x1F8 */
    cEFF_COM *field_0x1fc; /* 0x1FC ? */
    int field_0x200;       /* 0x200 ? */
    int field_0x204;       /* 0x204 ? */
    u8 field_0x208[0x8];   /* 0x208 */
    VEC field_0x210;       /* 0x210 ? */
    f32 field_0x220;       /* 0x220 */
    f32 field_0x224;       /* 0x224 */
    f32 field_0x228;       /* 0x228 */
    s16 field_0x22c;       /* 0x22C */
    s16 field_0x22e;       /* 0x22E */
    s16 field_0x230;       /* 0x230 ? */
    u8 field_0x232;        /* 0x232 */
    u8 field_0x233[0x1];   /* 0x233 */
    f32 field_0x234;       /* 0x234 ? */
    f32 field_0x238;       /* 0x238 ? */
    f32 field_0x23c;       /* 0x23C */
    f32 field_0x240;       /* 0x240 */
    f32 field_0x244;       /* 0x244 */
    u8 field_0x248[0x8];   /* 0x248 */
    u8 field_0x250;        /* 0x250 */
    u8 field_0x251;        /* 0x251 ? */
    u8 field_0x252[0x7E];  /* 0x252 */
    f32 field_0x2d0;       /* 0x2D0 ? */
    f32 field_0x2d4;       /* 0x2D4 ? */
    f32 field_0x2d8;       /* 0x2D8 ? */
    f32 field_0x2dc;       /* 0x2DC */
    f32 field_0x2e0;       /* 0x2E0 */
    f32 field_0x2e4;       /* 0x2E4 */
    u8 field_0x2e8[0x8];   /* 0x2E8 */
    u8 field_0x2f0;        /* 0x2F0 ? */
    u8 field_0x2f1;        /* 0x2F1 ? */
    u8 field_0x2f2[0x12];  /* 0x2F2 */
    f32 field_0x304;       /* 0x304 ? */
    u8 field_0x308[0x8];   /* 0x308 */
    f32 field_0x310;       /* 0x310 */
    f32 field_0x314;       /* 0x314 */
    f32 field_0x318;       /* 0x318 */
    s16 field_0x31c;       /* 0x31C */
    s16 field_0x31e;       /* 0x31E */
    s16 field_0x320;       /* 0x320 */
    u8 field_0x322[11280]; /* 0x322 ?: 47 of 0xf0 bytes, u8 first in each */
    u8 field_0x2f32[0x1E]; /* 0x2F32 */
    VEC field_0x2f50;      /* 0x2F50 ? */
    int field_0x2f60;      /* 0x2F60 ? */
    int field_0x2f64;      /* 0x2F64 ? */
    int field_0x2f68;      /* 0x2F68 ? */
    int field_0x2f6c;      /* 0x2F6C */
    f32 field_0x2f70;      /* 0x2F70 */
    int field_0x2f74;      /* 0x2F74 */
    int field_0x2f78;      /* 0x2F78 */
    int field_0x2f7c;      /* 0x2F7C */
    int field_0x2f80;      /* 0x2F80 ? */
    u16 field_0x2f84;      /* 0x2F84 */
    u16 field_0x2f86;      /* 0x2F86 */
    f32 field_0x2f88;      /* 0x2F88 */
    u8 field_0x2f8c[0x4];  /* 0x2F8C */
    VEC field_0x2f90;      /* 0x2F90 ? */
    VEC field_0x2fa0[14];  /* 0x2FA0 ? */
    int field_0x3080;      /* 0x3080 */
    int field_0x3084[14];  /* 0x3084 ? */
    int field_0x30bc;      /* 0x30BC */
    /* size 0x30C0 */
};

void Par_fall_set();
void Par_fall_end();

#endif
