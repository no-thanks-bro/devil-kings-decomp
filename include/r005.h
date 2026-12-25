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

/* Here nobody comes, Shimadsu only laughs. */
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

/* Shimadsu comes himself: enough units are beaten, or he has waited long enough. */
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

/* Not used: nothing switches the watch on Shimadsu on. */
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

/* The land of Shimadsu, the master of ambushes: most of his units appear only when the player comes near. */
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
        FLAG_UNIT = 16,           /* 16 to 24: the player came near a unit, the next ones appear */
        FLAG_UNIT_END = 25,
        FLAG_TIME_OVER = 32,      /* Shimadsu does not wait any longer: all that are left attack */
        FLAG_START_MSG = 33,      /* the panel follows as soon as the message at the start was shown */
        FLAG_HIT_A = 34,
        FLAG_HIT_C = 35,
        FLAG_ALL_DIE_MSG = 36,    /* one message after the other, until Shimadsu comes */
        FLAG_BOSS_MSG = 37,
        FLAG_TIME_OVER_MSG = 38,
        FLAG_BGM_MSG = 39,
        FLAG_DIE_5 = 40,          /* so many units are beaten; for 11 nothing is said */
        FLAG_DIE_8 = 41,
        FLAG_DIE_11 = 42,
        FLAG_DIE_ALL = 43,
        FLAG_BOSS_SET = 44,       /* Shimadsu is in the field */
        FLAG_BOSS_APPEARED = 45,
        FLAG_COUNT_END = 46,      /* beaten units bring no messages any more */
        FLAG_GAUGE = 47,          /* the gauge shows how many units are left */
        FLAG_PANEL = 48           /* the panel at the start is shown */
    };

private:
    u32 oldDieNum;                          /* 0x290 */
    u32 dieNum;                             /* 0x294: beaten units */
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
