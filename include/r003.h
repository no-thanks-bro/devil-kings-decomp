#ifndef R003_H
#define R003_H

#include "RoomBase.h"

/* Gate N opens. Gate 0: Kasuga has fled. */
class cEv003_GT_OP_00 : public cREvt
{
public:
    cEv003_GT_OP_00() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv003_GT_OP_01 : public cREvt
{
public:
    cEv003_GT_OP_01() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv003_GT_OP_02 : public cREvt
{
public:
    cEv003_GT_OP_02() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv003_GT_OP_03 : public cREvt
{
public:
    cEv003_GT_OP_03() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv003_GT_OP_04 : public cREvt
{
public:
    cEv003_GT_OP_04() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* Kasuga is finally defeated: gate 6 opens, and gate 5 opens again. */
class cEv003_GT_OP_06 : public cREvt
{
public:
    cEv003_GT_OP_06() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv003_ApprKenshin : public cREvt
{
public:
    cEv003_ApprKenshin() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* Kasuga for the first time */
class cEv003_ApprKasuga_0 : public cREvt
{
public:
    cEv003_ApprKasuga_0() {}
    virtual void Event_End();
};

/* The second time: gate 5 closes behind the player. */
class cEv003_ApprKasuga_1 : public cREvt
{
public:
    cEv003_ApprKasuga_1() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv003_DisaKenshin : public cREvt
{
public:
    cEv003_DisaKenshin() {}
    virtual void Event_End();
};

/* She flees and waits further ahead; she cannot be hit until the player comes. */
class cEv003_DisaKasuga_0 : public cREvt
{
public:
    cEv003_DisaKasuga_0() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv003_DisaKasuga_1 : public cREvt
{
public:
    cEv003_DisaKasuga_1() {}
    virtual void Event_End();
};

/* A captain is defeated: five allied units come. */
class cEv003_Zouen : public cREvt
{
public:
    cEv003_Zouen() {}
    virtual void Event_End();
};

/* The castle of Kenshin. Kasuga must be defeated twice on the way to him. */
class r003 : public RoomBase
{
public:
    r003();
    virtual ~r003();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void StartEvt_End();
    void checkRescue();

    enum
    {
        GATE_NUM = 7
    };
    /* The models of the room (cScrSet::mdl). MDL_GATE_n_EVT is the gate that the cutscene shows while it opens, its
       number is also that of the wall on the map. For gate 5 it is MDL_GATE_5, the closed gate. */
    enum MDL
    {
        MDL_GATE_0_EVT = 1,
        MDL_GATE_0_OPEN = 2,
        MDL_GATE_1_EVT = 4,
        MDL_GATE_1_OPEN = 5,
        MDL_GATE_2_EVT = 7,
        MDL_GATE_2_OPEN = 8,
        MDL_GATE_3_EVT = 10,
        MDL_GATE_3_OPEN = 11,
        MDL_GATE_4_EVT = 13,
        MDL_GATE_4_OPEN = 14,
        MDL_GATE_5_OPEN = 15, /* gate 5 is open until the second fight with Kasuga */
        MDL_GATE_5_NONE = 16,
        MDL_GATE_5 = 17,
        MDL_GATE_6_EVT = 19,
        MDL_GATE_6_OPEN = 20
    };
    /* The state of the battle in SYSTEM_WORK::roomFlag. */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_GATE_OPEN0 = 0,
        FLAG_GATE_OPEN1 = 1,
        FLAG_GATE_OPEN2 = 2,
        FLAG_GATE_OPEN3 = 3,
        FLAG_GATE_OPEN4 = 4,
        FLAG_GATE_OPEN6 = 5,
        FLAG_APPR_KENSHIN = 7,
        FLAG_APPR_KASUGA0 = 8,
        FLAG_APPR_KASUGA1 = 9,
        FLAG_DISA_KENSHIN = 10,
        FLAG_DISA_KASUGA0 = 11,
        FLAG_DISA_KASUGA1 = 12,
        FLAG_EVT_ZOUEN = 13,
        FLAG_HIT_A = 14, /* the player touched one of several trigger points; its message has no text */
        FLAG_HIT_B = 15,
        FLAG_HIT_C = 16,
        FLAG_GATE_0_OPENED = 17, /* allies come after these gates and after FLAG_ZOUEN */
        FLAG_GATE_2_OPENED = 18,
        FLAG_GATE_3_OPENED = 19,
        FLAG_ZOUEN = 20,
        FLAG_RESCUE_A_WAIT = 21, /* an allied army appears as soon as its message is shown */
        FLAG_RESCUE_B_WAIT = 22,
        FLAG_RESCUE_C_WAIT = 23,
        FLAG_RESCUE_D_WAIT = 24,
        FLAG_RESCUE_A = 25,
        FLAG_RESCUE_B = 26,
        FLAG_RESCUE_C = 27,
        FLAG_RESCUE_D = 28,
        FLAG_MARCH_A_WAIT = 29, /* it starts to march as soon as the message is shown */
        FLAG_MARCH_C_WAIT = 30
    };

private:
    cEv003_GT_OP_00 evGateOpen0;       /* 0x290 */
    cEv003_GT_OP_01 evGateOpen1;       /* 0x2C0 */
    cEv003_GT_OP_02 evGateOpen2;       /* 0x2F0 */
    cEv003_GT_OP_03 evGateOpen3;       /* 0x320 */
    cEv003_GT_OP_04 evGateOpen4;       /* 0x350 */
    cEv003_GT_OP_06 evGateOpen6;       /* 0x380 */
    cEv003_ApprKenshin evApprKenshin;  /* 0x3B0 */
    cEv003_ApprKasuga_0 evApprKasuga0; /* 0x3E0 */
    cEv003_ApprKasuga_1 evApprKasuga1; /* 0x410 */
    cEv003_DisaKenshin evDisaKenshin;  /* 0x440 */
    cEv003_DisaKasuga_0 evDisaKasuga0; /* 0x470 */
    cEv003_DisaKasuga_1 evDisaKasuga1; /* 0x4A0 */
    cEv003_Zouen evZouen;              /* 0x4D0 */
};

#endif
