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
    UNIT_COMMANDER_0 = 5,
    UNIT_COMMANDER_1 = 6,
    UNIT_BOSS = 9,
    EM_COMMANDER_0 = 75,
    EM_COMMANDER_1 = 119,
    EM_BOSS = 138,
    UNIT_END = 0xff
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

/* The sounds are heard again after so many frames. */
#define BIG_GEAR_SE_INTERVAL 31
#define SMALL_GEAR_SE_INTERVAL 26
#define WATER_SE_INTERVAL 58
#define POS_END 4294967296.0f

/* An effect at one place. */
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
/* The same once more; nothing uses it. */
static EFF_SET effSet2[3] = {
    { 472, { 1667.4f, 235.0f, 2296.1f } },
    { 471, { 1745.4f, 335.0f, 2298.1f } },
    { 0 },
};
static EFF_SET *effSetTbl[r00e::EFF_NUM] = { effSet0, effSet1 };

/* The places where something is switched on or off: the flag, and whether each group of effects is seen from there. */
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

/* Units that are not there at the beginning. */
u8 unit_disp_id[] = { 13, 14, 15, 16, 17, 18, 27, 28, 29, 30, UNIT_END };
/* The friends of event 0. */
u8 engun_id_tbl[] = { 13, 14, 15, 16, UNIT_END };
/* The units that fight beside the boss. */
u8 engun_id_tbl2[] = { 23, 24, 27, 28, 29, 30 };

/* 1 = the wheels turn faster and faster, -1 = slower. */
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
    Scenario->call_Msg(203, 0);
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
    pEmGroupInfo->unitDispSet(17, 1);
    pEmGroupInfo->unitDispSet(18, 1);
    EmCtrl.emDrawMax = 17;
    Flg_on(Sys.roomFlag, r00e::FLAG_COMMANDER_1);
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
    pEmGroupInfo->unitDispSet(UNIT_COMMANDER_1, 1);
    Scenario->call_Msg(205, 0);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 127);
}

void cEv00E_004::Event_FinalEnd()
{
    pEmGroupInfo->unitNaviMapDispSet(UNIT_COMMANDER_1, 1, 1);
    pEmGroupInfo->setNaviMapEffect(UNIT_COMMANDER_1, cEmGroupInfo::NAVI_EFFECT_SHORT);
    pEmGroupInfo->unitNaviMapDispSet(17, 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(18, 1, 1);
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
    pEmGroupInfo->setNaviMapEffect(UNIT_BOSS, cEmGroupInfo::NAVI_EFFECT_SHORT);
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
    Scenario->call_Msg(204, 0);
}

void cEv00E_008::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00e::MDL_GATE_2_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00e::MDL_GATE_2];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(2);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_COMMANDER_1, 1, 6, 0.5f);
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
    pEmGroupInfo->unitDispSet(UNIT_BOSS, 1);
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
    pEmGroupInfo->unitDispSet(20, 1);
    pEmGroupInfo->unitDispSet(21, 1);
}

r00e::r00e()
{
    bossGroup = NULL;
}

r00e::~r00e()
{
}

void r00e::r_Initialize()
{
    u8 i;
    int j;
    int k;
    cScrSetMdl *mdl;
    cParts *parts;

    set_StMsg(200, -1);
    set_StMsg(201, UNIT_BOSS);
    set_StMsg(202, UNIT_BOSS);
    set_All_Event_Num(14);
    set_Event(0, &ev000, 2244, 2324, NULL);
    set_Event(1, &ev001, 2250, 2327, NULL);
    set_Event(2, &ev002, 0xffffffff, 0xffffffff, NULL);
    set_Event(3, &ev003, 2154, 2382, NULL);
    set_Event(4, &ev004, 2158, 2384, NULL);
    set_Event(5, &ev005, 2156, 2383, NULL);
    set_Event(6, &ev006, 2246, 2325, NULL);
    set_Event(7, &ev007, 0xffffffff, 0xffffffff, NULL);
    set_Event(8, &ev008, 2248, 2326, NULL);
    set_Event(9, &ev009, 2252, 2328, NULL);
    set_Event(10, &ev00A, 2254, 2329, NULL);
    set_Event(11, &ev00B, 0xffffffff, 0xffffffff, NULL);
    set_Event(12, &ev00C, 0xffffffff, 0xffffffff, NULL);
    set_Event(13, &ev00D, 0xffffffff, 0xffffffff, NULL);
    set_Evt_Spflag(2, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(11, cREvt::SPFLAG_LAST_EVENT, 1);

    HOESETONLY hitObj[9] = {
        { 0, 49, HIT_OBJ_ONCE },
        { 1, 50, HIT_OBJ_ONCE },
        { FLAG_DISP + 0, 21, HIT_OBJ_NORMAL },
        { FLAG_DISP + 1, 22, HIT_OBJ_NORMAL },
        { FLAG_DISP + 2, 23, HIT_OBJ_NORMAL },
        { FLAG_DISP + 3, 24, HIT_OBJ_NORMAL },
        { FLAG_DISP + 4, 27, HIT_OBJ_NORMAL },
        { FLAG_DISP + 5, 28, HIT_OBJ_NORMAL },
        { 13, 51, HIT_OBJ_ONCE }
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
        { EM_BOSS, 2, CHR_CHECK_ON },
        { EM_COMMANDER_0, 8, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_COMMANDER_1, 9, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 223, FLAG_GUARD_DIE_0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 225, FLAG_GUARD_DIE_1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 166, FLAG_CAPTAIN_DIE_0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 175, FLAG_CAPTAIN_DIE_1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 182, FLAG_CAPTAIN_DIE_2, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 191, FLAG_CAPTAIN_DIE_3, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 227, FLAG_ENEMY_DIE + 0, CHR_CHECK_ON },
        { 228, FLAG_ENEMY_DIE + 1, CHR_CHECK_ON },
        { 301, FLAG_ENEMY_DIE + 2, CHR_CHECK_ON },
        { 303, FLAG_ENEMY_DIE + 3, CHR_CHECK_ON },
        { 305, FLAG_ENEMY_DIE + 4, CHR_CHECK_ON },
        { 307, FLAG_ENEMY_DIE + 5, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(15, deadOrAlive);

    CHRCHCKSETONLY charaRange[2] = { { EM_COMMANDER_0, 3, CHR_CHECK_ON }, { EM_BOSS, 5, CHR_CHECK_ON } };
    set_Chara_range(2, charaRange);

    for (i = 0; unit_disp_id[i] != UNIT_END; i++) {
        pEmGroupInfo->unitDispSet(unit_disp_id[i], 0);
        pEmGroupInfo->unitNaviMapDispSet(unit_disp_id[i], 0, 1);
    }
    pEmGroupInfo->unitDispSet(20, 0);
    pEmGroupInfo->unitDispSet(21, 0);
    pEmGroupInfo->unitDispSet(UNIT_BOSS, 0);
    pEmGroupInfo->unitDispSet(UNIT_COMMANDER_1, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_COMMANDER_1, 0, 1);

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
    bossGroup = pEmGroupInfo->getEmGroupInfo_Unique_em_id(EM_BOSS);
    bigGearSeCount = 0;
    smallGearSeCount = 0;
    waterSeCount = 0;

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
    if (!Flg_ck(Sys.roomFlag, FLAG_BOSS_HALF_END) && bossGroup && bossGroup->info[0].hp <= bossGroup->info[0].initHp * 0.5f) {
        Flg_on(Sys.roomFlag, FLAG_BOSS_HALF);
        Flg_on(Sys.roomFlag, FLAG_BOSS_HALF_END);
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

/* The player passes a place: what he cannot see from there is no longer drawn. */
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
            effect_sys.eff_del(eff->no, 0, NULL, NULL, 0);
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
    slowGearSpeed += slowGearAccel * smallGearDir;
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

void r00e::SEMove()
{
    u32 count = Sys.vsyncCount;
    u32 now;

    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_END)) {
        bigGearSeCount = count % BIG_GEAR_SE_INTERVAL;
        smallGearSeCount = count % SMALL_GEAR_SE_INTERVAL;
        waterSeCount = count % WATER_SE_INTERVAL;
        return;
    }
    now = count % BIG_GEAR_SE_INTERVAL;
    if (bigGearSeCount >= now) {
        for (u8 i = 0; m_bigGearPosTbl[i][0] != POS_END; i++) {
            VEC pos;
            copyVec(pos, m_bigGearPosTbl[i]);
            if (isInternalCameraSquare(pos))
                SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_BIG_GEAR, pos, 0, 0, 0, 0);
        }
    }
    bigGearSeCount = now;
    now = count % SMALL_GEAR_SE_INTERVAL;
    if (smallGearSeCount >= now) {
        for (u8 i = 0; m_smallGearPosTbl[i][0] != POS_END; i++) {
            VEC pos;
            copyVec(pos, m_smallGearPosTbl[i]);
            if (isInternalCameraSquare(pos))
                SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_SMALL_GEAR, pos, 0, 0, 0, 0);
        }
    }
    smallGearSeCount = now;
    now = count % WATER_SE_INTERVAL;
    if (waterSeCount >= now) {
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
    waterSeCount = now;
}

void r00e::Haguruma_atk_set(f32 *pos, ATK_CK_WORK *work, f32 power)
{
    work->power = power;
    work->flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08;
    work->basaraUpTime = 0;
    Attack_ck_no_enemy(pos, *work);
}
