#ifndef COCKPITPARTS_INFO_H
#define COCKPITPARTS_INFO_H

#include "types.h"
#include "libc.h"
#include "cCockpitParts.h"
#include "cIdObject.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

class cEnemyHuman;
class cIdPoly4FT;
class cIdPoly4GT;

/* A bar whose colour runs in waves between two colours. Its pictures: an end on each side, one or two in the middle. */
struct Work_GradationBar
{
    f32 widthL;      /* 0x00: of the picture at the left end */
    f32 widthR;      /* 0x04 */
    f32 wave;        /* 0x08: a half wave is as long as the full bar divided by this */
    f32 speed;       /* 0x0C: of the wave, for each frame */
    VEC colorA;      /* 0x10 */
    VEC colorB;      /* 0x20 */
    f32 scale;       /* 0x30: pixels for one point */
    f32 phase;       /* 0x34: where the wave begins */
    TEX texL;        /* 0x40 */
    TEX texC;        /* 0x60 */
    TEX texR;        /* 0x80 */
    /* size 0xA0 */
};

/* A frame around a bar that grows and fades. */
struct Work_BarFlash
{
    VEC colorStart;  /* 0x00 */
    VEC colorEnd;    /* 0x10 */
    f32 addWStart;   /* 0x20: wider than the bar */
    f32 heightStart; /* 0x24 */
    f32 addWEnd;     /* 0x28 */
    f32 heightEnd;   /* 0x2C */
    f32 time;        /* 0x30 */
    /* size 0x40 */
};

class cCockpit_PlayerInfo : public cCockpitParts
{
public:
    cCockpit_PlayerInfo();
    virtual ~cCockpit_PlayerInfo();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void init();
    void release();
    void update_LifeBar();
    void move_LifeBar_idle();
    void update_SkillBar();
    void update_SkillStockBar();
    void move_SkillBar_idle();
    void move_SkillStork(bool);
    void set_LifeFrame();
    void set_LifeFrameBG();
    void move_LifeBar_Flash();
    void move_LifeBar_Impact();
    void move_SkillBar_Impact();
    void set_SkillFrame();
    void set_SkillFrameBG();
    void move_SkillSlider_idle();
    void move_SkillBar_Flash();
    virtual void move();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 41; }
    virtual int getWorkSize() { return 1184; }

    enum
    {
        ACTION_MOVE = 7 /* of the parts below, cActionCtrl::action */
    };
    enum
    {
        POLY_BASE = 0,
        POLY_LIFE_FRAME_BG = 1,  /* GUESS: no picture uses this one, the next one and 18 to 23 */
        POLY_SKILL_FRAME_BG = 2, /* GUESS */
        POLY_STOCK = 3,
        POLY_LIFE_BAR_L = 4,
        POLY_LIFE_BAR_R = 5,
        POLY_LIFE_BAR_C1 = 6,
        POLY_LIFE_BAR_C2 = 7,
        POLY_SKILL_BAR_L = 8,
        POLY_SKILL_BAR_R = 9,
        POLY_SKILL_BAR_C1 = 10,
        POLY_SKILL_BAR_C2 = 11,
        POLY_LIFE_FRAME_L = 12,
        POLY_LIFE_FRAME_R = 13,
        POLY_LIFE_FRAME_C = 14,
        POLY_SKILL_FRAME_L = 15,
        POLY_SKILL_FRAME_R = 16,
        POLY_SKILL_FRAME_C = 17,
        POLY_LIFE_FRAME_BG_L = 18, /* GUESS, like the five behind it */
        POLY_LIFE_FRAME_BG_R = 19,
        POLY_LIFE_FRAME_BG_C = 20,
        POLY_SKILL_FRAME_BG_L = 21,
        POLY_SKILL_FRAME_BG_R = 22,
        POLY_SKILL_FRAME_BG_C = 23,
        POLY_LIFE_FLASH_L = 24,
        POLY_LIFE_FLASH_R = 25,
        POLY_LIFE_FLASH_C = 26,
        POLY_SKILL_FLASH_L = 27,
        POLY_SKILL_FLASH_R = 28,
        POLY_SKILL_FLASH_C = 29,
        POLY_SKILL_SLIDER = 30,
        POLY_31 = 31,         /* of poly178 */
        POLY_LIFE_IMPACT_L = 32,
        POLY_LIFE_IMPACT_C = 33,
        POLY_LIFE_IMPACT_R = 34,
        POLY_SKILL_IMPACT_L = 35,
        POLY_SKILL_IMPACT_C = 36,
        POLY_SKILL_IMPACT_R = 37,
        POLY_STOCK_BAR_L = 38,
        POLY_STOCK_BAR_C = 39,
        POLY_STOCK_BAR_R = 40,
        POLY_MAX = 41
    };
    enum
    {
        STOCK_TEX_MAX = 10,
        EFFECT_STOCK = 0x180 /* the effect when a gauge goes into the reserve */
    };

    /* The state of a Work_BarFlash. */
    struct BAR_FLASH
    {
        BAR_FLASH() { action.setAction(ACTION_END); }

        cActionCtrl action;  /* 0x00 */
        VEC rgba;            /* 0x20 */
        u8 field_0x30[0x30]; /* 0x30: not used by any function */
    };
    /* The piece that was just lost: it stays for a moment, then runs down to the new value. */
    struct BAR_IMPACT
    {
        BAR_IMPACT() { action.setAction(ACTION_STOP); }

        cActionCtrl action; /* 0x00 */
        u32 now;            /* 0x14 */
        u32 start;          /* 0x18 */
        u32 end;            /* 0x1C */
    };
    struct BAR_SLIDER
    {
        BAR_SLIDER() { action.setAction(ACTION_END); }

        cActionCtrl action; /* 0x00 */
        f32 x;              /* 0x14 */
    };

    /* The textures for the number of gauges in reserve. */
    struct STOCK_TEX
    {
        STOCK_TEX() { memset(tex, 0, sizeof(tex)); }

        TEX tex[STOCK_TEX_MAX];
    };
    /* What the file of the display sets. */
    struct WORK
    {
        Work_GradationBar lifeBar;       /* 0x0 */
        Work_GradationBar skillBar;      /* 0xA0 */
        STOCK_TEX stockTex;              /* 0x140 */
        Work_BarFlash lifeFlashWork;     /* 0x280 */
        Work_BarFlash skillFlashWork;    /* 0x2C0 */
        f32 sliderSpeed;                 /* 0x300 */
        f32 sliderWidth;                 /* 0x304 */
        TEX sliderTex;                   /* 0x310 */
        f32 lifeFrameAdd;                /* 0x330: the frame is longer than the bar */
        f32 skillFrameAdd;               /* 0x334 */
        u8 field_0x338[0x8];             /* 0x338: not used by any function */
        s16 lifeImpactSpeed;             /* 0x340: points for each frame */
        s16 lifeImpactMin;               /* 0x342: a smaller loss is not shown */
        s16 skillImpactSpeed;            /* 0x344 */
        s16 skillImpactMin;              /* 0x346 */
        Action3 field_0x350;             /* 0x350: not used by any function */
        Action3 field_0x3c0;             /* 0x3C0: not used by any function */
        Action3 moribundColor;           /* 0x430: of the bar when hardly any life is left */
        /* size 0x4A0 */
    };

    cIdPoly4FT *stockPoly;           /* 0x120: how many full gauges are in reserve */
    cIdPoly4GT *lifeBarLPoly;        /* 0x124 */
    cIdPoly4GT *lifeBarRPoly;        /* 0x128 */
    cIdPoly4GT *lifeBarC1Poly;       /* 0x12C */
    cIdPoly4GT *lifeBarC2Poly;       /* 0x130 */
    cIdPoly4GT *skillBarLPoly;       /* 0x134 */
    cIdPoly4GT *skillBarRPoly;       /* 0x138 */
    cIdPoly4GT *skillBarC1Poly;      /* 0x13C */
    cIdPoly4GT *skillBarC2Poly;      /* 0x140 */
    cIdPoly4FT *lifeFrameLPoly;      /* 0x144 */
    cIdPoly4FT *lifeFrameRPoly;      /* 0x148 */
    cIdPoly4FT *lifeFrameCPoly;      /* 0x14C */
    cIdPoly4FT *skillFrameLPoly;     /* 0x150 */
    cIdPoly4FT *skillFrameRPoly;     /* 0x154 */
    cIdPoly4FT *skillFrameCPoly;     /* 0x158 */
    cIdPoly4FT *lifeFlashLPoly;      /* 0x15C: when the life is full again */
    cIdPoly4FT *lifeFlashRPoly;      /* 0x160 */
    cIdPoly4FT *lifeFlashCPoly;      /* 0x164 */
    cIdPoly4FT *skillFlashLPoly;     /* 0x168 */
    cIdPoly4FT *skillFlashRPoly;     /* 0x16C */
    cIdPoly4FT *skillFlashCPoly;     /* 0x170 */
    cIdPoly4GT *skillSliderPoly;     /* 0x174: runs over the gauge that is not full */
    cIdPoly4FT *poly178;             /* 0x178: not used */
    cIdPoly4FT *lifeImpactLPoly;     /* 0x17C: what was just lost */
    cIdPoly4FT *lifeImpactCPoly;     /* 0x180 */
    cIdPoly4FT *lifeImpactRPoly;     /* 0x184 */
    cIdPoly4FT *skillImpactLPoly;    /* 0x188 */
    cIdPoly4FT *skillImpactCPoly;    /* 0x18C */
    cIdPoly4FT *skillImpactRPoly;    /* 0x190 */
    cIdPoly4FT *stockBarLPoly;       /* 0x194 */
    cIdPoly4FT *stockBarRPoly;       /* 0x198 */
    cIdPoly4FT *stockBarCPoly;       /* 0x19C */
    BAR_FLASH lifeFlash;             /* 0x1A0 */
    BAR_FLASH skillFlash;            /* 0x200 */
    BAR_IMPACT lifeImpact;           /* 0x260 */
    BAR_IMPACT skillImpact;          /* 0x280 */
    BAR_SLIDER skillSlider;          /* 0x2A0 */
    cActionCtrl moribundAction;      /* 0x2B8 */
    PolyData poly[POLY_MAX];         /* 0x2D0 */
    WORK data;                       /* 0x19E0: getWorkSize() bytes */
    /* size 0x1E80 */
};

class cCockpit_EnemyInfo : public cCockpitParts
{
public:
    cCockpit_EnemyInfo();
    virtual ~cCockpit_EnemyInfo();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    void move_LifeFrame();
    void move_LifeBar();
    void move_Face_Name();
    virtual void move();
    virtual void idle();
    virtual void show();
    virtual void hide();
    void drawOn();
    void drawOff();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 7; }
    virtual int getWorkSize() { return 336; }
    void setBossGauge(cEnemyHuman *bossGauge)
    {
        pEm = bossGauge;
        gaugeOn = 1;
        isATAT = 0;
    }
    void setATATGauge(cEnemyHuman *ATATGauge)
    {
        pEm = ATATGauge;
        gaugeOn = 1;
        isATAT = 1;
    }

    enum
    {
        POLY_BASE = 0,
        POLY_FRAME_L = 1,
        POLY_FRAME_R = 2,
        POLY_FRAME_C = 3,
        POLY_BAR = 4,
        POLY_FACE = 5, /* filled in, but no picture shows it */
        POLY_NAME = 6,
        POLY_MAX = 7
    };
    enum
    {
        NAME_ATAT = 3, /* the place of its textures */
        NAME_MAX = 5
    };

    PolyData poly[POLY_MAX];     /* 0x120 */
    f32 barScale;                /* 0x510: pixels for one point of life; from here on the work data, getWorkSize() bytes */
    f32 frameAdd;                /* 0x514: the frame is longer than the bar */
    TEX faceTex[NAME_MAX];       /* 0x520 */
    TEX nameTex[NAME_MAX];       /* 0x5C0 */
    cIdPoly4FT *frameLPoly;      /* 0x660 */
    cIdPoly4FT *frameRPoly;      /* 0x664 */
    cIdPoly4FT *frameCPoly;      /* 0x668 */
    cIdPoly4FT *barPoly;         /* 0x66C */
    cIdPoly4FT *namePoly;        /* 0x670 */
    cEnemyHuman *pEm;            /* 0x674: whose life it shows, only for this frame */
    int gaugeOn;                 /* 0x678: set anew in each frame */
    int isATAT;                  /* 0x67C */
    /* size 0x680 */
};

/* A gauge with a number that a room uses for what it counts. */
class cCockpit_MultiGauge : public cCockpitParts
{
public:
    cCockpit_MultiGauge();
    virtual ~cCockpit_MultiGauge();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    void move_LifeFrame();
    void move_LifeBar();
    void move_number();
    virtual void move();
    virtual void idle();
    virtual void show();
    virtual void hide();
    void drawOn();
    void drawOff();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 7; }
    virtual int getWorkSize() { return 336; }
    void setMultiGaugeMax(f32 max) { gaugeMax = max; }
    void setMultiGauge(f32 value)
    {
        gauge = value;
        gaugeOn = 1;
    }
    f32 getMultiGauge() { return gauge; }
    int isShow() { return gaugeOn == 1; }
    int isPrevShow() { return prevGaugeOn == 1; }

    enum
    {
        POLY_BASE = 0,
        POLY_FRAME_L = 1,
        POLY_FRAME_R = 2,
        POLY_FRAME_C = 3,
        POLY_BAR = 4,
        POLY_NAME = 5,
        POLY_NUMBER = 6, /* behind the number */
        POLY_MAX = 7
    };
    enum
    {
        GAUGE_MAX = 10000
    };

    PolyData poly[POLY_MAX];     /* 0x120 */
    f32 barWidth;                /* 0x510: from here on the work data, getWorkSize() bytes */
    f32 frameAdd;                /* 0x514: the frame is longer than the bar */
    f32 mapOffsetY;              /* 0x518: how far the map moves away for the gauge */
    TEX nameTex4;                /* 0x520: for the rooms 4 and 5 */
    TEX nameTex11;               /* 0x540 */
    TEX nameTex16;               /* 0x560 */
    TEX numberTex;               /* 0x580 */
    VEC numberColor;             /* 0x5A0 */
    f32 numberScaleX;            /* 0x5B0 */
    f32 numberScaleY;            /* 0x5B4 */
    f32 numberX;                 /* 0x5B8 */
    f32 numberY;                 /* 0x5BC */
    f32 numberSpace;             /* 0x5C0 */
    VEC barColor;                /* 0x5D0 */
    VEC barColor4;               /* 0x5E0: for the rooms 4 and 5 */
    Action3 lowColor;            /* 0x5F0: of the bar when little is left */
    cIdPoly4FT *frameLPoly;      /* 0x660 */
    cIdPoly4FT *frameRPoly;      /* 0x664 */
    cIdPoly4FT *frameCPoly;      /* 0x668 */
    cIdPoly4FT *barPoly;         /* 0x66C */
    cIdPoly4FT *namePoly;        /* 0x670 */
    cIdPoly4FT *numberPoly;      /* 0x674 */
    cDrawNumber number;          /* 0x678 */
    cActionCtrl lowAction;       /* 0x6D0 */
    f32 gauge;                   /* 0x6E4 */
    f32 gaugeMax;                /* 0x6E8 */
    int gaugeOn;                 /* 0x6EC: set anew in each frame */
    int prevGaugeOn;             /* 0x6F0: the same in the last frame */
    u8 roomNo;                   /* 0x6F4 */
    /* size 0x700 */
};

/* These place the pictures of a bar one behind the other and hand out its textures. */
void SetBar(PolyData *left, PolyData *center1, PolyData *center2, PolyData *right, Work_GradationBar *work, f32 value, f32 max);
void SetBar_3parts(PolyData *left, PolyData *center, PolyData *right, Work_GradationBar *work, f32 value, f32 max);
void SetFrame(PolyData *left, PolyData *center, PolyData *right, f32 width);
void SetPolyGradationGT(PolyData *poly, f32 *left, f32 *right);
f32 *rotVector_Z(f32 *out, f32 *v, f32 angle);

#endif
