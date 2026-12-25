#include "r010.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cScroll.h"
#include "cScrSet.h"
#include "cVoice.h"
#include "global.h"

/* The effects of the room. */
enum
{
    EFF_DOOR_BREAK = 293,
    EFF_START = 646
};

/* The voice that is heard from time to time. */
enum
{
    VOICE_CHARA = 24,
    VOICE_NO = 164,
    VOICE_NUM = 3
};

/* The enemies hit the doors again after so many frames. */
#define DOOR_BREAK_INTERVAL 600
#define VOICE_INTERVAL 1200

/* How long the battle runs. */
int Stage_timer;
/* What is hit of the two doors. */
SET_YARARE *pMon[r010::DOOR_NUM];

cEv010_END::cEv010_END()
{
}

void cEv010_END::Event_Init()
{
    Flg_on(Sys.roomFlag, ROOM_FLAG_LOSE);
}

void cEv010_END::Event_End()
{
}

r010::r010()
{
}

r010::~r010()
{
}

void r010::r_Initialize()
{
    set_All_Event_Num(1);
    set_Event(FLAG_END, &evEnd, 2164, 2333, NULL);

    GENESETONLY gene[4] = { { 63, 1 }, { 70, 2 }, { 81, 3 }, { 92, 4 } };
    set_Generater(4, gene);

    ROOTMOVEONLY rootMove[20] = {
        { 12, 1, 0 }, { 27, 4, 0 }, { 17, 2, 0 }, { 22, 3, 0 },
        { 13, 1, 0 }, { 28, 4, 0 }, { 18, 2, 0 }, { 23, 3, 0 },
        { 14, 1, 0 }, { 29, 4, 0 }, { 19, 2, 0 }, { 24, 3, 0 },
        { 15, 1, 0 }, { 30, 4, 0 }, { 20, 2, 0 }, { 25, 3, 0 },
        { 16, 1, 0 }, { 31, 4, 0 }, { 21, 2, 0 }, { 26, 3, 0 }
    };
    set_Root_Move(20, rootMove);

    doorPos[0][0] = 684.0f;
    doorPos[0][1] = 150.0f;
    doorPos[0][2] = 1100.0f;
    doorPos[0][3] = 1.0f;
    pMon[0] = EmCtrl.crateSetYarare(50, 4);
    pMon[0]->createYarareAtWork(20.0f, 684.0f, 150.0f, 1100.0f);
    doorPos[1][0] = 684.0f;
    doorPos[1][1] = 150.0f;
    doorPos[1][2] = 1500.0f;
    doorPos[1][3] = 1.0f;
    pMon[1] = EmCtrl.crateSetYarare(50, 4);
    pMon[1]->createYarareAtWork(20.0f, 686.0f, 150.0f, 1499.0f);
    doorHp = 100;
    pEmGroupInfo->Set_MaviGoal(0, doorPos[0], 1);
    pEmGroupInfo->Set_MaviGoal(1, doorPos[1], 1);
    pScrSetWork->mdl[MDL_DOOR_0 + MDL_DOOR_CRACKED]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_DOOR_1 + MDL_DOOR_CRACKED]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_DOOR_0 + MDL_DOOR_BROKEN]->Forced_Hide_On();
    pScrSetWork->mdl[MDL_DOOR_1 + MDL_DOOR_BROKEN]->Forced_Hide_On();
    doorState[0] = 0;
    doorState[1] = 0;
    VEC pos;
    pos[0] = 687.0f;
    pos[1] = 155.0f;
    pos[2] = 1500.0f;
    pos[3] = 1.0f;
    effect_sys.emi_set(EFF_START, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
    set_StMsg(200, -1);
    set_StMsg(201, -1);
    timer = 0;
    voiceNo = 0;
}

void r010::r_Release()
{
}

/* The more units stand before a door, the faster it breaks. */
void r010::door_break_ck()
{
    VEC unused; /* not used */

    if (Flg_ck(Sys.stopFlag, STOP_ENEMY))
        return;
    for (int i = 0; i < DOOR_NUM; i++) {
        if (Game.get_pRoom()->get_gameFrameCnt() % DOOR_BREAK_INTERVAL == 0) {
            int num = 0;
            if (i == 0) {
                if (pEmGroupInfo->get_old_NaviDisp(22))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(23))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(24))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(25))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(26))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(27))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(28))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(29))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(30))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(31))
                    num++;
            } else {
                if (pEmGroupInfo->get_old_NaviDisp(12))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(13))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(14))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(15))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(16))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(17))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(18))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(19))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(20))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(21))
                    num++;
            }
            pMon[i]->hit = 1;
            pMon[i]->damage = 1.0f;
            pMon[i]->atk.flag |= ATK_CK_WORK::ATK_FLAG_SET_YARARE_EM;
            if (pMon[i]->hit) {
                doorHp -= num;
                if (doorHp <= 0) {
                    doorHp = 0;
                    pScrSetWork->mdl[MDL_DOOR_0]->Forced_Hide_On();
                    pScrSetWork->mdl[MDL_DOOR_0 + MDL_DOOR_CRACKED]->Forced_Hide_On();
                    pScrSetWork->mdl[MDL_DOOR_0 + MDL_DOOR_BROKEN]->Forced_Hide_Off();
                    pScrSetWork->mdl[MDL_DOOR_1]->Forced_Hide_On();
                    pScrSetWork->mdl[MDL_DOOR_1 + MDL_DOOR_CRACKED]->Forced_Hide_On();
                    pScrSetWork->mdl[MDL_DOOR_1 + MDL_DOOR_BROKEN]->Forced_Hide_Off();
                    Flg_on(Sys.roomFlag, FLAG_END);
                    return;
                }
                if (pMon[i]->hp && (pMon[i]->atk.flag & ATK_CK_WORK::ATK_FLAG_SET_YARARE_EM)) {
                    pMon[i]->wait = 30;
                    pMon[i]->hit = 0;
                    pMon[i]->hp -= num;
                    if (pMon[i]->hp <= 0)
                        pMon[i]->hp = 0;
                    switch (doorState[i]) {
                    case 0:
                        if (pMon[i]->hp < 37) {
                            pScrSetWork->mdl[i * MDL_DOOR_NUM + MDL_DOOR]->Forced_Hide_On();
                            pScrSetWork->mdl[i * MDL_DOOR_NUM + MDL_DOOR_CRACKED]->Forced_Hide_Off();
                            effect_sys.emi_set(EFF_DOOR_BREAK, pScrSetWork->mdl[i * MDL_DOOR_NUM]->pos, pScrSetWork->mdl[i * MDL_DOOR_NUM]->ang, NULL, NULL, 0,
                                cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                            if (Flg_ck(Sys.roomFlag, FLAG_DOOR_HIT)) {
                                Game.get_pRoom()->get_pCockpit()->sendMsg(202, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Game.get_pRoom()->get_pCockpit()->sendMsg(203, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Flg_on(Sys.roomFlag, FLAG_DOOR_HIT);
                            }
                            doorState[i]++;
                        }
                        break;
                    case 1:
                        if (pMon[i]->hp < 25) {
                            if (Flg_ck(Sys.roomFlag, FLAG_DOOR_HALF)) {
                                Game.get_pRoom()->get_pCockpit()->sendMsg(204, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Flg_on(Sys.roomFlag, FLAG_DOOR_HALF);
                            }
                            doorState[i]++;
                        }
                        break;
                    case 2:
                        if (pMon[i]->hp < 12) {
                            pScrSetWork->mdl[i * MDL_DOOR_NUM + MDL_DOOR_CRACKED]->Forced_Hide_On();
                            pScrSetWork->mdl[i * MDL_DOOR_NUM + MDL_DOOR_BROKEN]->Forced_Hide_Off();
                            effect_sys.emi_set(EFF_DOOR_BREAK, pScrSetWork->mdl[i * MDL_DOOR_NUM]->pos, pScrSetWork->mdl[i * MDL_DOOR_NUM]->ang, NULL, NULL, 0,
                                cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                            if (!Flg_ck(Sys.roomFlag, FLAG_DOOR_BROKEN)) {
                                Game.get_pRoom()->get_pCockpit()->sendMsg(205, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Game.get_pRoom()->get_pCockpit()->sendMsg(206, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Flg_on(Sys.roomFlag, FLAG_DOOR_BROKEN);
                            }
                            doorState[i]++;
                        }
                        break;
                    case 3:
                        if (pMon[i]->hp < 5) {
                            if (Flg_ck(Sys.roomFlag, FLAG_DOOR_LAST)) {
                                Game.get_pRoom()->get_pCockpit()->sendMsg(207, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Game.get_pRoom()->get_pCockpit()->sendMsg(208, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Game.get_pRoom()->get_pCockpit()->sendMsg(209, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Flg_on(Sys.roomFlag, FLAG_DOOR_LAST);
                            }
                            doorState[i]++;
                        }
                        break;
                    }
                }
            }
        }
    }
}

void r010::r_Move()
{
    if (!Flg_ck(Sys.roomFlag, FLAG_BGM) && Flg_ck(Sys.roomFlag, FLAG_DOOR_BROKEN) && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(203)) {
        Scenario->change_StageBGM(37, 60, 70, 1);
        Flg_on(Sys.roomFlag, FLAG_BGM);
    }
    if (!Flg_ck(Sys.stopFlag, STOP_ENEMY))
        timer++;
    if (!Flg_ck(Sys.roomFlag, FLAG_PANEL) && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(201)) {
        Scenario->setMissionPanel(10, 0);
        Flg_on(Sys.roomFlag, FLAG_PANEL);
    }
    door_break_ck();
    if (!Flg_ck(Sys.stopFlag, STOP_ENEMY)) {
        Stage_timer++;
        if (Stage_timer == 3600)
            Game.get_pRoom()->get_pCockpit()->sendMsg(210, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        if (Stage_timer == TIME_LAST_MINUTE)
            Game.get_pRoom()->get_pCockpit()->sendMsg(211, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        if (Stage_timer == 1200) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(214, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 0);
        }
        if (Stage_timer == 2400) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(215, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 1);
        }
        if (Stage_timer == 3600) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(215, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 2);
        }
        if (Stage_timer == 4800) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(215, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 3);
        }
        if (Stage_timer == 6000) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(215, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 4);
        }
        if (Stage_timer == 7800) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(215, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 5);
        }
        if (Stage_timer == 9600) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(215, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 6);
        }
        if (Stage_timer == 11400) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(215, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 7);
        }
        if (Stage_timer == TIME_LAST_MINUTE)
            Game.get_pRoom()->get_pCockpit()->get_EventTimer()->setTimer(60.0f);
        if (Stage_timer % VOICE_INTERVAL == 0) {
            Voice.playVoice(VOICE_CHARA, VOICE_NO + voiceNo, 1, 100);
            voiceNo++;
            voiceNo = voiceNo < 0 ? VOICE_NUM - 1 : voiceNo > VOICE_NUM - 1 ? 0 : voiceNo;
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 0)) {
        if (MSG_BEGUN(214)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 0);
            pEmGroupInfo->Event_RootStart_uniq(142, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(168, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(17, 1);
            pEmGroupInfo->unitNaviMapDispSet(17, 1, 1);
            pEmGroupInfo->setNaviMapEffect(17, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(22, 1);
            pEmGroupInfo->unitNaviMapDispSet(22, 1, 1);
            pEmGroupInfo->setNaviMapEffect(22, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 1)) {
        if (MSG_BEGUN(215)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 1);
            pEmGroupInfo->Event_RootStart_uniq(121, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(198, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(13, 1);
            pEmGroupInfo->unitNaviMapDispSet(13, 1, 1);
            pEmGroupInfo->setNaviMapEffect(13, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(28, 1);
            pEmGroupInfo->unitNaviMapDispSet(28, 1, 1);
            pEmGroupInfo->setNaviMapEffect(28, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 2)) {
        if (MSG_BEGUN(215)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 2);
            pEmGroupInfo->Event_RootStart_uniq(148, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(173, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(18, 1);
            pEmGroupInfo->unitNaviMapDispSet(18, 1, 1);
            pEmGroupInfo->setNaviMapEffect(18, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(23, 1);
            pEmGroupInfo->unitNaviMapDispSet(23, 1, 1);
            pEmGroupInfo->setNaviMapEffect(23, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 3)) {
        if (MSG_BEGUN(215)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 3);
            pEmGroupInfo->Event_RootStart_uniq(126, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(203, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(14, 1);
            pEmGroupInfo->unitNaviMapDispSet(14, 1, 1);
            pEmGroupInfo->setNaviMapEffect(14, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(29, 1);
            pEmGroupInfo->unitNaviMapDispSet(29, 1, 1);
            pEmGroupInfo->setNaviMapEffect(29, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 4)) {
        if (MSG_BEGUN(215)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 4);
            pEmGroupInfo->Event_RootStart_uniq(153, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(178, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(19, 1);
            pEmGroupInfo->unitNaviMapDispSet(19, 1, 1);
            pEmGroupInfo->setNaviMapEffect(19, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(24, 1);
            pEmGroupInfo->unitNaviMapDispSet(24, 1, 1);
            pEmGroupInfo->setNaviMapEffect(24, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 5)) {
        if (MSG_BEGUN(215)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 5);
            pEmGroupInfo->Event_RootStart_uniq(131, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(208, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(15, 1);
            pEmGroupInfo->unitNaviMapDispSet(15, 1, 1);
            pEmGroupInfo->setNaviMapEffect(15, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(30, 1);
            pEmGroupInfo->unitNaviMapDispSet(30, 1, 1);
            pEmGroupInfo->setNaviMapEffect(30, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 6)) {
        if (MSG_BEGUN(215)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 6);
            pEmGroupInfo->Event_RootStart_uniq(158, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(183, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(20, 1);
            pEmGroupInfo->unitNaviMapDispSet(20, 1, 1);
            pEmGroupInfo->setNaviMapEffect(20, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(25, 1);
            pEmGroupInfo->unitNaviMapDispSet(25, 1, 1);
            pEmGroupInfo->setNaviMapEffect(25, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 7)) {
        if (MSG_BEGUN(215)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 7);
            pEmGroupInfo->Event_RootStart_uniq(136, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(213, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(163, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(188, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(16, 1);
            pEmGroupInfo->unitNaviMapDispSet(16, 1, 1);
            pEmGroupInfo->setNaviMapEffect(16, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(31, 1);
            pEmGroupInfo->unitNaviMapDispSet(31, 1, 1);
            pEmGroupInfo->setNaviMapEffect(31, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(21, 1);
            pEmGroupInfo->unitNaviMapDispSet(21, 1, 1);
            pEmGroupInfo->setNaviMapEffect(21, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(26, 1);
            pEmGroupInfo->unitNaviMapDispSet(26, 1, 1);
            pEmGroupInfo->setNaviMapEffect(26, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    }
    if (Game.get_pRoom()->get_pCockpit()->get_EventTimer()->isSetTimer() == 1
        && Game.get_pRoom()->get_pCockpit()->get_EventTimer()->isEndTimer() == 1 && !(PlCtrl.pPl->emflg & EMFLG_DIE_EVENT)
        && !Flg_ck(Sys.roomFlag, FLAG_TIME_END)) {
        Game.get_pRoom()->get_pCockpit()->get_EventTimer()->endTimer();
        Flg_on(Sys.roomFlag, FLAG_TIME_END);
        Game.get_pRoom()->get_pCockpit()->sendMsg(212, 213, cCockpit::MSG_NONE);
        if (!Flg_ck(Sys.roomFlag, ROOM_FLAG_LOSE))
            Flg_on(Sys.roomFlag, ROOM_FLAG_WIN);
    }
}

void r010::r_NotStopPause_Move()
{
    Game.get_pRoom()->get_pCockpit()->setMultiGauge(doorHp);
}

int r010::room_EventEffect(u32 no)
{
    return 0;
}

int r010::room_TimeEffect(u32 no, u32 &frame)
{
    return (no & 0x100) && Game.get_pRoom()->get_gameFrameCnt() % 3600 == 0;
}

void r010::StartEvt_End()
{
    Game.get_pRoom()->get_pCockpit()->setMultiGaugeMax(doorHp);
    pEmGroupInfo->Event_RootStart_uniq(116, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->Event_RootStart_uniq(193, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->unitDispSet(12, 1);
    pEmGroupInfo->unitNaviMapDispSet(12, 1, 1);
    pEmGroupInfo->setNaviMapEffect(12, cEmGroupInfo::NAVI_EFFECT_BLINK);
    pEmGroupInfo->unitDispSet(27, 1);
    pEmGroupInfo->unitNaviMapDispSet(27, 1, 1);
    pEmGroupInfo->setNaviMapEffect(27, cEmGroupInfo::NAVI_EFFECT_BLINK);
    pEmGroupInfo->unitNaviMapDispSet(10, 1, 0);
    pEmGroupInfo->unitNaviMapDispSet(11, 1, 0);
    Stage_timer = 0;
}

void r010::Clear_End()
{
    if (check_Generater() == 1)
        set_SpecialMission(1);
}
