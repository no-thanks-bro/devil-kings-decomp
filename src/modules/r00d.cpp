/* The battle in the snow against Toshiie and Matsu, who look for each other. The player should defeat one of them before they meet. */
#include "r00d.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cScrSet.h"
#include "cSndSE.h"
#include "global.h"
#include "main.h"
#include "sub.h"

/* The units and enemies that the events move. */
enum
{
    UNIT_MATSU = 8,
    UNIT_TOSHIIE = 9,
    UNIT_RESCUE_0 = 14, /* allies, see checkRescue() */
    UNIT_RESCUE_1 = 15,
    UNIT_RESCUE_2 = 16,
    UNIT_MACHINE = 25, /* the war machine; it starts to patrol when gate 0 or 1 is open */
    EM_GATE_0 = 0,
    EM_GATE_1 = 84,
    EM_GATE_2 = 85,
    EM_MATSU = 199,
    EM_TOSHIIE = 200,
    EM_MACHINE = 359
};

/* The music of the cutscenes. */
enum
{
    BGM_APART = 42, /* the player meets one of the two while both are alive */
    BGM_TOSHIIE_ALONE = 49,
    BGM_COUPLE = 50
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200, /* Toshiie and Matsu look for each other */
    MSG_START_1 = 201,
    MSG_START_2 = 202, /* no text */
    MSG_START_LAST = 204, /* no text */
    MSG_COUPLE_0 = 205, /* both have set out */
    MSG_COUPLE_1 = 206, /* no text */
    MSG_COUPLE_LAST = 207, /* they must not come together */
    MSG_WAY_0_0 = 208, /* they call each other */
    MSG_WAY_0_1 = 209, /* no text */
    MSG_WAY_0_2 = 210,
    MSG_WAY_1_0 = 211,
    MSG_WAY_1_1 = 212, /* they will meet very soon */
    MSG_WAY_1_2 = 213,
    MSG_MEET = 214,
    MSG_MET_1 = 216, /* no text */
    MSG_MET_0 = 217, /* they are together */
    MSG_MET_2 = 218,
    MSG_MATSU_DIE = 219 /* Toshiie: no time to weep for anyone */
};

/* The sounds of the surroundings; m_squarePosTbl holds the areas. */
enum
{
    SE_AREA_0 = 32,
    SE_AREA_1 = 33
};

enum
{
    EFF_SNOW = 1237
};

/* It snows where x is smaller than this. */
#define SNOW_POS_X 1900.0f
/* Frames until the sounds of the surroundings are played again. */
#define SE_INTERVAL 58
#define TBL_END 0xffff

#define AREA_SW(area, on) ((area) << 1 | (on))

/* For each trigger at a passage: its flag, then the area and whether it is shown from then on. */
static u16 areaSw[] = {
    r00d::FLAG_AREA_SW + 0, AREA_SW(0, 0),
    r00d::FLAG_AREA_SW + 1, AREA_SW(0, 1),
    r00d::FLAG_AREA_SW + 2, AREA_SW(0, 1),
    r00d::FLAG_AREA_SW + 3, AREA_SW(0, 0),
    r00d::FLAG_AREA_SW + 4, AREA_SW(1, 1),
    r00d::FLAG_AREA_SW + 5, AREA_SW(1, 0),
    r00d::FLAG_AREA_SW + 6, AREA_SW(1, 1),
    r00d::FLAG_AREA_SW + 7, AREA_SW(1, 0),
    r00d::FLAG_AREA_SW + 8, AREA_SW(1, 0),
    TBL_END, 0
};

/* The models of each area. */
static u16 areaMdl0[] = {
    5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 24, 25, 26, 27, 28, 29, 30,
    57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73,
    74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90,
    91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107,
    108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118,
    TBL_END
};
static u16 areaMdl1[] = {
    37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53,
    54, 55, 56,
    TBL_END
};
static u16 *areaMdl[r00d::AREA_NUM] = { areaMdl0, areaMdl1 };

/* Where the sounds of the surroundings are heard: min x, max x, min z, max z. */
VEC r00d::m_squarePosTbl[SQUARE_NUM] = {
    { 3230.0f, 3500.0f, 910.0f, 1700.0f },
    { 3040.0f, 3230.0f, 1300.0f, 1390.0f },
    { 2740.0f, 3040.0f, 960.0f, 1500.0f },
    { 2340.0f, 2740.0f, 960.0f, 1470.0f },
    { 2240.0f, 2340.0f, 900.0f, 1600.0f },
    { 3050.0f, 3300.0f, 1810.0f, 2050.0f },
    { 2200.0f, 2480.0f, 2130.0f, 2470.0f },
    { 2010.0f, 3440.0f, 1780.0f, 2590.0f }
};

/* set_Chara_range() makes these wait until the player comes near, but they are to act before that. */
static u32 waitEmId[] = { EM_MACHINE, EM_TOSHIIE, EM_MATSU };

cEmGroupInfo::EM_INFO *matsu_ptr;
cEmGroupInfo::EM_INFO *toshiie_ptr;
/* 1 = it is snowing. */
u16 yuki_flg;
/* Only set to 0. */
s16 yuki_r_no;
/* Frames until the snow can start or stop again. */
s16 yuki_timer;

void cEv00D_000::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00d::MDL_GATE_0_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00d::MDL_GATE_0];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(1);
    Flg_on(Sys.roomFlag, r00d::FLAG_GATE_OPEN);
}

void cEv00D_000::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00d::MDL_GATE_0_WALL, 0, true);
}

void cEv00D_001::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00d::MDL_GATE_1_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00d::MDL_GATE_1];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(2);
    Flg_on(Sys.roomFlag, r00d::FLAG_GATE_OPEN);
}

void cEv00D_001::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00d::MDL_GATE_1_WALL, 0, true);
}

void cEv00D_002::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00d::MDL_GATE_2_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00d::MDL_GATE_2];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(3);
}

void cEv00D_002::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00d::MDL_GATE_2_WALL, 0, true);
}

void cEv00D_003::Event_End()
{
    Scenario->call_Msg(MSG_COUPLE_0, 0);
    Scenario->call_Msg(MSG_COUPLE_1, 0);
    Scenario->call_Msg(MSG_COUPLE_LAST, 0);
    Flg_on(Sys.roomFlag, r00d::FLAG_COUPLE_MSG);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_TOSHIIE, 2, 0, 0.32f);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_MATSU, 1, 0, 0.16f);
    pEmGroupInfo->setNaviMapEffect(UNIT_TOSHIIE, cEmGroupInfo::NAVI_EFFECT_BLINK);
    pEmGroupInfo->setNaviMapEffect(UNIT_MATSU, cEmGroupInfo::NAVI_EFFECT_BLINK);
    Scenario->Set_TimeEvent(r00d::FLAG_COUPLE_WAY_0, 2100);
    Scenario->Set_TimeEvent(r00d::FLAG_COUPLE_WAY_1, 4200);
    VEC pos = { 1262.0f, 199.0f, 2134.0f, 0.0f }; /* where they will meet */
    Game.get_pRoom()->get_pCockpit()->setMapCouple(UNIT_TOSHIIE, pos);
}

void cEv00D_004::Event_End()
{
    if (pEmGroupInfo->is_Target_Pl(matsu_ptr) != 1 && pEmGroupInfo->is_Target_Pl(toshiie_ptr) != 1 &&
        !Flg_ck(Sys.roomFlag, r00d::FLAG_MATSU_DIE) && !Flg_ck(Sys.roomFlag, r00d::FLAG_MET)) {
        Scenario->call_Msg(MSG_WAY_0_0, 0);
        Scenario->call_Msg(MSG_WAY_0_1, 0);
        Scenario->call_Msg(MSG_WAY_0_2, 0);
    }
}

void cEv00D_005::Event_End()
{
    if (pEmGroupInfo->is_Target_Pl(matsu_ptr) != 1 && pEmGroupInfo->is_Target_Pl(toshiie_ptr) != 1 &&
        !Flg_ck(Sys.roomFlag, r00d::FLAG_MATSU_DIE) && !Flg_ck(Sys.roomFlag, r00d::FLAG_MET)) {
        Scenario->call_Msg(MSG_WAY_1_0, 0);
        Scenario->call_Msg(MSG_WAY_1_1, 0);
        Scenario->call_Msg(MSG_WAY_1_2, 0);
    }
}

void cEv00D_006::Event_End()
{
    Scenario->call_Msg(MSG_MEET, 0);
    Flg_on(Sys.roomFlag, r00d::FLAG_MEET_MSG);
}

void cEv00D_007::Event_Init()
{
    dynamic_cast<r00d *>(Scenario.room)->BgmReq(BGM_COUPLE, 100, 180);
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_ALL_REQ);
    pEmGroupInfo->setNaviMapEffect(UNIT_MATSU, cEmGroupInfo::NAVI_EFFECT_NONE);
    pEmGroupInfo->setNaviMapEffect(UNIT_TOSHIIE, cEmGroupInfo::NAVI_EFFECT_NONE);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_MATSU);
    if (info) {
        info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
        if (info->em)
            info->em->emflg &= ~EMFLG_EVENT_WAIT;
    }
}

void cEv00D_007::Event_End()
{
    Scenario->call_Msg(MSG_MET_0, 0);
    Scenario->call_Msg(MSG_MET_1, 0);
    Scenario->call_Msg(MSG_MET_2, 0);
    Game.get_pRoom()->get_pCockpit()->endMapCouple(UNIT_TOSHIIE);
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_RESET_REQ);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
    Scenario->set_SpecialMission(0);
}

void cEv00D_008::Event_Init()
{
    dynamic_cast<r00d *>(Scenario.room)->BgmReq(BGM_TOSHIIE_ALONE, 100, 180);
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_ALL_REQ);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cEv00D_008::Event_End()
{
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_RESET_REQ);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void cEv00D_009::Event_Init()
{
    dynamic_cast<r00d *>(Scenario.room)->BgmReq(BGM_APART, 100, 180);
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_ALL_REQ);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_MATSU);
    if (info) {
        info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
        if (info->em)
            info->em->emflg &= ~EMFLG_EVENT_WAIT;
    }
}

void cEv00D_009::Event_End()
{
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_RESET_REQ);
    Game.get_pRoom()->get_pCockpit()->endMapCouple(UNIT_TOSHIIE);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void cEv00D_00A::Event_Init()
{
    dynamic_cast<r00d *>(Scenario.room)->BgmReq(BGM_APART, 100, 220);
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_ALL_REQ);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_MATSU);
    if (info) {
        info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
        if (info->em)
            info->em->emflg &= ~EMFLG_EVENT_WAIT;
    }
}

void cEv00D_00A::Event_End()
{
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_RESET_REQ);
    Game.get_pRoom()->get_pCockpit()->endMapCouple(UNIT_TOSHIIE);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void cEv00D_00B::Event_Init()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cEv00D_00B::Event_End()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), CCseDmc::VOLUME_MAX);
}

void cEv00D_00C::Event_End()
{
    Flg_on(Sys.roomFlag, r00d::FLAG_MATSU_DIE);
    Scenario->call_Msg(MSG_MATSU_DIE, 0);
}

void cEv00D_00D::Event_End()
{
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_ALL_REQ);
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

r00d::r00d()
{
}

r00d::~r00d()
{
}

/* Coming near Matsu or Toshiie only sets FLAG_NEAR_...; r_Move() decides which of the four cutscenes with them follows.
   The special mission counts as fulfilled until the two meet. */
void r00d::r_Initialize()
{
    set_All_Event_Num(14);
    set_Event(FLAG_GATE_0, &evGate0, 2238, 2321, NULL);
    set_Event(FLAG_GATE_1, &evGate1, 2240, 2322, NULL);
    set_Event(FLAG_GATE_2, &evGate2, 2242, 2323, NULL);
    set_Event(FLAG_COUPLE_START, &evCoupleStart, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_COUPLE_WAY_0, &evCoupleWay0, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_COUPLE_WAY_1, &evCoupleWay1, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_COUPLE_MEET, &evCoupleMeet, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_APPR_COUPLE, &evApprCouple, 2150, 2380, NULL);
    set_Event(FLAG_APPR_TOSHIIE_ALONE, &evApprToshiieAlone, 2146, 2378, NULL);
    set_Event(FLAG_APPR_TOSHIIE, &evApprToshiie, 2144, 2377, NULL);
    set_Event(FLAG_APPR_MATSU, &evApprMatsu, 2148, 2379, NULL);
    set_Event(FLAG_APPR_MACHINE, &evApprMachine, 2152, 2381, NULL);
    set_Event(FLAG_DISA_MATSU, &evDisaMatsu, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DISA_TOSHIIE, &evDisaToshiie, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_DISA_TOSHIIE, cREvt::SPFLAG_LAST_EVENT, 1);

    HOESETONLY hitObj[9] = {
        { FLAG_AREA_SW + 0, MDL_AREA_SW_A + 0, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 1, MDL_AREA_SW_A + 1, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 2, MDL_AREA_SW_A + 2, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 3, MDL_AREA_SW_A + 3, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 4, MDL_AREA_SW_B + 0, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 5, MDL_AREA_SW_B + 1, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 6, MDL_AREA_SW_B + 2, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 7, MDL_AREA_SW_B + 3, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 8, MDL_AREA_SW_B + 4, HIT_OBJ_NORMAL }
    };
    set_Hit_Obj_Event(9, hitObj);

    GENESETONLY gene[3] = { { 254, 1 }, { 265, 2 }, { 276, 3 } };
    set_Generater(3, gene);

    u8 hideMdl[] = {
        MDL_GATE_0_OPEN, MDL_GATE_0_WALL, MDL_GATE_1_OPEN, MDL_GATE_1_WALL, MDL_GATE_2_OPEN, MDL_GATE_2_WALL, 0xff
    };
    for (u8 i = 0; hideMdl[i] != 0xff; i++)
        pScrSetWork->mdl[hideMdl[i]]->Forced_Hide_On();

    CHRCHCKSETONLY deadOrAlive[8] = {
        { EM_GATE_0, FLAG_GATE_0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE_1, FLAG_GATE_1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_GATE_2, FLAG_GATE_2, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_MATSU, FLAG_DISA_MATSU, CHR_CHECK_ON },
        { EM_TOSHIIE, FLAG_DISA_TOSHIIE, CHR_CHECK_ON },
        { 119, FLAG_DIE_0, CHR_CHECK_ON },
        { 135, FLAG_DIE_1, CHR_CHECK_ON },
        { 156, FLAG_DIE_2, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(8, deadOrAlive);

    CHRCHCKSETONLY charaRange[3] = {
        { EM_TOSHIIE, FLAG_NEAR_TOSHIIE, CHR_CHECK_ON },
        { EM_MATSU, FLAG_NEAR_MATSU, CHR_CHECK_ON },
        { EM_MACHINE, FLAG_APPR_MACHINE, CHR_CHECK_ON }
    };
    set_Chara_range(3, charaRange);

    pEmGroupInfo->Set_MaviWall(MDL_GATE_0_WALL, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_1_WALL, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_2_WALL, 1, false);

    ROOTMOVEONLY rootMove[2] = { { UNIT_MATSU, 1, 0 }, { UNIT_TOSHIIE, 2, 0 } };
    set_Root_Move(2, rootMove);

    matsu_ptr = pEmGroupInfo->getEmGroup_Unique_em_id(EM_MATSU);
    toshiie_ptr = pEmGroupInfo->getEmGroup_Unique_em_id(EM_TOSHIIE);
    areaDisp[0] = 1;
    areaDisp[1] = 1;
    bgmNo = 0;
    seTimer = 0;
    for (u8 i = 0; i < 3; i++) {
        cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(waitEmId[i]);
        if (info) {
            info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
            if (info->em)
                info->em->emflg &= ~EMFLG_EVENT_WAIT;
        }
    }
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MACHINE, 1, 0);
    Scenario->set_SpecialMission(1);
    yuki_flg = 0;
    yuki_r_no = 0;
    yuki_timer = 0;
}

void r00d::r_Release()
{
}

void r00d::StartEvt_Init()
{
}

void r00d::StartEvt_End()
{
    Scenario->call_Msg(MSG_START_0, 0);
    Scenario->call_Msg(MSG_START_1, 0);
    Scenario->call_Msg(MSG_START_2, 0);
    Scenario->call_Msg(MSG_START_LAST, 0);
    Flg_on(Sys.roomFlag, FLAG_START_MSG);
}

/* Matsu and Toshiie walk towards each other. If they come closer than 50 before the player has reached one of them,
   they meet (FLAG_MET). Otherwise the player gets the cutscene of the one he reaches; Toshiie has another one if Matsu
   is already defeated. ...DONE: the cutscene was shown or is no longer needed. The function also makes it snow where x
   is below SNOW_POS_X and starts the war machine once gate 0 or 1 is open. */
void r00d::r_Move()
{
    MsgCtrl();
    yuki_timer--;
    if (yuki_timer < 0)
        yuki_timer = 0;
    if (yuki_timer == 0) {
        if (yuki_flg == 0) {
            if (PlCtrl.pPl->pos[0] < SNOW_POS_X) {
                effect_sys.par_set(EFF_SNOW, 0, 0);
                yuki_flg = 1;
            }
        } else if (PlCtrl.pPl->pos[0] > SNOW_POS_X) {
            effect_sys.eff_del(EFF_SNOW, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 40);
            yuki_flg = 0;
            yuki_timer = 60;
        }
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_MATSU_DIE) && !Flg_ck(Sys.roomFlag, FLAG_MATSU_ARRIVED) &&
        get_Root_Move_flag(UNIT_MATSU) == cEmGroupInfo::UNIT_ARRIVED) {
        pEmGroupInfo->setNaviMapEffect(UNIT_MATSU, cEmGroupInfo::NAVI_EFFECT_SHORT);
        Flg_on(Sys.roomFlag, FLAG_MATSU_ARRIVED);
        if (!Flg_ck(Sys.roomFlag, FLAG_TOSHIIE_DONE) && !Flg_ck(Sys.roomFlag, FLAG_MATSU_DONE)) {
            cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_MATSU);
            if (info) {
                info->flag |= cEmGroupInfo::EM_INFO_EVENT_WAIT;
                if (info->em)
                    info->em->emflg |= EMFLG_EVENT_WAIT;
            }
        }
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_TOSHIIE_ARRIVED) && get_Root_Move_flag(UNIT_TOSHIIE) == cEmGroupInfo::UNIT_ARRIVED) {
        pEmGroupInfo->setNaviMapEffect(UNIT_TOSHIIE, cEmGroupInfo::NAVI_EFFECT_SHORT);
        Flg_on(Sys.roomFlag, FLAG_TOSHIIE_ARRIVED);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_MET) && !Flg_ck(Sys.roomFlag, FLAG_MATSU_DIE) && !Flg_ck(Sys.roomFlag, FLAG_MEET_CANCEL)) {
        VEC matsuPos;
        VEC toshiiePos;
        pEmGroupInfo->get_UnitPos(UNIT_MATSU, matsuPos);
        pEmGroupInfo->get_UnitPos(UNIT_TOSHIIE, toshiiePos);
        if (capVu0LengthAB(matsuPos, toshiiePos) < 50.0f) {
            if (!Flg_ck(Sys.roomFlag, FLAG_TOSHIIE_DONE) && !Flg_ck(Sys.roomFlag, FLAG_MATSU_DONE)) {
                Flg_on(Sys.roomFlag, FLAG_MET);
                Flg_on(Sys.roomFlag, FLAG_COUPLE_MEET);
                Flg_on(Sys.roomFlag, FLAG_TOSHIIE_DONE);
                Flg_on(Sys.roomFlag, FLAG_MATSU_DONE);
                Scenario->revive_Chara_range(FLAG_NEAR_TOSHIIE, 0);
                Scenario->revive_Chara_range(FLAG_NEAR_MATSU, 0);
            } else {
                pEmGroupInfo->Event_RootCancel_Unit(UNIT_MATSU);
                pEmGroupInfo->Event_RootCancel_Unit(UNIT_TOSHIIE);
                pEmGroupInfo->setNaviMapEffect(UNIT_MATSU, cEmGroupInfo::NAVI_EFFECT_NONE);
                pEmGroupInfo->setNaviMapEffect(UNIT_TOSHIIE, cEmGroupInfo::NAVI_EFFECT_NONE);
                Flg_on(Sys.roomFlag, FLAG_MEET_CANCEL);
            }
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_NEAR_TOSHIIE) && !Flg_ck(Sys.roomFlag, FLAG_MET) && !Flg_ck(Sys.roomFlag, FLAG_TOSHIIE_DONE)) {
        if (Flg_ck(Sys.roomFlag, FLAG_MATSU_DIE))
            Flg_on(Sys.roomFlag, FLAG_APPR_TOSHIIE_ALONE);
        else
            Flg_on(Sys.roomFlag, FLAG_APPR_TOSHIIE);
        Flg_on(Sys.roomFlag, FLAG_TOSHIIE_DONE);
        Cancel_TimeEvent(FLAG_COUPLE_WAY_0);
        Cancel_TimeEvent(FLAG_COUPLE_WAY_1);
        Scenario->revive_Chara_range(FLAG_NEAR_TOSHIIE, 0);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_NEAR_MATSU) && !Flg_ck(Sys.roomFlag, FLAG_MET) && !Flg_ck(Sys.roomFlag, FLAG_MATSU_DONE)) {
        Flg_on(Sys.roomFlag, FLAG_APPR_MATSU);
        Flg_on(Sys.roomFlag, FLAG_MATSU_DONE);
        Cancel_TimeEvent(FLAG_COUPLE_WAY_0);
        Cancel_TimeEvent(FLAG_COUPLE_WAY_1);
        Scenario->revive_Chara_range(FLAG_NEAR_MATSU, 0);
    }
    if (!Flg_ck(Sys.roomFlag, FLAG_MACHINE_MOVE) && Flg_ck(Sys.roomFlag, FLAG_GATE_OPEN)) {
        Flg_on(Sys.roomFlag, FLAG_MACHINE_MOVE);
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MACHINE, 3, cEmGroupInfo::ROOT_LOOP | cEmGroupInfo::ROOT_NO_WARP, 0.5f);
    }
    disp_control();
    checkRescue();
}

void r00d::r_NotStopEvent_Move()
{
    if (Flg_ck(Sys.roomFlag, FLAG_AREA_ALL_REQ)) {
        dispAllArea();
        Flg_off(Sys.roomFlag, FLAG_AREA_ALL_REQ);
    } else if (Flg_ck(Sys.roomFlag, FLAG_AREA_RESET_REQ)) {
        resetDispAllArea();
        Flg_off(Sys.roomFlag, FLAG_AREA_RESET_REQ);
    }
    if (Flg_ck(Sys.roomFlag, ROOM_FLAG_CLEAR_EVT)) {
        if (yuki_flg == 0) {
            effect_sys.par_set(EFF_SNOW, 0, 0);
            yuki_flg = 1;
            yuki_timer = 1000;
        } else {
            yuki_flg = 1;
            yuki_timer = 1000;
        }
    }
}

void r00d::r_NotStopPause_Move()
{
    SEMove();
}

/* Shows and hides the areas when the player goes through a passage. */
void r00d::disp_control()
{
    for (u16 i = 0; areaSw[i * 2] != TBL_END; i++) {
        if (Flg_ck(Sys.roomFlag, areaSw[i * 2])) {
            Flg_off(Sys.roomFlag, areaSw[i * 2]);
            u16 sw = areaSw[i * 2 + 1];
            u16 area = sw >> 1;
            u8 on = sw & 1;
            if (areaDisp[area] != on) {
                areaDisp[area] = on;
                u16 *mdlNo = areaMdl[area];
                for (u16 j = 0; mdlNo[j] != TBL_END; j++) {
                    if (mdlNo[j] >= pScrSetWork->mdlNum) {
                        revive_Hit_Obj_Event(areaSw[i * 2], 1);
                        return;
                    }
                    cScrSetMdl *mdl = pScrSetWork->mdl[mdlNo[j]];
                    if (areaDisp[area])
                        mdl->Forced_Hide_Off();
                    else
                        mdl->Forced_Hide_On();
                }
            }
            revive_Hit_Obj_Event(areaSw[i * 2], 1);
        }
    }
}

void r00d::dispAllArea()
{
    Flg_on(Sys.roomFlag, FLAG_AREA_ALL);
    for (u32 i = 0; i < AREA_NUM; i++) {
        u16 *mdl = areaMdl[i];
        for (u32 j = 0; mdl[j] != TBL_END; j++) {
            if (mdl[j] >= pScrSetWork->mdlNum)
                return;
            pScrSetWork->mdl[mdl[j]]->Forced_Hide_Off();
        }
    }
}

void r00d::resetDispAllArea()
{
    Flg_off(Sys.roomFlag, FLAG_AREA_ALL);
    for (u32 i = 0; i < AREA_NUM; i++) {
        u16 *mdl = areaMdl[i];
        for (u32 j = 0; mdl[j] != TBL_END; j++) {
            if (mdl[j] >= pScrSetWork->mdlNum)
                return;
            if (areaDisp[i])
                pScrSetWork->mdl[mdl[j]]->Forced_Hide_Off();
            else
                pScrSetWork->mdl[mdl[j]]->Forced_Hide_On();
        }
    }
}

/* What happens when a message is over. */
void r00d::MsgCtrl()
{
    if (Flg_ck(Sys.roomFlag, FLAG_START_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_START_LAST) != 1) {
        Flg_off(Sys.roomFlag, FLAG_START_MSG);
        Scenario->Set_TimeEvent(FLAG_COUPLE_START, 120);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_COUPLE_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_COUPLE_LAST) != 1) {
        Scenario->setMissionPanel(8, 0);
        Flg_off(Sys.roomFlag, FLAG_COUPLE_MSG);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MEET_MSG) && Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_MEET) != 1) {
        Flg_off(Sys.roomFlag, FLAG_MEET_MSG);
        if (pEmGroupInfo->getEmGroup_Unique_em_id(EM_MATSU)->flag & cEmGroupInfo::EM_INFO_DEAD) {
            BgmReq(BGM_COUPLE, 100, 180);
            Game.get_pRoom()->get_pCockpit()->endMapCouple(UNIT_TOSHIIE);
            pEmGroupInfo->setNaviMapEffect(UNIT_TOSHIIE, cEmGroupInfo::NAVI_EFFECT_NONE);
        } else {
            Flg_on(Sys.roomFlag, FLAG_APPR_COUPLE);
        }
    }
}

void r00d::BgmReq(u16 no, u32 fadeOutTime, u32 fadeInTime)
{
    if (bgmNo != no) {
        Scenario->change_StageBGM(no, fadeOutTime, fadeInTime, 1);
        bgmNo = no;
    }
}

/* Every SE_INTERVAL frames the sound of the area where the player is. */
void r00d::SEMove()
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
        if (isInternalSquare(m_squarePosTbl[0]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_AREA_0, 0);
        else if (isInternalSquare(m_squarePosTbl[1]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_AREA_1, 0);
        else if (isInternalSquare(m_squarePosTbl[2]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_AREA_0, 0);
        else if (isInternalSquare(m_squarePosTbl[3]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_AREA_1, 0);
        else if (isInternalSquare(m_squarePosTbl[4]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_AREA_0, 0);
        else if (isInternalSquare(m_squarePosTbl[5]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_AREA_1, 0);
        else if (isInternalSquare(m_squarePosTbl[6]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_AREA_1, 0);
        else if (isInternalSquare(m_squarePosTbl[7]))
            SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), SE_AREA_0, 0);
    }
    seTimer = now;
}

/* When one of three captains is defeated, allies may come: the first can bring unit 0, each of the other two the
   units 1 and 2, every unit with a chance of 75%. */
void r00d::checkRescue()
{
    int engun = 0;

    if (Flg_ck(Sys.roomFlag, FLAG_DIE_0)) {
        Flg_off(Sys.roomFlag, FLAG_DIE_0);
        if (GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_0_WAIT);
            engun = 1;
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_DIE_1)) {
        Flg_off(Sys.roomFlag, FLAG_DIE_1);
        if (!Flg_ck(Sys.roomFlag, FLAG_RESCUE_1_WAIT) && !Flg_ck(Sys.roomFlag, FLAG_RESCUE_1) &&
            GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_1_WAIT);
            engun = 1;
        }
        if (!Flg_ck(Sys.roomFlag, FLAG_RESCUE_2_WAIT) && !Flg_ck(Sys.roomFlag, FLAG_RESCUE_2) &&
            GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_2_WAIT);
            engun = 1;
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_DIE_2)) {
        Flg_off(Sys.roomFlag, FLAG_DIE_2);
        if (!Flg_ck(Sys.roomFlag, FLAG_RESCUE_1_WAIT) && !Flg_ck(Sys.roomFlag, FLAG_RESCUE_1) &&
            GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_1_WAIT);
            engun = 1;
        }
        if (!Flg_ck(Sys.roomFlag, FLAG_RESCUE_2_WAIT) && !Flg_ck(Sys.roomFlag, FLAG_RESCUE_2) &&
            GameRand_set_sp0_1() * 100.0f < 75.0f) {
            Flg_on(Sys.roomFlag, FLAG_RESCUE_2_WAIT);
            engun = 1;
        }
    }
    if (engun && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN_TOUTYAKU))
        call_EngunToutyaku();
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_0_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_0_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_0);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_0, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_0, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_1_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_1_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_1);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_1, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_1, 1, 1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_2_WAIT) && MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
        Flg_off(Sys.roomFlag, FLAG_RESCUE_2_WAIT);
        Flg_on(Sys.roomFlag, FLAG_RESCUE_2);
        pEmGroupInfo->unitDispSet(UNIT_RESCUE_2, 1);
        pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE_2, 1, 1);
    }
}
