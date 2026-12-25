#ifndef R00A_H
#define R00A_H

#include "RoomBase.h"

/* The captain of the gate is defeated: it opens. */
class cEv00a_OpenGate02 : public cREvt
{
public:
    cEv00a_OpenGate02() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The player comes near Akechi, four more units appear. */
class cEv00a_BossAppear : public cREvt
{
public:
    cEv00a_BossAppear() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* Akechi is defeated. */
class cEv00a_BossDie : public cREvt
{
public:
    cEv00a_BossDie() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* For the ending every part of the castle is drawn again. */
class cEv00a_Win : public cREvt
{
public:
    cEv00a_Win() {}
    virtual void Event_Init();
    virtual void Event_End();
};

/* The captain of the gate is defeated: ten seconds later new units come. */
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

/* The same for another captain. */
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

/* Akechi speaks to the player. */
class cEv00a_AkechiMessage : public cREvt
{
public:
    cEv00a_AkechiMessage() {}
    virtual void Event_End();
};

/* The burning castle where Akechi waits. Fires and models exist only in the part where the player is. */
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
        FLAG_BOSS_DIE = 2,
        FLAG_WIN = 3,
        FLAG_DESTROY01_A = 4,
        FLAG_DESTROY01_B = 5,
        FLAG_DESTROY06_A = 6,
        FLAG_DESTROY06_B = 7,
        FLAG_MSG_0 = 8,       /* the messages of Akechi, after one, three and five minutes */
        FLAG_MSG_1 = 9,
        FLAG_MSG_2 = 10,
        FLAG_HIT = 16,        /* 16 to 27: one for each trigger point that the player passes */
        FLAG_HIT_3 = 19,      /* from this one on fewer enemies are drawn */
        FLAG_EFF = 32,        /* 32 to 39: one for each group of effects: it is burning */
        FLAG_DISP_INNER = 48, /* the player passes the way at x 1025, z 3340 to the inner part of the castle, or out of it */
        FLAG_DISP_OUTER = 49,
        FLAG_EFF_OFF = 50,    /* puts out the fire for an event, and lights it again */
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
        MDL_GATE = 0,
        MDL_GATE_WALL = 1, /* the gate that the cutscene shows while it opens; its position is that of the wall on the map */
        MDL_GATE_OPEN = 2,
        /* the player passes them */
        MDL_HIT = 6, /* 6 to 17: FLAG_HIT */
        MDL_HIT_INNER = 20,
        MDL_HIT_OUTER = 21,
        MDL_INNER = 50, /* the walls that are visible in the inner part */
        MDL_INNER_END = 68,
        MDL_OUTER = 70, /* the outer wall at z 3475, visible from the outer part */
        MDL_OUTER_END = 77
    };

    enum SQUARE
    {
        SQUARE_FAR_0 = 0,
        SQUARE_NEAR = 1,
        SQUARE_FAR_1 = 2, /* contains SQUARE_NEAR, which is checked first */
        SQUARE_NUM = 3
    };

    static VEC m_squarePosTbl[SQUARE_NUM];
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
