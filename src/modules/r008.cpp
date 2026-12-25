/* The attack on Nobunaga's burning castle. Ranmaru and Nouhime hold the gates on the way to him. */
#include "r008.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cScrSet.h"
#include "cScroll.h"
#include "cSndSE.h"
#include "global.h"

/* The units and enemies that the events move. */
enum
{
    UNIT_NOBUNAGA = 9,
    UNIT_MARCH = 10, /* an allied unit: it marches when the first gate is open */
    EM_NOBUNAGA = 488,
    EM_RANMARU = 219,
    EM_NOUHIME = 816
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_AIM = 201,     /* "Defeat Devil King!", which is Nobunaga */
    MSG_START_2 = 202, /* no text, like the next one */
    MSG_START_3 = 203,
    MSG_EVT00_0 = 206, /* Nobunaga: how well it burns */
    MSG_EVT00_1 = 207, /* no text */
    MSG_FIRE = 220     /* Nobunaga orders Ranmaru to set the fire */
};

/* The sounds of the room. */
enum
{
    SE_FIRE_FAR = 32,
    SE_FIRE_NEAR = 33,
    SE_FIRE_3D = 36
};

/* The effects of the room. */
enum
{
    EFF_PAR_SPARK = 273, /* flying sparks, a particle effect */
    EFF_NOBUNAGA = 355,  /* a fire */
    EFF_HEAT_HAZE = 486, /* distorts the image on the screen */
    EFF_EVT00_0 = 1013,
    EFF_EVT00_1 = 1014
};

/* Frames until the sounds of the fires are played again. */
#define SE_INTERVAL 81

/* A fire that burns while the player is near. */
struct FIRE
{
    u32 no;    /* 0x00 */
    u32 effNo; /* 0x04 */
    VEC pos;   /* 0x10 */
};

FIRE fire[r008::FIRE_NUM] = {
    { 1, 323, { 1941.2f, 12.0f, 1601.4f, 1.0f } },
    { 2, 322, { 1954.3f, 12.0f, 1653.5f, 1.0f } },
    { 3, 321, { 1968.0f, 0.0f, 2102.4f, 1.0f } },
    { 4, 319, { 2360.6f, 12.0f, 2595.0f, 1.0f } },
    { 5, 320, { 2194.3f, 17.0f, 2679.0f, 1.0f } },
    { 6, cEFF_SYSTEM::EFF_NONE }
};

/* The areas near a fire: min x, max x, min z, max z. */
VEC r008::m_squarePosTbl[2] = {
    { 2000.0f, 2450.0f, 2380.0f, 2800.0f },
    { 1780.0f, 2170.0f, 2380.0f, 2800.0f }
};

/* Single fires, heard from their position. */
VEC r008::m_firePosTbl[2] = {
    { 1720.0f, 12.0f, 2800.0f, 0.0f },
    { POS_END, POS_END, POS_END, 0.0f }
};

cEv008_EVT00::cEv008_EVT00()
{
}

void cEv008_EVT00::Event_Init()
{
    int i;
    VEC pos = { 0.0f, 0.0f, 0.0f, 1.0f };

    g_rScr->SetEvClip(-1);
    effect_sys.emi_set(EFF_EVT00_0, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 2);
    effect_sys.emi_set(EFF_EVT00_1, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 2);
    for (i = r008::MDL_INNER; i < r008::MDL_INNER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_Off();
    for (i = r008::MDL_OUTER; i < r008::MDL_OUTER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_On();
    EmCtrl.emDrawMax = 15;
}

void cEv008_EVT00::Event_End()
{
    g_rScr->SetEvClip(1);
    effect_sys.eff_del(EFF_EVT00_0, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
    effect_sys.eff_del(EFF_EVT00_1, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_EVT00_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_EVT00_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
}

cEv008_EVT01::cEv008_EVT01()
{
}

void cEv008_EVT01::Event_Init()
{
    int i;

    for (i = r008::MDL_INNER; i < r008::MDL_INNER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_On();
    for (i = r008::MDL_OUTER; i < r008::MDL_OUTER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_Off();
}

cEv008_RANMARU::cEv008_RANMARU()
{
}

void cEv008_RANMARU::Event_Init()
{
    Scenario->change_StageBGM(45, 100, 180, 1);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 63);
}

void cEv008_RANMARU::Event_End()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

cEv008_RANMARU_DIE::cEv008_RANMARU_DIE()
{
}

void cEv008_RANMARU_DIE::Event_End()
{
    Flg_on(Sys.roomFlag, r008::FLAG_GT_OP_01);
}

cEv008_RANMARU_NIGE::cEv008_RANMARU_NIGE()
{
}

void cEv008_RANMARU_NIGE::Event_End()
{
    Game.get_pRoom()->get_pCockpit()->sendMsg(210, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(211, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Flg_on(Sys.roomFlag, r008::FLAG_GT_OP_01);
}

cEv008_NOUHIME::cEv008_NOUHIME()
{
}

void cEv008_NOUHIME::Event_Init()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 63);
}

void cEv008_NOUHIME::Event_End()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

cEv008_NOUHIME_DIE::cEv008_NOUHIME_DIE()
{
}

void cEv008_NOUHIME_DIE::Event_End()
{
    Flg_on(Sys.roomFlag, r008::FLAG_NOUHIME_DIE_ENGUN);
    Scenario->call_EngunToutyaku();
    Flg_on(Sys.roomFlag, r008::FLAG_GT_OP_02);
}

cEv008_NOUHIME_NIGE::cEv008_NOUHIME_NIGE()
{
}

void cEv008_NOUHIME_NIGE::Event_End()
{
    Flg_on(Sys.roomFlag, r008::FLAG_NOUHIME_NIGE_ENGUN);
    Game.get_pRoom()->get_pCockpit()->sendMsg(214, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(215, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Scenario->call_EngunToutyaku();
    Flg_on(Sys.roomFlag, r008::FLAG_GT_OP_02);
}

cEv008_NOBUNAGA::cEv008_NOBUNAGA()
{
}

void cEv008_NOBUNAGA::Event_Init()
{
    int i;

    Scenario->change_StageBGM(46, 180, 180, 1);
    g_rScr->SetEvClip(2);
    for (i = 0; i < r008::MDL_INSIDE_END - r008::MDL_INSIDE; i++) {
        if (pScrSetWork->mdl[r008::MDL_INSIDE + i])
            pScrSetWork->mdl[r008::MDL_INSIDE + i]->Forced_Hide_On();
    }
    pScrSetWork->mdl[r008::MDL_BOSS_WALL]->Forced_Hide_Off();
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 63);
}

void cEv008_NOBUNAGA::Event_End()
{
    EmCtrl.emDrawMax = 9;
    effect_sys.emi_set(EFF_NOBUNAGA, fire[0].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
    pEmGroupInfo->Set_MaviWall_Pos(r008::MDL_BOSS_WALL, 1, pScrSetWork->mdl[r008::MDL_BOSS_WALL]->pos, pScrSetWork->mdl[r008::MDL_BOSS_WALL]->ang[1], false);
}

cEv008_NOBUNAGA_DIE::cEv008_NOBUNAGA_DIE()
{
}

void cEv008_NOBUNAGA_DIE::Event_End()
{
    Flg_on(Sys.roomFlag, r008::FLAG_WIN);
}

void cEv008_NOBUNAGA_DIE::Event_FinalEnd()
{
}

cEv008_NOBUNAGA_NIGE::cEv008_NOBUNAGA_NIGE()
{
}

void cEv008_NOBUNAGA_NIGE::Event_End()
{
    Game.get_pRoom()->get_pCockpit()->sendMsg(218, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(24, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Flg_on(Sys.roomFlag, r008::FLAG_WIN);
}

cEv008_WIN::cEv008_WIN()
{
}

void cEv008_WIN::Event_Init()
{
    effect_sys.eff_del(EFF_HEAT_HAZE, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
    effect_sys.emi_set(fire[2].effNo, fire[2].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
}

void cEv008_WIN::Event_End()
{
    for (int i = 0; i < r008::MDL_INSIDE_END - r008::MDL_INSIDE; i++) {
        if (pScrSetWork->mdl[r008::MDL_INSIDE + i])
            pScrSetWork->mdl[r008::MDL_INSIDE + i]->Forced_Hide_Off();
    }
    for (int i = r008::MDL_INNER; i < r008::MDL_INNER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_Off();
    for (int i = r008::MDL_OUTER; i < r008::MDL_OUTER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_Off();
    g_rScr->SetEvClip(-1);
    /* No spawn point of enemies is left. */
    if (Scenario->check_Generater() == 1)
        Scenario->set_SpecialMission(1);
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

cEv008_GT_OP_00::cEv008_GT_OP_00()
{
}

void cEv008_GT_OP_00::Event_End()
{
    pScrSetWork->mdl[r008::MDL_GATE_0_EVT]->Forced_Hide_On();
    pScrSetWork->mdl[r008::MDL_GATE_0_OPEN]->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
    pEmGroupInfo->unitDispSet(20, 1);
    pEmGroupInfo->unitDispSet(1, 1);
    pEmGroupInfo->unitDispSet(22, 1);
    pEmGroupInfo->unitDispSet(21, 1);
    pEmGroupInfo->unitDispSet(2, 1);
    pEmGroupInfo->unitDispSet(3, 1);
    pEmGroupInfo->unitDispSet(23, 1);
    pEmGroupInfo->unitDispSet(24, 1);
    pEmGroupInfo->unitDispSet(25, 1);
    pEmGroupInfo->unitDispSet(27, 1);
    pEmGroupInfo->unitDispSet(26, 1);
    pEmGroupInfo->unitDispSet(4, 1);
    pEmGroupInfo->unitDispSet(7, 1);
    pEmGroupInfo->unitDispSet(19, 1);
    Scenario->call_SingunKaisi();
    Flg_on(Sys.roomFlag, r008::FLAG_SINGUN_WAIT);
    pEmGroupInfo->enemyRndSetOff = 0;
}

void cEv008_GT_OP_00::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r008::MDL_GATE_0_EVT, 0, true);
}

cEv008_GT_OP_01::cEv008_GT_OP_01()
{
}

void cEv008_GT_OP_01::Event_Init()
{
    int i;
    u32 no;

    for (no = 0; no < r008::FIRE_NUM; no++) {
        if (fire[no].effNo != cEFF_SYSTEM::EFF_NONE)
            effect_sys.eff_del(fire[no].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
    }
    for (i = r008::MDL_INNER; i < r008::MDL_INNER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_Off();
    for (i = r008::MDL_OUTER; i < r008::MDL_OUTER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_On();
    effect_sys.emi_set(fire[4].effNo, fire[4].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
    g_rScr->SetEvClip(-1);
}

void cEv008_GT_OP_01::Event_End()
{
    effect_sys.eff_del(fire[4].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
    for (u32 i = 0; i < r008::FIRE_NUM; i++) {
        if (Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + i)) {
            Flg_off(Sys.roomFlag, r008::FLAG_FIRE + i);
            Flg_on(Sys.roomFlag, r008::FLAG_HIT + i);
        }
    }
    Scenario->call_GateOpMsg(1);
    pEmGroupInfo->unitDispSet(5, 1);
    pEmGroupInfo->unitDispSet(6, 1);
    pEmGroupInfo->unitDispSet(8, 1);
    if (Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 3) || Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 4))
        g_rScr->SetEvClip(1);
    else if (Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 0) || Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 1) || Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 2))
        g_rScr->SetEvClip(0);
}

void cEv008_GT_OP_01::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r008::MDL_GATE_1_EVT, 0, true);
}

cEv008_GT_OP_02::cEv008_GT_OP_02()
{
}

void cEv008_GT_OP_02::Event_Init()
{
    int i;
    u32 no;

    for (no = 0; no < r008::FIRE_NUM; no++) {
        if (fire[no].effNo != cEFF_SYSTEM::EFF_NONE)
            effect_sys.eff_del(fire[no].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
    }
    for (i = r008::MDL_INNER; i < r008::MDL_INNER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_Off();
    for (i = r008::MDL_OUTER; i < r008::MDL_OUTER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_On();
    effect_sys.emi_set(fire[1].effNo, fire[1].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
    effect_sys.emi_set(fire[2].effNo, fire[2].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
    g_rScr->SetEvClip(-1);
}

void cEv008_GT_OP_02::Event_End()
{
    effect_sys.eff_del(fire[1].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
    effect_sys.eff_del(fire[2].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
    for (u32 i = 0; i < r008::FIRE_NUM; i++) {
        if (Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + i)) {
            Flg_off(Sys.roomFlag, r008::FLAG_FIRE + i);
            Flg_on(Sys.roomFlag, r008::FLAG_HIT + i);
        }
    }
    pScrSetWork->mdl[r008::MDL_GATE_2_EVT]->Forced_Hide_On();
    pScrSetWork->mdl[r008::MDL_GATE_2_OPEN]->Forced_Hide_Off();
    Scenario->call_GateOpMsg(2);
    pEmGroupInfo->unitDispSet(9, 1);
    Flg_on(Sys.roomFlag, r008::FLAG_GT_OP_02_ENGUN);
    Scenario->call_EngunToutyaku();
    if (Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 3) || Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 4))
        g_rScr->SetEvClip(1);
    else if (Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 0) || Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 1) || Flg_ck(Sys.roomFlag, r008::FLAG_FIRE + 2))
        g_rScr->SetEvClip(0);
}

void cEv008_GT_OP_02::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r008::MDL_GATE_2_EVT, 0, true);
}

void cEv008_ENGUN_00::Event_Init()
{
    Scenario->call_EngunToutyaku();
    Flg_on(Sys.roomFlag, r008::FLAG_ENGUN_00_WAIT);
}

void cEv008_ENGUN_01::Event_Init()
{
    Scenario->call_EngunToutyaku();
    Flg_on(Sys.roomFlag, r008::FLAG_ENGUN_01_WAIT);
}

r008::r008()
{
}

r008::~r008()
{
}

void r008::StartEvt_Init()
{
    effect_sys.emi_set(fire[0].effNo, fire[0].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
    pEmGroupInfo->unitDispSet(19, 0);
}

void r008::StartEvt_End()
{
    int i;

    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
    effect_sys.eff_del(fire[0].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
    pEmGroupInfo->unitDispSet(20, 0);
    pEmGroupInfo->unitDispSet(1, 0);
    pEmGroupInfo->unitDispSet(22, 0);
    pEmGroupInfo->unitDispSet(21, 0);
    pEmGroupInfo->unitDispSet(2, 0);
    pEmGroupInfo->unitDispSet(3, 0);
    pEmGroupInfo->unitDispSet(23, 0);
    pEmGroupInfo->unitDispSet(24, 0);
    pEmGroupInfo->unitDispSet(25, 0);
    pEmGroupInfo->unitDispSet(27, 0);
    pEmGroupInfo->unitDispSet(26, 0);
    pEmGroupInfo->unitDispSet(4, 0);
    pEmGroupInfo->unitDispSet(7, 0);
    pEmGroupInfo->unitDispSet(5, 0);
    pEmGroupInfo->unitDispSet(6, 0);
    pEmGroupInfo->unitDispSet(8, 0);
    pEmGroupInfo->unitDispSet(9, 0);
    pEmGroupInfo->unitDispSet(19, 0);
    for (i = MDL_INNER; i < MDL_INNER_END; i++)
        pScrSetWork->mdl[i]->Forced_Hide_On();
}

/* The events .._NIGE, in which somebody flees instead of dying, are in the lists but switched off at once. The hit
   objects of FLAG_HIT lie along the route and start the fires. */
void r008::r_Initialize()
{
    set_All_Event_Num(17);
    set_Event(FLAG_GT_OP_00, &evGtOp00, 2212, 2307, NULL);
    set_Event(FLAG_GT_OP_01, &evGtOp01, 2214, 2309, NULL);
    set_Event(FLAG_GT_OP_02, &evGtOp02, 2216, 2310, NULL);
    set_Event(FLAG_EVT00, &evEvt00, 2108, 2308, NULL);
    set_Event(FLAG_EVT01, &evEvt01, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_RANMARU, &evRanmaru, 2116, 2363, NULL);
    set_Event(FLAG_RANMARU_DIE, &evRanmaruDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_RANMARU_NIGE, &evRanmaruNige, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_NOUHIME, &evNouhime, 2110, 2360, NULL);
    set_Event(FLAG_NOUHIME_DIE, &evNouhimeDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_NOUHIME_NIGE, &evNouhimeNige, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_NOBUNAGA, &evNobunaga, 2112, 2361, NULL);
    set_Event(FLAG_NOBUNAGA_DIE, &evNobunagaDie, 2114, 2362, NULL);
    set_Event(FLAG_NOBUNAGA_NIGE, &evNobunagaNige, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_WIN, &evWin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_ENGUN_00, &evEngun00, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_ENGUN_01, &evEngun01, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_NOBUNAGA_DIE, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_WIN, cREvt::SPFLAG_LAST_EVENT, 1);

    /* The hit objects along the route: model, flag. */
    u16 hitMdl[9][2] = {
        { 8, FLAG_HIT + 4 }, { 10, FLAG_HIT + 3 }, { 9, FLAG_HIT + 4 }, { 12, FLAG_HIT + 2 }, { 11, FLAG_HIT + 3 },
        { 14, FLAG_HIT + 1 }, { 13, FLAG_HIT + 2 }, { 16, FLAG_HIT + 0 }, { 15, FLAG_HIT + 1 }
    };
    HOESETONLY hitObj[11] = {
        { hitMdl[0][1], hitMdl[0][0], HIT_OBJ_NORMAL },
        { hitMdl[1][1], hitMdl[1][0], HIT_OBJ_NORMAL },
        { hitMdl[2][1], hitMdl[2][0], HIT_OBJ_NORMAL },
        { hitMdl[3][1], hitMdl[3][0], HIT_OBJ_NORMAL },
        { hitMdl[4][1], hitMdl[4][0], HIT_OBJ_NORMAL },
        { hitMdl[5][1], hitMdl[5][0], HIT_OBJ_NORMAL },
        { hitMdl[6][1], hitMdl[6][0], HIT_OBJ_NORMAL },
        { hitMdl[7][1], hitMdl[7][0], HIT_OBJ_NORMAL },
        { hitMdl[8][1], hitMdl[8][0], HIT_OBJ_NORMAL },
        { FLAG_HIT + 5, 17, HIT_OBJ_NORMAL },
        { FLAG_EVT00, 8, HIT_OBJ_ONCE }
    };
    set_Hit_Obj_Event(11, hitObj);

    CHRCHCKSETONLY deadOrAlive[9] = {
        { 0, FLAG_GT_OP_00, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_RANMARU, FLAG_RANMARU_NIGE, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_NOUHIME, FLAG_NOUHIME_NIGE, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_NOBUNAGA, FLAG_NOBUNAGA_NIGE, CHR_CHECK_ON },
        { EM_RANMARU, FLAG_GT_OP_01, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_NOUHIME, FLAG_GT_OP_02, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_NOBUNAGA, FLAG_NOBUNAGA_DIE, CHR_CHECK_ON },
        { 813, FLAG_ENGUN_00, CHR_CHECK_ON },
        { 165, FLAG_ENGUN_01, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(9, deadOrAlive);
    Scenario->revive_Dead_or_Alive(FLAG_RANMARU_NIGE, 0);
    Scenario->revive_Dead_or_Alive(FLAG_NOUHIME_NIGE, 0);
    Scenario->revive_Dead_or_Alive(FLAG_NOBUNAGA_NIGE, 0);

    GENESETONLY gene[9] = {
        { 387, 1 }, { 388, 2 }, { 389, 3 }, { 390, 4 }, { 391, 5 }, { 392, 6 }, { 393, 7 }, { 394, 8 }, { 165, 9 }
    };
    set_Generater(9, gene);

    CHRCHCKSETONLY charaRange[3] = {
        { EM_RANMARU, FLAG_RANMARU, CHR_CHECK_ON },
        { EM_NOUHIME, FLAG_NOUHIME, CHR_CHECK_ON },
        { EM_NOBUNAGA, FLAG_NOBUNAGA, CHR_CHECK_ON }
    };
    set_Chara_range(3, charaRange);

    ROOTMOVEONLY rootMove[2] = { { UNIT_MARCH, 1, 0 }, { UNIT_MARCH + 1, 1, 0 } };
    set_Root_Move(2, rootMove);

    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_AIM, UNIT_NOBUNAGA);
    set_StMsg(MSG_START_2, -1);
    set_StMsg(MSG_START_3, -1);
    door_init();
    pEmGroupInfo->enemyRndSetOff = 1;
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void r008::r_Release()
{
}

/* The fire and its message; the reinforcements and the march, each as soon as its message is shown. */
void r008::r_Move()
{
    fire_eff_set_move();
    if (!Flg_ck(Sys.roomFlag, FLAG_PASS_MSG) && PlCtrl.pPl->getWMat2()[3][2] < 4200.0f) {
        Flg_on(Sys.roomFlag, FLAG_PASS_MSG);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FIRE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN_00_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_ENGUN_00_WAIT);
        pEmGroupInfo->unitDispSet(12, 1);
        pEmGroupInfo->unitDispSet(13, 1);
        pEmGroupInfo->unitNaviMapDispSet(12, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(13, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN_01_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_ENGUN_01_WAIT);
        pEmGroupInfo->unitDispSet(14, 1);
        pEmGroupInfo->unitDispSet(15, 1);
        pEmGroupInfo->unitNaviMapDispSet(14, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(15, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_NOUHIME_DIE_ENGUN) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        pEmGroupInfo->unitDispSet(16, 1);
        pEmGroupInfo->unitDispSet(17, 1);
        pEmGroupInfo->unitDispSet(18, 1);
        pEmGroupInfo->unitNaviMapDispSet(16, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(17, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(18, 1, 1);
        Flg_off(Sys.roomFlag, FLAG_NOUHIME_DIE_ENGUN);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_NOUHIME_NIGE_ENGUN) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        pEmGroupInfo->unitDispSet(16, 1);
        pEmGroupInfo->unitDispSet(17, 1);
        pEmGroupInfo->unitDispSet(18, 1);
        pEmGroupInfo->unitNaviMapDispSet(16, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(17, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(18, 1, 1);
        Flg_off(Sys.roomFlag, FLAG_NOUHIME_NIGE_ENGUN);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_GT_OP_02_ENGUN) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        pEmGroupInfo->unitDispSet(16, 1);
        pEmGroupInfo->unitDispSet(17, 1);
        pEmGroupInfo->unitDispSet(18, 1);
        pEmGroupInfo->unitNaviMapDispSet(16, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(17, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(18, 1, 1);
        Flg_off(Sys.roomFlag, FLAG_GT_OP_02_ENGUN);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_SINGUN_WAIT) && MSG_BEGUN(MSG_SINGUN_KAISI)) {
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MARCH, 1, 0, ROOT_SPEED_DEFAULT);
        pEmGroupInfo->setNaviMapEffect(UNIT_MARCH, cEmGroupInfo::NAVI_EFFECT_SHORT);
        Flg_off(Sys.roomFlag, FLAG_SINGUN_WAIT);
    }
}

void r008::r_NotStopPause_Move()
{
    SEMove();
}

void r008::door_init()
{
    pScrSetWork->mdl[MDL_GATE_0_EVT]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_GATE_0_OPEN]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(MDL_GATE_0_EVT, 1, false);
    pScrSetWork->mdl[MDL_GATE_1_EVT]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall_Pos(MDL_GATE_1_EVT, 1, pScrSetWork->mdl[MDL_GATE_1_EVT]->pos, PI / 2.0f, false);
    pScrSetWork->mdl[MDL_GATE_2_EVT]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_GATE_2_OPEN]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(MDL_GATE_2_EVT, 1, false);
    pScrSetWork->mdl[MDL_BOSS_WALL]->Forced_Hide_On();
}

/* Only the fire near the player burns; the parts of the castle that he cannot see are hidden. FLAG_HIT + i: he has come
   to place i; FLAG_FIRE + i: its fire is the one that burns. */
void r008::fire_eff_set_move()
{
    int i;

    if (!Flg_ck(Sys.roomFlag, FLAG_FIRE + 0) && Flg_ck(Sys.roomFlag, FLAG_HIT + 0)) {
        Flg_on(Sys.roomFlag, FLAG_FIRE + 0);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 5);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 1);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 2);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 3);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 4);
        revive_Hit_Obj_Event(FLAG_HIT + 1, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 2, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 3, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 4, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 5, 1);
        Flg_off(Sys.roomFlag, FLAG_HIT + 0);
        effect_sys.emi_set(fire[0].effNo, fire[0].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
        effect_sys.eff_del_fire(fire[1].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[2].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[3].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[4].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        VEC pos = { 0.0f, 0.0f, 0.0f, 1.0f }; /* not used */
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_FIRE + 1) && Flg_ck(Sys.roomFlag, FLAG_HIT + 1)) {
        if (Flg_ck(Sys.roomFlag, FLAG_FIRE + 2)) {
            VEC pos = { 0.0f, 0.0f, 0.0f, 1.0f };
            effect_sys.emi_set(EFF_HEAT_HAZE, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
        }
        Flg_on(Sys.roomFlag, FLAG_FIRE + 1);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 5);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 0);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 2);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 3);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 4);
        revive_Hit_Obj_Event(FLAG_HIT + 0, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 2, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 3, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 4, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 5, 1);
        Flg_off(Sys.roomFlag, FLAG_HIT + 1);
        effect_sys.emi_set(fire[1].effNo, fire[1].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
        effect_sys.eff_del_fire(fire[0].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[2].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[3].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[4].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_FIRE + 2) && Flg_ck(Sys.roomFlag, FLAG_HIT + 2)) {
        g_rScr->SetEvClip(-1);
        g_rScr->SetEvClip(0);
        Flg_on(Sys.roomFlag, FLAG_FIRE + 2);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 5);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 1);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 0);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 3);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 4);
        revive_Hit_Obj_Event(FLAG_HIT + 1, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 0, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 3, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 4, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 5, 1);
        Flg_off(Sys.roomFlag, FLAG_HIT + 2);
        effect_sys.emi_set(fire[2].effNo, fire[2].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
        effect_sys.eff_del_fire(fire[1].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[0].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[3].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[4].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del(EFF_HEAT_HAZE, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_FIRE + 3) && Flg_ck(Sys.roomFlag, FLAG_HIT + 3)) {
        if (Flg_ck(Sys.roomFlag, FLAG_FIRE + 4))
            effect_sys.par_set(EFF_PAR_SPARK, 0, 0);
        g_rScr->SetEvClip(-1);
        g_rScr->SetEvClip(1);
        Flg_on(Sys.roomFlag, FLAG_FIRE + 3);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 5);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 1);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 2);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 0);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 4);
        revive_Hit_Obj_Event(FLAG_HIT + 1, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 2, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 0, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 4, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 5, 1);
        Flg_off(Sys.roomFlag, FLAG_HIT + 3);
        effect_sys.emi_set(fire[3].effNo, fire[3].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
        effect_sys.eff_del_fire(fire[1].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[2].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[0].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[4].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del(EFF_HEAT_HAZE, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_FIRE + 4) && Flg_ck(Sys.roomFlag, FLAG_HIT + 4)) {
        Flg_on(Sys.roomFlag, FLAG_FIRE + 4);
        if (Flg_ck(Sys.roomFlag, FLAG_FIRE + 3))
            effect_sys.par_del(EFF_PAR_SPARK, 0, NULL, 1);
        g_rScr->SetEvClip(1);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 5);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 1);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 2);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 3);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 0);
        revive_Hit_Obj_Event(FLAG_HIT + 1, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 2, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 3, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 0, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 5, 1);
        Flg_off(Sys.roomFlag, FLAG_HIT + 4);
        effect_sys.emi_set(fire[4].effNo, fire[4].pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
        effect_sys.eff_del_fire(fire[1].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[2].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[3].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del_fire(fire[0].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL);
        effect_sys.eff_del(EFF_HEAT_HAZE, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
        for (i = MDL_INNER; i < MDL_INNER_END; i++)
            pScrSetWork->mdl[i]->Forced_Hide_Off();
        for (i = MDL_OUTER; i < MDL_OUTER_END; i++)
            pScrSetWork->mdl[i]->Forced_Hide_On();
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_FIRE + 5) && Flg_ck(Sys.roomFlag, FLAG_HIT + 5)) {
        Flg_on(Sys.roomFlag, FLAG_FIRE + 5);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 4);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 1);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 2);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 3);
        Flg_off(Sys.roomFlag, FLAG_FIRE + 0);
        revive_Hit_Obj_Event(FLAG_HIT + 4, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 1, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 2, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 3, 1);
        revive_Hit_Obj_Event(FLAG_HIT + 0, 1);
        Flg_off(Sys.roomFlag, FLAG_HIT + 5);
        effect_sys.eff_del(fire[4].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
        effect_sys.eff_del(fire[1].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
        effect_sys.eff_del(fire[2].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
        effect_sys.eff_del(fire[3].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
        effect_sys.eff_del(fire[0].effNo, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
        effect_sys.eff_del(EFF_HEAT_HAZE, cEFF_SYSTEM::EFF_KIND_ROOM, NULL, NULL, 0);
        effect_sys.par_del(EFF_PAR_SPARK, 0, NULL, 1);
        g_rScr->SetEvClip(-1);
        for (i = MDL_INNER; i < MDL_INNER_END; i++)
            pScrSetWork->mdl[i]->Forced_Hide_On();
        for (i = MDL_OUTER; i < MDL_OUTER_END; i++)
            pScrSetWork->mdl[i]->Forced_Hide_Off();
    }
}

/* Every SE_INTERVAL frames the sounds of the fire: near or far by the area of the player, and single fires near the camera. */
void r008::SEMove()
{
    u32 frame = Sys.vsyncCount;
    u32 now = Sys.vsyncCount;

    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_END)) {
        seTimer = frame % SE_INTERVAL;
        return;
    }
    now %= SE_INTERVAL;
    if (seTimer >= now) {
        VEC unused; /* not used */
        VEC pos;
        copyVec(pos, pPl->getWMat2()[3]);
        if (isInternalSquare(m_squarePosTbl[0]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_NEAR, 0);
        else if (isInternalSquare(m_squarePosTbl[1]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_FAR, 0);
        if (Flg_ck(Sys.roomFlag, FLAG_FIRE + 0))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_FAR, 0);
        if (Flg_ck(Sys.roomFlag, FLAG_FIRE + 1))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_FAR, 0);
        if (Flg_ck(Sys.roomFlag, FLAG_FIRE + 2)) {
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_FAR, fire[3].pos, 0, 0, 0, 0);
        } else {
            u8 i = 0;
            while (m_firePosTbl[i][0] != POS_END) {
                VEC firePos;
                copyVec(firePos, m_firePosTbl[i]);
                if (isInternalCameraSquare(firePos)) {
                    SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_FIRE_3D, firePos, 0, 0, 0, 0);
                }
                i++;
            }
        }
    }
    seTimer = now;
}
