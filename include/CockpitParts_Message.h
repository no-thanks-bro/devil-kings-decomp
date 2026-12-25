#ifndef COCKPITPARTS_MESSAGE_H
#define COCKPITPARTS_MESSAGE_H

#include "types.h"
#include "cCockpitParts.h"
#include "cIdObject.h"
#include "cIdPoly4F.h"
#include "cMsgManager.h"
#include "sub_mori.h"
#include "vec.h"

class cIdPoly4FT;

class cCockpit_CharactorMessage : public cCockpitParts
{
public:
    cCockpit_CharactorMessage();
    virtual ~cCockpit_CharactorMessage();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    int getFaceTex(u32 no, TEX *tex);
    void PopMessage(u32 no);
    bool isUseVoiceEffect(const MsgPageInfo *page);
    int playTalkVoice(const MsgPageInfo *page);
    int isPlayingTalkVoice(s16 charaNo, s16 no, bool isEffect);
    void act_PopMessage();
    virtual void move();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 7; }
    virtual int getWorkSize() { return 2224; }
    void setDrawMessage(bool drawMessage_) { drawMessage = drawMessage_; }

    /* cActionCtrl::action */
    enum
    {
        ACTION_FACE_IN = 7,
        ACTION_WINDOW_IN = 8,
        ACTION_TEXT = 9,
        ACTION_TEXT_END = 10
    };
    enum
    {
        POLY_BASE = 0,
        POLY_FACE_BASE = 1,
        POLY_FACE = 2,
        POLY_NAME = 3,
        POLY_4 = 4, /* used by no image, like the next one */
        POLY_5 = 5,
        POLY_WINDOW = 6,
        POLY_MAX = 7
    };
    enum
    {
        FACE_ENEMY_TOP = 10,  /* the numbers of the faces: from here on those of the stage, below it those of the player */
        FACE_ENEMY_LAST = 14,
        VOICE_TIME_MAX = 1200 /* frames after which the text no longer waits for the end of a voice */
    };
    /* GUESS: the faces of the player and of the stage, as they are arranged in the textures; nothing fills it, and only getFaceTex() reads it, which is never called. */
    struct FACE_TEX
    {
        TEX tex;   /* 0x00 */
        VEC uv[5]; /* 0x20 */
        /* size 0x70 */
    };

    cActionCtrl actionUnused0; /* 0x120: not used, like the others of this name */
    cActionCtrl faceAction;    /* 0x134 */
    cActionCtrl moveAction;    /* 0x148 */
    cActionCtrl actionUnused1; /* 0x15C */
    cActionCtrl actionUnused2; /* 0x170 */
    cActionCtrl textAction;    /* 0x184 */
    cActionCtrl actionUnused3; /* 0x198 */
    cActionCtrl actionUnused4; /* 0x1AC */
    cActionCtrl actionUnused5; /* 0x1C0 */
    cActionCtrl windowAction;  /* 0x1D4 */
    cActionCtrl actionUnused6; /* 0x1E8 */
    cActionCtrl actionUnused7; /* 0x1FC */
    PolyData poly[POLY_MAX];   /* 0x210 */
    VEC faceRect;              /* 0x600: start of the work data, getWorkSize() bytes */
    u8 field_0x610[0x10];      /* 0x610: not used */
    VEC nameRect;              /* 0x620 */
    u8 field_0x630[0x20];      /* 0x630: not used */
    TEX plFaceTex[7];          /* 0x650 */
    Action3 faceIn;            /* 0x730 */
    Action3 field_0x7a0;       /* 0x7A0: not used */
    Action3 windowIn;          /* 0x810 */
    Action3 textIn;            /* 0x880 */
    Action3 faceMove;          /* 0x8F0 */
    u8 field_0x960[0x250];     /* 0x960: not used */
    VEC plColor;               /* 0xBB0: of the window when someone on the player's side speaks */
    VEC emColor;               /* 0xBC0 */
    TEX emFaceTex[6];          /* 0xBD0 */
    TEX plNameTex[6];          /* 0xC90 */
    TEX emNameTex[11];         /* 0xD50 */
    cIdPoly4F faceBase;        /* 0xEB0 */
    cIdPoly4FT *facePoly;      /* 0xF90 */
    cIdPoly4FT *namePoly;      /* 0xF94 */
    cIdPoly4FT *windowPoly;    /* 0xF98 */
    FACE_TEX faceTex[2];       /* 0xFA0 */
    MsgInfo *msgInfo;          /* 0x1080: 0 = no message */
    MsgType0 speaker;          /* 0x1084: the speaker of the page, or the last one if the page has none */
    s16 msgNo;                 /* 0x108A */
    s16 pageNo;                /* 0x108C */
    s16 voiceChara;            /* 0x108E: the character whose voice must end before the next page, -1 = none */
    s16 voiceNo;               /* 0x1090 */
    bool voiceEffect;          /* 0x1094 */
    int drawMessage;           /* 0x1098 */
    f32 pageTime;              /* 0x109C: frames since the last page that started a voice */
    /* size 0x10A0 */
};

class cCockpit_TacticsMessage : public cCockpitParts
{
public:
    cCockpit_TacticsMessage();
    virtual ~cCockpit_TacticsMessage();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    void PopMessage(u32 no);
    void act_PopMessage();
    virtual void move();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 3; }
    virtual int getWorkSize() { return 304; }
    void setDrawMessage(bool drawMessage_) { drawMessage = drawMessage_; }

    /* cActionCtrl::action of action. */
    enum
    {
        ACTION_TEXT = 7
    };
    enum
    {
        POLY_BASE = 0,
        POLY_BACK = 1,
        POLY_FRAME = 2,
        POLY_MAX = 3
    };
    /* MsgType::type1, by the color of the frame */
    enum KIND
    {
        KIND_BLUE = 0,
        KIND_RED = 1,
        KIND_GREY = 2
    };

    cActionCtrl popAction;   /* 0x120 */
    cActionCtrl inAction;    /* 0x134 */
    cActionCtrl outAction;   /* 0x148 */
    PolyData poly[POLY_MAX]; /* 0x160 */
    Action3 in;              /* 0x310: start of the work data, getWorkSize() bytes */
    Action3 out;             /* 0x380 */
    f32 textX;               /* 0x3F0: offset from the centre of the image */
    f32 textY;               /* 0x3F4 */
    VEC backColor;           /* 0x400 */
    VEC frameColorGrey;      /* 0x410: the frame of each KIND */
    VEC frameColorBlue;      /* 0x420 */
    VEC frameColorRed;       /* 0x430 */
    cIdPoly4FT *backPoly;    /* 0x440 */
    cIdPoly4FT *framePoly;   /* 0x444 */
    MsgInfo *msgInfo;        /* 0x448: 0 = no message */
    s16 msgNo;               /* 0x44C */
    s16 pageNo;              /* 0x44E */
    f32 textWidth;           /* 0x450 */
    int drawMessage;         /* 0x454 */
    /* size 0x460 */
};

/* An effect of the display that is restarted every few frames. */
class cActSetEffect
{
public:
    enum
    {
        REPEAT_TIME = 6
    };

    void move();
    void setEffect(u32 no, f32 *pos, u8 priority);
    void resetEffect(u32 no, f32 *pos, u8 priority);
    void endEffect();

    cActionCtrl action; /* 0x00 */
    u32 effectNo;       /* 0x14 */
    VEC pos;            /* 0x20: on the display */
    s8 priority;        /* 0x30 */
    /* size 0x40 */
};

#endif
