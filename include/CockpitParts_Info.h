#ifndef COCKPITPARTS_INFO_H
#define COCKPITPARTS_INFO_H

#include "types.h"
#include "cCockpitParts.h"
#include "cIdObject.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

class cEnemyHuman;
class cIdPoly4FT;
class cIdPoly4GT;

struct Work_GradationBar
{
    f32 field_0x00; /* 0x000 */
    f32 field_0x04;       /* 0x004 */
    u8 field_0x08[0x28];  /* 0x008 */
    f32 field_0x30;       /* 0x030 */
    u8 field_0x34[0xC];   /* 0x034 */
    VEC field_0x40;       /* 0x040 ? */
    VEC field_0x50;       /* 0x050 ? */
    u8 field_0x60[0x20];  /* 0x060 */
    VEC field_0x80;       /* 0x080 ? */
    VEC field_0x90;       /* 0x090 ? */
    u8 field_0xa0[0x400]; /* 0x0A0 */
    /* size 0x4A0 or more */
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

    cIdPoly4FT *field_0x120; /* 0x120 */
    cIdPoly4GT *field_0x124; /* 0x124 */
    cIdPoly4GT *field_0x128; /* 0x128 */
    cIdPoly4GT *field_0x12c; /* 0x12C */
    cIdPoly4GT *field_0x130; /* 0x130 */
    cIdPoly4GT *field_0x134; /* 0x134 */
    cIdPoly4GT *field_0x138; /* 0x138 */
    cIdPoly4GT *field_0x13c; /* 0x13C */
    cIdPoly4GT *field_0x140; /* 0x140 */
    cIdPoly4FT *field_0x144; /* 0x144 */
    cIdPoly4FT *field_0x148; /* 0x148 */
    cIdPoly4FT *field_0x14c; /* 0x14C */
    cIdPoly4FT *field_0x150; /* 0x150 */
    cIdPoly4FT *field_0x154; /* 0x154 */
    cIdPoly4FT *field_0x158; /* 0x158 */
    cIdPoly4FT *field_0x15c; /* 0x15C */
    cIdPoly4FT *field_0x160; /* 0x160 */
    cIdPoly4FT *field_0x164; /* 0x164 */
    cIdPoly4FT *field_0x168; /* 0x168 */
    cIdPoly4FT *field_0x16c; /* 0x16C */
    cIdPoly4FT *field_0x170; /* 0x170 */
    cIdPoly4GT *field_0x174; /* 0x174 */
    cIdPoly4FT *field_0x178; /* 0x178 */
    cIdPoly4FT *field_0x17c; /* 0x17C */
    cIdPoly4FT *field_0x180; /* 0x180 */
    cIdPoly4FT *field_0x184; /* 0x184 */
    cIdPoly4FT *field_0x188; /* 0x188 */
    cIdPoly4FT *field_0x18c; /* 0x18C */
    cIdPoly4FT *field_0x190; /* 0x190 */
    cIdPoly4FT *field_0x194; /* 0x194 */
    cIdPoly4FT *field_0x198; /* 0x198 */
    cIdPoly4FT *field_0x19c; /* 0x19C */
    u8 field_0x1a0[0x20];    /* 0x1A0 */
    f32 field_0x1c0;         /* 0x1C0 */
    u8 field_0x1c4[0x5C];    /* 0x1C4 */
    f32 field_0x220;         /* 0x220 */
    u8 field_0x224[0x50];    /* 0x224 */
    int field_0x274;         /* 0x274 ? */
    int field_0x278;         /* 0x278 ? */
    int field_0x27c;         /* 0x27C ? */
    u8 field_0x280[0x14];    /* 0x280 */
    int field_0x294;         /* 0x294 ? */
    int field_0x298;         /* 0x298 ? */
    int field_0x29c;         /* 0x29C ? */
    u8 field_0x2a0[0x14];    /* 0x2A0 */
    f32 field_0x2b4;         /* 0x2B4 ? */
    u8 field_0x2b8[0x18];    /* 0x2B8 */
    PolyData field_0x2d0;    /* 0x2D0 */
    PolyData field_0x360;    /* 0x360 */
    PolyData field_0x3f0;    /* 0x3F0 */
    PolyData field_0x480;    /* 0x480 */
    PolyData field_0x510;    /* 0x510 */
    PolyData field_0x5a0;    /* 0x5A0 */
    PolyData field_0x630;    /* 0x630 */
    PolyData field_0x6c0;    /* 0x6C0 */
    PolyData field_0x750;    /* 0x750 */
    PolyData field_0x7e0;    /* 0x7E0 */
    PolyData field_0x870;    /* 0x870 */
    PolyData field_0x900;    /* 0x900 */
    PolyData field_0x990;    /* 0x990 */
    PolyData field_0xa20;    /* 0xA20 */
    PolyData field_0xab0;    /* 0xAB0 */
    PolyData field_0xb40;    /* 0xB40 */
    PolyData field_0xbd0;    /* 0xBD0 */
    PolyData field_0xc60;    /* 0xC60 */
    PolyData field_0xcf0;    /* 0xCF0 */
    PolyData field_0xd80;    /* 0xD80 */
    PolyData field_0xe10;    /* 0xE10 */
    PolyData field_0xea0;    /* 0xEA0 */
    PolyData field_0xf30;    /* 0xF30 */
    PolyData field_0xfc0;    /* 0xFC0 */
    PolyData field_0x1050;   /* 0x1050 */
    PolyData field_0x10e0;   /* 0x10E0 */
    PolyData field_0x1170;   /* 0x1170 */
    PolyData field_0x1200;   /* 0x1200 */
    PolyData field_0x1290;   /* 0x1290 */
    PolyData field_0x1320;   /* 0x1320 */
    PolyData field_0x13b0;   /* 0x13B0 */
    PolyData field_0x1440;   /* 0x1440 */
    PolyData field_0x14d0;   /* 0x14D0 */
    PolyData field_0x1560;   /* 0x1560 */
    PolyData field_0x15f0;   /* 0x15F0 */
    PolyData field_0x1680;   /* 0x1680 */
    PolyData field_0x1710;   /* 0x1710 */
    PolyData field_0x17a0;   /* 0x17A0 */
    PolyData field_0x1830;   /* 0x1830 */
    PolyData field_0x18c0;   /* 0x18C0 */
    PolyData field_0x1950;   /* 0x1950 */
    u8 field_0x19e0[0x8];    /* 0x19E0 */
    f32 field_0x19e8;        /* 0x19E8 ? */
    f32 field_0x19ec;        /* 0x19EC ? */
    f32 field_0x19f0;        /* 0x19F0 */
    u8 field_0x19f4[0xC];    /* 0x19F4 */
    f32 field_0x1a00;        /* 0x1A00 */
    u8 field_0x1a04[0xC];    /* 0x1A04 */
    f32 field_0x1a10;        /* 0x1A10 */
    f32 field_0x1a14;        /* 0x1A14 ? */
    u8 field_0x1a18[0x8];    /* 0x1A18 */
    VEC field_0x1a20;        /* 0x1A20 ? */
    VEC field_0x1a30;        /* 0x1A30 ? */
    VEC field_0x1a40;        /* 0x1A40 ? */
    VEC field_0x1a50;        /* 0x1A50 ? */
    VEC field_0x1a60;        /* 0x1A60 ? */
    VEC field_0x1a70;        /* 0x1A70 ? */
    u8 field_0x1a80[0x8];    /* 0x1A80 */
    f32 field_0x1a88;        /* 0x1A88 ? */
    f32 field_0x1a8c;        /* 0x1A8C ? */
    f32 field_0x1a90;        /* 0x1A90 */
    u8 field_0x1a94[0xC];    /* 0x1A94 */
    f32 field_0x1aa0;        /* 0x1AA0 */
    u8 field_0x1aa4[0xC];    /* 0x1AA4 */
    f32 field_0x1ab0;        /* 0x1AB0 */
    f32 field_0x1ab4;        /* 0x1AB4 ? */
    u8 field_0x1ab8[0x8];    /* 0x1AB8 */
    VEC field_0x1ac0;        /* 0x1AC0 ? */
    VEC field_0x1ad0;        /* 0x1AD0 ? */
    VEC field_0x1ae0;        /* 0x1AE0 ? */
    VEC field_0x1af0;        /* 0x1AF0 ? */
    VEC field_0x1b00;        /* 0x1B00 ? */
    VEC field_0x1b10;        /* 0x1B10 ? */
    VEC field_0x1b20;        /* 0x1B20 ? */
    u8 field_0x1b30[288];    /* 0x1B30 ?: 9 of 0x20 bytes, tagVec first in each */
    u8 field_0x1c50[0x10];   /* 0x1C50 */
    f32 field_0x1c60;        /* 0x1C60 */
    u8 field_0x1c64[0xC];    /* 0x1C64 */
    f32 field_0x1c70;        /* 0x1C70 */
    u8 field_0x1c74[0xC];    /* 0x1C74 */
    f32 field_0x1c80;        /* 0x1C80 ? */
    f32 field_0x1c84;        /* 0x1C84 ? */
    f32 field_0x1c88;        /* 0x1C88 ? */
    f32 field_0x1c8c;        /* 0x1C8C ? */
    f32 field_0x1c90;        /* 0x1C90 ? */
    u8 field_0x1c94[0xC];    /* 0x1C94 */
    f32 field_0x1ca0;        /* 0x1CA0 */
    u8 field_0x1ca4[0xC];    /* 0x1CA4 */
    f32 field_0x1cb0;        /* 0x1CB0 */
    u8 field_0x1cb4[0xC];    /* 0x1CB4 */
    f32 field_0x1cc0;        /* 0x1CC0 ? */
    f32 field_0x1cc4;        /* 0x1CC4 ? */
    f32 field_0x1cc8;        /* 0x1CC8 ? */
    f32 field_0x1ccc;        /* 0x1CCC ? */
    f32 field_0x1cd0;        /* 0x1CD0 ? */
    u8 field_0x1cd4[0xC];    /* 0x1CD4 */
    f32 field_0x1ce0;        /* 0x1CE0 ? */
    f32 field_0x1ce4;        /* 0x1CE4 ? */
    u8 field_0x1ce8[0x8];    /* 0x1CE8 */
    f32 field_0x1cf0;        /* 0x1CF0 ? */
    u8 field_0x1cf4[0x4];    /* 0x1CF4 */
    f32 field_0x1cf8;        /* 0x1CF8 ? */
    u8 field_0x1cfc[0x4];    /* 0x1CFC */
    VEC field_0x1d00;        /* 0x1D00 ? */
    f32 field_0x1d10;        /* 0x1D10 ? */
    f32 field_0x1d14;        /* 0x1D14 */
    u8 field_0x1d18[0x8];    /* 0x1D18 */
    s16 field_0x1d20;        /* 0x1D20 ? */
    s16 field_0x1d22;        /* 0x1D22 ? */
    s16 field_0x1d24;        /* 0x1D24 ? */
    s16 field_0x1d26;        /* 0x1D26 ? */
    u8 field_0x1d28[0xE8];   /* 0x1D28 */
    Action3 field_0x1e10;    /* 0x1E10 */
    /* size 0x1E80 or more */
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
        field_0x674 = bossGauge;
        field_0x678 = 1;
        field_0x67c = 0;
    }
    void setATATGauge(cEnemyHuman *ATATGauge)
    {
        field_0x674 = ATATGauge;
        field_0x678 = 1;
        field_0x67c = 1;
    }

    PolyData field_0x120;     /* 0x120 */
    PolyData field_0x1b0;     /* 0x1B0 */
    PolyData field_0x240;     /* 0x240 */
    PolyData field_0x2d0;     /* 0x2D0 */
    PolyData field_0x360;     /* 0x360 */
    PolyData field_0x3f0;     /* 0x3F0 */
    PolyData field_0x480;     /* 0x480 */
    f32 workDataPtr;          /* 0x510 */
    f32 field_0x514;          /* 0x514 ? */
    u8 field_0x518[0x8];      /* 0x518 */
    VEC field_0x520;          /* 0x520 ? */
    u8 field_0x530[64];       /* 0x530 ?: 2 of 0x20 bytes, tagVec first in each */
    u8 field_0x570[0x10];     /* 0x570 */
    VEC field_0x580;          /* 0x580 ? */
    VEC field_0x590;          /* 0x590 ? */
    u8 field_0x5a0[0x20];     /* 0x5A0 */
    VEC field_0x5c0;          /* 0x5C0 ? */
    u8 field_0x5d0[64];       /* 0x5D0 ?: 2 of 0x20 bytes, tagVec first in each */
    u8 field_0x610[0x10];     /* 0x610 */
    VEC field_0x620;          /* 0x620 ? */
    VEC field_0x630;          /* 0x630 ? */
    u8 field_0x640[0x20];     /* 0x640 */
    cIdPoly4FT *field_0x660;  /* 0x660 */
    cIdPoly4FT *field_0x664;  /* 0x664 */
    cIdPoly4FT *field_0x668;  /* 0x668 */
    cIdPoly4FT *field_0x66c;  /* 0x66C */
    cIdPoly4FT *field_0x670;  /* 0x670 */
    cEnemyHuman *field_0x674; /* 0x674 */
    int field_0x678;          /* 0x678 */
    int field_0x67c;          /* 0x67C */
    /* size 0x680 or more */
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
    int isPrevShow() { return field_0x6f0 == 1; }

    PolyData field_0x120;    /* 0x120 */
    PolyData field_0x1b0;    /* 0x1B0 */
    PolyData field_0x240;    /* 0x240 */
    PolyData field_0x2d0;    /* 0x2D0 */
    PolyData field_0x360;    /* 0x360 */
    PolyData field_0x3f0;    /* 0x3F0 */
    PolyData field_0x480;    /* 0x480 */
    VEC workDataPtr;         /* 0x510 ? */
    VEC field_0x520;         /* 0x520 ? */
    int field_0x530;         /* 0x530 ? */
    u8 field_0x534[0xC];     /* 0x534 */
    VEC field_0x540;         /* 0x540 ? */
    int field_0x550;         /* 0x550 ? */
    u8 field_0x554[0xC];     /* 0x554 */
    VEC field_0x560;         /* 0x560 ? */
    int field_0x570;         /* 0x570 ? */
    u8 field_0x574[0xC];     /* 0x574 */
    f32 field_0x580;         /* 0x580 ? */
    f32 field_0x584;         /* 0x584 ? */
    f32 field_0x588;         /* 0x588 ? */
    f32 field_0x58c;         /* 0x58C ? */
    int field_0x590;         /* 0x590 ? */
    u8 field_0x594[0xC];     /* 0x594 */
    f32 field_0x5a0;         /* 0x5A0 */
    u8 field_0x5a4[0xC];     /* 0x5A4 */
    f32 field_0x5b0;         /* 0x5B0 ? */
    f32 field_0x5b4;         /* 0x5B4 ? */
    f32 field_0x5b8;         /* 0x5B8 ? */
    f32 field_0x5bc;         /* 0x5BC ? */
    f32 field_0x5c0;         /* 0x5C0 ? */
    u8 field_0x5c4[0xC];     /* 0x5C4 */
    VEC field_0x5d0;         /* 0x5D0 ? */
    VEC field_0x5e0;         /* 0x5E0 ? */
    Action3 field_0x5f0;     /* 0x5F0 */
    cIdPoly4FT *field_0x660; /* 0x660 */
    cIdPoly4FT *field_0x664; /* 0x664 */
    cIdPoly4FT *field_0x668; /* 0x668 */
    cIdPoly4FT *field_0x66c; /* 0x66C */
    cIdPoly4FT *field_0x670; /* 0x670 */
    cIdPoly4FT *field_0x674; /* 0x674 */
    cDrawNumber field_0x678; /* 0x678 */
    u8 field_0x6d0[0x14];    /* 0x6D0 */
    f32 gauge;               /* 0x6E4 */
    f32 gaugeMax;            /* 0x6E8 */
    int gaugeOn;             /* 0x6EC */
    int field_0x6f0;         /* 0x6F0 */
    u8 field_0x6f4;          /* 0x6F4 */
    /* size 0x700 or more */
};

void SetBar(PolyData *, PolyData *, PolyData *, PolyData *, Work_GradationBar *, f32, f32);
void SetBar_3parts(PolyData *, PolyData *, PolyData *, Work_GradationBar *, f32, f32);
void SetFrame(PolyData *, PolyData *, PolyData *, f32);
void SetPolyGradationGT(PolyData *, f32 *, f32 *);
int rotVector_Z(f32 *, f32 *, f32);

#endif
