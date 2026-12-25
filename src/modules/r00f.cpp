#include "cScrSet.h"
#include "r00f.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScroll.h"
#include "cSndSE.h"
#include "caplib.h"
#include "global.h"
#include "sub.h"

/* The units that the events move, and the enemy number of their leader. */
enum
{
    UNIT_MIKATA = 10,
    UNIT_AKECHI = 20,
    EM_AKECHI = 567
};

/* Akechi is still on his way. */
int Akechi_root;
int Panel_flag;
/* Akechi has reached the bridge. */
u8 Akechi_Arrive;
/* Akechi has been met. */
static u8 apprAkechi;

/* Where Akechi goes. */
VEC Goal_Pos = { 2231.8f, 381.8f, 1606.8f, 1.0f };

void cEv00f_BridgeOpen::Event_Init()
{
    Scenario->change_StageBGM(36, 160, 60, 1);
    g_rScr->clipGame = 0;
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cEv00f_BridgeOpen::Event_End()
{
    cScrSetMdl *mdl;

    g_rScr->clipGame = 1;
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 127);
    Scenario->call_GateOpMsg(1);
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_0];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_1];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_OPEN_0];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_OPEN_2];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_OPEN_1];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_OPEN_3];
    mdl->Forced_Hide_Off();
    Game.get_pRoom()->get_pCockpit()->sendMsg(203, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(204, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Flg_on(Sys.roomFlag, r00f::FLAG_PANEL);
}

void cEv00f_BridgeOpen::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(0, 0, true);
}

void cEv00f_GateOpen::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00f::MDL_GATE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00f::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
}

void cEv00f_GateOpen::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00f::MDL_GATE, 0, true);
}

void cEv00f_Akechi_Warp::Event_End()
{
    pEmGroupInfo->unitDispSet(28, 1);
    pEmGroupInfo->unitDispSet(29, 1);
    pEmGroupInfo->unitNaviMapDispSet(28, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(29, 1, 1);
}

void cEv00f_Akechi_Arrive::Event_End()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_AKECHI, cEmGroupInfo::NAVI_EFFECT_NONE);
    pEmGroupInfo->Set_MaviGoal(0, Goal_Pos, 0);
    Scenario->revive_Hit_Obj_Event(r00f::FLAG_AKECHI_WARP, 0);
    Akechi_root = 0;
    Game.get_pRoom()->get_pCockpit()->sendMsg(209, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Flg_on(Sys.roomFlag, r00f::FLAG_ARRIVE_MSG);
    if (!apprAkechi) {
        Scenario->revive_Chara_range(r00f::FLAG_APPR_AKECHI0, 0);
        Scenario->revive_Chara_range(r00f::FLAG_APPR_AKECHI1, 1);
        cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_AKECHI);
        info->flag |= cEmGroupInfo::EM_INFO_EVENT_WAIT;
        if (info->em)
            info->em->emflg |= EMFLG_EVENT_WAIT;
    }
    Akechi_Arrive = 1;
}

void cEv00f_ApprAkechi_0::Event_Init()
{
    Scenario->change_StageBGM(48, 100, 270, 1);
}

void cEv00f_ApprAkechi_0::Event_End()
{
    EmCtrl.emDrawMax = 16;
    Game.get_pRoom()->get_pCockpit()->sendMsg(215, 216, cCockpit::MSG_NONE);
    apprAkechi = 1;
}

void cEv00f_ApprAkechi_1::Event_Init()
{
    Scenario->change_StageBGM(48, 100, 270, 1);
}

void cEv00f_ApprAkechi_1::Event_End()
{
    EmCtrl.emDrawMax = 16;
}

void cEv00f_DisaAkechi::Event_End()
{
    if (!Akechi_Arrive)
        Scenario->set_SpecialMission(1);
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

void cEv00f_Mikata_Move::Event_End()
{
    Flg_on(Sys.roomFlag, r00f::FLAG_MIKATA_MOVE);
    Scenario->call_SingunKaisi();
}

void cEv00f_Mikata_Appr::Event_End()
{
    Flg_on(Sys.roomFlag, r00f::FLAG_MIKATA_APPR);
    Scenario->call_EngunToutyaku();
}

r00f::r00f()
{
}

r00f::~r00f()
{
}

void r00f::r_Initialize()
{
    cScrSetMdl *mdl;

    set_StMsg(200, -1);
    set_StMsg(201, UNIT_AKECHI);
    set_StMsg(202, -1);
    set_All_Event_Num(10);
    set_Event(FLAG_BRIDGE_OPEN, &evBridgeOpen, 2256, 2330, NULL);
    set_Event(FLAG_GATE_OPEN, &evGateOpen, 2258, 2332, NULL);
    set_Event(FLAG_AKECHI_WARP, &evAkechiWarp, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_AKECHI_ARRIVE, &evAkechiArrive, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_APPR_AKECHI0, &evApprAkechi0, 2160, 2385, NULL);
    set_Event(FLAG_APPR_AKECHI1, &evApprAkechi1, 2162, 2386, NULL);
    set_Event(FLAG_DISA_AKECHI, &evDisaAkechi, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_EVT_MIKATA_MOVE, &evMikataMove, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_EVT_MIKATA_APPR, &evMikataAppr, 0xffffffff, 0xffffffff, NULL);
    set_Evt_Spflag(FLAG_DISA_AKECHI, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[5] = {
        { 115, FLAG_BRIDGE_OPEN, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 260, FLAG_GATE_OPEN, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_AKECHI, FLAG_DISA_AKECHI, CHR_CHECK_ON },
        { 217, FLAG_EVT_MIKATA_MOVE, CHR_CHECK_ON },
        { 420, FLAG_EVT_MIKATA_APPR, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(5, deadOrAlive);

    CHRCHCKSETONLY charaRange[2] = {
        { EM_AKECHI, FLAG_APPR_AKECHI0, CHR_CHECK_ON },
        { EM_AKECHI, FLAG_APPR_AKECHI1, 0 }
    };
    set_Chara_range(2, charaRange);

    HOESETONLY hitObj[2] = { { FLAG_AKECHI_WARP, 16, HIT_OBJ_NORMAL }, { FLAG_HIT_MSG, 17, HIT_OBJ_ONCE } };
    set_Hit_Obj_Event(2, hitObj);

    GENESETONLY gene[5] = { { 583, 1 }, { 598, 2 }, { 613, 3 }, { 628, 4 }, { 643, 5 } };
    set_Generater(5, gene);

    ROOTMOVEONLY rootMove[2] = { { UNIT_AKECHI, 1, 0 }, { UNIT_MIKATA, 2, 0 } };
    set_Root_Move(2, rootMove);

    mdl = pScrSetWork->mdl[MDL_BRIDGE_0];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_BRIDGE_1];
    mdl->Forced_Hide_On();
    VEC bridgePos = { 2903.5f, 0.0f, 3257.0f, 1.0f };
    pEmGroupInfo->Set_MaviWall_Pos(0, 1, bridgePos, bridgePos[1], false);
    mdl = pScrSetWork->mdl[MDL_GATE];
    mdl->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(MDL_GATE, 1, false);
    mdl = pScrSetWork->mdl[MDL_BRIDGE_OPEN_0];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_BRIDGE_OPEN_2];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_BRIDGE_OPEN_1];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_BRIDGE_OPEN_3];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_OPEN];
    mdl->Forced_Hide_On();
    apprAkechi = 0;
    field_0x44c = 0;
    suisyaAngle = 0;
    Akechi_root = 1;
    Panel_flag = 0;
    Akechi_Arrive = 0;
    for (int i = 0; i < MDL_SUISYA_NUM; i++) {
        mdl = pScrSetWork->mdl[MDL_SUISYA + i];
        if (mdl) {
            cParts *wheel = mdl->getPartsPtr(0);
            copyMtx(suisya[i].mat, wheel->getLMat2());
            suisya[i].angle = 0.0f;
        }
    }
}

void r00f::r_Release()
{
}

void r00f::r_Move()
{
    if (Akechi_root && get_Root_Move_flag(UNIT_AKECHI) == 2)
        Flg_on(Sys.roomFlag, FLAG_AKECHI_ARRIVE);
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_MSG)) {
        call_Msg(214, 0);
        Flg_off(Sys.roomFlag, FLAG_HIT_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_PANEL) && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(204)) {
        setPanel();
        Flg_off(Sys.roomFlag, FLAG_PANEL);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ARRIVE_MSG)) {
        if (MSG_BEGUN(209)) {
            pEmGroupInfo->unitDispSet(7, 1);
            pEmGroupInfo->unitDispSet(8, 1);
            pEmGroupInfo->unitDispSet(9, 1);
            pEmGroupInfo->unitDispSet(30, 1);
            pEmGroupInfo->unitDispSet(31, 1);
            pEmGroupInfo->unitDispSet(32, 1);
            pEmGroupInfo->unitDispSet(33, 1);
            pEmGroupInfo->unitNaviMapDispSet(7, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(8, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(9, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(30, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(31, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(32, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(33, 1, 1);
            pEmGroupInfo->setNaviMapEffect(7, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(8, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(9, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(30, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(31, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(32, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(33, cEmGroupInfo::NAVI_EFFECT_BLINK);
            Game.get_pRoom()->get_pCockpit()->sendMsg(210, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Game.get_pRoom()->get_pCockpit()->sendMsg(211, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_off(Sys.roomFlag, FLAG_ARRIVE_MSG);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MIKATA_MOVE)) {
        if (MSG_BEGUN(510)) {
            Flg_off(Sys.roomFlag, FLAG_MIKATA_MOVE);
            pEmGroupInfo->Event_RootStart_Unit(UNIT_MIKATA, 2, 0, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->setNaviMapEffect(UNIT_MIKATA, cEmGroupInfo::NAVI_EFFECT_SHORT);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MIKATA_APPR)) {
        if (MSG_BEGUN(499)) {
            Flg_off(Sys.roomFlag, FLAG_MIKATA_APPR);
            pEmGroupInfo->unitDispSet(12, 1);
            pEmGroupInfo->unitDispSet(13, 1);
            pEmGroupInfo->unitDispSet(14, 1);
            pEmGroupInfo->unitDispSet(15, 1);
            pEmGroupInfo->unitNaviMapDispSet(12, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(13, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(14, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(15, 1, 1);
        }
    }
}

void r00f::r_NotStopPause_Move()
{
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY))
        set_StageSE();
}

void r00f::setPanel()
{
    Scenario->setMissionPanel(9, 0);
    pEmGroupInfo->Set_MaviGoal(0, Goal_Pos, 1);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_AKECHI, 1, 0, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->setNaviMapEffect(UNIT_AKECHI, cEmGroupInfo::NAVI_EFFECT_BLINK);
    Game.get_pRoom()->get_pCockpit()->sendMsg(205, UNIT_AKECHI, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(206, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(207, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_AKECHI);
    info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
    if (info->em)
        info->em->emflg &= ~EMFLG_EVENT_WAIT;
}

void r00f::end_StMsg()
{
}

void r00f::SuisyaMove()
{
    suisyaAngle += 0.008726646f;
    suisyaAngle = Adjust_theta(suisyaAngle);
    for (int i = 0; i < MDL_SUISYA_NUM; i++) {
        MTX rot;
        f32 dir = -1.0f;
        if (i == 0)
            dir = 1.0f;
        cParts *wheel = pScrSetWork->mdl[MDL_SUISYA + i]->getPartsPtr(0);
        suisya[i].angle = Adjust_theta(suisya[i].angle + dir * 0.008726646f);
        sceVu0RotMatrixZ(rot, unitMat, suisya[i].angle);
        capVu0MulMatrix2(wheel->getLMat2(), suisya[i].mat, rot);
        pScrSetWork->mdl[MDL_SUISYA + i]->Signal();
    }
}

void r00f::set_StageSE()
{
    u32 frame = Sys.vsyncCount;

    if (frame >= stageSeFrame + 46) {
        VEC square = { 2657.0f, 3100.0f, 2950.0f, 3174.0f };
        VEC pos = { 2859.0f, 102.0f, 2900.0f, 1.0f };
        if (isInternalSquare(square)) {
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), 0, pos, 0, 0, 0, 0);
            stageSeFrame = frame;
        }
    }
}

void r00f::r_NotStopEvent_Move()
{
    SuisyaMove();
}
