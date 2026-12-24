#ifndef CWORLDLIGHT_H
#define CWORLDLIGHT_H

#include "types.h"
#include "vec.h"

class cWorldLight
{
public:
    cWorldLight();
    ~cWorldLight();
    void Reset();
    void CalcFog();
    void initGameBgColor();
    void Move();
    int SetPointLight(int no, f32 *pos, f32 range, f32 *color, f32 power);
    void KillPointLight(int no);
    void LightMatSet(MTX dir, MTX color, MTX world, f32 *pos, f32 *ambient);
    /* GUESS: the light and colour matrices of a model at pos. */
    void LightMatSetPL(MTX light, MTX color, MTX world, f32 *pos, f32 *ambient, int no);
    void LightMatSetItem(MTX, MTX, MTX, f32 *, f32 *, int);
    void LightMatSetScrOld(MTX, MTX, MTX, f32 *, f32 *);
    void PrepareWorldLightScr();
    /* The same for the scenery. */
    void LightMatSetScr(f32 (*dir)[4], f32 (*color)[4], f32 (*world)[4], f32 *pos);
    int LightLitSet(u32);
    int LightLitSetDB();
    int LightLitSetPL(u32, int);
    void ResetToInitAmb();
    void ResetToInitAmbScr();
    void ResetToInitAmbChr();
    void ResetToInitFogOfs();
    void ResetToInitFogOfs(int time);
    void GetInitAmbScr(f32 *color);
    void GetInitAmbChr(f32 *color);
    void GetAmbScrNow(f32 *color);
    void GetAmbChrNow(f32 *color, int no);
    void SetAmbScr(f32 *);
    void SetAmbChr(f32 *, int);
    void SetAmbScr(f32 *color, int time);
    void SetAmbChr(f32 *color, int no, int time);
    void SetFogCol(u8 r, u8 g, u8 b, int time);
    /* The fog comes nearer by ofs, step by step in time frames. */
    void SetFogOfs(f32 ofs, int time);
    void ResetToInitFog();
    void GetInitFog(u8 *r, u8 *g, u8 *b);
    void GetFogNow(u8 *r, u8 *g, u8 *b);
    void LightCutSet(int);

    int field_0x00;      /* 0x000 */
    void *field_0x04;    /* 0x004 */
    void *field_0x08;    /* 0x008 */
    u8 field_0x0c[0x70]; /* 0x00C */
    int field_0x7c[5];   /* 0x07C ? */
    int field_0x90;      /* 0x090 */
    int field_0x94;      /* 0x094 */
    int field_0x98;      /* 0x098 ? */
    int field_0x9c;      /* 0x09C ? */
    void *field_0xa0;    /* 0x0A0 */
    int field_0xa4[9];   /* 0x0A4 */
    void *field_0xc8;    /* 0x0C8 ? */
    u8 field_0xcc[0x2C]; /* 0x0CC */
    int field_0xf8;      /* 0x0F8 ? */
    int field_0xfc;      /* 0x0FC */
    int field_0x100;     /* 0x100 */
    int field_0x104;     /* 0x104 */
    u8 field_0x108;      /* 0x108 */
    u8 field_0x109;      /* 0x109 */
    u8 field_0x10a;      /* 0x10A */
    u8 field_0x10b;      /* 0x10B ? */
    u8 field_0x10c;      /* 0x10C */
    u8 field_0x10d;      /* 0x10D */
    u8 field_0x10e;      /* 0x10E */
    u8 field_0x10f;      /* 0x10F ? */
    u8 fogColor[3];      /* 0x110: red, green, blue */
    u8 field_0x113;      /* 0x113 ? */
    u8 field_0x114[0xC]; /* 0x114 */
    f32 field_0x120;     /* 0x120 */
    f32 field_0x124;     /* 0x124 ? */
    f32 field_0x128;     /* 0x128 ? */
    f32 field_0x12c;     /* 0x12C ? */
    f32 field_0x130;     /* 0x130 */
    f32 field_0x134;     /* 0x134 ? */
    f32 field_0x138;     /* 0x138 ? */
    u8 field_0x13c[352]; /* 0x13C ?: 22 of 0x10 bytes, float first in each */
    u8 field_0x29c[0x4]; /* 0x29C */
    f32 field_0x2a0;     /* 0x2A0 */
    f32 field_0x2a4;     /* 0x2A4 ? */
    f32 field_0x2a8;     /* 0x2A8 ? */
    f32 field_0x2ac;     /* 0x2AC ? */
    f32 field_0x2b0;     /* 0x2B0 */
    f32 field_0x2b4;     /* 0x2B4 ? */
    f32 field_0x2b8;     /* 0x2B8 ? */
    u8 field_0x2bc[352]; /* 0x2BC ?: 22 of 0x10 bytes, float first in each */
    u8 field_0x41c[0x4]; /* 0x41C */
    f32 field_0x420;     /* 0x420 */
    f32 field_0x424;     /* 0x424 ? */
    f32 field_0x428;     /* 0x428 ? */
    f32 field_0x42c;     /* 0x42C ? */
    f32 field_0x430;     /* 0x430 */
    f32 field_0x434;     /* 0x434 ? */
    f32 field_0x438;     /* 0x438 ? */
    f32 field_0x43c;     /* 0x43C ? */
    VEC field_0x440[22]; /* 0x440 ? */
    int field_0x5a0;     /* 0x5A0 */
    int field_0x5a4;     /* 0x5A4 */
    int field_0x5a8[22]; /* 0x5A8 ? */
    int field_0x600;     /* 0x600 */
    f32 field_0x604[23]; /* 0x604 ? */
    int field_0x660;     /* 0x660 */
    f32 field_0x664[23]; /* 0x664 ? */
    int field_0x6c0;     /* 0x6C0 */
    f32 field_0x6c4;     /* 0x6C4 */
    f32 field_0x6c8;     /* 0x6C8 */
    f32 field_0x6cc;     /* 0x6CC */
    int field_0x6d0;     /* 0x6D0 */
    int field_0x6d4;     /* 0x6D4 */
    int field_0x6d8;     /* 0x6D8 ? */
    f32 fogA;            /* 0x6DC: GUESS: the vector unit makes the fog of a vertex from the two */
    f32 fogB;            /* 0x6E0: GUESS */
    u8 field_0x6e4[0xC]; /* 0x6E4 */
    VEC field_0x6f0;     /* 0x6F0 ? */
    VEC field_0x700;     /* 0x700 ? */
    VEC field_0x710;     /* 0x710 ? */
    VEC field_0x720;     /* 0x720 ? */
    /* size 0x730 or more */
};

extern cWorldLight WorldLight;

extern u8 pos_tbl[0x400]; /* 0x2AE1F0 ? */

#endif
