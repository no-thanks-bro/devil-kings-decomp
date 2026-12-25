#ifndef R002_H
#define R002_H

#include "RoomBase.h"

/* The great gate comes into sight. */
class cEv002_BigGate : public cREvt
{
public:
    cEv002_BigGate() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv002_BombPanel : public cREvt
{
public:
    cEv002_BombPanel() {}
    virtual void Event_End();
};

/* The bomb is shown. */
class cEv002_BombDemo : public cREvt
{
public:
    cEv002_BombDemo() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* The unit with the bomb starts to walk to the great gate. */
class cEv002_BombStart : public cREvt
{
public:
    cEv002_BombStart() {}
    virtual void Event_End();
};

/* Six more units come. */
class cEv002_EmX6Set : public cREvt
{
public:
    cEv002_EmX6Set() {}
    virtual void Event_End();
};

/* The unit with the bomb is beaten. */
class cEv002_BombDie : public cREvt
{
public:
    cEv002_BombDie() {}
    virtual void Event_End();
};

/* A new unit with a bomb comes. */
class cEv002_BombRevive : public cREvt
{
public:
    cEv002_BombRevive() {}
    virtual void Event_End();
};

/* The bomb has opened the great gate. */
class cEv002_BigGateBomb : public cREvt
{
public:
    cEv002_BigGateBomb() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv002_OpenGate01 : public cREvt
{
public:
    cEv002_OpenGate01() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv002_OpenGate02 : public cREvt
{
public:
    cEv002_OpenGate02() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv002_OpenGate03 : public cREvt
{
public:
    cEv002_OpenGate03() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv002_BossAppear : public cREvt
{
public:
    cEv002_BossAppear() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv002_BossDie : public cREvt
{
public:
    cEv002_BossDie() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class cEv002_Win : public cREvt
{
public:
    cEv002_Win() {}
    virtual void Event_Init();
    virtual void Event_End();
};

class r002 : public RoomBase
{
public:
    r002();
    virtual ~r002();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopEvent_Move();
    virtual void StartEvt_Init();
    virtual void StartEvt_End();
    int bomb_arrive_check();
    void disp_ctrl();
    void dispAllArea();
    void resetDispAllArea();
    void checkRescue();

    /* The enemies whose defeat can bring friends. */
    enum EM
    {
        EM_ENGUN_0 = 108,
        EM_ENGUN_1 = 186
    };
    /* The models of the room (cScrSet::mdl); the wall of a gate on the map has the number of its .._NONE. */
    enum MDL
    {
        MDL_BIG_GATE = 0,
        MDL_BIG_GATE_OPEN = 1,
        MDL_GATE_1 = 2,
        MDL_GATE_1_OPEN = 3,
        MDL_GATE_1_NONE = 4, /* never shown */
        MDL_GATE_3 = 5,
        MDL_GATE_3_OPEN = 6,
        MDL_GATE_3_NONE = 7,
        MDL_GATE_2 = 8,
        MDL_GATE_2_OPEN = 9,
        MDL_GATE_2_NONE = 10
    };
    /* The state of the battle in SYSTEM_WORK::roomFlag. */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_BIG_GATE = 0,
        FLAG_EVT_BOMB_PANEL = 1,
        FLAG_BOMB_DEMO = 2,
        FLAG_BOMB_START = 3,
        FLAG_EM_X6_SET = 4,
        FLAG_BOMB_DIE = 5,
        FLAG_BOMB_REVIVE = 6,
        FLAG_BIG_GATE_BOMB = 7,
        FLAG_OPEN_GATE01 = 8,
        FLAG_OPEN_GATE02 = 9,
        FLAG_OPEN_GATE03 = 10,
        FLAG_BOSS_APPEAR = 11,
        FLAG_BOSS_DIE = 12,
        FLAG_WIN = 13,
        FLAG_BOMB_ARRIVED = 17,
        FLAG_ENGUN_0 = 18,        /* the enemy is beaten, chance has decided whether friends come */
        FLAG_ENGUN_1 = 19,
        FLAG_GATE_UNIT = 22,      /* the unit behind gates 2 and 3 is there */
        FLAG_BIG_GATE_MSG = 32,   /* the next event follows as soon as the message was shown */
        FLAG_BOMB_DIE_MSG = 33,
        FLAG_AREA_SW = 40,        /* 40 to 51: the player went through a passage, other areas are drawn */
        FLAG_AREA_SW_END = 52,
        FLAG_BOMB_DIED = 52,      /* the unit with the bomb was beaten once */
        FLAG_AREA_HIDE = 53,      /* 53 to 56: the scenery of an area is not drawn */
        FLAG_AREA_ALL = 57,       /* a scene shows all areas */
        FLAG_AREA_ALL_REQ = 58,
        FLAG_AREA_RESET_REQ = 59,
        FLAG_RESCUE_0 = 60,       /* friends appear as soon as their message is shown */
        FLAG_RESCUE_1 = 61,
        FLAG_RESCUE_2 = 62,
        FLAG_RESCUE_3 = 63,
        FLAG_BOMB_WALK = 64,      /* the unit with the bomb is on its way */
        FLAG_BOMB_PANEL = 65,     /* the panel is shown */
        FLAG_BOMB_DEMO_MSG = 66
    };

private:
    int uniq_die_check(u32 emId)
    {
        switch (emId) {
        case EM_ENGUN_0:
            if (engunEm[0]->flag & cEmGroupInfo::EM_INFO_DEAD)
                return 1;
        case EM_ENGUN_1:
            if (engunEm[1]->flag & cEmGroupInfo::EM_INFO_DEAD)
                return 1;
        }
        return 0;
    }
    void uniq_die_check_init()
    {
        engunEm[0] = pEmGroupInfo->getEmGroup_Unique_em_id(EM_ENGUN_0);
        engunEm[1] = pEmGroupInfo->getEmGroup_Unique_em_id(EM_ENGUN_1);
    }

    cEv002_BigGate evBigGate;               /* 0x290 */
    cEv002_BombPanel evBombPanel;           /* 0x2C0 */
    cEv002_BombDemo evBombDemo;             /* 0x2F0 */
    cEv002_BombStart evBombStart;           /* 0x320 */
    cEv002_EmX6Set evEmX6Set;               /* 0x350 */
    cEv002_BombDie evBombDie;               /* 0x380 */
    cEv002_BombRevive evBombRevive;         /* 0x3B0 */
    cEv002_BigGateBomb evBigGateBomb;       /* 0x3E0 */
    cEv002_OpenGate01 evOpenGate01;         /* 0x410 */
    cEv002_OpenGate02 evOpenGate02;         /* 0x440 */
    cEv002_OpenGate03 evOpenGate03;         /* 0x470 */
    cEv002_BossAppear evBossAppear;         /* 0x4A0 */
    cEv002_BossDie evBossDie;               /* 0x4D0 */
    cEv002_Win evWin;                       /* 0x500 */
    cEmGroupInfo::EM_INFO *engunEm[2];      /* 0x530 */
};

#endif
