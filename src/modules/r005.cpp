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
    UNIT_BOSS = 9,
    UNIT_GUARD_0 = 10, /* they stay with the boss and do not count for the gauge */
    UNIT_GUARD_1 = 11
};

/* So many beaten units bring the boss. */
#define DIE_NUM_MAX 16

/* How long the boss waits. */
#define BOSS_WAIT_TIME 25200

#define EM_BOSS 251

/* Where the boss appears, one place by chance. */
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
    Scenario->call_Msg(203, 0);
    Flg_on(Sys.roomFlag, r005::FLAG_HIT_A);
}

void cEv005_Hit_B::Event_End()
{
    Scenario->call_Msg(204, 0);
    Scenario->revive_Hit_Obj_Event(r005::FLAG_HIT_B, 0);
}

void cEv005_Hit_C::Event_End()
{
    Scenario->call_Msg(205, 0);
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

void r005::r_Initialize()
{
    set_All_Event_Num(7);
    set_Event(FLAG_EVT_HIT_A, &evHitA, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_HIT_B, &evHitB, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_EVT_HIT_C, &evHitC, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_BOSS_APPEAR, &evBossAppear, 2094, 2354, NULL);
    set_Event(FLAG_BOSS_DIE, &evBossDie, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_WIN, &evWin, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_BOSS_APPROACH, &evBossApproach, 0xffffffff, 0xffffffff, NULL);
    set_Evt_Spflag(FLAG_BOSS_DIE, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_WIN, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[1] = { { EM_BOSS, FLAG_BOSS_DIE, 0 } };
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
        { EM_BOSS, FLAG_BOSS_APPROACH, 0 }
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

    pEmGroupInfo->unitDispSet(UNIT_BOSS, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_BOSS, 0, 0);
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
    call_Msg(200, 0);
    call_Msg(201, 0);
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
    if (Flg_ck(Sys.roomFlag, FLAG_START_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(201) != 1) {
        setMissionPanel(3, 0);
        Flg_on(Sys.roomFlag, FLAG_PANEL);
        Flg_off(Sys.roomFlag, FLAG_START_MSG);
    } else if (Flg_ck(Sys.roomFlag, FLAG_HIT_A)) {
        UnitSet(1);
        Flg_off(Sys.roomFlag, FLAG_HIT_A);
    } else if (Flg_ck(Sys.roomFlag, FLAG_HIT_C)) {
        UnitSet(2);
        Flg_off(Sys.roomFlag, FLAG_HIT_C);
    } else if (Flg_ck(Sys.roomFlag, FLAG_ALL_DIE_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(207) != 1) {
        call_Msg(208, 0);
        Flg_off(Sys.roomFlag, FLAG_ALL_DIE_MSG);
        Flg_on(Sys.roomFlag, FLAG_BOSS_MSG);
    } else if (Flg_ck(Sys.roomFlag, FLAG_BOSS_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(208) != 1) {
        Flg_on(Sys.roomFlag, FLAG_BOSS_APPEAR);
        Flg_off(Sys.roomFlag, FLAG_BOSS_MSG);
    } else if (Flg_ck(Sys.roomFlag, FLAG_TIME_OVER_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(210) != 1) {
        Flg_on(Sys.roomFlag, FLAG_BOSS_APPEAR);
        Flg_off(Sys.roomFlag, FLAG_TIME_OVER_MSG);
    } else if (Flg_ck(Sys.roomFlag, FLAG_BGM_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(213) != 1) {
        Scenario->change_StageBGM(33, 60, 100, 1);
        Flg_off(Sys.roomFlag, FLAG_BGM_MSG);
    }
}

void r005::UnitCtrl()
{
    for (u32 i = FLAG_UNIT; i < FLAG_UNIT_END; i++) {
        if (Flg_ck(Sys.roomFlag, i)) {
            Flg_off(Sys.roomFlag, i);
            UnitSet(i - FLAG_UNIT + 3);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_TIME_OVER)) {
        Flg_off(Sys.roomFlag, FLAG_TIME_OVER);
        if (!Flg_ck(Sys.roomFlag, FLAG_COUNT_END)) {
            call_Msg(210, 0);
            Flg_on(Sys.roomFlag, FLAG_TIME_OVER_MSG);
            Flg_on(Sys.roomFlag, FLAG_COUNT_END);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_BOSS_APPEARED)) {
        Flg_off(Sys.roomFlag, FLAG_BOSS_APPEARED);
        if (Flg_ck(Sys.roomFlag, FLAG_DIE_ALL)) {
            UnitSet(12);
            call_Msg(209, 0);
        } else {
            UnitSet(12);
            call_Msg(211, 0);
        }
        pEmGroupInfo->setNaviMapEffect(UNIT_BOSS, cEmGroupInfo::NAVI_EFFECT_SHORT);
    }
}

/* 1 to 11: an army comes; 12: all that are left come, then the boss; 13: the boss comes. */
void r005::UnitSet(u32 no)
{
    if (no >= 1 && no < 12)
        call_Msg(212, 0);
    switch (no) {
    case 0:
        break;
    case 1:
        pEmGroupInfo->unitDispSet(5, 1);
        pEmGroupInfo->unitDispSet(15, 1);
        pEmGroupInfo->unitDispSet(16, 1);
        pEmGroupInfo->unitNaviMapDispSet(5, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(15, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(16, 1, 1);
        break;
    case 2:
        pEmGroupInfo->unitDispSet(6, 1);
        pEmGroupInfo->unitDispSet(7, 1);
        pEmGroupInfo->unitNaviMapDispSet(6, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(7, 1, 1);
        break;
    case 3:
        pEmGroupInfo->unitDispSet(12, 1);
        pEmGroupInfo->unitDispSet(13, 1);
        pEmGroupInfo->unitDispSet(14, 1);
        pEmGroupInfo->unitNaviMapDispSet(12, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(13, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(14, 1, 1);
        break;
    case 4:
        pEmGroupInfo->unitDispSet(18, 1);
        pEmGroupInfo->unitDispSet(19, 1);
        pEmGroupInfo->unitNaviMapDispSet(18, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(19, 1, 1);
        break;
    case 5:
        pEmGroupInfo->unitDispSet(23, 1);
        pEmGroupInfo->unitDispSet(24, 1);
        pEmGroupInfo->unitNaviMapDispSet(23, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(24, 1, 1);
        break;
    case 6:
        pEmGroupInfo->unitDispSet(4, 1);
        pEmGroupInfo->unitNaviMapDispSet(4, 1, 1);
        break;
    case 7:
        pEmGroupInfo->unitDispSet(8, 1);
        pEmGroupInfo->unitNaviMapDispSet(8, 1, 1);
        break;
    case 8:
        pEmGroupInfo->unitDispSet(17, 1);
        pEmGroupInfo->unitNaviMapDispSet(17, 1, 1);
        break;
    case 9:
        pEmGroupInfo->unitDispSet(20, 1);
        pEmGroupInfo->unitNaviMapDispSet(20, 1, 1);
        break;
    case 10:
        pEmGroupInfo->unitDispSet(21, 1);
        pEmGroupInfo->unitNaviMapDispSet(21, 1, 1);
        break;
    case 11:
        pEmGroupInfo->unitDispSet(22, 1);
        pEmGroupInfo->unitNaviMapDispSet(22, 1, 1);
        break;
    case 12:
        if (unit_die_check(UNIT_BOSS))
            break;
        for (u32 i = 0; i < UNIT_NUM; i++) {
            switch (i) {
            case UNIT_BOSS:
            case UNIT_GUARD_0:
            case UNIT_GUARD_1:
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
        for (u32 i = 0; i < 3; i++)
            revive_Hit_Obj_Event(i, 0);
        Flg_off(Sys.roomFlag, FLAG_HIT_A);
        Flg_off(Sys.roomFlag, FLAG_HIT_C);
        Flg_off(Sys.roomFlag, FLAG_ALL_DIE_MSG);
        Flg_off(Sys.roomFlag, FLAG_BOSS_MSG);
        /* and the boss himself */
    case 13:
        if (!Flg_ck(Sys.roomFlag, FLAG_BOSS_SET)) {
            pEmGroupInfo->Unit_warp_Unit(UNIT_BOSS, bossPos[GameRnd() & 3]);
            pEmGroupInfo->unitDispSet(UNIT_BOSS, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_BOSS, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_BOSS, cEmGroupInfo::NAVI_EFFECT_SHORT);
            Flg_on(Sys.roomFlag, FLAG_BOSS_SET);
        }
        break;
    }
}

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
        case UNIT_BOSS:
        case UNIT_GUARD_0:
        case UNIT_GUARD_1:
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
                call_Msg(206, 0);
                Flg_on(Sys.roomFlag, FLAG_DIE_5);
            }
            if (!Flg_ck(Sys.roomFlag, FLAG_DIE_8) && dieNum >= 8) {
                Scenario->call_Msg(213, 0);
                Flg_on(Sys.roomFlag, FLAG_DIE_8);
                Flg_on(Sys.roomFlag, FLAG_BGM_MSG);
            }
            if (!Flg_ck(Sys.roomFlag, FLAG_DIE_11) && dieNum >= 11)
                Flg_on(Sys.roomFlag, FLAG_DIE_11);
            if (!Flg_ck(Sys.roomFlag, FLAG_DIE_ALL) && dieNum >= DIE_NUM_MAX) {
                call_Msg(207, 0);
                Flg_on(Sys.roomFlag, FLAG_DIE_ALL);
                Flg_on(Sys.roomFlag, FLAG_ALL_DIE_MSG);
                Cancel_TimeEvent(FLAG_TIME_OVER);
                Flg_on(Sys.roomFlag, FLAG_COUNT_END);
            }
        }
    }
}
