#ifndef CFILTER_H
#define CFILTER_H

#include "types.h"
#include "vector.h"

class cIdObject;

/* Effects over the whole picture. */
class cFILTER
{
public:
    void init_game(u32);
    void InitContener();
    void init_loop();
    void main();
    void pack(u64, u64);
    void pack_f(u64, f32, f32);
    void gif_tag_start(u8, u64);
    void gif_tag_end();
    void end_set(u8);
    void zmap(u32);
    void fog(u32);
    void view_to_stencil(u32, u32);
    void SetBlurDirType(int);
    void SetBlurParamCommon(int, int, int);
    void ReqBlurEffLines(int, int, int, int, int, int, int, int, int, int, int, int, f32 *);
    void ReqBlurEffSpread(int, int, int);
    void ReqBlurEffRevSpread(int, int, int);
    void ReqBlurEffRight(int, int, int);
    void ReqBlurEffLeft(int, int, int);
    void ReqBlurEffRoling(int, int, int);
    void SetBlurEffLinesParam(int, int, int, int, int, int, int, int, int, int, int, int, f32 *);
    void BlurEffEnd();
    void MoveBlurCommon();
    void MoveLinesBlur();
    void MoveSpread();
    void MoveRevSpread();
    void MoveRight();
    void MoveLeft();
    void MoveRoling();
    void Move();
    void blur(u32, u64, u8);
    void brightness_level_make(u32);
    void brightness_level_view(u32);
    void glare_clut_white();
    void glare_clut_black();
    void glare(u32, u64, u8);
    void conv_G2A(u32, u32);
    void make_clut(u32, u32 *);
    virtual ~cFILTER() {}

    u8 field_0x00;                  /* 0x000 */
    u8 field_0x01;                  /* 0x001 */
    u8 field_0x02;                  /* 0x002 ? */
    u8 field_0x03[0x1];             /* 0x003 */
    u8 field_0x04;                  /* 0x004 ? */
    u8 field_0x05;                  /* 0x005 ? */
    u8 field_0x06;                  /* 0x006 ? */
    u8 field_0x07;                  /* 0x007 */
    u8 field_0x08;                  /* 0x008 */
    u8 field_0x09;                  /* 0x009 */
    u8 field_0x0a;                  /* 0x00A ? */
    u8 field_0x0b[0x15];            /* 0x00B */
    u8 field_0x20;                  /* 0x020 ? */
    u8 field_0x21;                  /* 0x021 ? */
    u8 field_0x22;                  /* 0x022 ? */
    u8 field_0x23;                  /* 0x023 ? */
    u8 field_0x24;                  /* 0x024 ? */
    u8 field_0x25[0x3];             /* 0x025 */
    int field_0x28;                 /* 0x028 */
    int field_0x2c;                 /* 0x02C */
    int field_0x30;                 /* 0x030 ? */
    int field_0x34;                 /* 0x034 */
    int field_0x38;                 /* 0x038 */
    int field_0x3c;                 /* 0x03C */
    int field_0x40;                 /* 0x040 */
    int field_0x44;                 /* 0x044 */
    int field_0x48;                 /* 0x048 */
    int field_0x4c;                 /* 0x04C */
    int field_0x50;                 /* 0x050 */
    int field_0x54;                 /* 0x054 */
    int field_0x58;                 /* 0x058 */
    int field_0x5c;                 /* 0x05C */
    int field_0x60;                 /* 0x060 */
    int field_0x64;                 /* 0x064 */
    f32 field_0x68;                 /* 0x068 ? */
    f32 field_0x6c;                 /* 0x06C ? */
    f32 field_0x70;                 /* 0x070 ? */
    f32 field_0x74;                 /* 0x074 ? */
    int field_0x78;                 /* 0x078 */
    int field_0x7c;                 /* 0x07C */
    f32 field_0x80;                 /* 0x080 */
    f32 field_0x84;                 /* 0x084 ? */
    f32 field_0x88;                 /* 0x088 ? */
    f32 field_0x8c;                 /* 0x08C ? */
    f32 field_0x90;                 /* 0x090 ? */
    int field_0x94;                 /* 0x094 */
    int field_0x98;                 /* 0x098 */
    int field_0x9c;                 /* 0x09C */
    vector<cIdObject *> field_0xa0; /* 0x0A0 */
    int field_0xb0;                 /* 0x0B0 */
    u8 field_0xb4[0x1004C];         /* 0x0B4 */
    int field_0x10100;              /* 0x10100 */
    void *field_0x10104;            /* 0x10104 */
    void *field_0x10108;            /* 0x10108 */
    int field_0x1010c;              /* 0x1010C ? */
    u16 field_0x10110;              /* 0x10110 */
    u8 field_0x10112[0x6];          /* 0x10112 */
    int field_0x10118;              /* 0x10118 ? */
    u8 field_0x1011c[0x4];          /* 0x1011C */
    /* 0x10120: virtual table */
    /* size 0x10124 or more */
};

extern cFILTER filter_sys;

extern u8 clut_fog[0x400]; /* 0x55C600 ? */

#endif
