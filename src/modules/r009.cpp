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
    EM_MASAMUNE = 203,
    EM_UMA = 741 /* his horse */
};

enum
{
    MSG_MASA_GUARD = 215,
    MSG_ENGUN = 499,
    MSG_INTERVAL = 1800,
    VOICE_NUM = 11
};

/* Until the message about Masamune's ride comes again. */
int msgTimer;

/* Places where the player calls out when he passes. */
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
    if (!Flg_ck(Sys.roomFlag, r009::FLAG_UMA_OTI_END)) {
        if (!Flg_ck(Sys.roomFlag, r009::FLAG_MASA_RIDE)) {
            Flg_on(Sys.roomFlag, r009::FLAG_MASA_TOUJOU_02);
        } else {
            Scenario->revive_Chara_range(8, 1);
            Scenario->revive_Dead_or_Alive(8, 0);
            cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_UMA);
            info->flag |= cEmGroupInfo::EM_INFO_NO_HIT;
            info->flag &= ~cEmGroupInfo::EM_INFO_EVENT_WAIT;
            if (info->em) {
                info->em->emflg |= EMFLG_NO_HIT;
                info->em->emflg &= ~EMFLG_EVENT_WAIT;
            }
            Flg_on(Sys.roomFlag, r009::FLAG_UMA_WAIT);
        }
    }
}

cEv009_UMA_OTI::cEv009_UMA_OTI()
{
}

void cEv009_UMA_OTI::Event_Init()
{
    Flg_on(Sys.roomFlag, r009::FLAG_UMA_OTI_END);
    Scenario->change_StageBGM(47, 100, 220, 1);
}

void cEv009_UMA_OTI::Event_End()
{
    if (Flg_ck(Sys.roomFlag, r009::FLAG_UMA_WAIT))
        EmCtrl.umaOri(EM_MASAMUNE, EM_UMA);
    Scenario->revive_Dead_or_Alive(9, 1);
    Scenario->revive_Dead_or_Alive(10, 0);
    Game.get_pRoom()->get_pCockpit()->sendMsg(217, 0xffff, 0xffff);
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
    Game.get_pRoom()->get_pCockpit()->sendMsg(202, 0xffff, 0xffff);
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
    Game.get_pRoom()->get_pCockpit()->sendMsg(218, 0xffff, 0xffff);
    pEmGroupInfo->unitDispSet(20, 1);
    pEmGroupInfo->unitDispSet(21, 1);
    pEmGroupInfo->unitDispSet(22, 1);
    Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_MASA_GUARD, 0xffff, 0xffff);
    Game.get_pRoom()->get_pCockpit()->sendMsg(216, 0xffff, 0xffff);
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
    Game.get_pRoom()->get_pCockpit()->sendMsg(204, 0xffff, 0xffff);
    Game.get_pRoom()->get_pCockpit()->sendMsg(205, 0xffff, 0xffff);
    Game.get_pRoom()->get_pCockpit()->sendMsg(206, 0xffff, 0xffff);
    pEmGroupInfo->groupRevival(EM_MASAMUNE);
    pEmGroupInfo->setNaviMapEffect(UNIT_MASAMUNE, 0);
    EmCtrl.umaRide(EM_MASAMUNE, EM_UMA);
    Scenario->revive_Chara_range(4, 0);
    Scenario->revive_Dead_or_Alive(7, 0);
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
    pEmGroupInfo->Event_RootStart_Unit(UNIT_MASAMUNE, 1, 1, 2.0f);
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
    pEmGroupInfo->Set_MaviWall(2, 0, true);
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

void r009::r_Initialize()
{
    set_All_Event_Num(14);
    set_Event(0, &evEngun00, 0xffffffff, 0xffffffff, NULL);
    set_Event(1, &evEngun01, 0xffffffff, 0xffffffff, NULL);
    set_Event(2, &evEngun02, 0xffffffff, 0xffffffff, NULL);
    set_Event(3, &evEngun03, 0xffffffff, 0xffffffff, NULL);
    set_Event(4, &evMasaToujou00, 2118, 2364, NULL);
    set_Event(5, &evMasaToujou01, 0xffffffff, 0xffffffff, NULL);
    set_Event(6, &evMasaToujou02, 2122, 2366, NULL);
    set_Event(7, &evDoor, 2218, 2311, NULL);
    set_Event(8, &evUmaOti, 2120, 2365, NULL);
    set_Event(9, &evDie00, 0xffffffff, 0xffffffff, NULL);
    set_Event(10, &evDie01, 0xffffffff, 0xffffffff, NULL);
    set_Event(11, &evWin, 0xffffffff, 0xffffffff, NULL);
    set_Event(12, &evPane, 0xffffffff, 0xffffffff, NULL);
    set_Event(13, &evEvtCk, 0xffffffff, 0xffffffff, NULL);
    set_Evt_Spflag(9, 1, 1);
    set_Evt_Spflag(10, 1, 1);
    set_Evt_Spflag(11, 1, 1);

    CHRCHCKSETONLY charaRange[1] = { { EM_UMA, 8, 9 } };
    set_Chara_range(1, charaRange);
    Scenario->revive_Chara_range(8, 0);

    GENESETONLY gene[3] = { { 304, 1 }, { 319, 2 }, { 334, 3 } };
    set_Generater(3, gene);

    CHRCHCKSETONLY deadOrAlive[8] = {
        { 57, 0, 1 }, { 99, 1, 1 }, { 151, 2, 1 }, { 177, 3, 1 }, { EM_MASAMUNE, 7, 3 }, { EM_UMA, 8, 1 }, { EM_MASAMUNE, 9, 1 },
        { EM_MASAMUNE, 10, 1 }
    };
    set_Dead_or_Alive(8, deadOrAlive);

    HOESETONLY hitObj[2] = { { 12, 3, 1 }, { 13, 4, 1 } };
    set_Hit_Obj_Event(2, hitObj);
    Scenario->revive_Dead_or_Alive(7, 1);
    Scenario->revive_Dead_or_Alive(9, 0);
    Scenario->revive_Dead_or_Alive(10, 0);

    ROOTMOVEONLY rootMove[1] = { { UNIT_MASAMUNE, 1, 0 } };
    set_Root_Move(1, rootMove);

    pScrSetWork->mdl[MDL_DOOR_WALL]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_DOOR_OPEN]->Forced_Hide_On();
    pEmGroupInfo->Set_MaviWall(2, 1, false);
    Flg_on(Sys.roomFlag, FLAG_MASA_TOUJOU_00);
    pEmGroupInfo->set_NotCallMsg(EM_MASAMUNE, 1);
    set_BossDieCam(0);
}

void r009::r_Release()
{
}

void r009::r_Move()
{
    gameFrame = Game.get_pRoom()->gameFrameCnt;
    if (Flg_ck(Sys.roomFlag, FLAG_MASA_RIDE)) {
        if (--msgTimer <= 0) {
            msgTimer = MSG_INTERVAL;
            Game.get_pRoom()->get_pCockpit()->sendMsg(204, 0xffff, 0xffff);
            Scenario->call_Msg(207, 5);
        }
        if (get_Root_Move_flag(UNIT_MASAMUNE) == cEmGroupInfo::UNIT_ARRIVED)
            Flg_on(Sys.roomFlag, FLAG_MASA_GOAL);
        if (!Flg_ck(Sys.roomFlag, FLAG_UMA_OTI) && get_Root_Move_flag(UNIT_MASAMUNE) == cEmGroupInfo::UNIT_ARRIVED) {
            Flg_on(Sys.roomFlag, FLAG_MASA_GOAL);
            Flg_off(Sys.roomFlag, FLAG_MASA_RIDE);
            if (!Flg_ck(Sys.roomFlag, FLAG_UMA_WAIT)) {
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
                Scenario->revive_Dead_or_Alive(10, 1);
                Scenario->revive_Dead_or_Alive(9, 0);
                Scenario->call_Msg(212, 1);
                Scenario->call_Msg(213, 1);
                Scenario->call_Msg(214, 1);
                Scenario->revive_Dead_or_Alive(8, 0);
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
        if (Game.get_pRoom()->get_pCockpit()->isMsgPlay(MSG_ENGUN) || !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN)) {
            pEmGroupInfo->unitDispSet(12, 1);
            pEmGroupInfo->unitNaviMapDispSet(12, 1, 1);
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(13, 1);
                pEmGroupInfo->unitNaviMapDispSet(13, 1, 1);
            }
            Flg_off(Sys.roomFlag, FLAG_ENGUN_00);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN_01)) {
        if (Game.get_pRoom()->get_pCockpit()->isMsgPlay(MSG_ENGUN) || !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN)) {
            pEmGroupInfo->unitDispSet(14, 1);
            pEmGroupInfo->unitNaviMapDispSet(14, 1, 1);
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(15, 1);
                pEmGroupInfo->unitNaviMapDispSet(15, 1, 1);
            }
            Flg_off(Sys.roomFlag, FLAG_ENGUN_01);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN_02)) {
        if (Game.get_pRoom()->get_pCockpit()->isMsgPlay(MSG_ENGUN) || !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN)) {
            pEmGroupInfo->unitDispSet(16, 1);
            pEmGroupInfo->unitNaviMapDispSet(16, 1, 1);
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(17, 1);
                pEmGroupInfo->unitNaviMapDispSet(17, 1, 1);
            }
            Flg_off(Sys.roomFlag, FLAG_ENGUN_02);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_ENGUN_03)) {
        if (Game.get_pRoom()->get_pCockpit()->isMsgPlay(MSG_ENGUN) || !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN)) {
            pEmGroupInfo->unitDispSet(18, 1);
            pEmGroupInfo->unitNaviMapDispSet(18, 1, 1);
            if (GameRnd() < 200) {
                pEmGroupInfo->unitDispSet(19, 1);
                pEmGroupInfo->unitNaviMapDispSet(19, 1, 1);
            }
            Flg_off(Sys.roomFlag, FLAG_ENGUN_03);
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_MASA_GUARD)) {
        if (Game.get_pRoom()->get_pCockpit()->isMsgPlay(MSG_MASA_GUARD) || !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_MASA_GUARD)) {
            pEmGroupInfo->unitNaviMapDispSet(20, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(21, 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(22, 1, 1);
            Flg_off(Sys.roomFlag, FLAG_MASA_GUARD);
        }
    }
}

int r009::room_TimeEffect(u32 no, u32 &frame)
{
    u32 time = gameFrame;

    /* three groups take turns, a third of the time apart.
       FAKE: the sum in two steps; in one expression (gameFrame + 230) the compiler makes a conditional move of it, the game has a branch */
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
    pEmGroupInfo->unitDispSet(12, 0);
    pEmGroupInfo->unitDispSet(13, 0);
    pEmGroupInfo->unitDispSet(14, 0);
    pEmGroupInfo->unitDispSet(15, 0);
    pEmGroupInfo->unitDispSet(16, 0);
    pEmGroupInfo->unitDispSet(17, 0);
    pEmGroupInfo->unitDispSet(18, 0);
    pEmGroupInfo->unitDispSet(19, 0);
    pEmGroupInfo->unitDispSet(20, 0);
    pEmGroupInfo->unitDispSet(21, 0);
    pEmGroupInfo->unitDispSet(22, 0);
}
