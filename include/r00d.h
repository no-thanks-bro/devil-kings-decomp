#ifndef R00D_H
#define R00D_H

#include "RoomBase.h"

/* The captain of a gate is defeated: it opens. The same for the next two. */
class cEv00D_000 : public cREvt
{
public:
    cEv00D_000() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00D_001 : public cREvt
{
public:
    cEv00D_001() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00D_002 : public cREvt
{
public:
    cEv00D_002() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* Toshiie and Matsu set out to meet each other. */
class cEv00D_003 : public cREvt
{
public:
    cEv00D_003() {}
    virtual void Event_End();
};

/* They are still on their way, after 35 and 70 seconds. */
class cEv00D_004 : public cREvt
{
public:
    cEv00D_004() {}
    virtual void Event_End();
};

class cEv00D_005 : public cREvt
{
public:
    cEv00D_005() {}
    virtual void Event_End();
};

/* They have met; the next event follows after the message. */
class cEv00D_006 : public cREvt
{
public:
    cEv00D_006() {}
    virtual void Event_End();
};

/* Toshiie and Matsu fight side by side: the special mission has failed. */
class cEv00D_007 : public cREvt
{
public:
    cEv00D_007() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The player reaches Toshiie after Matsu was defeated. */
class cEv00D_008 : public cREvt
{
public:
    cEv00D_008() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The player reaches Toshiie. */
class cEv00D_009 : public cREvt
{
public:
    cEv00D_009() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The player reaches Matsu. */
class cEv00D_00A : public cREvt
{
public:
    cEv00D_00A() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The player reaches the war machine. */
class cEv00D_00B : public cREvt
{
public:
    cEv00D_00B() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* Matsu is defeated. */
class cEv00D_00C : public cREvt
{
public:
    cEv00D_00C() {}
    virtual void Event_End();
};

/* Toshiie is defeated: the battle is won. */
class cEv00D_00D : public cREvt
{
public:
    cEv00D_00D() {}
    virtual void Event_End();
};

/* The battle in the snow against Toshiie and Matsu. They were separated and are looking for each other; the player
   should defeat one of them before they meet. */
class r00d : public RoomBase
{
public:
    r00d();
    virtual ~r00d();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopEvent_Move();
    virtual void r_NotStopPause_Move();
    virtual void StartEvt_Init();
    virtual void StartEvt_End();
    virtual void BgmReq(u16 no, u32 fadeOutTime, u32 fadeInTime);
    void disp_control();
    void dispAllArea();
    void resetDispAllArea();
    void MsgCtrl();
    void SEMove();
    void checkRescue();

    /* The numbers of the events, followed by the states of the battle (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_GATE_0 = 0,
        FLAG_GATE_1 = 1,
        FLAG_GATE_2 = 2,
        FLAG_COUPLE_START = 3,
        FLAG_COUPLE_WAY_0 = 4,
        FLAG_COUPLE_WAY_1 = 5,
        FLAG_COUPLE_MEET = 6,
        FLAG_APPR_COUPLE = 7,
        FLAG_APPR_TOSHIIE_ALONE = 8,
        FLAG_APPR_TOSHIIE = 9,
        FLAG_APPR_MATSU = 10,
        FLAG_APPR_MACHINE = 11,
        FLAG_DISA_MATSU = 12,
        FLAG_DISA_TOSHIIE = 13,
        FLAG_START_MSG = 32,         /* the messages of the start are shown */
        FLAG_COUPLE_MSG = 33,        /* the messages of evCoupleStart; the panel follows after them */
        FLAG_MACHINE_MOVE = 34,      /* the war machine has started to move */
        FLAG_NEAR_TOSHIIE = 35,
        FLAG_NEAR_MATSU = 36,
        FLAG_GATE_OPEN = 37,         /* gate 0 or 1 is open */
        FLAG_MATSU_DIE = 38,
        FLAG_MET = 39,               /* the two have met */
        FLAG_MEET_MSG = 40,          /* the message of evCoupleMeet is shown */
        FLAG_TOSHIIE_DONE = 41,      /* the cutscene with him was shown or is no longer needed */
        FLAG_MATSU_DONE = 42,
        FLAG_TOSHIIE_ARRIVED = 43,
        FLAG_MATSU_ARRIVED = 44,
        FLAG_AREA_SW = 45,           /* 45 to 53: the player goes through a passage, and an area is shown or hidden, see areaSw[] */
        FLAG_DIE_0 = 55,             /* a captain is defeated: allies can come */
        FLAG_DIE_1 = 56,
        FLAG_DIE_2 = 57,
        FLAG_RESCUE_0_WAIT = 58,     /* they come after the message */
        FLAG_RESCUE_1_WAIT = 59,
        FLAG_RESCUE_2_WAIT = 60,
        FLAG_RESCUE_0 = 61,
        FLAG_RESCUE_1 = 62,
        FLAG_RESCUE_2 = 63,
        FLAG_AREA_ALL = 64,          /* all areas are shown, for a cutscene */
        FLAG_AREA_ALL_REQ = 65,      /* shows all areas, and later only the visible ones again */
        FLAG_AREA_RESET_REQ = 66,
        FLAG_MEET_CANCEL = 67        /* they met, but the player had already reached one of them: no event */
    };
    enum
    {
        AREA_NUM = 2,
        SQUARE_NUM = 8
    };
    /* The models of the room (cScrSet::mdl). Those with .._OPEN appear when the gate has opened; .._WALL are the
       gates that the cutscenes show while they open, their positions are those of the walls on the map. */
    enum MDL
    {
        /* the player passes them, FLAG_AREA_SW follows */
        MDL_AREA_SW_A = 1,  /* 1 to 4 */
        MDL_AREA_SW_B = 31, /* 31 to 35 */
        MDL_GATE_0 = 15,
        MDL_GATE_0_WALL = 16,
        MDL_GATE_0_OPEN = 17,
        MDL_GATE_1 = 18,
        MDL_GATE_1_WALL = 19,
        MDL_GATE_1_OPEN = 20,
        MDL_GATE_2 = 21,
        MDL_GATE_2_WALL = 22,
        MDL_GATE_2_OPEN = 23
    };

    static VEC m_squarePosTbl[SQUARE_NUM];

private:
    u16 bgmNo;                        /* 0x290: the music last requested by BgmReq() */
    cEv00D_000 evGate0;               /* 0x2A0 */
    cEv00D_001 evGate1;               /* 0x2D0 */
    cEv00D_002 evGate2;               /* 0x300 */
    cEv00D_003 evCoupleStart;         /* 0x330 */
    cEv00D_004 evCoupleWay0;          /* 0x360 */
    cEv00D_005 evCoupleWay1;          /* 0x390 */
    cEv00D_006 evCoupleMeet;          /* 0x3C0 */
    cEv00D_007 evApprCouple;          /* 0x3F0 */
    cEv00D_008 evApprToshiieAlone;    /* 0x420 */
    cEv00D_009 evApprToshiie;         /* 0x450 */
    cEv00D_00A evApprMatsu;           /* 0x480 */
    cEv00D_00B evApprMachine;         /* 0x4B0 */
    cEv00D_00C evDisaMatsu;           /* 0x4E0 */
    cEv00D_00D evDisaToshiie;         /* 0x510 */
    u8 areaDisp[AREA_NUM];            /* 0x540: 1 = this area is shown */
    u32 seTimer;                      /* 0x544: position in the cycle of the ambient sounds in the previous frame */
};

#endif
