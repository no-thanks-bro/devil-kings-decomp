/* A simpler version of the battle of r00f. The file with its units has only one, none of those named here. */
#include "cScrSet.h"
#include "r012.h"
#include "caplib.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScroll.h"
#include "global.h"
#include "sub.h"

/* The units and enemies that the events move. */
enum
{
    UNIT_ARRIVE = 7,       /* 7 to 9: enemies, they appear when Akechi has reached his destination */
    UNIT_MIKATA = 10,
    UNIT_MIKATA_APPR = 12, /* 12 to 15: allies */
    UNIT_AKECHI = 20,
    EM_BRIDGE = 115,
    EM_MIKATA_MOVE = 217,
    EM_GATE = 260,
    EM_MIKATA_APPR = 420,
    EM_AKECHI = 567
};

/* The number of the bridge as a wall on the map (cEmGroupInfo::Set_MaviWall) */
#define WALL_BRIDGE 0

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_AIM = 201,
    MSG_START_2 = 202,
    MSG_BRIDGE_0 = 203,
    MSG_BRIDGE_1 = 204,
    MSG_RIDE_0 = 205,
    MSG_RIDE_1 = 206,
    MSG_RIDE_2 = 207,
    MSG_ARRIVE_0 = 209,
    MSG_ARRIVE_1 = 210,
    MSG_ARRIVE_2 = 211,
    MSG_HIT = 214
};

/* The water wheels turn by half a degree every frame. */
#define SUISYA_SPEED 0.008726646f

/* Akechi has not reached his destination yet. */
int Akechi_root;
/* Only set to 0. */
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
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_WALL_0];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_WALL_1];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_OPEN_0];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_OPEN_2];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_OPEN_1];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r012::MDL_BRIDGE_OPEN_3];
    mdl->Forced_Hide_Off();
    pEmGroupInfo->Set_MaviWall(WALL_BRIDGE, 0, true);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_BRIDGE_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_BRIDGE_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Scenario->Set_TimeEvent(r012::FLAG_PANEL, 720);
}

void cEv012_GateOpen::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r012::MDL_GATE_WALL];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r012::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
    pEmGroupInfo->Set_MaviWall(r012::MDL_GATE_WALL, 0, true);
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
    pEmGroupInfo->unitDispSet(UNIT_ARRIVE, 1);
    pEmGroupInfo->unitDispSet(UNIT_ARRIVE + 1, 1);
    pEmGroupInfo->unitDispSet(UNIT_ARRIVE + 2, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE + 1, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE + 2, 1, 1);
    /* UNIT_AKECHI is passed as the next message, so the common message 20 follows this one. */
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_ARRIVE_0, UNIT_AKECHI, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_ARRIVE_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_ARRIVE_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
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
    /* a slip: this is the leader of UNIT_MIKATA instead of the number of the unit, so nobody marches */
    pEmGroupInfo->Event_RootStart_Unit(539, 2, 0, ROOT_SPEED_DEFAULT);
}

void cEv012_Mikata_Appr::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_MIKATA_APPR, 1);
    pEmGroupInfo->unitDispSet(UNIT_MIKATA_APPR + 1, 1);
    pEmGroupInfo->unitDispSet(UNIT_MIKATA_APPR + 2, 1);
    pEmGroupInfo->unitDispSet(UNIT_MIKATA_APPR + 3, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MIKATA_APPR, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MIKATA_APPR + 1, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MIKATA_APPR + 2, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MIKATA_APPR + 3, 1, 1);
    Scenario->call_EngunToutyaku();
}

r012::r012()
{
}

r012::~r012()
{
}

/* As in r00f, but both appearances of Akechi have the same cutscene, and his defeat is no last event (SPFLAG_LAST_EVENT). */
void r012::r_Initialize()
{
    cScrSetMdl *mdl;

    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_AIM, UNIT_AKECHI);
    set_StMsg(MSG_START_2, -1);
    set_All_Event_Num(10);
    set_Event(FLAG_BRIDGE_OPEN, &evBridgeOpen, 2256, 2330, NULL);
    set_Event(FLAG_GATE_OPEN, &evGateOpen, 2258, 2332, NULL);
    set_Event(FLAG_AKECHI_WARP, &evAkechiWarp, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_AKECHI_ARRIVE, &evAkechiArrive, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_APPR_AKECHI0, &evApprAkechi0, 2262, 2391, NULL);
    set_Event(FLAG_APPR_AKECHI1, &evApprAkechi1, 2262, 2391, NULL);
    set_Event(FLAG_DISA_AKECHI, &evDisaAkechi, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_MIKATA_MOVE, &evMikataMove, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_MIKATA_APPR, &evMikataAppr, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);

    CHRCHCKSETONLY deadOrAlive[5] = {
        { EM_BRIDGE, FLAG_BRIDGE_OPEN, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE, FLAG_GATE_OPEN, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_AKECHI, FLAG_DISA_AKECHI, CHR_CHECK_ON },
        { EM_MIKATA_MOVE, FLAG_EVT_MIKATA_MOVE, CHR_CHECK_ON },
        { EM_MIKATA_APPR, FLAG_EVT_MIKATA_APPR, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(5, deadOrAlive);

    CHRCHCKSETONLY charaRange[2] = {
        { EM_AKECHI, FLAG_APPR_AKECHI0, CHR_CHECK_ON },
        { EM_AKECHI, FLAG_APPR_AKECHI1, 0 }
    };
    set_Chara_range(2, charaRange);

    HOESETONLY hitObj[2] = {
        { FLAG_AKECHI_WARP, MDL_HIT_WARP, HIT_OBJ_NORMAL },
        { FLAG_HIT_MSG, MDL_HIT_MSG, HIT_OBJ_ONCE }
    };
    set_Hit_Obj_Event(2, hitObj);

    GENESETONLY gene[5] = { { 583, 1 }, { 598, 2 }, { 613, 3 }, { 628, 4 }, { 643, 5 } };
    set_Generater(5, gene);

    ROOTMOVEONLY rootMove[2] = { { UNIT_AKECHI, 1, 0 }, { UNIT_MIKATA, 2, 0 } };
    set_Root_Move(2, rootMove);

    mdl = pScrSetWork->mdl[MDL_BRIDGE_WALL_0];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_BRIDGE_WALL_1];
    mdl->Forced_Hide_On();
    VEC bridgePos = { 2903.5f, 0.0f, 3257.0f, 1.0f };
    pEmGroupInfo->Set_MaviWall_Pos(WALL_BRIDGE, 1, bridgePos, bridgePos[1], false); /* the height as its angle, both 0 */
    mdl = pScrSetWork->mdl[MDL_GATE_WALL];
    mdl->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(MDL_GATE_WALL, 1, false);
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
    if (Akechi_root && get_Root_Move_flag(UNIT_AKECHI) == cEmGroupInfo::UNIT_ARRIVED)
        Flg_on(Sys.roomFlag, FLAG_AKECHI_ARRIVE);
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_MSG)) {
        call_Msg(MSG_HIT, 0);
        Flg_off(Sys.roomFlag, FLAG_HIT_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_PANEL)) {
        setPanel();
        Flg_off(Sys.roomFlag, FLAG_PANEL);
    }
    SuisyaMove();
}

/* Shows the panel; Akechi sets out for his destination. */
void r012::setPanel()
{
    Scenario->setMissionPanel(11, 0);
    pEmGroupInfo->Set_MaviGoal(0, Goal_Pos, 1);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_AKECHI, 1, 0, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->setNaviMapEffect(UNIT_AKECHI, cEmGroupInfo::NAVI_EFFECT_BLINK);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_RIDE_0, UNIT_AKECHI, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_RIDE_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_RIDE_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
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

    suisyaAngle += SUISYA_SPEED;
    suisyaAngle = Adjust_theta(suisyaAngle);
    for (int i = 0; i < MDL_SUISYA_NUM; i++) {
        f32 dir = -1.0f;
        if (i == 0)
            dir = 1.0f;
        cParts *wheel = pScrSetWork->mdl[MDL_SUISYA + i]->getPartsPtr(0);
        cParts *parent = wheel->parent;
        copyVec(axis, pScrSetWork->mdl[MDL_SUISYA + i]->getWMat2()[2]);
        Make_RotMat(rot, axis, unitVec, dir * SUISYA_SPEED);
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
