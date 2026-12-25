/* Tadakatsu (cPl13), played by the AI. A hit by the player puts him in a rage. */
#include "cObj.h"
#include "cEPl13.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cPlMain.h"
#include "cScroll.h"
#include "main.h"

/* What he does when he is hit in his rage: a list of act_tbl by the number of the hit (rageActNo), from the 19th on one of sp_tbl */
EMPL_ACTION sp_act0[] = {
    {EMPL_ACTION::EMPL_ACT_KAIHI_B, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK + 1, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_GUARD, 60, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_END, 0, 0.0f, 0, 0, 0}
};
EMPL_ACTION sp_act1[] = {
    {EMPL_ACTION::EMPL_ACT_GUARD, 60, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK + 3, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_H_JUMP_ATTACK, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_END, 0, 0.0f, 0, 0, 0}
};
EMPL_ACTION sp_act2[] = {
    {EMPL_ACTION::EMPL_ACT_GUARD, 60, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK + 1, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK + 3, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_KAIHI_B, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK + 5, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_END, 0, 0.0f, 0, 0, 0}
};
EMPL_ACTION sp0[] = {
    {EMPL_ACTION::EMPL_ACT_GUARD, 50, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK + 1, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK + 3, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_KAIHI_B, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK + 5, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_END, 0, 0.0f, 0, 0, 0}
};
EMPL_ACTION sp1[] = {
    {EMPL_ACTION::EMPL_ACT_GUARD, 30, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_H_JUMP_ATTACK, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK + 5, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_END, 0, 0.0f, 0, 0, 0}
};
EMPL_ACTION sp2[] = {
    {EMPL_ACTION::EMPL_ACT_GUARD, 20, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_L_ATTACK_LAST, 0, 0.0f, 0, 0, 0},
    {EMPL_ACTION::EMPL_ACT_END, 0, 0.0f, 0, 0, 0}
};
EMPL_ACTION *sp_tbl[] = {sp0, sp1, sp2};
/* The first and the last one are never used: rageActNo is counted up before it is read, and RAGE_ACT_MAX - 1 means sp_tbl. */
EMPL_ACTION *act_tbl[] = {
    sp_act0, sp_act0, sp_act0, sp_act0, sp_act0, sp_act0, sp_act0, sp_act0, sp_act0, sp_act0,
    sp_act0, sp_act1, sp_act1, sp_act1, sp_act1, sp_act1, sp_act1, sp_act1, sp_act2, sp_act2
};

cEPl13::cEPl13()
{
}

cEPl13::~cEPl13()
{
}

/* A hit by the player puts him in a rage (only while atkTblNo is 0, his first list of attacks): he attacks eight
   times as hard and answers each hit with a list of its own. When the rage is over he keeps this strength, unless he has
   more than 70% of his health. While he is off screen he runs three times as fast. */
void cEPl13::sub_move()
{
    emBaseFlg2 |= EMBASEFLG2_ATK_DASH;
    emBaseFlg |= EMBASEFLG_BUKA_ATK;
    eplSubMove();
    if (rno1 == PL_RNO1_EVENT)
        return;
    if (!(emflg & EMFLG_DIE_EVENT)) {
        if ((plStatusOld & PL_STATUS_DM) && atkTblNo == 0 && (dm.emflg & EMFLG_PL))
            rageTime = RAGE_TIME;
        if (rageTime > 0) {
            rageTime--;
            atkBasePowerRate = 8.0f;
            if (plStatusOld & PL_STATUS_DM) {
                if (!rageAct) {
                    rageActNo++;
                    if (rageActNo >= RAGE_ACT_MAX)
                        rageActNo = RAGE_ACT_MAX - 1;
                }
                rageAct = 1;
                if (rageActNo < RAGE_ACT_MAX - 1) {
                    nowAct = act_tbl[rageActNo];
                } else {
                    if (dm.emflg & EMFLG_PL) {
                        if (dm.atk.type != CPL_ATK_TYPE_SP && !(PlCtrl.get_pPl()->plStatusOld & PL_STATUS_SP_COMBO))
                            setDmCnt(10);
                    } else {
                        setDmCnt(10);
                    }
                    nowAct = sp_tbl[GameRnd() % 3];
                }
                emplKind = PL_EMPL_ATTACK;
                resetEmplActTblNo();
                plFlag |= PLFLG_FEVER_2;
            } else {
                rageAct = 0;
            }
        } else if (hp > initHp / 10 * 7) {
            atkBasePowerRate = 1.0f;
            plFlag &= ~PLFLG_FEVER_2;
        }
    }
    if (emBaseFlg & EMBASEFLG_CLIP)
        runSpeedRate = 3.0f;
    else
        runSpeedRate = 1.0f;
}

void cEPl13::EmPl_Only_Initialize()
{
    defBasePower = 2500.0f;
    rageTime = 0;
    rageActNo = 0;
    rageAct = 0;
}
