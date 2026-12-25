#ifndef R008_H
#define R008_H

#include "RoomBase.h"

/* The burning castle comes into sight. */
class cEv008_EVT00 : public cREvt
{
public:
    cEv008_EVT00();
    virtual void Event_Init();
    virtual void Event_End();
};

/* Not used: nothing starts it. */
class cEv008_EVT01 : public cREvt
{
public:
    cEv008_EVT01();
    virtual void Event_Init();
};

class cEv008_RANMARU : public cREvt
{
public:
    cEv008_RANMARU();
    virtual void Event_Init();
    virtual void Event_End();
};

/* Not used: the defeat of Ranmaru starts GT_OP_01 itself. */
class cEv008_RANMARU_DIE : public cREvt
{
public:
    cEv008_RANMARU_DIE();
    virtual void Event_End();
};

/* He flees and does not die. The room switches the events .._NIGE off, all of them. */
class cEv008_RANMARU_NIGE : public cREvt
{
public:
    cEv008_RANMARU_NIGE();
    virtual void Event_End();
};

class cEv008_NOUHIME : public cREvt
{
public:
    cEv008_NOUHIME();
    virtual void Event_Init();
    virtual void Event_End();
};

/* Not used: the defeat of Nouhime starts GT_OP_02 itself. */
class cEv008_NOUHIME_DIE : public cREvt
{
public:
    cEv008_NOUHIME_DIE();
    virtual void Event_End();
};

class cEv008_NOUHIME_NIGE : public cREvt
{
public:
    cEv008_NOUHIME_NIGE();
    virtual void Event_End();
};

/* The last fight: a wall closes its place. */
class cEv008_NOBUNAGA : public cREvt
{
public:
    cEv008_NOBUNAGA();
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv008_NOBUNAGA_DIE : public cREvt
{
public:
    cEv008_NOBUNAGA_DIE();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv008_NOBUNAGA_NIGE : public cREvt
{
public:
    cEv008_NOBUNAGA_NIGE();
    virtual void Event_End();
};

class cEv008_WIN : public cREvt
{
public:
    cEv008_WIN();
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv008_GT_OP_00 : public cREvt
{
public:
    cEv008_GT_OP_00();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv008_GT_OP_01 : public cREvt
{
public:
    cEv008_GT_OP_01();
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv008_GT_OP_02 : public cREvt
{
public:
    cEv008_GT_OP_02();
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* An officer is beaten, friends come. */
class cEv008_ENGUN_00 : public cREvt
{
public:
    cEv008_ENGUN_00() {}
    virtual void Event_Init();
};

class cEv008_ENGUN_01 : public cREvt
{
public:
    cEv008_ENGUN_01() {}
    virtual void Event_Init();
};

/* The burning castle of Nobunaga. Ranmaru and Nouhime hold the gates on the way to him. */
class r008 : public RoomBase
{
public:
    r008();
    virtual ~r008();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopPause_Move();
    virtual void StartEvt_Init();
    virtual void StartEvt_End();
    void door_init();
    void fire_eff_set_move();
    void SEMove();

    /* The numbers of the events, and the states of the battle behind them (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        FLAG_GT_OP_00 = 0,
        FLAG_GT_OP_01 = 1,
        FLAG_GT_OP_02 = 2,
        FLAG_EVT00 = 3,
        FLAG_EVT01 = 4,
        FLAG_RANMARU = 5,
        FLAG_RANMARU_DIE = 6,
        FLAG_RANMARU_NIGE = 7,
        FLAG_NOUHIME = 8,
        FLAG_NOUHIME_DIE = 9,
        FLAG_NOUHIME_NIGE = 10,
        FLAG_NOBUNAGA = 11,
        FLAG_NOBUNAGA_DIE = 12,
        FLAG_NOBUNAGA_NIGE = 13,
        FLAG_WIN = 14,
        FLAG_ENGUN_00 = 15,
        FLAG_ENGUN_01 = 16,
        FLAG_HIT = 18,         /* the player comes to a place where another fire burns, one for each of fire[] */
        FLAG_FIRE = 24,        /* this fire burns, one for each of fire[] */
        FLAG_PASS_MSG = 30,    /* Nobunaga's order to set the fire was heard */
        FLAG_NOUHIME_DIE_ENGUN = 31,  /* these wait for the message that friends have come, then their units appear */
        FLAG_NOUHIME_NIGE_ENGUN = 32,
        FLAG_GT_OP_02_ENGUN = 33,
        FLAG_ENGUN_00_WAIT = 34,
        FLAG_ENGUN_01_WAIT = 35,
        FLAG_SINGUN_WAIT = 36  /* the friends begin to march after the message */
    };
    enum
    {
        FIRE_NUM = 6
    };
    /* The models of the room (cScrSet::mdl). A gate has the same number as its wall for the enemies (Set_MaviWall). */
    enum MDL
    {
        MDL_GATE_0 = 1,
        MDL_GATE_0_OPEN = 2,
        MDL_GATE_2 = 4,
        MDL_GATE_2_OPEN = 5,
        MDL_GATE_1 = 7,
        MDL_INSIDE = 20,       /* hidden during the fight against Nobunaga; some places are empty */
        MDL_INSIDE_END = 42,
        MDL_BOSS_WALL = 45,    /* closes the place of the last fight */
        MDL_FRONT = 50,        /* seen from the front of the castle */
        MDL_FRONT_END = 68,
        MDL_CASTLE = 70,       /* seen from inside */
        MDL_CASTLE_END = 77
    };

    static VEC m_squarePosTbl[2];
    static VEC m_firePosTbl[2];

private:
    cEv008_GT_OP_00 evGtOp00;            /* 0x290 */
    cEv008_GT_OP_01 evGtOp01;            /* 0x2C0 */
    cEv008_GT_OP_02 evGtOp02;            /* 0x2F0 */
    cEv008_EVT00 evEvt00;                /* 0x320 */
    cEv008_EVT01 evEvt01;                /* 0x350 */
    cEv008_RANMARU evRanmaru;            /* 0x380 */
    cEv008_RANMARU_DIE evRanmaruDie;     /* 0x3B0 */
    cEv008_RANMARU_NIGE evRanmaruNige;   /* 0x3E0 */
    cEv008_NOUHIME evNouhime;            /* 0x410 */
    cEv008_NOUHIME_DIE evNouhimeDie;     /* 0x440 */
    cEv008_NOUHIME_NIGE evNouhimeNige;   /* 0x470 */
    cEv008_NOBUNAGA evNobunaga;          /* 0x4A0 */
    cEv008_NOBUNAGA_DIE evNobunagaDie;   /* 0x4D0 */
    cEv008_NOBUNAGA_NIGE evNobunagaNige; /* 0x500 */
    cEv008_WIN evWin;                    /* 0x530 */
    cEv008_ENGUN_00 evEngun00;           /* 0x560 */
    cEv008_ENGUN_01 evEngun01;           /* 0x590 */
    u32 seTimer;                         /* 0x5C0 */
};

#endif
