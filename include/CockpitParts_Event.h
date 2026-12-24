#ifndef COCKPITPARTS_EVENT_H
#define COCKPITPARTS_EVENT_H

#include "cIdObject.h"
#include "types.h"
#include "cCockpitParts.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4FT;

/* Which way the two halves of the picture come in at a door (GUESS: the names; only the places and the times differ). */
enum DoorEventType
{
    DOOR_EVENT_0 = 0,
    DOOR_EVENT_1 = 1,
    DOOR_EVENT_JOIN = 2, /* the halves touch each other in the middle and shake as one */
    DOOR_EVENT_SWAP = 3  /* the right half comes first */
};

enum EventType
{
    EVENT_BOSS_APPEAR = 0,
    EVENT_PLAYER_WIN = 1,
    EVENT_PLAYER_LOSE = 2,
    EVENT_BOSS_ESCAPE = 3
};

/* The places of the textures in cIdStrManager. */
enum
{
    STR_TEX_EVENT_BG = 6,
    STR_TEX_EVENT = 7, /* also what stands in the black bars */
    STR_TEX_EVENT_NAME = 8,
    STR_TEX_MISSION = 9,
    STR_TEX_DOOR = 10
};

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
    void setTimer(f32);
    int isSetTimer();
    int isEndTimer();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 3; }
    virtual int getWorkSize() { return 160; }

    PolyData field_0x120;    /* 0x120 */
    PolyData field_0x1b0;    /* 0x1B0 */
    PolyData field_0x240;    /* 0x240 */
    VEC workDataPtr;         /* 0x2D0 ? */
    VEC field_0x2e0;         /* 0x2E0 ? */
    ActionPeace field_0x2f0; /* 0x2F0 */
    ActionPeace field_0x310; /* 0x310 */
    ActionPeace field_0x330; /* 0x330 */
    VEC field_0x350;         /* 0x350 ? */
    f32 field_0x360;         /* 0x360 ? */
    f32 field_0x364;         /* 0x364 ? */
    f32 field_0x368;         /* 0x368 ? */
    f32 field_0x36c;         /* 0x36C ? */
    u8 field_0x370[0x14];    /* 0x370 */
    int field_0x384;         /* 0x384 */
    f32 field_0x388;         /* 0x388 */
    int field_0x38c;         /* 0x38C */
    cIdPoly4FT *field_0x390; /* 0x390 */
    cIdPoly4FT *field_0x394; /* 0x394 */
    cDrawNumber field_0x398; /* 0x398 */
    cDrawNumber field_0x3f0; /* 0x3F0 */
    cDrawNumber field_0x448; /* 0x448 */
    /* size 0x4A0 or more */
};

/* The clock that a room shows when the player must hold out or hurry. */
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

    PolyData field_0x120;    /* 0x120 */
    u8 field_0x1b0[0x20];    /* 0x1B0 */
    ActionPeace field_0x1d0; /* 0x1D0 */
    ActionPeace field_0x1f0; /* 0x1F0 */
    ActionPeace field_0x210; /* 0x210 */
    VEC field_0x230;         /* 0x230 ? */
    ActionPeace field_0x240; /* 0x240 */
    ActionPeace field_0x260; /* 0x260 */
    ActionPeace field_0x280; /* 0x280 */
    VEC field_0x2a0;         /* 0x2A0 ? */
    f32 field_0x2b0;         /* 0x2B0 ? */
    f32 field_0x2b4;         /* 0x2B4 ? */
    u8 field_0x2b8[0x8];     /* 0x2B8 */
    int field_0x2c0;         /* 0x2C0 */
    f32 field_0x2c4;         /* 0x2C4 */
    int field_0x2c8;         /* 0x2C8 */
    cDrawNumber field_0x2cc; /* 0x2CC */
    cDrawNumber field_0x324; /* 0x324 */
    u8 field_0x37c[0x34];    /* 0x37C */
    ActionPeace field_0x3b0; /* 0x3B0 */
    ActionPeace field_0x3d0; /* 0x3D0 */
    /* size 0x3F0 or more */
};

/* What a part does with a texture that it needs only now and then. */
class cActionTex : public cActionCtrl
{
public:
    cActionTex()
    {
        isStarted = 0;
        isEndInit = 0;
    }

    int isStarted; /* 0x14 */
    int isEndInit; /* 0x18: the texture is there */
    /* size 0x1C */
};

/* The black bars of a scene, the name of the battle and the black picture between two scenes. */
class cCockpit_CinemaScope : public cCockpitParts
{
public:
    cCockpit_CinemaScope();
    virtual ~cCockpit_CinemaScope();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    int loadAsync_EvTex();
    int loadAsync_EvNameTex();
    void act_EvName();
    void act_CinemaScope();
    void act_CinemaScopeEv();
    void act_BlackOut();
    virtual void move();
    void move_BlackOut();
    /* data: the texture. The functions ..._init() and ...ON() return 0 when it is not the time for them. */
    int EvName_init(void *data, u32 fileNo);
    int EvName_isEndInit();
    int EvNameON();
    void EvNameOFF();
    int EvName_isEnd();
    int EvName_isInitOK();
    void CinemaScopeON();
    void CinemaScopeOFF();
    int CinemaScopeEv_init(u32 no);
    int CinemaScopeEv2_init(void *data, u32 fileNo);
    int CinemaScopeEv_isEndInit();
    int CinemaScopeEvON();
    void CinemaScopeEvOFF();
    int CinemaScopeEv_isEnd();
    int CinemaScopeEv_isInitOK();
    void CinemaScopeEnd_ALL();
    void BlackOutIN(f32 time);
    void BlackOutOUT(f32 time);
    void WhiteOutIN(f32 time);
    void WhiteOutOUT(f32 time);
    void setPriority_BlackOut(u8 priority);
    void resumePriority_BlackOut();
    virtual void idle();
    virtual void show();
    virtual void hide();
    void showCurtain();
    void hideCurtain();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    void update_BlackOut();
    virtual int getPolyNum() { return 8; }
    virtual int getWorkSize() { return 304; }
    void showBlackCurtain() { blackCurtain->DrawOn(); }
    void hideBlackCurtain() { blackCurtain->DrawOff(); }
    void PopMessage(u32 no)
    {
        msgNo = no;
        isMsg = 1;
    }
    void SetFlgUseOtherTex(bool a) { flgUseOtherTex = a; }

    /* cActionCtrl::action of the three with a texture. */
    enum
    {
        ACTION_LOAD = 7,
        ACTION_FINISH = 10
    };
    enum
    {
        POLY_BASE = 0,
        POLY_TOP = 1, /* the black bars */
        POLY_BOTTOM = 2,
        POLY_CURTAIN = 3, /* covers the screen */
        POLY_EDGE0 = 4,   /* GUESS: the edges of the curtain */
        POLY_EDGE1 = 5,
        POLY_EDGE2 = 6,
        POLY_EDGE3 = 7,
        POLY_MAX = 8
    };

    cActionTex scopeAction;       /* 0x120 */
    cActionTex evAction;          /* 0x13C: the picture in the bars */
    cActionTex evNameAction;      /* 0x158 */
    cActionCtrl blackOutAction;   /* 0x174 */
    PolyData poly[POLY_MAX];      /* 0x190 */
    Action3 blackOutIn;           /* 0x610: from here on the work data, getWorkSize() bytes */
    Action3 blackOutOut;          /* 0x680 */
    u8 field_0x6f0[0x10];         /* 0x6F0 */
    VEC evNameRect[2];            /* 0x700: the two lines */
    u8 field_0x720[0x20];         /* 0x720 */
    cIdPoly4F *topPoly;           /* 0x740 */
    cIdPoly4F *bottomPoly;        /* 0x744 */
    cLoadAsync evLoad;            /* 0x748: loads nothing any more, like evNameLoad */
    void *evTex;                  /* 0x760 */
    u32 evTexFileNo;              /* 0x764 */
    int flgUseOtherTex;           /* 0x768 */
    cLoadAsync evNameLoad;        /* 0x76C */
    void *evNameTex;              /* 0x784 */
    u32 evNameTexFileNo;          /* 0x788 */
    int isEvNameDrawn;            /* 0x78C */
    cIdPoly4F *curtainPoly;       /* 0x790 */
    cIdPoly4FT *edgePoly0;        /* 0x794 */
    cIdPoly4FT *edgePoly1;        /* 0x798 */
    cIdPoly4FT *edgePoly2;        /* 0x79C */
    cIdPoly4FT *edgePoly3;        /* 0x7A0 */
    Action3 *blackOut;            /* 0x7A4: blackOutIn or blackOutOut */
    cIdPoly4FT *blackCurtain;     /* 0x7A8: another one behind the bars */
    f32 blackOutTime;             /* 0x7AC */
    VEC whiteOutColor;            /* 0x7B0 */
    int isBlackOutEnd;            /* 0x7C0: the curtain goes when the action is over */
    u16 msgNo;                    /* 0x7C4 */
    int isMsg;                    /* 0x7C8 */
    /* size 0x7D0 */
};

class cCockpit_Event : public cCockpitParts
{
public:
    cCockpit_Event();
    virtual ~cCockpit_Event();
    void init();
    virtual void setPolyDefault();
    void release();
    virtual void move();
    int move_start();
    int move_loadTex0();
    int move_loadTex1();
    int move_init();
    int move_run();
    int move_end();
    virtual void idle();
    int move_run_boss();
    int move_run_win();
    int move_run_lose();
    int move_run_esc();
    virtual void show();
    virtual void hide();
    virtual void update();
    int setEvent();
    int initEvent(EventType type, u32 no);
    void endEvent();
    int isEndEvent();
    int isEndInit();
    int isInitOK();
    virtual void *getPolyDataPtr() { return &polyData; }
    virtual void *getWorkDataPtr() { return &workData; }
    void *getPolyDataPtr_win() { return &polyDataWin; }
    void *getWorkDataPtr_win() { return &workDataWin; }
    void *getPolyDataPtr_lose() { return &polyDataLose; }
    void *getWorkDataPtr_lose() { return &workDataLose; }
    void *getPolyDataPtr_esc() { return &polyDataEsc; }
    void *getWorkDataPtr_esc() { return &workDataEsc; }
    virtual void setUpdateFlag() {}
    virtual int getPolyNum() { return 0; }
    virtual int getWorkSize() { return 1; }
    int getPolyNum_win() { return 0; }
    int getWorkSize_win() { return 1; }
    int getPolyNum_lose() { return 0; }
    int getWorkSize_lose() { return 1; }
    int getPolyNum_esc() { return 0; }
    int getWorkSize_esc() { return 1; }

    /* What it does, cActionCtrl::action. */
    enum
    {
        ACTION_LOAD_TEX0 = 7,
        ACTION_LOAD_TEX1 = 8,
        ACTION_INIT = 9,
        ACTION_READY = 10,
        ACTION_FINISH = 11
    };
    enum
    {
        FILE_NONE = -1
    };
    /* Nothing is read from a file for this part: the looks are in global_SettingEventData(). */
    struct NO_DATA
    {
    };

    NO_DATA polyDataWin;  /* 0x120 */
    NO_DATA workDataWin;  /* 0x121 */
    NO_DATA polyDataLose; /* 0x122 */
    NO_DATA workDataLose; /* 0x123 */
    NO_DATA polyData;     /* 0x124 */
    NO_DATA workData;     /* 0x125 */
    NO_DATA polyDataEsc;  /* 0x126 */
    NO_DATA workDataEsc;  /* 0x127 */
    cLoadAsync bgLoad;    /* 0x128 */
    cLoadAsync texLoad;   /* 0x140 */
    cShake shake;         /* 0x160 */
    int bgFileNo;         /* 0x1E0 */
    int texFileNo;        /* 0x1E4 */
    int eventType;        /* 0x1E8: EventType */
    int eventNo;          /* 0x1EC */
    int endInit;          /* 0x1F0 */
    int isEndRequest;     /* 0x1F4 */
    int field_0x1f8;      /* 0x1F8 */
    /* size 0x200 */
};

/* The task that the player gets in the middle of a battle. */
class cCockpit_MissionPanel : public cCockpitParts
{
public:
    cCockpit_MissionPanel();
    virtual ~cCockpit_MissionPanel();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    int loadAsync_Tex();
    void move_Panel(ActionPeace *out);
    void move_START();
    void act_MissionPanel();
    virtual void move();
    int MissionPanel_init(void *data, u32 fileNo);
    int MissionPanel_isEndInit();
    int MissionPanelON();
    void MissionPanelOFF();
    int MissionPanel_isEnd();
    int MissionPanel_isInitOK();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 3; }
    virtual int getWorkSize() { return 336; }

    /* What it does, cActionCtrl::action. */
    enum
    {
        ACTION_LOAD = 7,
        ACTION_READY = 9,
        ACTION_FINISH = 10
    };
    enum
    {
        POLY_BASE = 0,
        POLY_START = 1, /* the sign that a button goes on, blinks */
        POLY_BACK = 2,
        POLY_MAX = 3
    };
    /* The effects that are hidden as long as the panel is shown. */
    enum
    {
        EFFECT_0 = 1195,
        EFFECT_1 = 1197,
        EFFECT_2 = 1194,
        EFFECT_3 = 1196
    };

    PolyData poly[POLY_MAX]; /* 0x120 */
    Action3 panel;           /* 0x2D0: from here on the work data, getWorkSize() bytes */
    Action3 field_0x340;     /* 0x340 */
    Action3 start;           /* 0x3B0 */
    int endInit;             /* 0x420 */
    int isEndRequest;        /* 0x424 */
    cActionCtrl panelAction; /* 0x428 */
    cActionCtrl startAction; /* 0x43C */
    cIdPoly4FT *startPoly;   /* 0x450 */
    cIdPoly4F *backPoly;     /* 0x454 */
    void *tex;               /* 0x458 */
    u32 texFileNo;           /* 0x45C */
    /* size 0x460 or more */
};

class cCockpit_DoorEvent : public cCockpitParts
{
public:
    cCockpit_DoorEvent();
    virtual ~cCockpit_DoorEvent();
    void init();
    virtual void setPolyDefault();
    void release();
    int loadAsync_Tex();
    void act_DoorEvent();
    virtual void move();
    int DoorEvent_init(u32 no, DoorEventType type);
    int DoorEvent_isEndInit();
    int DoorEventON();
    void DoorEventOFF();
    int DoorEvent_isEnd();
    int DoorEvent_isInitOK();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual void setUpdateFlag() {}
    virtual int getPolyNum() { return 1; }
    virtual int getWorkSize() { return 336; }

    /* What it does, cActionCtrl::action. */
    enum
    {
        ACTION_LOAD = 7,
        ACTION_READY = 9,
        ACTION_FINISH = 10
    };
    enum
    {
        POLY_BASE = 0,
        POLY_MAX = 1
    };
    enum
    {
        DOOR_TEX_FILE = 212, /* the first file */
        DOOR_TEX_MAX = 51
    };
    /* A picture of two halves: where they are and when they come. */
    struct HALF_TIME
    {
        f32 time0;
        f32 time1;
    };

    PolyData poly[POLY_MAX]; /* 0x120 */
    VEC rect0[2];            /* 0x1B0: from here on the work data, getWorkSize() bytes */
    VEC rect1[2];            /* 0x1D0 */
    VEC rectSwap[2];         /* 0x1F0 */
    VEC rectJoin[2];         /* 0x210 */
    HALF_TIME time0;         /* 0x230 */
    HALF_TIME time1;         /* 0x238 */
    HALF_TIME timeSwap;      /* 0x240 */
    HALF_TIME timeJoin;      /* 0x248 */
    Action3 in;              /* 0x250: width and height in percent */
    ShakeParam shakeParam;   /* 0x2C0 */
    int endInit;             /* 0x300 */
    int isEndRequest;        /* 0x304 */
    cActionCtrl halfAction0; /* 0x308 */
    cActionCtrl halfAction1; /* 0x31C */
    int isShown0;            /* 0x330 */
    int isShown1;            /* 0x334 */
    cShake shake0;           /* 0x340 */
    cShake shake1;           /* 0x3C0 */
    cLoadAsync texLoad;      /* 0x440 */
    u32 doorNo;              /* 0x458 */
    int type;                /* 0x45C: DoorEventType */
    /* size 0x460 */
};

/* A picture of an event: how it comes, stays and goes. */
struct EventPoly
{
    Action3 action;     /* 0x00 */
    VEC uv;             /* 0x70 */
    cActionCtrl ctrl;   /* 0x80 */
    f32 delay;          /* 0x94: frames until it begins */
    int isHiddenAtEnd;  /* 0x98: not drawn any more after the action */
    u32 blendType;      /* 0x9C: cIdObject::BLEND */
    /* size 0xA0 */
};

/* The pictures of an event. The first one is the background. */
class Work_EventBase
{
public:
    Work_EventBase() { poly = NULL; }
    virtual ~Work_EventBase() {}
    virtual int getPolyNum() = 0;
    virtual void setEventPolyPtr() = 0;

    EventPoly *poly; /* 0x0: those of the event */
    /* 0x4: virtual table */
    /* size 0x8 */
};

class Work_Event_BossAppear : public Work_EventBase
{
public:
    enum
    {
        POLY_MAX = 2
    };

    Work_Event_BossAppear() { setEventPolyPtr(); }
    virtual void setEventPolyPtr() { poly = polyData; }
    virtual ~Work_Event_BossAppear() {}
    virtual int getPolyNum() { return POLY_MAX; }

    ShakeParam shake;             /* 0x10 */
    EventPoly polyData[POLY_MAX]; /* 0x50 */
    /* size 0x190 */
};

class Work_Event_BossEscape : public Work_EventBase
{
public:
    enum
    {
        POLY_MAX = 3
    };

    Work_Event_BossEscape() { setEventPolyPtr(); }
    virtual void setEventPolyPtr() { poly = polyData; }
    virtual ~Work_Event_BossEscape() {}
    virtual int getPolyNum() { return POLY_MAX; }

    EventPoly polyData[POLY_MAX]; /* 0x10 */
    /* size 0x1F0 */
};

class Work_PlayerWin : public Work_EventBase
{
public:
    enum
    {
        POLY_MAX = 7
    };

    Work_PlayerWin() { setEventPolyPtr(); }
    virtual void setEventPolyPtr() { poly = polyData; }
    virtual ~Work_PlayerWin() {}
    virtual int getPolyNum() { return POLY_MAX; }

    EventPoly polyData[POLY_MAX]; /* 0x10 */
    /* size 0x470 */
};

class Work_PlayerLose : public Work_EventBase
{
public:
    enum
    {
        POLY_MAX = 2
    };

    Work_PlayerLose() { setEventPolyPtr(); }
    virtual void setEventPolyPtr() { poly = polyData; }
    virtual ~Work_PlayerLose() {}
    virtual int getPolyNum() { return POLY_MAX; }

    EventPoly polyData[POLY_MAX]; /* 0x10 */
    /* size 0x150 */
};

/* The textures of the events of a player. */
struct EVENT_TEX
{
    int bg;         /* 0x00 */
    int bossAppear; /* 0x04 */
    int playerWin;  /* 0x08 */
    int playerLose; /* 0x0C */
    int bossEscape; /* 0x10 */
};

enum
{
    EVENT_TEX_FILE = 84, /* the first file */
    EVENT_TEX_NUM = 5
};

extern Work_Event_BossAppear f_Event_BossAppear; /* 0x3CBDF0 */
extern Work_Event_BossEscape f_Event_BossEscape; /* 0x3CBF80 */
extern Work_PlayerWin f_Event_PlayerWin; /* 0x3CC170 */
extern Work_PlayerLose f_Event_PlayerLose; /* 0x3CC5E0 */

EVENT_TEX getEventTexCode(u32 no);
void global_SettingEventData();
/* start changes to end in time frames, after delay frames. Returns cActionCtrl::ACTION. */
int Action_1frame(f32 frame, ActionPeace *out, f32 delay, ActionPeace *start, f32 time, ActionPeace *end);

#endif
