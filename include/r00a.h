#ifndef R00A_H
#define R00A_H

#include "RoomBase.h"

class cEv00a_OpenGate02 : public cREvt
{
public:
    cEv00a_OpenGate02() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00a_BossAppear : public cREvt
{
public:
    cEv00a_BossAppear() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv00a_BossDie : public cREvt
{
public:
    cEv00a_BossDie() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv00a_Win : public cREvt
{
public:
    cEv00a_Win() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv00a_Destroy01_A : public cREvt
{
public:
    cEv00a_Destroy01_A() {}
    virtual void Event_End();
};

class cEv00a_Destroy01_B : public cREvt
{
public:
    cEv00a_Destroy01_B() {}
    virtual void Event_End();
};

class cEv00a_Destroy06_A : public cREvt
{
public:
    cEv00a_Destroy06_A() {}
    virtual void Event_End();
};

class cEv00a_Destroy06_B : public cREvt
{
public:
    cEv00a_Destroy06_B() {}
    virtual void Event_End();
};

class cEv00a_AkechiMessage : public cREvt
{
public:
    cEv00a_AkechiMessage() {}
    virtual void Event_End();
};

class r00a : public RoomBase
{
public:
    r00a();
    virtual ~r00a();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopEvent_Move();
    virtual void r_NotStopPause_Move();
    virtual void StartEvt_Init();
    virtual void StartEvt_End();
    virtual void Clear_End();
    void eff_set(u32 no);
    void eff_reset(u32 no);
    void eff_move();
    void disp_ctrl();
    void SEMove();

    /* The events and states of the room (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_OPEN_GATE02 = 0,
        FLAG_BOSS_APPEAR = 1,
        FLAG_EVT_BOSS_DIE = 2,
        FLAG_DESTROY01_A = 4,
        FLAG_DESTROY01_B = 5,
        FLAG_DESTROY06_A = 6,
        FLAG_DESTROY06_B = 7,
        FLAG_AKECHI_MESSAGE = 10,
        FLAG_BOSS_DIE = 3,
        FLAG_MSG_0 = 8, /* the messages of Akechi, by the time that has passed */
        FLAG_MSG_1 = 9,
        FLAG_HIT = 16,  /* one for each place that the player passes */
        FLAG_HIT_3 = 19,
        FLAG_EFF = 32,  /* one for each group of effects: it burns */
        FLAG_DISP_FRONT = 48, /* the player goes to the front, or back into the castle */
        FLAG_DISP_CASTLE = 49,
        FLAG_EFF_OFF = 50, /* put out the fire for an event, light it again */
        FLAG_EFF_ON = 51
    };
    enum
    {
        HIT_NUM = 12,
        EFF_NUM = 8
    };
    /* The models of the room (cScrSet::mdl). */
    enum MDL
    {
        MDL_GATE_0 = 0,
        MDL_GATE_1 = 1,
        MDL_GATE_OPEN = 2,
        MDL_FRONT = 50, /* seen from the front of the castle */
        MDL_FRONT_END = 68,
        MDL_CASTLE = 70, /* seen from inside */
        MDL_CASTLE_END = 77
    };

    static VEC m_squarePosTbl[3];
    static VEC m_firePosTbl[4];

private:
    u32 seTimer;                          /* 0x290 */
    cEv00a_OpenGate02 evOpenGate02;       /* 0x2A0 */
    cEv00a_BossAppear evBossAppear;       /* 0x2D0 */
    cEv00a_BossDie evBossDie;             /* 0x300 */
    cEv00a_Win evWin;                     /* 0x330 */
    cEv00a_Destroy01_A evDestroy01A;      /* 0x360 */
    cEv00a_Destroy01_B evDestroy01B;      /* 0x390 */
    cEv00a_Destroy06_A evDestroy06A;      /* 0x3C0 */
    cEv00a_Destroy06_B evDestroy06B;      /* 0x3F0 */
    cEv00a_AkechiMessage evAkechiMessage; /* 0x420 */
};

#endif
