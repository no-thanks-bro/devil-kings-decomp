#ifndef R011_H
#define R011_H

#include "RoomBase.h"

/* A unit of the friends is beaten: enemies follow. The same for 005 to 008. */
class cEv011_000 : public cREvt
{
public:
    cEv011_000() {}
    virtual void Event_End();
};

/* The officer of the gate is beaten: it opens. */
class cEv011_001 : public cREvt
{
public:
    cEv011_001() {}
    virtual void Event_End();
};

/* The player meets Kenshin; it is only a decoy. */
class cEv011_002 : public cREvt
{
public:
    cEv011_002() {}
    virtual void Event_End();
};

/* The decoy is beaten: the real Kenshin attacks the headquarters, Kasuga and seven more units come with him. */
class cEv011_003 : public cREvt
{
public:
    cEv011_003() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* Kasuga is beaten; nothing happens here, see Clear_End(). */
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

/* Kenshin himself is beaten. */
class cEv011_009 : public cREvt
{
public:
    cEv011_009() {}
    virtual void Event_End();
};

/* The player meets Kenshin himself. */
class cEv011_00A : public cREvt
{
public:
    cEv011_00A() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The battle is won. */
class cEv011_00B : public cREvt
{
public:
    cEv011_00B() {}
    virtual void Event_End();
};

/* Not used: set_Event() does not get it. */
class cEv011_00C : public cREvt
{
public:
    cEv011_00C() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The player passes a place: the gate opens although its officer still lives. */
class cEv011_00D : public cREvt
{
public:
    cEv011_00D() {}
    virtual void Event_End();
};

/* The battle against Kenshin. The one in front is a decoy; when it is beaten the real one attacks the headquarters, whose
 * defenders fall one after the other. */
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

    /* The models of the room (cScrSet::mdl). MDL_GATE_OPEN appears when the gate has opened. */
    enum MDL
    {
        MDL_GATE = 0,
        MDL_GATE_OPEN = 1,
        MDL_GATE_WALL = 2,    /* always hidden: the place of the wall on the map */
        MDL_HIT_GATE_PASS = 8 /* the player passes it: evGatePass */
    };
    /* The events and states of the room (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_FRIEND_DIE_0 = 0,
        FLAG_GATE_OPEN = 1,
        FLAG_APPR_DECOY = 2,
        FLAG_DISA_DECOY = 3,
        FLAG_DISA_KASUGA = 4,
        FLAG_FRIEND_DIE_1 = 5,
        FLAG_FRIEND_DIE_2 = 6,
        FLAG_FRIEND_DIE_3 = 7,
        FLAG_FRIEND_DIE_4 = 8,
        FLAG_DISA_KENSHIN = 9,
        FLAG_APPR_KENSHIN = 10,
        FLAG_WIN = 11,
        FLAG_GATE_PASS = 13,
        FLAG_MSG_SASUKE = 32, /* what Sasuke says when these friends are beaten was called */
        FLAG_MSG_SHINGEN = 33 /* the same for Shingen */
    };

private:
    u32 stageSeFrame;           /* 0x290: when set_StageSE played its last sound */
    cEv011_000 evFriendDie0;    /* 0x2A0 */
    cEv011_001 evGateOpen;      /* 0x2D0 */
    cEv011_002 evApprDecoy;     /* 0x300 */
    cEv011_003 evDisaDecoy;     /* 0x330 */
    cEv011_004 evDisaKasuga;    /* 0x360 */
    cEv011_005 evFriendDie1;    /* 0x390 */
    cEv011_006 evFriendDie2;    /* 0x3C0 */
    cEv011_007 evFriendDie3;    /* 0x3F0 */
    cEv011_008 evFriendDie4;    /* 0x420 */
    cEv011_009 evDisaKenshin;   /* 0x450 */
    cEv011_00A evApprKenshin;   /* 0x480 */
    cEv011_00B evWin;           /* 0x4B0 */
    cEv011_00C ev00C;           /* 0x4E0 */
    cEv011_00D evGatePass;      /* 0x510 */
};

#endif
