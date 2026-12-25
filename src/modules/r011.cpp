/* The battle against Kenshin. The first one is a decoy; when it is defeated, the real one attacks the headquarters. */
#include "r011.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cScrSet.h"
#include "cSndSE.h"
#include "global.h"

/* The units and enemies that the events move. */
enum
{
    UNIT_KASUGA = 8,
    UNIT_KENSHIN = 9, /* the decoy; when it is defeated, it comes back as Kenshin himself */
    UNIT_FRIEND = 12, /* 12 to 16: the allies at the headquarters */
    UNIT_ENEMY = 32,  /* 32 to 36: they come when these allies are defeated, one unit for each */
    EM_GATE = 160,
    EM_KASUGA = 217,
    EM_KENSHIN = 218,
    EM_FRIEND_0 = 261,
    EM_FRIEND_1 = 272,
    EM_FRIEND_2 = 283,
    EM_FRIEND_3 = 294,
    EM_FRIEND_4 = 305
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201,    /* no text */
    MSG_AIM = 202,        /* "Defeat Frost!", which is Kenshin */
    MSG_APPR_DECOY = 206, /* no text */
    MSG_ATTACK_0 = 207,   /* it was a decoy */
    MSG_ATTACK_1 = 208,   /* the real Kenshin attacks the headquarters */
    MSG_ATTACK_2 = 209,
    MSG_YUKIMURA = 212,
    MSG_SASUKE = 214,     /* where are the reinforcements? */
    MSG_SHINGEN = 216,    /* we are surrounded */
    MSG_APPR_KENSHIN = 217
};

/* The sounds of the stage, see set_StageSE() */
enum
{
    SE_FAR = 32,
    SE_NEAR = 33
};

/* The end of a list. */
#define LIST_END 0xff

/* The units that are hidden at the start. */
static u8 startHideUnit[] = { UNIT_KASUGA, 24, 25, 26, 27, 28, 29, 30, 32, 33, 34, 35, 36, LIST_END };
/* The units that attack with the real Kenshin (evDisaDecoy). */
static u8 event3Unit[] = { 24, 25, 26, 27, 28, 29, 30, LIST_END };
/* The allies at the headquarters, and the time in frames after which each unit falls by itself. */
static int dieTime[] = {
    UNIT_FRIEND, 4800, UNIT_FRIEND + 1, 10800, UNIT_FRIEND + 2, 12000, UNIT_FRIEND + 3, 6000, UNIT_FRIEND + 4, 8400, LIST_END
};

void cEv011_000::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_ENEMY, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY, 1, 1);
}

void cEv011_001::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r011::MDL_GATE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r011::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    Scenario->call_GateOpMsg(0);
    pEmGroupInfo->Set_MaviWall(r011::MDL_GATE_WALL, 0, true);
    Scenario->revive_Hit_Obj_Event(r011::FLAG_GATE_PASS, 0);
}

void cEv011_00D::Event_End()
{
    cScrSetMdl *mdl;

    mdl = pScrSetWork->mdl[r011::MDL_GATE];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[r011::MDL_GATE_OPEN];
    mdl->Forced_Hide_Off();
    pEmGroupInfo->Set_MaviWall(r011::MDL_GATE_WALL, 0, true);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(EM_GATE, cEmGroupInfo::KEY_BUSYOU, 0);
    Scenario->revive_Dead_or_Alive(r011::FLAG_GATE_OPEN, 0);
}

void cEv011_002::Event_End()
{
    EmCtrl.emDrawMax = 17;
    Scenario->call_Msg(MSG_APPR_DECOY, 0);
}

void cEv011_003::Event_Init()
{
    Scenario->change_StageBGM(45, 460, 450, 1);
    EmCtrl.emDrawMax = 18;
}

void cEv011_003::Event_End()
{
    Scenario->call_Msg(MSG_ATTACK_0, 0);
    Scenario->call_Msg(MSG_ATTACK_1, 0);
    Scenario->call_Msg(MSG_ATTACK_2, 0);
    if (PlCtrl.pPl->getId() != LORD_YUKIMURA) /* a message is left out when the player is its speaker */
        Scenario->call_Msg(MSG_YUKIMURA, 0);
    pEmGroupInfo->unitDispSet(UNIT_KASUGA, 1);
    for (u8 i = 0; dieTime[i] != LIST_END; i += 2)
        pEmGroupInfo->set_Die_Time(dieTime[i], dieTime[i + 1]);
    pEmGroupInfo->set_NotCallMsg(EM_KENSHIN, 0);
    Scenario->set_BossDieCam(1);
    /* a slip: these are the numbers of the units, but an emId is needed, so two soldiers of unit 0 get the other list of attacks */
    pEmGroupInfo->setAtkTblNo(8, 1);
    pEmGroupInfo->setAtkTblNo(9, 1);
}

void cEv011_003::Event_FinalEnd()
{
    for (u8 i = 0; event3Unit[i] != LIST_END; i++) {
        pEmGroupInfo->unitDispSet(event3Unit[i], 1);
        pEmGroupInfo->unitNaviMapDispSet(event3Unit[i], 1, 1);
    }
    pEmGroupInfo->unitNaviMapDispSet(UNIT_KASUGA, 1, 1);
    pEmGroupInfo->groupRevival(EM_KENSHIN);
    VEC pos = { 1575.0f, 2.0f, 1400.0f, 1.0f };
    pEmGroupInfo->Unit_warp_Unit(UNIT_KENSHIN, pos);
    Scenario->revive_Dead_or_Alive(r011::FLAG_DISA_KENSHIN, 1);
    Scenario->revive_Chara_range(r011::FLAG_APPR_KENSHIN, 1);
    pEmGroupInfo->setNaviMapEffect(UNIT_KENSHIN, cEmGroupInfo::NAVI_EFFECT_SHORT);
}

void cEv011_004::Event_End()
{
}

void cEv011_005::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_ENEMY + 1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY + 1, 1, 1);
    if (!Flg_ck(Sys.roomFlag, r011::FLAG_MSG_SHINGEN)) {
        Flg_on(Sys.roomFlag, r011::FLAG_MSG_SHINGEN);
        if (PlCtrl.pPl->getId() != LORD_SHINGEN)
            Scenario->call_Msg(MSG_SHINGEN, 0);
    }
}

void cEv011_006::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_ENEMY + 2, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY + 2, 1, 1);
    if (!Flg_ck(Sys.roomFlag, r011::FLAG_MSG_SHINGEN)) {
        Flg_on(Sys.roomFlag, r011::FLAG_MSG_SHINGEN);
        if (PlCtrl.pPl->getId() != LORD_SHINGEN)
            Scenario->call_Msg(MSG_SHINGEN, 0);
    }
}

void cEv011_007::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_ENEMY + 3, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY + 3, 1, 1);
    if (!Flg_ck(Sys.roomFlag, r011::FLAG_MSG_SASUKE)) {
        Flg_on(Sys.roomFlag, r011::FLAG_MSG_SASUKE);
        if (PlCtrl.pPl->getId() != LORD_SASUKE)
            Scenario->call_Msg(MSG_SASUKE, 0);
    }
}

void cEv011_008::Event_End()
{
    pEmGroupInfo->unitDispSet(UNIT_ENEMY + 4, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_ENEMY + 4, 1, 1);
    if (!Flg_ck(Sys.roomFlag, r011::FLAG_MSG_SASUKE)) {
        Flg_on(Sys.roomFlag, r011::FLAG_MSG_SASUKE);
        if (PlCtrl.pPl->getId() != LORD_SASUKE)
            Scenario->call_Msg(MSG_SASUKE, 0);
    }
}

void cEv011_009::Event_End()
{
    Flg_on(Sys.roomFlag, r011::FLAG_WIN);
}

void cEv011_00A::Event_Init()
{
    Scenario->change_StageBGM(42, 100, 80, 1);
}

void cEv011_00A::Event_End()
{
    Scenario->call_Msg(MSG_APPR_KENSHIN, 0);
}

void cEv011_00B::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

void cEv011_00C::Event_Init()
{
}

void cEv011_00C::Event_End()
{
    EmCtrl.emDrawMax = 17;
}

r011::r011()
{
}

r011::~r011()
{
}

/* The decoy and the real Kenshin are the same enemy (EM_KENSHIN): the conditions for the real one are off at first.
   Kasuga and the units that attack later are hidden. */
void r011::r_Initialize()
{
    cScrSetMdl *mdl;

    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_1, -1);
    set_StMsg(MSG_AIM, UNIT_KENSHIN);

    GENESETONLY gene[7] = { { 316, 1 }, { 331, 2 }, { 346, 3 }, { 361, 4 }, { 376, 5 }, { 391, 6 }, { 406, 7 } };
    set_Generater(7, gene);

    set_All_Event_Num(14);
    set_Event(FLAG_FRIEND_DIE_0, &evFriendDie0, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_GATE_OPEN, &evGateOpen, 2260, 2334, NULL);
    set_Event(FLAG_GATE_PASS, &evGatePass, 2260, 2334, NULL);
    set_Event(FLAG_APPR_DECOY, &evApprDecoy, 2166, 2387, NULL);
    set_Event(FLAG_DISA_DECOY, &evDisaDecoy, 2168, 2388, NULL);
    set_Event(FLAG_DISA_KASUGA, &evDisaKasuga, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_FRIEND_DIE_1, &evFriendDie1, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_FRIEND_DIE_2, &evFriendDie2, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_FRIEND_DIE_3, &evFriendDie3, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_FRIEND_DIE_4, &evFriendDie4, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DISA_KENSHIN, &evDisaKenshin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_APPR_KENSHIN, &evApprKenshin, 2170, 2389, NULL);
    set_Event(FLAG_WIN, &evWin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_DISA_KENSHIN, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_WIN, cREvt::SPFLAG_LAST_EVENT, 1);
    mdl = pScrSetWork->mdl[MDL_GATE_OPEN];
    mdl->Forced_Hide_On();
    mdl = pScrSetWork->mdl[MDL_GATE_WALL];
    mdl->Forced_Hide_On();

    CHRCHCKSETONLY deadOrAlive[9] = {
        { EM_GATE, FLAG_GATE_OPEN, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_KENSHIN, FLAG_DISA_DECOY, CHR_CHECK_ON },
        { EM_KASUGA, FLAG_DISA_KASUGA, CHR_CHECK_ON },
        { EM_FRIEND_0, FLAG_FRIEND_DIE_0, CHR_CHECK_ON },
        { EM_FRIEND_1, FLAG_FRIEND_DIE_1, CHR_CHECK_ON },
        { EM_FRIEND_2, FLAG_FRIEND_DIE_2, CHR_CHECK_ON },
        { EM_FRIEND_3, FLAG_FRIEND_DIE_3, CHR_CHECK_ON },
        { EM_FRIEND_4, FLAG_FRIEND_DIE_4, CHR_CHECK_ON },
        { EM_KENSHIN, FLAG_DISA_KENSHIN, 0 }
    };
    set_Dead_or_Alive(9, deadOrAlive);

    CHRCHCKSETONLY charaRange[2] = { { EM_KENSHIN, FLAG_APPR_DECOY, CHR_CHECK_ON }, { EM_KENSHIN, FLAG_APPR_KENSHIN, 0 } };
    set_Chara_range(2, charaRange);

    HOESETONLY hitObj[1] = { { FLAG_GATE_PASS, MDL_HIT_GATE_PASS, HIT_OBJ_NORMAL } };
    set_Hit_Obj_Event(1, hitObj);

    for (u8 i = 0; startHideUnit[i] != LIST_END; i++) {
        pEmGroupInfo->unitDispSet(startHideUnit[i], 0);
        pEmGroupInfo->unitNaviMapDispSet(startHideUnit[i], 0, 1);
    }
    pEmGroupInfo->Set_MaviWall(MDL_GATE_WALL, 1, false);
    /* The defeat of the decoy is not the end of the battle. */
    pEmGroupInfo->set_NotCallMsg(EM_KENSHIN, 1);
    set_BossDieCam(0);
    stageSeFrame = Sys.vsyncCount;
}

void r011::r_Release()
{
}

void r011::r_Move()
{
    checkMsgNaviMapEffect();
}

void r011::r_NotStopPause_Move()
{
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY) && !Flg_ck(Sys.roomFlag, ROOM_FLAG_END))
        set_StageSE();
}

void r011::set_StageSE()
{
    u32 frame = Sys.vsyncCount;

    if (frame >= stageSeFrame + 57) {
        /* min x, max x, min z, max z */
        VEC nearSquare[3] = { { 410.0f, 840.0f, 3660.0f, 4120.0f },
                              { 840.0f, 1400.0f, 3170.0f, 4020.0f },
                              { 1400.0f, 2190.0f, 2870.0f, 3466.0f } };
        VEC farSquare[5] = { { 770.0f, 1100.0f, 4020.0f, 4250.0f },
                             { 1350.0f, 1800.0f, 3466.0f, 3690.0f },
                             { 450.0f, 900.0f, 3500.0f, 3660.0f },
                             { 1030.0f, 1400.0f, 3080.0f, 3170.0f },
                             { 2190.0f, 2275.0f, 2900.0f, 3300.0f } };

        if (isInternalSquare(nearSquare[0]) || isInternalSquare(nearSquare[1]) || isInternalSquare(nearSquare[2])) {
            SndSE.seReq2D(Game.get_pRoom()->stageBankNo, SE_NEAR, 0);
            stageSeFrame = frame;
        } else if (isInternalSquare(farSquare[0]) || isInternalSquare(farSquare[1]) || isInternalSquare(farSquare[2]) ||
                   isInternalSquare(farSquare[3]) || isInternalSquare(farSquare[4])) {
            SndSE.seReq2D(Game.get_pRoom()->stageBankNo, SE_FAR, 0);
            stageSeFrame = frame;
        }
    }
}

/* Empty. */
void r011::checkMsgNaviMapEffect()
{
}

/* The special mission: Kasuga is defeated too. */
void r011::Clear_End()
{
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_KASUGA);

    if (info && (info->flag & cEmGroupInfo::EM_INFO_DEAD))
        set_SpecialMission(1);
}
