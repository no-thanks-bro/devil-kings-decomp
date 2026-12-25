/* The battle at the bridge against Akechi, who sets out for Devil's Point, where his men gather. The player should catch him on the way. */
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

/* The units and enemies that the events move. */
enum
{
    UNIT_ARRIVE = 7,       /* 7 to 9: enemies, they appear when Akechi has reached his destination */
    UNIT_MIKATA = 10,
    UNIT_MIKATA_APPR = 12, /* 12 to 15: allies */
    UNIT_AKECHI = 20,
    UNIT_WARP = 28,        /* 28 and 29: enemies, see cEv00f_Akechi_Warp */
    UNIT_ARRIVE_2 = 30,    /* 30 to 33: with UNIT_ARRIVE */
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
    MSG_AIM = 201,       /* "Defeat Reaper!", which is Akechi */
    MSG_START_2 = 202,
    MSG_BRIDGE_0 = 203,  /* the bridge can be crossed */
    MSG_BRIDGE_1 = 204,  /* Akechi says goodbye */
    MSG_RIDE_0 = 205,    /* he is on his way to Devil's Point */
    MSG_RIDE_1 = 206,
    MSG_RIDE_2 = 207,
    MSG_ARRIVE_0 = 209,  /* his men stand there */
    MSG_ARRIVE_1 = 210,
    MSG_ARRIVE_2 = 211,  /* no English text */
    MSG_HIT = 214,
    MSG_APPR_0 = 215,    /* Akechi has been seen */
    MSG_APPR_1 = 216
};

/* The sound of the water wheels */
#define SE_SUISYA 0

/* The water wheels turn by half a degree every frame. */
#define SUISYA_SPEED 0.008726646f

/* Akechi has not reached his destination yet. */
int Akechi_root;
/* Only set to 0. */
int Panel_flag;
/* Akechi has reached his destination. */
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
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
    Scenario->call_GateOpMsg(1);
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_WALL_0];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_WALL_1];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_OPEN_0];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_OPEN_2];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_OPEN_1];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00f::MDL_BRIDGE_OPEN_3];
    mdl->Forced_Hide_Off();
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_BRIDGE_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_BRIDGE_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Flg_on(Sys.roomFlag, r00f::FLAG_PANEL);
}

void cEv00f_BridgeOpen::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(WALL_BRIDGE, 0, true);
}

void cEv00f_GateOpen::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00f::MDL_GATE_WALL];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00f::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
}

void cEv00f_GateOpen::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00f::MDL_GATE_WALL, 0, true);
}

void cEv00f_Akechi_Warp::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_WARP, 1);
    pEmGroupInfo->unitDispSet(UNIT_WARP + 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_WARP, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_WARP + 1, 1, 1);
}

void cEv00f_Akechi_Arrive::Event_End()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_AKECHI, cEmGroupInfo::NAVI_EFFECT_NONE);
    pEmGroupInfo->Set_MaviGoal(0, Goal_Pos, 0);
    Scenario->revive_Hit_Obj_Event(r00f::FLAG_AKECHI_WARP, 0);
    Akechi_root = 0;
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_ARRIVE_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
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
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_APPR_0, MSG_APPR_1, cCockpit::MSG_NONE);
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

/* Akechi can appear twice, first on his way, then at his goal; the condition for FLAG_APPR_AKECHI1 is off at first. The
   defeat of a captain opens the bridge, that of another one the gate. */
void r00f::r_Initialize()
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
    set_Event(FLAG_APPR_AKECHI0, &evApprAkechi0, 2160, 2385, NULL);
    set_Event(FLAG_APPR_AKECHI1, &evApprAkechi1, 2162, 2386, NULL);
    set_Event(FLAG_DISA_AKECHI, &evDisaAkechi, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_MIKATA_MOVE, &evMikataMove, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_MIKATA_APPR, &evMikataAppr, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_DISA_AKECHI, cREvt::SPFLAG_LAST_EVENT, 1);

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

/* The arrival of Akechi, of the units UNIT_ARRIVE and UNIT_ARRIVE_2 and of the allies, the march of UNIT_MIKATA; all
   but the first as soon as their message is shown. */
void r00f::r_Move()
{
    if (Akechi_root && get_Root_Move_flag(UNIT_AKECHI) == cEmGroupInfo::UNIT_ARRIVED)
        Flg_on(Sys.roomFlag, FLAG_AKECHI_ARRIVE);
    if (Flg_ck(Sys.roomFlag, FLAG_HIT_MSG)) {
        call_Msg(MSG_HIT, 0);
        Flg_off(Sys.roomFlag, FLAG_HIT_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_PANEL) && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_BRIDGE_1)) {
        setPanel();
        Flg_off(Sys.roomFlag, FLAG_PANEL);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ARRIVE_MSG)) {
        if (MSG_BEGUN(MSG_ARRIVE_0)) {
            pEmGroupInfo->unitDispSet(UNIT_ARRIVE, 1);
            pEmGroupInfo->unitDispSet(UNIT_ARRIVE + 1, 1);
            pEmGroupInfo->unitDispSet(UNIT_ARRIVE + 2, 1);
            pEmGroupInfo->unitDispSet(UNIT_ARRIVE_2, 1);
            pEmGroupInfo->unitDispSet(UNIT_ARRIVE_2 + 1, 1);
            pEmGroupInfo->unitDispSet(UNIT_ARRIVE_2 + 2, 1);
            pEmGroupInfo->unitDispSet(UNIT_ARRIVE_2 + 3, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE + 1, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE + 2, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE_2, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE_2 + 1, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE_2 + 2, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ARRIVE_2 + 3, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_ARRIVE, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(UNIT_ARRIVE + 1, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(UNIT_ARRIVE + 2, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(UNIT_ARRIVE_2, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(UNIT_ARRIVE_2 + 1, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(UNIT_ARRIVE_2 + 2, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(UNIT_ARRIVE_2 + 3, cEmGroupInfo::NAVI_EFFECT_BLINK);
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_ARRIVE_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_ARRIVE_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_off(Sys.roomFlag, FLAG_ARRIVE_MSG);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MIKATA_MOVE)) {
        if (MSG_BEGUN(MSG_SINGUN_KAISI)) {
            Flg_off(Sys.roomFlag, FLAG_MIKATA_MOVE);
            pEmGroupInfo->Event_RootStart_Unit(UNIT_MIKATA, 2, 0, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->setNaviMapEffect(UNIT_MIKATA, cEmGroupInfo::NAVI_EFFECT_SHORT);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MIKATA_APPR)) {
        if (MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
            Flg_off(Sys.roomFlag, FLAG_MIKATA_APPR);
            pEmGroupInfo->unitDispSet(UNIT_MIKATA_APPR, 1);
            pEmGroupInfo->unitDispSet(UNIT_MIKATA_APPR + 1, 1);
            pEmGroupInfo->unitDispSet(UNIT_MIKATA_APPR + 2, 1);
            pEmGroupInfo->unitDispSet(UNIT_MIKATA_APPR + 3, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_MIKATA_APPR, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_MIKATA_APPR + 1, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_MIKATA_APPR + 2, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_MIKATA_APPR + 3, 1, 1);
        }
    }
}

void r00f::r_NotStopPause_Move()
{
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY))
        set_StageSE();
}

/* Shows the panel; Akechi sets out for his destination. */
void r00f::setPanel()
{
    Scenario->setMissionPanel(9, 0);
    pEmGroupInfo->Set_MaviGoal(0, Goal_Pos, 1);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_AKECHI, 1, 0, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->setNaviMapEffect(UNIT_AKECHI, cEmGroupInfo::NAVI_EFFECT_BLINK);
    /* UNIT_AKECHI is passed as the next message, so the common message 20 follows this one. */
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_RIDE_0, UNIT_AKECHI, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_RIDE_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_RIDE_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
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
    suisyaAngle += SUISYA_SPEED;
    suisyaAngle = Adjust_theta(suisyaAngle);
    for (int i = 0; i < MDL_SUISYA_NUM; i++) {
        MTX rot;
        f32 dir = -1.0f;
        if (i == 0)
            dir = 1.0f;
        cParts *wheel = pScrSetWork->mdl[MDL_SUISYA + i]->getPartsPtr(0);
        suisya[i].angle = Adjust_theta(suisya[i].angle + dir * SUISYA_SPEED);
        sceVu0RotMatrixZ(rot, unitMat, suisya[i].angle);
        capVu0MulMatrix2(wheel->getLMat2(), suisya[i].mat, rot);
        pScrSetWork->mdl[MDL_SUISYA + i]->Signal();
    }
}

void r00f::set_StageSE()
{
    u32 frame = Sys.vsyncCount;

    if (frame >= stageSeFrame + 46) {
        /* min x, max x, min z, max z */
        VEC square = { 2657.0f, 3100.0f, 2950.0f, 3174.0f };
        VEC pos = { 2859.0f, 102.0f, 2900.0f, 1.0f };
        if (isInternalSquare(square)) {
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_SUISYA, pos, 0, 0, 0, 0);
            stageSeFrame = frame;
        }
    }
}

void r00f::r_NotStopEvent_Move()
{
    SuisyaMove();
}
