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

/* How the two halves of the image move in (GUESS: the names; 0 and 1 differ only in the positions: their times in the file are equal). */
enum DoorEventType
{
    DOOR_EVENT_0 = 0,
    DOOR_EVENT_1 = 1,
    DOOR_EVENT_JOIN = 2, /* the halves touch in the middle and shake together */
    DOOR_EVENT_SWAP = 3  /* the right half moves in first */
};

enum EventType
{
    EVENT_BOSS_APPEAR = 0,
    EVENT_PLAYER_WIN = 1,
    EVENT_PLAYER_LOSE = 2,
    EVENT_BOSS_ESCAPE = 3
};

/* The indices of the textures in cIdStrManager. */
enum
{
    STR_TEX_EVENT_BG = 6,
    STR_TEX_EVENT = 7, /* also the image in the black bars */
    STR_TEX_EVENT_NAME = 8,
    STR_TEX_MISSION = 9,
    STR_TEX_DOOR = 10
};

/* The order of the images: a smaller number is in front. */
enum
{
    PRIORITY_BLACK_OUT = 1,
    PRIORITY_MISSION = 3,
    PRIORITY_EVENT_NAME = 4,
    PRIORITY_DOOR = 4,
    PRIORITY_EVENT = 5
};

/* The animation of a part whose texture is loaded only when it is needed. */
class cActionTex : public cActionCtrl
{
public:
    cActionTex()
    {
        isStarted = 0;
        isEndInit = 0;
    }

    int isStarted; /* 0x14 */
    int isEndInit; /* 0x18: 1 = the texture is ready */
    /* size 0x1C */
};

/* The black bars of a cutscene, the name of the battle and the black screen between two cutscenes. */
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
    /* data: the texture. The functions ..._init() and ...ON() return 0 if they cannot be used at this moment. */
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
    void SetFlgUseOtherTex(bool isUse) { flgUseOtherTex = isUse; }

    /* cActionCtrl::action of the three parts with a texture. */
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
        POLY_EDGE_L = 4,  /* the edges of the curtain, a strip that fades out; L2 and R2 have no width in the file */
        POLY_EDGE_L2 = 5,
        POLY_EDGE_R = 6,
        POLY_EDGE_R2 = 7,
        POLY_MAX = 8
    };

    cActionTex scopeAction;     /* 0x120 */
    cActionTex evAction;        /* 0x13C: an image in the bars; it is loaded, but never drawn: nothing sets ACTION_IN */
    cActionTex evNameAction;    /* 0x158 */
    cActionCtrl blackOutAction; /* 0x174 */
    PolyData poly[POLY_MAX];    /* 0x190 */
    Action3 blackOutIn;         /* 0x610: start of the work data, getWorkSize() bytes */
    Action3 blackOutOut;        /* 0x680 */
    u8 field_0x6f0[0x10];       /* 0x6F0: not used */
    VEC evNameRect[2];          /* 0x700: the two lines */
    u8 field_0x720[0x20];       /* 0x720: not used */
    cIdPoly4F *topPoly;         /* 0x740 */
    cIdPoly4F *bottomPoly;      /* 0x744 */
    cLoadAsync evLoad;          /* 0x748: no longer loads anything, like evNameLoad */
    void *evTex;                /* 0x760 */
    u32 evTexFileNo;            /* 0x764 */
    int flgUseOtherTex;         /* 0x768 */
    cLoadAsync evNameLoad;      /* 0x76C */
    void *evNameTex;            /* 0x784 */
    u32 evNameTexFileNo;        /* 0x788 */
    int isEvNameDrawn;          /* 0x78C */
    cIdPoly4F *curtainPoly;     /* 0x790 */
    cIdPoly4FT *edgeLPoly;      /* 0x794 */
    cIdPoly4FT *edgeL2Poly;     /* 0x798 */
    cIdPoly4FT *edgeRPoly;      /* 0x79C */
    cIdPoly4FT *edgeR2Poly;     /* 0x7A0 */
    Action3 *blackOut;          /* 0x7A4: blackOutIn or blackOutOut */
    cIdPoly4FT *blackCurtain;   /* 0x7A8: a second curtain, in front of the bars */
    f32 blackOutTime;           /* 0x7AC */
    VEC whiteOutColor;          /* 0x7B0 */
    int isBlackOutEnd;          /* 0x7C0: 1 = the curtain is hidden when the action has ended */
    u16 msgNo;                  /* 0x7C4 */
    int isMsg;                  /* 0x7C8 */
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

    /* cActionCtrl::action */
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
    /* This part has no data in a file: its appearance is set in global_SettingEventData(). */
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
    int field_0x1f8;      /* 0x1F8: only set to 0 */
    /* size 0x200 */
};

/* The mission that the player gets during a battle. */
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

    /* cActionCtrl::action */
    enum
    {
        ACTION_LOAD = 7,
        ACTION_READY = 9,
        ACTION_FINISH = 10
    };
    enum
    {
        POLY_BASE = 0,
        POLY_START = 1, /* the blinking word START */
        POLY_BACK = 2,
        POLY_MAX = 3
    };
    /* The effects that are hidden while the panel is shown. */
    enum
    {
        EFFECT_RED = 1195,
        EFFECT_RED_SMALL = 1197,
        EFFECT_BLUE = 1194,
        EFFECT_BLUE_SMALL = 1196
    };

    PolyData poly[POLY_MAX]; /* 0x120 */
    Action3 panel;           /* 0x2D0: start of the work data, getWorkSize() bytes */
    Action3 field_0x340;     /* 0x340: not used */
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

/* The large messages during a battle, like "Gate Breached!" or "Troops Annihilated!". */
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

    /* cActionCtrl::action */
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
        DOOR_TEX_FILE = 212, /* number of the first file */
        DOOR_TEX_MAX = 51
    };
    /* An image of two halves: their positions and the times at which they appear. */
    struct HALF_TIME
    {
        f32 time0;
        f32 time1;
    };

    PolyData poly[POLY_MAX]; /* 0x120 */
    VEC rect0[2];            /* 0x1B0: start of the work data, getWorkSize() bytes */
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

/* An image of an event: how it appears, stays and disappears. */
struct EventPoly
{
    Action3 action;     /* 0x00 */
    VEC uv;             /* 0x70 */
    cActionCtrl ctrl;   /* 0x80 */
    f32 delay;          /* 0x94: frames before it starts */
    int isHiddenAtEnd;  /* 0x98: 1 = not drawn after the action */
    u32 blendType;      /* 0x9C: cIdObject::BLEND */
    /* size 0xA0 */
};

/* The images of an event. The first one is the background. */
class Work_EventBase
{
public:
    Work_EventBase() { poly = NULL; }
    virtual ~Work_EventBase() {}
    virtual int getPolyNum() = 0;
    virtual void setEventPolyPtr() = 0;

    EventPoly *poly; /* 0x0: the images of the event */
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

/* The textures for the events of a player. */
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
    EVENT_TEX_FILE = 84, /* number of the first file */
    EVENT_TEX_NUM = 5
};

extern Work_Event_BossAppear f_Event_BossAppear; /* 0x3CBDF0 */
extern Work_Event_BossEscape f_Event_BossEscape; /* 0x3CBF80 */
extern Work_PlayerWin f_Event_PlayerWin; /* 0x3CC170 */
extern Work_PlayerLose f_Event_PlayerLose; /* 0x3CC5E0 */

EVENT_TEX getEventTexCode(u32 no);
void global_SettingEventData();
/* Changes start to end in time frames, after delay frames. Returns cActionCtrl::ACTION. */
int Action_1frame(f32 frame, ActionPeace *out, f32 delay, ActionPeace *start, f32 time, ActionPeace *end);

#endif
