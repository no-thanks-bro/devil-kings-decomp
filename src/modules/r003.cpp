/* The attack on Kenshin's castle. Kasuga has to be defeated twice on the way to him. */
#include "r003.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "global.h"

/* The units that the events move. */
enum
{
    UNIT_KASUGA = 8,
    UNIT_KENSHIN = 9,
    UNIT_ZOUEN = 13, /* 13 to 17: allies */
    UNIT_ZOUEN_NUM = 5,
    UNIT_RESCUE_A = 27,
    UNIT_RESCUE_B = 29,
    UNIT_RESCUE_C_0 = 30,
    UNIT_RESCUE_C_1 = 31
};

/* The two generals, by emId */
enum
{
    EM_KASUGA = 519,
    EM_KENSHIN = 520
};

/* The messages of the room; only the first three have a text. */
enum
{
    MSG_START_0 = 200,
    MSG_AIM = 201,     /* "Defeat Frost!", which is Kenshin */
    MSG_START_2 = 202, /* Kenshin sends Kasuga out */
    MSG_KASUGA_FLEES = 206,
    MSG_HIT_A = 209,
    MSG_HIT_B = 210,
    MSG_HIT_C = 211
};

void cEv003_GT_OP_00::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r003::MDL_GATE_0_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r003::MDL_GATE_0_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
    pEmGroupInfo->unitDispSet(1, 1);
    pEmGroupInfo->unitDispSet(2, 1);
    pEmGroupInfo->unitDispSet(3, 1);
    pEmGroupInfo->unitDispSet(4, 1);
    pEmGroupInfo->unitDispSet(5, 1);
    pEmGroupInfo->unitDispSet(21, 1);
}

void cEv003_GT_OP_00::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r003::MDL_GATE_0_EVT, 0, true);
    Flg_on(Sys.roomFlag, r003::FLAG_GATE_0_OPENED);
}

void cEv003_GT_OP_01::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r003::MDL_GATE_1_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r003::MDL_GATE_1_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(1);
}

void cEv003_GT_OP_01::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r003::MDL_GATE_1_EVT, 0, true);
}

void cEv003_GT_OP_02::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r003::MDL_GATE_2_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r003::MDL_GATE_2_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(2);
}

void cEv003_GT_OP_02::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r003::MDL_GATE_2_EVT, 0, true);
    Flg_on(Sys.roomFlag, r003::FLAG_GATE_2_OPENED);
}

void cEv003_GT_OP_03::Event_Init()
{
    Scenario->fadeout_StageBGM(410);
}

void cEv003_GT_OP_03::Event_End()
{
    cScrSetMdl *mdl;

    Scenario->change_StageBGM(28, 1, 20, 0);
    mdl = pScrSetWork->mdl[r003::MDL_GATE_3_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r003::MDL_GATE_3_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(3);
    pEmGroupInfo->unitDispSet(6, 1);
    pEmGroupInfo->unitDispSet(22, 1);
    pEmGroupInfo->unitDispSet(23, 1);
}

void cEv003_GT_OP_03::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r003::MDL_GATE_3_EVT, 0, true);
    Flg_on(Sys.roomFlag, r003::FLAG_GATE_3_OPENED);
}

void cEv003_GT_OP_04::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r003::MDL_GATE_4_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r003::MDL_GATE_4_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(4);
    pEmGroupInfo->unitDispSet(28, 1);
}

void cEv003_GT_OP_04::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r003::MDL_GATE_4_EVT, 0, true);
}

void cEv003_GT_OP_06::Event_End()
{
    cScrSetMdl *mdl;

    Scenario->call_GateOpMsg(6);
    mdl = pScrSetWork->mdl[r003::MDL_GATE_6_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r003::MDL_GATE_6_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r003::MDL_GATE_5];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r003::MDL_GATE_5_OPEN];
    mdl->Forced_Hide_Off();
    pEmGroupInfo->unitDispSet(7, 1);
    pEmGroupInfo->unitDispSet(24, 1);
    pEmGroupInfo->unitDispSet(25, 1);
}

void cEv003_GT_OP_06::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r003::MDL_GATE_6_EVT, 0, true);
    pEmGroupInfo->Set_MaviWall(r003::MDL_GATE_5, 0, true);
}

void cEv003_ApprKenshin::Event_Init()
{
    Scenario->change_StageBGM(42, 60, 100, 1);
}

void cEv003_ApprKenshin::Event_End()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_KENSHIN, cEmGroupInfo::NAVI_EFFECT_SHORT);
    pEmGroupInfo->setAtkTblNo(EM_KENSHIN, 1);
}

void cEv003_ApprKasuga_0::Event_End()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_KASUGA, cEmGroupInfo::NAVI_EFFECT_SHORT);
    pEmGroupInfo->set_NotCallMsg(EM_KASUGA, 1);
}

void cEv003_ApprKasuga_1::Event_Init()
{
}

void cEv003_ApprKasuga_1::Event_End()
{
    cScrSetMdl *mdl;

    pEmGroupInfo->setNaviMapEffect(UNIT_KASUGA, cEmGroupInfo::NAVI_EFFECT_SHORT);
    pEmGroupInfo->set_NotCallMsg(EM_KASUGA, 0);
    mdl = pScrSetWork->mdl[r003::MDL_GATE_5_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r003::MDL_GATE_5];
    mdl->Forced_Hide_Off();
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_KASUGA);
    info->flag &= ~cEmGroupInfo::EM_INFO_NO_HIT;
    info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
    if (info->em) {
        info->em->emflg &= ~EMFLG_NO_HIT;
        info->em->emflg &= ~EMFLG_EVENT_WAIT;
    }
}

void cEv003_ApprKasuga_1::Event_FinalEnd()
{
    VEC wallPos = { 1400.0f, 676.48f, 1379.42f, 1.0f };

    pEmGroupInfo->Set_MaviWall_Pos(r003::MDL_GATE_5, 1, wallPos, PI, true);
}

void cEv003_DisaKenshin::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

void cEv003_DisaKasuga_0::Event_Init()
{
    pEmGroupInfo->groupRevival(EM_KASUGA);
}

void cEv003_DisaKasuga_0::Event_End()
{
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_KASUGA_FLEES, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_KASUGA);
    Flg_on(Sys.roomFlag, r003::FLAG_GATE_OPEN0);
    VEC pos = { 1421.0f, 0.0f, 1109.0f, 1.0f };
    pEmGroupInfo->Unit_warp_Unit(UNIT_KASUGA, pos);
    Scenario->revive_Dead_or_Alive(r003::FLAG_DISA_KASUGA1, 1);
    pEmGroupInfo->setAtkTblNo(EM_KASUGA, 1);
    info->flag |= cEmGroupInfo::EM_INFO_NO_HIT;
    info->flag |= cEmGroupInfo::EM_INFO_EVENT_WAIT;
    if (info->em) {
        info->em->emflg |= EMFLG_NO_HIT;
        info->em->emflg |= EMFLG_EVENT_WAIT;
    }
}

void cEv003_DisaKasuga_1::Event_End()
{
    Flg_on(Sys.roomFlag, r003::FLAG_GATE_OPEN6);
    EmCtrl.emDrawMax = 18;
}

void cEv003_Zouen::Event_End()
{
    Flg_on(Sys.roomFlag, r003::FLAG_ZOUEN);
}

/* The units behind the gates wait until these open. */
void r003::StartEvt_End()
{
    for (u32 i = 0; i < 7; i++)
        pEmGroupInfo->unitDispSet(i + 1, 0);
    pEmGroupInfo->unitDispSet(21, 0);
    pEmGroupInfo->unitDispSet(22, 0);
    pEmGroupInfo->unitDispSet(23, 0);
    pEmGroupInfo->unitDispSet(24, 0);
    pEmGroupInfo->unitDispSet(25, 0);
    pEmGroupInfo->unitDispSet(28, 0);
}

r003::r003()
{
}

r003::~r003()
{
}

/* The defeat of a captain opens each of the gates 1 to 4. Kasuga appears for the second time when the player passes hit
   object 21. */
void r003::r_Initialize()
{
    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_AIM, UNIT_KENSHIN);
    set_StMsg(MSG_START_2, -1);
    set_All_Event_Num(14);
    set_Event(FLAG_GATE_OPEN0, &evGateOpen0, 2186, 2293, NULL);
    set_Event(FLAG_GATE_OPEN1, &evGateOpen1, 2188, 2294, NULL);
    set_Event(FLAG_GATE_OPEN2, &evGateOpen2, 2190, 2295, NULL);
    set_Event(FLAG_GATE_OPEN3, &evGateOpen3, 2192, 2296, NULL);
    set_Event(FLAG_GATE_OPEN4, &evGateOpen4, 2196, 2298, NULL);
    set_Event(FLAG_GATE_OPEN6, &evGateOpen6, 2194, 2297, NULL);
    set_Event(FLAG_APPR_KENSHIN, &evApprKenshin, 2090, 2352, NULL);
    set_Event(FLAG_APPR_KASUGA0, &evApprKasuga0, 2084, 2349, NULL);
    set_Event(FLAG_APPR_KASUGA1, &evApprKasuga1, 2088, 2351, NULL);
    set_Event(FLAG_DISA_KENSHIN, &evDisaKenshin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DISA_KASUGA0, &evDisaKasuga0, 2086, 2350, NULL);
    set_Event(FLAG_DISA_KASUGA1, &evDisaKasuga1, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_ZOUEN, &evZouen, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_DISA_KENSHIN, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[8] = {
        { 0, FLAG_GATE_OPEN1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 515, FLAG_GATE_OPEN2, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 517, FLAG_GATE_OPEN3, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 1225, FLAG_GATE_OPEN4, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_KASUGA, FLAG_DISA_KASUGA0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_KASUGA, FLAG_DISA_KASUGA1, CHR_CHECK_KEY },
        { EM_KENSHIN, FLAG_DISA_KENSHIN, CHR_CHECK_ON },
        { 518, FLAG_EVT_ZOUEN, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(8, deadOrAlive);

    CHRCHCKSETONLY charaRange[2] = {
        { EM_KASUGA, FLAG_APPR_KASUGA0, CHR_CHECK_ON },
        { EM_KENSHIN, FLAG_APPR_KENSHIN, CHR_CHECK_ON }
    };
    set_Chara_range(2, charaRange);

    HOESETONLY hitObj[11] = {
        { FLAG_APPR_KASUGA1, 21, HIT_OBJ_ONCE },
        { FLAG_HIT_A, 22, HIT_OBJ_NORMAL },
        { FLAG_HIT_A, 23, HIT_OBJ_NORMAL },
        { FLAG_HIT_A, 24, HIT_OBJ_NORMAL },
        { FLAG_HIT_A, 25, HIT_OBJ_NORMAL },
        { FLAG_HIT_B, 26, HIT_OBJ_NORMAL },
        { FLAG_HIT_B, 27, HIT_OBJ_NORMAL },
        { FLAG_HIT_B, 28, HIT_OBJ_NORMAL },
        { FLAG_HIT_C, 29, HIT_OBJ_NORMAL },
        { FLAG_HIT_C, 30, HIT_OBJ_NORMAL },
        { FLAG_HIT_C, 31, HIT_OBJ_NORMAL }
    };
    set_Hit_Obj_Event(11, hitObj);

    GENESETONLY gene[6] = { { 543, 1 }, { 544, 2 }, { 545, 3 }, { 546, 4 }, { 547, 5 }, { 548, 6 } };
    set_Generater(6, gene);

    for (u32 i = 0; i < GATE_NUM; i++) {
        u32 no = i * 3 + MDL_GATE_0_EVT;
        cScrSetMdl *mdl;
        if (no != MDL_GATE_5_NONE) {
            mdl = pScrSetWork->mdl[no];
            if (mdl)
                mdl->Forced_Hide_On();
            pEmGroupInfo->Set_MaviWall(no, 1, false);
        }
        /* For gate 5 this is the closed one. */
        mdl = pScrSetWork->mdl[i * 3 + MDL_GATE_0_OPEN];
        if (mdl)
            mdl->Forced_Hide_On();
    }
}

void r003::r_Release()
{
}

void r003::r_Move()
{
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_A)) {
        call_Msg(MSG_HIT_A, 0);
        revive_Hit_Obj_Event(FLAG_HIT_A, 0);
        Flg_off(Sys.roomFlag, FLAG_HIT_A);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_B)) {
        call_Msg(MSG_HIT_B, 0);
        revive_Hit_Obj_Event(FLAG_HIT_B, 0);
        Flg_off(Sys.roomFlag, FLAG_HIT_B);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_C)) {
        call_Msg(MSG_HIT_C, 0);
        revive_Hit_Obj_Event(FLAG_HIT_C, 0);
        Flg_off(Sys.roomFlag, FLAG_HIT_C);
    }
    checkRescue();
}

/* Reinforcements: the gates 0, 2 and 3 and FLAG_ZOUEN bring them, as soon as their message is shown. Those of the gates 0 and 3
   start to march when MSG_SINGUN_KAISI is shown. */
void r003::checkRescue()
{
    int engun = 0;
    int singun = 0;

    if (Flg_ck(Sys.roomFlag, FLAG_GATE_0_OPENED)) {
        Flg_off(Sys.roomFlag, FLAG_GATE_0_OPENED);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_A_WAIT);
        Flg_on(Sys.roomFlag, FLAG_MARCH_A_WAIT);
        engun = 1;
        singun = 1;
    } else if (Flg_ck(Sys.roomFlag, FLAG_GATE_2_OPENED)) {
        Flg_off(Sys.roomFlag, FLAG_GATE_2_OPENED);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_B_WAIT);
        engun = 1;
    } else if (Flg_ck(Sys.roomFlag, FLAG_GATE_3_OPENED)) {
        Flg_off(Sys.roomFlag, FLAG_GATE_3_OPENED);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_C_WAIT);
        Flg_on(Sys.roomFlag, FLAG_MARCH_C_WAIT);
        engun = 1;
        singun = 1;
    } else if (Flg_ck(Sys.roomFlag, FLAG_ZOUEN)) {
        Flg_off(Sys.roomFlag, FLAG_ZOUEN);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_D_WAIT);
        engun = 1;
    }

    if (engun && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN_TOUTYAKU))
        call_EngunToutyaku();
    if (singun && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_SINGUN_KAISI))
        call_SingunKaisi();

    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_A_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_A_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_A);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_A, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_A, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_B_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_B_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_B);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_B, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_B, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_C_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_C_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_C);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_C_0, 1);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_C_1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_C_0, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_C_1, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_D_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_D_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_D);
        for (u32 i = 0; i < UNIT_ZOUEN_NUM; i++) {
            pEmGroupInfo->unitDispSet(UNIT_ZOUEN + i, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ZOUEN + i, 1, 1);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MARCH_A_WAIT) && MSG_BEGUN(MSG_SINGUN_KAISI)) {
        Flg_off(Sys.roomFlag, FLAG_MARCH_A_WAIT);
        pEmGroupInfo->Event_RootStart_Unit(UNIT_RESCUE_A, 1, 0, ROOT_SPEED_DEFAULT);
        pEmGroupInfo->setNaviMapEffect(UNIT_RESCUE_A, cEmGroupInfo::NAVI_EFFECT_SHORT);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MARCH_C_WAIT) && MSG_BEGUN(MSG_SINGUN_KAISI)) {
        Flg_off(Sys.roomFlag, FLAG_MARCH_C_WAIT);
        pEmGroupInfo->Event_RootStart_Unit(UNIT_RESCUE_C_0, 3, 0, ROOT_SPEED_DEFAULT);
        pEmGroupInfo->Event_RootStart_Unit(UNIT_RESCUE_C_1, 4, 0, ROOT_SPEED_DEFAULT);
        pEmGroupInfo->setNaviMapEffect(UNIT_RESCUE_C_0, cEmGroupInfo::NAVI_EFFECT_SHORT);
        pEmGroupInfo->setNaviMapEffect(UNIT_RESCUE_C_1, cEmGroupInfo::NAVI_EFFECT_SHORT);
    }
}
