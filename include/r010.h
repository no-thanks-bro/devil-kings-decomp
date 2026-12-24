#ifndef R010_H
#define R010_H

#include "RoomBase.h"

/* The enemies have broken the doors. */
class cEv010_END : public cREvt
{
public:
    cEv010_END();
    virtual void Event_Init();
    virtual void Event_End();
};

/* The battle in which two doors must be held until the time is over. */
class r010 : public RoomBase
{
public:
    r010();
    virtual ~r010();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopPause_Move();
    virtual int room_TimeEffect(u32 no, u32 &frame);
    virtual int room_EventEffect(u32 no);
    virtual void StartEvt_End();
    virtual void Clear_End();
    void door_break_ck();

    enum
    {
        DOOR_NUM = 2,
        TIME_LAST_MINUTE = 10800 /* Stage_timer: from now on the clock is shown */
    };
    /* The models of the room (cScrSet::mdl): three for each door, only one of them is shown. */
    enum MDL
    {
        MDL_DOOR = 0,
        MDL_DOOR_CRACKED = 1,
        MDL_DOOR_BROKEN = 2,
        MDL_DOOR_NUM = 3,
        MDL_DOOR_0 = 0,
        MDL_DOOR_1 = 3
    };
    /* The states of the room (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        FLAG_END = 0,
        FLAG_DOOR_HIT = 2,    /* the messages about the doors */
        FLAG_DOOR_HALF = 3,
        FLAG_DOOR_BROKEN = 4,
        FLAG_DOOR_LAST = 5,
        FLAG_TIME_END = 6,
        FLAG_BGM = 7,
        FLAG_PANEL = 8,
        FLAG_WAVE = 9         /* 9 to 16: the next enemies come as soon as their message is shown */
    };

private:
    cEv010_END evEnd;        /* 0x290 */
    u32 doorState[DOOR_NUM]; /* 0x2C0: 0 = whole, one more for each message */
    VEC doorPos[DOOR_NUM];   /* 0x2D0 */
    int timer;               /* 0x2F0 */
    int voiceNo;             /* 0x2F4 */
    int doorHp;              /* 0x2F8: of both doors together */
};

#endif
