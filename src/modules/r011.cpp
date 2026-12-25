#include "r011.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cScrSet.h"
#include "cSndSE.h"
#include "global.h"

/* Behind the last entry of a list. */
#define LIST_END 0xff

/* The units that are not there at the start. */
static u8 startHideUnit[] = { 8, 24, 25, 26, 27, 28, 29, 30, 32, 33, 34, 35, 36, LIST_END };
/* The units that come with the third event. */
static u8 event3Unit[] = { 24, 25, 26, 27, 28, 29, 30, LIST_END };
/* Units, and the time after which each one falls by itself. */
static int dieTime[] = { 12, 4800, 13, 10800, 14, 12000, 15, 6000, 16, 8400, LIST_END };

void cEv011_000::Event_End()
{
    pEmGroupInfo->unitDispSet(32, 1);
    pEmGroupInfo->unitNaviMapDispSet(32, 1, 1);
}

void cEv011_001::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r011::MDL_GATE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r011::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
    pEmGroupInfo->Set_MaviWall(2, 0, true);
    Scenario->revive_Hit_Obj_Event(13, 0);
}

void cEv011_00D::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r011::MDL_GATE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r011::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    pEmGroupInfo->Set_MaviWall(2, 0, true);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(160, cEmGroupInfo::KEY_BUSYOU, 0);
    Scenario->revive_Dead_or_Alive(1, 0);
}

void cEv011_002::Event_End()
{
    EmCtrl.emDrawMax = 17;
    Scenario->call_Msg(206, 0);
}

void cEv011_003::Event_Init()
{
    Scenario->change_StageBGM(45, 460, 450, 1);
    EmCtrl.emDrawMax = 18;
}

void cEv011_003::Event_End()
{
    Scenario->call_Msg(207, 0);
    Scenario->call_Msg(208, 0);
    Scenario->call_Msg(209, 0);
    if (PlCtrl.pPl->getId() != LORD_YUKIMURA) /* a message is left out when the player is its speaker */
        Scenario->call_Msg(212, 0);
    pEmGroupInfo->unitDispSet(8, 1);
    for (u8 i = 0; dieTime[i] != LIST_END; i += 2)
        pEmGroupInfo->set_Die_Time(dieTime[i], dieTime[i + 1]);
    pEmGroupInfo->set_NotCallMsg(218, 0);
    Scenario->set_BossDieCam(1);
    pEmGroupInfo->setAtkTblNo(8, 1);
    pEmGroupInfo->setAtkTblNo(9, 1);
}

void cEv011_003::Event_FinalEnd()
{
    for (u8 i = 0; event3Unit[i] != LIST_END; i++) {
        pEmGroupInfo->unitDispSet(event3Unit[i], 1);
        pEmGroupInfo->unitNaviMapDispSet(event3Unit[i], 1, 1);
    }
    pEmGroupInfo->unitNaviMapDispSet(8, 1, 1);
    pEmGroupInfo->groupRevival(218);
    VEC pos = { 1575.0f, 2.0f, 1400.0f, 1.0f };
    pEmGroupInfo->Unit_warp_Unit(9, pos);
    Scenario->revive_Dead_or_Alive(9, 1);
    Scenario->revive_Chara_range(10, 1);
    pEmGroupInfo->setNaviMapEffect(9, cEmGroupInfo::NAVI_EFFECT_SHORT);
}

void cEv011_004::Event_End()
{
}

void cEv011_005::Event_End()
{
    pEmGroupInfo->unitDispSet(33, 1);
    pEmGroupInfo->unitNaviMapDispSet(33, 1, 1);
    if (!Flg_ck(Sys.roomFlag, r011::FLAG_MSG_33_34)) {
        Flg_on(Sys.roomFlag, r011::FLAG_MSG_33_34);
        if (PlCtrl.pPl->getId() != LORD_SHINGEN)
            Scenario->call_Msg(216, 0);
    }
}

void cEv011_006::Event_End()
{
    pEmGroupInfo->unitDispSet(34, 1);
    pEmGroupInfo->unitNaviMapDispSet(34, 1, 1);
    if (!Flg_ck(Sys.roomFlag, r011::FLAG_MSG_33_34)) {
        Flg_on(Sys.roomFlag, r011::FLAG_MSG_33_34);
        if (PlCtrl.pPl->getId() != LORD_SHINGEN)
            Scenario->call_Msg(216, 0);
    }
}

void cEv011_007::Event_End()
{
    pEmGroupInfo->unitDispSet(35, 1);
    pEmGroupInfo->unitNaviMapDispSet(35, 1, 1);
    if (!Flg_ck(Sys.roomFlag, r011::FLAG_MSG_35_36)) {
        Flg_on(Sys.roomFlag, r011::FLAG_MSG_35_36);
        if (PlCtrl.pPl->getId() != LORD_SASUKE)
            Scenario->call_Msg(214, 0);
    }
}

void cEv011_008::Event_End()
{
    pEmGroupInfo->unitDispSet(36, 1);
    pEmGroupInfo->unitNaviMapDispSet(36, 1, 1);
    if (!Flg_ck(Sys.roomFlag, r011::FLAG_MSG_35_36)) {
        Flg_on(Sys.roomFlag, r011::FLAG_MSG_35_36);
        if (PlCtrl.pPl->getId() != LORD_SASUKE)
            Scenario->call_Msg(214, 0);
    }
}

void cEv011_009::Event_End()
{
    Flg_on(Sys.roomFlag, 11);
}

void cEv011_00A::Event_Init()
{
    Scenario->change_StageBGM(42, 100, 80, 1);
}

void cEv011_00A::Event_End()
{
    Scenario->call_Msg(217, 0);
}

void cEv011_00B::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

void cEv011_00C::Event_Init()
{
}

void cEv011_00C::Event_End()
{
    EmCtrl.emDrawMax = 17;
}

r011::r011()
{
}

r011::~r011()
{
}

void r011::r_Initialize()
{
    cScrSetMdl *mdl;

    set_StMsg(200, -1);
    set_StMsg(201, -1);
    set_StMsg(202, 9);

    GENESETONLY gene[7] = { { 316, 1 }, { 331, 2 }, { 346, 3 }, { 361, 4 }, { 376, 5 }, { 391, 6 }, { 406, 7 } };
    set_Generater(7, gene);

    set_All_Event_Num(14);
    set_Event(0, &ev000, 0xffffffff, 0xffffffff, NULL);
    set_Event(1, &ev001, 2260, 2334, NULL);
    set_Event(13, &ev00D, 2260, 2334, NULL);
    set_Event(2, &ev002, 2166, 2387, NULL);
    set_Event(3, &ev003, 2168, 2388, NULL);
    set_Event(4, &ev004, 0xffffffff, 0xffffffff, NULL);
    set_Event(5, &ev005, 0xffffffff, 0xffffffff, NULL);
    set_Event(6, &ev006, 0xffffffff, 0xffffffff, NULL);
    set_Event(7, &ev007, 0xffffffff, 0xffffffff, NULL);
    set_Event(8, &ev008, 0xffffffff, 0xffffffff, NULL);
    set_Event(9, &ev009, 0xffffffff, 0xffffffff, NULL);
    set_Event(10, &ev00A, 2170, 2389, NULL);
    set_Event(11, &ev00B, 0xffffffff, 0xffffffff, NULL);
    set_Evt_Spflag(9, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(11, cREvt::SPFLAG_LAST_EVENT, 1);
    mdl = pScrSetWork->mdl[MDL_GATE_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_2];
    mdl->Forced_Hide_On();

    CHRCHCKSETONLY deadOrAlive[9] = {
        { 160, 1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 218, 3, CHR_CHECK_ON },
        { 217, 4, CHR_CHECK_ON },
        { 261, 0, CHR_CHECK_ON },
        { 272, 5, CHR_CHECK_ON },
        { 283, 6, CHR_CHECK_ON },
        { 294, 7, CHR_CHECK_ON },
        { 305, 8, CHR_CHECK_ON },
        { 218, 9, 0 }
    };
    set_Dead_or_Alive(9, deadOrAlive);

    CHRCHCKSETONLY charaRange[2] = { { 218, 2, CHR_CHECK_ON }, { 218, 10, 0 } };
    set_Chara_range(2, charaRange);

    HOESETONLY hitObj[1] = { { 13, 8, HIT_OBJ_NORMAL } };
    set_Hit_Obj_Event(1, hitObj);

    for (u8 i = 0; startHideUnit[i] != LIST_END; i++) {
        pEmGroupInfo->unitDispSet(startHideUnit[i], 0);
        pEmGroupInfo->unitNaviMapDispSet(startHideUnit[i], 0, 1);
    }
    pEmGroupInfo->Set_MaviWall(2, 1, false);
    pEmGroupInfo->set_NotCallMsg(218, 1);
    set_BossDieCam(0);
    stageSeFrame = Sys.vsyncCount;
}

void r011::r_Release()
{
}

void r011::r_Move()
{
    checkMsgNaviMapEffect();
}

void r011::r_NotStopPause_Move()
{
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY) && !Flg_ck(Sys.roomFlag, ROOM_FLAG_END))
        set_StageSE();
}

void r011::set_StageSE()
{
    u32 frame = Sys.vsyncCount;

    if (frame >= stageSeFrame + 57) {
        /* min x, max x, min z, max z */
        VEC nearSquare[3] = { { 410.0f, 840.0f, 3660.0f, 4120.0f }, { 840.0f, 1400.0f, 3170.0f, 4020.0f }, { 1400.0f, 2190.0f, 2870.0f, 3466.0f } };
        VEC farSquare[5] = { { 770.0f, 1100.0f, 4020.0f, 4250.0f },
                             { 1350.0f, 1800.0f, 3466.0f, 3690.0f },
                             { 450.0f, 900.0f, 3500.0f, 3660.0f },
                             { 1030.0f, 1400.0f, 3080.0f, 3170.0f },
                             { 2190.0f, 2275.0f, 2900.0f, 3300.0f } };

        if (isInternalSquare(nearSquare[0]) || isInternalSquare(nearSquare[1]) || isInternalSquare(nearSquare[2])) {
            SndSE.seReq2D(Game.get_pRoom()->stageBankNo, 33, 0);
            stageSeFrame = frame;
        } else if (isInternalSquare(farSquare[0]) || isInternalSquare(farSquare[1]) || isInternalSquare(farSquare[2]) ||
                   isInternalSquare(farSquare[3]) || isInternalSquare(farSquare[4])) {
            SndSE.seReq2D(Game.get_pRoom()->stageBankNo, 32, 0);
            stageSeFrame = frame;
        }
    }
}

void r011::checkMsgNaviMapEffect()
{
}

void r011::Clear_End()
{
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(217);

    if (info && (info->flag & cEmGroupInfo::EM_INFO_DEAD))
        set_SpecialMission(1);
}
