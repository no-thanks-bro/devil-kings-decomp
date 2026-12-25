#ifndef R005_H
#define R005_H

#include "RoomBase.h"

/* The player walks into an ambush. */
class cEv005_Hit_A : public cREvt
{
public:
    cEv005_Hit_A() {}
    virtual void Event_End();
};

/* Nobody comes here, Shimadsu only laughs. */
class cEv005_Hit_B : public cREvt
{
public:
    cEv005_Hit_B() {}
    virtual void Event_End();
};

class cEv005_Hit_C : public cREvt
{
public:
    cEv005_Hit_C() {}
    virtual void Event_End();
};

/* Shimadsu comes himself: enough units are defeated, or he has waited long enough. */
class cEv005_BossAppear : public cREvt
{
public:
    cEv005_BossAppear() {}
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cEv005_BossDie : public cREvt
{
public:
    cEv005_BossDie() {}
    virtual void Event_End();
};

class cEv005_Win : public cREvt
{
public:
    cEv005_Win() {}
    virtual void Event_End();
};

/* Not used: the check for Shimadsu is never enabled. */
class cEv005_BossApproach : public cREvt
{
public:
    cEv005_BossApproach() {}
    virtual void Event_Init();
};

enum
{
    UNIT_NUM = 25
};

/* The territory of Shimadsu, the master of ambushes: most of his units appear only when the player comes near. */
class r005 : public RoomBase
{
public:
    r005();
    virtual ~r005();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopEvent_Move();
    virtual void StartEvt_Init();
    virtual void StartEvt_End();
    void MsgCtrl();
    void UnitCtrl();
    void UnitSet(u32 no);
    void RemainCtrl();
    int unit_die_check(u32 no)
    {
        if (unitInfo[no]->flag & cEmGroupInfo::EM_INFO_DEAD)
            return 1;
        return 0;
    }
    void unit_die_check_init();

    /* The state of the battle in SYSTEM_WORK::roomFlag. */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_EVT_HIT_A = 0,
        FLAG_HIT_B = 1,
        FLAG_EVT_HIT_C = 2,
        FLAG_BOSS_APPEAR = 3,
        FLAG_BOSS_DIE = 4,
        FLAG_WIN = 5,
        FLAG_BOSS_APPROACH = 6,
        FLAG_UNIT = 16,           /* 16 to 24: the player came near one of three units, or the place of one of six
                                     ambushes: the units that belong to it appear */
        FLAG_UNIT_END = 25,
        FLAG_TIME_OVER = 32,      /* Shimadsu waits no longer: all remaining units attack */
        FLAG_START_MSG = 33,      /* the panel follows as soon as the message at the start has been shown */
        FLAG_HIT_A = 34,
        FLAG_HIT_C = 35,
        FLAG_ALL_DIE_MSG = 36,    /* one message after another, until Shimadsu comes */
        FLAG_BOSS_MSG = 37,
        FLAG_TIME_OVER_MSG = 38,
        FLAG_BGM_MSG = 39,
        FLAG_DIE_5 = 40,          /* this many units are defeated; there is no message for 11 */
        FLAG_DIE_8 = 41,
        FLAG_DIE_11 = 42,
        FLAG_DIE_ALL = 43,
        FLAG_BOSS_SET = 44,       /* Shimadsu is on the battlefield */
        FLAG_BOSS_APPEARED = 45,
        FLAG_COUNT_END = 46,      /* the defeat of a unit no longer triggers a message */
        FLAG_GAUGE = 47,          /* the gauge shows how many more units must be defeated until Shimadsu comes */
        FLAG_PANEL = 48           /* the panel at the start is shown */
    };

private:
    u32 oldDieNum;                          /* 0x290 */
    u32 dieNum;                             /* 0x294: number of defeated units */
    cEmGroupInfo::EM_INFO *unitInfo[UNIT_NUM]; /* 0x298: the leader of each unit */
    cEv005_Hit_A evHitA;                    /* 0x300 */
    cEv005_Hit_B evHitB;                    /* 0x330 */
    cEv005_Hit_C evHitC;                    /* 0x360 */
    cEv005_BossAppear evBossAppear;         /* 0x390 */
    cEv005_BossDie evBossDie;               /* 0x3C0 */
    cEv005_Win evWin;                       /* 0x3F0 */
    cEv005_BossApproach evBossApproach;     /* 0x420 */
};

#endif
