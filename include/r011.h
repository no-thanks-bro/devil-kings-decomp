#ifndef R011_H
#define R011_H

#include "RoomBase.h"

class cEv011_000 : public cREvt
{
public:
    cEv011_000() {}
    virtual void Event_End();
};

class cEv011_001 : public cREvt
{
public:
    cEv011_001() {}
    virtual void Event_End();
};

class cEv011_002 : public cREvt
{
public:
    cEv011_002() {}
    virtual void Event_End();
};

class cEv011_003 : public cREvt
{
public:
    cEv011_003() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv011_004 : public cREvt
{
public:
    cEv011_004() {}
    virtual void Event_End();
};

class cEv011_005 : public cREvt
{
public:
    cEv011_005() {}
    virtual void Event_End();
};

class cEv011_006 : public cREvt
{
public:
    cEv011_006() {}
    virtual void Event_End();
};

class cEv011_007 : public cREvt
{
public:
    cEv011_007() {}
    virtual void Event_End();
};

class cEv011_008 : public cREvt
{
public:
    cEv011_008() {}
    virtual void Event_End();
};

class cEv011_009 : public cREvt
{
public:
    cEv011_009() {}
    virtual void Event_End();
};

class cEv011_00A : public cREvt
{
public:
    cEv011_00A() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv011_00B : public cREvt
{
public:
    cEv011_00B() {}
    virtual void Event_End();
};

class cEv011_00C : public cREvt
{
public:
    cEv011_00C() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv011_00D : public cREvt
{
public:
    cEv011_00D() {}
    virtual void Event_End();
};

class r011 : public RoomBase
{
public:
    r011();
    virtual ~r011();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopPause_Move();
    virtual void Clear_End();
    void set_StageSE();
    void checkMsgNaviMapEffect();

    /* The gates of the room (cScrSet::mdl). MDL_GATE_OPEN appears when it has opened. */
    enum MDL
    {
        MDL_GATE = 0,
        MDL_GATE_OPEN = 1,
        MDL_2 = 2 /* never shown */
    };
    /* States of the battle in SYSTEM_WORK::roomFlag, behind the numbers of the events. */
    enum FLAG
    {
        FLAG_MSG_35_36 = 32, /* the message about the units 35 and 36 was shown */
        FLAG_MSG_33_34 = 33  /* the message about the units 33 and 34 was shown */
    };

private:
    u32 stageSeFrame;    /* 0x290: when set_StageSE played its last sound */
    cEv011_000 ev000; /* 0x2A0 */
    cEv011_001 ev001; /* 0x2D0 */
    cEv011_002 ev002; /* 0x300 */
    cEv011_003 ev003; /* 0x330 */
    cEv011_004 ev004; /* 0x360 */
    cEv011_005 ev005; /* 0x390 */
    cEv011_006 ev006; /* 0x3C0 */
    cEv011_007 ev007; /* 0x3F0 */
    cEv011_008 ev008; /* 0x420 */
    cEv011_009 ev009; /* 0x450 */
    cEv011_00A ev00A; /* 0x480 */
    cEv011_00B ev00B; /* 0x4B0 */
    cEv011_00C ev00C; /* 0x4E0 */
    cEv011_00D ev00D; /* 0x510 */
};

#endif
