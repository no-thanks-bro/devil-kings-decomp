#include "cScrSet.h"
#include "r012.h"
#include "caplib.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScroll.h"
#include "global.h"
#include "sub.h"

/* The units that the events move. */
enum
{
    UNIT_AKECHI = 20
};

/* Akechi is still on his way. */
int Akechi_root;
int Panel_flag;
/* Akechi has been met. */
static u8 apprAkechi;

/* Where Akechi goes. */
VEC Goal_Pos = { 2231.8f, 381.8f, 1606.8f, 1.0f };

void cEv012_BridgeOpen::Event_Init()
{
    Scenario->change_StageBGM(36, 60, 100, 1);
    g_rScr->clipGame = 0;
}

void cEv012_BridgeOpen::Event_End()
{
    cScrSetMdl *mdl;

    g_rScr->clipGame = 1;
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_0];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_1];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_OPEN_0];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_OPEN_2];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_OPEN_1];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_OPEN_3];
    mdl->Forced_Hide_Off();
    pEmGroupInfo->Set_MaviWall(0, 0, true);
    Game.get_pRoom()->get_pCockpit()->sendMsg(203, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(204, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Scenario->Set_TimeEvent(r012::FLAG_PANEL, 720);
}

void cEv012_GateOpen::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r012::MDL_GATE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r012::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
    pEmGroupInfo->Set_MaviWall(r012::MDL_GATE, 0, true);
}

void cEv012_Akechi_Warp::Event_End()
{
    pEmGroupInfo->Event_RootCancel_Unit(UNIT_AKECHI);
    pEmGroupInfo->Unit_warp_Unit(UNIT_AKECHI, Goal_Pos);
    Flg_on(Sys.roomFlag, r012::FLAG_AKECHI_ARRIVE);
}

void cEv012_Akechi_Arrive::Event_End()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_AKECHI, cEmGroupInfo::NAVI_EFFECT_NONE);
    pEmGroupInfo->Set_MaviGoal(0, Goal_Pos, 0);
    Scenario->revive_Hit_Obj_Event(r012::FLAG_AKECHI_WARP, 0);
    Akechi_root = 0;
    pEmGroupInfo->unitDispSet(7, 1);
    pEmGroupInfo->unitDispSet(8, 1);
    pEmGroupInfo->unitDispSet(9, 1);
    pEmGroupInfo->unitNaviMapDispSet(7, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(8, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(9, 1, 1);
    Game.get_pRoom()->get_pCockpit()->sendMsg(209, UNIT_AKECHI, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(210, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(211, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    if (!apprAkechi) {
        Scenario->revive_Chara_range(r012::FLAG_APPR_AKECHI0, 0);
        Scenario->revive_Chara_range(r012::FLAG_APPR_AKECHI1, 1);
    }
}

void cEv012_ApprAkechi_0::Event_Init()
{
    Scenario->change_StageBGM(48, 60, 100, 1);
}

void cEv012_ApprAkechi_0::Event_End()
{
    apprAkechi = 1;
}

void cEv012_ApprAkechi_1::Event_Init()
{
    Scenario->change_StageBGM(48, 60, 100, 1);
}

void cEv012_ApprAkechi_1::Event_End()
{
}

void cEv012_DisaAkechi::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

void cEv012_Mikata_Move::Event_End()
{
    pEmGroupInfo->Event_RootStart_Unit(539, 2, 0, ROOT_SPEED_DEFAULT);
}

void cEv012_Mikata_Appr::Event_End()
{
    pEmGroupInfo->unitDispSet(12, 1);
    pEmGroupInfo->unitDispSet(13, 1);
    pEmGroupInfo->unitDispSet(14, 1);
    pEmGroupInfo->unitDispSet(15, 1);
    pEmGroupInfo->unitNaviMapDispSet(12, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(13, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(14, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(15, 1, 1);
    Scenario->call_EngunToutyaku();
}

r012::r012()
{
}

r012::~r012()
{
}

void r012::r_Initialize()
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
    set_Event(FLAG_APPR_AKECHI0, &evApprAkechi0, 2262, 2391, NULL);
    set_Event(FLAG_APPR_AKECHI1, &evApprAkechi1, 2262, 2391, NULL);
    set_Event(FLAG_DISA_AKECHI, &evDisaAkechi, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_MIKATA_MOVE, &evMikataMove, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_MIKATA_APPR, &evMikataAppr, 0xffffffff, 0xffffffff, NULL);

    CHRCHCKSETONLY deadOrAlive[5] = {
        { 115, FLAG_BRIDGE_OPEN, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 260, FLAG_GATE_OPEN, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 567, FLAG_DISA_AKECHI, CHR_CHECK_ON },
        { 217, FLAG_MIKATA_MOVE, CHR_CHECK_ON },
        { 420, FLAG_MIKATA_APPR, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(5, deadOrAlive);

    CHRCHCKSETONLY charaRange[2] = { { 567, FLAG_APPR_AKECHI0, CHR_CHECK_ON }, { 567, FLAG_APPR_AKECHI1, 0 } };
    set_Chara_range(2, charaRange);

    HOESETONLY hitObj[2] = { { FLAG_AKECHI_WARP, 16, HIT_OBJ_NORMAL }, { FLAG_HIT_MSG, 17, HIT_OBJ_ONCE } };
    set_Hit_Obj_Event(2, hitObj);

    GENESETONLY gene[5] = { { 583, 1 }, { 598, 2 }, { 613, 3 }, { 628, 4 }, { 643, 5 } };
    set_Generater(5, gene);

    ROOTMOVEONLY rootMove[2] = { { UNIT_AKECHI, 1, 0 }, { 10, 2, 0 } };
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
    stageBankNo = 0;
    field_0x44c = 0;
    suisyaAngle = 0;
    Akechi_root = 1;
    Panel_flag = 0;
}

void r012::r_Release()
{
}

void r012::r_Move()
{
    if (Akechi_root && get_Root_Move_flag(UNIT_AKECHI) == 2)
        Flg_on(Sys.roomFlag, FLAG_AKECHI_ARRIVE);
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_MSG)) {
        call_Msg(214, 0);
        Flg_off(Sys.roomFlag, FLAG_HIT_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_PANEL)) {
        setPanel();
        Flg_off(Sys.roomFlag, FLAG_PANEL);
    }
    SuisyaMove();
}

void r012::setPanel()
{
    Scenario->setMissionPanel(11, 0);
    pEmGroupInfo->Set_MaviGoal(0, Goal_Pos, 1);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_AKECHI, 1, 0, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->setNaviMapEffect(UNIT_AKECHI, cEmGroupInfo::NAVI_EFFECT_BLINK);
    Game.get_pRoom()->get_pCockpit()->sendMsg(205, UNIT_AKECHI, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(206, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(207, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
}

void r012::end_StMsg()
{
}

void r012::SuisyaMove()
{
    MTX rot;
    VEC axis;
    VEC trans;
    MTX inv;

    suisyaAngle += 0.008726646f;
    suisyaAngle = Adjust_theta(suisyaAngle);
    for (int i = 0; i < MDL_SUISYA_NUM; i++) {
        f32 dir = -1.0f;
        if (i == 0)
            dir = 1.0f;
        cParts *wheel = pScrSetWork->mdl[MDL_SUISYA + i]->getPartsPtr(0);
        cParts *parent = wheel->parent;
        copyVec(axis, pScrSetWork->mdl[MDL_SUISYA + i]->getWMat2()[2]);
        Make_RotMat(rot, axis, unitVec, dir * 0.008726646f);
        f32 (*mat)[4] = wheel->getWMat2();
        copyVec(trans, mat[3]);
        capVu0MulMatrix2(mat, rot, mat);
        copyVec(mat[3], trans);
        sceVu0InversMatrix(inv, parent->getWMat2());
        mat = wheel->getWMat2();
        capVu0MulMatrix2(wheel->getLMat2(), inv, mat);
        pScrSetWork->mdl[MDL_SUISYA + i]->Signal();
    }
}
