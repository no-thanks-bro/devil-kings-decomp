/* The battle for the flooded castle of Takamatsu with its cogwheels: allies hold three gates against the armies of
   Mouri, who comes himself when six of his captains are defeated. */
#include "r004.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "cSndSE.h"
#include "caplib.h"
#include "global.h"
#include "main.h"

/* The units that the events move. */
enum
{
    /* they land when their gate is open */
    UNIT_DOOR_1 = 5,
    UNIT_DOOR_0 = 6,
    UNIT_DOOR_2B = 7,
    UNIT_DOOR_2A = 8,
    UNIT_MOURI = 9, /* he lands when all gates are open and enough captains are defeated */
    /* the allies at the gates */
    UNIT_DOOR_2A_FRIEND = 13,
    UNIT_DOOR_2B_FRIEND = 14,
    UNIT_DOOR_0_FRIEND = 15,
    UNIT_DOOR_1_FRIEND = 16,
    UNIT_MOURI_GUARD = 29,
    UNIT_MOURI_GUARD_END = 35
};

/* The captains with an event of their own. */
enum
{
    EM_DOOR_0 = 408,
    EM_DOOR_2 = 412,
    EM_MOURI = 580
};

/* The messages of the room */
enum
{
    MSG_START = 200,
    MSG_START_1 = 201,
    MSG_DOOR_0_WARN = 203, /* the gate will not hold for long */
    MSG_DOOR_0_BROKEN = 204,
    MSG_DOOR_1_WARN = 205,
    MSG_DOOR_1_BROKEN = 206,
    MSG_DOOR_1_ATTACK = 207, /* the order to attack */
    MSG_DOOR_2_WARN = 208,
    MSG_DOOR_2_BROKEN = 209,
    MSG_DOOR_2_ATTACK = 210,
    MSG_EM_DIE_ENOUGH = 211, /* Mouri now comes himself */
    MSG_MOURI = 212,         /* his main army has landed */
    MSG_DOOR_0_UNIT = 213,   /* reinforcements have landed */
    MSG_DOOR_1_UNIT = 214,
    MSG_DOOR_2_UNIT = 215
};

/* The sounds of the stage */
enum
{
    SE_STAGE_0 = 1, /* always heard, both together */
    SE_STAGE_1 = 2,
    SE_SMALL_GEAR = 3,
    SE_BIG_GEAR = 5
};

/* The number of defeated captains that brings Mouri. */
#define EM_DIE_MAX 6

/* When a gate is broken, the allies there fall after two more minutes. */
#define DIE_TIME 7200


/* The captains that count for EM_DIE_MAX. */
u32 emuid_tbl[r004::EM_NUM] = { 0, 155, 245, 408, 412, 453, 479, 500, 521 };

/* The flag that is set when each of them is defeated. */
u32 evflag_tbl[r004::EM_NUM] = {
    r004::FLAG_EM_DIE + 0, r004::FLAG_EM_DIE + 1, r004::FLAG_EM_DIE + 2,
    r004::FLAG_EM_DIE + 3, r004::FLAG_EM_DIE + 4, r004::FLAG_EM_DIE + 5,
    r004::FLAG_EM_DIE + 6, r004::FLAG_EM_DIE + 7, r004::FLAG_EM_DIE + 8,
};

int r004::m_bigGearEvtNoTbl[BIG_GEAR_NUM] = { 0, 1, 2, 3, 4, 5, 7, 8 };

/* The fifth and the seventh are 100 and 200 beside their wheel (a slip). */
VEC r004::m_bigGearPosTbl[] = {
    { 1200.0f, 16.0f, 1450.0f },
    { 1849.0f, 4.0f, 1750.0f },
    { 1749.0f, 0.36f, 1900.0f },
    { 2049.0f, 6.0f, 2200.0f },
    { 2289.0f, 1.0f, 2301.0f },
    { 3374.0f, 3.5f, 2273.0f },
    { 3350.0f, -4.6f, 2400.0f },
    { 3650.0f, -1.6f, 2275.0f },
    { POS_END, POS_END, POS_END }
};

int r004::m_smallGearEvtNoTbl[SMALL_GEAR_NUM] = { 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26 };

VEC r004::m_smallGearPosTbl[] = {
    { 913.0f, 17.0f, 1241.0f },
    { 1111.0f, 17.0f, 1689.0f },
    { 1301.0f, 18.7f, 1746.0f },
    { 1409.0f, 17.0f, 1765.0f },
    { 2082.0f, 18.5f, 2390.0f },
    { 2191.0f, 17.0f, 2400.0f },
    { POS_END, POS_END, POS_END }
};

VEC r004::m_gateIconPosTbl[4] = {
    { 2943.0f, -4.5f, 2176.0f },
    { 3493.0f, -3.8f, 2154.0f },
    { 1897.0f, -2.6f, 1599.0f },
    { 2035.0f, -2.6f, 1737.0f }
};

f32 r004::m_gateIconAngleTbl[4] = { 0.0f, 0.0f, -PI / 4.0f, -PI / 4.0f };

/* 1 = the cogwheels speed up, -1 = they slow down */
static f32 bigGearDir = 1.0f;
static f32 smallGearDir = 1.0f;

void cR004_Ev05::Event_End()
{
    Scenario->Cancel_TimeEvent(r004::FLAG_DOOR0_DEMO);
    Scenario->Cancel_TimeEvent(r004::FLAG_DOOR_0_MSG);
}

void cR004_Ev13::Event_End()
{
    Scenario->Cancel_TimeEvent(r004::FLAG_DOOR2_DEMO);
    Scenario->Cancel_TimeEvent(r004::FLAG_DOOR_2_MSG);
}

void cR004_DOOR0_DEMO::Event_Init()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cR004_DOOR0_DEMO::Event_End()
{
    Flg_on(Sys.roomFlag, r004::FLAG_DOOR0);
    Flg_on(Sys.roomFlag, r004::FLAG_DOOR_0_OPEN);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void cR004_DOOR0_DEMO::Event_FinalEnd()
{
    Flg_on(Sys.roomFlag, r004::FLAG_DOOR_NAVI);
}

void cR004_DOOR0::Event_End()
{
    pScrSetWork->mdl[r004::MDL_DOOR_0]->Forced_Hide_On();
    pScrSetWork->mdl[r004::MDL_DOOR_0_OPEN]->Forced_Hide_Off();
    pEmGroupInfo->set_Die_Time(UNIT_DOOR_0_FRIEND, DIE_TIME);
    pEmGroupInfo->unitDispSet(UNIT_DOOR_0, 1);
}

void cR004_DOOR1_DEMO::Event_Init()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cR004_DOOR1_DEMO::Event_End()
{
    Flg_on(Sys.roomFlag, r004::FLAG_DOOR1);
    Flg_on(Sys.roomFlag, r004::FLAG_DOOR_1_OPEN);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void cR004_DOOR1_DEMO::Event_FinalEnd()
{
    Flg_on(Sys.roomFlag, r004::FLAG_DOOR_NAVI);
}

void cR004_DOOR1::Event_Init()
{
    if (!Flg_ck(Sys.roomFlag, r004::FLAG_EM_DIE_ENOUGH))
        Scenario->change_StageBGM(37, 60, 40, 1);
}

void cR004_DOOR1::Event_End()
{
    pScrSetWork->mdl[r004::MDL_DOOR_1]->Forced_Hide_On();
    pScrSetWork->mdl[r004::MDL_DOOR_1_OPEN]->Forced_Hide_Off();
    pEmGroupInfo->set_Die_Time(UNIT_DOOR_1_FRIEND, DIE_TIME);
    pEmGroupInfo->unitDispSet(UNIT_DOOR_1, 1);
}

void cR004_DOOR2_DEMO::Event_Init()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cR004_DOOR2_DEMO::Event_End()
{
    Flg_on(Sys.roomFlag, r004::FLAG_DOOR2);
    Flg_on(Sys.roomFlag, r004::FLAG_DOOR_2_OPEN);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void cR004_DOOR2_DEMO::Event_FinalEnd()
{
    Flg_on(Sys.roomFlag, r004::FLAG_DOOR_NAVI);
}

void cR004_DOOR2::Event_End()
{
    pScrSetWork->mdl[r004::MDL_DOOR_2A]->Forced_Hide_On();
    pScrSetWork->mdl[r004::MDL_DOOR_2A_OPEN]->Forced_Hide_Off();
    pScrSetWork->mdl[r004::MDL_DOOR_2B]->Forced_Hide_On();
    pScrSetWork->mdl[r004::MDL_DOOR_2B_OPEN]->Forced_Hide_Off();
    pEmGroupInfo->set_Die_Time(UNIT_DOOR_2A_FRIEND, DIE_TIME);
    pEmGroupInfo->set_Die_Time(UNIT_DOOR_2B_FRIEND, DIE_TIME);
    pEmGroupInfo->unitDispSet(UNIT_DOOR_2B, 1);
    pEmGroupInfo->unitDispSet(UNIT_DOOR_2A, 1);
}

void cR004_DOOR_NAVI::Event_End()
{
    if (!Flg_ck(Sys.roomFlag, r004::FLAG_DOOR_0_NAVI) && Flg_ck(Sys.roomFlag, r004::FLAG_DOOR_0_OPEN)) {
        Flg_on(Sys.roomFlag, r004::FLAG_DOOR_0_NAVI);
        pEmGroupInfo->Set_MaviWall(r004::MDL_DOOR_0, 0, true);
        Flg_on(Sys.roomFlag, r004::FLAG_DOOR_0_UNIT);
        if (!Flg_ck(Sys.roomFlag, r004::FLAG_EM_DIE_ENOUGH)) {
            pEmGroupInfo->setNaviMapEffect(UNIT_DOOR_0, cEmGroupInfo::NAVI_EFFECT_BLINK);
            Scenario->call_Msg(MSG_DOOR_0_UNIT, 0);
            Scenario->call_Msg(MSG_DOOR_0_BROKEN, 0);
        }
    }
    if (!Flg_ck(Sys.roomFlag, r004::FLAG_DOOR_1_NAVI) && Flg_ck(Sys.roomFlag, r004::FLAG_DOOR_1_OPEN)) {
        Flg_on(Sys.roomFlag, r004::FLAG_DOOR_1_NAVI);
        pEmGroupInfo->Set_MaviWall(r004::MDL_DOOR_1, 0, true);
        Flg_on(Sys.roomFlag, r004::FLAG_DOOR_1_UNIT);
        if (!Flg_ck(Sys.roomFlag, r004::FLAG_EM_DIE_ENOUGH)) {
            pEmGroupInfo->setNaviMapEffect(UNIT_DOOR_1, cEmGroupInfo::NAVI_EFFECT_BLINK);
            Scenario->call_Msg(MSG_DOOR_1_UNIT, 0);
            Scenario->call_Msg(MSG_DOOR_1_BROKEN, 0);
            Scenario->call_Msg(MSG_DOOR_1_ATTACK, 0);
        }
    }
    if (!Flg_ck(Sys.roomFlag, r004::FLAG_DOOR_2_NAVI) && Flg_ck(Sys.roomFlag, r004::FLAG_DOOR_2_OPEN)) {
        Flg_on(Sys.roomFlag, r004::FLAG_DOOR_2_NAVI);
        pEmGroupInfo->Set_MaviWall(r004::MDL_DOOR_2A, 0, true);
        pEmGroupInfo->Set_MaviWall(r004::MDL_DOOR_2B, 0, true);
        Flg_on(Sys.roomFlag, r004::FLAG_DOOR_2_UNIT);
        if (!Flg_ck(Sys.roomFlag, r004::FLAG_EM_DIE_ENOUGH)) {
            pEmGroupInfo->setNaviMapEffect(UNIT_DOOR_2B, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->setNaviMapEffect(UNIT_DOOR_2A, cEmGroupInfo::NAVI_EFFECT_BLINK);
            Scenario->call_Msg(MSG_DOOR_2_UNIT, 0);
            Scenario->call_Msg(MSG_DOOR_2_BROKEN, 0);
            Scenario->call_Msg(MSG_DOOR_2_ATTACK, 0);
        }
    }
}

/* Only the first gate that is still closed gets its cutscene, the others open without one. */
void cR004_BOSS_READY::Event_End()
{
    int opened = 0;

    if (!Flg_ck(Sys.roomFlag, r004::FLAG_DOOR_0_OPEN)) {
        Flg_on(Sys.roomFlag, r004::FLAG_DOOR0_DEMO);
        Scenario->Cancel_TimeEvent(r004::FLAG_DOOR0_DEMO);
        Scenario->Cancel_TimeEvent(r004::FLAG_DOOR_0_MSG);
        opened = 1;
    }
    if (!Flg_ck(Sys.roomFlag, r004::FLAG_DOOR_1_OPEN)) {
        if (opened) {
            Flg_on(Sys.roomFlag, r004::FLAG_DOOR_1_OPEN);
            Flg_on(Sys.roomFlag, r004::FLAG_DOOR1);
        } else {
            Flg_on(Sys.roomFlag, r004::FLAG_DOOR1_DEMO);
            opened = 1;
        }
        Scenario->Cancel_TimeEvent(r004::FLAG_DOOR1_DEMO);
        Scenario->Cancel_TimeEvent(r004::FLAG_DOOR_1_MSG);
    }
    if (!Flg_ck(Sys.roomFlag, r004::FLAG_DOOR_2_OPEN)) {
        if (opened) {
            Flg_on(Sys.roomFlag, r004::FLAG_DOOR_2_OPEN);
            Flg_on(Sys.roomFlag, r004::FLAG_DOOR2);
        } else {
            Flg_on(Sys.roomFlag, r004::FLAG_DOOR2_DEMO);
        }
        Scenario->Cancel_TimeEvent(r004::FLAG_DOOR2_DEMO);
        Scenario->Cancel_TimeEvent(r004::FLAG_DOOR_2_MSG);
    }
    for (u8 i = 0; i <= UNIT_MOURI; i++)
        pEmGroupInfo->setNaviMapEffect(i, cEmGroupInfo::NAVI_EFFECT_NONE);
}

void cR004_BOSS_SET::Event_Init()
{
    Scenario->change_StageBGM(48, 90, 180, 1);
}

void cR004_BOSS_SET::Event_End()
{
    VEC bossPos[2] = { { 2200.0f, 0.0f, 1600.0f, 1.0f }, { 1500.0f, 0.0f, 1200.0f, 1.0f } };

    Scenario->call_Msg(MSG_MOURI, 0);
    Scenario->revive_Dead_or_Alive(r004::FLAG_BOSS_DIE, 1);
    pEmGroupInfo->Unit_warp_Unit(UNIT_MOURI, bossPos[GameRnd() & 1]);
    pEmGroupInfo->unitDispSet(UNIT_MOURI, 1);
    for (int i = UNIT_MOURI_GUARD; i < UNIT_MOURI_GUARD_END; i++)
        pEmGroupInfo->unitDispSet(i, 1);
    Flg_on(Sys.roomFlag, r004::FLAG_BOSS_SET);
    Flg_off(Sys.roomFlag, r004::FLAG_GAUGE);
}

void cR004_BOSS_SET::Event_FinalEnd()
{
    Flg_on(Sys.roomFlag, r004::FLAG_BOSS_UNIT);
}

void cR004_EMDIE09::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

r004::r004()
{
}

r004::~r004()
{
}

/* The gates open after one, two and three minutes (Set_TimeEvent, in frames), each half a minute after a warning. Also
   prepares the cogwheels: how they hit a character, their speed, and their positions at angle 0. */
void r004::r_Initialize()
{
    effect_sys.par_set(127, 0, 0);
    stageSeTimer = 0;
    bigGearAtk.range = 25.0f;
    bigGearAtk.power = 0.0f;
    bigGearAtk.basaraUpTime = 0;
    bigGearAtk.flag = 0;
    bigGearAtk.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    bigGearAtk.type = ATK_CK_WORK::ATK_TYPE_EM_B;
    bigGearAtk.no = 0;
    bigGearAtk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    bigGearAtk.se = ATK_CK_WORK::ATK_SE_GEAR;
    smallGearAtk.range = 20.0f;
    smallGearAtk.power = 0.0f;
    smallGearAtk.basaraUpTime = 0;
    smallGearAtk.flag = 0;
    smallGearAtk.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    smallGearAtk.type = ATK_CK_WORK::ATK_TYPE_EM_B;
    smallGearAtk.no = 0;
    smallGearAtk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    smallGearAtk.se = ATK_CK_WORK::ATK_SE_SMALL_GEAR;
    bigGearSpeedMax = 0.5f;
    bigGearSpeedMin = -0.5f;
    bigGearAccel = 0.03f;
    smallGearSpeedMax = 0.22f;
    smallGearSpeedMin = 0.01f;
    smallGearAccel = 0.0f;
    bigGearSpeed = 0.5f;
    smallGearSpeed = 0.22f;
    smallGearSeTimer = 0;
    set_All_Event_Num(16);
    set_Event(FLAG_DIE0, &evDie0, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DIE1, &evDie1, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DOOR0_DEMO, &evDoor0Demo, 2198, 2299, NULL);
    set_Event(FLAG_DOOR0, &evDoor0, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DOOR1_DEMO, &evDoor1Demo, 2200, 2300, NULL);
    set_Event(FLAG_DOOR1, &evDoor1, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DOOR2_DEMO, &evDoor2Demo, 2202, 2301, NULL);
    set_Event(FLAG_DOOR2, &evDoor2, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BOSS_DIE, &evBossDie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_BOSS_READY, &evBossReady, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_BOSS_SET, &evBossSet, 2092, 2353, NULL);
    set_Event(FLAG_DOOR_NAVI, &evDoorNavi, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_BOSS_DIE, cREvt::SPFLAG_LAST_EVENT, 1);
    for (int i = UNIT_DOOR_1; i <= UNIT_MOURI; i++) {
        pEmGroupInfo->unitDispSet(i, 0);
        pEmGroupInfo->unitNaviMapDispSet(i, 0, 1);
    }
    for (int i = UNIT_MOURI_GUARD; i < UNIT_MOURI_GUARD_END; i++) {
        pEmGroupInfo->unitDispSet(i, 0);
        pEmGroupInfo->unitNaviMapDispSet(i, 0, 1);
    }

    CHRCHCKSETONLY deadOrAlive[3] = {
        { EM_DOOR_0, FLAG_DIE0, CHR_CHECK_ON },
        { EM_DOOR_2, FLAG_DIE1, CHR_CHECK_ON },
        { EM_MOURI, FLAG_BOSS_DIE, 0 }
    };
    set_Dead_or_Alive(3, deadOrAlive);

    GENESETONLY gene[8] = { { 693, 1 }, { 702, 2 }, { 718, 3 }, { 732, 4 }, { 748, 5 }, { 757, 6 }, { 768, 7 }, { 784, 8 } };
    set_Generater(8, gene);

    Set_TimeEvent(FLAG_DOOR_0_MSG, 1800);
    Set_TimeEvent(FLAG_DOOR_1_MSG, 5400);
    Set_TimeEvent(FLAG_DOOR_2_MSG, 9000);
    Set_TimeEvent(FLAG_DOOR0_DEMO, 3600);
    Set_TimeEvent(FLAG_DOOR1_DEMO, 7200);
    Set_TimeEvent(FLAG_DOOR2_DEMO, 10800);

    pScrSetWork->mdl[MDL_DOOR_0_OPEN]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_DOOR_1_OPEN]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_DOOR_2A_OPEN]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_DOOR_2B_OPEN]->Forced_Hide_On();
    if (pScrSetWork->mdl[MDL_GEAR_NONE])
        pScrSetWork->mdl[MDL_GEAR_NONE]->Forced_Hide_On();

    pEmGroupInfo->Set_MaviWall_Pos(MDL_DOOR_0, 1, m_gateIconPosTbl[0], m_gateIconAngleTbl[0], false);
    pEmGroupInfo->Set_MaviWall_Pos(MDL_DOOR_1, 1, m_gateIconPosTbl[1], m_gateIconAngleTbl[1], false);
    pEmGroupInfo->Set_MaviWall_Pos(MDL_DOOR_2A, 1, m_gateIconPosTbl[2], m_gateIconAngleTbl[2], false);
    pEmGroupInfo->Set_MaviWall_Pos(MDL_DOOR_2B, 1, m_gateIconPosTbl[3], m_gateIconAngleTbl[3], false);

    for (int i = 0; i < EM_NUM; i++)
        emInfo[i] = pEmGroupInfo->getEmGroup_Unique_em_id(emuid_tbl[i]);

    int i;
    int j;
    int no;
    cScrSetMdl *mdl;
    cParts *parts;
    for (i = 0; i < BIG_GEAR_NUM; i++) {
        no = m_bigGearEvtNoTbl[i];
        mdl = pScrSetWork->mdl[no];
        if (mdl) {
            for (j = 0; j < BIG_GEAR_PARTS_NUM; j++) {
                parts = mdl->getPartsPtr(j + 1);
                copyMtx(bigGear[i][j].mat, parts->getLMat2());
                bigGear[i][j].angle = 0.0f;
            }
        }
    }
    for (i = 0; i < SMALL_GEAR_NUM; i++) {
        no = m_smallGearEvtNoTbl[i];
        mdl = pScrSetWork->mdl[no];
        if (mdl) {
            parts = mdl->getPartsPtr(0);
            copyMtx(smallGear[i].mat, parts->getLMat2());
            smallGear[i].angle = 0.0f;
        }
    }
}

void r004::r_Release()
{
}

void r004::StartEvt_Init()
{
}

void r004::StartEvt_End()
{
    Scenario->call_Msg(MSG_START, 0);
    Flg_on(Sys.roomFlag, FLAG_START_MSG);
}

/* The mission panel and the gauge at the start; the messages of the three doors and the units behind them; the landing of Mouri. */
void r004::r_Move()
{
    if (Flg_ck(Sys.roomFlag, FLAG_START_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_START) != 1) {
        Scenario->setMissionPanel(2, 0);
        Flg_on(Sys.roomFlag, FLAG_PANEL);
        Flg_off(Sys.roomFlag, FLAG_START_MSG);
        Flg_on(Sys.roomFlag, FLAG_NAVI_UNIT_0);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_PANEL) && !isMissionPanelMode()) {
        Flg_on(Sys.roomFlag, FLAG_GAUGE);
        Game.get_pRoom()->get_pCockpit()->setMultiGaugeMax(EM_DIE_MAX);
        Flg_off(Sys.roomFlag, FLAG_PANEL);
        Scenario->call_Msg(MSG_START_1, 0);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_NAVI_UNIT_0)) {
        pEmGroupInfo->setNaviMapEffect(0, cEmGroupInfo::NAVI_EFFECT_BLINK);
        Flg_off(Sys.roomFlag, FLAG_NAVI_UNIT_0);
        Set_TimeEvent(FLAG_NAVI_UNIT_1, 10);
    } else if (Flg_ck(Sys.roomFlag, FLAG_NAVI_UNIT_1)) {
        pEmGroupInfo->setNaviMapEffect(1, cEmGroupInfo::NAVI_EFFECT_BLINK);
        Flg_off(Sys.roomFlag, FLAG_NAVI_UNIT_1);
        Set_TimeEvent(FLAG_NAVI_UNIT_2, 10);
    } else if (Flg_ck(Sys.roomFlag, FLAG_NAVI_UNIT_2)) {
        pEmGroupInfo->setNaviMapEffect(2, cEmGroupInfo::NAVI_EFFECT_BLINK);
        Flg_off(Sys.roomFlag, FLAG_NAVI_UNIT_2);
        Set_TimeEvent(FLAG_NAVI_UNIT_3, 10);
    } else if (Flg_ck(Sys.roomFlag, FLAG_NAVI_UNIT_3)) {
        pEmGroupInfo->setNaviMapEffect(3, cEmGroupInfo::NAVI_EFFECT_BLINK);
        Flg_off(Sys.roomFlag, FLAG_NAVI_UNIT_3);
        Set_TimeEvent(FLAG_NAVI_UNIT_4, 10);
    } else if (Flg_ck(Sys.roomFlag, FLAG_NAVI_UNIT_4)) {
        pEmGroupInfo->setNaviMapEffect(4, cEmGroupInfo::NAVI_EFFECT_BLINK);
        Flg_off(Sys.roomFlag, FLAG_NAVI_UNIT_4);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_DOOR_0_MSG)) {
        call_Msg(MSG_DOOR_0_WARN, 0);
        Flg_off(Sys.roomFlag, FLAG_DOOR_0_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_DOOR_1_MSG)) {
        call_Msg(MSG_DOOR_1_WARN, 0);
        Flg_off(Sys.roomFlag, FLAG_DOOR_1_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_DOOR_2_MSG)) {
        call_Msg(MSG_DOOR_2_WARN, 0);
        Flg_off(Sys.roomFlag, FLAG_DOOR_2_MSG);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_BOSS_SET) && Flg_ck(Sys.roomFlag, FLAG_EM_DIE_ENOUGH) && Flg_ck(Sys.roomFlag, FLAG_DOOR_0_OPEN)
        && Flg_ck(Sys.roomFlag, FLAG_DOOR_1_OPEN) && Flg_ck(Sys.roomFlag, FLAG_DOOR_2_OPEN)
        && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_EM_DIE_ENOUGH))
        Flg_on(Sys.roomFlag, FLAG_EVT_BOSS_SET);
    if (Flg_ck(Sys.roomFlag, FLAG_DOOR_0_UNIT) && MSG_BEGUN(MSG_DOOR_0_UNIT)) {
        pEmGroupInfo->unitNaviMapDispSet(UNIT_DOOR_0, 1, 1);
        Flg_off(Sys.roomFlag, FLAG_DOOR_0_UNIT);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_DOOR_1_UNIT) && MSG_BEGUN(MSG_DOOR_1_UNIT)) {
        pEmGroupInfo->unitNaviMapDispSet(UNIT_DOOR_1, 1, 1);
        Flg_off(Sys.roomFlag, FLAG_DOOR_1_UNIT);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_DOOR_2_UNIT) && MSG_BEGUN(MSG_DOOR_2_UNIT)) {
        pEmGroupInfo->unitNaviMapDispSet(UNIT_DOOR_2B, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_DOOR_2A, 1, 1);
        Flg_off(Sys.roomFlag, FLAG_DOOR_2_UNIT);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_BOSS_UNIT) && MSG_BEGUN(MSG_MOURI)) {
        pEmGroupInfo->unitNaviMapDispSet(UNIT_MOURI, 1, 1);
        pEmGroupInfo->setNaviMapEffect(UNIT_MOURI, cEmGroupInfo::NAVI_EFFECT_SHORT);
        for (int i = UNIT_MOURI_GUARD; i < UNIT_MOURI_GUARD_END; i++)
            pEmGroupInfo->unitNaviMapDispSet(i, 1, 1);
        Flg_off(Sys.roomFlag, FLAG_BOSS_UNIT);
    }
}

void r004::r_NotStopEvent_Move()
{
    HagurumaMove();
    r004_emdie_ck();
}

void r004::r_NotStopPause_Move()
{
    HagurumaSEMove();

    u32 count = Sys.vsyncCount % 72;
    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_END)) {
        stageSeTimer = count;
        return;
    }
    if (stageSeTimer >= count) {
        SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_STAGE_0, 0);
        SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_STAGE_1, 0);
    }
    stageSeTimer = count;
}

/* Turns the cogwheels. The speed of the large ones goes up and down between -0.5 and 0.5, so they turn one way, then
   the other; the small ones keep their speed. Each frame one large and one small one can hit, in turn. The sound starts
   when the large ones speed up. */
void r004::HagurumaMove()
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

    for (u32 i = 0; i < BIG_GEAR_NUM; i++) {
        cScrSetMdl *mdl = pScrSetWork->mdl[m_bigGearEvtNoTbl[i]];
        if (mdl) {
            for (int j = 0; j < BIG_GEAR_PARTS_NUM; j++) {
                MTX mat;
                f32 dir = j == 0 ? 1.0f : -1.0f;
                cParts *parts = mdl->getPartsPtr(j + 1);
                bigGear[i][j].angle = Adjust_theta(bigGear[i][j].angle + bigGearSpeed * dir);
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
        cScrSetMdl *mdl = pScrSetWork->mdl[m_smallGearEvtNoTbl[i]];
        if (mdl) {
            MTX mat;
            f32 dir = i < 6 ? 1.0f : -1.0f;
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

    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_END))
        return;
    if (!Flg_ck(Sys.roomFlag, FLAG_BIG_GEAR_SE)) {
        if (bigGearSpeed * bigGearDir > 0.0f && (bigGearSpeed < 0.0f ? -bigGearSpeed : bigGearSpeed) > 0.2f) {
            for (u8 i = 0; m_bigGearPosTbl[i][0] != POS_END; i++) {
                VEC pos;
                copyVec(pos, m_bigGearPosTbl[i]);
                if (isInternalCameraSquare(pos))
                    SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_BIG_GEAR, pos, 0, 0, 0, 0);
            }
            Flg_on(Sys.roomFlag, FLAG_BIG_GEAR_SE);
        }
    } else if (bigGearSpeed * bigGearDir <= 0.0f) {
        Flg_off(Sys.roomFlag, FLAG_BIG_GEAR_SE);
    }
}

void r004::HagurumaSEMove()
{
    u32 count = Sys.vsyncCount % 26;

    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_END)) {
        smallGearSeTimer = count;
        return;
    }
    if (smallGearSeTimer >= count) {
        for (u8 i = 0; m_smallGearPosTbl[i][0] != POS_END; i++) {
            VEC pos;
            copyVec(pos, m_smallGearPosTbl[i]);
            if (isInternalCameraSquare(pos))
                SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_SMALL_GEAR, pos, 0, 0, 0, 0);
        }
    }
    smallGearSeTimer = count;
}

void r004::Haguruma_atk_set(f32 *pos, ATK_CK_WORK *work, f32 power)
{
    work->power = power;
    work->flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08;
    work->basaraUpTime = 0;
    Attack_ck_no_enemy(pos, *work);
}

void r004::r004_emdie_ck()
{
    u8 dieNum = 0;

    for (int i = 0; i < EM_NUM; i++) {
        if (Flg_ck(Sys.roomFlag, evflag_tbl[i]))
            dieNum++;
        else if (die_check(i))
            Flg_on(Sys.roomFlag, evflag_tbl[i]);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_EM_DIE_ENOUGH) && dieNum >= EM_DIE_MAX) {
        call_Msg(MSG_EM_DIE_ENOUGH, 0);
        Flg_on(Sys.roomFlag, FLAG_BOSS_READY);
        Flg_on(Sys.roomFlag, FLAG_EM_DIE_ENOUGH);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_GAUGE)) {
        f32 remain = (f32)EM_DIE_MAX - dieNum;
        f32 gauge = remain > 0.0f ? remain : 0.0f;
        Game.get_pRoom()->get_pCockpit()->setMultiGauge(gauge);
    }
}
