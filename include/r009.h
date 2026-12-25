#ifndef R009_H
#define R009_H

#include "RoomBase.h"

class cEv009_ENGUN_00 : public cREvt
{
public:
    cEv009_ENGUN_00();
    virtual void Event_Init();
};

class cEv009_ENGUN_01 : public cREvt
{
public:
    cEv009_ENGUN_01();
    virtual void Event_Init();
};

class cEv009_ENGUN_02 : public cREvt
{
public:
    cEv009_ENGUN_02();
    virtual void Event_Init();
};

class cEv009_ENGUN_03 : public cREvt
{
public:
    cEv009_ENGUN_03();
    virtual void Event_Init();
};

class cEv009_MASA_TOUJOU_00 : public cREvt
{
public:
    cEv009_MASA_TOUJOU_00();
    virtual void Event_End();
};

class cEv009_MASA_TOUJOU_01 : public cREvt
{
public:
    cEv009_MASA_TOUJOU_01();
    virtual void Event_Init();
};

class cEv009_MASA_TOUJOU_02 : public cREvt
{
public:
    cEv009_MASA_TOUJOU_02();
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv009_DOOR : public cREvt
{
public:
    cEv009_DOOR();
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv009_UMA_OTI : public cREvt
{
public:
    cEv009_UMA_OTI();
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv009_DIE_00 : public cREvt
{
public:
    cEv009_DIE_00();
    virtual void Event_End();
};

class cEv009_DIE_01 : public cREvt
{
public:
    cEv009_DIE_01();
    virtual void Event_End();
};

class cEv009_WIN : public cREvt
{
public:
    cEv009_WIN();
    virtual void Event_End();
};

class cEv009_PANE : public cREvt
{
public:
    cEv009_PANE();
    virtual void Event_End();
};

class cEv009_EVT_CK : public cREvt
{
public:
    cEv009_EVT_CK();
    virtual void Event_End();
};

class r009 : public RoomBase
{
public:
    r009();
    virtual ~r009();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual int room_TimeEffect(u32 no, u32 &frame);
    virtual void StartEvt_Init();
    virtual void StartEvt_End();

    /* The events and states of the room (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_ENGUN00 = 0,
        FLAG_ENGUN01 = 1,
        FLAG_ENGUN02 = 2,
        FLAG_ENGUN03 = 3,
        FLAG_MASA_TOUJOU01 = 5,
        FLAG_DOOR = 7,
        FLAG_DIE00 = 9,
        FLAG_DIE01 = 10,
        FLAG_PANE = 12,
        FLAG_EVT_CK = 13,
        FLAG_MASA_TOUJOU_00 = 4,
        FLAG_MASA_TOUJOU_02 = 6,
        FLAG_UMA_OTI = 8,
        FLAG_WIN = 11,
        FLAG_MASA_RIDE = 15,   /* Masamune rides to his goal */
        FLAG_UMA_WAIT = 16,    /* he can be thrown off his horse now */
        FLAG_UMA_OTI_END = 17, /* he was thrown off */
        FLAG_VOICE = 18,       /* one for each place of voice_pos_tbl */
        FLAG_ENGUN_00 = 29,    /* the message is shown, then these come */
        FLAG_ENGUN_01 = 30,
        FLAG_ENGUN_02 = 31,
        FLAG_ENGUN_03 = 32,
        FLAG_MASA_GUARD = 33,
        FLAG_MASA_GOAL = 34 /* Masamune has reached his goal */
    };
    /* The models of the room (cScrSet::mdl). */
    enum MDL
    {
        MDL_DOOR = 0,
        MDL_DOOR_OPEN = 1,
        MDL_DOOR_WALL = 2
    };

private:
    int gameFrame;                             /* 0x290 */
    cEv009_ENGUN_00 evEngun00;            /* 0x2A0 */
    cEv009_ENGUN_01 evEngun01;            /* 0x2D0 */
    cEv009_ENGUN_02 evEngun02;            /* 0x300 */
    cEv009_ENGUN_03 evEngun03;            /* 0x330 */
    cEv009_MASA_TOUJOU_00 evMasaToujou00; /* 0x360 */
    cEv009_MASA_TOUJOU_01 evMasaToujou01; /* 0x390 */
    cEv009_MASA_TOUJOU_02 evMasaToujou02; /* 0x3C0 */
    cEv009_DOOR evDoor;                   /* 0x3F0 */
    cEv009_UMA_OTI evUmaOti;              /* 0x420 */
    cEv009_DIE_00 evDie00;                /* 0x450 */
    cEv009_DIE_01 evDie01;                /* 0x480 */
    cEv009_WIN evWin;                     /* 0x4B0 */
    cEv009_PANE evPane;                   /* 0x4E0 */
    cEv009_EVT_CK evEvtCk;                /* 0x510 */
};

#endif
