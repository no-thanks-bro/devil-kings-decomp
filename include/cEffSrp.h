#ifndef CEFFSRP_H
#define CEFFSRP_H

#include "types.h"
#include "cEffEmi.h"
#include "vec.h"

struct EFF_SRP_TAG;
struct EFF_TND_TAG;
struct EMI_DATA;
class cEFF_COM;
class cObj;

struct EFF_SRP_TAG
{
    int field_0x00[2]; /* 0x000 ? */
    u8 field_0x08[0x58]; /* 0x008 */
    int field_0x60[2];   /* 0x060 ? */
    u8 field_0x68[0x18]; /* 0x068 */
    int field_0x80[2];   /* 0x080 ? */
    u8 field_0x88[0x8];  /* 0x088 */
    VEC field_0x90;      /* 0x090 */
    /* size 0xA0 or more */
};

struct EFF_TND_TAG
{
    int field_0x00[2]; /* 0x000 ? */
    u8 field_0x08[0x58]; /* 0x008 */
    int field_0x60[2];   /* 0x060 ? */
    u8 field_0x68[0x18]; /* 0x068 */
    int field_0x80[2];   /* 0x080 ? */
    u8 field_0x88[0x8];  /* 0x088 */
    VEC field_0x90;      /* 0x090 */
    /* size 0xA0 or more */
};

class cEFF_SRP : public cEFF_ANM
{
public:
    cEFF_SRP *srpSet(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8, f32 *, MTX *);
    void srpInitTagTnd(EFF_TND_TAG *);
    void srpInitTagSrp(EFF_SRP_TAG *);
    void srpDel(u32, u32, MTX *, cObj *, s8);
    void srpDisp(u8, u32, u32, MTX *, cObj *);
    int move();
    void end();
    void srp_texture_up(cEFF_SRP *, u32);
    void animation();
    void move_pos();
    void init_position();
    void init_position2();
    void init_common();
    int draw(u32 *, u32 *);
    int srp_3d_draw(cEFF_SRP *, u32 *, u32 *);
    int srp_3d_draw_tnd(cEFF_SRP *, u32 *, u32 *);
    int srp_3d_draw_no_tex(cEFF_SRP *, u32 *, u32 *);
    int srp_polyline_draw(cEFF_SRP *, u32 *, u32 *);
    int srp_polyline_draw_tnd(cEFF_SRP *, u32 *, u32 *);
    void srp3d00_init00(cEFF_SRP *);
    void srp3d00_move10(cEFF_SRP *);
    void srp3d00_end20(cEFF_SRP *);
    void srp3d_move_00_trace(cEFF_SRP *);
    void srp3d01_init00(cEFF_SRP *);
    void srp3d01_move10(cEFF_SRP *);
    void srp3d01_end20(cEFF_SRP *);
    void srp3d_move_01_trace(cEFF_SRP *);
    void srp3d02_init00(cEFF_SRP *);
    void srp3d02_move10(cEFF_SRP *);
    void srp3d02_end20(cEFF_SRP *);
    void srp3d_move_02_trace(cEFF_SRP *);
    void srp3d03_init00(cEFF_SRP *);
    void srp3d03_move10(cEFF_SRP *);
    void srp3d03_end20(cEFF_SRP *);
    void srp3d_move_03_trace(cEFF_SRP *);
    void srp3d04_init00(cEFF_SRP *);
    void srp3d04_move10(cEFF_SRP *);
    void srp3d04_end20(cEFF_SRP *);
    void srp3d_move_04_trace(cEFF_SRP *);
    void srp3d05_init00(cEFF_SRP *);
    void srp3d05_move10(cEFF_SRP *);
    void srp3d05_end20(cEFF_SRP *);
    void srp3d_move_05_trace(cEFF_SRP *);
    void srpli00_init00(cEFF_SRP *);
    void srpli00_move10(cEFF_SRP *);
    void srpli00_end20(cEFF_SRP *);
    void srpli_move_00_trace(cEFF_SRP *);
    virtual ~cEFF_SRP() {}

    void *field_0x160;     /* 0x160 */
    u8 field_0x164;        /* 0x164 */
    u8 field_0x165;        /* 0x165 */
    u8 field_0x166;        /* 0x166 */
    u8 field_0x167[0x9];   /* 0x167 */
    VEC field_0x170;       /* 0x170 ? */
    VEC field_0x180;       /* 0x180 ? */
    VEC field_0x190;       /* 0x190 ? */
    VEC field_0x1a0;       /* 0x1A0 ? */
    VEC field_0x1b0;       /* 0x1B0 ? */
    u8 field_0x1c0[384];   /* 0x1C0 ?: 12 of 0x20 bytes, tagVec first in each */
    u8 field_0x340[0x10];  /* 0x340 */
    VEC field_0x350;       /* 0x350 ? */
    VEC field_0x360;       /* 0x360 ? */
    f32 field_0x370;       /* 0x370 */
    f32 field_0x374;       /* 0x374 ? */
    f32 field_0x378;       /* 0x378 ? */
    u8 field_0x37c[0x4];   /* 0x37C */
    VEC field_0x380;       /* 0x380 ? */
    VEC field_0x390;       /* 0x390 ? */
    VEC field_0x3a0;       /* 0x3A0 ? */
    VEC field_0x3b0;       /* 0x3B0 ? */
    u8 field_0x3c0[416];   /* 0x3C0 ?: 13 of 0x20 bytes, tagVec first in each */
    u8 field_0x560[0x10];  /* 0x560 */
    f32 field_0x570;       /* 0x570 */
    u8 field_0x574[0xC];   /* 0x574 */
    f32 field_0x580;       /* 0x580 */
    u8 field_0x584[0xC];   /* 0x584 */
    f32 field_0x590;       /* 0x590 */
    f32 field_0x594;       /* 0x594 ? */
    f32 field_0x598;       /* 0x598 ? */
    f32 field_0x59c;       /* 0x59C */
    f32 field_0x5a0;       /* 0x5A0 */
    u8 field_0x5a4[0x8];   /* 0x5A4 */
    f32 field_0x5ac;       /* 0x5AC */
    f32 field_0x5b0;       /* 0x5B0 */
    u8 field_0x5b4[0xC];   /* 0x5B4 */
    f32 field_0x5c0;       /* 0x5C0 */
    f32 field_0x5c4;       /* 0x5C4 */
    f32 field_0x5c8;       /* 0x5C8 */
    f32 field_0x5cc;       /* 0x5CC */
    f32 field_0x5d0;       /* 0x5D0 */
    f32 field_0x5d4;       /* 0x5D4 */
    f32 field_0x5d8;       /* 0x5D8 */
    f32 field_0x5dc;       /* 0x5DC */
    f32 field_0x5e0;       /* 0x5E0 ? */
    f32 field_0x5e4;       /* 0x5E4 ? */
    f32 field_0x5e8;       /* 0x5E8 ? */
    f32 field_0x5ec;       /* 0x5EC ? */
    f32 field_0x5f0;       /* 0x5F0 ? */
    f32 field_0x5f4;       /* 0x5F4 ? */
    f32 field_0x5f8;       /* 0x5F8 ? */
    u8 field_0x5fc[992];   /* 0x5FC ?: 31 of 0x20 bytes, float first in each */
    u8 field_0x9dc[0x4];   /* 0x9DC */
    f32 field_0x9e0;       /* 0x9E0 */
    f32 field_0x9e4;       /* 0x9E4 */
    u8 field_0x9e8[0x4];   /* 0x9E8 */
    f32 field_0x9ec;       /* 0x9EC */
    void *field_0x9f0;     /* 0x9F0 */
    cEFF_COM *field_0x9f4; /* 0x9F4 ? */
    int field_0x9f8;       /* 0x9F8 */
    int field_0x9fc;       /* 0x9FC */
    int field_0xa00;       /* 0xA00 */
    int field_0xa04;       /* 0xA04 ? */
    u8 field_0xa08;        /* 0xA08 */
    u8 field_0xa09;        /* 0xA09 */
    u8 field_0xa0a;        /* 0xA0A */
    u8 field_0xa0b[0x1];   /* 0xA0B */
    int field_0xa0c;       /* 0xA0C */
    f32 field_0xa10;       /* 0xA10 */
    u8 field_0xa14;        /* 0xA14 */
    u8 field_0xa15;        /* 0xA15 */
    u8 field_0xa16[0x2];   /* 0xA16 */
    int field_0xa18;       /* 0xA18 */
    u8 field_0xa1c[0x4];   /* 0xA1C */
    f32 field_0xa20;       /* 0xA20 */
    /* size 0xA30 or more */
};

#endif
