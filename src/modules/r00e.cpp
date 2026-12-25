/* The attack on Xavier's castle with its cogwheels and water: a trap, a war machine and two guards come before him. */
#include "r00e.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "cSndSE.h"
#include "caplib.h"
#include "global.h"

/* The units and enemies that the events move. */
enum
{
    UNIT_MACHINE = 6, /* the war machine on four legs */
    UNIT_XAVIER = 9,
    UNIT_MACHINE_GUARD_0 = 17, /* they appear with the war machine */
    UNIT_MACHINE_GUARD_1 = 18,
    UNIT_GUARD_0 = 20, /* they hold the last gate */
    UNIT_GUARD_1 = 21,
    EM_COMMANDER = 75,
    EM_MACHINE = 119,
    EM_XAVIER = 138,
    EM_CAPTAIN_0 = 166,
    EM_CAPTAIN_1 = 175,
    EM_CAPTAIN_2 = 182,
    EM_CAPTAIN_3 = 191,
    EM_GUARD_0 = 223,
    EM_GUARD_1 = 225,
    UNIT_END = 0xff
};

/* The messages of the room; the last three have no English text. */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201, /* no text */
    MSG_AIM = 202,     /* "Defeat Q-Ball!", which is Xavier */
    MSG_TRAP = 203,
    MSG_COMMANDER = 204,
    MSG_MACHINE = 205
};

/* The sounds of the room. */
enum
{
    SE_SMALL_GEAR = 3,
    SE_BIG_GEAR = 5,
    SE_WATER_FAR = 32,
    SE_WATER_NEAR = 33,
    SE_WATER_3D = 36
};

/* Frames until the sounds are played again. */
#define BIG_GEAR_SE_INTERVAL 31
#define SMALL_GEAR_SE_INTERVAL 26
#define WATER_SE_INTERVAL 58

/* An effect and its position. */
struct EFF_SET
{
    u32 no;  /* 0x00: 0 = end */
    VEC pos; /* 0x10 */
};

static EFF_SET effSet0[12] = {
    { 90, { 1821.4f, 353.7f, 2260.4f } },
    { 90, { 1848.2f, 351.3f, 2307.4f } },
    { 90, { 1844.6f, 351.5f, 2286.9f } },
    { 90, { 1814.0f, 353.1f, 2243.9f } },
    { 552, { 1999.9f, 351.4f, 2200.4f } },
    { 90, { 1805.5f, 351.2f, 2222.9f } },
    { 90, { 1837.0f, 352.4f, 2268.8f } },
    { 289, { 2098.7f, 351.3f, 2153.8f } },
    { 289, { 2098.7f, 351.3f, 2103.8f } },
    { 289, { 2098.7f, 351.3f, 2003.8f } },
    { 289, { 2098.7f, 351.3f, 2053.8f } },
    { 0 },
};
static EFF_SET effSet1[3] = {
    { 472, { 1667.4f, 235.0f, 2296.1f } },
    { 471, { 1745.4f, 335.0f, 2298.1f } },
    { 0 },
};
/* A copy of effSet1 that nothing uses. */
static EFF_SET effSet2[3] = {
    { 472, { 1667.4f, 235.0f, 2296.1f } },
    { 471, { 1745.4f, 335.0f, 2298.1f } },
    { 0 },
};
static EFF_SET *effSetTbl[r00e::EFF_NUM] = { effSet0, effSet1 };

/* For each hit object that switches the scenery: its flag, and whether each group of effects is shown from there on. */
static u16 dispTbl[r00e::DISP_NUM * 3] = {
    r00e::FLAG_DISP + 0, 0, 1,
    r00e::FLAG_DISP + 1, 0, 0,
    r00e::FLAG_DISP + 2, 1, 0,
    r00e::FLAG_DISP + 3, 0, 1,
    r00e::FLAG_DISP + 4, 0, 0,
    r00e::FLAG_DISP + 5, 1, 0,
};
/* All cogwheels. */
static u16 gearMdlTbl[] = { 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, r00e::MDL_END };

VEC r00e::m_bigGearPosTbl[6] = {
    { 1950.0f, 200.0f, 2700.0f },
    { 1950.0f, 200.0f, 2850.0f },
    { 1827.0f, 200.0f, 2774.0f },
    { 1703.0f, 200.0f, 2700.0f },
    { 1703.0f, 200.0f, 2849.0f },
    { POS_END, POS_END, POS_END }
};

VEC r00e::m_smallGearPosTbl[6] = {
    { 1450.0f, 219.0f, 2460.0f },
    { 1390.0f, 221.0f, 2325.0f },
    { 1512.0f, 216.0f, 2325.0f },
    { 1385.0f, 216.0f, 2180.0f },
    { 1515.0f, 214.0f, 2180.0f },
    { POS_END, POS_END, POS_END }
};

VEC r00e::m_waterPosTbl[2] = {
    { 1350.0f, 250.0f, 2910.0f },
    { POS_END, POS_END, POS_END }
};

VEC r00e::m_squarePosTbl[3] = {
    { 2000.0f, 2150.0f, 2300.0f, 2400.0f },
    { 1850.0f, 1940.0f, 1890.0f, 1980.0f },
    { 1800.0f, 2100.0f, 1970.0f, 2400.0f }
};

/* The units that are hidden at the start, besides Xavier, the machine and the two guards. */
u8 unit_disp_id[] = { 13, 14, 15, 16, 17, 18, 27, 28, 29, 30, UNIT_END };
/* Those of the trap (evTrap), with the four captains. */
u8 engun_id_tbl[] = { 13, 14, 15, 16, UNIT_END };
/* The units that fight beside Xavier: the first two from the start, then one after the other. */
u8 engun_id_tbl2[] = { 23, 24, 27, 28, 29, 30 };

/* 1 = the cogwheels speed up, -1 = they slow down. HagurumaInit() sets the acceleration to 0, so the speed never changes. */
static f32 bigGearDir = 1.0f;
static f32 smallGearDir = 1.0f;
static f32 slowGearDir;

void cEv00E_000::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00e::MDL_GATE_0_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_0];
    mdl->Forced_Hide_Off();
    for (u8 i = 0; engun_id_tbl[i] != UNIT_END; i++)
        pEmGroupInfo->unitDispSet(engun_id_tbl[i], 1);
    Scenario->call_Msg(MSG_TRAP, 0);
}

void cEv00E_000::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_0_WALL, 1, true);
    for (u8 i = 0; engun_id_tbl[i] != UNIT_END; i++)
        pEmGroupInfo->unitNaviMapDispSet(engun_id_tbl[i], 1, 1);
}

void cEv00E_001::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00e::MDL_GATE_3_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_3];
    mdl->Forced_Hide_Off();
    pEmGroupInfo->unitDispSet(UNIT_MACHINE_GUARD_0, 1);
    pEmGroupInfo->unitDispSet(UNIT_MACHINE_GUARD_1, 1);
    EmCtrl.emDrawMax = 17;
    Flg_on(Sys.roomFlag, r00e::FLAG_MACHINE_APPEAR);
}

void cEv00E_002::Event_End()
{
    Flg_on(Sys.roomFlag, r00e::FLAG_WIN);
}

void cEv00E_003::Event_End()
{
    Scenario->Set_TimeEvent(r00e::FLAG_MSG, 300);
}

void cEv00E_004::Event_Init()
{
    Scenario->change_StageBGM(33, 120, 160, 1);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cEv00E_004::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_MACHINE, 1);
    Scenario->call_Msg(MSG_MACHINE, 0);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void cEv00E_004::Event_FinalEnd()
{
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MACHINE, 1, 1);
    pEmGroupInfo->setNaviMapEffect(UNIT_MACHINE, cEmGroupInfo::NAVI_EFFECT_SHORT);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MACHINE_GUARD_0, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MACHINE_GUARD_1, 1, 1);
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_3_WALL, 1, true);
}

void cEv00E_005::Event_Init()
{
    Scenario->change_StageBGM(51, 110, 90, 1);
}

void cEv00E_005::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00e::MDL_GATE_6_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_6];
    mdl->Forced_Hide_Off();
}

void cEv00E_005::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_6_WALL, 1, true);
    Flg_on(Sys.roomFlag, r00e::FLAG_BOSS_FIGHT);
    pEmGroupInfo->setNaviMapEffect(UNIT_XAVIER, cEmGroupInfo::NAVI_EFFECT_SHORT);
}

void cEv00E_006::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00e::MDL_GATE_0_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_0];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_1_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_1];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(0);
}

void cEv00E_006::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_0_WALL, 0, true);
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_1_WALL, 0, true);
}

void cEv00E_007::Event_End()
{
    Scenario->call_Msg(MSG_COMMANDER, 0);
}

void cEv00E_008::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00e::MDL_GATE_2_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_2];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(2);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_MACHINE, 1, cEmGroupInfo::ROOT_LOOP | cEmGroupInfo::ROOT_NO_WARP, 0.5f);
    EmCtrl.emDrawMax = 15;
}

void cEv00E_008::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_2_WALL, 0, true);
}

void cEv00E_009::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00e::MDL_GATE_3_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_3];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_4_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_4];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(1);
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_5_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_5];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(5);
    EmCtrl.emDrawMax = 13;
}

void cEv00E_009::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_3_WALL, 0, true);
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_4_WALL, 0, true);
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_5_WALL, 0, true);
}

void cEv00E_00A::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00e::MDL_GATE_6_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_6];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(6);
    pEmGroupInfo->unitDispSet(UNIT_XAVIER, 1);
    EmCtrl.emDrawMax = 15;
}

void cEv00E_00A::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00e::MDL_GATE_6_WALL, 0, true);
}

void cEv00E_00B::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

void cEv00E_00C::Event_End()
{
}

void cEv00E_00D::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_GUARD_0, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD_1, 1);
}

r00e::r00e()
{
    bossGroup = NULL;
}

r00e::~r00e()
{
}

/* Xavier, the machine, the two guards and the units of the trap and of the later fights are hidden until it is
   their turn. Also the start of the cogwheels, whose joints are kept here at angle 0, and of the effects. */
void r00e::r_Initialize()
{
    u8 i;
    int j;
    int k;
    cScrSetMdl *mdl;
    cParts *parts;

    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_1, UNIT_XAVIER);
    set_StMsg(MSG_AIM, UNIT_XAVIER);
    set_All_Event_Num(14);
    set_Event(FLAG_TRAP, &evTrap, 2244, 2324, NULL);
    set_Event(FLAG_GATE_3_CLOSE, &evGate3Close, 2250, 2327, NULL);
    set_Event(FLAG_DISA_XAVIER, &evDisaXavier, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_APPR_COMMANDER, &evApprCommander, 2154, 2382, NULL);
    set_Event(FLAG_MACHINE_APPEAR, &evMachineAppear, 2158, 2384, NULL);
    set_Event(FLAG_APPR_XAVIER, &evApprXavier, 2156, 2383, NULL);
    set_Event(FLAG_CAPTAINS_BEATEN, &evCaptainsBeaten, 2246, 2325, NULL);
    set_Event(FLAG_MSG, &evMsg, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DISA_COMMANDER, &evDisaCommander, 2248, 2326, NULL);
    set_Event(FLAG_DISA_MACHINE, &evDisaMachine, 2252, 2328, NULL);
    set_Event(FLAG_GUARDS_BEATEN, &evGuardsBeaten, 2254, 2329, NULL);
    set_Event(FLAG_WIN, &evWin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_XAVIER_HALF, &evXavierHalf, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_GUARDS_APPEAR, &evGuardsAppear, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_DISA_XAVIER, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_WIN, cREvt::SPFLAG_LAST_EVENT, 1);

    HOESETONLY hitObj[9] = {
        { FLAG_TRAP, MDL_HIT_TRAP, HIT_OBJ_ONCE },
        { FLAG_GATE_3_CLOSE, MDL_HIT_GATE_3, HIT_OBJ_ONCE },
        { FLAG_DISP + 0, MDL_DISP_A + 0, HIT_OBJ_NORMAL },
        { FLAG_DISP + 1, MDL_DISP_A + 1, HIT_OBJ_NORMAL },
        { FLAG_DISP + 2, MDL_DISP_A + 2, HIT_OBJ_NORMAL },
        { FLAG_DISP + 3, MDL_DISP_A + 3, HIT_OBJ_NORMAL },
        { FLAG_DISP + 4, MDL_DISP_B + 0, HIT_OBJ_NORMAL },
        { FLAG_DISP + 5, MDL_DISP_B + 1, HIT_OBJ_NORMAL },
        { FLAG_GUARDS_APPEAR, MDL_HIT_GUARDS, HIT_OBJ_ONCE }
    };
    set_Hit_Obj_Event(9, hitObj);

    u8 hideMdl[] = {
        MDL_GATE_0, MDL_GATE_0_WALL, MDL_GATE_1_OPEN, MDL_GATE_1_WALL, MDL_GATE_2_OPEN, MDL_GATE_2_WALL, MDL_GATE_3,
        MDL_GATE_3_WALL, MDL_GATE_4_OPEN, MDL_GATE_4_WALL, MDL_GATE_5_OPEN, MDL_GATE_5_WALL, MDL_GATE_6_OPEN,
        MDL_GATE_6_WALL, 0xff
    };
    for (i = 0; hideMdl[i] != 0xff; i++)
        pScrSetWork->mdl[hideMdl[i]]->Forced_Hide_On();

    CHRCHCKSETONLY deadOrAlive[15] = {
        { EM_XAVIER, FLAG_DISA_XAVIER, CHR_CHECK_ON },
        { EM_COMMANDER, FLAG_DISA_COMMANDER, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_MACHINE, FLAG_DISA_MACHINE, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GUARD_0, FLAG_GUARD_DIE_0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GUARD_1, FLAG_GUARD_DIE_1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_CAPTAIN_0, FLAG_CAPTAIN_DIE_0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_CAPTAIN_1, FLAG_CAPTAIN_DIE_1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_CAPTAIN_2, FLAG_CAPTAIN_DIE_2, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_CAPTAIN_3, FLAG_CAPTAIN_DIE_3, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 227, FLAG_ENEMY_DIE + 0, CHR_CHECK_ON },
        { 228, FLAG_ENEMY_DIE + 1, CHR_CHECK_ON },
        { 301, FLAG_ENEMY_DIE + 2, CHR_CHECK_ON },
        { 303, FLAG_ENEMY_DIE + 3, CHR_CHECK_ON },
        { 305, FLAG_ENEMY_DIE + 4, CHR_CHECK_ON },
        { 307, FLAG_ENEMY_DIE + 5, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(15, deadOrAlive);

    CHRCHCKSETONLY charaRange[2] = {
        { EM_COMMANDER, FLAG_APPR_COMMANDER, CHR_CHECK_ON },
        { EM_XAVIER, FLAG_APPR_XAVIER, CHR_CHECK_ON }
    };
    set_Chara_range(2, charaRange);

    for (i = 0; unit_disp_id[i] != UNIT_END; i++) {
        pEmGroupInfo->unitDispSet(unit_disp_id[i], 0);
        pEmGroupInfo->unitNaviMapDispSet(unit_disp_id[i], 0, 1);
    }
    pEmGroupInfo->unitDispSet(UNIT_GUARD_0, 0);
    pEmGroupInfo->unitDispSet(UNIT_GUARD_1, 0);
    pEmGroupInfo->unitDispSet(UNIT_XAVIER, 0);
    pEmGroupInfo->unitDispSet(UNIT_MACHINE, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MACHINE, 0, 1);

    effOn[0] = effOn[1] = 1;
    eff_reset(0);
    eff_reset(1);
    gearShown = 1;
    HagurumaInit();
    bossUnitState[0] = bossUnitState[1] = BOSS_UNIT_FIGHT;
    bossUnitState[2] = bossUnitState[3] = bossUnitState[4] = bossUnitState[5] = BOSS_UNIT_WAIT;
    pEmGroupInfo->Set_MaviWall(MDL_GATE_1_WALL, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_2_WALL, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_4_WALL, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_5_WALL, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_6_WALL, 1, false);
    bossGroup = pEmGroupInfo->getEmGroupInfo_Unique_em_id(EM_XAVIER);
    bigGearSeTimer = 0;
    smallGearSeTimer = 0;
    waterSeTimer = 0;

    for (j = 0; j < BIG_GEAR_NUM; j++) {
        mdl = pScrSetWork->mdl[MDL_BIG_GEAR + j];
        if (mdl) {
            for (k = 0; k < BIG_GEAR_PARTS_NUM; k++) {
                parts = mdl->getPartsPtr(k + 1);
                copyMtx(bigGear[j][k].mat, parts->getLMat2());
                bigGear[j][k].angle = 0.0f;
            }
        }
    }
    for (j = 0; j < SMALL_GEAR_NUM; j++) {
        mdl = pScrSetWork->mdl[MDL_SMALL_GEAR + j];
        if (mdl) {
            parts = mdl->getPartsPtr(0);
            copyMtx(smallGear[j].mat, parts->getLMat2());
            smallGear[j].angle = 0.0f;
        }
    }
}

void r00e::r_Release()
{
}

/* Sets the flags for conditions that need more than one defeat, or half of Xavier's health. In the last fight, when the
   units beside Xavier that are fighting are all defeated, the next waiting one appears. */
void r00e::r_Move()
{
    u8 i;
    u8 num;

    if (Flg_ck(Sys.roomFlag, FLAG_GUARD_DIE_0) && Flg_ck(Sys.roomFlag, FLAG_GUARD_DIE_1) && !Flg_ck(Sys.roomFlag, FLAG_GUARD_DIE_END)) {
        Flg_on(Sys.roomFlag, FLAG_GUARDS_BEATEN);
        Flg_on(Sys.roomFlag, FLAG_GUARD_DIE_END);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_CAPTAIN_DIE_0) && Flg_ck(Sys.roomFlag, FLAG_CAPTAIN_DIE_1) && Flg_ck(Sys.roomFlag, FLAG_CAPTAIN_DIE_2)
        && Flg_ck(Sys.roomFlag, FLAG_CAPTAIN_DIE_3) && !Flg_ck(Sys.roomFlag, FLAG_CAPTAIN_DIE_END)) {
        Flg_on(Sys.roomFlag, FLAG_CAPTAINS_BEATEN);
        Flg_on(Sys.roomFlag, FLAG_CAPTAIN_DIE_END);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_XAVIER_HALF_END) && bossGroup && bossGroup->info[0].hp <= bossGroup->info[0].initHp * 0.5f) {
        Flg_on(Sys.roomFlag, FLAG_XAVIER_HALF);
        Flg_on(Sys.roomFlag, FLAG_XAVIER_HALF_END);
    }
    disp_control();
    if (Flg_ck(Sys.roomFlag, FLAG_BOSS_FIGHT)) {
        num = 0;
        for (i = 0; i < BOSS_UNIT_NUM; i++) {
            if (Flg_ck(Sys.roomFlag, FLAG_ENEMY_DIE + i) && bossUnitState[i] != BOSS_UNIT_BEATEN)
                bossUnitState[i] = BOSS_UNIT_BEATEN;
            if (bossUnitState[i] == BOSS_UNIT_FIGHT)
                num++;
        }
        if (num == 0) {
            for (i = 1; i < BOSS_UNIT_NUM; i++) {
                if (bossUnitState[i] == BOSS_UNIT_WAIT) {
                    bossUnitState[i] = BOSS_UNIT_FIGHT;
                    pEmGroupInfo->unitDispSet(engun_id_tbl2[i], 1);
                    pEmGroupInfo->unitNaviMapDispSet(engun_id_tbl2[i], 1, 1);
                    break;
                }
            }
        }
    }
}

void r00e::r_NotStopEvent_Move()
{
    HagurumaMove();
}

void r00e::r_NotStopPause_Move()
{
    SEMove();
}

/* When the player passes one of the hit objects, what he cannot see from there is no longer drawn. */
void r00e::disp_control()
{
    cScrSetMdl *mdl;

    for (u8 i = 0; i < DISP_NUM; i++) {
        if (Flg_ck(Sys.roomFlag, dispTbl[i * 3])) {
            u8 j = 0;
            if (Flg_ck(Sys.roomFlag, FLAG_GEAR_HIDE) && gearShown) {
                gearShown = 0;
                while (gearMdlTbl[j] != MDL_END) {
                    mdl = pScrSetWork->mdl[gearMdlTbl[j]];
                    mdl->Forced_Hide_On();
                    j++;
                }
            } else if (Flg_ck(Sys.roomFlag, FLAG_GEAR_SHOW) && !gearShown) {
                gearShown = 1;
                while (gearMdlTbl[j] != MDL_END) {
                    mdl = pScrSetWork->mdl[gearMdlTbl[j]];
                    mdl->Forced_Hide_Off();
                    j++;
                }
            }
            revive_Hit_Obj_Event(dispTbl[i * 3], 1);
            if (dispTbl[i * 3 + 1])
                eff_set(0);
            else
                eff_reset(0);
            if (dispTbl[i * 3 + 2])
                eff_set(1);
            else
                eff_reset(1);
            Flg_off(Sys.roomFlag, dispTbl[i * 3]);
        }
    }
}

void r00e::eff_set(u32 no)
{
    if (!effOn[no]) {
        effOn[no] = 1;
        EFF_SET *eff = effSetTbl[no];
        while (eff->no) {
            effect_sys.emi_set(eff->no, eff->pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            eff++;
        }
    }
}

void r00e::eff_reset(u32 no)
{
    if (effOn[no]) {
        effOn[no] = 0;
        EFF_SET *eff = effSetTbl[no];
        while (eff->no) {
            effect_sys.eff_del(eff->no, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
            eff++;
        }
    }
}

void r00e::HagurumaInit()
{
    bigGearAtk.range = 18.0f;
    bigGearAtk.power = 0.0f;
    bigGearAtk.basaraUpTime = 0;
    bigGearAtk.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    bigGearAtk.flag = 0;
    bigGearAtk.type = ATK_CK_WORK::ATK_TYPE_EM_B;
    bigGearAtk.no = 0;
    bigGearAtk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    bigGearAtk.se = ATK_CK_WORK::ATK_SE_GEAR;
    smallGearAtk.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    smallGearAtk.range = 13.0f;
    smallGearAtk.power = 0.0f;
    smallGearAtk.basaraUpTime = 0;
    smallGearAtk.flag = 0;
    smallGearAtk.type = ATK_CK_WORK::ATK_TYPE_EM_B;
    smallGearAtk.no = 0;
    smallGearAtk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    smallGearAtk.se = ATK_CK_WORK::ATK_SE_SMALL_GEAR;
    bigGearSpeedMax = 0.25f;
    bigGearSpeedMin = 0.0f;
    bigGearAccel = 0.0f;
    smallGearSpeedMax = 0.3f;
    smallGearSpeedMin = 0.0f;
    smallGearAccel = 0.0f;
    slowGearSpeedMax = 0.015f;
    slowGearSpeedMin = 0.0f;
    slowGearAccel = 0.0f;
    bigGearSpeed = 0.25f;
    smallGearSpeed = 0.3f;
    slowGearSpeed = 0.015f;
}

/* Turns the cogwheels, each kind at its own speed. The speed could rise and fall between two limits, but its acceleration is 0. */
void r00e::HagurumaMove()
{
    int frame = Game.get_pRoom()->gameFrameCnt;

    bigGearSpeed += bigGearAccel * bigGearDir;
    if (bigGearSpeed > bigGearSpeedMax) {
        bigGearSpeed = bigGearSpeedMax;
        bigGearDir = -1.0f;
    }
    if (bigGearSpeed < bigGearSpeedMin) {
        bigGearSpeed = bigGearSpeedMin;
        bigGearDir = 1.0f;
    }
    smallGearSpeed += smallGearAccel * smallGearDir;
    if (smallGearSpeed > smallGearSpeedMax) {
        smallGearSpeed = smallGearSpeedMax;
        smallGearDir = -1.0f;
    }
    if (smallGearSpeed < smallGearSpeedMin) {
        smallGearSpeed = smallGearSpeedMin;
        smallGearDir = 1.0f;
    }
    slowGearSpeed += slowGearAccel * smallGearDir; /* the direction of the small ones, not slowGearDir */
    if (slowGearSpeed > slowGearSpeedMax) {
        slowGearSpeed = slowGearSpeedMax;
        slowGearDir = -1.0f;
    }
    if (slowGearSpeed < slowGearSpeedMin) {
        slowGearSpeed = slowGearSpeedMin;
        slowGearDir = 1.0f;
    }

    for (int i = 0; i < BIG_GEAR_NUM; i++) {
        cScrSetMdl *mdl = pScrSetWork->mdl[MDL_BIG_GEAR + i];
        if (!mdl->check_Forced_Hide()) {
            for (int j = 0; j < BIG_GEAR_PARTS_NUM; j++) {
                MTX mat;
                f32 dir = j != 1 ? 1.0f : -1.0f;
                f32 speed = j == 2 ? slowGearSpeed : bigGearSpeed;
                speed *= dir;
                cParts *parts = mdl->getPartsPtr(j + 1);
                bigGear[i][j].angle = Adjust_theta(bigGear[i][j].angle + speed);
                sceVu0RotMatrixY(mat, unitMat, bigGear[i][j].angle);
                capVu0MulMatrix2(parts->getLMat2(), bigGear[i][j].mat, mat);
                copyMtx(parts->get_oldLMat(), parts->getLMat2());
                mdl->Signal();
            }
            if (i == frame % BIG_GEAR_NUM) {
                VEC pos;
                copyVec(pos, mdl->pos);
                pos[1] += 17.0f;
                Haguruma_atk_set(pos, &bigGearAtk, 1000.0f);
            }
        }
    }
    for (int i = 0; i < SMALL_GEAR_NUM; i++) {
        cScrSetMdl *mdl = pScrSetWork->mdl[MDL_SMALL_GEAR + i];
        if (!mdl->check_Forced_Hide()) {
            MTX mat;
            f32 dir = i < 4 ? 1.0f : -1.0f;
            cParts *parts = mdl->getPartsPtr(0);
            smallGear[i].angle = Adjust_theta(smallGear[i].angle + smallGearSpeed * dir);
            sceVu0RotMatrixX(mat, unitMat, smallGear[i].angle);
            capVu0MulMatrix2(parts->getLMat2(), smallGear[i].mat, mat);
            copyMtx(parts->get_oldLMat(), parts->getLMat2());
            mdl->Signal();
            if (i == frame % SMALL_GEAR_NUM)
                Haguruma_atk_set(mdl->pos, &smallGearAtk, 1000.0f);
        }
    }
}

/* The sounds of the cogwheels and of the water, each at its own interval and only near the camera or in its area. */
void r00e::SEMove()
{
    u32 count = Sys.vsyncCount;
    u32 now;

    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_END)) {
        bigGearSeTimer = count % BIG_GEAR_SE_INTERVAL;
        smallGearSeTimer = count % SMALL_GEAR_SE_INTERVAL;
        waterSeTimer = count % WATER_SE_INTERVAL;
        return;
    }
    now = count % BIG_GEAR_SE_INTERVAL;
    if (bigGearSeTimer >= now) {
        for (u8 i = 0; m_bigGearPosTbl[i][0] != POS_END; i++) {
            VEC pos;
            copyVec(pos, m_bigGearPosTbl[i]);
            if (isInternalCameraSquare(pos))
                SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_BIG_GEAR, pos, 0, 0, 0, 0);
        }
    }
    bigGearSeTimer = now;
    now = count % SMALL_GEAR_SE_INTERVAL;
    if (smallGearSeTimer >= now) {
        for (u8 i = 0; m_smallGearPosTbl[i][0] != POS_END; i++) {
            VEC pos;
            copyVec(pos, m_smallGearPosTbl[i]);
            if (isInternalCameraSquare(pos))
                SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_SMALL_GEAR, pos, 0, 0, 0, 0);
        }
    }
    smallGearSeTimer = now;
    now = count % WATER_SE_INTERVAL;
    if (waterSeTimer >= now) {
        VEC unused; /* not used */
        if (isInternalSquare(m_squarePosTbl[0]) || isInternalSquare(m_squarePosTbl[1])) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_WATER_FAR, 0);
        } else if (isInternalSquare(m_squarePosTbl[2])) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_WATER_NEAR, 0);
        } else {
            for (u8 i = 0; m_waterPosTbl[i][0] != POS_END; i++) {
                VEC pos;
                copyVec(pos, m_waterPosTbl[i]);
                if (isInternalCameraSquare(pos))
                    SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_WATER_3D, pos, 0, 0, 0, 0);
            }
        }
    }
    waterSeTimer = now;
}

void r00e::Haguruma_atk_set(f32 *pos, ATK_CK_WORK *work, f32 power)
{
    work->power = power;
    work->flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08;
    work->basaraUpTime = 0;
    Attack_ck_no_enemy(pos, *work);
}
