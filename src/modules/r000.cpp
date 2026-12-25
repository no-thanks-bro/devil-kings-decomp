/* The battle against Shingen in his own territory, part of it in fog. Yukimura and Sasuke stand in the way. */
#include "r000.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "cScroll.h"
#include "cSndSE.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "global.h"
#include "main.h"

/* The units that the events move. */
enum
{
    UNIT_YUKIMURA = 7,
    UNIT_SASUKE = 8,
    UNIT_SHINGEN = 9,
    UNIT_MIKATA_0 = 10,
    UNIT_MIKATA_1 = 11,
    UNIT_RESCUE = 12, /* 8 units */
    UNIT_RESCUE_NUM = 8,
    UNIT_ENEMY_0 = 28, /* the messengers that come out of the gate and run to Shingen */
    UNIT_ENEMY_1 = 29,
    UNIT_ENEMY_2 = 30,
    UNIT_GUARD = 31, /* 6 units around Shingen */
    UNIT_GUARD_NUM = 6,
    UNIT_NINJA_0 = 42,
    UNIT_NINJA_1 = 43
};

enum
{
    EM_YUKIMURA = 141,
    EM_SASUKE = 167,
    EM_SHINGEN = 177,
    /* the messengers */
    EM_ENEMY_0 = 413,
    EM_ENEMY_1 = 416,
    EM_ENEMY_2 = 417
};

enum
{
    EFF_FOG_0 = 636, /* only deleted, nothing starts it */
    EFF_FOG_1 = 637, /* the clouds, set every half second while the player is in the fog */
    /* The sounds of the stage */
    SE_FOREST_BORDER = 32,
    SE_FOREST = 33
};

/* The messages of the stage */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201,
    MSG_AIM = 202,        /* "Defeat Red Minotaur!", which is Shingen */
    MSG_START_3 = 203,
    MSG_START_4 = 204,
    MSG_YUKIMURA_FLEES_0 = 208,
    MSG_YUKIMURA_FLEES_1 = 209, /* no English text */
    MSG_DENREI_0 = 211,   /* the messengers must not reach Shingen */
    MSG_DENREI_1 = 212,
    MSG_SHINGEN_0 = 216,  /* Shingen comes himself */
    MSG_SHINGEN_1 = 217,
    MSG_SHINGEN_2 = 218,
    MSG_FOG_IN_0 = 219,
    MSG_FOG_IN_1 = 220,   /* no text */
    MSG_SASUKE_FLEES = 223,
    MSG_SASUKE_DIES = RoomBase::MSG_BOSS_DIE_PL + 2, /* his last words */
    MSG_FOG_OUT_0 = 224,
    MSG_FOG_OUT_1 = 225,
    MSG_FOG_OUT_2 = 226,
    MSG_SHINGEN_FLEES = 234,
    MSG_DENREI_ALL_DIE = 235,
    MSG_YUKIMURA_DIES_0 = 236,
    MSG_YUKIMURA_DIES_1 = 237
};

/* Global_EventFlag */
enum
{
    EVT_ENEMY = 1, /* the messengers have set out */
    EVT_FOG_OUT = 2,
    EVT_DENREI = 4, /* a messenger has reached Shingen */
    EVT_SHINGEN = 8, /* Shingen has been met */
    EVT_URA_GATE = 0x10
};

/* 1: the enemy generals of this battle flee when they are defeated, 0: they do not. */
u8 Gr00_Dead_or_Escape;
u8 Global_EventFlag;
/* The messengers are on their way. */
u8 G_Root_start;
u8 Fog_flag;
/* The last messages of Sasuke and Yukimura; an event waits until they are over. */
u16 gl_r000_ckmsg;
u16 gl_r000_ckYuki;

void cEv000_ApprYukimura::Event_End()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_YUKIMURA, cEmGroupInfo::NAVI_EFFECT_SHORT);
    if (Gr00_Dead_or_Escape == 1)
        pEmGroupInfo->set_NotCallMsg(EM_YUKIMURA, 1);
}

void cEv000_ApprSasuke::Event_End()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_SASUKE, cEmGroupInfo::NAVI_EFFECT_SHORT);
    if (Gr00_Dead_or_Escape == 1)
        pEmGroupInfo->set_NotCallMsg(EM_SASUKE, 1);
    pEmGroupInfo->unitDispSet(UNIT_NINJA_0, 1);
    pEmGroupInfo->unitDispSet(UNIT_NINJA_1, 1);
}

void cEv000_ApprShingen_0::Event_Init()
{
    Scenario->change_StageBGM(40, 100, 180, 1);
    pEmGroupInfo->setNaviMapEffect(UNIT_ENEMY_0, cEmGroupInfo::NAVI_EFFECT_NONE);
    pEmGroupInfo->setNaviMapEffect(UNIT_ENEMY_1, cEmGroupInfo::NAVI_EFFECT_NONE);
    pEmGroupInfo->setNaviMapEffect(UNIT_ENEMY_2, cEmGroupInfo::NAVI_EFFECT_NONE);
}

void cEv000_ApprShingen_0::Event_End()
{
    EmCtrl.emDrawMax = 18;
    pEmGroupInfo->setNaviMapEffect(UNIT_SHINGEN, cEmGroupInfo::NAVI_EFFECT_SHORT);
    if (Gr00_Dead_or_Escape == 1)
        pEmGroupInfo->set_NotCallMsg(EM_SHINGEN, 1);
    Global_EventFlag |= EVT_SHINGEN;
    if (Global_EventFlag & EVT_ENEMY) {
        pEmGroupInfo->Event_RootCancel_Unit(UNIT_ENEMY_0);
        pEmGroupInfo->Event_RootCancel_Unit(UNIT_ENEMY_1);
        pEmGroupInfo->Event_RootCancel_Unit(UNIT_ENEMY_2);
        pEmGroupInfo->unitDispSet(UNIT_ENEMY_0, 0);
        pEmGroupInfo->unitDispSet(UNIT_ENEMY_1, 0);
        pEmGroupInfo->unitDispSet(UNIT_ENEMY_2, 0);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY_0, 0, 0);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY_1, 0, 0);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY_2, 0, 0);
        pEmGroupInfo->change_EmGroupInfoFlag(UNIT_ENEMY_0, cEmGroupInfo::GROUP_LEFT);
        pEmGroupInfo->change_EmGroupInfoFlag(UNIT_ENEMY_1, cEmGroupInfo::GROUP_LEFT);
        pEmGroupInfo->change_EmGroupInfoFlag(UNIT_ENEMY_2, cEmGroupInfo::GROUP_LEFT);
    }
    roomFlgOff(r000::FLAG_EVT_DENREI);
}

void cEv000_ApprShingen_1::Event_Init()
{
    Scenario->change_StageBGM(40, 100, 180, 1);
}

void cEv000_ApprShingen_1::Event_End()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_SHINGEN, cEmGroupInfo::NAVI_EFFECT_SHORT);
    if (Gr00_Dead_or_Escape == 1)
        pEmGroupInfo->set_NotCallMsg(EM_SHINGEN, 1);
    Global_EventFlag |= EVT_SHINGEN;
}

void cEv000_DisaYukimura::Event_End()
{
    if (Gr00_Dead_or_Escape == 1) {
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_YUKIMURA_FLEES_0, MSG_YUKIMURA_FLEES_1, cCockpit::MSG_NONE);
        gl_r000_ckYuki = MSG_YUKIMURA_FLEES_1;
    } else {
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_YUKIMURA_DIES_0, MSG_YUKIMURA_DIES_1, cCockpit::MSG_NONE);
        gl_r000_ckYuki = MSG_YUKIMURA_DIES_1;
    }
    if (!(Global_EventFlag & EVT_URA_GATE)) {
        roomFlgOn(r000::FLAG_YUKIMURA_MSG);
        Scenario->revive_Hit_Obj_Event(r000::FLAG_URA_GATE, 0);
    }
}

void cEv000_DisaSasuke::Event_End()
{
    if (Gr00_Dead_or_Escape == 1) {
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_SASUKE_FLEES, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        gl_r000_ckmsg = MSG_SASUKE_FLEES;
    } else {
        gl_r000_ckmsg = MSG_SASUKE_DIES;
    }
    pEmGroupInfo->unitDispSet(UNIT_NINJA_0, 0);
    pEmGroupInfo->unitDispSet(UNIT_NINJA_1, 0);
    pEmGroupInfo->change_EmGroupInfoFlag(UNIT_NINJA_0, cEmGroupInfo::GROUP_LEFT);
    pEmGroupInfo->change_EmGroupInfoFlag(UNIT_NINJA_1, cEmGroupInfo::GROUP_LEFT);
    roomFlgOn(r000::FLAG_SASUKE_MSG);
}

void cEv000_DisaShingen::Event_End()
{
    if (Gr00_Dead_or_Escape == 1) {
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_SHINGEN_FLEES, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Scenario->set_WinCkMsg(MSG_SHINGEN_FLEES);
    }
    roomFlgOn(ROOM_FLAG_WIN);
}

void cEv000_GT_OP_00::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r000::MDL_GATE_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r000::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
    Scenario->revive_Hit_Obj_Event(r000::FLAG_URA_GATE, 0);
}

void cEv000_GT_OP_00::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r000::MDL_GATE_EVT, 0, true);
    if (!(Global_EventFlag & EVT_SHINGEN)) {
        Scenario->Set_TimeEvent(r000::FLAG_EVT_ENEMY, 60);
        pEmGroupInfo->unitDispSet(UNIT_ENEMY_0, 1);
        pEmGroupInfo->unitDispSet(UNIT_ENEMY_1, 1);
        pEmGroupInfo->unitDispSet(UNIT_ENEMY_2, 1);
        Scenario->Set_TimeEvent(r000::FLAG_MIKATA_START_1, 180);
    }
}

void cEv000_ApprEnemy::Event_Init()
{
}

void cEv000_ApprEnemy::Event_End()
{
    pEmGroupInfo->Event_RootStart_Unit(UNIT_ENEMY_0, 3, cEmGroupInfo::ROOT_KEEP_WAY, 0.7f);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_ENEMY_1, 4, cEmGroupInfo::ROOT_KEEP_WAY, 0.7f);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_ENEMY_2, 5, cEmGroupInfo::ROOT_KEEP_WAY, 0.7f);
    Scenario->revive_Dead_or_Alive(r000::FLAG_ENEMY_DIE_0, 1);
    Scenario->revive_Dead_or_Alive(r000::FLAG_ENEMY_DIE_1, 1);
    Scenario->revive_Dead_or_Alive(r000::FLAG_ENEMY_DIE_2, 1);
    G_Root_start = 1;
    Global_EventFlag |= EVT_ENEMY;
}

void cEv000_ApprEnemy::Event_FinalEnd()
{
    Scenario->setMissionPanel(0, 0);
    roomFlgOn(r000::FLAG_ENEMY_PANEL);
}

void cEv000_Denrei_Arrive::Event_Init()
{
    pEmGroupInfo->setNaviMapEffect(UNIT_ENEMY_0, cEmGroupInfo::NAVI_EFFECT_NONE);
    pEmGroupInfo->setNaviMapEffect(UNIT_ENEMY_1, cEmGroupInfo::NAVI_EFFECT_NONE);
    pEmGroupInfo->setNaviMapEffect(UNIT_ENEMY_2, cEmGroupInfo::NAVI_EFFECT_NONE);
}

void cEv000_Denrei_Arrive::Event_End()
{
    VEC pos = { 1500.0f, 0.0f, 1800.0f, 1.0f };

    pEmGroupInfo->Unit_warp_Unit(UNIT_SHINGEN, pos);
    Scenario->revive_Chara_range(r000::FLAG_EVT_APPR_SHINGEN, 0);
    Scenario->revive_Chara_range(r000::FLAG_APPR_SHINGEN1, 1);
    Global_EventFlag |= EVT_DENREI;
    pEmGroupInfo->unitDispSet(UNIT_GUARD, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 1, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 2, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 3, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 4, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 5, 1);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_SHINGEN_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    if (!(Global_EventFlag & EVT_FOG_OUT)) {
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_SHINGEN_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_SHINGEN_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    }
    pEmGroupInfo->unitDispSet(UNIT_ENEMY_0, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENEMY_1, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENEMY_2, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY_0, 0, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY_1, 0, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY_2, 0, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_SHINGEN, 0, 0);
    pEmGroupInfo->change_EmGroupInfoFlag(UNIT_ENEMY_0, cEmGroupInfo::GROUP_LEFT);
    pEmGroupInfo->change_EmGroupInfoFlag(UNIT_ENEMY_1, cEmGroupInfo::GROUP_LEFT);
    pEmGroupInfo->change_EmGroupInfoFlag(UNIT_ENEMY_2, cEmGroupInfo::GROUP_LEFT);
    roomFlgOff(r000::FLAG_EVT_APPR_SHINGEN);
}

void cEv000_Denrei_Arrive::Event_FinalEnd()
{
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 1, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 2, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 3, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 4, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 5, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_SHINGEN, 1, 1);
}

void cEv000_Fog_In::Event_Init()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cEv000_Fog_In::Event_End()
{
    Fog_flag = 1;
    Scenario->revive_Hit_Obj_Event(r000::FLAG_FOG_IN, 0);
    Scenario->Set_TimeEvent(r000::FLAG_MIKATA_START_0, 600);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FOG_IN_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FOG_IN_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
    g_rScr->alphaFogOfs = 30.0f;
}

void cEv000_Fog_Out::Event_Init()
{
    if (!(Global_EventFlag & EVT_SHINGEN))
        Scenario->change_StageBGM(28, 150, 580, 1);
    effect_sys.eff_del(EFF_FOG_1, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
    effect_sys.eff_del(EFF_FOG_0, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
    WorldLight.ResetToInitFogOfs(1);
    Fog_flag = 0;
    EmCtrl.emDrawMax = 18;
}

void cEv000_Fog_Out::Event_End()
{
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FOG_OUT_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FOG_OUT_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FOG_OUT_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Global_EventFlag |= EVT_FOG_OUT;
    roomFlgOn(r000::FLAG_RESCUE_2);
    g_rScr->alphaFogOfs = 0.0f;
}

void cEv000_Ura_Gate::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r000::MDL_GATE_EVT];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r000::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Global_EventFlag |= EVT_URA_GATE;
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(EM_YUKIMURA, cEmGroupInfo::KEY_BUSYOU, 0);
}

void cEv000_Ura_Gate::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r000::MDL_GATE_EVT, 0, true);
}

r000::r000()
{
}

r000::~r000()
{
}

/* The events in which Yukimura, Sasuke and Shingen are defeated have a cutscene only if the enemy lord escapes from
   this battle (Game.lordEscapes). The allied units UNIT_RESCUE are hidden until they come to help
   (checkRescue). */
void r000::r_Initialize()
{
    u32 evtYukimura;
    u32 evtSasuke;
    u32 evtShingen;
    u32 camYukimura;
    u32 camSasuke;
    u32 camShingen;
    cScrSetMdl *mdl;

    if (Game.lordEscapes)
        Gr00_Dead_or_Escape = 1;
    else
        Gr00_Dead_or_Escape = 0;
    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_1, -1);
    set_StMsg(MSG_AIM, UNIT_SHINGEN);
    set_StMsg(MSG_START_3, -1);
    set_StMsg(MSG_START_4, -1);
    if (Gr00_Dead_or_Escape == 1) {
        evtYukimura = 2052;
        evtSasuke = 2058;
        evtShingen = 2066;
        camYukimura = 2336;
        camSasuke = 2339;
        camShingen = 2342;
    } else {
        evtYukimura = cREvt::EVT_NONE;
        evtSasuke = cREvt::EVT_NONE;
        evtShingen = cREvt::EVT_NONE;
        camYukimura = cREvt::EVT_NONE;
        camSasuke = cREvt::EVT_NONE;
        camShingen = cREvt::EVT_NONE;
    }
    set_All_Event_Num(13);
    set_Event(FLAG_APPR_YUKIMURA, &evApprYukimura, 2050, 2335, NULL);
    set_Event(FLAG_APPR_SASUKE, &evApprSasuke, 2070, 2344, NULL);
    set_Event(FLAG_EVT_APPR_SHINGEN, &evApprShingen0, 2064, 2341, NULL);
    set_Event(FLAG_APPR_SHINGEN1, &evApprShingen1, 2062, 2340, NULL);
    set_Event(FLAG_DISA_YUKIMURA, &evDisaYukimura, evtYukimura, camYukimura, NULL);
    set_Event(FLAG_DISA_SASUKE, &evDisaSasuke, evtSasuke, camSasuke, NULL);
    set_Event(FLAG_DISA_SHINGEN, &evDisaShingen, evtShingen, camShingen, NULL);
    set_Event(FLAG_EVT_GATE, &evGateOpen, 2172, 2283, NULL);
    set_Event(FLAG_EVT_ENEMY, &evApprEnemy, 2068, 2343, NULL);
    set_Event(FLAG_EVT_DENREI, &evDenreiArrive, 2054, 2337, NULL);
    set_Event(FLAG_FOG_IN, &evFogIn, 2056, 2338, NULL);
    set_Event(FLAG_EVT_FOG_OUT, &evFogOut, 2060, 2284, NULL);
    set_Event(FLAG_URA_GATE, &evUraGate, 2172, 2283, NULL);
    set_Evt_Spflag(FLAG_DISA_SHINGEN, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY charaRange[4] = {
        { EM_YUKIMURA, FLAG_APPR_YUKIMURA, CHR_CHECK_ON },
        { EM_SASUKE, FLAG_APPR_SASUKE, CHR_CHECK_ON },
        { EM_SHINGEN, FLAG_EVT_APPR_SHINGEN, CHR_CHECK_ON },
        { EM_SHINGEN, FLAG_APPR_SHINGEN1, 0 }
    };
    set_Chara_range(4, charaRange);

    CHRCHCKSETONLY deadOrAlive[8] = {
        { EM_YUKIMURA, FLAG_DISA_YUKIMURA, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_SASUKE, FLAG_DISA_SASUKE, CHR_CHECK_ON },
        { EM_SHINGEN, FLAG_DISA_SHINGEN, CHR_CHECK_ON },
        { 52, FLAG_RESCUE_0, CHR_CHECK_ON },
        { 68, FLAG_RESCUE_1, CHR_CHECK_ON },
        { EM_ENEMY_0, FLAG_ENEMY_DIE_0, 0 },
        { EM_ENEMY_1, FLAG_ENEMY_DIE_1, 0 },
        { EM_ENEMY_2, FLAG_ENEMY_DIE_2, 0 }
    };
    set_Dead_or_Alive(8, deadOrAlive);

    HOESETONLY hitObj[5] = {
        { FLAG_FOG_IN, 3, HIT_OBJ_NORMAL },
        { FLAG_FOG_IN, 4, HIT_OBJ_NORMAL },
        { FLAG_FOG_IN, 5, HIT_OBJ_NORMAL },
        { FLAG_FOG_IN, 7, HIT_OBJ_NORMAL },
        { FLAG_URA_GATE, 9, HIT_OBJ_NORMAL }
    };
    set_Hit_Obj_Event(5, hitObj);

    ROOTMOVEONLY rootMove[3] = { { UNIT_ENEMY_0, 3, 0 }, { UNIT_ENEMY_1, 3, 0 }, { UNIT_ENEMY_2, 3, 0 } };
    set_Root_Move(3, rootMove);

    GENESETONLY gene[8] = { { 293, 1 }, { 308, 2 }, { 323, 3 }, { 338, 4 }, { 353, 5 }, { 368, 6 }, { 383, 7 }, { 398, 8 } };
    set_Generater(8, gene);

    mdl = pScrSetWork->mdl[MDL_GATE_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_EVT];
    mdl->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(MDL_GATE_EVT, 1, false);
    for (u32 i = 0; i < UNIT_GUARD_NUM; i++) {
        pEmGroupInfo->unitDispSet(UNIT_GUARD + i, 0);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + i, 0, 0);
    }
    for (u32 i = 0; i < UNIT_RESCUE_NUM; i++) {
        pEmGroupInfo->unitDispSet(UNIT_RESCUE + i, 0);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE + i, 0, 0);
    }
    Global_EventFlag = 0;
    G_Root_start = 0;
    Fog_flag = 0;
    fogStep = 0;
    fogEffect = 0;
    fogPos[0] = 1497.3f;
    fogPos[1] = 0.0f;
    fogPos[2] = 1965.0f;
    fogPos[3] = 1.0f;
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(EM_ENEMY_0, cEmGroupInfo::KEY_GATE, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(EM_ENEMY_1, cEmGroupInfo::KEY_GATE, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(EM_ENEMY_2, cEmGroupInfo::KEY_GATE, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_ENEMY_0, cEmGroupInfo::NAVI_DRAW_GATE, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_ENEMY_1, cEmGroupInfo::NAVI_DRAW_GATE, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_ENEMY_2, cEmGroupInfo::NAVI_DRAW_GATE, 1);
    stageSeFrame = Sys.vsyncCount;
    set_EmPl_MoveArea();
}

void r000::r_Release()
{
}

/* The fog, which gets thicker in three steps as the player nears fogPos; the messengers (UNIT_ENEMY_0 to _2): one has
   reached Shingen, or all are defeated; the marches of the allies; the events that wait for the end of a message. */
void r000::r_Move()
{
    if (Fog_flag == 1) {
        VEC plPos;
        f32 dist;
        u8 step;

        copyVec(plPos, pPl->getWMat2()[3]);
        plPos[1] = 0.0f;
        dist = capVu0LengthAB(fogPos, plPos);
        if (dist < 1100.0f) {
            if (dist < 700.0f)
                step = 3;
            else if (dist < 900.0f)
                step = 2;
            else
                step = 1;
            EmCtrl.emDrawMax = 15;
        } else {
            EmCtrl.emDrawMax = 18;
            step = 0;
        }
        if (fogStep != step) {
            fogStep = step;
            WorldLight.SetFogOfs(fogStep * -50, 40);
            if (fogEffect == 1) {
                if (fogStep == 0) {
                    effect_sys.eff_del(EFF_FOG_0, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
                    fogEffect = 0;
                }
            } else if (fogStep != 0) {
                fogEffect = 1;
            }
        }
        if (fogStep != 0 && Game.get_pRoom()->get_gameFrameCnt() % 30 == 0) {
            VEC pos = { 0.0f, 0.0f, 0.0f, 1.0f };
            effect_sys.emi_set(EFF_FOG_1, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
    }
    if (G_Root_start == 1) {
        if (get_Root_Move_flag(UNIT_ENEMY_0) == cEmGroupInfo::UNIT_ARRIVED ||
            get_Root_Move_flag(UNIT_ENEMY_1) == cEmGroupInfo::UNIT_ARRIVED ||
            get_Root_Move_flag(UNIT_ENEMY_2) == cEmGroupInfo::UNIT_ARRIVED) {
            roomFlgOn(FLAG_EVT_DENREI);
            G_Root_start = 0;
        }
        if (roomFlgCk(FLAG_ENEMY_DIE_0) && roomFlgCk(FLAG_ENEMY_DIE_1) &&
            roomFlgCk(FLAG_ENEMY_DIE_2)) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DENREI_ALL_DIE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            roomFlgOff(FLAG_ENEMY_DIE_0);
            roomFlgOff(FLAG_ENEMY_DIE_1);
            roomFlgOff(FLAG_ENEMY_DIE_2);
            set_SpecialMission(1);
            G_Root_start = 0;
        }
    }
    if (roomFlgCk(FLAG_MIKATA_START_0)) {
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MIKATA_0, 1, 0, ROOT_SPEED_DEFAULT);
        roomFlgOff(FLAG_MIKATA_START_0);
    }
    if (roomFlgCk(FLAG_MIKATA_START_1)) {
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MIKATA_1, 2, 0, ROOT_SPEED_DEFAULT);
        roomFlgOff(FLAG_MIKATA_START_1);
    }
    checkRescue();
    if (roomFlgCk(FLAG_ENEMY_PANEL) && !isMissionPanelMode()) {
        roomFlgOff(FLAG_ENEMY_PANEL);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY_0, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY_1, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY_2, 1, 1);
        pEmGroupInfo->setNaviMapEffect(UNIT_ENEMY_0, cEmGroupInfo::NAVI_EFFECT_BLINK);
        pEmGroupInfo->setNaviMapEffect(UNIT_ENEMY_1, cEmGroupInfo::NAVI_EFFECT_BLINK);
        pEmGroupInfo->setNaviMapEffect(UNIT_ENEMY_2, cEmGroupInfo::NAVI_EFFECT_BLINK);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DENREI_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DENREI_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    }
    if (roomFlgCk(FLAG_YUKIMURA_MSG)) {
        if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(gl_r000_ckYuki)) {
            roomFlgOn(FLAG_EVT_GATE);
            roomFlgOff(FLAG_YUKIMURA_MSG);
        }
    }
    if (roomFlgCk(FLAG_SASUKE_MSG)) {
        if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(gl_r000_ckmsg)) {
            roomFlgOn(FLAG_EVT_FOG_OUT);
            roomFlgOff(FLAG_SASUKE_MSG);
        }
    }
}

void r000::r_NotStopPause_Move()
{
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY) && !roomFlgCk(ROOM_FLAG_END))
        set_StageSE();
}

void r000::set_StageSE()
{
    u32 frame = Sys.vsyncCount;

    if (frame >= stageSeFrame + 57) {
        VEC forest[3] = {
            { 410.0f, 840.0f, 3660.0f, 4120.0f },
            { 840.0f, 1400.0f, 3170.0f, 4020.0f },
            { 1400.0f, 2190.0f, 2870.0f, 3466.0f },
        };
        VEC border[5] = {
            { 770.0f, 1100.0f, 4020.0f, 4250.0f },
            { 1350.0f, 1800.0f, 3466.0f, 3690.0f },
            { 450.0f, 900.0f, 3500.0f, 3660.0f },
            { 1030.0f, 1400.0f, 3080.0f, 3170.0f },
            { 2190.0f, 2275.0f, 2900.0f, 3300.0f },
        };

        if (isInternalSquare(forest[0]) || isInternalSquare(forest[1]) || isInternalSquare(forest[2])) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FOREST, 0);
            stageSeFrame = frame;
        } else if (isInternalSquare(border[0]) || isInternalSquare(border[1]) || isInternalSquare(border[2]) ||
                   isInternalSquare(border[3]) || isInternalSquare(border[4])) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FOREST_BORDER, 0);
            stageSeFrame = frame;
        }
    }
}

void r000::set_EmPl_MoveArea()
{
    cEmGroupInfo::EM_INFO *info;

    info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_SHINGEN);
    if (info->em)
        info->em->setMoveArea(3);
    info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_YUKIMURA);
    if (info->em)
        info->em->setMoveArea(3);
    info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_SASUKE);
    if (info->em)
        info->em->setMoveArea(3);
    info = pEmGroupInfo->getEmGroup_Unique_em_id(1668);
    if (info->em)
        info->em->setMoveArea(3);
    info = pEmGroupInfo->getEmGroup_Unique_em_id(1669);
    if (info->em)
        info->em->setMoveArea(3);
}

/* Each of the three flags can bring allies: every unit that belongs to it comes with a chance of 75%. */
void r000::checkRescue()
{
    int call = 0;

    if (roomFlgCk(FLAG_RESCUE_0)) {
        for (u32 i = 0; i < 2; i++) {
            if (GameRnd() % 100 < 75) {
                roomFlgOn(FLAG_RESCUE_UNIT + i);
                call = 1;
            }
        }
        roomFlgOff(FLAG_RESCUE_0);
    }
    if (roomFlgCk(FLAG_RESCUE_1)) {
        for (u32 i = 0; i < 2; i++) {
            if (GameRnd() % 100 < 75) {
                roomFlgOn(FLAG_RESCUE_UNIT + 2 + i);
                call = 1;
            }
        }
        roomFlgOff(FLAG_RESCUE_1);
    }
    if (roomFlgCk(FLAG_RESCUE_2)) {
        for (u32 i = 0; i < 4; i++) {
            if (GameRnd() % 100 < 75) {
                roomFlgOn(FLAG_RESCUE_UNIT + 4 + i);
                call = 1;
            }
        }
        roomFlgOff(FLAG_RESCUE_2);
    }
    if (call && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN_TOUTYAKU))
        call_EngunToutyaku();
    for (u32 i = 0; i < UNIT_RESCUE_NUM; i++) {
        if (roomFlgCk(FLAG_RESCUE_UNIT + i)) {
            if (MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
                pEmGroupInfo->unitDispSet(UNIT_RESCUE + i, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE + i, 1, 1);
                roomFlgOff(FLAG_RESCUE_UNIT + i);
                roomFlgOn(FLAG_RESCUE_ARRIVED + i);
            }
        }
    }
}
