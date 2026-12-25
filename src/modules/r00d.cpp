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
    UNIT_RESCUE_0 = 14,
    UNIT_RESCUE_1 = 15,
    UNIT_RESCUE_2 = 16,
    UNIT_MOVE = 25, /* marches as soon as a gate is open */
    EM_MATSU = 199,
    EM_TOSHIIE = 200,
    EM_LAST = 359
};

/* The music of the scenes. */
enum
{
    BGM_LAST = 42,
    BGM_TOSHIIE_ALONE = 49,
    BGM_COUPLE = 50
};

/* The last message of a group: something happens after it. */
enum
{
    MSG_START_LAST = 204,
    MSG_COUPLE_LAST = 207,
    MSG_MEET = 214
};

/* The sounds of the surroundings; m_squarePosTbl says where. */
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
/* The sounds of the surroundings are heard again after so many frames. */
#define SE_INTERVAL 58
#define TBL_END 0xffff

#define AREA_SW(area, on) ((area) << 1 | (on))

/* For each passage, from both sides: its flag, then the area and whether it is shown from now on. */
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

/* Those who wait for the player until their scene. */
static u32 waitEmId[] = { EM_LAST, EM_TOSHIIE, EM_MATSU };

cEmGroupInfo::EM_INFO *matsu_ptr;
cEmGroupInfo::EM_INFO *toshiie_ptr;
/* The snow falls now. */
u16 yuki_flg;
s16 yuki_r_no;
/* So many frames until it may begin or end. */
s16 yuki_timer;

void cEv00D_000::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00d::MDL_GATE_0_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00d::MDL_GATE_0_CLOSED];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(1);
    Flg_on(Sys.roomFlag, r00d::FLAG_GATE_OPEN);
}

void cEv00D_000::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00d::MDL_GATE_0, 0, true);
}

void cEv00D_001::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00d::MDL_GATE_1_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00d::MDL_GATE_1_CLOSED];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(2);
    Flg_on(Sys.roomFlag, r00d::FLAG_GATE_OPEN);
}

void cEv00D_001::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00d::MDL_GATE_1, 0, true);
}

void cEv00D_002::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r00d::MDL_GATE_2_OPEN];
    mdl->Forced_Hide_Off();
    mdl = pScrSetWork->mdl[r00d::MDL_GATE_2_CLOSED];
    mdl->Forced_Hide_On();
    Scenario->call_GateOpMsg(3);
}

void cEv00D_002::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r00d::MDL_GATE_2, 0, true);
}

void cEv00D_003::Event_End()
{
    Scenario->call_Msg(205, 0);
    Scenario->call_Msg(206, 0);
    Scenario->call_Msg(MSG_COUPLE_LAST, 0);
    Flg_on(Sys.roomFlag, r00d::FLAG_COUPLE_MSG);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_TOSHIIE, 2, 0, 0.32f);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_MATSU, 1, 0, 0.16f);
    pEmGroupInfo->setNaviMapEffect(UNIT_TOSHIIE, cEmGroupInfo::NAVI_EFFECT_BLINK);
    pEmGroupInfo->setNaviMapEffect(UNIT_MATSU, cEmGroupInfo::NAVI_EFFECT_BLINK);
    Scenario->Set_TimeEvent(r00d::FLAG_COUPLE_WAY_0, 2100);
    Scenario->Set_TimeEvent(r00d::FLAG_COUPLE_WAY_1, 4200);
    VEC pos = { 1262.0f, 199.0f, 2134.0f, 0.0f };
    Game.get_pRoom()->get_pCockpit()->setMapCouple(UNIT_TOSHIIE, pos);
}

void cEv00D_004::Event_End()
{
    if (pEmGroupInfo->is_Target_Pl(matsu_ptr) != 1 && pEmGroupInfo->is_Target_Pl(toshiie_ptr) != 1 &&
        !Flg_ck(Sys.roomFlag, r00d::FLAG_MATSU_DIE) && !Flg_ck(Sys.roomFlag, r00d::FLAG_MET)) {
        Scenario->call_Msg(208, 0);
        Scenario->call_Msg(209, 0);
        Scenario->call_Msg(210, 0);
    }
}

void cEv00D_005::Event_End()
{
    if (pEmGroupInfo->is_Target_Pl(matsu_ptr) != 1 && pEmGroupInfo->is_Target_Pl(toshiie_ptr) != 1 &&
        !Flg_ck(Sys.roomFlag, r00d::FLAG_MATSU_DIE) && !Flg_ck(Sys.roomFlag, r00d::FLAG_MET)) {
        Scenario->call_Msg(211, 0);
        Scenario->call_Msg(212, 0);
        Scenario->call_Msg(213, 0);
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
    Scenario->call_Msg(217, 0);
    Scenario->call_Msg(216, 0);
    Scenario->call_Msg(218, 0);
    Game.get_pRoom()->get_pCockpit()->endMapCouple(UNIT_TOSHIIE);
    Flg_on(Sys.roomFlag, r00d::FLAG_AREA_RESET_REQ);
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 127);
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
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 127);
}

void cEv00D_009::Event_Init()
{
    dynamic_cast<r00d *>(Scenario.room)->BgmReq(BGM_LAST, 100, 180);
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
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 127);
}

void cEv00D_00A::Event_Init()
{
    dynamic_cast<r00d *>(Scenario.room)->BgmReq(BGM_LAST, 100, 220);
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
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 127);
}

void cEv00D_00B::Event_Init()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 0);
}

void cEv00D_00B::Event_End()
{
    SndSE.setBankVolume(Game.get_pRoom()->get_stageBankNo(), 127);
}

void cEv00D_00C::Event_End()
{
    Flg_on(Sys.roomFlag, r00d::FLAG_MATSU_DIE);
    Scenario->call_Msg(219, 0);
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

void r00d::r_Initialize()
{
    set_All_Event_Num(14);
    set_Event(FLAG_GATE_0, &ev000, 2238, 2321, NULL);
    set_Event(FLAG_GATE_1, &ev001, 2240, 2322, NULL);
    set_Event(FLAG_GATE_2, &ev002, 2242, 2323, NULL);
    set_Event(FLAG_COUPLE_START, &ev003, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_COUPLE_WAY_0, &ev004, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_COUPLE_WAY_1, &ev005, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_COUPLE_MEET, &ev006, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_APPR_COUPLE, &ev007, 2150, 2380, NULL);
    set_Event(FLAG_APPR_TOSHIIE_ALONE, &ev008, 2146, 2378, NULL);
    set_Event(FLAG_APPR_TOSHIIE, &ev009, 2144, 2377, NULL);
    set_Event(FLAG_APPR_MATSU, &ev00A, 2148, 2379, NULL);
    set_Event(FLAG_APPR_LAST, &ev00B, 2152, 2381, NULL);
    set_Event(FLAG_DISA_MATSU, &ev00C, 0xffffffff, 0xffffffff, NULL);
    set_Event(FLAG_DISA_TOSHIIE, &ev00D, 0xffffffff, 0xffffffff, NULL);
    set_Evt_Spflag(FLAG_DISA_TOSHIIE, cREvt::SPFLAG_LAST_EVENT, 1);

    HOESETONLY hitObj[9] = {
        { FLAG_AREA_SW + 0, 1, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 1, 2, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 2, 3, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 3, 4, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 4, 31, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 5, 32, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 6, 33, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 7, 34, HIT_OBJ_NORMAL },
        { FLAG_AREA_SW + 8, 35, HIT_OBJ_NORMAL }
    };
    set_Hit_Obj_Event(9, hitObj);

    GENESETONLY gene[3] = { { 254, 1 }, { 265, 2 }, { 276, 3 } };
    set_Generater(3, gene);

    u8 hideMdl[] = { MDL_GATE_0_OPEN, MDL_GATE_0, MDL_GATE_1_OPEN, MDL_GATE_1, MDL_GATE_2_OPEN, MDL_GATE_2, 0xff };
    for (u8 i = 0; hideMdl[i] != 0xff; i++)
        pScrSetWork->mdl[hideMdl[i]]->Forced_Hide_On();

    CHRCHCKSETONLY deadOrAlive[8] = {
        { 0, FLAG_GATE_0, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 84, FLAG_GATE_1, CHR_CHECK_ON | CHR_CHECK_KEY },
        { 85, FLAG_GATE_2, CHR_CHECK_ON | CHR_CHECK_KEY },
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
        { EM_LAST, FLAG_APPR_LAST, CHR_CHECK_ON }
    };
    set_Chara_range(3, charaRange);

    pEmGroupInfo->Set_MaviWall(MDL_GATE_0, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_1, 1, false);
    pEmGroupInfo->Set_MaviWall(MDL_GATE_2, 1, false);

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
    pEmGroupInfo->unitNaviMapDispSet(UNIT_MOVE, 1, 0);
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
    Scenario->call_Msg(200, 0);
    Scenario->call_Msg(201, 0);
    Scenario->call_Msg(202, 0);
    Scenario->call_Msg(MSG_START_LAST, 0);
    Flg_on(Sys.roomFlag, FLAG_START_MSG);
}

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
    if (!Flg_ck(Sys.roomFlag, FLAG_UNIT_MOVE) && Flg_ck(Sys.roomFlag, FLAG_GATE_OPEN)) {
        Flg_on(Sys.roomFlag, FLAG_UNIT_MOVE);
        pEmGroupInfo->Event_RootStart_Unit(UNIT_MOVE, 3, 6, 0.5f);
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

/* What happens when a message has been said. */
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

/* When a commander is beaten, friends may come, three times out of four. */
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
