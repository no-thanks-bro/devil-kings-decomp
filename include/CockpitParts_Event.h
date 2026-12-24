#ifndef COCKPITPARTS_EVENT_H
#define COCKPITPARTS_EVENT_H

#include "cIdObject.h"
#include "types.h"
#include "cCockpitParts.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

class cIdPoly4FT;

enum DoorEventType
{
    DoorEventType_0
};

enum EventType
{
    EventType_0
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
    int EvName_init(void *data, u32 fileNo);
    int EvName_isEndInit();
    int EvNameON();
    void EvNameOFF();
    int EvName_isEnd();
    int EvName_isInitOK();
    void CinemaScopeON();
    void CinemaScopeOFF();
    int CinemaScopeEv_init(u32);
    int CinemaScopeEv2_init(void *data, u32 fileNo);
    int CinemaScopeEv_isEndInit();
    int CinemaScopeEvON();
    void CinemaScopeEvOFF();
    int CinemaScopeEv_isEnd();
    int CinemaScopeEv_isInitOK();
    void CinemaScopeEnd_ALL();
    void BlackOutIN(f32 time);
    void BlackOutOUT(f32 time);
    void WhiteOutIN(f32);
    void WhiteOutOUT(f32);
    void setPriority_BlackOut(u8);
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
    inline void showBlackCurtain(); /* inline, not written yet */
    inline void hideBlackCurtain(); /* inline, not written yet */
    void PopMessage(u32 a)
    {
        field_0x7c4 = a;
        field_0x7c8 = 1;
    }
    void SetFlgUseOtherTex(bool a) { flgUseOtherTex = a; }

    u8 field_0x120[0x14];     /* 0x120 */
    int field_0x134;          /* 0x134 ? */
    int field_0x138;          /* 0x138 ? */
    u8 field_0x13c[0x14];     /* 0x13C */
    int field_0x150;          /* 0x150 ? */
    int field_0x154;          /* 0x154 */
    u8 field_0x158[0x14];     /* 0x158 */
    int field_0x16c;          /* 0x16C ? */
    int field_0x170;          /* 0x170 */
    u8 field_0x174[0x10];     /* 0x174 */
    int field_0x184;          /* 0x184 ? */
    u8 field_0x188[0x8];      /* 0x188 */
    PolyData field_0x190;     /* 0x190 */
    PolyData field_0x220;     /* 0x220 */
    PolyData field_0x2b0;     /* 0x2B0 */
    PolyData field_0x340;     /* 0x340 */
    PolyData field_0x3d0;     /* 0x3D0 */
    PolyData field_0x460;     /* 0x460 */
    PolyData field_0x4f0;     /* 0x4F0 */
    PolyData field_0x580;     /* 0x580 */
    u8 field_0x610[0x80];     /* 0x610 */
    f32 field_0x690;          /* 0x690 */
    u8 field_0x694[0x6C];     /* 0x694 */
    f32 field_0x700;          /* 0x700 */
    u8 field_0x704[0xC];      /* 0x704 */
    f32 field_0x710;          /* 0x710 */
    u8 field_0x714[0x2C];     /* 0x714 */
    cIdObject *field_0x740;   /* 0x740 */
    cIdObject *field_0x744;   /* 0x744 */
    cLoadAsync field_0x748;   /* 0x748 */
    int field_0x760;          /* 0x760 */
    int field_0x764;          /* 0x764 */
    int flgUseOtherTex;       /* 0x768 */
    cLoadAsync field_0x76c;   /* 0x76C */
    int field_0x784;          /* 0x784 */
    int field_0x788;          /* 0x788 */
    int field_0x78c;          /* 0x78C ? */
    cIdObject *field_0x790;   /* 0x790 */
    cIdPoly4FT *field_0x794;  /* 0x794 */
    cIdPoly4FT *field_0x798;  /* 0x798 */
    cIdPoly4FT *field_0x79c;  /* 0x79C */
    cIdPoly4FT *field_0x7a0;  /* 0x7A0 */
    ActionPeace *field_0x7a4; /* 0x7A4 */
    cIdObject *blackOut;      /* 0x7A8 */
    f32 field_0x7ac;          /* 0x7AC */
    f32 field_0x7b0;          /* 0x7B0 ? */
    f32 field_0x7b4;          /* 0x7B4 ? */
    f32 field_0x7b8;          /* 0x7B8 ? */
    f32 field_0x7bc;          /* 0x7BC ? */
    int field_0x7c0;          /* 0x7C0 */
    u16 field_0x7c4;          /* 0x7C4 ? */
    u8 field_0x7c6[0x2];      /* 0x7C6 */
    int field_0x7c8;          /* 0x7C8 */
    u8 field_0x7cc[0x4];      /* 0x7CC */
    /* size 0x7D0 or more */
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
    int initEvent(EventType, u32);
    void endEvent();
    int isEndEvent();
    int isEndInit();
    int isInitOK();
    inline virtual void *getPolyDataPtr(); /* inline, not written yet */
    inline virtual void *getWorkDataPtr(); /* inline, not written yet */
    inline int getPolyDataPtr_win(); /* inline, not written yet */
    inline int getWorkDataPtr_win(); /* inline, not written yet */
    inline int getPolyDataPtr_lose(); /* inline, not written yet */
    inline int getWorkDataPtr_lose(); /* inline, not written yet */
    inline int getPolyDataPtr_esc(); /* inline, not written yet */
    inline int getWorkDataPtr_esc(); /* inline, not written yet */
    virtual void setUpdateFlag() {}
    virtual int getPolyNum() { return 0; }
    virtual int getWorkSize() { return 1; }
    int getPolyNum_win() { return 0; }
    int getWorkSize_win() { return 1; }
    int getPolyNum_lose() { return 0; }
    int getWorkSize_lose() { return 1; }
    int getPolyNum_esc() { return 0; }
    int getWorkSize_esc() { return 1; }

    u8 field_0x120[0x8];    /* 0x120 */
    cLoadAsync field_0x128; /* 0x128 */
    cLoadAsync field_0x140; /* 0x140 */
    u8 field_0x158[0x8];    /* 0x158 */
    cShake field_0x160;     /* 0x160 */
    int field_0x1e0;        /* 0x1E0 */
    int field_0x1e4;        /* 0x1E4 */
    int field_0x1e8;        /* 0x1E8 */
    int field_0x1ec;        /* 0x1EC */
    int endInit;            /* 0x1F0 */
    int field_0x1f4;        /* 0x1F4 */
    int field_0x1f8;        /* 0x1F8 ? */
    u8 field_0x1fc[0x4];    /* 0x1FC */
    /* size 0x200 or more */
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
    void move_Panel(ActionPeace *);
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

    PolyData field_0x120;    /* 0x120 */
    PolyData field_0x1b0;    /* 0x1B0 */
    PolyData field_0x240;    /* 0x240 */
    Action3 workDataPtr;     /* 0x2D0 */
    u8 field_0x340[0x70];    /* 0x340 */
    Action3 field_0x3b0;     /* 0x3B0 */
    int field_0x420;         /* 0x420 */
    int field_0x424;         /* 0x424 */
    u8 field_0x428[0x28];    /* 0x428 */
    cIdPoly4FT *field_0x450; /* 0x450 */
    cIdObject *field_0x454;  /* 0x454 */
    int field_0x458;         /* 0x458 */
    int field_0x45c;         /* 0x45C */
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
    int DoorEvent_init(u32, DoorEventType);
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

    u8 field_0x120[0x90];   /* 0x120 */
    VEC workDataPtr;        /* 0x1B0 ? */
    VEC field_0x1c0;        /* 0x1C0 ? */
    VEC field_0x1d0;        /* 0x1D0 ? */
    VEC field_0x1e0;        /* 0x1E0 ? */
    VEC field_0x1f0;        /* 0x1F0 ? */
    VEC field_0x200;        /* 0x200 ? */
    VEC field_0x210;        /* 0x210 ? */
    VEC field_0x220;        /* 0x220 ? */
    f32 field_0x230;        /* 0x230 ? */
    f32 field_0x234;        /* 0x234 ? */
    f32 field_0x238;        /* 0x238 ? */
    f32 field_0x23c;        /* 0x23C ? */
    f32 field_0x240;        /* 0x240 ? */
    f32 field_0x244;        /* 0x244 ? */
    f32 field_0x248;        /* 0x248 ? */
    f32 field_0x24c;        /* 0x24C ? */
    Action3 field_0x250;    /* 0x250 */
    ShakeParam field_0x2c0; /* 0x2C0 */
    int field_0x300;        /* 0x300 */
    int field_0x304;        /* 0x304 */
    u8 field_0x308[0x28];   /* 0x308 */
    int field_0x330;        /* 0x330 */
    int field_0x334;        /* 0x334 */
    u8 field_0x338[0x8];    /* 0x338 */
    cShake field_0x340;     /* 0x340 */
    cShake field_0x3c0;     /* 0x3C0 */
    cLoadAsync field_0x440; /* 0x440 */
    int field_0x458;        /* 0x458 */
    int field_0x45c;        /* 0x45C */
    /* size 0x460 or more */
};

class Work_EventBase
{
public:
    virtual ~Work_EventBase() {}
    virtual int getPolyNum() = 0;
    virtual void *setEventPolyPtr() = 0;

    int field_0x00; /* 0x000 */
    /* 0x004: virtual table */
    /* size 0x8 */
};

class Work_Event_BossAppear : public Work_EventBase
{
public:
    inline virtual void *setEventPolyPtr(); /* inline, not written yet */
    virtual ~Work_Event_BossAppear() {}
    virtual int getPolyNum() { return 2; }

    u8 field_0x08[0x8];      /* 0x008 */
    f32 field_0x10;          /* 0x010 ? */
    f32 field_0x14;          /* 0x014 ? */
    f32 field_0x18;          /* 0x018 ? */
    f32 field_0x1c;          /* 0x01C ? */
    f32 field_0x20;          /* 0x020 ? */
    f32 field_0x24;          /* 0x024 ? */
    f32 field_0x28;          /* 0x028 ? */
    f32 field_0x2c;          /* 0x02C ? */
    int field_0x30;          /* 0x030 ? */
    int field_0x34;          /* 0x034 ? */
    int field_0x38;          /* 0x038 ? */
    int field_0x3c;          /* 0x03C ? */
    f32 field_0x40;          /* 0x040 ? */
    u8 field_0x44[0x8C];     /* 0x044 */
    cActionCtrl field_0xd0;  /* 0x0D0 */
    u8 field_0xe4[0x8C];     /* 0x0E4 */
    cActionCtrl field_0x170; /* 0x170 */
    /* size 0x184 or more */
};

class Work_Event_BossEscape : public Work_EventBase
{
public:
    inline virtual void *setEventPolyPtr(); /* inline, not written yet */
    virtual ~Work_Event_BossEscape() {}
    virtual int getPolyNum() { return 3; }

    u8 field_0x08[0x88];     /* 0x008 */
    cActionCtrl field_0x90;  /* 0x090 */
    u8 field_0xa4[0x8C];     /* 0x0A4 */
    cActionCtrl field_0x130; /* 0x130 */
    u8 field_0x144[0x8C];    /* 0x144 */
    cActionCtrl field_0x1d0; /* 0x1D0 */
    /* size 0x1E4 or more */
};

class Work_PlayerWin : public Work_EventBase
{
public:
    inline virtual void *setEventPolyPtr(); /* inline, not written yet */
    virtual ~Work_PlayerWin() {}
    virtual int getPolyNum() { return 7; }

    u8 field_0x08[0x88];     /* 0x008 */
    cActionCtrl field_0x90;  /* 0x090 */
    u8 field_0xa4[0x8C];     /* 0x0A4 */
    u8 field_0x130[800];     /* 0x130 ?: 5 of 0xa0 bytes, cActionCtrl first in each */
    cActionCtrl field_0x450; /* 0x450 */
    /* size 0x464 or more */
};

class Work_PlayerLose : public Work_EventBase
{
public:
    inline virtual void *setEventPolyPtr(); /* inline, not written yet */
    virtual ~Work_PlayerLose() {}
    virtual int getPolyNum() { return 2; }

    u8 field_0x08[0x88];     /* 0x008 */
    cActionCtrl field_0x90;  /* 0x090 */
    u8 field_0xa4[0x8C];     /* 0x0A4 */
    cActionCtrl field_0x130; /* 0x130 */
    /* size 0x144 or more */
};

extern Work_Event_BossAppear f_Event_BossAppear; /* 0x3CBDF0 */
extern Work_Event_BossEscape f_Event_BossEscape; /* 0x3CBF80 */
extern Work_PlayerWin f_Event_PlayerWin; /* 0x3CC170 */
extern Work_PlayerLose f_Event_PlayerLose; /* 0x3CC5E0 */

int getEventTexCode(u32);
void global_SettingEventData();
int Action_1frame(f32, ActionPeace *, f32, ActionPeace *, f32, ActionPeace *);

#endif
