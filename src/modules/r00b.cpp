/* The defence of the player's keep against Shingen's cavalry. Yukimura, Sasuke and Shingen are on the field; the
   battle is lost when the keep falls. */
#include "r00b.h"
#include "cEffSys.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cScrSet.h"
#include "cSndSE.h"
#include "global.h"

/* The units and enemies that the events move. */
enum
{
    EM_GATE_0 = 82,
    EM_GATE_1 = 108,
    EM_GATE_2 = 134,
    EM_YUKIMURA = 191,
    EM_SASUKE = 202,
    EM_SHINGEN = 209,
    UNIT_KIBA_A = 27, /* 27 to 31 and 32 to 36: the two halves of the cavalry */
    UNIT_KIBA_B = 32,
    UNIT_ENGUN = 12,  /* 12 to 19: allies, they come when the attack of the cavalry is over */
    UNIT_ENGUN_NUM = 8,
    UNIT_MARCH_A = 39, /* they come with UNIT_ENGUN; these three march, each on its own route */
    UNIT_MARCH_B = 40,
    UNIT_MARCH_C = 41
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_START_LAST = 201,
    MSG_KIBA_START_1 = 203, /* Shingen is impatient, then he comes himself */
    MSG_KIBA_START_2 = 204,
    MSG_KIBA_START_0 = 205, /* no English text */
    MSG_KIBA_START_3 = 206, /* no text */
    MSG_KIBA_START_4 = 207,
    MSG_KIBA = 210,         /* 210 to 214: Shingen, with every second unit of the cavalry */
    MSG_YUKIMURA_ESCAPE = 216,
    MSG_YUKIMURA_OUT = 217, /* no text */
    MSG_GAUGE_75 = 218,     /* the keep is under attack; the next ones warn of growing danger */
    MSG_GAUGE_50_0 = 219,
    MSG_GAUGE_50_1 = 220,   /* no English text */
    MSG_GAUGE_25 = 221,
    MSG_GAUGE_10 = 222,
    MSG_KIBA_READY = 223,   /* the allies arm themselves */
    MSG_KIBA_END_0 = 224,   /* and are ready */
    MSG_KIBA_END_UNIT = 225, /* the allies are to defeat Shingen */
    MSG_KIBA_END_2 = 226,
    MSG_KIBA_END_3 = 227,
    MSG_KIBA_END_4 = 228,
    MSG_SASUKE_ESCAPE = 231,
    MSG_SHINGEN_ESCAPE = 234,
    MSG_SASUKE_DIE_0 = 235,
    MSG_SASUKE_DIE_1 = 236,
    MSG_NONE = 0xfff
};

/* The sounds of the stage, see set_StageSE() */
enum
{
    SE_FAR = 32,
    SE_NEAR = 33
};

enum
{
    BEACON_EFF_NUM = 11,
    BEACON_EFF_KIND = 200
};

/* The fires of the beacons. The first hit object (FLAG_BEACON_HIT + 0) has none. */
struct BEACON
{
    u32 eventNo; /* 0x00: FLAG_BEACON_HIT of its area */
    u32 effNo;   /* 0x04 */
    VEC pos;     /* 0x10 */
};

BEACON beacon[BEACON_EFF_NUM] = {
    { r00b::FLAG_BEACON_HIT + 1, 448, { 4991.0f, 225.8f, 713.3f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 1, 449, { 5069.0f, 227.7f, 1338.4f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 2, 448, { 3916.5f, 210.4f, 1534.2f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 2, 450, { 4595.1f, 217.4f, 1314.3f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 2, 448, { 4623.1f, 223.4f, 1287.3f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 2, 449, { 3996.2f, 222.6f, 1548.3f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 3, 449, { 5260.2f, 267.9f, 1089.4f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 4, 449, { 4084.8f, 209.6f, 1531.8f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 5, 450, { 4255.8f, 211.2f, 1377.1f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 5, 448, { 4869.2f, 248.5f, 1185.9f, 1.0f } },
    { r00b::FLAG_BEACON_HIT + 5, 448, { 4423.0f, 227.7f, 1338.4f, 1.0f } }
};

/* 1: the enemy generals of this battle flee when they are defeated, 0: they do not. */
u8 Gr0b_Dead_or_Escape;
/* r00b::GLOBAL_FLAG */
u8 Global_r00b_flag;
/* The last message after Sasuke's defeat; gate 3 opens when it is over. */
u16 gl_ck_msg;
/* 1: riders that arrive still weaken the keep, 0: no more come, or Yukimura is defeated. */
s8 gl_GaugeCk;

#define sendMessage(no) Game.get_pRoom()->get_pCockpit()->sendMsg(no, cCockpit::MSG_NONE, cCockpit::MSG_NONE)

void cEv00b_Kiba_appear::Event_Init()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cEv00b_Kiba_appear::Event_End()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void cEv00b_Kiba_appear::Event_FinalEnd()
{
    Flg_on(Sys.roomFlag, r00b::FLAG_KIBA_PANEL);
}

void cEv00b_GT_OP_00::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00b::MDL_GATE_WALL];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00b::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
}

void cEv00b_GT_OP_00::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00b::MDL_GATE_WALL, 0, true);
}

void cEv00b_GT_OP_01::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00b::MDL_GATE_WALL + 1];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00b::MDL_GATE_OPEN + 2];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(1);
}

void cEv00b_GT_OP_01::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00b::MDL_GATE_WALL + 1, 0, true);
}

void cEv00b_GT_OP_02::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00b::MDL_GATE_WALL + 2];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00b::MDL_GATE_OPEN + 4];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(2);
}

void cEv00b_GT_OP_02::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00b::MDL_GATE_WALL + 2, 0, true);
}

void cEv00b_GT_OP_03::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00b::MDL_GATE_WALL + 3];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r00b::MDL_GATE_OPEN + 6];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(3);
}

void cEv00b_GT_OP_03::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00b::MDL_GATE_WALL + 3, 0, true);
}

void cEv00b_ApprYukimura::Event_End()
{
    if (Gr0b_Dead_or_Escape == 1)
        pEmGroupInfo->set_NotCallMsg(EM_YUKIMURA, 1);
}

void cEv00b_ApprSasuke::Event_End()
{
    if (Gr0b_Dead_or_Escape == 1)
        pEmGroupInfo->set_NotCallMsg(EM_SASUKE, 1);
}

void cEv00b_ApprShingen::Event_Init()
{
    Scenario->change_StageBGM(40, 100, 270, 1);
}

void cEv00b_ApprShingen::Event_End()
{
    if (Gr0b_Dead_or_Escape == 1)
        pEmGroupInfo->set_NotCallMsg(EM_SHINGEN, 1);
    Global_r00b_flag |= r00b::GLOBAL_SHINGEN;
}

void cEv00b_DisaYukimura::Event_End()
{
    if (Gr0b_Dead_or_Escape == 1)
        sendMessage(MSG_YUKIMURA_ESCAPE);
    sendMessage(MSG_YUKIMURA_OUT);
    Global_r00b_flag |= r00b::GLOBAL_YUKIMURA_OUT;
    Flg_on(Sys.roomFlag, r00b::FLAG_KIBA_END_MSG);
}

void cEv00b_DisaSasuke::Event_End()
{
    if (Gr0b_Dead_or_Escape == 1) {
        sendMessage(MSG_SASUKE_ESCAPE);
        gl_ck_msg = MSG_SASUKE_ESCAPE;
    } else {
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_SASUKE_DIE_0, MSG_SASUKE_DIE_1, cCockpit::MSG_NONE);
        gl_ck_msg = MSG_SASUKE_DIE_1;
    }
    Global_r00b_flag |= r00b::GLOBAL_SASUKE_OUT;
    Flg_on(Sys.roomFlag, r00b::FLAG_SASUKE_MSG);
}

void cEv00b_DisaShingen::Event_End()
{
    if (Gr0b_Dead_or_Escape == 1) {
        sendMessage(MSG_SHINGEN_ESCAPE);
        Scenario->set_WinCkMsg(MSG_SHINGEN_ESCAPE);
    }
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

void cEv00b_Honjin::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_LOSE);
}

r00b::r00b()
{
}

r00b::~r00b()
{
}

/* The ten units of the cavalry ride on two routes towards the keep, which has a gauge of its own. The events in which
   Yukimura, Sasuke and Shingen are defeated have a cutscene only if the enemy lord escapes (Game.lordEscapes). */
void r00b::r_Initialize()
{
    u32 disaYukimura;
    u32 disaSasuke;
    u32 disaShingen;
    u32 disaYukimuraCam;
    u32 disaSasukeCam;
    u32 disaShingenCam;

    if (Game.lordEscapes)
        Gr0b_Dead_or_Escape = 1;
    else
        Gr0b_Dead_or_Escape = 0;
    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_LAST, -1);
    if (Gr0b_Dead_or_Escape == 1) {
        disaYukimura = 2128;
        disaSasuke = 2132;
        disaShingen = 2136;
        disaYukimuraCam = 2369;
        disaSasukeCam = 2371;
        disaShingenCam = 2373;
    } else {
        disaYukimura = cREvt::EVT_NONE;
        disaSasuke = cREvt::EVT_NONE;
        disaShingen = cREvt::EVT_NONE;
        disaYukimuraCam = cREvt::EVT_NONE;
        disaSasukeCam = cREvt::EVT_NONE;
        disaShingenCam = cREvt::EVT_NONE;
    }
    set_All_Event_Num(12);
    set_Event(FLAG_KIBA_APPEAR, &evKibaAppear, 2138, 2374, NULL);
    set_Event(FLAG_APPR_YUKIMURA, &evApprYukimura, 2126, 2368, NULL);
    set_Event(FLAG_APPR_SASUKE, &evApprSasuke, 2130, 2370, NULL);
    set_Event(FLAG_APPR_SHINGEN, &evApprShingen, 2134, 2372, NULL);
    set_Event(FLAG_DISA_YUKIMURA, &evDisaYukimura, disaYukimura, disaYukimuraCam, NULL);
    set_Event(FLAG_DISA_SASUKE, &evDisaSasuke, disaSasuke, disaSasukeCam, NULL);
    set_Event(FLAG_DISA_SHINGEN, &evDisaShingen, disaShingen, disaShingenCam, NULL);
    set_Event(FLAG_GATE_OPEN0, &evGateOpen0, 2224, 2314, NULL);
    set_Event(FLAG_GATE_OPEN1, &evGateOpen1, 2226, 2315, NULL);
    set_Event(FLAG_GATE_OPEN2, &evGateOpen2, 2228, 2316, NULL);
    set_Event(FLAG_GATE_OPEN3, &evGateOpen3, 2230, 2317, NULL);
    set_Event(FLAG_HONJIN, &evHonjin, 2140, 2375, NULL);
    set_Evt_Spflag(FLAG_DISA_SHINGEN, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY deadOrAlive[6] = {
        { EM_GATE_0, FLAG_GATE_OPEN0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE_1, FLAG_GATE_OPEN1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE_2, FLAG_GATE_OPEN2, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_YUKIMURA, FLAG_DISA_YUKIMURA, CHR_CHECK_ON },
        { EM_SASUKE, FLAG_DISA_SASUKE, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_SHINGEN, FLAG_DISA_SHINGEN, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(6, deadOrAlive);

    CHRCHCKSETONLY charaRange[3] = {
        { EM_YUKIMURA, FLAG_APPR_YUKIMURA, CHR_CHECK_ON },
        { EM_SASUKE, FLAG_APPR_SASUKE, CHR_CHECK_ON },
        { EM_SHINGEN, FLAG_APPR_SHINGEN, CHR_CHECK_ON }
    };
    set_Chara_range(3, charaRange);

    HOESETONLY hitObj[16] = {
        { FLAG_BEACON_HIT + 0, MDL_HIT + 0, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 1, MDL_HIT + 1, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 1, MDL_HIT + 2, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 0, MDL_HIT + 3, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 0, MDL_HIT + 4, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 2, MDL_HIT + 5, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 2, MDL_HIT + 6, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 3, MDL_HIT + 7, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 3, MDL_HIT + 8, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 0, MDL_HIT + 9, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 0, MDL_HIT + 10, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 4, MDL_HIT + 11, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 4, MDL_HIT + 12, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 5, MDL_HIT + 13, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 5, MDL_HIT + 14, HIT_OBJ_NORMAL },
        { FLAG_BEACON_HIT + 0, MDL_HIT + 15, HIT_OBJ_NORMAL }
    };
    set_Hit_Obj_Event(16, hitObj);

    GENESETONLY gene[3] = { { 340, 1 }, { 355, 2 }, { 370, 3 } };
    set_Generater(3, gene);

    ROOTMOVEONLY rootMoveSet[KIBA_NUM] = {
        { UNIT_KIBA_A, 1, 0 },     { UNIT_KIBA_A + 1, 1, 0 }, { UNIT_KIBA_A + 2, 1, 0 }, { UNIT_KIBA_A + 3, 1, 0 },
        { UNIT_KIBA_A + 4, 1, 0 }, { UNIT_KIBA_B, 2, 0 },     { UNIT_KIBA_B + 1, 2, 0 }, { UNIT_KIBA_B + 2, 2, 0 },
        { UNIT_KIBA_B + 3, 2, 0 }, { UNIT_KIBA_B + 4, 2, 0 }
    };
    set_Root_Move(KIBA_NUM, rootMoveSet);

    for (int i = 0; i < GATE_NUM; i++) {
        cScrSetMdl *mdl;

        mdl = pScrSetWork->mdl[MDL_GATE_OPEN + i * 2];
        mdl->Forced_Hide_On();
        mdl = pScrSetWork->mdl[MDL_GATE_WALL + i];
        mdl->Forced_Hide_On();
        pEmGroupInfo->Set_MaviWall(MDL_GATE_WALL + i, 1, false);
    }
    gauge = GAUGE_MAX;
    oldGauge = GAUGE_MAX;
    kibaStart = 0;
    gl_GaugeCk = 1;
    for (int i = 0; i < KIBA_NUM; i++)
        kibaArrived[i] = 0;
    Global_r00b_flag = 0;
    /* Two horsemen of each unit of the cavalry are marked on the map. */
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(489, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(490, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(497, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(498, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(503, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(504, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(509, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(510, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(515, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(516, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(521, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(522, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(526, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(527, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(531, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(532, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(536, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(537, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(541, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(542, cEmGroupInfo::KEY_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_A, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_A + 1, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_A + 2, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_A + 3, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_A + 4, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_B, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_B + 1, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_B + 2, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_B + 3, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    pEmGroupInfo->set_NaviDraw_Unit(UNIT_KIBA_B + 4, cEmGroupInfo::NAVI_DRAW_KIBA, 1);
    stageSeFrame = Sys.vsyncCount;
    kibaOn = 1;
    gl_ck_msg = MSG_NONE;
    yukimura = pEmGroupInfo->getEmGroup_Unique_em_id(EM_YUKIMURA);
}

void r00b::r_Release()
{
}

/* The course of the battle: the panel about the cavalry and five messages, then its ten attacks on the gauge of the keep
   (kibaStart), and when none of its units is left or Yukimura is defeated, again a panel and messages, with
   which the allies come (FLAG_KIBA_END_UNIT). Each flag waits for the messages or the panel before it and then sets
   the next one. */
void r00b::r_Move()
{
    if (startWait == 1 && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_START_LAST)) {
        Flg_on(Sys.roomFlag, FLAG_KIBA_APPEAR);
        startWait = 0;
    }
    if (kibaOn)
        down_ArmyGauge();
    if (kibaStart) {
        if (gl_GaugeCk)
            check_YukiDie();
        move_KibaTai();
        if (gl_GaugeCk)
            check_ArmyGauge();
    }
    if (Flg_ck(Sys.roomFlag, FLAG_SASUKE_MSG) && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(gl_ck_msg)) {
        Flg_on(Sys.roomFlag, FLAG_GATE_OPEN3);
        Flg_off(Sys.roomFlag, FLAG_SASUKE_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA_PANEL)) {
        setMissionPanel(6, 0);
        Flg_on(Sys.roomFlag, FLAG_KIBA_PANEL_WAIT);
        Flg_off(Sys.roomFlag, FLAG_KIBA_PANEL);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA_PANEL_WAIT) && !isMissionPanelMode()) {
        sendMessage(MSG_KIBA_START_0);
        sendMessage(MSG_KIBA_START_1);
        sendMessage(MSG_KIBA_START_2);
        sendMessage(MSG_KIBA_START_3);
        sendMessage(MSG_KIBA_START_4);
        Scenario->Set_TimeEvent(FLAG_KIBA, 720);
        kibaStart = 1;
        Flg_off(Sys.roomFlag, FLAG_KIBA_PANEL_WAIT);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA_END)) {
        sendMessage(MSG_KIBA_END_0);
        sendMessage(MSG_KIBA_END_UNIT);
        sendMessage(MSG_KIBA_END_2);
        sendMessage(MSG_KIBA_END_3);
        sendMessage(MSG_KIBA_END_4);
        Flg_on(Sys.roomFlag, FLAG_KIBA_END_UNIT);
        if (!(Global_r00b_flag & GLOBAL_SHINGEN))
            Scenario->change_StageBGM(30, 90, 140, 1);
        Flg_off(Sys.roomFlag, FLAG_KIBA_END);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA_END_MSG)) {
        if (!Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_YUKIMURA_OUT) &&
            !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_GAUGE_75) &&
            !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_GAUGE_50_0) &&
            !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_GAUGE_50_1) &&
            !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_GAUGE_25) &&
            !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_GAUGE_10)) {
            Flg_on(Sys.roomFlag, FLAG_KIBA_END_PANEL);
            Flg_off(Sys.roomFlag, FLAG_KIBA_END_MSG);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA_END_PANEL)) {
        if (!(Global_r00b_flag & GLOBAL_END_PANEL)) {
            setMissionPanel(7, 0);
            Global_r00b_flag |= GLOBAL_END_PANEL;
            Flg_on(Sys.roomFlag, FLAG_KIBA_END_PANEL_WAIT);
        }
        Flg_off(Sys.roomFlag, FLAG_KIBA_END_PANEL);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA_END_PANEL_WAIT) && !isMissionPanelMode()) {
        kibaStart = 0;
        Flg_on(Sys.roomFlag, FLAG_KIBA_END);
        Flg_off(Sys.roomFlag, FLAG_KIBA_END_PANEL_WAIT);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA_END_UNIT) && MSG_BEGUN(MSG_KIBA_END_UNIT)) {
        for (u32 i = 0; i < UNIT_ENGUN_NUM; i++) {
            pEmGroupInfo->unitDispSet(UNIT_ENGUN + i, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + i, 1, 1);
        }
        pEmGroupInfo->unitDispSet(UNIT_MARCH_A, 1);
        pEmGroupInfo->unitDispSet(UNIT_MARCH_B, 1);
        pEmGroupInfo->unitDispSet(UNIT_MARCH_C, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_MARCH_A, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_MARCH_B, 1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_MARCH_C, 1, 1);
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MARCH_A, 3, 0, ROOT_SPEED_DEFAULT);
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MARCH_B, 4, 0, ROOT_SPEED_DEFAULT);
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MARCH_C, 5, 0, ROOT_SPEED_DEFAULT);
        Flg_off(Sys.roomFlag, FLAG_KIBA_END_UNIT);
    }
    beacon_eff_set_move();
}

void r00b::r_NotStopPause_Move()
{
    if (kibaStart)
        Game.get_pRoom()->get_pCockpit()->setMultiGauge(gauge);
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY) && !Flg_ck(Sys.roomFlag, ROOM_FLAG_END))
        set_StageSE();
}

void r00b::set_StageSE()
{
    u32 frame = Sys.vsyncCount;

    if (frame >= stageSeFrame + 57) {
        /* min x, max x, min z, max z */
        VEC farSquare[2] = { { 2550.0f, 2620.0f, 400.0f, 1700.0f }, { 2850.0f, 3000.0f, 400.0f, 1700.0f } };
        VEC nearSquare = { 2620.0f, 2850.0f, 400.0f, 1700.0f };

        if (isInternalSquare(nearSquare)) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_NEAR, 0);
            stageSeFrame = frame;
        } else if (isInternalSquare(farSquare[0]) || isInternalSquare(farSquare[1])) {
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_FAR, 0);
            stageSeFrame = frame;
        }
    }
}

/* A unit of the cavalry sets out. */
void r00b::start_Kiba(u32 unitNo, u32 rootNo)
{
    pEmGroupInfo->unitDispSet(unitNo, 1);
    pEmGroupInfo->unitNaviMapDispSet(unitNo, 1, 1);
    pEmGroupInfo->Event_RootStart_Unit(unitNo, rootNo, 0, 1.0f);
    pEmGroupInfo->setOkRange(unitNo, 40.0f);
    pEmGroupInfo->setNaviMapEffect(unitNo, cEmGroupInfo::NAVI_EFFECT_BLINK);
}

/* The ten attacks of the cavalry, one every 20 to 30 seconds, by the next unit of UNIT_KIBA_A and of UNIT_KIBA_B in turn. */
void r00b::move_KibaTai()
{
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA)) {
        sendMessage(MSG_KIBA);
        start_Kiba(UNIT_KIBA_A, 1);
        Set_TimeEvent(FLAG_KIBA + 1, 1200);
        Flg_off(Sys.roomFlag, FLAG_KIBA);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA + 1)) {
        start_Kiba(UNIT_KIBA_B, 2);
        Set_TimeEvent(FLAG_KIBA + 2, 1200);
        Flg_off(Sys.roomFlag, FLAG_KIBA + 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA + 2)) {
        sendMessage(MSG_KIBA + 1);
        start_Kiba(UNIT_KIBA_A + 1, 1);
        Set_TimeEvent(FLAG_KIBA + 3, 1200);
        Flg_off(Sys.roomFlag, FLAG_KIBA + 2);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA + 3)) {
        start_Kiba(UNIT_KIBA_B + 1, 2);
        Set_TimeEvent(FLAG_KIBA + 4, 1800);
        Flg_off(Sys.roomFlag, FLAG_KIBA + 3);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA + 4)) {
        sendMessage(MSG_KIBA + 2);
        start_Kiba(UNIT_KIBA_A + 2, 1);
        Set_TimeEvent(FLAG_KIBA + 5, 1800);
        Flg_off(Sys.roomFlag, FLAG_KIBA + 4);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA + 5)) {
        start_Kiba(UNIT_KIBA_B + 2, 2);
        Set_TimeEvent(FLAG_KIBA + 6, 1800);
        Flg_off(Sys.roomFlag, FLAG_KIBA + 5);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA + 6)) {
        sendMessage(MSG_KIBA + 3);
        sendMessage(MSG_KIBA_READY);
        start_Kiba(UNIT_KIBA_A + 3, 1);
        Set_TimeEvent(FLAG_KIBA + 7, 1800);
        Flg_off(Sys.roomFlag, FLAG_KIBA + 6);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA + 7)) {
        start_Kiba(UNIT_KIBA_B + 3, 2);
        Set_TimeEvent(FLAG_KIBA + 8, 1800);
        Flg_off(Sys.roomFlag, FLAG_KIBA + 7);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA + 8)) {
        sendMessage(MSG_KIBA + 4);
        start_Kiba(UNIT_KIBA_A + 4, 1);
        Set_TimeEvent(FLAG_KIBA + 9, 1800);
        Flg_off(Sys.roomFlag, FLAG_KIBA + 8);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_KIBA + 9)) {
        start_Kiba(UNIT_KIBA_B + 4, 2);
        Flg_off(Sys.roomFlag, FLAG_KIBA + 9);
    }
}

/* The groups of the cavalry that reach the keep leave the battle and weaken it. When the leading group of a unit is
   defeated on the way, the whole unit is. */
void r00b::down_ArmyGauge()
{
    if (!rootMove)
        return;

    /* The bit of each group, and all bits of a unit with 1 to 10 groups. */
    u16 groupBit[KIBA_GROUP_MAX] = { 0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200 };
    u16 allGroups[KIBA_GROUP_MAX] = { 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff, 0x1ff, 0x3ff };
    int end = 1;
    u8 num = 0;
    cEmGroupInfo::EM_GROUP_INFO **list;
    cEmGroupInfo::EM_GROUP_INFO *group;
    u32 size;
    u32 j;

    for (u32 i = 0; i < rootMoveNum; i++) {
        if (rootMove[i].unitNo >= UNIT_KIBA_A && rootMove[i].unitNo < UNIT_KIBA_A + KIBA_NUM && rootMove[i].unit) {
            if (rootMove[i].groupFlag != allGroups[rootMove[i].unit->data.groupNum - 1]) {
                end = 0;
                if (rootMove[i].state != cEmGroupInfo::UNIT_ARRIVED) {
                    if (rootMove[i].group->flag & cEmGroupInfo::GROUP_BEATEN) {
                        pEmGroupInfo->setNaviMapEffect(rootMove[i].unitNo, cEmGroupInfo::NAVI_EFFECT_NONE);
                        list = rootMove[i].unit->group.begin();
                        size = rootMove[i].unit->group.end() - rootMove[i].unit->group.begin();
                        for (j = 0; j < size; j++) {
                            group = list[j];
                            if (!(group->flag & cEmGroupInfo::GROUP_BEATEN))
                                group->flag |= cEmGroupInfo::GROUP_BEATEN;
                        }
                        rootMove[i].groupFlag = allGroups[rootMove[i].unit->data.groupNum - 1];
                    }
                } else {
                    if (!kibaArrived[i]) {
                        pEmGroupInfo->Set_MaviBlink(rootMove[i].unitNo, 0);
                        pEmGroupInfo->unitNaviMapDispSet(rootMove[i].unitNo, 0, 1);
                        kibaArrived[i] = 1;
                    }
                    list = rootMove[i].unit->group.begin();
                    size = rootMove[i].unit->group.end() - rootMove[i].unit->group.begin();
                    for (j = 0; j < size; j++) {
                        if (!(rootMove[i].groupFlag & groupBit[j])) {
                            group = list[j];
                            if (group->flag & cEmGroupInfo::GROUP_BEATEN) {
                                rootMove[i].groupFlag |= groupBit[j];
                            } else if (group->rootState == cEmGroupInfo::UNIT_ARRIVED) {
                                group->flag |= cEmGroupInfo::GROUP_LEFT | cEmGroupInfo::GROUP_BEATEN;
                                num += group->infoNum;
                                rootMove[i].groupFlag |= groupBit[j];
                            }
                        }
                    }
                }
            }
        }
    }
    if (gl_GaugeCk && num) {
        gauge -= num * GAUGE_DOWN;
        if (gauge < 0)
            gauge = 0;
    }
    if (end) {
        Set_TimeEvent(FLAG_KIBA_END_MSG, 180);
        gl_GaugeCk = 0;
        kibaOn = 0;
    }
}

/* Warns when the keep gets weaker; at 0 the battle is lost. */
void r00b::check_ArmyGauge()
{
    if (gauge <= 0 && oldGauge > 0) {
        Scenario->Set_TimeEvent(FLAG_HONJIN, 60);
    } else if (gauge <= 10 && oldGauge > 10) {
        sendMessage(MSG_GAUGE_10);
    } else if (gauge <= 25 && oldGauge > 25) {
        sendMessage(MSG_GAUGE_25);
    } else if (gauge <= 50 && oldGauge > 50) {
        sendMessage(MSG_GAUGE_50_0);
        sendMessage(MSG_GAUGE_50_1);
    } else if (gauge <= 75 && oldGauge > 75) {
        sendMessage(MSG_GAUGE_75);
    }
    if (gauge <= 50 && oldGauge > 50 && !(Global_r00b_flag & GLOBAL_SHINGEN))
        Scenario->change_StageBGM(27, 170, 30, 1);
    oldGauge = gauge;
}

/* Only the beacons of the area where the player is burn. */
void r00b::beacon_eff_set_move()
{
    for (int i = 0; i < BEACON_NUM; i++) {
        if (!Flg_ck(Sys.roomFlag, FLAG_BEACON + i) && Flg_ck(Sys.roomFlag, FLAG_BEACON_HIT + i)) {
            Flg_on(Sys.roomFlag, FLAG_BEACON + i);
            Flg_off(Sys.roomFlag, FLAG_BEACON_HIT + i);
            for (int j = 0; j < BEACON_NUM; j++) {
                if (i != j) {
                    Flg_off(Sys.roomFlag, FLAG_BEACON + j);
                    revive_Hit_Obj_Event(FLAG_BEACON_HIT + j, 1);
                } else {
                    revive_Hit_Obj_Event(FLAG_BEACON_HIT + i, 0);
                }
            }
            for (int j = 0; j < BEACON_EFF_NUM; j++) {
                if (FLAG_BEACON_HIT + i == beacon[j].eventNo)
                    effect_sys.emi_set(beacon[j].effNo, beacon[j].pos, NULL, NULL, NULL, 0, (cEFF_SYSTEM::EFF_KIND)(BEACON_EFF_KIND + j), 0, 2);
                else
                    effect_sys.eff_del(beacon[j].effNo, BEACON_EFF_KIND + j, NULL, NULL, 0);
            }
        }
    }
}

void r00b::StartEvt_End()
{
    Game.get_pRoom()->get_pCockpit()->setMultiGaugeMax(gauge);
    startWait = 1;
}

/* When Yukimura is defeated, the rest of the cavalry stays away. */
void r00b::check_YukiDie()
{
    if (yukimura->flag & cEmGroupInfo::EM_INFO_DEAD) {
        for (u32 i = 0; i < KIBA_NUM; i++) {
            Scenario->Cancel_TimeEvent(FLAG_KIBA + i);
            Flg_off(Sys.roomFlag, FLAG_KIBA + i);
        }
        gl_GaugeCk = 0;
    }
}

/* The special mission: Yukimura and Sasuke are defeated too. */
void r00b::Clear_End()
{
    if ((Global_r00b_flag & (GLOBAL_YUKIMURA_OUT | GLOBAL_SASUKE_OUT)) == (GLOBAL_YUKIMURA_OUT | GLOBAL_SASUKE_OUT) ||
        ((pEmGroupInfo->getEmGroupInfo_Unique_em_id(EM_YUKIMURA)->info[0].flag & cEmGroupInfo::EM_INFO_DEAD) &&
         (pEmGroupInfo->getEmGroupInfo_Unique_em_id(EM_SASUKE)->info[0].flag & cEmGroupInfo::EM_INFO_DEAD)))
        Scenario->set_SpecialMission(1);
}
