/* The attack on Odawara, Ujimasa's castle. Only a bomb opens its great gate, so a demolition man has to get there alive. */
#include "r002.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "global.h"
#include "main.h"

/* The units that the events move. */
enum
{
    UNIT_UJIMASA = 9,
    UNIT_RESCUE_0 = 13,
    UNIT_RESCUE_1 = 14,
    UNIT_RESCUE_2 = 15,
    UNIT_RESCUE_3 = 16,
    UNIT_BOMB = 17, /* the demolition man */
    UNIT_X6 = 20    /* 20 to 25: they appear when the demolition man sets out */
};

enum
{
    EM_UJIMASA = 235,
    EM_BOMB = 378 /* the leader of UNIT_BOMB */
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201, /* no text */
    MSG_AIM = 202,     /* "Defeat Orwik!", which is Ujimasa */
    MSG_START_3 = 203,
    MSG_BIG_GATE = 204,    /* the enemies see the player at the great gate */
    MSG_BOAST = 205,       /* Ujimasa: nobody can destroy it */
    MSG_BLOW_UP = 206,     /* the allies want to blow it up */
    MSG_BOMB_DEMO = 209,   /* the demolition man has arrived */
    MSG_BOMB_DOWN = 210,   /* he is defeated */
    MSG_BOMB_DIE = 211,    /* another one is on his way */
    MSG_GATE_BOMB_0 = 219, /* no text */
    MSG_GATE_BOMB_1 = 220, /* the great gate is destroyed */
    MSG_GATE_BOMB_2 = 221
};

/* What can bring allies; the numbers are those of their units. */
enum
{
    ENGUN_EM_0 = UNIT_RESCUE_0,
    ENGUN_EM_1 = UNIT_RESCUE_1,
    ENGUN_GATE_2 = UNIT_RESCUE_2,
    ENGUN_GATE_3 = UNIT_RESCUE_3
};

/* The scenery is divided into areas; only the visible ones are drawn. */
enum
{
    AREA_NUM = 4,
    AREA_START = 1, /* the only one that is drawn at first */
    AREA_NONE = 0xff
};

/* One area that a passage shows or hides; AREA_NONE = none. */
struct AREA_SW
{
    u8 area;
    u8 on;
};

/* The first and the last model of an area. */
struct AREA_MDL
{
    u32 first;
    u32 last;
};

#define MDL_NONE 0xffffffff

/* Three models of area 2 that are never switched. */
enum
{
    MDL_ALWAYS_0 = 90,
    MDL_ALWAYS_1 = 91,
    MDL_ALWAYS_2 = 92
};

/* The areas that each trigger of the passages shows or hides; there is one trigger for each direction. */
static AREA_SW areaSw[r002::FLAG_AREA_SW_END - r002::FLAG_AREA_SW][2] = {
    { { 2, 0 }, { AREA_NONE, 0 } },
    { { 2, 1 }, { AREA_NONE, 0 } },
    { { 0, 0 }, { 1, 1 } },
    { { 0, 1 }, { 1, 0 } },
    { { 2, 1 }, { AREA_NONE, 0 } },
    { { 2, 0 }, { AREA_NONE, 0 } },
    { { 1, 1 }, { 2, 1 } },
    { { 1, 0 }, { 2, 0 } },
    { { 0, 0 }, { AREA_NONE, 0 } },
    { { 0, 1 }, { AREA_NONE, 0 } },
    { { 3, 0 }, { AREA_NONE, 0 } },
    { { 3, 1 }, { AREA_NONE, 0 } }
};

static AREA_MDL areaMdl[AREA_NUM] = { { 37, 67 }, { 68, 86 }, { 87, 105 }, { 106, 134 } };

/* More models of the same areas. */
static AREA_MDL areaMdl2[AREA_NUM] = { { 135, 137 }, { 138, 138 }, { MDL_NONE, MDL_NONE }, { 139, 139 } };

static void call_Engun(u32 no, f32 percent);

void cEv002_BigGate::Event_Init()
{
}

void cEv002_BigGate::Event_End()
{
    Scenario->call_Msg(MSG_BIG_GATE, 0);
    Flg_on(Sys.roomFlag, r002::FLAG_BIG_GATE_MSG);
    Scenario->revive_Hit_Obj_Event(r002::FLAG_BIG_GATE, 0);
    EmCtrl.emDrawMax = 17;
}

void cEv002_BombPanel::Event_End()
{
    Scenario->setMissionPanel(1, 0);
    Flg_on(Sys.roomFlag, r002::FLAG_BOMB_PANEL);
}

void cEv002_BombDemo::Event_Init()
{
}

void cEv002_BombDemo::Event_End()
{
    Scenario->call_Msg(MSG_BOMB_DEMO, 0);
    Scenario->call_Msg(MSG_BLOW_UP, 0);
    Scenario->call_Msg(MSG_BOAST, 0);
}

void cEv002_BombDemo::Event_FinalEnd()
{
    Flg_on(Sys.roomFlag, r002::FLAG_BOMB_DEMO_MSG);
}

void cEv002_BombStart::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_BOMB, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_BOMB, 1, 1);
    Scenario->revive_Dead_or_Alive(r002::FLAG_BOMB_DIE, 1);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_BOMB, 1, cEmGroupInfo::ROOT_KEEP_WAY, 0.0f);
    Flg_on(Sys.roomFlag, r002::FLAG_BOMB_WALK);
    pEmGroupInfo->setNaviMapEffect(UNIT_BOMB, cEmGroupInfo::NAVI_EFFECT_BLINK);
    Flg_on(Sys.roomFlag, r002::FLAG_EM_X6_SET);
}

void cEv002_EmX6Set::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_X6, 1);
    pEmGroupInfo->unitDispSet(UNIT_X6 + 1, 1);
    pEmGroupInfo->unitDispSet(UNIT_X6 + 2, 1);
    pEmGroupInfo->unitDispSet(UNIT_X6 + 3, 1);
    pEmGroupInfo->unitDispSet(UNIT_X6 + 4, 1);
    pEmGroupInfo->unitDispSet(UNIT_X6 + 5, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_X6, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_X6 + 1, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_X6 + 2, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_X6 + 3, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_X6 + 4, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_X6 + 5, 1, 1);
}

void cEv002_BombDie::Event_End()
{
    Scenario->call_Msg(MSG_BOMB_DOWN, 0);
    Scenario->call_Msg(MSG_BOMB_DIE, 0);
    VEC pos = { 592.0f, 100.0f, 1440.0f, 1.0f };
    pEmGroupInfo->Unit_warp_Unit(UNIT_BOMB, pos);
    Flg_off(Sys.roomFlag, r002::FLAG_BOMB_WALK);
    Flg_on(Sys.roomFlag, r002::FLAG_BOMB_DIE_MSG);
    Flg_on(Sys.roomFlag, r002::FLAG_BOMB_DIED);
}

void cEv002_BombRevive::Event_End()
{
    pEmGroupInfo->groupRevival(EM_BOMB);
    Flg_on(Sys.roomFlag, r002::FLAG_BOMB_WALK);
    pEmGroupInfo->unitDispSet(UNIT_BOMB, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_BOMB, 1, 1);
    Scenario->revive_Dead_or_Alive(r002::FLAG_BOMB_DIE, 1);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_BOMB, 1, cEmGroupInfo::ROOT_KEEP_WAY, 0.0f);
    pEmGroupInfo->setNaviMapEffect(UNIT_BOMB, cEmGroupInfo::NAVI_EFFECT_BLINK);
}

void cEv002_BigGateBomb::Event_Init()
{
    Scenario->fadeout_StageBGM(420);
    pEmGroupInfo->unitDispSet(UNIT_BOMB, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_BOMB, 0, 1);
    Flg_off(Sys.roomFlag, r002::FLAG_BOMB_WALK);
    pEmGroupInfo->change_EmGroupInfoFlag(UNIT_BOMB, cEmGroupInfo::GROUP_LEFT);
}

void cEv002_BigGateBomb::Event_End()
{
    cScrSetMdl *mdl;

    Scenario->change_StageBGM(31, 1, 1, 0);
    mdl = pScrSetWork->mdl[r002::MDL_BIG_GATE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r002::MDL_BIG_GATE_OPEN];
    mdl->Forced_Hide_Off();
    pEmGroupInfo->unitDispSet(6, 1);
    pEmGroupInfo->unitDispSet(26, 1);
    Scenario->call_Msg(MSG_GATE_BOMB_0, 0);
    Scenario->call_Msg(MSG_GATE_BOMB_1, 0);
    Scenario->call_Msg(MSG_GATE_BOMB_2, 0);
    Scenario->revive_Dead_or_Alive(r002::FLAG_OPEN_GATE01, 1);
    if (!Flg_ck(Sys.roomFlag, r002::FLAG_BOMB_DIED))
        Scenario->set_SpecialMission(1);
}

void cEv002_BigGateBomb::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r002::MDL_BIG_GATE, 0, true);
}

void cEv002_OpenGate01::Event_End()
{
    cScrSetMdl *mdl;

    EmCtrl.emDrawMax = 15;
    mdl = pScrSetWork->mdl[r002::MDL_GATE_1];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r002::MDL_GATE_1_NONE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r002::MDL_GATE_1_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(1);
    pEmGroupInfo->unitDispSet(7, 1);
    pEmGroupInfo->unitDispSet(8, 1);
    pEmGroupInfo->unitDispSet(27, 1);
    pEmGroupInfo->unitDispSet(28, 1);
    Scenario->revive_Dead_or_Alive(r002::FLAG_OPEN_GATE02, 1);
    Scenario->revive_Dead_or_Alive(r002::FLAG_OPEN_GATE03, 1);
}

void cEv002_OpenGate01::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r002::MDL_GATE_1_NONE, 0, true);
}

void cEv002_OpenGate02::Event_Init()
{
    Flg_on(Sys.roomFlag, r002::FLAG_AREA_ALL_REQ);
}

void cEv002_OpenGate02::Event_End()
{
    cScrSetMdl *mdl;

    Flg_on(Sys.roomFlag, r002::FLAG_AREA_RESET_REQ);
    mdl = pScrSetWork->mdl[r002::MDL_GATE_2];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r002::MDL_GATE_2_NONE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r002::MDL_GATE_2_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(2);
    if (!Flg_ck(Sys.roomFlag, r002::FLAG_BOSS_UNIT)) {
        Flg_on(Sys.roomFlag, r002::FLAG_BOSS_UNIT);
        pEmGroupInfo->unitDispSet(UNIT_UJIMASA, 1);
    }
}

void cEv002_OpenGate02::Event_FinalEnd()
{
    call_Engun(ENGUN_GATE_2, 75.0f);
    pEmGroupInfo->Set_MaviWall(r002::MDL_GATE_2_NONE, 0, true);
}

void cEv002_OpenGate03::Event_Init()
{
    Flg_on(Sys.roomFlag, r002::FLAG_AREA_ALL_REQ);
}

void cEv002_OpenGate03::Event_End()
{
    cScrSetMdl *mdl;

    Flg_on(Sys.roomFlag, r002::FLAG_AREA_RESET_REQ);
    mdl = pScrSetWork->mdl[r002::MDL_GATE_3];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r002::MDL_GATE_3_NONE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r002::MDL_GATE_3_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(3);
    if (!Flg_ck(Sys.roomFlag, r002::FLAG_BOSS_UNIT)) {
        Flg_on(Sys.roomFlag, r002::FLAG_BOSS_UNIT);
        pEmGroupInfo->unitDispSet(UNIT_UJIMASA, 1);
    }
}

void cEv002_OpenGate03::Event_FinalEnd()
{
    call_Engun(ENGUN_GATE_3, 75.0f);
    pEmGroupInfo->Set_MaviWall(r002::MDL_GATE_3_NONE, 0, true);
}

void cEv002_BossAppear::Event_Init()
{
    Flg_on(Sys.roomFlag, r002::FLAG_AREA_ALL_REQ);
    Scenario->change_StageBGM(42, 90, 180, 1);
}

void cEv002_BossAppear::Event_End()
{
    Flg_on(Sys.roomFlag, r002::FLAG_AREA_RESET_REQ);
    Scenario->revive_Dead_or_Alive(r002::FLAG_BOSS_DIE, 1);
}

void cEv002_BossDie::Event_Init()
{
}

void cEv002_BossDie::Event_End()
{
    Flg_on(Sys.roomFlag, r002::FLAG_WIN);
}

void cEv002_Win::Event_Init()
{
}

void cEv002_Win::Event_End()
{
    Flg_on(Sys.roomFlag, r002::FLAG_AREA_ALL_REQ);
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

r002::r002()
{
}

r002::~r002()
{
}

/* The defeat of a captain opens each of the gates 1 to 3; only the bomb (EM_BOMB) opens the great one. The hit objects of
   FLAG_AREA_SW are the places where disp_ctrl() shows and hides parts of the castle. */
void r002::r_Initialize()
{
    cScrSetMdl *mdl;

    set_All_Event_Num(14);
    set_Event(FLAG_BIG_GATE, &evBigGate, 2076, 2288, NULL);
    set_Event(FLAG_EVT_BOMB_PANEL, &evBombPanel, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BOMB_DEMO, &evBombDemo, 2078, 2347, NULL);
    set_Event(FLAG_BOMB_START, &evBombStart, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EM_X6_SET, &evEmX6Set, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BOMB_DIE, &evBombDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BOMB_REVIVE, &evBombRevive, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BIG_GATE_BOMB, &evBigGateBomb, 2080, 2289, NULL);
    set_Event(FLAG_OPEN_GATE01, &evOpenGate01, 2180, 2290, NULL);
    set_Event(FLAG_OPEN_GATE02, &evOpenGate02, 2182, 2291, NULL);
    set_Event(FLAG_OPEN_GATE03, &evOpenGate03, 2184, 2292, NULL);
    set_Event(FLAG_BOSS_APPEAR, &evBossAppear, 2082, 2348, NULL);
    set_Event(FLAG_BOSS_DIE, &evBossDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_WIN, &evWin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_BOSS_DIE, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_WIN, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[5] = {
        { EM_BOMB, FLAG_BOMB_DIE, 0 },
        { 586, FLAG_OPEN_GATE01, CHR_CHECK_KEY },
        { 612, FLAG_OPEN_GATE02, CHR_CHECK_KEY },
        { 658, FLAG_OPEN_GATE03, CHR_CHECK_KEY },
        { EM_UJIMASA, FLAG_BOSS_DIE, 0 }
    };
    set_Dead_or_Alive(5, deadOrAlive);

    CHRCHCKSETONLY charaRange[1] = { { EM_UJIMASA, FLAG_BOSS_APPEAR, CHR_CHECK_ON } };
    set_Chara_range(1, charaRange);

    ROOTMOVEONLY rootMove[1] = { { UNIT_BOMB, 1, 0 } };
    set_Root_Move(1, rootMove);

    HOESETONLY hitObj[14] = {
        { FLAG_BIG_GATE, 23, HIT_OBJ_NORMAL },
        { FLAG_BIG_GATE, 24, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 0, 25, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 1, 26, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 2, 27, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 3, 28, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 4, 29, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 5, 30, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 6, 31, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 7, 32, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 8, 33, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 9, 34, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 10, 35, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 11, 36, HIT_OBJ_NORMAL }
    };
    set_Hit_Obj_Event(14, hitObj);

    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_1, -1);
    set_StMsg(MSG_AIM, UNIT_UJIMASA);
    set_StMsg(MSG_START_3, -1);
    mdl = pScrSetWork->mdl[MDL_BIG_GATE_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_1_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_1_NONE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_2_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_2_NONE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_3_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_3_NONE];
    mdl->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(MDL_GATE_1_NONE, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_2_NONE, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_3_NONE, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_BIG_GATE, 1, false);
    VEC wallPos = { 374.0f, 0.0f, 2960.0f, 1.0f };
    pEmGroupInfo->Set_MaviWall_Pos(MDL_BIG_GATE, 1, wallPos, 0.0f, false);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(EM_BOMB, cEmGroupInfo::KEY_BOMB, 1);
    pEmGroupInfo->getEmGroup_Unique_em_id(EM_BOMB)->flag |= cEmGroupInfo::EM_INFO_NO_DIE_MSG;
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_BOMB, cEmGroupInfo::NAVI_DRAW_FRIEND, 1);
    uniq_die_check_init();
}

void r002::r_Release()
{
}

void r002::StartEvt_Init()
{
}

/* Hides the areas that cannot be seen from the start, and notes it in FLAG_AREA_HIDE. */
void r002::StartEvt_End()
{
    cScrSetMdl *mdl;
    u32 i;
    u32 j;

    for (i = areaMdl[0].first; i <= areaMdl[0].last; i++) {
        mdl = pScrSetWork->mdl[i];
        mdl->Forced_Hide_On();
    }
    for (i = areaMdl[2].first; i <= areaMdl[2].last; i++) {
        switch (i) {
        case MDL_ALWAYS_0:
        case MDL_ALWAYS_1:
        case MDL_ALWAYS_2:
            break;
        default:
            mdl = pScrSetWork->mdl[i];
            mdl->Forced_Hide_On();
            break;
        }
    }
    for (i = areaMdl[3].first; i <= areaMdl[3].last; i++) {
        mdl = pScrSetWork->mdl[i];
        mdl->Forced_Hide_On();
    }
    for (i = 0; i < AREA_NUM; i++) {
        if (i != AREA_START && areaMdl2[i].first != MDL_NONE) {
            for (j = areaMdl2[i].first; j <= areaMdl2[i].last; j++) {
                mdl = pScrSetWork->mdl[j];
                mdl->Forced_Hide_On();
            }
        }
    }
    Flg_on(Sys.roomFlag, FLAG_AREA_HIDE + 0);
    Flg_on(Sys.roomFlag, FLAG_AREA_HIDE + 2);
    Flg_on(Sys.roomFlag, FLAG_AREA_HIDE + 3);
}

/* Starts what cannot be a condition in the lists: the bomb has reached the great gate, two enemies whose defeat calls
   allies, and the steps around the bomb that wait for a message or a panel to end. */
void r002::r_Move()
{
    if (bomb_arrive_check() == 1) {
        Flg_on(Sys.roomFlag, FLAG_BIG_GATE_BOMB);
        Flg_on(Sys.roomFlag, FLAG_BOMB_ARRIVED);
        revive_Dead_or_Alive(FLAG_BOMB_DIE, 0);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_ENGUN_0) && uniq_die_check(EM_ENGUN_0)) {
        Flg_on(Sys.roomFlag, FLAG_ENGUN_0);
        call_Engun(ENGUN_EM_0, 75.0f);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_ENGUN_1) && uniq_die_check(EM_ENGUN_1)) {
        Flg_on(Sys.roomFlag, FLAG_ENGUN_1);
        call_Engun(ENGUN_EM_1, 75.0f);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_BIG_GATE_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_BIG_GATE) != 1) {
        Flg_off(Sys.roomFlag, FLAG_BIG_GATE_MSG);
        Flg_on(Sys.roomFlag, FLAG_EVT_BOMB_PANEL);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_BOMB_DIE_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_BOMB_DIE) != 1) {
        Flg_off(Sys.roomFlag, FLAG_BOMB_DIE_MSG);
        Flg_on(Sys.roomFlag, FLAG_BOMB_REVIVE);
        pEmGroupInfo->setNaviMapEffect(UNIT_BOMB, cEmGroupInfo::NAVI_EFFECT_SHORT);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_BOMB_DEMO_MSG) && MSG_BEGUN(MSG_BOMB_DEMO)) {
        Flg_on(Sys.roomFlag, FLAG_BOMB_START);
        Flg_off(Sys.roomFlag, FLAG_BOMB_DEMO_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_BOMB_PANEL) && !isMissionPanelMode()) {
        Flg_on(Sys.roomFlag, FLAG_BOMB_DEMO);
        Flg_off(Sys.roomFlag, FLAG_BOMB_PANEL);
    }
    checkRescue();
    disp_ctrl();
}

void r002::r_NotStopEvent_Move()
{
    if (Flg_ck(Sys.roomFlag, FLAG_AREA_ALL_REQ)) {
        dispAllArea();
        Flg_off(Sys.roomFlag, FLAG_AREA_ALL_REQ);
    } else if (Flg_ck(Sys.roomFlag, FLAG_AREA_RESET_REQ)) {
        resetDispAllArea();
        Flg_off(Sys.roomFlag, FLAG_AREA_RESET_REQ);
    }
}

int r002::bomb_arrive_check()
{
    if (Flg_ck(Sys.roomFlag, FLAG_BOMB_WALK) && !Flg_ck(Sys.roomFlag, FLAG_BOMB_ARRIVED))
        return get_Root_Move_flag(UNIT_BOMB) == cEmGroupInfo::UNIT_ARRIVED;
    return 0;
}

/* Allies come, with the given probability in percent. */
static void call_Engun(u32 no, f32 percent)
{
    u32 rnd = GameRnd();

    if (rnd <= (u32)(percent * 255.0f / 100.0f)) {
        Scenario->call_EngunToutyaku();
        switch (no) {
        case ENGUN_EM_0:
            Flg_on(Sys.roomFlag, r002::FLAG_RESCUE_0);
            break;
        case ENGUN_EM_1:
            Flg_on(Sys.roomFlag, r002::FLAG_RESCUE_1);
            break;
        case ENGUN_GATE_2:
            Flg_on(Sys.roomFlag, r002::FLAG_RESCUE_2);
            break;
        case ENGUN_GATE_3:
            Flg_on(Sys.roomFlag, r002::FLAG_RESCUE_3);
            break;
        }
    }
}

/* Shows only the parts of the castle that are near the player: each trigger that he passes shows or hides up to two areas
   (areaSw[]). An area has one or two ranges of models. While FLAG_AREA_ALL is set, only the flags change. */
void r002::disp_ctrl()
{
    for (u32 i = FLAG_AREA_SW; i < FLAG_AREA_SW_END; i++) {
        if (Flg_ck(Sys.roomFlag, i)) {
            Flg_off(Sys.roomFlag, i);
            revive_Hit_Obj_Event(i, 1);
            for (u32 j = 0; j < 2; j++) {
                AREA_SW *sw = &areaSw[i - FLAG_AREA_SW][j];
                if (sw->area == AREA_NONE)
                    continue;
                if (sw->on == 1)
                    Flg_off(Sys.roomFlag, FLAG_AREA_HIDE + sw->area);
                else
                    Flg_on(Sys.roomFlag, FLAG_AREA_HIDE + sw->area);
                if (Flg_ck(Sys.roomFlag, FLAG_AREA_ALL))
                    continue;
                AREA_MDL *range = &areaMdl[sw->area];
                AREA_MDL *range2 = &areaMdl2[sw->area];
                for (u32 k = range->first; k <= range->last; k++) {
                    cScrSetMdl *mdl;
                    switch (k) {
                    case MDL_ALWAYS_0:
                    case MDL_ALWAYS_1:
                    case MDL_ALWAYS_2:
                        break;
                    default:
                        mdl = pScrSetWork->mdl[k];
                        if (sw->on == 1)
                            mdl->Forced_Hide_Off();
                        else
                            mdl->Forced_Hide_On();
                        break;
                    }
                }
                if (range2->first != MDL_NONE) {
                    for (u32 k = range2->first; k <= range2->last; k++) {
                        cScrSetMdl *mdl = pScrSetWork->mdl[k];
                        if (sw->on == 1)
                            mdl->Forced_Hide_Off();
                        else
                            mdl->Forced_Hide_On();
                    }
                }
            }
        }
    }
}

void r002::dispAllArea()
{
    Flg_on(Sys.roomFlag, FLAG_AREA_ALL);
    for (u32 i = areaMdl[0].first; i <= areaMdl[AREA_NUM - 1].last; i++) {
        switch (i) {
        case MDL_ALWAYS_0:
        case MDL_ALWAYS_1:
        case MDL_ALWAYS_2:
            break;
        default:
            pScrSetWork->mdl[i]->Forced_Hide_Off();
            break;
        }
    }
    for (u32 i = areaMdl2[0].first; i <= areaMdl2[AREA_NUM - 1].last; i++)
        pScrSetWork->mdl[i]->Forced_Hide_Off();
}

void r002::resetDispAllArea()
{
    Flg_off(Sys.roomFlag, FLAG_AREA_ALL);
    for (u8 i = 0; i < AREA_NUM; i++) {
        if (Flg_ck(Sys.roomFlag, FLAG_AREA_HIDE + i)) {
            for (u32 j = areaMdl[i].first; j <= areaMdl[i].last; j++) {
                switch (j) {
                case MDL_ALWAYS_0:
                case MDL_ALWAYS_1:
                case MDL_ALWAYS_2:
                    break;
                default:
                    pScrSetWork->mdl[j]->Forced_Hide_On();
                    break;
                }
            }
            if (areaMdl2[i].first != MDL_NONE) {
                for (u32 j = areaMdl2[i].first; j <= areaMdl2[i].last; j++)
                    pScrSetWork->mdl[j]->Forced_Hide_On();
            }
        }
    }
}

void r002::checkRescue()
{
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_0) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_0);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_0, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_0, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_1) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_1);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_1, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_2) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_2);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_2, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_2, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_3) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_3);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_3, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_3, 1, 1);
    }
}
