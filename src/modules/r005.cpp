/* The battle against Shimadsu, the master of ambushes: most of his units appear only when the player comes near. */
#include "r005.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScroll.h"
#include "global.h"
#include "main.h"

/* The units that the events move. */
enum
{
    UNIT_SHIMADSU = 9,
    UNIT_MIKATA_0 = 10, /* allies; they do not count for the gauge */
    UNIT_MIKATA_1 = 11
};

/* What UnitSet() makes appear. */
enum
{
    SET_HIT_A = 1,
    SET_HIT_C = 2,
    SET_UNIT = 3,      /* 3 to 11: the ambushes of FLAG_UNIT */
    SET_ALL = 12,      /* all that are left, and Shimadsu */
    SET_SHIMADSU = 13
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201, /* a warning of ambushes */
    MSG_HIT_A = 203,
    MSG_HIT_B = 204,
    MSG_HIT_C = 205,
    MSG_DIE_5 = 206,
    MSG_ALL_DIE_0 = 207,
    MSG_ALL_DIE_1 = 208, /* Shimadsu now comes himself */
    MSG_SHIMADSU = 209,  /* he is here */
    MSG_TIME_OVER = 210, /* he orders the attack */
    MSG_ATTACK = 211,    /* all his units attack */
    MSG_AMBUSH = 212,    /* an ambush has appeared */
    MSG_DIE_8 = 213      /* he begins to doubt */
};

/* The number of defeated units that brings Shimadsu. */
#define DIE_NUM_MAX 16

/* How long Shimadsu waits: seven minutes */
#define BOSS_WAIT_TIME 25200

#define EM_SHIMADSU 251

/* Where Shimadsu appears: one of these positions at random. */
static VEC bossPos[4] = {
    { 2050.0f, 410.0f, 2900.0f, 1.0f },
    { 3000.0f, 420.0f, 3000.0f, 1.0f },
    { 2400.0f, 470.0f, 2000.0f, 1.0f },
    { 900.0f, 470.0f, 800.0f, 1.0f }
};

/* The leader of each unit. */
static s16 unitEmId[UNIT_NUM] = {
    3, 27, 59, 115, 156, 187, 203, 219, 235, 251, 252, 261, 270,
    291, 307, 328, 339, 350, 366, 377, 388, 414, 435, 456, 466
};

inline void r005::unit_die_check_init()
{
    for (u32 i = 0; i < UNIT_NUM; i++)
        unitInfo[i] = pEmGroupInfo->getEmGroup_Unique_em_id(unitEmId[i]);
}

void cEv005_Hit_A::Event_End()
{
    Scenario->call_Msg(MSG_HIT_A, 0);
    Flg_on(Sys.roomFlag, r005::FLAG_HIT_A);
}

void cEv005_Hit_B::Event_End()
{
    Scenario->call_Msg(MSG_HIT_B, 0);
    Scenario->revive_Hit_Obj_Event(r005::FLAG_HIT_B, 0);
}

void cEv005_Hit_C::Event_End()
{
    Scenario->call_Msg(MSG_HIT_C, 0);
    Flg_on(Sys.roomFlag, r005::FLAG_HIT_C);
    Scenario->revive_Hit_Obj_Event(r005::FLAG_EVT_HIT_C, 0);
}

void cEv005_BossAppear::Event_Init()
{
    EmCtrl.emDrawMax = 16;
    Scenario->change_StageBGM(40, 90, 180, 1);
    Flg_off(Sys.roomFlag, r005::FLAG_COUNT_END);
    Flg_off(Sys.roomFlag, r005::FLAG_GAUGE);
}

void cEv005_BossAppear::Event_End()
{
    Scenario->revive_Dead_or_Alive(r005::FLAG_BOSS_DIE, 1);
}

void cEv005_BossAppear::Event_FinalEnd()
{
    Flg_on(Sys.roomFlag, r005::FLAG_BOSS_APPEARED);
}

void cEv005_BossDie::Event_End()
{
    Flg_on(Sys.roomFlag, r005::FLAG_WIN);
}

void cEv005_Win::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

void cEv005_BossApproach::Event_Init()
{
    Scenario->change_StageBGM(40, 90, 180, 1);
}

r005::r005()
{
}

r005::~r005()
{
}

/* When the player comes near one of three units, FLAG_UNIT makes the units that belong to it appear; the other six
   ambushes appear when he comes near their place. Shimadsu is hidden until enough units
   are defeated or his time (BOSS_WAIT_TIME) is over. */
void r005::r_Initialize()
{
    set_All_Event_Num(7);
    set_Event(FLAG_EVT_HIT_A, &evHitA, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_HIT_B, &evHitB, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_HIT_C, &evHitC, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BOSS_APPEAR, &evBossAppear, 2094, 2354, NULL);
    set_Event(FLAG_BOSS_DIE, &evBossDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_WIN, &evWin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BOSS_APPROACH, &evBossApproach, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_BOSS_DIE, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_WIN, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[1] = { { EM_SHIMADSU, FLAG_BOSS_DIE, 0 } };
    set_Dead_or_Alive(1, deadOrAlive);

    CHRCHCKSETONLY charaRange[10] = {
        { 3, FLAG_UNIT + 0, CHR_CHECK_ON | CHR_CHECK_GROUP },
        { 27, FLAG_UNIT + 1, CHR_CHECK_ON | CHR_CHECK_GROUP },
        { 115, FLAG_UNIT + 2, CHR_CHECK_ON | CHR_CHECK_GROUP },
        { 156, FLAG_UNIT + 3, CHR_CHECK_ON | CHR_CHECK_GROUP },
        { 235, FLAG_UNIT + 4, CHR_CHECK_ON | CHR_CHECK_GROUP },
        { 350, FLAG_UNIT + 5, CHR_CHECK_ON | CHR_CHECK_GROUP },
        { 388, FLAG_UNIT + 6, CHR_CHECK_ON | CHR_CHECK_GROUP },
        { 414, FLAG_UNIT + 7, CHR_CHECK_ON | CHR_CHECK_GROUP },
        { 435, FLAG_UNIT + 8, CHR_CHECK_ON | CHR_CHECK_GROUP },
        { EM_SHIMADSU, FLAG_BOSS_APPROACH, 0 }
    };
    set_Chara_range(10, charaRange);

    HOESETONLY hitObj[7] = {
        { FLAG_EVT_HIT_A, 0, HIT_OBJ_NORMAL },
        { FLAG_HIT_B, 3, HIT_OBJ_NORMAL },
        { FLAG_HIT_B, 4, HIT_OBJ_NORMAL },
        { FLAG_HIT_B, 5, HIT_OBJ_NORMAL },
        { FLAG_HIT_B, 6, HIT_OBJ_NORMAL },
        { FLAG_EVT_HIT_C, 1, HIT_OBJ_NORMAL },
        { FLAG_EVT_HIT_C, 2, HIT_OBJ_NORMAL }
    };
    set_Hit_Obj_Event(7, hitObj);

    pEmGroupInfo->unitDispSet(UNIT_SHIMADSU, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_SHIMADSU, 0, 0);
    pEmGroupInfo->unitDispSet(8, 0);
    pEmGroupInfo->unitNaviMapDispSet(8, 0, 0);
    dieNum = 0;
    oldDieNum = 0;
    unit_die_check_init();
}

void r005::r_Release()
{
}

void r005::StartEvt_Init()
{
}

void r005::StartEvt_End()
{
    call_Msg(MSG_START_0, 0);
    call_Msg(MSG_START_1, 0);
    Flg_on(Sys.roomFlag, FLAG_START_MSG);
    Set_TimeEvent(FLAG_TIME_OVER, BOSS_WAIT_TIME);
}

void r005::r_Move()
{
    MsgCtrl();
    UnitCtrl();
}

void r005::r_NotStopEvent_Move()
{
    RemainCtrl();
}

void r005::MsgCtrl()
{
    if (Flg_ck(Sys.roomFlag, FLAG_START_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_START_1) != 1) {
        setMissionPanel(3, 0);
        Flg_on(Sys.roomFlag, FLAG_PANEL);
        Flg_off(Sys.roomFlag, FLAG_START_MSG);
    } else if (Flg_ck(Sys.roomFlag, FLAG_HIT_A)) {
        UnitSet(SET_HIT_A);
        Flg_off(Sys.roomFlag, FLAG_HIT_A);
    } else if (Flg_ck(Sys.roomFlag, FLAG_HIT_C)) {
        UnitSet(SET_HIT_C);
        Flg_off(Sys.roomFlag, FLAG_HIT_C);
    } else if (Flg_ck(Sys.roomFlag, FLAG_ALL_DIE_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ALL_DIE_0) != 1) {
        call_Msg(MSG_ALL_DIE_1, 0);
        Flg_off(Sys.roomFlag, FLAG_ALL_DIE_MSG);
        Flg_on(Sys.roomFlag, FLAG_BOSS_MSG);
    } else if (Flg_ck(Sys.roomFlag, FLAG_BOSS_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ALL_DIE_1) != 1) {
        Flg_on(Sys.roomFlag, FLAG_BOSS_APPEAR);
        Flg_off(Sys.roomFlag, FLAG_BOSS_MSG);
    } else if (Flg_ck(Sys.roomFlag, FLAG_TIME_OVER_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_TIME_OVER) != 1) {
        Flg_on(Sys.roomFlag, FLAG_BOSS_APPEAR);
        Flg_off(Sys.roomFlag, FLAG_TIME_OVER_MSG);
    } else if (Flg_ck(Sys.roomFlag, FLAG_BGM_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_DIE_8) != 1) {
        Scenario->change_StageBGM(33, 60, 100, 1);
        Flg_off(Sys.roomFlag, FLAG_BGM_MSG);
    }
}

void r005::UnitCtrl()
{
    for (u32 i = FLAG_UNIT; i < FLAG_UNIT_END; i++) {
        if (Flg_ck(Sys.roomFlag, i)) {
            Flg_off(Sys.roomFlag, i);
            UnitSet(i - FLAG_UNIT + SET_UNIT);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_TIME_OVER)) {
        Flg_off(Sys.roomFlag, FLAG_TIME_OVER);
        if (!Flg_ck(Sys.roomFlag, FLAG_COUNT_END)) {
            call_Msg(MSG_TIME_OVER, 0);
            Flg_on(Sys.roomFlag, FLAG_TIME_OVER_MSG);
            Flg_on(Sys.roomFlag, FLAG_COUNT_END);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_BOSS_APPEARED)) {
        Flg_off(Sys.roomFlag, FLAG_BOSS_APPEARED);
        if (Flg_ck(Sys.roomFlag, FLAG_DIE_ALL)) {
            UnitSet(SET_ALL);
            call_Msg(MSG_SHIMADSU, 0);
        } else {
            UnitSet(SET_ALL);
            call_Msg(MSG_ATTACK, 0);
        }
        pEmGroupInfo->setNaviMapEffect(UNIT_SHIMADSU, cEmGroupInfo::NAVI_EFFECT_SHORT);
    }
}

/* Makes the hidden units of an ambush appear, in the battle and on the map. no: one of SET_... */
void r005::UnitSet(u32 no)
{
    if (no >= SET_HIT_A && no < SET_ALL)
        call_Msg(MSG_AMBUSH, 0);
    switch (no) {
    case 0:
        break;
    case SET_HIT_A:
        pEmGroupInfo->unitDispSet(5, 1);
        pEmGroupInfo->unitDispSet(15, 1);
        pEmGroupInfo->unitDispSet(16, 1);
        pEmGroupInfo->unitNaviMapDispSet(5, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(15, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(16, 1, 1);
        break;
    case SET_HIT_C:
        pEmGroupInfo->unitDispSet(6, 1);
        pEmGroupInfo->unitDispSet(7, 1);
        pEmGroupInfo->unitNaviMapDispSet(6, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(7, 1, 1);
        break;
    case SET_UNIT + 0:
        pEmGroupInfo->unitDispSet(12, 1);
        pEmGroupInfo->unitDispSet(13, 1);
        pEmGroupInfo->unitDispSet(14, 1);
        pEmGroupInfo->unitNaviMapDispSet(12, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(13, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(14, 1, 1);
        break;
    case SET_UNIT + 1:
        pEmGroupInfo->unitDispSet(18, 1);
        pEmGroupInfo->unitDispSet(19, 1);
        pEmGroupInfo->unitNaviMapDispSet(18, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(19, 1, 1);
        break;
    case SET_UNIT + 2:
        pEmGroupInfo->unitDispSet(23, 1);
        pEmGroupInfo->unitDispSet(24, 1);
        pEmGroupInfo->unitNaviMapDispSet(23, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(24, 1, 1);
        break;
    case SET_UNIT + 3:
        pEmGroupInfo->unitDispSet(4, 1);
        pEmGroupInfo->unitNaviMapDispSet(4, 1, 1);
        break;
    case SET_UNIT + 4:
        pEmGroupInfo->unitDispSet(8, 1);
        pEmGroupInfo->unitNaviMapDispSet(8, 1, 1);
        break;
    case SET_UNIT + 5:
        pEmGroupInfo->unitDispSet(17, 1);
        pEmGroupInfo->unitNaviMapDispSet(17, 1, 1);
        break;
    case SET_UNIT + 6:
        pEmGroupInfo->unitDispSet(20, 1);
        pEmGroupInfo->unitNaviMapDispSet(20, 1, 1);
        break;
    case SET_UNIT + 7:
        pEmGroupInfo->unitDispSet(21, 1);
        pEmGroupInfo->unitNaviMapDispSet(21, 1, 1);
        break;
    case SET_UNIT + 8:
        pEmGroupInfo->unitDispSet(22, 1);
        pEmGroupInfo->unitNaviMapDispSet(22, 1, 1);
        break;
    case SET_ALL:
        if (unit_die_check(UNIT_SHIMADSU))
            break;
        for (u32 i = 0; i < UNIT_NUM; i++) {
            switch (i) {
            case UNIT_SHIMADSU:
            case UNIT_MIKATA_0:
            case UNIT_MIKATA_1:
                break;
            default:
                if (unit_die_check(i))
                    break;
                VEC pos;
                u32 side;
                if (!pEmGroupInfo->getUnitPos_NaviMap(i, pos, side)) {
                    pEmGroupInfo->unitDispSet(i, 1);
                    pEmGroupInfo->unitNaviMapDispSet(i, 1, 1);
                }
                break;
            }
        }
        for (u32 i = FLAG_UNIT; i < FLAG_UNIT_END; i++)
            revive_Chara_range(i, 0);
        for (u32 i = FLAG_EVT_HIT_A; i <= FLAG_EVT_HIT_C; i++)
            revive_Hit_Obj_Event(i, 0);
        Flg_off(Sys.roomFlag, FLAG_HIT_A);
        Flg_off(Sys.roomFlag, FLAG_HIT_C);
        Flg_off(Sys.roomFlag, FLAG_ALL_DIE_MSG);
        Flg_off(Sys.roomFlag, FLAG_BOSS_MSG);
        /* Shimadsu appears too */
        /* fall through */
    case SET_SHIMADSU:
        if (!Flg_ck(Sys.roomFlag, FLAG_BOSS_SET)) {
            pEmGroupInfo->Unit_warp_Unit(UNIT_SHIMADSU, bossPos[GameRnd() & 3]);
            pEmGroupInfo->unitDispSet(UNIT_SHIMADSU, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_SHIMADSU, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_SHIMADSU, cEmGroupInfo::NAVI_EFFECT_SHORT);
            Flg_on(Sys.roomFlag, FLAG_BOSS_SET);
        }
        break;
    }
}

/* Counts the defeated units for the gauge; at 5 and 8 of them a message is due, at DIE_NUM_MAX the last one,
   and the time stops. */
void r005::RemainCtrl()
{
    if (Flg_ck(Sys.roomFlag, FLAG_BOSS_SET))
        return;
    if (Flg_ck(Sys.roomFlag, FLAG_PANEL) && !isMissionPanelMode()) {
        Flg_on(Sys.roomFlag, FLAG_GAUGE);
        Game.get_pRoom()->get_pCockpit()->setMultiGaugeMax(DIE_NUM_MAX);
        Flg_off(Sys.roomFlag, FLAG_PANEL);
    }
    oldDieNum = dieNum;
    dieNum = 0;
    for (u32 i = 0; i < UNIT_NUM; i++) {
        switch (i) {
        case UNIT_SHIMADSU:
        case UNIT_MIKATA_0:
        case UNIT_MIKATA_1:
            break;
        default:
            if (unit_die_check(i))
                dieNum++;
            break;
        }
    }
    f32 remain = (f32)DIE_NUM_MAX - dieNum;
    remain = remain > 0.0f ? remain : 0.0f;
    if (Flg_ck(Sys.roomFlag, FLAG_GAUGE))
        Game.get_pRoom()->get_pCockpit()->setMultiGauge(remain);
    if (dieNum > oldDieNum) {
        if (dieNum >= DIE_NUM_MAX)
            set_SpecialMission(1);
        if (!Flg_ck(Sys.roomFlag, FLAG_COUNT_END)) {
            if (!Flg_ck(Sys.roomFlag, FLAG_DIE_5) && dieNum >= 5) {
                call_Msg(MSG_DIE_5, 0);
                Flg_on(Sys.roomFlag, FLAG_DIE_5);
            }
            if (!Flg_ck(Sys.roomFlag, FLAG_DIE_8) && dieNum >= 8) {
                Scenario->call_Msg(MSG_DIE_8, 0);
                Flg_on(Sys.roomFlag, FLAG_DIE_8);
                Flg_on(Sys.roomFlag, FLAG_BGM_MSG);
            }
            if (!Flg_ck(Sys.roomFlag, FLAG_DIE_11) && dieNum >= 11)
                Flg_on(Sys.roomFlag, FLAG_DIE_11);
            if (!Flg_ck(Sys.roomFlag, FLAG_DIE_ALL) && dieNum >= DIE_NUM_MAX) {
                call_Msg(MSG_ALL_DIE_0, 0);
                Flg_on(Sys.roomFlag, FLAG_DIE_ALL);
                Flg_on(Sys.roomFlag, FLAG_ALL_DIE_MSG);
                Cancel_TimeEvent(FLAG_TIME_OVER);
                Flg_on(Sys.roomFlag, FLAG_COUNT_END);
            }
        }
    }
}
