#ifndef COCKPITPARTS_MAP_H
#define COCKPITPARTS_MAP_H

#include "types.h"
#include "cCockpitParts.h"
#include "cIdObject.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "sub_mori.h"
#include "vec.h"

class cEnemyHuman;

/* The colour of a marker on the map. */
enum PointColor
{
    POINT_COLOR_NONE = 0,   /* neither side */
    POINT_COLOR_FRIEND = 1, /* the player's side */
    POINT_COLOR_ENEMY = 2,
    POINT_COLOR_WALL = 3
};

/* A marker on the map that blinks or stays the same. */
class cEventPoint : public cActionCtrl
{
public:
    enum
    {
        NO_NONE = 0xFF,
        BLINK_MAX = 3 /* EFFECT_BLINK2 */
    };

    cEventPoint();
    ~cEventPoint();
    void release();
    void init();
    /* Sets its animation; without one the image does not change. */
    void setEffect(Action3 *action);
    int actEffect();
    void setXY(f32 *xy);
    void start(u8 kind, f32 *xy, f32 *rgba, u32 no, bool isLoop, f32 angle);
    void end();
    int isActive()
    {
        int active = 0;

        if (isUse == 1 || getAction() != ACTION_END)
            active = 1;
        return active;
    }
    u8 getKind() { return kind; }
    void setPoly(PolyData *a)
    {
        data = a;
        poly->setPoly(data);
    }
    void setParent(cIdObject *parent) { poly->setParent(parent); }
    void setTexManager(cTexManager *texManager) { poly->SetTexManager(texManager); }
    void drawOff() { poly->DrawOff(); }
    void hide() { poly->hide(); }
    void update() { poly->update(); }

    cIdPoly4FT *poly;     /* 0x14 */
    PolyData *data;       /* 0x18 */
    u8 kind;              /* 0x1C: cCockpit_Map::EFFECT_KIND */
    u32 no;               /* 0x20: the number by which the marker is found again; NO_NONE */
    VEC xy;               /* 0x30: on the map */
    VEC pos;              /* 0x40: in the stage */
    VEC rgba;             /* 0x50 */
    f32 angle;            /* 0x60 */
    u32 loopNum;          /* 0x64 */
    int isUse;            /* 0x68 */
    int isLoop;           /* 0x6C */
    int isAction;         /* 0x70 */
    Action3 *pAction;     /* 0x74 */
    /* size 0x80 */
};

/* The map: the units, the player and the markers. */
class cCockpit_Map : public cCockpitParts
{
public:
    cCockpit_Map();
    virtual ~cCockpit_Map();
    f32 getMapScale(u32 roomNo);
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    /* Returns the position of a point of the stage on the map, relative to its upper left corner. */
    f32 *getPosInMap(f32 x, f32 z);
    f32 getRotInMap(f32 angle);
    /* The kinds of markers. */
    enum EFFECT_KIND
    {
        EFFECT_BLINK = 0,
        EFFECT_GENERATE = 1,
        EFFECT_DELETE = 2,
        EFFECT_GOAL = 3,
        EFFECT_WALL = 4,
        EFFECT_BLINK2 = 5,
        EFFECT_COUPLE = 9,
        EFFECT_BOSS = 10,
        EFFECT_NONE = 0xFF
    };
    enum
    {
        EFFECT_NO_NONE = 0xFF /* the marker ends by itself */
    };
    enum
    {
        UNIT_MAX = 50,
        EVENT_POINT_MAX = 20,
        MOVE_UNIT_NUM = 2 /* number of units updated per frame */
    };
    /* Returns the index in eventPoint, EFFECT_NO_NONE = none. */
    u8 _setEffect(u32 no, f32 *pos, u8 kind, PointColor color, f32 angle);
    void setBossEffect();
    void movePlCursor();
    void initUnitPoints(u32 top, u32 num);
    int setPlPoint(f32 *pos, u32 unitNo);
    int setEmPoint(f32 *pos, u32 unitNo);
    void moveUnitPoints(u32 top, u32 num);
    void setUnitEffects(u32 top, u32 num);
    void setUnitEffect(u32 unitNo);
    void moveUnitEffect(u32 unitNo, f32 *xy, PointColor color);
    virtual void move();
    void update_EffectPos();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    void update_NULL();
    virtual void update();
    /* The marker appears when move() processes the request. */
    int setEffect(u32 no, f32 *pos, u8 kind, PointColor color, f32 angle);
    void endEffect(u32 no, u8 kind);
    /* Also ends the marker. */
    void getEffectPos3D(u32 no, u8 kind, f32 *pos);
    void setEffect_FrameALL();
    void clearEffect_FrameALL();
    int resetEffectPos3D(u32 no, f32 *pos, u8 kind);
    int resetEffectPosXYWH(u32 no, f32 *xy, u8 kind);
    int resetEffectPos3D_index(u32 index, f32 *pos, u8 kind);
    int resetEffectPosXYWH_index(u32 index, f32 *xy, u8 kind);
    void resetEffectPos(u32 no, f32 *pos, u8 kind);
    virtual int getPolyNum() { return 13; }
    virtual int getWorkSize() { return 848; }
    void setOffset(f32 x, f32 y)
    {
        offsetX = x;
        offsetY = y;
    }
    void setScale(f32 scale_) { scale = scale_; }
    void setALLUpdate() { allUpdate = 1; }
    void initMoveFlag() { isMoved = 0; }

    enum
    {
        POLY_BASE = 0,
        POLY_MAP = 1,
        POLY_ENEMY = 2,
        POLY_FRIEND = 3,
        POLY_CURSOR = 4,
        POLY_BLINK = 5,
        POLY_WALL = 6,
        POLY_BOSS = 7,
        POLY_GOAL = 8,
        POLY_BOMB = 9, /* a bomb: the unit of NAVI_DRAW_BOMB */
        POLY_ENEMY_NAVI = 10, /* a yellow dot: the units of the other NAVI_DRAW_... */
        POLY_BOSS_SIGN = 11,
        POLY_COUPLE = 12,
        POLY_MAX = 13
    };
    /* The arguments of a call of setEffect() in this frame. */
    struct FRAME_EFFECT
    {
        u32 no;     /* 0x00 */
        VEC pos;    /* 0x10 */
        u8 kind;    /* 0x20 */
        PointColor color; /* 0x24 */
        f32 angle;  /* 0x28 */
        /* size 0x30 */
    };

    PolyData poly[POLY_MAX];     /* 0x120 */
    VEC mapXYWH;                 /* 0x870: start of the work data, getWorkSize() bytes */
    f32 mapScale[20];            /* 0x880: for each stage */
    Action3 blinkAction;         /* 0x8D0 */
    Action3 actionUnused;        /* 0x940: not used, like the next one */
    Action3 actionUnused2;       /* 0x9B0 */
    Action3 goalAction;          /* 0xA20 */
    Action3 bossAction;          /* 0xA90 */
    VEC colorNone;              /* 0xB00 */
    VEC colorEnemy;             /* 0xB10 */
    VEC colorUnused;            /* 0xB20 */
    VEC colorFriend;            /* 0xB30 */
    VEC colorUnused2;           /* 0xB40 */
    Action3 coupleAction;        /* 0xB50 */
    u8 field_0xbc0[0x4];         /* 0xBC0: not used */
    u32 frame;                   /* 0xBC4 */
    f32 offsetX;                 /* 0xBC8: offset of the whole map: for the gauge of cCockpit_MultiGauge and in the pause menu */
    f32 offsetY;                 /* 0xBCC */
    f32 scale;                   /* 0xBD0 */
    int allUpdate;               /* 0xBD4: 1 = update all units at once */
    int isMoved;                 /* 0xBD8: 1 = already moved in this frame */
    cIdPoly4FT *mapPoly;         /* 0xBDC */
    cIdPoly4FT *unitPoly[UNIT_MAX]; /* 0xBE0 */
    cIdPoly4FT *cursorPoly;      /* 0xCA8 */
    cEventPoint eventPoint[EVENT_POINT_MAX]; /* 0xCB0 */
    FRAME_EFFECT frameEffect[EVENT_POINT_MAX]; /* 0x16B0 */
    int frameEffectNum;          /* 0x1A70 */
    /* size 0x1A80 */
};

/* The health bar above an enemy. */
class cEmBar
{
public:
    cEmBar();
    void release();
    void init();
    void setParent(cIdObject *parent);
    void setTexManager(cTexManager *texManager);
    void drawOn();
    void drawOff();
    void resume();
    void hide();

    cIdPoly4FT *framePoly; /* 0x0 */
    cIdPoly4F *barPoly;    /* 0x4 */
};

/* The name of an enemy. */
class cEmName
{
public:
    cEmName();
    void release();
    void init();
    void setParent(cIdObject *parent);
    void setTexManager(cTexManager *texManager);
    void drawOn();
    void drawOff();
    void resume();
    void hide();

    cIdPoly4FT *poly; /* 0x0 */
};

/* The marker at the name of an enemy: POLY_KEY_BUSYOU ... of cCockpit_EnemyGauge. */
class cEmKey
{
public:
    cEmKey();
    void release();
    void init();
    void setParent(cIdObject *parent);
    void setTexManager(cTexManager *texManager);
    void drawOn();
    void drawOff();
    void resume();
    void hide();

    cIdPoly4FT *poly; /* 0x0 */
};

/* The display above the enemies: health, name, marker. */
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
    int getNameTex(s16 nameId, TEX *tex);
    virtual void move();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    void SetEnemyGauge(cEnemyHuman *em);
    void SetEnemyName(cEnemyHuman *em);
    virtual int getPolyNum() { return 9; }
    virtual int getWorkSize() { return 544; }
    /* Hides what was not used in the previous frame. */
    void initFrame()
    {
        int i;

        for (i = barNum; i < EM_BAR_MAX; i++)
            getEmBar(i)->drawOff();
        for (i = nameNum; i < EM_NAME_MAX; i++)
            getEmName(i)->drawOff();
        for (i = keyNum; i < EM_KEY_MAX; i++)
            getEmKey(i)->drawOff();
    }
    cEmBar *getEmBar(u32 no) { return &emBar[no]; }
    cEmName *getEmName(u32 no) { return &emName[no]; }
    cEmKey *getEmKey(u32 no) { return &emKey[no]; }

    enum
    {
        POLY_BASE = 0,
        POLY_FRAME = 1,
        POLY_BAR = 2,
        POLY_NAME = 3,
        POLY_KEY_BUSYOU = 4, /* the markers, one for each bit of EM_INFO::keyFlag: a padlock */
        POLY_KEY_BOMB = 5,   /* a bomb */
        POLY_KEY_ATAT = 6,   /* a cannon */
        POLY_KEY_KIBA = 7,   /* a red sign with an exclamation mark */
        POLY_KEY_GATE = 8,   /* a running man; he lies on his side in the texture */
        POLY_MAX = 9
    };
    enum
    {
        BAR_KIND_ZAKO = 0,   /* the size of the enemy: a soldier, */
        BAR_KIND_BUSYOU = 1, /* a commander, */
        BAR_KIND_EMPL = 2,   /* a playable character */
        BAR_KIND_MAX = 3,
        NAME_TEX_MAX = 3,
        NAME_TEX_LINE = 5, /* number of names below each other in a texture */
        NAME_BOSS_TOP = 24,
        NAME_MAX = 49
    };

    PolyData poly[POLY_MAX];          /* 0x120 */
    f32 barOffsetY;                   /* 0x630: start of the work data, getWorkSize() bytes */
    f32 keyWidth;                     /* 0x634 */
    f32 keyHeight;                    /* 0x638 */
    TEX bossNameTex[NAME_TEX_MAX];    /* 0x640 */
    TEX nameTex[NAME_TEX_MAX];        /* 0x6A0 */
    VEC barColor[BAR_KIND_MAX];       /* 0x700 */
    VEC barColorFriend[BAR_KIND_MAX]; /* 0x730 */
    f32 nameWidth;                    /* 0x760 */
    f32 nameHeight;                   /* 0x764 */
    f32 distRateWork;                 /* 0x768: in units of 0.005 */
    f32 scaleMin;                     /* 0x76C */
    u8 field_0x770[0x10];             /* 0x770: not used */
    TEX frameTex[BAR_KIND_MAX];       /* 0x780 */
    VEC barXYWH[BAR_KIND_MAX];        /* 0x7E0 */
    VEC frameXYWH[BAR_KIND_MAX];      /* 0x810 */
    f32 nameOffsetY;                  /* 0x840 */
    f32 keyOffsetY;                   /* 0x844 */
    u8 field_0x848[0x8];              /* 0x848: not used */
    cEmBar emBar[EM_BAR_MAX];         /* 0x850 */
    cEmName emName[EM_NAME_MAX];      /* 0x918 */
    cEmKey emKey[EM_KEY_MAX];         /* 0x978 */
    u32 barNum;                       /* 0x9A0: number used in this frame, like the next two */
    u32 nameNum;                      /* 0x9A4 */
    u32 keyNum;                       /* 0x9A8 */
    f32 distRate;                     /* 0x9AC: how much smaller the display gets per unit of distance from the camera */
    /* size 0x9B0 */
};

/* The marker above the player: whether he can mount the horse next to him, and that the way is blocked. */
class cCockpit_Stop : public cCockpitParts
{
public:
    /* The kinds. A marker for "no" has a cross over it (backPoly). */
    enum
    {
        STOP_NONE = 0,
        STOP_UMA = 1,    /* he can mount the horse next to him: cPlCtrl::umaRideCk() */
        STOP_NO_UMA = 2, /* there is a horse, but he cannot mount it now */
        STOP_WAY = 3,    /* the arrow without the cross; never requested (GUESS: the way is free) */
        STOP_NO_WAY = 4  /* the way is blocked; has priority over all others */
    };

    cCockpit_Stop();
    virtual ~cCockpit_Stop();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    virtual void move();
    void act_PopMark();
    virtual void idle();
    void setPop(u32 kind);
    /* Returns 1 if a different marker starts. */
    int updateStop(u32 *next, const u32 *now);
    int getResouce(u32 kind, TEX **markTex, TEX **backTex, Action3 **markAction, Action3 **backAction);
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 4; }
    virtual int getWorkSize() { return 672; }

    enum
    {
        POLY_BASE = 0,
        POLY_MARK = 1,
        POLY_BACK = 2,
        POLY_3 = 3, /* not used */
        POLY_MAX = 4
    };

    cActionCtrl markCtrl;    /* 0x120 */
    cActionCtrl backCtrl;    /* 0x134 */
    PolyData poly[POLY_MAX]; /* 0x150 */
    TEX umaTex;              /* 0x390: start of the work data, getWorkSize() bytes */
    TEX wayTex;              /* 0x3B0 */
    TEX backTex;             /* 0x3D0 */
    Action3 umaAction;       /* 0x3F0 */
    Action3 noUmaAction;     /* 0x460 */
    Action3 wayAction;       /* 0x4D0 */
    Action3 noWayAction;     /* 0x540 */
    Action3 backAction;      /* 0x5B0 */
    u8 field_0x620[0x10];    /* 0x620: not used */
    cIdPoly4FT *markPoly;    /* 0x630 */
    cIdPoly4FT *backPoly;    /* 0x634 */
    TEX *nowMarkTex;         /* 0x638 */
    TEX *nowBackTex;         /* 0x63C */
    Action3 *nowMarkAction;  /* 0x640 */
    Action3 *nowBackAction;  /* 0x644 */
    u32 nowKind;             /* 0x648 */
    u32 nextKind;            /* 0x64C */
    int isKeep;              /* 0x650: 1 = the same marker as before stays */
    int isStart;             /* 0x654 */
    u32 umaKind;             /* 0x658: set in this frame: STOP_UMA or STOP_NO_UMA */
    u32 wayKind;             /* 0x65C: STOP_WAY or STOP_NO_WAY */
    /* size 0x660 */
};

extern VEC g_vLifeBar_Color_basara; /* 0x2A7260 */

#endif
