#ifndef COCKPITPARTS_MAP_H
#define COCKPITPARTS_MAP_H

#include "types.h"
#include "cCockpitParts.h"
#include "cIdObject.h"
#include "sub_mori.h"
#include "vec.h"

struct TEX;
class cEnemyHuman;
class cIdPoly4FT;

/* Of a sign on the map. */
enum PointColor
{
    POINT_COLOR_0 = 0,
    POINT_COLOR_1 = 1,
    POINT_COLOR_2 = 2,
    POINT_COLOR_WALL = 3
};

class cEventPoint
{
public:
    cEventPoint();
    ~cEventPoint();
    void release();
    void init();
    void setEffect(Action3 *);
    int actEffect();
    void setXY(f32 *);
    void start(u8, f32 *, f32 *, u32, bool, f32);
    void end();

    cActionCtrl field_0x00; /* 0x000 */
    cIdObject *field_0x14;  /* 0x014 */
    void *field_0x18;       /* 0x018 */
    u8 field_0x1c;          /* 0x01C */
    u8 field_0x1d[0x3];     /* 0x01D */
    int field_0x20;         /* 0x020 */
    u8 field_0x24[0xC];     /* 0x024 */
    f32 field_0x30;         /* 0x030 */
    f32 field_0x34;         /* 0x034 */
    u8 field_0x38[0x8];     /* 0x038 */
    VEC field_0x40;         /* 0x040 ? */
    f32 field_0x50;         /* 0x050 */
    u8 field_0x54[0xC];     /* 0x054 */
    f32 field_0x60;         /* 0x060 */
    int field_0x64;         /* 0x064 */
    int field_0x68;         /* 0x068 */
    int field_0x6c;         /* 0x06C ? */
    int field_0x70;         /* 0x070 */
    Action3 *field_0x74;    /* 0x074 */
    /* size 0x80 or more */
};

class cCockpit_Map : public cCockpitParts
{
public:
    cCockpit_Map();
    virtual ~cCockpit_Map();
    cCockpit_Map *getMapScale(u32);
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    int getPosInMap(f32, f32);
    f32 getRotInMap(f32);
    /* The kinds of signs. */
    enum EFFECT_KIND
    {
        EFFECT_BLINK = 0,
        EFFECT_GENERATE = 1,
        EFFECT_DELETE = 2,
        EFFECT_GOAL = 3,
        EFFECT_WALL = 4,
        EFFECT_BLINK2 = 5,
        EFFECT_COUPLE = 9
    };
    enum
    {
        EFFECT_NO_NONE = 0xFF /* ends by itself */
    };
    int _setEffect(u32, f32 *, u8, PointColor, f32);
    void setBossEffect();
    void movePlCursor();
    void initUnitPoints(u32, u32);
    int setPlPoint(f32 *, u32);
    int setEmPoint(f32 *, u32);
    void moveUnitPoints(u32, u32);
    void setUnitEffects(u32, u32);
    void setUnitEffect(u32);
    void moveUnitEffect(u32, f32 *, PointColor);
    virtual void move();
    void update_EffectPos();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    void update_NULL();
    virtual void update();
    int setEffect(u32 no, f32 *pos, u8 kind, PointColor color, f32 angle);
    void endEffect(u32 no, u8 kind);
    void getEffectPos3D(u32 no, u8 kind, f32 *pos);
    void setEffect_FrameALL();
    void clearEffect_FrameALL();
    int resetEffectPos3D(u32, f32 *, u8);
    int resetEffectPosXYWH(u32, f32 *, u8);
    int resetEffectPos3D_index(u32, f32 *, u8);
    int resetEffectPosXYWH_index(u32, f32 *, u8);
    void resetEffectPos(u32 no, f32 *pos, u8 kind);
    virtual int getPolyNum() { return 13; }
    virtual int getWorkSize() { return 848; }
    void setOffset(f32 a, f32 b)
    {
        offsetX = a;
        offsetY = b;
    }
    void setScale(f32 a) { scale = a; }
    void setALLUpdate() { field_0xbd4 = 1; }
    void initMoveFlag() { field_0xbd8 = 0; }

    PolyData field_0x120;        /* 0x120 */
    PolyData field_0x1b0;        /* 0x1B0 */
    PolyData field_0x240;        /* 0x240 */
    PolyData field_0x2d0;        /* 0x2D0 */
    PolyData field_0x360;        /* 0x360 */
    PolyData field_0x3f0;        /* 0x3F0 */
    PolyData field_0x480;        /* 0x480 */
    PolyData field_0x510;        /* 0x510 */
    PolyData field_0x5a0;        /* 0x5A0 */
    u8 field_0x630[0x80];        /* 0x630 */
    cEventPoint field_0x6b0;     /* 0x6B0 */
    u8 field_0x730[0x20];        /* 0x730 */
    PolyData field_0x750;        /* 0x750 */
    PolyData field_0x7e0;        /* 0x7E0 */
    u8 field_0x870[0x8];         /* 0x870 */
    f32 field_0x878;             /* 0x878 ? */
    f32 field_0x87c;             /* 0x87C ? */
    f32 field_0x880[15];         /* 0x880 */
    f32 field_0x8bc;             /* 0x8BC */
    u8 field_0x8c0[0x10];        /* 0x8C0 */
    Action3 field_0x8d0;         /* 0x8D0 */
    u8 field_0x940[0x150];       /* 0x940 */
    Action3 field_0xa90;         /* 0xA90 */
    u8 field_0xb00[192];         /* 0xB00 ?: 12 of 0x10 bytes, float first in each */
    u8 field_0xbc0[0x4];         /* 0xBC0 */
    int field_0xbc4;             /* 0xBC4 */
    f32 offsetX;                 /* 0xBC8: added to its place, for the gauge below it */
    f32 offsetY;                 /* 0xBCC */
    f32 scale;                   /* 0xBD0 */
    int field_0xbd4;             /* 0xBD4 */
    int field_0xbd8;             /* 0xBD8 */
    cIdPoly4FT *field_0xbdc;     /* 0xBDC */
    cIdPoly4FT *field_0xbe0;     /* 0xBE0 */
    cIdPoly4FT *field_0xbe4[49]; /* 0xBE4 */
    cIdPoly4FT *field_0xca8;     /* 0xCA8 */
    u8 field_0xcac[0x4];         /* 0xCAC */
    cEventPoint field_0xcb0;     /* 0xCB0 ? */
    cEventPoint field_0xd30[18]; /* 0xD30 */
    cEventPoint field_0x1630;    /* 0x1630 */
    int field_0x16b0;            /* 0x16B0 */
    u8 field_0x16b4[0xC];        /* 0x16B4 */
    f32 field_0x16c0;            /* 0x16C0 */
    u8 field_0x16c4[0xC];        /* 0x16C4 */
    u8 field_0x16d0;             /* 0x16D0 */
    u8 field_0x16d1[0x3];        /* 0x16D1 */
    int field_0x16d4;            /* 0x16D4 */
    f32 field_0x16d8;            /* 0x16D8 */
    u8 field_0x16dc[0x4];        /* 0x16DC */
    int field_0x16e0;            /* 0x16E0 ? */
    u8 field_0x16e4[0xC];        /* 0x16E4 */
    f32 field_0x16f0;            /* 0x16F0 */
    u8 field_0x16f4[0xC];        /* 0x16F4 */
    u8 field_0x1700;             /* 0x1700 ? */
    u8 field_0x1701[0x3];        /* 0x1701 */
    int field_0x1704;            /* 0x1704 ? */
    u8 field_0x1708[864];        /* 0x1708 ?: 18 of 0x30 bytes, float first in each */
    u8 field_0x1a68[0x8];        /* 0x1A68 */
    int field_0x1a70;            /* 0x1A70 */
    u8 field_0x1a74[0xC];        /* 0x1A74 */
    /* size 0x1A80 or more */
};

class cEmBar
{
public:
    cEmBar();
    void release();
    void init();
    void setParent(cIdObject *);
    void setTexManager(cTexManager *);
    void drawOn();
    void drawOff();
    void resume();
    void hide();

    cIdPoly4FT *field_0x00; /* 0x000 */
    cIdObject *field_0x04;  /* 0x004 */
    /* size 0x8 or more */
};

class cEmName
{
public:
    cEmName();
    void release();
    void init();
    void setParent(cIdObject *);
    void setTexManager(cTexManager *);
    void drawOn();
    void drawOff();
    void resume();
    void hide();

    cIdObject *field_0x00; /* 0x000 */
    /* size 0x4 or more */
};

class cEmKey
{
public:
    cEmKey();
    void release();
    void init();
    void setParent(cIdObject *);
    void setTexManager(cTexManager *);
    void drawOn();
    void drawOff();
    void resume();
    void hide();

    cIdPoly4FT *field_0x00; /* 0x000 */
    /* size 0x4 */
};

class cCockpit_EnemyGauge : public cCockpitParts
{
public:
    enum
    {
        EM_BAR_MAX = 25,
        EM_NAME_MAX = 24,
        EM_KEY_MAX = 10
    };

    cCockpit_EnemyGauge();
    virtual ~cCockpit_EnemyGauge();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    int getNameTex(s16, TEX *);
    virtual void move();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    void SetEnemyGauge(cEnemyHuman *);
    void SetEnemyName(cEnemyHuman *);
    virtual int getPolyNum() { return 9; }
    virtual int getWorkSize() { return 544; }
    inline void initFrame(); /* inline, not written yet */
    cEmBar *getEmBar(u32 no); /* these three: inline in CockpitParts_Map.cpp */
    cEmName *getEmName(u32 no);
    cEmKey *getEmKey(u32 no);

    PolyData field_0x120;  /* 0x120 */
    PolyData field_0x1b0;  /* 0x1B0 */
    PolyData field_0x240;  /* 0x240 */
    PolyData field_0x2d0;  /* 0x2D0 */
    PolyData field_0x360;  /* 0x360 */
    PolyData field_0x3f0;  /* 0x3F0 */
    PolyData field_0x480;  /* 0x480 */
    PolyData field_0x510;  /* 0x510 */
    PolyData field_0x5a0;  /* 0x5A0 */
    VEC workDataPtr;       /* 0x630 ? */
    VEC field_0x640;       /* 0x640 ? */
    u8 field_0x650[64];    /* 0x650 ?: 2 of 0x20 bytes, tagVec first in each */
    u8 field_0x690[0x10];  /* 0x690 */
    VEC field_0x6a0;       /* 0x6A0 ? */
    u8 field_0x6b0[160];   /* 0x6B0 ?: 5 of 0x20 bytes, tagVec first in each */
    u8 field_0x750[0x10];  /* 0x750 */
    f32 field_0x760;       /* 0x760 ? */
    f32 field_0x764;       /* 0x764 ? */
    f32 field_0x768;       /* 0x768 ? */
    f32 field_0x76c;       /* 0x76C */
    u8 field_0x770[0x70];  /* 0x770 */
    VEC field_0x7e0;       /* 0x7E0 ? */
    u8 field_0x7f0[0x20];  /* 0x7F0 */
    VEC field_0x810;       /* 0x810 ? */
    u8 field_0x820[0x20];  /* 0x820 */
    f32 field_0x840;       /* 0x840 ? */
    f32 field_0x844;       /* 0x844 ? */
    u8 field_0x848[0x8];   /* 0x848 */
    cEmBar emBar[EM_BAR_MAX];    /* 0x850 */
    cEmName emName[EM_NAME_MAX]; /* 0x918 */
    cEmKey emKey[EM_KEY_MAX];    /* 0x978 */
    int barNum;            /* 0x9A0: used in this frame, like the next two */
    int nameNum;           /* 0x9A4 */
    int keyNum;            /* 0x9A8 */
    f32 field_0x9ac;       /* 0x9AC */
    /* size 0x9B0 or more */
};

class cCockpit_Stop : public cCockpitParts
{
public:
    cCockpit_Stop();
    virtual ~cCockpit_Stop();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    virtual void move();
    void act_PopMark();
    virtual void idle();
    void setPop(u32);
    int updateStop(u32 *, const u32 *);
    int getResouce(u32, TEX **, TEX **, Action3 **, Action3 **);
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 4; }
    virtual int getWorkSize() { return 672; }

    u8 field_0x120[0x30];    /* 0x120 */
    PolyData field_0x150;    /* 0x150 */
    PolyData field_0x1e0;    /* 0x1E0 */
    PolyData field_0x270;    /* 0x270 */
    PolyData field_0x300;    /* 0x300 */
    u8 field_0x390[0x2A0];   /* 0x390 */
    cIdPoly4FT *field_0x630; /* 0x630 */
    cIdPoly4FT *field_0x634; /* 0x634 */
    void *field_0x638;       /* 0x638 ? */
    void *field_0x63c;       /* 0x63C ? */
    Action3 *field_0x640;    /* 0x640 ? */
    Action3 *field_0x644;    /* 0x644 ? */
    u32 field_0x648;         /* 0x648 */
    u32 field_0x64c;         /* 0x64C */
    int field_0x650;         /* 0x650 */
    int field_0x654;         /* 0x654 ? */
    int field_0x658;         /* 0x658 */
    int field_0x65c;         /* 0x65C */
    /* size 0x660 or more */
};

extern VEC g_vLifeBar_Color_basara; /* 0x2A7260 */

#endif
