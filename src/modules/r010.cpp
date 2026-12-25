/* The night attack on Shingen's castle: the player has to hold two doors for four minutes. */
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

/* The units of the waves. Five of them take each route: 1 and 2 lead to the second door, 3 and 4 to the first one.
   Event_RootStart_uniq() gets the leader of the unit. */
enum
{
    UNIT_FRIEND_0 = 10,
    UNIT_FRIEND_1 = 11,
    UNIT_WAY_1 = 12,
    UNIT_WAY_2 = 17,
    UNIT_WAY_3 = 22,
    UNIT_WAY_4 = 27
};

/* The messages of the room */
enum
{
    MSG_START_0 = 200,
    MSG_START_1 = 201,
    MSG_DOOR_HIT_0 = 202,
    MSG_DOOR_HIT_1 = 203,
    MSG_DOOR_HALF = 204,
    MSG_DOOR_BROKEN_0 = 205,
    MSG_DOOR_BROKEN_1 = 206, /* another door is down */
    MSG_DOOR_LAST_0 = 207,   /* it will not hold any longer */
    MSG_DOOR_LAST_1 = 208,
    MSG_DOOR_LAST_2 = 209,   /* the enemies: victory is near */
    MSG_TIME_FIRST = 210,    /* the allies: more enemies are coming */
    MSG_TIME_LAST = 211,
    MSG_TIME_END_0 = 212,    /* no English text; the next one has none at all */
    MSG_TIME_END_1 = 213,
    MSG_WAVE_FIRST = 214,    /* the enemies attack the doors */
    MSG_WAVE = 215           /* reinforcements */
};

/* The effects of the room. */
enum
{
    EFF_DOOR_BREAK = 293
};

/* The voice that is heard from time to time. */
enum
{
    VOICE_CHARA = 24,
    VOICE_NO = 164,
    VOICE_NUM = 3
};

/* The health of each of the two doors */
#define DOOR_HP 50
/* Frames between two hits on a door. */
#define DOOR_BREAK_INTERVAL 600
#define VOICE_INTERVAL 1200

/* Frames since the start of the battle. */
int Stage_timer;
/* The part of each door that can be hit. */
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

/* The two doors can be hit like the player's allies: each has a sphere and health of its own (pMon). Twenty units come on
   four routes. */
void r010::r_Initialize()
{
    set_All_Event_Num(1);
    set_Event(FLAG_END, &evEnd, 2164, 2333, NULL);

    GENESETONLY gene[4] = { { 63, 1 }, { 70, 2 }, { 81, 3 }, { 92, 4 } };
    set_Generater(4, gene);

    ROOTMOVEONLY rootMove[20] = {
        { UNIT_WAY_1, 1, 0 }, { UNIT_WAY_4, 4, 0 }, { UNIT_WAY_2, 2, 0 }, { UNIT_WAY_3, 3, 0 },
        { UNIT_WAY_1 + 1, 1, 0 }, { UNIT_WAY_4 + 1, 4, 0 }, { UNIT_WAY_2 + 1, 2, 0 }, { UNIT_WAY_3 + 1, 3, 0 },
        { UNIT_WAY_1 + 2, 1, 0 }, { UNIT_WAY_4 + 2, 4, 0 }, { UNIT_WAY_2 + 2, 2, 0 }, { UNIT_WAY_3 + 2, 3, 0 },
        { UNIT_WAY_1 + 3, 1, 0 }, { UNIT_WAY_4 + 3, 4, 0 }, { UNIT_WAY_2 + 3, 2, 0 }, { UNIT_WAY_3 + 3, 3, 0 },
        { UNIT_WAY_1 + 4, 1, 0 }, { UNIT_WAY_4 + 4, 4, 0 }, { UNIT_WAY_2 + 4, 2, 0 }, { UNIT_WAY_3 + 4, 3, 0 }
    };
    set_Root_Move(20, rootMove);

    doorPos[0][0] = 684.0f;
    doorPos[0][1] = 150.0f;
    doorPos[0][2] = 1100.0f;
    doorPos[0][3] = 1.0f;
    pMon[0] = EmCtrl.crateSetYarare(DOOR_HP, EMFLG_FRIEND);
    pMon[0]->createYarareAtWork(20.0f, 684.0f, 150.0f, 1100.0f);
    doorPos[1][0] = 684.0f;
    doorPos[1][1] = 150.0f;
    doorPos[1][2] = 1500.0f;
    doorPos[1][3] = 1.0f;
    pMon[1] = EmCtrl.crateSetYarare(DOOR_HP, EMFLG_FRIEND);
    pMon[1]->createYarareAtWork(20.0f, 686.0f, 150.0f, 1499.0f);
    doorHp = DOOR_HP * DOOR_NUM;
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
    effect_sys.emi_set(EFF_R010_START, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
    set_StMsg(MSG_START_0, -1);
    set_StMsg(MSG_START_1, -1);
    timer = 0;
    voiceNo = 0;
}

void r010::r_Release()
{
}

/* Every ten seconds a door loses one point for each unit of its routes that is on the map. A slip: the messages for
   FLAG_DOOR_HIT, _HALF and _LAST wait for a flag that only they set, so they never come. */
void r010::door_break_ck()
{
    VEC unused; /* not used */

    if (Flg_ck(Sys.stopFlag, STOP_ENEMY))
        return;
    for (int i = 0; i < DOOR_NUM; i++) {
        if (Game.get_pRoom()->get_gameFrameCnt() % DOOR_BREAK_INTERVAL == 0) {
            int num = 0;
            if (i == 0) {
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_3))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_3 + 1))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_3 + 2))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_3 + 3))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_3 + 4))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_4))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_4 + 1))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_4 + 2))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_4 + 3))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_4 + 4))
                    num++;
            } else {
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_1))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_1 + 1))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_1 + 2))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_1 + 3))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_1 + 4))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_2))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_2 + 1))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_2 + 2))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_2 + 3))
                    num++;
                if (pEmGroupInfo->get_old_NaviDisp(UNIT_WAY_2 + 4))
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
                    case 0: /* whole; below 37 points it cracks */
                        if (pMon[i]->hp < 37) {
                            pScrSetWork->mdl[i * MDL_DOOR_NUM + MDL_DOOR]->Forced_Hide_On();
                            pScrSetWork->mdl[i * MDL_DOOR_NUM + MDL_DOOR_CRACKED]->Forced_Hide_Off();
                            effect_sys.emi_set(EFF_DOOR_BREAK, pScrSetWork->mdl[i * MDL_DOOR_NUM]->pos, pScrSetWork->mdl[i * MDL_DOOR_NUM]->ang, NULL, NULL, 0,
                                cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                            if (Flg_ck(Sys.roomFlag, FLAG_DOOR_HIT)) {
                                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DOOR_HIT_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DOOR_HIT_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Flg_on(Sys.roomFlag, FLAG_DOOR_HIT);
                            }
                            doorState[i]++;
                        }
                        break;
                    case 1: /* cracked; below 25 points */
                        if (pMon[i]->hp < 25) {
                            if (Flg_ck(Sys.roomFlag, FLAG_DOOR_HALF)) {
                                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DOOR_HALF, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Flg_on(Sys.roomFlag, FLAG_DOOR_HALF);
                            }
                            doorState[i]++;
                        }
                        break;
                    case 2: /* cracked; below 12 points it breaks */
                        if (pMon[i]->hp < 12) {
                            pScrSetWork->mdl[i * MDL_DOOR_NUM + MDL_DOOR_CRACKED]->Forced_Hide_On();
                            pScrSetWork->mdl[i * MDL_DOOR_NUM + MDL_DOOR_BROKEN]->Forced_Hide_Off();
                            effect_sys.emi_set(EFF_DOOR_BREAK, pScrSetWork->mdl[i * MDL_DOOR_NUM]->pos, pScrSetWork->mdl[i * MDL_DOOR_NUM]->ang, NULL, NULL, 0,
                                cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                            if (!Flg_ck(Sys.roomFlag, FLAG_DOOR_BROKEN)) {
                                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DOOR_BROKEN_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DOOR_BROKEN_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Flg_on(Sys.roomFlag, FLAG_DOOR_BROKEN);
                            }
                            doorState[i]++;
                        }
                        break;
                    case 3: /* broken; below 5 points */
                        if (pMon[i]->hp < 5) {
                            if (Flg_ck(Sys.roomFlag, FLAG_DOOR_LAST)) {
                                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DOOR_LAST_0, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DOOR_LAST_1, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
                                Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_DOOR_LAST_2, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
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

/* The clock of the battle (Stage_timer, 60 per second): after the two units of the start eight waves of enemies come,
   the first after 20 seconds, the last after 190. A wave comes when its message is shown. The player wins when the four
   minutes are over. */
void r010::r_Move()
{
    if (!Flg_ck(Sys.roomFlag, FLAG_BGM) && Flg_ck(Sys.roomFlag, FLAG_DOOR_BROKEN) && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_DOOR_HIT_1)) {
        Scenario->change_StageBGM(37, 60, 70, 1);
        Flg_on(Sys.roomFlag, FLAG_BGM);
    }
    if (!Flg_ck(Sys.stopFlag, STOP_ENEMY))
        timer++;
    if (!Flg_ck(Sys.roomFlag, FLAG_PANEL) && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_START_1)) {
        Scenario->setMissionPanel(10, 0);
        Flg_on(Sys.roomFlag, FLAG_PANEL);
    }
    door_break_ck();
    if (!Flg_ck(Sys.stopFlag, STOP_ENEMY)) {
        Stage_timer++;
        if (Stage_timer == 3600)
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TIME_FIRST, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        if (Stage_timer == TIME_LAST_MINUTE)
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TIME_LAST, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
        if (Stage_timer == 1200) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_WAVE_FIRST, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 0);
        }
        if (Stage_timer == 2400) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_WAVE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 1);
        }
        if (Stage_timer == 3600) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_WAVE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 2);
        }
        if (Stage_timer == 4800) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_WAVE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 3);
        }
        if (Stage_timer == 6000) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_WAVE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 4);
        }
        if (Stage_timer == 7800) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_WAVE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 5);
        }
        if (Stage_timer == 9600) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_WAVE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 6);
        }
        if (Stage_timer == 11400) {
            Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_WAVE, cCockpit::MSG_NONE, cCockpit::MSG_NONE);
            Flg_on(Sys.roomFlag, FLAG_WAVE + 7);
        }
        if (Stage_timer == TIME_LAST_MINUTE)
            Game.get_pRoom()->get_pCockpit()->get_EventTimer()->setTimer(60.0f);
        if (Stage_timer % VOICE_INTERVAL == 0) {
            Voice.playVoice(VOICE_CHARA, VOICE_NO + voiceNo, cVoice::FLAG_WAIT, 100);
            voiceNo++;
            voiceNo = voiceNo < 0 ? VOICE_NUM - 1 : voiceNo > VOICE_NUM - 1 ? 0 : voiceNo;
        }
    }
    if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 0)) {
        if (MSG_BEGUN(MSG_WAVE_FIRST)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 0);
            pEmGroupInfo->Event_RootStart_uniq(142, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(168, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(UNIT_WAY_2, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_2, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_2, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_3, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_3, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_3, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 1)) {
        if (MSG_BEGUN(MSG_WAVE)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 1);
            pEmGroupInfo->Event_RootStart_uniq(121, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(198, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(UNIT_WAY_1 + 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_1 + 1, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_1 + 1, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_4 + 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_4 + 1, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_4 + 1, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 2)) {
        if (MSG_BEGUN(MSG_WAVE)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 2);
            pEmGroupInfo->Event_RootStart_uniq(148, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(173, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(UNIT_WAY_2 + 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_2 + 1, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_2 + 1, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_3 + 1, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_3 + 1, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_3 + 1, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 3)) {
        if (MSG_BEGUN(MSG_WAVE)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 3);
            pEmGroupInfo->Event_RootStart_uniq(126, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(203, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(UNIT_WAY_1 + 2, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_1 + 2, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_1 + 2, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_4 + 2, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_4 + 2, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_4 + 2, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 4)) {
        if (MSG_BEGUN(MSG_WAVE)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 4);
            pEmGroupInfo->Event_RootStart_uniq(153, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(178, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(UNIT_WAY_2 + 2, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_2 + 2, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_2 + 2, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_3 + 2, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_3 + 2, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_3 + 2, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 5)) {
        if (MSG_BEGUN(MSG_WAVE)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 5);
            pEmGroupInfo->Event_RootStart_uniq(131, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(208, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(UNIT_WAY_1 + 3, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_1 + 3, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_1 + 3, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_4 + 3, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_4 + 3, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_4 + 3, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 6)) {
        if (MSG_BEGUN(MSG_WAVE)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 6);
            pEmGroupInfo->Event_RootStart_uniq(158, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(183, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(UNIT_WAY_2 + 3, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_2 + 3, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_2 + 3, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_3 + 3, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_3 + 3, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_3 + 3, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    } else if (Flg_ck(Sys.roomFlag, FLAG_WAVE + 7)) {
        if (MSG_BEGUN(MSG_WAVE)) {
            Flg_off(Sys.roomFlag, FLAG_WAVE + 7);
            pEmGroupInfo->Event_RootStart_uniq(136, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(213, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(163, 2, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->Event_RootStart_uniq(188, 3, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
            pEmGroupInfo->unitDispSet(UNIT_WAY_1 + 4, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_1 + 4, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_1 + 4, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_4 + 4, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_4 + 4, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_4 + 4, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_2 + 4, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_2 + 4, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_2 + 4, cEmGroupInfo::NAVI_EFFECT_BLINK);
            pEmGroupInfo->unitDispSet(UNIT_WAY_3 + 4, 1);
            pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_3 + 4, 1, 1);
            pEmGroupInfo->setNaviMapEffect(UNIT_WAY_3 + 4, cEmGroupInfo::NAVI_EFFECT_BLINK);
        }
    }
    if (Game.get_pRoom()->get_pCockpit()->get_EventTimer()->isSetTimer() == 1
        && Game.get_pRoom()->get_pCockpit()->get_EventTimer()->isEndTimer() == 1 && !(PlCtrl.pPl->emflg & EMFLG_DIE_EVENT)
        && !Flg_ck(Sys.roomFlag, FLAG_TIME_END)) {
        Game.get_pRoom()->get_pCockpit()->get_EventTimer()->endTimer();
        Flg_on(Sys.roomFlag, FLAG_TIME_END);
        Game.get_pRoom()->get_pCockpit()->sendMsg(MSG_TIME_END_0, MSG_TIME_END_1, cCockpit::MSG_NONE);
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

/* The effects with the flag 0x100 are started once a minute. */
int r010::room_TimeEffect(u32 no, u32 &frame)
{
    return (no & 0x100) && Game.get_pRoom()->get_gameFrameCnt() % 3600 == 0;
}

void r010::StartEvt_End()
{
    Game.get_pRoom()->get_pCockpit()->setMultiGaugeMax(doorHp);
    pEmGroupInfo->Event_RootStart_uniq(116, 1, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->Event_RootStart_uniq(193, 4, cEmGroupInfo::ROOT_KEEP_WAY, ROOT_SPEED_DEFAULT);
    pEmGroupInfo->unitDispSet(UNIT_WAY_1, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_1, 1, 1);
    pEmGroupInfo->setNaviMapEffect(UNIT_WAY_1, cEmGroupInfo::NAVI_EFFECT_BLINK);
    pEmGroupInfo->unitDispSet(UNIT_WAY_4, 1);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_WAY_4, 1, 1);
    pEmGroupInfo->setNaviMapEffect(UNIT_WAY_4, cEmGroupInfo::NAVI_EFFECT_BLINK);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_FRIEND_0, 1, 0);
    pEmGroupInfo->unitNaviMapDispSet(UNIT_FRIEND_1, 1, 0);
    Stage_timer = 0;
}

void r010::Clear_End()
{
    if (check_Generater() == 1)
        set_SpecialMission(1);
}
