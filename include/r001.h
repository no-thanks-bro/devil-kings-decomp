#ifndef R001_H
#define R001_H

#include "RoomBase.h"
#include "cEmCtrl.h"
#include "cScrSet.h"
#include "global.h"
#include "main.h"

/* The models of the room (cScrSet::mdl). Those with .._OPEN appear when the gate has opened. */
enum R001_MDL
{
    MDL_GATE_1 = 0,
    MDL_GATE_1_EVT = 1, /* the gate shown during the event; the same for 2 and 3 */
    MDL_GATE_1_OPEN = 2,
    MDL_GATE_2 = 3,
    MDL_GATE_2_EVT = 4,
    MDL_GATE_2_OPEN = 5,
    MDL_GATE_3 = 6,
    MDL_GATE_3_EVT = 7,
    MDL_GATE_3_OPEN = 8
};

/* The flags of this room (SYSTEM_WORK::roomFlag). 0 to 5 are its events. */
enum R001_FLAG
{
    /* each of these starts the event of its number (set_Event) */
    FLAG_DOOR0 = 0,
    FLAG_DOOR1 = 1,
    FLAG_ITSUKI_APPR0 = 2,
    FLAG_ITSUKI_DIE0 = 3,
    FLAG_ITSUKI_APPR1 = 4,
    FLAG_ITSUKI_DIE1 = 5,
    FLAG_FOG_ON = 6, /* the thin fog starts, when a snowstorm is over */
    FLAG_FOG_OFF = 7,
    FLAG_STORM_ON = 8,
    FLAG_STORM_OFF = 9,
    FLAG_CALM_A = 11, /* the snowstorm of an ambush is over */
    FLAG_CALM_B = 12,
    FLAG_CALM_C = 13,
    FLAG_CALM_D = 14,
    FLAG_HIT_A_0 = 16, /* the player touches one of the trigger points of ambush A */
    FLAG_HIT_A_1 = 17,
    FLAG_HIT_B = 18,
    FLAG_HIT_C = 19,
    FLAG_HIT_D_0 = 20,
    FLAG_HIT_D_1 = 21,
    FLAG_HIT_D_2 = 22,
    FLAG_HIT_D_3 = 23,
    FLAG_AMBUSH_A = 24, /* the enemies appear */
    FLAG_AMBUSH_B = 25,
    FLAG_AMBUSH_C = 26,
    FLAG_AMBUSH_D = 27,
    FLAG_MARCH_WAIT = 28, /* the allies march as soon as their message is shown */
    FLAG_DIE_0 = 34,      /* a commander is defeated, allies can come */
    FLAG_DIE_1 = 35,
    FLAG_DIE_2 = 36,
    FLAG_MARCH_0 = 38, /* the allies march */
    FLAG_MARCH_1 = 39,
    FLAG_CLEAR = 40, /* 9 flags that are cleared at the start */
    FLAG_CLEAR_NUM = 9,
    FLAG_STORM = 49,         /* the snowstorm can be heard */
    FLAG_RESCUE_0_WAIT = 50, /* allies come as soon as the message is shown */
    FLAG_RESCUE_1_WAIT = 51,
    FLAG_RESCUE_2_WAIT = 52,
    FLAG_RESCUE_3_WAIT = 53,
    FLAG_RESCUE_4_WAIT = 54,
    FLAG_RESCUE_5_WAIT = 55,
    FLAG_RESCUE_6_WAIT = 56,
    FLAG_RESCUE_0 = 57, /* they have arrived */
    FLAG_RESCUE_1 = 58,
    FLAG_RESCUE_2 = 59,
    FLAG_RESCUE_3 = 60,
    FLAG_RESCUE_4 = 61,
    FLAG_RESCUE_5 = 62,
    FLAG_RESCUE_6 = 63
};

/* Itsuki and her unit. */
enum
{
    UNIT_ITSUKI = 9,
    EM_ITSUKI = 259
};

/* The messages of the stage */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201,        /* no text */
    MSG_AIM = 202,            /* "Defeat Puff!", which is Itsuki */
    MSG_HIT_A_0 = 203,        /* the snowstorm of the first ambush starts */
    MSG_HIT_A_1 = 204,        /* only LORD_MASAMUNE has a text here */
    MSG_AMBUSH_A = 205,       /* the four ambushes */
    MSG_AMBUSH_B_0 = 206,
    MSG_AMBUSH_B_1 = 207,     /* no text */
    MSG_AMBUSH_C = 208,
    MSG_AMBUSH_D_0 = 209,
    MSG_AMBUSH_D_1 = 210,     /* no text */
    MSG_ITSUKI_FLEES_0 = 211, /* she retreats into her village */
    MSG_ITSUKI_FLEES_1 = 212
};

class cR001_Ev09_DOOR : public cREvt
{
public:
    cR001_Ev09_DOOR() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cR001_Ev10_DOOR : public cREvt
{
public:
    cR001_Ev10_DOOR() {}
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

class cR001_ITSUKI_APPR0 : public cREvt
{
public:
    virtual void Event_Init()
    {
        Scenario->change_StageBGM(41, 90, 180, 1);
    }
    virtual void Event_End()
    {
        EmCtrl.emDrawMax = 15;
        Scenario->revive_Dead_or_Alive(FLAG_ITSUKI_DIE0, 1);
    }
    virtual void Event_FinalEnd()
    {
        pEmGroupInfo->unitDispSet(UNIT_ITSUKI, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_ITSUKI, 1, 1);
    }
};

class cR001_ITSUKI_APPR1 : public cREvt
{
public:
    virtual void Event_Init()
    {
        Scenario->change_StageBGM(41, 90, 180, 1);
    }
    virtual void Event_End()
    {
        EmCtrl.emDrawMax = 15;
        Scenario->revive_Dead_or_Alive(FLAG_ITSUKI_DIE1, 1);
    }
    virtual void Event_FinalEnd()
    {
        pEmGroupInfo->unitDispSet(UNIT_ITSUKI, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_ITSUKI, 1, 1);
    }
};

class cR001_ITSUKI_DIE0 : public cREvt
{
public:
    virtual void Event_Init()
    {
        Scenario->change_StageBGM(30, 80, 160, 1);
    }
    virtual void Event_End()
    {
        cScrSetMdl *mdl;

        Scenario->call_GateOpMsg(3);
        mdl = pScrSetWork->mdl[MDL_GATE_3];
        mdl->Forced_Hide_On();
        mdl = pScrSetWork->mdl[MDL_GATE_3_EVT];
        mdl->Forced_Hide_On();
        mdl = pScrSetWork->mdl[MDL_GATE_3_OPEN];
        mdl->Forced_Hide_Off();
        Scenario->call_Msg(MSG_ITSUKI_FLEES_0, 0);
        Scenario->call_Msg(MSG_ITSUKI_FLEES_1, 0);
        VEC pos = { 4247.0f, 0.0f, 3008.0f };
        pEmGroupInfo->Unit_warp_Unit(UNIT_ITSUKI, pos);
        pEmGroupInfo->groupRevival(EM_ITSUKI);
        pEmGroupInfo->set_EmInfo_KeyFlag_uniq(EM_ITSUKI, cEmGroupInfo::KEY_BUSYOU, 0);
        Scenario->revive_Chara_range(FLAG_ITSUKI_APPR1, 1);
        pEmGroupInfo->set_NotCallMsg(EM_ITSUKI, 0);
        Scenario->set_BossDieCam(1);
        pEmGroupInfo->setAtkTblNo(EM_ITSUKI, 1);
        EmCtrl.emDrawMax = 18;
    }
    virtual void Event_FinalEnd()
    {
        pEmGroupInfo->Set_MaviWall(MDL_GATE_3_EVT, 0, true);
    }
};

class cR001_ITSUKI_DIE1 : public cREvt
{
public:
    virtual void Event_End()
    {
        Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
    }
};

/* Itsuki's snowy land. Enemies wait in ambush four times, and each ambush starts a snowstorm. */
class r001 : public RoomBase
{
public:
    r001();
    virtual ~r001();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual void r_NotStopPause_Move();
    void r001_check_eventA();
    void r001_check_eventB();
    void r001_check_eventC();
    void r001_check_eventD();
    void r001_efct_set();
    void r001_efct_unset();
    void r001_navi_mark_set(u32 off);
    void checkRescue();
    /* True with a probability of rate percent. */
    int RND100(f32 rate) { return GameRnd() <= (u32)(rate * 255.0f / 100.0f); }
    int die_check(u32 no)
    {
        if (emInfo[no] == NULL)
            return 0;
        if (emInfo[no]->flag & cEmGroupInfo::EM_INFO_DEAD)
            return 1;
        return 0;
    }
    /* Makes the unit appear with a probability of rate percent. */
    int unit_set_ck(u32 unitNo, f32 rate)
    {
        if (RND100(rate)) {
            pEmGroupInfo->unitDispSet(unitNo, 1);
            pEmGroupInfo->unitNaviMapDispSet(unitNo, 1, 1);
            return 1;
        }
        return 0;
    }

    enum
    {
        EM_NUM = 29
    };

private:
    cR001_Ev09_DOOR evDoor0;               /* 0x290 */
    cR001_Ev10_DOOR evDoor1;               /* 0x2C0 */
    cR001_ITSUKI_APPR0 evItsukiAppr0;      /* 0x2F0 */
    cR001_ITSUKI_DIE0 evItsukiDie0;        /* 0x320 */
    cR001_ITSUKI_APPR1 evItsukiAppr1;      /* 0x350 */
    cR001_ITSUKI_DIE1 evItsukiDie1;        /* 0x380 */
    cEmGroupInfo::EM_INFO *emInfo[EM_NUM]; /* 0x3B0: the leader of each unit */
    u32 snowSeFrame;                       /* 0x424: position in the cycle of the sound of the snow in the previous frame */
    u32 stormSeFrame;                      /* 0x428: the same for the storm */
};

#endif
