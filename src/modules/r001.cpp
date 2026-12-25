/* The battle against Itsuki in her snowy land. Four times enemies wait in ambush, and a snowstorm starts with them. */
#include "r001.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "cSndSE.h"
#include "global.h"
#include "main.h"
#include "sub.h"

/* The units that the events move. */
enum
{
    UNIT_MARCH_0 = 10,
    UNIT_MARCH_1 = 11,
    UNIT_RESCUE = 12, /* 7 allied units */
    UNIT_AMBUSH_A = 19,
    UNIT_AMBUSH_B = 24,
    UNIT_AMBUSH_C = 29,
    UNIT_AMBUSH_D = 33,
    UNIT_AMBUSH_END = 38
};

/* The sounds of the stage */
enum
{
    SE_SNOW = 32,
    SE_STORM = 33
};

/* The leader of each enemy unit, and the number of the unit. A slip: 117 is a soldier of unit 3, the leader of unit 4 is 119. */
u32 emuid_tbl[r001::EM_NUM] = {
    0, 20, 46, 78, 117, 145, 176, 202, 233, 259,
    406, 427, 443, 469, 495, 522, 548, 574, 590, 606,
    617, 628, 644, 655, 676, 692, 708, 719, 730,
};
u32 unit_id_tbl[r001::EM_NUM] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
    19, 20, 21, 22, 23, 24, 25, 26, 27, 28,
    29, 30, 31, 32, 33, 34, 35, 36, 37,
};

/* The nine flags from FLAG_CLEAR on. Nothing reads the table. */
u32 evflag_tbl[9] = { 40, 41, 42, 43, 44, 45, 46, 47, 48 };

void cR001_Ev09_DOOR::Event_End()
{
    cScrSetMdl *mdl;

    if (GameRnd() < 192) {
        Flg_on(Sys.roomFlag, FLAG_RESCUE_0_WAIT);
        Scenario->call_EngunToutyaku();
    }
    Scenario->call_GateOpMsg(1);
    mdl = pScrSetWork->mdl[MDL_GATE_1];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_1_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_1_OPEN];
    mdl->Forced_Hide_Off();
}

void cR001_Ev09_DOOR::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(MDL_GATE_1_EVT, 0, true);
}

void cR001_Ev10_DOOR::Event_End()
{
    cScrSetMdl *mdl;

    if (GameRnd() < 192) {
        Flg_on(Sys.roomFlag, FLAG_RESCUE_1_WAIT);
        Scenario->call_EngunToutyaku();
    }
    Scenario->call_GateOpMsg(2);
    mdl = pScrSetWork->mdl[MDL_GATE_2];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_2_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_2_OPEN];
    mdl->Forced_Hide_Off();
}

void cR001_Ev10_DOOR::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(MDL_GATE_2_EVT, 0, true);
}

r001::r001()
{
}

r001::~r001()
{
}

/* Itsuki can be defeated twice; the conditions for the two ambushes, her second appearance and her second defeat are
   off until what comes before them has happened. As her first defeat is not the end of the battle, it gets neither the
   message nor the camera of a defeated lord. */
void r001::r_Initialize()
{
    cScrSetMdl *mdl;

    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_1, -1);
    set_StMsg(MSG_AIM, UNIT_ITSUKI);
    set_All_Event_Num(6);
    set_Event(FLAG_DOOR0, &evDoor0, 2174, 2285, NULL);
    set_Event(FLAG_DOOR1, &evDoor1, 2176, 2286, NULL);
    set_Event(FLAG_ITSUKI_APPR0, &evItsukiAppr0, 2072, 2345, NULL);
    set_Event(FLAG_ITSUKI_DIE0, &evItsukiDie0, 2178, 2287, NULL);
    set_Event(FLAG_ITSUKI_APPR1, &evItsukiAppr1, 2074, 2346, NULL);
    set_Event(FLAG_ITSUKI_DIE1, &evItsukiDie1, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_ITSUKI_DIE1, cREvt::SPFLAG_LAST_EVENT, 1);
    /* The allies and all ambush units but the last one */
    for (int i = UNIT_RESCUE; i < UNIT_AMBUSH_END - 1; i++) {
        pEmGroupInfo->unitDispSet(i, 0);
        pEmGroupInfo->unitNaviMapDispSet(i, 0, 1);
    }

    HOESETONLY hitObj[8] = {
        { FLAG_HIT_A_0, 9, HIT_OBJ_NORMAL },
        { FLAG_HIT_A_1, 10, HIT_OBJ_NORMAL },
        { FLAG_HIT_B, 11, HIT_OBJ_NORMAL },
        { FLAG_HIT_C, 12, HIT_OBJ_NORMAL },
        { FLAG_HIT_D_0, 13, HIT_OBJ_NORMAL },
        { FLAG_HIT_D_1, 14, HIT_OBJ_NORMAL },
        { FLAG_HIT_D_2, 15, HIT_OBJ_NORMAL },
        { FLAG_HIT_D_3, 16, HIT_OBJ_NORMAL }
    };
    set_Hit_Obj_Event(8, hitObj);

    CHRCHCKSETONLY deadOrAlive[8] = {
        { 20, FLAG_DOOR0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 46, FLAG_DOOR1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 145, FLAG_DIE_0, CHR_CHECK_ON },
        { 176, FLAG_DIE_1, CHR_CHECK_ON },
        { 202, FLAG_DIE_2, CHR_CHECK_ON },
        { EM_ITSUKI, FLAG_ITSUKI_DIE0, CHR_CHECK_KEY },
        { EM_ITSUKI, FLAG_ITSUKI_DIE1, CHR_CHECK_KEY }
    };
    set_Dead_or_Alive(8, deadOrAlive);

    CHRCHCKSETONLY charaRange[2] = { { EM_ITSUKI, FLAG_ITSUKI_APPR0, 0 }, { EM_ITSUKI, FLAG_ITSUKI_APPR1, 0 } };
    set_Chara_range(2, charaRange);

    ROOTMOVEONLY rootMove[2] = { { UNIT_MARCH_0, 1, 0 }, { UNIT_MARCH_1, 2, 0 } };
    set_Root_Move(2, rootMove);

    mdl = pScrSetWork->mdl[MDL_GATE_1_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_1_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_2_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_2_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_3_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_3_OPEN];
    mdl->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(MDL_GATE_1_EVT, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_2_EVT, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_3_EVT, 1, false);
    effect_sys.par_set(EFF_R001_FOG_PAR, 0, 0);
    effect_sys.par_set(EFF_R001_SNOW_PAR, 0, 0);
    VEC pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    effect_sys.emi_set(EFF_R001_FOG, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
    snowSeFrame = 0;
    stormSeFrame = 0;
    for (int i = 0; i < EM_NUM; i++)
        emInfo[i] = pEmGroupInfo->getEmGroup_Unique_em_id(emuid_tbl[i]);
    for (int i = 0; i < FLAG_CLEAR_NUM; i++)
        Flg_off(Sys.roomFlag, FLAG_CLEAR + i);
    pEmGroupInfo->set_NotCallMsg(EM_ITSUKI, 1);
    set_BossDieCam(0);
}

void r001::r_Release()
{
}

void r001::r_Move()
{
    r001_efct_set();
    r001_check_eventA();
    r001_check_eventB();
    r001_check_eventC();
    r001_check_eventD();
    r001_efct_unset();
    checkRescue();
}

void r001::r_NotStopPause_Move()
{
    u32 snowFrame = Sys.vsyncCount % 102;
    u32 stormFrame = Sys.vsyncCount % 130;

    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_END)) {
        snowSeFrame = snowFrame;
        stormSeFrame = stormFrame;
        return;
    }
    if (snowSeFrame >= snowFrame)
        SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_SNOW, 0);
    if (Flg_ck(Sys.roomFlag, FLAG_STORM) && stormSeFrame >= stormFrame)
        SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_STORM, 0);
    snowSeFrame = snowFrame;
    stormSeFrame = stormFrame;
}

/* The first ambush: at one of the hit objects the snowstorm starts, 120 frames later the units appear, after 600 the
   storm is over. Two allied units march off as soon as the message MSG_SINGUN_KAISI is shown. */
void r001::r001_check_eventA()
{
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_A_0) || Flg_ck(Sys.roomFlag, FLAG_HIT_A_1)) {
        call_Msg(MSG_HIT_A_0, 0);
        call_Msg(MSG_HIT_A_1, 0);
        Set_TimeEvent(FLAG_AMBUSH_A, 120);
        Set_TimeEvent(FLAG_CALM_A, 600);
        Flg_on(Sys.roomFlag, FLAG_FOG_OFF);
        Flg_on(Sys.roomFlag, FLAG_STORM_ON);
        Flg_off(Sys.roomFlag, FLAG_HIT_A_0);
        Flg_off(Sys.roomFlag, FLAG_HIT_A_1);
        revive_Hit_Obj_Event(FLAG_HIT_A_0, 0);
        revive_Hit_Obj_Event(FLAG_HIT_A_1, 0);
        EmCtrl.emDrawMax = 16;
    }
    if (Flg_ck(Sys.roomFlag, FLAG_AMBUSH_A)) {
        for (int i = UNIT_AMBUSH_A; i < UNIT_AMBUSH_B; i++) {
            pEmGroupInfo->unitDispSet(i, 1);
            pEmGroupInfo->unitNaviMapDispSet(i, 1, 1);
        }
        call_Msg(MSG_AMBUSH_A, 0);
        call_SingunKaisi();
        Flg_off(Sys.roomFlag, FLAG_AMBUSH_A);
        Flg_on(Sys.roomFlag, FLAG_MARCH_WAIT);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_CALM_A)) {
        Flg_on(Sys.roomFlag, FLAG_FOG_ON);
        Flg_on(Sys.roomFlag, FLAG_STORM_OFF);
        Flg_off(Sys.roomFlag, FLAG_CALM_A);
        EmCtrl.emDrawMax = 18;
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MARCH_WAIT) && MSG_BEGUN(MSG_SINGUN_KAISI)) {
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MARCH_0, 1, 0, 1.0f);
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MARCH_1, 2, 0, 1.0f);
        Flg_on(Sys.roomFlag, FLAG_MARCH_0);
        Flg_on(Sys.roomFlag, FLAG_MARCH_1);
        pEmGroupInfo->setNaviMapEffect(UNIT_MARCH_0, cEmGroupInfo::NAVI_EFFECT_SHORT);
        pEmGroupInfo->setNaviMapEffect(UNIT_MARCH_1, cEmGroupInfo::NAVI_EFFECT_SHORT);
        Flg_off(Sys.roomFlag, FLAG_MARCH_WAIT);
    }
}

void r001::r001_check_eventB()
{
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_B)) {
        Set_TimeEvent(FLAG_AMBUSH_B, 120);
        Set_TimeEvent(FLAG_CALM_B, 600);
        revive_Chara_range(FLAG_ITSUKI_APPR0, 1);
        Flg_on(Sys.roomFlag, FLAG_FOG_OFF);
        Flg_on(Sys.roomFlag, FLAG_STORM_ON);
        Flg_off(Sys.roomFlag, FLAG_HIT_B);
        EmCtrl.emDrawMax = 16;
    }
    if (Flg_ck(Sys.roomFlag, FLAG_AMBUSH_B)) {
        for (int i = UNIT_AMBUSH_B; i < UNIT_AMBUSH_C; i++) {
            pEmGroupInfo->unitDispSet(i, 1);
            pEmGroupInfo->unitNaviMapDispSet(i, 1, 1);
        }
        call_Msg(MSG_AMBUSH_B_0, 0);
        call_Msg(MSG_AMBUSH_B_1, 0);
        Flg_off(Sys.roomFlag, FLAG_AMBUSH_B);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_CALM_B)) {
        Flg_on(Sys.roomFlag, FLAG_FOG_ON);
        Flg_on(Sys.roomFlag, FLAG_STORM_OFF);
        Flg_off(Sys.roomFlag, FLAG_CALM_B);
        EmCtrl.emDrawMax = 18;
    }
}

/* The player comes to place C: a snowstorm for ten seconds, and after two seconds the ambush. */
void r001::r001_check_eventC()
{
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_C)) {
        Set_TimeEvent(FLAG_AMBUSH_C, 120);
        Set_TimeEvent(FLAG_CALM_C, 600);
        Flg_on(Sys.roomFlag, FLAG_FOG_OFF);
        Flg_on(Sys.roomFlag, FLAG_STORM_ON);
        Flg_off(Sys.roomFlag, FLAG_HIT_C);
        EmCtrl.emDrawMax = 16;
    }
    if (Flg_ck(Sys.roomFlag, FLAG_AMBUSH_C)) {
        for (int i = UNIT_AMBUSH_C; i < UNIT_AMBUSH_D; i++) {
            pEmGroupInfo->unitDispSet(i, 1);
            pEmGroupInfo->unitNaviMapDispSet(i, 1, 1);
        }
        call_Msg(MSG_AMBUSH_C, 0);
        Flg_off(Sys.roomFlag, FLAG_AMBUSH_C);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_CALM_C)) {
        Flg_on(Sys.roomFlag, FLAG_FOG_ON);
        Flg_on(Sys.roomFlag, FLAG_STORM_OFF);
        Flg_off(Sys.roomFlag, FLAG_CALM_C);
        EmCtrl.emDrawMax = 18;
    }
}

/* The same at place D, which has four hit objects. */
void r001::r001_check_eventD()
{
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_D_0) || Flg_ck(Sys.roomFlag, FLAG_HIT_D_1) || Flg_ck(Sys.roomFlag, FLAG_HIT_D_2) ||
        Flg_ck(Sys.roomFlag, FLAG_HIT_D_3)) {
        Set_TimeEvent(FLAG_AMBUSH_D, 120);
        Set_TimeEvent(FLAG_CALM_D, 600);
        Flg_on(Sys.roomFlag, FLAG_FOG_OFF);
        Flg_on(Sys.roomFlag, FLAG_STORM_ON);
        Flg_off(Sys.roomFlag, FLAG_HIT_D_0);
        Flg_off(Sys.roomFlag, FLAG_HIT_D_1);
        Flg_off(Sys.roomFlag, FLAG_HIT_D_2);
        Flg_off(Sys.roomFlag, FLAG_HIT_D_3);
        revive_Hit_Obj_Event(FLAG_HIT_D_0, 0);
        revive_Hit_Obj_Event(FLAG_HIT_D_1, 0);
        revive_Hit_Obj_Event(FLAG_HIT_D_2, 0);
        revive_Hit_Obj_Event(FLAG_HIT_D_3, 0);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_AMBUSH_D)) {
        for (int i = UNIT_AMBUSH_D; i < UNIT_AMBUSH_END; i++) {
            pEmGroupInfo->unitDispSet(i, 1);
            pEmGroupInfo->unitNaviMapDispSet(i, 1, 1);
        }
        call_Msg(MSG_AMBUSH_D_0, 0);
        call_Msg(MSG_AMBUSH_D_1, 0);
        Flg_off(Sys.roomFlag, FLAG_AMBUSH_D);
        EmCtrl.emDrawMax = 16;
    }
    if (Flg_ck(Sys.roomFlag, FLAG_CALM_D)) {
        Flg_on(Sys.roomFlag, FLAG_FOG_ON);
        Flg_on(Sys.roomFlag, FLAG_STORM_OFF);
        Flg_off(Sys.roomFlag, FLAG_CALM_D);
        EmCtrl.emDrawMax = 18;
    }
}

void r001::r001_efct_set()
{
    VEC pos = { 0.0f, 0.0f, 0.0f, 1.0f };

    if (Flg_ck(Sys.roomFlag, FLAG_FOG_ON)) {
        effect_sys.par_set(EFF_R001_FOG_PAR, 0, 0);
        effect_sys.emi_set(EFF_R001_FOG, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
        Flg_off(Sys.roomFlag, FLAG_FOG_ON);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_STORM_ON)) {
        effect_sys.par_set(EFF_R001_STORM_PAR, 0, 0);
        effect_sys.emi_set(EFF_R001_STORM, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
        Flg_on(Sys.roomFlag, FLAG_STORM);
        Flg_off(Sys.roomFlag, FLAG_STORM_ON);
    }
}

void r001::r001_efct_unset()
{
    if (Flg_ck(Sys.roomFlag, FLAG_FOG_OFF)) {
        effect_sys.eff_del(EFF_R001_FOG, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
        effect_sys.eff_del(EFF_R001_FOG_PAR, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 40);
        Flg_off(Sys.roomFlag, FLAG_FOG_OFF);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_STORM_OFF)) {
        effect_sys.eff_del(EFF_R001_STORM, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
        effect_sys.eff_del(EFF_R001_STORM_PAR, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 40);
        Flg_off(Sys.roomFlag, FLAG_STORM);
        Flg_off(Sys.roomFlag, FLAG_STORM_OFF);
    }
}

void r001::r001_navi_mark_set(u32 off)
{
    for (int i = 0; i < EM_NUM; i++) {
        if (!die_check(i)) {
            if (off == 0)
                pEmGroupInfo->unitNaviMapDispSet(unit_id_tbl[i], 1, 1);
            else
                pEmGroupInfo->unitNaviMapDispSet(unit_id_tbl[i], 0, 1);
        }
    }
}

/* When one of three captains is defeated, allied units may come, each with a chance of 75%. */
void r001::checkRescue()
{
    int engun = 0;

    if (Flg_ck(Sys.roomFlag, FLAG_DIE_0)) {
        Flg_off(Sys.roomFlag, FLAG_DIE_0);
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_2_WAIT);
            engun = 1;
        }
        if (!Flg_ck(Sys.roomFlag, FLAG_RESCUE_3_WAIT) && !Flg_ck(Sys.roomFlag, FLAG_RESCUE_3) &&
            GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_3_WAIT);
            engun = 1;
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_DIE_1)) {
        Flg_off(Sys.roomFlag, FLAG_DIE_1);
        if (!Flg_ck(Sys.roomFlag, FLAG_RESCUE_3_WAIT) && !Flg_ck(Sys.roomFlag, FLAG_RESCUE_3) &&
            GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_3_WAIT);
            engun = 1;
        }
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_4_WAIT);
            engun = 1;
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_DIE_2)) {
        Flg_off(Sys.roomFlag, FLAG_DIE_2);
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_5_WAIT);
            engun = 1;
        }
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_6_WAIT);
            engun = 1;
        }
    }
    if (engun && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN_TOUTYAKU))
        call_EngunToutyaku();
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_0_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_0_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_0);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_1_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_1_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_1);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE + 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE + 1, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_2_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_2_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_2);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE + 2, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE + 2, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_3_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_3_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_3);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE + 3, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE + 3, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_4_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_4_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_4);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE + 4, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE + 4, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_5_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_5_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_5);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE + 5, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE + 5, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_6_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_6_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_6);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE + 6, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE + 6, 1, 1);
    }
}
