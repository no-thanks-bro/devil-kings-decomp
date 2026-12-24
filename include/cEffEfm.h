#ifndef CEFFEFM_H
#define CEFFEFM_H

#include "types.h"
#include "cEffCom.h"
#include "cObj.h"
#include "main.h"
#include "vec.h"

struct EMI_DATA;

class cEfm : public cObj
{
public:
    virtual void CalcWorldLight();
    cEfm() { effNo = 0xFFFF; }
    virtual ~cEfm() {}
    virtual void Initialize() {}
    virtual void Main() {}
    virtual void Release() {}
    void setEffNo(u16 a) { effNo = a; }
    u16 getEffNo() { return effNo; }

    u8 field_0x340[0x10]; /* 0x340 */
    cEfm *prev;           /* 0x350 */
    cEfm *next;           /* 0x354 */
    u16 effNo;            /* 0x358 */
    u8 field_0x35a[0x6];  /* 0x35A */
    /* size 0x360 */
};

class cEFF_EFM : public cEFF_COM
{
public:
    cEFF_EFM *efmSet(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void efmDel(u32, u32, MTX *, cObj *, s8);
    void efmDisp(u8, u32, u32, MTX *, cObj *);
    int move();
    int stop_move();
    void end();
    void common_move();
    void common_move2();
    void common_move3();
    void calc_pos();
    void animation();
    void com_init();
    void init_spd();
    void init_common();
    int draw(u32 *, u32 *);
    virtual ~cEFF_EFM() {}

    cEFF_EFM *prev; /* 0x160 */
    cEFF_EFM *next; /* 0x164 */
    int field_0x168;       /* 0x168 */
    f32 field_0x16c;       /* 0x16C */
    f32 field_0x170;       /* 0x170 */
    f32 field_0x174;       /* 0x174 */
    f32 field_0x178;       /* 0x178 */
    f32 field_0x17c;       /* 0x17C */
    f32 field_0x180;       /* 0x180 */
    u8 field_0x184;        /* 0x184 */
    u8 field_0x185;        /* 0x185 */
    u16 field_0x186;       /* 0x186 */
    f32 field_0x188;       /* 0x188 ? */
    cObj *field_0x18c;     /* 0x18C */
    int field_0x190;       /* 0x190 ? */
    u8 field_0x194[0xC];   /* 0x194 */
    /* size 0x1A0 */
};

class cEFF_LIGHT : public cEFF_COM
{
public:
    cEFF_LIGHT *lightSet(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void lightDel(u32, u32, MTX *, cObj *, s8);
    void lightDisp(u8, u32, u32, MTX *, cObj *);
    int move();
    void end();
    void common_move();
    void calc_pos();
    void animation();
    void com_init();
    void init_spd();
    void init_common();
    int draw(u32 *, u32 *);
    virtual ~cEFF_LIGHT() {}

    cEFF_LIGHT *prev; /* 0x160 */
    cEFF_LIGHT *next; /* 0x164 */
    int field_0x168;         /* 0x168 */
    f32 field_0x16c;         /* 0x16C */
    f32 field_0x170;         /* 0x170 */
    f32 field_0x174;         /* 0x174 */
    u8 field_0x178[0x4];     /* 0x178 */
    f32 field_0x17c;         /* 0x17C */
    f32 field_0x180;         /* 0x180 */
    f32 field_0x184;         /* 0x184 */
    u8 field_0x188;          /* 0x188 */
    u8 field_0x189;          /* 0x189 */
    u8 field_0x18a[0x2];     /* 0x18A */
    f32 field_0x18c;         /* 0x18C */
    /* size 0x190 */
};

class cEFF_BLUR : public cEFF_COM
{
public:
    cEFF_BLUR *blurSet(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void blurDel(u32, u32, MTX *, cObj *, s8);
    void blurDisp(u8, u32, u32, MTX *, cObj *);
    int move();
    void end();
    void common_move();
    void calc_pos();
    void animation();
    void com_init();
    void init_spd();
    void init_common();
    int draw(u32 *, u32 *);
    virtual ~cEFF_BLUR() {}

    cEFF_BLUR *prev; /* 0x160 */
    cEFF_BLUR *next; /* 0x164 */
    int field_0x168;        /* 0x168 ? */
    u8 field_0x16c[0x1C];   /* 0x16C */
    int field_0x188;        /* 0x188 */
    int field_0x18c;        /* 0x18C ? */
    int field_0x190;        /* 0x190 */
    int field_0x194;        /* 0x194 */
    int field_0x198;        /* 0x198 */
    int field_0x19c;        /* 0x19C ? */
    int field_0x1a0;        /* 0x1A0 ? */
    int field_0x1a4;        /* 0x1A4 */
    int field_0x1a8;        /* 0x1A8 */
    int field_0x1ac;        /* 0x1AC */
    int field_0x1b0;        /* 0x1B0 */
    u8 field_0x1b4[0xC];    /* 0x1B4 */
    f32 field_0x1c0;        /* 0x1C0 */
    u8 field_0x1c4[0x8];    /* 0x1C4 */
    f32 field_0x1cc;        /* 0x1CC ? */
    /* size 0x1D0 */
};

#endif
