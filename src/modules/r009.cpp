/* The battle against Masamune. He attacks the headquarters first; defeated there, he rides back to his stronghold. */
#include "r009.h"
#include "cEmCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cScroll.h"
#include "cScrSet.h"
#include "cSndSE.h"
#include "em_sub.h"
#include "global.h"
#include "main.h"

/* The units and enemies that the events move. */
enum
{
    UNIT_MASAMUNE = 9,
    UNIT_ENGUN = 12, /* 12 to 19: allies; each of four defeated captains brings one unit and mostly a second one */
    UNIT_GUARD = 20, /* 20 to 22: at the stronghold */
    EM_MASAMUNE = 203,
    EM_UMA = 741 /* his horse */
};

/* The messages of the room */
enum
{
    MSG_ATTACK = 202,     /* Masamune attacks the headquarters */
    MSG_FLEE = 204,       /* he has fled */
    MSG_FLEE_1 = 205,     /* Masamune: that is enough to warm up */
    MSG_FLEE_2 = 206,     /* no text */
    MSG_RIDE = 207,       /* 207 to 211, one at random: he is escaping, after him! 207 is his own line, 210 has no English text */
    MSG_GOAL_0 = 212,     /* he has reached his stronghold */
    MSG_GOAL_1 = 213,
    MSG_GOAL_2 = 214,
    MSG_MASA_GUARD = 215, /* the enemy is strong there */
    MSG_MASA_GUARD_1 = 216,
    MSG_UMA_OTI = 217,    /* Masamune: then let us end it here */
    MSG_TRAP = 218        /* Masamune: so far everything went as he planned */
};

/* The number of messages from MSG_RIDE on. */
#define MSG_RIDE_NUM 5

/* The message about Masamune's ride comes every 30 seconds. */
#define MSG_INTERVAL 1800

#define VOICE_NUM 11

/* Frames until it comes again. */
int msgTimer;

/* A voice is heard once when the player rides through the cell of one of these positions. */
VEC voice_pos_tbl[VOICE_NUM] = {
    { 2648.0f, 0.0f, 2530.0f, 1.0f },
    { 2287.0f, 0.0f, 2318.0f, 1.0f },
    { 1137.0f, 0.0f, 2635.0f, 1.0f },
    { 1252.0f, 0.0f, 2836.0f, 1.0f },
    { 923.0f, 0.0f, 3332.0f, 1.0f },
    { 2879.0f, 0.0f, 3704.0f, 1.0f },
    { 3016.0f, 0.0f, 3304.0f, 1.0f },
    { 4317.0f, 0.0f, 3220.0f, 1.0f },
    { 4494.0f, 0.0f, 3290.0f, 1.0f },
    { 5187.0f, 0.0f, 4123.0f, 1.0f },
    { 5753.0f, 0.0f, 3325.0f, 1.0f }
};

cEv009_WIN::cEv009_WIN()
{
}

void cEv009_WIN::Event_End()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
}

cEv009_DIE_00::cEv009_DIE_00()
{
}

cEv009_DIE_01::cEv009_DIE_01()
{
}

void cEv009_DIE_00::Event_End()
{
    Flg_on(Sys.roomFlag, r009::FLAG_WIN);
    if (!Flg_ck(Sys.roomFlag, r009::FLAG_MASA_GOAL))
        Scenario->set_SpecialMission(1);
}

void cEv009_DIE_01::Event_End()
{
    Flg_on(Sys.roomFlag, r009::FLAG_WIN);
}

cEv009_PANE::cEv009_PANE()
{
}

void cEv009_PANE::Event_End()
{
    Scenario->setMissionPanel(5, 0);
}

cEv009_EVT_CK::cEv009_EVT_CK()
{
}

void cEv009_EVT_CK::Event_End()
{
    EmCtrl.emDrawMax = 16;
    if (!Flg_ck(Sys.roomFlag, r009::FLAG_UMA_OTI_DONE)) {
        if (!Flg_ck(Sys.roomFlag, r009::FLAG_MASA_RIDE)) {
            Flg_on(Sys.roomFlag, r009::FLAG_MASA_TOUJOU_02);
        } else {
            Scenario->revive_Chara_range(r009::FLAG_UMA_OTI, 1);
            Scenario->revive_Dead_or_Alive(r009::FLAG_UMA_OTI, 0);
            cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_UMA);
            info->flag |= cEmGroupInfo::EM_INFO_NO_HIT;
            info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
            if (info->em) {
                info->em->emflg |= EMFLG_NO_HIT;
                info->em->emflg &= ~EMFLG_EVENT_WAIT;
            }
            Flg_on(Sys.roomFlag, r009::FLAG_PL_AHEAD);
        }
    }
}

cEv009_UMA_OTI::cEv009_UMA_OTI()
{
}

void cEv009_UMA_OTI::Event_Init()
{
    Flg_on(Sys.roomFlag, r009::FLAG_UMA_OTI_DONE);
    Scenario->change_StageBGM(47, 100, 220, 1);
}

void cEv009_UMA_OTI::Event_End()
{
    if (Flg_ck(Sys.roomFlag, r009::FLAG_PL_AHEAD))
        EmCtrl.umaOri(EM_MASAMUNE, EM_UMA);
    Scenario->revive_Dead_or_Alive(r009::FLAG_DIE_00, 1);
    Scenario->revive_Dead_or_Alive(r009::FLAG_DIE_01, 0);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_UMA_OTI, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Flg_off(Sys.roomFlag, r009::FLAG_MASA_RIDE);
    pEmGroupInfo->Event_RootCancel_Unit(UNIT_MASAMUNE);
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_MASAMUNE);
    info->flag &= ~cEmGroupInfo::EM_INFO_NO_HIT;
    info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
    if (info->em) {
        info->em->emflg &= ~EMFLG_NO_HIT;
        info->em->emflg &= ~EMFLG_EVENT_WAIT;
    }
}

cEv009_ENGUN_00::cEv009_ENGUN_00()
{
}

cEv009_ENGUN_01::cEv009_ENGUN_01()
{
}

cEv009_ENGUN_02::cEv009_ENGUN_02()
{
}

cEv009_ENGUN_03::cEv009_ENGUN_03()
{
}

cEv009_MASA_TOUJOU_00::cEv009_MASA_TOUJOU_00()
{
}

void cEv009_MASA_TOUJOU_00::Event_End()
{
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_ATTACK, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
}

cEv009_MASA_TOUJOU_01::cEv009_MASA_TOUJOU_01()
{
}

void cEv009_MASA_TOUJOU_01::Event_Init()
{
}

cEv009_MASA_TOUJOU_02::cEv009_MASA_TOUJOU_02()
{
}

void cEv009_MASA_TOUJOU_02::Event_Init()
{
    Scenario->change_StageBGM(47, 100, 220, 1);
}

void cEv009_MASA_TOUJOU_02::Event_End()
{
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TRAP, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    pEmGroupInfo->unitDispSet(UNIT_GUARD, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 1, 1);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 2, 1);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_MASA_GUARD, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_MASA_GUARD_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_MASAMUNE);
    info->flag &= ~cEmGroupInfo::EM_INFO_NO_HIT;
    info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
    if (info->em) {
        info->em->emflg &= ~EMFLG_NO_HIT;
        info->em->emflg &= ~EMFLG_EVENT_WAIT;
    }
}

void cEv009_MASA_TOUJOU_02::Event_FinalEnd()
{
    Flg_on(Sys.roomFlag, r009::FLAG_MASA_GUARD);
}

cEv009_DOOR::cEv009_DOOR()
{
}

void cEv009_DOOR::Event_Init()
{
    Scenario->fadeout_StageBGM(240);
}

void cEv009_DOOR::Event_End()
{
    Scenario->change_StageBGM(20, 1, 20, 0);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FLEE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FLEE_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FLEE_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
    pEmGroupInfo->groupRevival(EM_MASAMUNE);
    pEmGroupInfo->setNaviMapEffect(UNIT_MASAMUNE, cEmGroupInfo::NAVI_EFFECT_BLINK);
    EmCtrl.umaRide(EM_MASAMUNE, EM_UMA);
    Scenario->revive_Chara_range(r009::FLAG_MASA_TOUJOU_00, 0); /* does nothing: no character starts this event */
    Scenario->revive_Dead_or_Alive(r009::FLAG_DOOR, 0);
    pEmGroupInfo->unitDispSet(0, 1);
    pEmGroupInfo->unitDispSet(1, 1);
    pEmGroupInfo->unitDispSet(2, 1);
    pEmGroupInfo->unitDispSet(3, 1);
    pEmGroupInfo->unitDispSet(4, 1);
    pEmGroupInfo->unitDispSet(5, 1);
    pEmGroupInfo->unitDispSet(6, 1);
    pEmGroupInfo->unitDispSet(7, 1);
    pEmGroupInfo->unitDispSet(8, 1);
    pEmGroupInfo->unitDispSet(10, 1);
    pEmGroupInfo->unitDispSet(11, 1);
    pEmGroupInfo->Event_RootStart_Unit(UNIT_MASAMUNE, 1, cEmGroupInfo::ROOT_KEEP_WAY, 2.0f);
    pEmGroupInfo->setOkRange(UNIT_MASAMUNE, 30.0f);
    pEmGroupInfo->set_EmInfo_KeyFlag_uniq(EM_MASAMUNE, cEmGroupInfo::KEY_BUSYOU, 0);
    pScrSetWork->mdl[r009::MDL_DOOR]->Forced_Hide_On();
    pScrSetWork->mdl[r009::MDL_DOOR_WALL]->Forced_Hide_On();
    pScrSetWork->mdl[r009::MDL_DOOR_OPEN]->Forced_Hide_Off();
    msgTimer = MSG_INTERVAL;
    Flg_on(Sys.roomFlag, r009::FLAG_MASA_RIDE);
    Scenario->set_BossDieCam(1);
    pEmGroupInfo->setAtkTblNo(EM_MASAMUNE, 1);
    pEmGroupInfo->set_NotCallMsg(EM_MASAMUNE, 0);
    Scenario->call_GateOpMsg(0);
    cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_UMA);
    if (info->em)
        info->em->setDmCnt(180);
}

void cEv009_DOOR::Event_FinalEnd()
{
    pEmGroupInfo->Set_MaviWall(r009::MDL_DOOR_WALL, 0, true);
}

void cEv009_ENGUN_00::Event_Init()
{
    Flg_on(Sys.roomFlag, r009::FLAG_ENGUN_00);
    Scenario->call_EngunToutyaku();
}

void cEv009_ENGUN_01::Event_Init()
{
    Flg_on(Sys.roomFlag, r009::FLAG_ENGUN_01);
    Scenario->call_EngunToutyaku();
}

void cEv009_ENGUN_02::Event_Init()
{
    Flg_on(Sys.roomFlag, r009::FLAG_ENGUN_02);
    Scenario->call_EngunToutyaku();
}

void cEv009_ENGUN_03::Event_Init()
{
    Flg_on(Sys.roomFlag, r009::FLAG_ENGUN_03);
    Scenario->call_EngunToutyaku();
}

r009::r009()
{
}

r009::~r009()
{
}

/* The event of Masamune's appearance starts at once. Of the conditions for his defeat only FLAG_DOOR, the first one, is
   on; the others, and FLAG_UMA_OTI for coming near him on his horse, follow later (revive_...). */
void r009::r_Initialize()
{
    set_All_Event_Num(14);
    set_Event(FLAG_EVT_ENGUN_00, &evEngun00, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_ENGUN_01, &evEngun01, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_ENGUN_02, &evEngun02, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_ENGUN_03, &evEngun03, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_MASA_TOUJOU_00, &evMasaToujou00, 2118, 2364, NULL);
    set_Event(FLAG_MASA_TOUJOU_01, &evMasaToujou01, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_MASA_TOUJOU_02, &evMasaToujou02, 2122, 2366, NULL);
    set_Event(FLAG_DOOR, &evDoor, 2218, 2311, NULL);
    set_Event(FLAG_UMA_OTI, &evUmaOti, 2120, 2365, NULL);
    set_Event(FLAG_DIE_00, &evDie00, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_DIE_01, &evDie01, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_WIN, &evWin, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_PANE, &evPane, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Event(FLAG_EVT_CK, &evEvtCk, cREvt::EVT_NONE, cREvt::EVT_NONE, NULL);
    set_Evt_Spflag(FLAG_DIE_00, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_DIE_01, cREvt::SPFLAG_LAST_EVENT, 1);
    set_Evt_Spflag(FLAG_WIN, cREvt::SPFLAG_LAST_EVENT, 1);

    CHRCHCKSETONLY charaRange[1] = { { EM_UMA, FLAG_UMA_OTI, CHR_CHECK_ON | CHR_CHECK_HIT } };
    set_Chara_range(1, charaRange);
    Scenario->revive_Chara_range(FLAG_UMA_OTI, 0);

    GENESETONLY gene[3] = { { 304, 1 }, { 319, 2 }, { 334, 3 } };
    set_Generater(3, gene);

    CHRCHCKSETONLY deadOrAlive[8] = {
        { 57, FLAG_EVT_ENGUN_00, CHR_CHECK_ON },
        { 99, FLAG_EVT_ENGUN_01, CHR_CHECK_ON },
        { 151, FLAG_EVT_ENGUN_02, CHR_CHECK_ON },
        { 177, FLAG_EVT_ENGUN_03, CHR_CHECK_ON },
        { EM_MASAMUNE, FLAG_DOOR, CHR_CHECK_ON | CHR_CHECK_KEY },
        { EM_UMA, FLAG_UMA_OTI, CHR_CHECK_ON },
        { EM_MASAMUNE, FLAG_DIE_00, CHR_CHECK_ON },
        { EM_MASAMUNE, FLAG_DIE_01, CHR_CHECK_ON }
    };
    set_Dead_or_Alive(8, deadOrAlive);

    HOESETONLY hitObj[2] = { { FLAG_PANE, MDL_HIT_PANE, HIT_OBJ_ONCE }, { FLAG_EVT_CK, MDL_HIT_EVT_CK, HIT_OBJ_ONCE } };
    set_Hit_Obj_Event(2, hitObj);
    Scenario->revive_Dead_or_Alive(FLAG_DOOR, 1);
    Scenario->revive_Dead_or_Alive(FLAG_DIE_00, 0);
    Scenario->revive_Dead_or_Alive(FLAG_DIE_01, 0);

    ROOTMOVEONLY rootMove[1] = { { UNIT_MASAMUNE, 1, 0 } };
    set_Root_Move(1, rootMove);

    pScrSetWork->mdl[MDL_DOOR_WALL]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_DOOR_OPEN]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(MDL_DOOR_WALL, 1, false);
    Flg_on(Sys.roomFlag, FLAG_MASA_TOUJOU_00);
    /* His first defeat is not the end of the battle. */
    pEmGroupInfo->set_NotCallMsg(EM_MASAMUNE, 1);
    set_BossDieCam(0);
}

void r009::r_Release()
{
}

/* Masamune's ride and his arrival; the voices that the player hears when he rides past; four times reinforcements. */
void r009::r_Move()
{
    gameFrame = Game.get_pRoom()->gameFrameCnt;
    if (Flg_ck(Sys.roomFlag, FLAG_MASA_RIDE)) {
        if (--msgTimer <= 0) {
            msgTimer = MSG_INTERVAL;
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_FLEE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Scenario->call_Msg(MSG_RIDE, MSG_RIDE_NUM);
        }
        if (get_Root_Move_flag(UNIT_MASAMUNE) == cEmGroupInfo::UNIT_ARRIVED)
            Flg_on(Sys.roomFlag, FLAG_MASA_GOAL);
        if (!Flg_ck(Sys.roomFlag, FLAG_UMA_OTI) && get_Root_Move_flag(UNIT_MASAMUNE) == cEmGroupInfo::UNIT_ARRIVED) {
            Flg_on(Sys.roomFlag, FLAG_MASA_GOAL);
            Flg_off(Sys.roomFlag, FLAG_MASA_RIDE);
            if (!Flg_ck(Sys.roomFlag, FLAG_PL_AHEAD)) {
                cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_MASAMUNE);
                info->flag |= cEmGroupInfo::EM_INFO_NO_HIT;
                info->flag |= cEmGroupInfo::EM_INFO_EVENT_WAIT;
                if (info->em) {
                    info->em->emflg |= EMFLG_NO_HIT;
                    info->em->emflg |= EMFLG_EVENT_WAIT;
                }
                EmCtrl.umaOri(EM_MASAMUNE, EM_UMA);
                VEC pos = { 5744.0f, 260.0f, 2925.0f, 1.0f };
                pos[1] = GetPosY(pos, ATARI_GROUND);
                pEmGroupInfo->Unit_warp_Unit(UNIT_MASAMUNE, pos);
                Scenario->revive_Dead_or_Alive(FLAG_DIE_01, 1);
                Scenario->revive_Dead_or_Alive(FLAG_DIE_00, 0);
                Scenario->call_Msg(MSG_GOAL_0, 1);
                Scenario->call_Msg(MSG_GOAL_1, 1);
                Scenario->call_Msg(MSG_GOAL_2, 1);
                Scenario->revive_Dead_or_Alive(FLAG_UMA_OTI, 0);
            } else {
                cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_MASAMUNE);
                info->flag |= cEmGroupInfo::EM_INFO_EVENT_WAIT;
                if (info->em)
                    info->em->emflg |= EMFLG_EVENT_WAIT;
            }
        }
    }
    if (PlCtrl.pPl->plFlag & PLFLG_UMA) {
        int blockNo = EmCtrl.getBlockNo(PlCtrl.pPl->getWMat2()[3]);
        for (int i = 0; i < VOICE_NUM; i++) {
            if (!Flg_ck(Sys.roomFlag, FLAG_VOICE + i) && blockNo == EmCtrl.getBlockNo(voice_pos_tbl[i])) {
                SndSE.seReq2D(Game.get_pRoom()->get_stageBankNo(), GameRnd() & 1, 0);
                Flg_on(Sys.roomFlag, FLAG_VOICE + i);
            }
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN_00)) {
        if (MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
            pEmGroupInfo->unitDispSet(UNIT_ENGUN, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN, 1, 1);
            /* the second unit comes with a chance of 200 in 256 */
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(UNIT_ENGUN + 1, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 1, 1, 1);
            }
            Flg_off(Sys.roomFlag, FLAG_ENGUN_00);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN_01)) {
        if (MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
            pEmGroupInfo->unitDispSet(UNIT_ENGUN + 2, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 2, 1, 1);
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(UNIT_ENGUN + 3, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 3, 1, 1);
            }
            Flg_off(Sys.roomFlag, FLAG_ENGUN_01);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN_02)) {
        if (MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
            pEmGroupInfo->unitDispSet(UNIT_ENGUN + 4, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 4, 1, 1);
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(UNIT_ENGUN + 5, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 5, 1, 1);
            }
            Flg_off(Sys.roomFlag, FLAG_ENGUN_02);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN_03)) {
        if (MSG_BEGUN(MSG_ENGUN_TOUTYAKU)) {
            pEmGroupInfo->unitDispSet(UNIT_ENGUN + 6, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 6, 1, 1);
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(UNIT_ENGUN + 7, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_ENGUN + 7, 1, 1);
            }
            Flg_off(Sys.roomFlag, FLAG_ENGUN_03);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MASA_GUARD)) {
        if (MSG_BEGUN(MSG_MASA_GUARD)) {
            pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 1, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_GUARD + 2, 1, 1);
            Flg_off(Sys.roomFlag, FLAG_MASA_GUARD);
        }
    }
}

/* Called every frame for each effect that the room starts again and again (SEF_TIMER_TOP). Every 690 frames its own
   countdown (frame) begins at a random number; 1 is returned when it ends, and the effect flashes. */
int r009::room_TimeEffect(u32 no, u32 &frame)
{
    u32 time = gameFrame;

    /* three groups flash in turn, a third of the cycle apart */
    if (no & 0x200) {
        time = 230;
        time += gameFrame;
    }
    if (no & 0x400) {
        time = 460;
        time += gameFrame;
    }
    if (time % 690 == 0)
        frame = GameRnd() + 10;
    int flash = frame == 1;
    if (frame)
        frame--;
    return flash;
}

void r009::StartEvt_Init()
{
}

void r009::StartEvt_End()
{
    pEmGroupInfo->unitDispSet(0, 0);
    pEmGroupInfo->unitDispSet(1, 0);
    pEmGroupInfo->unitDispSet(2, 0);
    pEmGroupInfo->unitDispSet(3, 0);
    pEmGroupInfo->unitDispSet(4, 0);
    pEmGroupInfo->unitDispSet(5, 0);
    pEmGroupInfo->unitDispSet(6, 0);
    pEmGroupInfo->unitDispSet(7, 0);
    pEmGroupInfo->unitDispSet(8, 0);
    pEmGroupInfo->unitDispSet(10, 0);
    pEmGroupInfo->unitDispSet(11, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENGUN, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENGUN + 1, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENGUN + 2, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENGUN + 3, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENGUN + 4, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENGUN + 5, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENGUN + 6, 0);
    pEmGroupInfo->unitDispSet(UNIT_ENGUN + 7, 0);
    pEmGroupInfo->unitDispSet(UNIT_GUARD, 0);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 1, 0);
    pEmGroupInfo->unitDispSet(UNIT_GUARD + 2, 0);
}
