#ifndef COCKPITPARTS_COUNTER_H
#define COCKPITPARTS_COUNTER_H

#include "types.h"
#include "cCockpitParts.h"
#include "cEnemyHuman.h"
#include "cIdObject.h"
#include "cPl.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

struct BlurWork;
class cCockpit;
class cIdPoly4FT;

/* One of the afterimages in the trail of a number. */
struct BlurWork
{
    VEC xywh; /* 0x00: as in PolyData */
    f32 rot;  /* 0x10: around z */
    /* size 0x20 */
};

/* The combo counter: number of hits in the current combo of the player. */
class cCockpit_ComboCounter : public cCockpitParts
{
public:
    cCockpit_ComboCounter();
    virtual ~cCockpit_ComboCounter();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void initCallEffectFlag();
    void release();
    virtual void move();
    int act_FrameIn();
    int act_FrameOut();
    int act_Flip();
    void act_FlipFlash();
    void act_FlipEffect();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 2; }
    virtual int getWorkSize() { return 656; }

    /* cActionCtrl::action of the counter. */
    enum
    {
        ACTION_FRAME_IN = 7,
        ACTION_FRAME_OUT = 8
    };
    enum
    {
        EFFECT_500 = 4, /* index of isEffectCalled; below it 100, 200, 300 and 400 hits */
        EFFECT_MAX = 10,
        NUMBER_POLY_MAX = 5
    };
    enum
    {
        POLY_BASE = 0,
        POLY_LABEL = 1, /* the text "Hits" beside the number */
        POLY_MAX = 2
    };

    cActionCtrl frameInAction;   /* 0x120 */
    cActionCtrl frameOutAction;  /* 0x134 */
    cActionCtrl flipAction;      /* 0x148: the number changes */
    cActionCtrl flipLabelAction; /* 0x15C */
    cActionCtrl flashAction;     /* 0x170: a second number in front of the first at 100, 200, 300, 400 and every 500 hits */
    cActionCtrl effectAction;    /* 0x184 */
    PolyData poly[POLY_MAX];     /* 0x1A0 */
    TEX numberTex;               /* 0x2C0: start of the work data, getWorkSize() bytes */
    Action3 frameIn;             /* 0x2E0 */
    Action3 frameOut;            /* 0x350 */
    Action3 flip;                /* 0x3C0: width and height in percent */
    Action3 flipLabel;           /* 0x430 */
    VEC numberColor;             /* 0x4A0 */
    VEC labelColor;              /* 0x4B0 */
    f32 numberScaleX;            /* 0x4C0 */
    f32 numberScaleY;            /* 0x4C4 */
    f32 numberX;                 /* 0x4C8 */
    f32 numberY;                 /* 0x4CC */
    f32 numberSpace;             /* 0x4D0 */
    Action3 flash;               /* 0x4E0 */
    int isEffectCalled[EFFECT_MAX]; /* 0x550 */
    f32 scaleX;                  /* 0x578: of the number in this frame */
    f32 scaleY;                  /* 0x57C */
    VEC color;                   /* 0x580 */
    u32 lastCombo;               /* 0x590: the combo that is shown while the counter disappears */
    f32 flashScaleX;             /* 0x594 */
    f32 flashScaleY;             /* 0x598 */
    VEC flashColor;              /* 0x5A0 */
    u32 flashCombo;              /* 0x5B0 */
    cDrawNumber number;          /* 0x5B4 */
    cDrawNumber flashNumber;     /* 0x60C */
    cIdPoly4FT *labelPoly;       /* 0x664 */
    /* size 0x670 */
};

/* The number of enemies that the player has defeated. */
class cCockpit_KillCounter : public cCockpitParts
{
public:
    cCockpit_KillCounter();
    virtual ~cCockpit_KillCounter();
    void init();
    virtual void setUpdateFlag();
    virtual void setPolyDefault();
    void release();
    virtual void move();
    void act_Flip();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 2; }
    virtual int getWorkSize() { return 608; }

    enum
    {
        NUMBER_POLY_MAX = 5,
        NUMBER_PRIORITY = 10,
        KILL_MAX = 99999,
        EFFECT_FLIP = 976
    };
    enum
    {
        POLY_BASE = 0,
        POLY_LABEL = 1, /* the text "Slain" beside the number */
        POLY_MAX = 2
    };

    cActionCtrl flipAction;      /* 0x120: the number changes */
    cActionCtrl flipLabelAction; /* 0x134 */
    Action3 *nowFlip;            /* 0x148: flip or flip100 */
    Action3 *nowFlipLabel;       /* 0x14C */
    int isFlip100;               /* 0x150: the number shown is kill100 */
    PolyData poly[POLY_MAX];     /* 0x160 */
    TEX numberTex;               /* 0x280: start of the work data, getWorkSize() bytes */
    Action3 flip;                /* 0x2A0: width and height in percent */
    Action3 flipLabel;           /* 0x310 */
    Action3 flip100;             /* 0x380: used instead of flip when another hundred is reached */
    Action3 flipLabel100;        /* 0x3F0 */
    VEC numberColor;             /* 0x460 */
    VEC labelColor;              /* 0x470 */
    f32 numberScaleX;            /* 0x480 */
    f32 numberScaleY;            /* 0x484 */
    f32 numberX;                 /* 0x488 */
    f32 numberY;                 /* 0x48C */
    f32 numberSpace;             /* 0x490 */
    f32 oddOffsetY;              /* 0x494: vertical offset of every second digit */
    ShakeParam shakeParam;       /* 0x4A0 */
    f32 scaleX;                  /* 0x4E0: of the number in this frame */
    f32 scaleY;                  /* 0x4E4 */
    VEC color;                   /* 0x4F0 */
    u32 kill100;                 /* 0x500: the kills rounded down to a multiple of 100 */
    cDrawNumber number;          /* 0x504 */
    cIdPoly4FT *labelPoly;       /* 0x55C */
    cShake shake[NUMBER_POLY_MAX]; /* 0x560 */
    cShake labelShake;           /* 0x7E0 */
    int isShake[NUMBER_POLY_MAX]; /* 0x860 */
    int isLabelShake;            /* 0x874 */
    /* size 0x880 */
};

/* The number of items found; appears with the image of a treasure box at the player. */
class cCockpit_ItemCounter : public cCockpitParts
{
public:
    cCockpit_ItemCounter();
    virtual ~cCockpit_ItemCounter();
    virtual void setUpdateFlag();
    virtual void setPolyDefault();
    void init();
    void act_NumberUVUpdate();
    void showNumbers(int count);
    void hideNumbers();
    void release();
    virtual void move();
    void move_Item();
    void move_Number();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void update();
    virtual void *getPolyDataPtr() { return poly; }
    virtual void *getWorkDataPtr() { return &tex0; }
    virtual int getPolyNum() { return 6; }
    virtual int getWorkSize() { return 416; }
    int getItemCount_now() { return pPl->nowGetItemNum + pPl->nowGetItemRareNum; }
    int getItemCount_pre() { return pPl->preGetItemNum + pPl->preGetItemRareNum; }

    /* cActionCtrl::action of the item; the number has numberAction. */
    enum
    {
        ACTION_ITEM_START = 7,
        ACTION_ITEM_FLASH = 8,
        ACTION_ITEM_WAIT = 9,
        ACTION_ITEM_OUT = 10
    };
    enum
    {
        EFFECT_ITEM = 262
    };
    enum
    {
        POLY_BASE = 0,
        POLY_ITEM = 1, /* a treasure box and the words "Treasure Box" */
        POLY_ITEM_SUB = 2, /* a yellow copy in front of it, only seen while it flashes */
        POLY_NUMBER10 = 3,
        POLY_NUMBER1 = 4,
        POLY_LABEL = 5, /* GUESS: the name; the file has the digits 0 to 4 there with alpha 0, so it is never seen */
        POLY_MAX = 6
    };
    /* The animation of the number when it changes: to rect1 and back to rect0. */
    struct FLIP
    {
        f32 inTime;   /* 0x00 */
        f32 waitTime; /* 0x04 */
        f32 outTime;  /* 0x08 */
        VEC rect0;    /* 0x10 */
        VEC rect1;    /* 0x20 */
        VEC rgba0;    /* 0x30 */
        VEC rgba1;    /* 0x40 */
    };

    cActionCtrl numberAction;   /* 0x120 */
    cIdPoly4FT *itemPoly;       /* 0x134 */
    cIdPoly4FT *itemSubPoly;    /* 0x138 */
    cIdPoly4FT *number10Poly;   /* 0x13C */
    cIdPoly4FT *number1Poly;    /* 0x140 */
    cIdPoly4FT *labelPoly;      /* 0x144 */
    PolyData poly[POLY_MAX];    /* 0x150 */
    TEX tex0;                   /* 0x4B0: start of the work data, getWorkSize() bytes; the digits 0 to 4 */
    TEX tex5;                   /* 0x4D0: the digits 5 to 9 */
    f32 flipHeight;             /* 0x4F0: added to the height of a digit that changes */
    u8 field_0x4f4[0xFC];       /* 0x4F4: not used */
    u8 flashInTime;             /* 0x5F0 */
    u8 flashOutTime;            /* 0x5F1 */
    f32 numberStep;             /* 0x5F4: distance between two digits */
    f32 numberStepFlip;         /* 0x5F8: the same for rect1 */
    FLIP flip;                  /* 0x600 */
    VEC itemColor;              /* 0x650: the initial colours in poly */
    VEC itemSubColor;           /* 0x660 */
    VEC number10Rect;           /* 0x670 */
    VEC number1Rect;            /* 0x680 */
    int itemCount;              /* 0x690 */
    int preItemCount;           /* 0x694 */
    /* size 0x6A0 */
};

/* The item that the player has just picked up. */
class cCockpit_GetItem : public cCockpitParts
{
public:
    cCockpit_GetItem();
    virtual ~cCockpit_GetItem();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    virtual void move();
    void act_GetItem();
    virtual void idle();
    void setPop(s16 no);
    /* The images and the animation of item no. Returns 0 if there is no such item. */
    int setItemResouce(s16 no, TEX **icon, TEX **text, Action3 **iconAct, Action3 **textAct, f32 *iconRot, f32 *textRot);
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 3; }
    virtual int getWorkSize() { return 1360; }

    enum
    {
        POLY_BASE = 0,
        POLY_ICON = 1, /* what the item refills, in words: "Health", "Fury Drive" or "Health & Fury Drive" */
        POLY_TEXT = 2, /* the size, "Small" or "Large"; not seen for the item that refills both */
        POLY_MAX = 3
    };
    enum
    {
        ICON_MAX = 3,
        TEXT_MAX = 2
    };
    struct ITEM_ACTION
    {
        Action3 icon;
        Action3 text[TEXT_MAX];
    };
    struct ITEM_ROT
    {
        f32 icon;
        f32 text[TEXT_MAX];
    };

    cActionCtrl iconAction;       /* 0x120 */
    cActionCtrl textAction;       /* 0x134 */
    PolyData poly[POLY_MAX];      /* 0x150 */
    TEX iconTex[ICON_MAX];        /* 0x300: start of the work data, getWorkSize() bytes */
    TEX field_0x360;              /* 0x360: not used */
    TEX textTex[TEXT_MAX];        /* 0x380 */
    ITEM_ACTION itemAction[ICON_MAX]; /* 0x3C0 */
    Action3 field_0x7b0;          /* 0x7B0: not used */
    ITEM_ROT itemRot[ICON_MAX];   /* 0x820 */
    u8 field_0x844[0xC];          /* 0x844: not used */
    cIdPoly4FT *iconPoly;         /* 0x850 */
    cIdPoly4FT *textPoly;         /* 0x854 */
    s16 itemNo;                   /* 0x858 */
    VEC pos;                      /* 0x860: of the player on the display */
    int isPop;                    /* 0x870 */
    /* size 0x880 */
};

/* The clock for the effect of an item; it blinks and ticks in the last 30 seconds. */
class cCockpit_ItemTimer : public cCockpitParts
{
public:
    cCockpit_ItemTimer();
    virtual ~cCockpit_ItemTimer();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    virtual void move();
    virtual void idle();
    void setTimer(f32 seconds);
    int isSetTimer();
    int isEndTimer();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 3; }
    virtual int getWorkSize() { return 160; }

    enum
    {
        HURRY_SECOND = 30,  /* number of seconds before the end in which it blinks and ticks */
        TICK_INTERVAL = 30, /* frames */
        SE_TICK = 35,
        NUMBER_TEX = 6,
        NUMBER_POLY_MAX = 2, /* digits of each number */
        NUMBER_WIDTH = 20,
        NUMBER_HEIGHT = 32,
        NUMBER_PRIORITY = 10
    };
    enum
    {
        POLY_BASE = 0,
        POLY_MARK0 = 1, /* the marks for minutes and seconds behind the numbers */
        POLY_MARK1 = 2,
        POLY_MAX = 3
    };

    PolyData poly[POLY_MAX];       /* 0x120 */
    VEC waitRect;                  /* 0x2D0: start of the work data, getWorkSize() bytes */
    VEC waitColor;                 /* 0x2E0 */
    ActionPeace hurryStart;        /* 0x2F0 */
    ActionPeace hurryWait;         /* 0x310 */
    ActionPeace hurryEnd;          /* 0x330 */
    f32 hurryStartTime;            /* 0x350 */
    f32 hurryWaitTime;             /* 0x354 */
    f32 hurryEndTime;              /* 0x358 */
    f32 field_0x35c;               /* 0x35C: not used */
    f32 minuteX;                   /* 0x360 */
    f32 secondX;                   /* 0x364 */
    f32 centisecondX;              /* 0x368 */
    f32 numberSpace;               /* 0x36C */
    cActionCtrl hurryAction;       /* 0x370 */
    int isSet;                     /* 0x384 */
    f32 time;                      /* 0x388: seconds */
    u32 startFrame;                /* 0x38C: frame count of the room at the start */
    cIdPoly4FT *mark0Poly;         /* 0x390 */
    cIdPoly4FT *mark1Poly;         /* 0x394 */
    cDrawNumber minuteNumber;      /* 0x398 */
    cDrawNumber secondNumber;      /* 0x3F0 */
    cDrawNumber centisecondNumber; /* 0x448 */
    /* size 0x4A0 */
};

/* The seconds that a room shows when the player must hold out or hurry. */
class cCockpit_EventTimer : public cCockpitParts
{
public:
    cCockpit_EventTimer();
    virtual ~cCockpit_EventTimer();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    virtual void move();
    virtual void idle();
    void setTimer(f32 seconds);
    void endTimer();
    int isSetTimer();
    int isEndTimer();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 1; }
    virtual int getWorkSize() { return 272; }

    enum
    {
        HURRY_SECOND = 60,  /* number of seconds before the end in which it blinks and ticks */
        TICK_INTERVAL = 30, /* frames */
        SE_TICK = 35,
        NUMBER_TEX = 6,
        NUMBER_POLY_MAX = 1, /* each digit is a separate number */
        NUMBER_PRIORITY = 10
    };

    PolyData polyData;        /* 0x120 */
    ActionPeace waitAct;      /* 0x1B0: GUESS: the name, as in cCockpit_ItemTimer; the file has a size and a colour there, no function uses it. Start of the work data, getWorkSize() bytes */
    ActionPeace hurryStart;   /* 0x1D0: the colour in the last minute */
    ActionPeace hurryWait;    /* 0x1F0 */
    ActionPeace hurryEnd;     /* 0x210 */
    f32 hurryStartTime;       /* 0x230 */
    f32 hurryWaitTime;        /* 0x234 */
    f32 hurryEndTime;         /* 0x238 */
    f32 field_0x23c;          /* 0x23C: padding */
    ActionPeace flipStart;    /* 0x240: the size at each new second */
    ActionPeace flipWait;     /* 0x260 */
    ActionPeace flipEnd;      /* 0x280 */
    f32 flipStartTime;        /* 0x2A0 */
    f32 flipWaitTime;         /* 0x2A4 */
    f32 flipEndTime;          /* 0x2A8 */
    f32 field_0x2ac;          /* 0x2AC: not used */
    f32 numberWidth;          /* 0x2B0 */
    f32 numberHeight;         /* 0x2B4 */
    u8 field_0x2b8[0x8];      /* 0x2B8: not used */
    int isSet;                /* 0x2C0 */
    f32 time;                 /* 0x2C4: seconds */
    u32 startFrame;           /* 0x2C8: frame count of the room at the start */
    cDrawNumber number10;     /* 0x2CC */
    cDrawNumber number1;      /* 0x324 */
    cActionCtrl hurryAction;  /* 0x37C */
    cActionCtrl flipAction;   /* 0x390 */
    ActionPeace flipAct;      /* 0x3B0 */
    ActionPeace hurryAct;     /* 0x3D0 */
    /* size 0x3F0 */
};

/* Experience that was just gained: a number that flies to the total. */
class cExpPacket : public cActionCtrl, public cDrawNumber
{
public:
    cExpPacket();
    ~cExpPacket();
    void set(s16 exp, int priority, Action3 *action);
    /* Returns the experience when the number has arrived, otherwise 0. */
    int move();
    int getUse() { return isUse; }

    int isUse;          /* 0x6C */
    s16 exp;            /* 0x70 */
    int priority;       /* 0x74 */
    Action3 *packetAct; /* 0x78 */
    /* size 0x7C */
};

/* The experience gained by the player in this battle. */
class cCockpit_ExpCounter : public cCockpitParts
{
public:
    cCockpit_ExpCounter();
    virtual ~cCockpit_ExpCounter();
    int setExp(u32 exp);
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    void move_main();
    virtual void move();
    void act_Flip();
    void act_ExpPacket();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 5; }
    virtual int getWorkSize() { return 1248; }

    enum
    {
        PACKET_MAX = 6,
        PACKET100_MAX = 4,
        NUMBER_POLY_MAX = 6,
        PACKET_POLY_MAX = 2, /* digits of a packet */
        PACKET100_POLY_MAX = 4,
        NUMBER_PRIORITY = 10
    };
    enum
    {
        POLY_BASE = 0,
        POLY_LABEL = 1, /* the text "exp" beside the number */
        POLY_MAX = 5
    };

    cActionCtrl flipAction;     /* 0x120: the number changes */
    PolyData poly[POLY_MAX];    /* 0x140 */
    TEX numberTex;              /* 0x410: start of the work data, getWorkSize() bytes */
    u8 field_0x430[0x150];      /* 0x430: not used */
    Action3 flip;               /* 0x580: width and height in percent */
    u8 field_0x5f0[0xE0];       /* 0x5F0: not used */
    VEC numberColor;            /* 0x6D0 */
    u8 field_0x6e0[0x10];       /* 0x6E0: not used */
    f32 numberScaleX;           /* 0x6F0 */
    f32 numberScaleY;           /* 0x6F4 */
    u8 field_0x6f8[0x10C];      /* 0x6F8: not used */
    f32 packetInterval;         /* 0x804: frames from one packet to the next */
    f32 packet100Interval;      /* 0x808 */
    int packetPriority;         /* 0x80C */
    Action3 packetAct;          /* 0x810 */
    Action3 packet100Act;       /* 0x880 */
    f32 scaleX;                 /* 0x8F0: of the number in this frame */
    f32 scaleY;                 /* 0x8F4 */
    VEC baseColor;              /* 0x900 */
    VEC color;                  /* 0x910 */
    u32 exp;                    /* 0x920: the value shown */
    int isPacketSet;            /* 0x924: a packet was set in this frame */
    cDrawNumber number;         /* 0x928 */
    cIdPoly4FT *labelPoly;      /* 0x980 */
    f32 packetTime;             /* 0x984: frames since the last packet */
    f32 packet100Time;          /* 0x988 */
    cQue packetQue;             /* 0x98C */
    cQue packet100Que;          /* 0xB94: experience of 100 and more */
    cExpPacket packet[PACKET_MAX];       /* 0xD9C */
    cExpPacket packet100[PACKET100_MAX]; /* 0x1084 */
    /* size 0x1280 */
};

/* An image appears; later its size follows a curve until it is gone. */
struct COMBO_ACTION
{
    Action3 in;         /* 0x00 */
    Hermite3Data curve; /* 0x70 */
    f32 curveTime;      /* 0xB0 */
    /* size 0xC0 */
};

/* The image that praises a combo of 100, 200, 300 or 400 hits: "Double!", "Triple!", "Quadruple!" or "Master!!". */
class cComboEffectItem
{
public:
    cComboEffectItem();
    ~cComboEffectItem();
    void init(cIdObject *parent, cCockpit *pCockpit, cTexManager *texManager);
    void release();
    void start(u32 rank);
    /* The move functions return 0 when their animation has ended. */
    void move();
    int move_SlashLine();
    int move_Combo1();
    int move_ComboEffect();
    int move_ComboHitEffect();
    int move_Inmortal_start();
    int move_Inmortal_end();
    int move_Inmortal_move();
    int move_Inmortal_eff();
    int move_Inmortal();
    int move_Combo2();
    void end();
    void update();
    void setUpdateFlag();
    void show();
    void hide();
    void drawOn();
    void drawOff();
    /* Moves the whole trail to the current position of the image. */
    void resetBlur(f32 *xywh, f32 rot, u32 time)
    {
        BlurWork work;

        blurTime = time;
        copyVec(work.xywh, xywh);
        work.rot = rot;
        blur.fill(work);
    }
    int isMoving() { return action.getAction() != cActionCtrl::ACTION_END; }

    enum
    {
        RANK_MAX = 4,
        TRAIL_MAX = 3
    };
    /* cActionCtrl::action */
    enum
    {
        ACTION_COMBO1 = 8,     /* the image appears */
        ACTION_COMBO_HIT = 9,  /* flashes at every hit until the rank changes */
        ACTION_COMBO2 = 10     /* disappears */
    };
    enum INMORTAL
    {
        INMORTAL_START = 11,
        INMORTAL_MOVE = 12,
        INMORTAL_EFF = 13, /* flashes */
        INMORTAL_END = 14,
        INMORTAL_NONE = 15
    };
    enum
    {
        SE_COMBO100 = 40,
        SE_COMBO200 = 42,
        SE_COMBO300 = 44,
        SE_COMBO400 = 46,
        SE_INMORTAL = 48
    };

    cIdObject *parent;                 /* 0x000 */
    cCockpit *pCockpit;                /* 0x004 */
    cTexManager *texManager;           /* 0x008 */
    u32 rank;                          /* 0x00C: cEmCtrl::comboRank */
    cActionCtrl action;                /* 0x010 */
    cActionCtrl slashAction;           /* 0x024 */
    cActionCtrl comboAction;           /* 0x038 */
    cActionCtrl effectAction;          /* 0x04C */
    cActionCtrl inmortalAction;        /* 0x060 */
    PolyData *slashDefault;            /* 0x074 */
    PolyData *comboDefault;            /* 0x078 */
    PolyData *inmortalDefault;         /* 0x07C */
    PolyData slashData;                /* 0x080: a line behind the image */
    PolyData comboData;                /* 0x110 */
    PolyData effectData;               /* 0x1A0: a bright copy of the image */
    PolyData inmortalData;             /* 0x230: at 400 hits, while the player has PLFLG_DEVIL */
    Action3 *slashAct;                 /* 0x2C0 */
    COMBO_ACTION *comboAct;            /* 0x2C4 */
    Action3 *effectAct;                /* 0x2C8 */
    Action3 *hitEffectAct;             /* 0x2CC */
    Action3 *inmortalStartAct;         /* 0x2D0 */
    Action3 *inmortalEndAct;           /* 0x2D4 */
    Action3 *inmortalEffAct;           /* 0x2D8 */
    Action3 *inmortalMoveAct;          /* 0x2DC */
    cIdPoly4FT *slashPoly;             /* 0x2E0 */
    cIdPoly4FT *comboPoly;             /* 0x2E4 */
    cIdPoly4FT *effectPoly;            /* 0x2E8 */
    cIdPoly4FT *trailPoly[TRAIL_MAX];  /* 0x2EC */
    cIdPoly4FT *inmortalPoly;          /* 0x2F8 */
    cRingBuffer<BlurWork> blur;        /* 0x2FC */
    u32 blurTime;                      /* 0x30C */
    u32 inmortalState;                 /* 0x310: INMORTAL */
    /* size 0x320 */
};

/* The images for 100, 200, 300 and 400 hits. */
class cCockpit_ComboEffect : public cCockpitParts
{
public:
    cCockpit_ComboEffect();
    virtual ~cCockpit_ComboEffect();
    void init();
    virtual void setUpdateFlag();
    virtual void setPolyDefault();
    void setActionDefault();
    void release();
    virtual void move();
    virtual void idle();
    void startComboEffect(u32 rank);
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 0; }
    virtual int getWorkSize() { return 1; }

    u8 polyData;                                   /* 0x120: not used, nothing is read from the file */
    u8 workData;                                   /* 0x121 */
    cComboEffectItem item[cComboEffectItem::RANK_MAX]; /* 0x130 */
    /* size 0xDB0 */
};

#endif
