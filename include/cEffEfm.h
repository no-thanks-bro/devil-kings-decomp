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

    VEC oldPos;           /* 0x340: pos in the last frame */
    cEfm *prev;           /* 0x350 */
    cEfm *next;           /* 0x354 */
    u16 effNo;            /* 0x358: the effect it is used by, cEFF_SYSTEM::emiTbl */
    u8 field_0x35a[0x6];  /* 0x35A: not used by any function */
    /* size 0x360 */
};

/* An effect that is a model. */
class cEFF_EFM : public cEFF_COM
{
public:
    /* moveType */
    enum
    {
        MOVE_COMMON = 0,
        MOVE_SHOT = 1,    /* a shot that explodes where it hits the ground */
        MOVE_ROLL = 2     /* the same, turning and hidden behind its own effects; strikes on its way too */
    };
    /* coreFlg */
    enum
    {
        EFM_ATK_17 = 0x100 /* its blow is CPL_ATK_TYPE_17 of the player, else the super combo */
    };
    enum
    {
        SHOT_TIME_MAX = 180 /* then it explodes in the air */
    };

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
    int flag;              /* 0x168: EFF_FADED_IN */
    f32 sizeSpd;           /* 0x16C: width and height grow by it in each frame */
    f32 widthSpd;          /* 0x170: the width alone */
    f32 heightSpd;         /* 0x174: the height alone */
    f32 rotSpd;            /* 0x178: it turns by so much in each frame, around turnAxis */
    f32 width;             /* 0x17C */
    f32 height;            /* 0x180 */
    u8 growWait;           /* 0x184: frames until it begins to grow */
    u8 followTime;         /* 0x185: so many frames it goes with parentMat, FOLLOW_ALWAYS */
    u16 mdlNo;             /* 0x186: cEFF_SYSTEM::efmMdlTbl */
    f32 scale;             /* 0x188 */
    cEfm *model;           /* 0x18C */
    int parentPartsNo;     /* 0x190: the joint of obj that parentMat belongs to, -1 = none */
    u8 field_0x194[0xC];   /* 0x194: not used by any function */
    /* size 0x1A0 */
};

/* A light that shines on the models around it. */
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
    int flag;                /* 0x168: EFF_ON_SCREEN, EFF_FADED_IN */
    f32 sizeSpd;             /* 0x16C: power, width and height grow by it in each frame */
    f32 widthSpd;            /* 0x170 */
    f32 heightSpd;           /* 0x174 */
    u8 field_0x178[0x4];     /* 0x178: not used by any function */
    f32 width;               /* 0x17C */
    f32 height;              /* 0x180 */
    f32 range;               /* 0x184: how far it reaches */
    u8 growWait;             /* 0x188: frames until it begins to grow */
    u8 followTime;           /* 0x189: so many frames it goes with parentMat, FOLLOW_ALWAYS */
    f32 power;               /* 0x18C */
    /* size 0x190 */
};

/* Lines from the edge of the picture to its middle, with a blur: cFILTER draws them. */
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
    int flag;               /* 0x168: EFF_FADED_IN */
    u8 field_0x16c[0x1C];   /* 0x16C: not used by any function */
    int blurSize;           /* 0x188: from here on what cFILTER::ReqBlurEffLines() takes */
    int blurAlpha;          /* 0x18C */
    int lineNum;            /* 0x190 */
    int radiusX;            /* 0x194 */
    int radiusY;            /* 0x198 */
    int ofsX;               /* 0x19C */
    int ofsY;               /* 0x1A0 */
    int lineWidth;          /* 0x1A4 */
    int lineWidthRand;      /* 0x1A8 */
    int startAngle;         /* 0x1AC */
    int angleRange;         /* 0x1B0 */
    VEC spdMul;             /* 0x1C0: spd is multiplied by it in each frame; spd[0] is the alpha of the blur */
    /* size 0x1D0 */
};

#endif
