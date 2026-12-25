/* The rest of class cPl: what a hit does to the character, the super combo gauge, attack power, sounds of the attacks, the combo
   counter, and the AI that plays a character with lists of actions. */
#include "cObj.h"
#include "cPlMain.h"
#include "AtariCtrl.h"
#include "cComboRewardCtrl.h"
#include "cComboRewardItemBox.h"
#include "cCamera.h"
#include "cCockpit.h"
#include "cEffSys.h"
#include "cEm35.h"
#include "cEmCtrl.h"
#include "cFilter.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cPlWep.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cVib.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"
#include "hdd.h"
#include "libgraph.h"
#include "main.h"
#include "sub.h"

/* The effects */
enum
{
    EFF_RESURRECT = 0x4C,
    EFF_DAMAGE = 0x84,
    EFF_GET_ITEM = 0xA3,
    EFF_DAMAGE_TAMA = 0x199
};

/* What the AI does to dodge: one action, then the end of the list. */
EMPL_ACTION kaihi_act1[2] = { { EMPL_ACTION::EMPL_ACT_KAIHI_M }, { EMPL_ACTION::EMPL_ACT_END } };
EMPL_ACTION kaihi_act2[2] = { { EMPL_ACTION::EMPL_ACT_KAIHI_B }, { EMPL_ACTION::EMPL_ACT_END } };
EMPL_ACTION kaihi_act3[2] = { { EMPL_ACTION::EMPL_ACT_KAIHI_L }, { EMPL_ACTION::EMPL_ACT_END } };
EMPL_ACTION kaihi_act4[2] = { { EMPL_ACTION::EMPL_ACT_KAIHI_R }, { EMPL_ACTION::EMPL_ACT_END } };
EMPL_ACTION kaihi_act5[2] = { { EMPL_ACTION::EMPL_ACT_KAIHI_B }, { EMPL_ACTION::EMPL_ACT_END } };
EMPL_ACTION *kaihi_tbl[6] = { kaihi_act1, kaihi_act2, kaihi_act3, kaihi_act4, kaihi_act5, NULL };

/* By battleCounter: above this random number (0 to 255) the AI answers a hit with a single dodge (kaihi_tbl),
   otherwise with a list of kaihiTbl. */
u8 kaihi_rand_tbl[13] = { 250, 250, 250, 230, 230, 230, 230, 230, 230, 230, 230, 230, 230 };
/* By battleCounter: while it is being hit, the AI decides once in so many frames. */
u8 kaihi_rate_tbl[13] = { 45, 45, 40, 35, 30, 10, 10, 10, 10, 10, 10, 10, 10 };
/* By battleCounter: while a hit makes it fly, the AI decides once in so many frames. */
u8 fly_kaihi_rate_tbl[13] = { 50, 40, 30, 30, 20, 20, 20, 20, 20, 20, 20, 20, 20 };

/* The weapons of each character, two for each of its six choices: eEmId, WEP_NONE = none. */
u16 PlSelWepTbl[cPl::PL_KIND_MAX][cPl::WEP_KIND_MAX][2] = {
    /* 0 */
    { { EM_ID_WEP_PL00, cPl::WEP_NONE }, { EM_ID_WEP_PL00 + 1, cPl::WEP_NONE },
      { EM_ID_WEP_PL00 + 2, cPl::WEP_NONE }, { EM_ID_WEP_PL00 + 3, cPl::WEP_NONE },
      { EM_ID_WEP_PL00 + 4, cPl::WEP_NONE }, { EM_ID_WEP_PL00 + 5, cPl::WEP_NONE } },
    /* 1 */
    { { EM_ID_WEP_PL01, EM_ID_WEP_PL01 }, { EM_ID_WEP_PL01 + 1, EM_ID_WEP_PL01 + 1 },
      { EM_ID_WEP_PL01 + 2, EM_ID_WEP_PL01 + 2 }, { EM_ID_WEP_PL01 + 3, EM_ID_WEP_PL01 + 3 },
      { EM_ID_WEP_PL01 + 4, EM_ID_WEP_PL01 + 4 }, { EM_ID_WEP_PL01 + 23, EM_ID_WEP_PL01 + 23 } },
    /* 2 */
    { { EM_ID_WEP_PL02, EM_ID_WEP_PL02 }, { EM_ID_WEP_PL02 + 1, EM_ID_WEP_PL02 + 1 },
      { EM_ID_WEP_PL02 + 2, EM_ID_WEP_PL02 + 2 }, { EM_ID_WEP_PL02 + 3, EM_ID_WEP_PL02 + 3 },
      { EM_ID_WEP_PL02 + 4, EM_ID_WEP_PL02 + 4 }, { EM_ID_WEP_PL02 + 5, EM_ID_WEP_PL02 + 5 } },
    /* 3 */
    { { EM_ID_WEP_PL03, EM_ID_WEP_PL03 + 1 }, { EM_ID_WEP_PL03 + 2, EM_ID_WEP_PL03 + 1 },
      { EM_ID_WEP_PL03 + 3, EM_ID_WEP_PL03 + 1 }, { EM_ID_WEP_PL03 + 4, EM_ID_WEP_PL03 + 1 },
      { EM_ID_WEP_PL03 + 5, EM_ID_WEP_PL03 + 1 }, { EM_ID_WEP_PL03 + 6, EM_ID_WEP_PL03 + 1 } },
    /* 4 */
    { { EM_ID_WEP_PL04, EM_ID_WEP_PL04 }, { EM_ID_WEP_PL04 + 1, EM_ID_WEP_PL04 + 1 },
      { EM_ID_WEP_PL04 + 2, EM_ID_WEP_PL04 + 2 }, { EM_ID_WEP_PL04 + 3, EM_ID_WEP_PL04 + 3 },
      { EM_ID_WEP_PL04 + 4, EM_ID_WEP_PL04 + 4 }, { EM_ID_WEP_PL04 + 7, EM_ID_WEP_PL04 + 7 } },
    /* 5 */
    { { EM_ID_WEP_PL05, cPl::WEP_NONE }, { EM_ID_WEP_PL05 + 1, cPl::WEP_NONE },
      { EM_ID_WEP_PL05 + 2, cPl::WEP_NONE }, { EM_ID_WEP_PL05 + 3, cPl::WEP_NONE },
      { EM_ID_WEP_PL05 + 4, cPl::WEP_NONE }, { EM_ID_WEP_PL05 + 5, cPl::WEP_NONE } },
    /* 6 */
    { { EM_ID_WEP_PL06, EM_ID_WEP_PL06 + 2 }, { EM_ID_WEP_PL06 + 3, EM_ID_WEP_PL06 + 7 },
      { EM_ID_WEP_PL06 + 4, EM_ID_WEP_PL06 + 8 }, { EM_ID_WEP_PL06 + 5, EM_ID_WEP_PL06 + 9 },
      { EM_ID_WEP_PL06 + 6, EM_ID_WEP_PL06 + 10 }, { EM_ID_WEP_PL06 + 11, EM_ID_WEP_PL06 + 12 } },
    /* 7 */
    { { cPl::WEP_NONE, EM_ID_WEP_PL07 }, { cPl::WEP_NONE, EM_ID_WEP_PL07 + 1 },
      { cPl::WEP_NONE, EM_ID_WEP_PL07 + 2 }, { cPl::WEP_NONE, EM_ID_WEP_PL07 + 3 },
      { cPl::WEP_NONE, EM_ID_WEP_PL07 + 4 }, { cPl::WEP_NONE, EM_ID_WEP_PL07 + 5 } },
    /* 8 */
    { { EM_ID_WEP_PL08, EM_ID_WEP_PL08 + 6 }, { EM_ID_WEP_PL08 + 1, EM_ID_WEP_PL08 + 6 },
      { EM_ID_WEP_PL08 + 2, EM_ID_WEP_PL08 + 6 }, { EM_ID_WEP_PL08 + 3, EM_ID_WEP_PL08 + 6 },
      { EM_ID_WEP_PL08 + 4, EM_ID_WEP_PL08 + 6 }, { EM_ID_WEP_PL08 + 5, EM_ID_WEP_PL08 + 6 } },
    /* 9 */
    { { EM_ID_WEP_PL09, EM_ID_WEP_PL09 + 1 }, { EM_ID_WEP_PL09 + 2, EM_ID_WEP_PL09 + 3 },
      { EM_ID_WEP_PL09 + 4, EM_ID_WEP_PL09 + 5 }, { EM_ID_WEP_PL09 + 6, EM_ID_WEP_PL09 + 7 },
      { EM_ID_WEP_PL09 + 8, EM_ID_WEP_PL09 + 9 }, { EM_ID_WEP_PL09 + 13, EM_ID_WEP_PL09 + 14 } },
    /* 10 */
    { { EM_ID_WEP_PL10, EM_ID_WEP_PL10 }, { EM_ID_WEP_PL10 + 1, EM_ID_WEP_PL10 + 1 },
      { EM_ID_WEP_PL10 + 2, EM_ID_WEP_PL10 + 2 }, { EM_ID_WEP_PL10 + 3, EM_ID_WEP_PL10 + 3 },
      { EM_ID_WEP_PL10 + 4, EM_ID_WEP_PL10 + 4 }, { EM_ID_WEP_PL10 + 6, EM_ID_WEP_PL10 + 7 } },
    /* 11 */
    { { EM_ID_WEP_PL11, EM_ID_WEP_PL11 }, { EM_ID_WEP_PL11 + 1, EM_ID_WEP_PL11 + 1 },
      { EM_ID_WEP_PL11 + 2, EM_ID_WEP_PL11 + 2 }, { EM_ID_WEP_PL11 + 3, EM_ID_WEP_PL11 + 3 },
      { EM_ID_WEP_PL11 + 4, EM_ID_WEP_PL11 + 4 }, { EM_ID_WEP_PL11 + 10, EM_ID_WEP_PL11 + 10 } },
    /* 12 */
    { { EM_ID_WEP_PL12, cPl::WEP_NONE }, { EM_ID_WEP_PL12 + 1, cPl::WEP_NONE },
      { EM_ID_WEP_PL12 + 2, cPl::WEP_NONE }, { EM_ID_WEP_PL12 + 3, cPl::WEP_NONE },
      { EM_ID_WEP_PL12 + 4, cPl::WEP_NONE }, { EM_ID_WEP_PL12 + 5, cPl::WEP_NONE } },
    /* 13 */
    { { EM_ID_WEP_PL13, cPl::WEP_NONE }, { EM_ID_WEP_PL13 + 1, cPl::WEP_NONE },
      { EM_ID_WEP_PL13 + 2, cPl::WEP_NONE }, { EM_ID_WEP_PL13 + 3, cPl::WEP_NONE },
      { EM_ID_WEP_PL13 + 4, cPl::WEP_NONE }, { EM_ID_WEP_PL13 + 6, cPl::WEP_NONE } },
    /* 14 */
    { { EM_ID_WEP_PL14, EM_ID_WEP_PL14 + 2 }, { EM_ID_WEP_PL14 + 3, EM_ID_WEP_PL14 + 7 },
      { EM_ID_WEP_PL14 + 4, EM_ID_WEP_PL14 + 8 }, { EM_ID_WEP_PL14 + 5, EM_ID_WEP_PL14 + 9 },
      { EM_ID_WEP_PL14 + 6, EM_ID_WEP_PL14 + 10 }, { EM_ID_WEP_PL14 + 11, EM_ID_WEP_PL14 + 12 } },
    /* 15 */
    { { EM_ID_WEP_PL15, EM_ID_WEP_PL15 + 1 }, { EM_ID_WEP_PL15 + 2, EM_ID_WEP_PL15 + 3 },
      { EM_ID_WEP_PL15 + 4, EM_ID_WEP_PL15 + 5 }, { EM_ID_WEP_PL15 + 6, EM_ID_WEP_PL15 + 7 },
      { EM_ID_WEP_PL15 + 8, EM_ID_WEP_PL15 + 9 }, { EM_ID_WEP_PL15 + 13, EM_ID_WEP_PL15 + 14 } },
    /* 16 */
    { { EM_ID_WEP_PL16, cPl::WEP_NONE }, { EM_ID_WEP_PL16, cPl::WEP_NONE },
      { EM_ID_WEP_PL16, cPl::WEP_NONE }, { EM_ID_WEP_PL16, cPl::WEP_NONE },
      { EM_ID_WEP_PL16, cPl::WEP_NONE }, { EM_ID_WEP_PL16, cPl::WEP_NONE } },
    /* 17 */
    { { EM_ID_WEP_PL17, cPl::WEP_NONE }, { EM_ID_WEP_PL17, cPl::WEP_NONE },
      { EM_ID_WEP_PL17, cPl::WEP_NONE }, { EM_ID_WEP_PL17, cPl::WEP_NONE },
      { EM_ID_WEP_PL17, cPl::WEP_NONE }, { EM_ID_WEP_PL17, cPl::WEP_NONE } },
    /* 18 */
    { { EM_ID_WEP_PL18, cPl::WEP_NONE }, { EM_ID_WEP_PL18, cPl::WEP_NONE },
      { EM_ID_WEP_PL18, cPl::WEP_NONE }, { EM_ID_WEP_PL18, cPl::WEP_NONE },
      { EM_ID_WEP_PL18, cPl::WEP_NONE }, { EM_ID_WEP_PL18, cPl::WEP_NONE } },
    /* 19 */
    { { EM_ID_WEP_PL19, cPl::WEP_NONE }, { EM_ID_WEP_PL19, cPl::WEP_NONE },
      { EM_ID_WEP_PL19, cPl::WEP_NONE }, { EM_ID_WEP_PL19, cPl::WEP_NONE },
      { EM_ID_WEP_PL19, cPl::WEP_NONE }, { EM_ID_WEP_PL19, cPl::WEP_NONE } },
    /* 20 */
    { { EM_ID_WEP_PL20, cPl::WEP_NONE }, { EM_ID_WEP_PL20, cPl::WEP_NONE },
      { EM_ID_WEP_PL20, cPl::WEP_NONE }, { EM_ID_WEP_PL20, cPl::WEP_NONE },
      { EM_ID_WEP_PL20, cPl::WEP_NONE }, { EM_ID_WEP_PL20, cPl::WEP_NONE } },
    /* 21 */
    { { EM_ID_WEP_PL11, EM_ID_WEP_PL11 }, { EM_ID_WEP_PL11 + 1, EM_ID_WEP_PL11 + 1 },
      { EM_ID_WEP_PL11 + 2, EM_ID_WEP_PL11 + 2 }, { EM_ID_WEP_PL11 + 3, EM_ID_WEP_PL11 + 3 },
      { EM_ID_WEP_PL11 + 4, EM_ID_WEP_PL11 + 4 }, { EM_ID_WEP_PL11, EM_ID_WEP_PL11 } }
};

/* Starts the action that the player asks for. seq: the sequence of the motion, which says which actions may interrupt it
   now; NULL = all of them. */
void cPl::checkPadChangeAction(u32 *seq)
{
    u8 *no;
    switch (getPlPadStat(seq)) {
    case PL_PAD_STAT_L_ATTACK:
        setRno12(PL_RNO1_L_ATTACK, 0);
        break;
    case PL_PAD_STAT_L2_ATTACK:
        setRno12(PL_RNO1_L2_ATTACK, 0);
        break;
    case PL_PAD_STAT_RYUHA0:
        no = ryuhaNo;
        if (ryuhaNo[0] != RYUHA_NONE) {
            useryuhaIdx = 0;
            plRyuhaGaugeDown(0);
            setRno12(no[useryuhaIdx] + PL_RNO1_RYUHA0, 0);
        }
        break;
    case PL_PAD_STAT_RYUHA1:
        no = ryuhaNo;
        if (ryuhaNo[1] != RYUHA_NONE) {
            useryuhaIdx = 1;
            plRyuhaGaugeDown(1);
            setRno12(no[useryuhaIdx] + PL_RNO1_RYUHA0, 0);
        }
        break;
    case PL_PAD_STAT_RUN:
        if (rno1 != PL_RNO1_RUN)
            setRno12(PL_RNO1_RUN, 0);
        break;
    case PL_PAD_STAT_KAIHI:
        if (rno1 != PL_RNO1_KAIHI)
            setRno12(PL_RNO1_KAIHI, 0);
        break;
    case PL_PAD_STAT_DOWN_KAIHI:
        if (rno1 != PL_RNO1_DOWN_KAIHI)
            setRno12(PL_RNO1_DOWN_KAIHI, 0);
        break;
    case PL_PAD_STAT_GUARD:
        if (rno1 != PL_RNO1_GUARD_LOOP)
            setRno12(PL_RNO1_GUARD_LOOP, 0);
        break;
    case PL_PAD_STAT_JUMP:
        copyVec(airMove, unitVec);
        if (rno1 < PL_RNO1_GUARD_LOOP) {
            u32 near;
            uma = (cEm35 *)EmCtrl.ckPlUma(this, &near);
            if (uma) {
                if (near == 1 && !check_EmPl()) {
                    setRno12(PL_RNO1_UMA_RIDE, 0);
                } else {
                    uma = NULL;
                    setRno12(PL_RNO1_JUMP_READY, 0);
                }
                break;
            }
        }
        setRno12(PL_RNO1_JUMP_READY, 0);
        break;
    case PL_PAD_STAT_NONE:
        if (rno1 == PL_RNO1_GUARD_LOOP)
            setRno12(PL_RNO1_WAIT, 0);
        break;
    case PL_PAD_STAT_TAME:
        if (rno1 != PL_RNO1_TAME)
            setRno12(PL_RNO1_TAME, 0);
        break;
    }
}

/* The action that the player asks for, as far as the motion and the state of the character allow it. seq:
   the sequence of the motion, which says which actions may interrupt it now; NULL = all of them. */
int cPl::getPlPadStat(u32 *seq)
{
    int norm;
    int atk;
    int high;

    if (seq == NULL) {
        norm = 1;
        atk = 1;
        high = 1;
    } else {
        norm = seqIsMotCancelableByNorm(*seq);
        atk = seqIsMotCancelableByAtk(*seq);
        high = seqIsMotHighLankCancel(*seq);
    }
    if ((padTrg & PL_PAD_SP_COMBO) && !(plFlag & PLFLG_UMA))
        return PL_PAD_STAT_SP_COMBO;
    if ((padTrg & PL_PAD_L_ATTACK) && (norm | atk))
        return PL_PAD_STAT_L_ATTACK;
    if ((padTrg & PL_PAD_L2_ATTACK) && (norm | atk))
        return PL_PAD_STAT_L2_ATTACK;
    if (padTrg & PL_PAD_RYUHA0) {
        if (plStatus & PL_STATUS_RYUHA) {
            if (atk) {
                if (ck_ryuhaStart(0))
                    return PL_PAD_STAT_RYUHA0;
            }
            padTrg &= ~PL_PAD_RYUHA0;
        } else if (plFlag & (PLFLG_AIR | PLFLG_NO_RYUHA)) {
            padTrg &= ~PL_PAD_RYUHA0;
        } else if (high) {
            if (ck_ryuhaStart(0))
                return PL_PAD_STAT_RYUHA0;
            padTrg &= ~PL_PAD_RYUHA0;
        }
    }
    if (padTrg & PL_PAD_RYUHA1) {
        if (plStatus & PL_STATUS_RYUHA) {
            if (atk) {
                if (ck_ryuhaStart(1))
                    return PL_PAD_STAT_RYUHA1;
            }
            padTrg &= ~PL_PAD_RYUHA1;
        } else if (plFlag & (PLFLG_AIR | PLFLG_NO_RYUHA)) {
            padTrg &= ~PL_PAD_RYUHA1;
        } else if (high) {
            if (ck_ryuhaStart(1))
                return PL_PAD_STAT_RYUHA1;
            padTrg &= ~PL_PAD_RYUHA1;
        }
    }
    if (padTrg & PL_PAD_JUMP) {
        if (!(plFlag & PLFLG_PIYO) && (plStatus & PL_STATUS_DOWN_KAIHI_OK))
            return PL_PAD_STAT_DOWN_KAIHI;
        if (norm && !(spStatFlag & SP_STAT_NO_JUMP))
            return PL_PAD_STAT_JUMP;
    }
    if (padOn & PL_PAD_GUARD) {
        if (!check_EmPl()) {
            if (!(plStatus & PL_STATUS_NO_GUARD) && !(equipFlag & PL_EQUIPFLG_NO_GUARD) && norm) {
                if (!(spStatFlag & SP_STAT_NO_KAIHI) && (padBitTrg & PL_PAD_BIT_MOVE))
                    return PL_PAD_STAT_KAIHI;
                return PL_PAD_STAT_GUARD;
            }
        } else {
            if (!(plStatus & PL_STATUS_NO_GUARD) && norm) {
                if (kaihiDir)
                    return PL_PAD_STAT_KAIHI;
                return PL_PAD_STAT_GUARD;
            }
        }
    }
    if ((padOn & PL_PAD_TAME) && norm)
        return PL_PAD_STAT_TAME;
    if ((padBit & PL_PAD_BIT_MOVE) && norm)
        return PL_PAD_STAT_RUN;
    return PL_PAD_STAT_NONE;
}

/* The action that a player on a horse asks for (PL_PAD_STAT_...), as far as his motion allows it. seq: the sequence of the
   motion, NULL = everything is allowed. */
int cPl::getPlPadStatUma(u32 *seq)
{
    int norm;
    int atk;  /* not used */
    int high; /* not used */

    if (seq == NULL) {
        norm = 1;
    } else {
        norm = seqIsMotCancelableByNorm(*seq);
        atk = seqIsMotCancelableByAtk(*seq);
        high = seqIsMotHighLankCancel(*seq);
    }
    if (padTrg & PL_PAD_SP_COMBO)
        return PL_PAD_STAT_SP_COMBO;
    if ((padTrg & PL_PAD_L_ATTACK) && norm)
        return PL_PAD_STAT_L_ATTACK;
    if (padTrg & PL_PAD_L2_ATTACK)
        return PL_PAD_STAT_L2_ATTACK;
    if ((padTrg & PL_PAD_JUMP) && norm)
        return PL_PAD_STAT_JUMP;
    return PL_PAD_STAT_NONE;
}

/* Runs every frame. If the character has been hit: decides whether the hit counts, how much health it costs, its sounds and
   effects, and the next state. On a horse only the horse can be hit, and the rider reacts to that. */
void cPl::Dm_ck()
{
    moveDmCnt();
    if (!check_EmPl())
        moveBasaraUpTimer();
    nowDamage = 0;
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    /* on a horse only what happens to the horse counts */
    if (plFlag & PLFLG_UMA) {
        u32 state = *uma->getUmaState();
        if (state & cEm35::UMA_STATE_HUTTOBI_BEGIN)
            setRno12(PL_RNO1_UMA_BUTTOBI, 0);
        else if (state & cEm35::UMA_STATE_DM_BEGIN)
            setRno12(PL_RNO1_UMA_DAMAGE, 0);
        return;
    }
    if (++dmComboTime > 80)
        dmComboNum = 0;
    if (++guardTime > 80)
        guardCnt = 0;
    if (!isDamaged())
        return;
    if ((plFlag & PLFLG_SP_COMBO) || (plStatus & PL_STATUS_SP_COMBO))
        return;
    if (paramSkillFlg & PARAM_SKILL_NO_DAMAGE)
        return;
    if ((plFlag & PLFLG_NO_DAMAGE) && dm.atk.type != CPL_ATK_TYPE_SP)
        return;
    if (emflg & EMFLG_DIE_EVENT) {
        dieTime++;
        return;
    }
    dieTime = 0;
    if (ckInvincible())
        return;
    /* The guard holds, except against a critical hit, ATK_FLAG_NO_GUARD and an attack from behind (more than 120 degrees from
       the front). That of the AI breaks at the 15th hit in a row, with PL_EQUIP_GUARD_BREAK at the 8th if the player attacks. */
    if ((plStatus & (PL_STATUS_GUARD | PL_STATUS_GUARD_LOOP)) && !(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL)
        && !(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_GUARD) && Dest_ck(pos, ang[1], dm.pos, PI * 2 / 3)) {
        guardTime = 0;
        guardCnt++;
        setDmCnt(5);
        if (!check_EmPl()) {
            /* the first frames of a guard deflect the attack, later it is only blocked */
            if (guardTimer < hajikiTimeSub + 6) {
                setDamageParamZmove();
                setRno12(PL_RNO1_GUARDING, 0);
            } else {
                setRno12(PL_RNO1_GUARD_HAJIKI, 0);
            }
            return;
        } else {
            /* the guard of the AI breaks at the 15th hit in a row, with this item of the player at the eighth */
            if ((dm.emflg & EMFLG_PL) && PlCtrl.ckPlEquipBit(PL_EQUIP_GUARD_BREAK) == 1) {
                if (guardCnt < 8) {
                    setDamageParamZmove();
                    setRno12(PL_RNO1_GUARDING, 0);
                    return;
                }
            } else if (guardCnt < 15) {
                setDamageParamZmove();
                setRno12(PL_RNO1_GUARDING, 0);
                return;
            }
        }
    }
    if ((plFlag & PLFLG_PIYO) && dm.atk.kind == ATK_CK_WORK::ATK_KIND_SIBIRE)
        return;
    if (!check_EmPl()) {
        switch (dm.atk.type) {
        case CPL_ATK_TYPE_L:
        case CPL_ATK_TYPE_JUMP_L:
        case CPL_ATK_TYPE_JUMP_H:
        case cEmBase::EM_ATK_TYPE_B:
        case cEmBase::EM_ATK_TYPE_S:
        case cEmBase::EM_ATK_TYPE_DASH:
        case cEmBase::EM_ATK_TYPE_HAMMER:
        case cEmBase::EM_ATK_TYPE_TOSSHIN:
        case ATK_CK_WORK::ATK_TYPE_TAMA:
        case ATK_CK_WORK::ATK_TYPE_HINOTAMA:
            /* as long as the player flinches from a hit, these attacks do nothing to him */
            if (!(dmStatus & PL_DMST_FLY) && (plStatus & PL_STATUS_DM))
                return;
            break;
        }
    } else {
        if ((dm.atk.type == cEmBase::EM_ATK_TYPE_HAMMER || dm.atk.type == cEmBase::EM_ATK_TYPE_TOSSHIN) && (emflg & EMFLG_ENEMY) && !(dm.emflg & EMFLG_ENEMY))
            return;
    }
    plFlag &= ~PLFLG_FEVER;
    plFlag &= ~PLFLG_COMBO_TIMER_STOP;
    effect_sys.eff_del(EFF_COM_ATK_UP, cEFF_SYSTEM::EFF_NONE, worldMat, this, 0);
    dmComboTime = 0;
    dmComboNum++;
    setDamageParamDmCnt();
    if (plFlag & PLFLG_ARMOR) {
        nowDamage = -1;
        if (--armorNum <= 0)
            plFlag &= ~PLFLG_ARMOR;
        return;
    }
    if (get_PlId() == LORD_TADAKATSU && dm.atk.type == ATK_CK_WORK::ATK_TYPE_TAMA) {
        plSeReq3D(PL_SE_BANK_PLCOM, PLCOM_SE_GUARDING, pos);
        setDamageEff();
        if (!(emflg & EMFLG_DIE_EVENT))
            return;
    }
    if (dm.atk.kind == ATK_CK_WORK::ATK_KIND_SIBIRE && (equipFlag & PL_EQUIPFLG_NO_PIYO))
        return;
    /* lying on the ground: only a super combo hits, and it throws the character up */
    if (dmStatus & (PL_DMST_DOWN | PL_DMST_OKI)) {
        if (dm.atk.type != CPL_ATK_TYPE_SP)
            return;
        dm.atk.kind = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
        dm.atk.param.flag &= ~ATK_PARAM::ATK_PARAM_FLY;
    }
    if ((dmStatus & PL_DMST_FLY_BOUND) && dm.atk.type == CPL_ATK_TYPE_SP) {
        dm.atk.kind = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
        dm.atk.param.flag &= ~ATK_PARAM::ATK_PARAM_FLY;
    }
    setDamageParamFlyParam();
    setDamageParamBlockTime();
    setDamageParamAngY();
    setDamageParamZmove();
    dmLast = dm;
    /* the health it costs: from 100 to 8000, or 15000 with PL_EQUIPFLG_ONE_HIT */
    f32 defence = calcDefencePower();
    int damage = (int)dm.atk.power;
    if (plStatus & PL_STATUS_ATK_HAJIKARE) {
        damage = (int)(damage * 1.2f);
        if (dm.atk.kind == ATK_CK_WORK::ATK_KIND_WEAK)
            dm.atk.kind = ATK_CK_WORK::ATK_KIND_NOKE;
    }
    if (equipFlag & PL_EQUIPFLG_ONE_HIT) {
        damage = 15000;
    } else {
        damage = damage < 0 ? 0 : (damage > 8000 ? 8000 : damage);
        if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_DEFENCE)
            defence = 0.0f;
        damage -= (int)defence;
        f32 rate = 1.0f;
        if (spStatFlag & SP_STAT_DM)
            rate = spStatDm;
        if (spStatFlag & SP_STAT_DM_HALF)
            rate *= 0.5f;
        if (plStatus & PL_STATUS_NO_FLINCH)
            rate *= 1.5f;
        if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL)
            rate *= EmCtrl.criticalDmRate;
        rate *= dmRate;
        damage = (int)(damage * rate);
        if (dm.atk.type != ATK_CK_WORK::ATK_TYPE_L2) {
            if (basaraUpTime > 0)
                damage += 500;
        }
        damage = damage < 100 ? 100 : (damage > 8000 ? 8000 : damage);
    }
    if (dm.atk.power == 0.0f)
        damage = 0;
    if (check_EmPl()) {
        if ((dm.emflg & EMFLG_PL) && PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_NAME) == 1 && nameId != -1) {
            damage = (int)(damage * 1.05f);
            damage = damage < 100 ? 100 : (damage > 8000 ? 8000 : damage);
        }
        if (!(dm.emflg & EMFLG_PL)) { /* anyone but the player does a tenth of the damage, and only down to half of its health */
            damage = hp > initHp / 2 ? damage / 10 : 0;
        } else {
            if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK)
                damage = 40;
            if (emflg & EMFLG_FRIEND)
                damage = 0;
        }
    }
    lifeDownSet(damage);
    if ((dm.emflg & EMFLG_PL) && (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_KILL))
        lifeDownSet(HP_ALL);
    if (check_EmPl()) {
        if (dm.atk.basaraUpTime != 0) {
            basaraUpTime = dm.atk.basaraUpTime;
            if (plFlag & PLFLG_FEVER_2)
                basaraUpTime = dm.atk.basaraUpTime * 2;
        }
        if (dm.atk.type == ATK_CK_WORK::ATK_TYPE_L2)
            basaraUpKeizokuTime = 0;
    }
    setDamageEff();
    if (basaraUpTime != 0 && dm.atk.type != ATK_CK_WORK::ATK_TYPE_L2) {
        u32 bank = EmCtrl.dmSeBankNo;
        SndSE.seReq3D(bank, 190, getWMat2()[3], 0, 0, 0, 0);
    }
    if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK) {
        if (!(emflg & EMFLG_DIE_EVENT))
            return;
        setDmCnt(40);
    }
    setHitSe();
    /* being hit fills the gauge of the super combo too */
    int up = damage / 4;
    if (up < 12)
        up = 1;
    if (equipFlag & PL_EQUIPFLG_DM_GAUGE)
        up *= 3;
    addSuperComboGaugeNum += up;
    if (plFlag & PLFLG_CAMERA) {
        plFlag &= ~PLFLG_CAMERA;
        resetEvtCam();
    }
    if (check_EmPl()) {
        emplKind = PL_EMPL_ATTACK;
        /* The shots of Nouhime: only every third one makes the character flinch, none while it dodges */
        if (!(emflg & EMFLG_DIE_EVENT) && (dm.emflg & EMFLG_PL) && PlCtrl.pPl->getId() == LORD_NOUHIME && dm.atk.type == CPL_ATK_TYPE_L) {
            if (dmComboNum < 3 || (plStatus & PL_STATUS_KAIHI)) {
                if (plStatus & PL_STATUS_KAIHI)
                    dmComboNum--;
                nowDamage = 1;
                dmRepeat = 0;
                if (!(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_COMBO)) {
                    int add = 0;
                    u32 num = 1;
                    switch (dm.atk.type) {
                    case CPL_ATK_TYPE_RYUHA0:
                    case CPL_ATK_TYPE_RYUHA1:
                    case CPL_ATK_TYPE_RYUHA2:
                    case CPL_ATK_TYPE_RYUHA3:
                    case CPL_ATK_TYPE_RYUHA4:
                    case CPL_ATK_TYPE_RYUHA5:
                    case CPL_ATK_TYPE_RYUHA6:
                    case CPL_ATK_TYPE_RYUHA7:
                    case CPL_ATK_TYPE_RYUHA8:
                    case CPL_ATK_TYPE_RYUHA9:
                        add = 1;
                        break;
                    case CPL_ATK_TYPE_GUARD_HAJIKI:
                        num = 4;
                        break;
                    }
                    if (dm.emflg & EMFLG_PL) {
                        cPl *pl = PlCtrl.pPl;
                        /* A repeated hit (dmRepeat) counts one more for the combo with the fourth of the six weapons of every character,
                           and with the sixth weapon of these five */
                        if (pl->wepKind == 3)
                            add++;
                        if (pl->wepKind == 5) {
                            switch (pl->getId()) {
                            case LORD_KENSHIN:
                            case LORD_RANMARU:
                            case LORD_ITSUKI:
                            case LORD_XAVIER:
                            case LORD_TADAKATSU:
                                add++;
                                break;
                            }
                        }
                    }
                    if (dm.atk.type != ATK_CK_WORK::ATK_TYPE_L2 && basaraUpTime > 0) {
                        dmRepeat = 1;
                        num = 2;
                    }
                    if (basaraUpKeizokuTime >= 90)
                        num = 4;
                    if (basaraUpKeizokuTime >= 180)
                        num = 8;
                    conboCountSet(damage, dmRepeat == 1 ? num + add : num);
                }
                return;
            }
            dmComboNum = 0;
        }
        if (dm.emflg & EMFLG_PL) {
            if (nameId != -1 && (emflg & EMFLG_ENEMY) && id != EM_ID_PL_LAST) {
                u32 emId = uniqueId;
                EmCtrl.dmEmTime = 1800;
                EmCtrl.dmEmId = emId;
            }
            /* the hit counts for the combo of the player */
            dmRepeat = 0;
            if (!(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_COMBO)) {
                int add = 0;
                u32 num = 1;
                switch (dm.atk.type) {
                case CPL_ATK_TYPE_RYUHA0:
                case CPL_ATK_TYPE_RYUHA1:
                case CPL_ATK_TYPE_RYUHA2:
                case CPL_ATK_TYPE_RYUHA3:
                case CPL_ATK_TYPE_RYUHA4:
                case CPL_ATK_TYPE_RYUHA5:
                case CPL_ATK_TYPE_RYUHA6:
                case CPL_ATK_TYPE_RYUHA7:
                case CPL_ATK_TYPE_RYUHA8:
                case CPL_ATK_TYPE_RYUHA9:
                    add = 1;
                    break;
                case CPL_ATK_TYPE_GUARD_HAJIKI:
                    num = 4;
                    break;
                }
                if (dm.emflg & EMFLG_PL) {
                    cPl *pl = PlCtrl.pPl;
                    /* A repeated hit (dmRepeat) counts one more for the combo with the fourth of the six weapons of every character,
                       and with the sixth weapon of these five */
                    if (pl->wepKind == 3)
                        add++;
                    if (pl->wepKind == 5) {
                        switch (pl->getId()) {
                        case LORD_KENSHIN:
                        case LORD_RANMARU:
                        case LORD_ITSUKI:
                        case LORD_XAVIER:
                        case LORD_TADAKATSU:
                            add++;
                            break;
                        }
                    }
                }
                if (dm.atk.type != ATK_CK_WORK::ATK_TYPE_L2 && basaraUpTime > 0) {
                    if (dm.emflg & EMFLG_PL)
                        dmRepeat = 1;
                    num = 2;
                }
                if (basaraUpKeizokuTime >= 90)
                    num = 4;
                if (basaraUpKeizokuTime >= 180)
                    num = 8;
                conboCountSet(damage, dmRepeat == 1 ? num + add : num);
            }
            if (emflg & EMFLG_DIE_EVENT) {
                PlCtrl.pPl->addEmDieCounter++;
                EmCtrl.setExpItem(this, 500);
            }
        }
    }
    nowDamage = 1;
    if (emflg & EMFLG_DIE_EVENT) {
        /* defeated */
        if (resurrectNum > 0) {
            resurrectNum--;
            plResurrect();
        }
        if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_DIE) {
            hp = 0;
            emflg &= ~EMFLG_DIE_EVENT;
        }
        if (emflg & EMFLG_DIE_EVENT) {
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, this, 0);
            if ((plFlag & PLFLG_AIR) || ((seq & PL_SEQ_AIR) && !(dmStatus & PL_DMST_FLY_BOUND))) {
                padVibReq(PL_VIB_2, 40, 0, 192, 0, 0, NULL);
                fly_dm_moveY_set();
                setRno12(PL_RNO1_FLY_DIE, 0);
                plFlag |= PLFLG_AIR;
            } else {
                padVibReq(PL_VIB_2, 80, 0, 192, 0, 0, NULL);
                setRno12(PL_RNO1_DIE, 0);
            }
            return;
        }
    }
    /* The character takes the damage, but continues its action */
    if (plFlag & PLFLG_NO_REEL) {
        nowDamage = -1;
        padVibReq(PL_VIB_0, 15, 0, 0, 0, 0, NULL);
        return;
    }
    if (get_PlId() == LORD_TADAKATSU && ((plFlag & PLFLG_AIR) || ((seq & PL_SEQ_AIR) && !(dmStatus & PL_DMST_FLY_BOUND)))) {
        nowDamage = -1;
        padVibReq(PL_VIB_0, 15, 0, 0, 0, 0, NULL);
        return;
    }
    plPiyoCk();
    if (!check_EmPl() && (plStatus & PL_STATUS_NO_FLINCH)) {
        if (emflg & EMFLG_DIE_EVENT) {
            hp = 0;
            emflg &= ~EMFLG_DIE_EVENT;
        }
        nowDamage = -1;
        padVibReq(PL_VIB_0, 15, 0, 0, 0, 0, NULL);
        return;
    }
    if (!check_EmPl() && dm.atk.kind == ATK_CK_WORK::ATK_KIND_WEAK) {
        gamanDamage += dm.atk.power;
        gamanOn++;
        gamanTime = 60;
        gamanMax = 1300.0f;
        if (!(plFlag & PLFLG_PIYO) && !(dmStatus & PL_DMST_PIYO) && gamanDamage < gamanMax && (s8)gamanOn < 2) {
            padVibReq(PL_VIB_0, 15, 0, 0, 0, 0, NULL);
            nowDamage = -1;
            return;
        }
    }
    if (!check_EmPl()) {
        comboCounter = 0;
        comboTimer = 0;
    }
    padVibReq(PL_VIB_1, 30, 0, 0x80, 0, 0, NULL);
    effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, this, 0);
    if ((plFlag & PLFLG_AIR) || ((seq & PL_SEQ_AIR) && !(dmStatus & PL_DMST_FLY_BOUND))) {
        fly_dm_moveY_set();
        plFlag |= PLFLG_AIR;
        /* the flinch, by the kind of the attack: in the air, bouncing on the ground, standing */
        switch (dm.atk.kind) {
        case ATK_CK_WORK::ATK_KIND_WEAK:
        case ATK_CK_WORK::ATK_KIND_HAJIKI:
        case ATK_CK_WORK::ATK_KIND_RENDA:
        case ATK_CK_WORK::ATK_KIND_HIKIYOSE:
        case ATK_CK_WORK::ATK_KIND_SIBIRE:
        case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
            plGamanClear();
            setRno12(PL_RNO1_FLY_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_HIZA_TUKI:
            setRno12(PL_RNO1_HUTTOBI_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_YUKIDAMA:
            plGamanClear();
            setRno12(PL_RNO1_FLY_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_SIRI_MOTI:
            setRno12(PL_RNO1_HUTTOBI_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_HUTTOBI:
        case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
            setRno12(PL_RNO1_HUTTOBI_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_NOKE:
        case ATK_CK_WORK::ATK_KIND_DOWN:
        case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
        case ATK_CK_WORK::ATK_KIND_FLY:
        case ATK_CK_WORK::ATK_KIND_MEGUMI:
        case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
            setRno12(PL_RNO1_FLY_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_FLY_FAR:
            setRno12(PL_RNO1_HUTTOBI_DAMAGE, 0);
            break;
        default:
            setRno12(PL_RNO1_FLY_DAMAGE, 0);
            break;
        }
    } else if (dmStatus & PL_DMST_FLY_BOUND) {
        speedY = dmFlySpeedY2;
        gravity = dmFlyAddY2;
        if (get_PlId() == LORD_TADAKATSU) {
            setRno12(PL_RNO1_L_DAMAGE, 0);
            plFlag &= ~PLFLG_PIYO;
            return;
        }
        switch (dm.atk.kind) {
        case ATK_CK_WORK::ATK_KIND_WEAK:
        case ATK_CK_WORK::ATK_KIND_NOKE:
        case ATK_CK_WORK::ATK_KIND_DOWN:
        case ATK_CK_WORK::ATK_KIND_HAJIKI:
        case ATK_CK_WORK::ATK_KIND_RENDA:
        case ATK_CK_WORK::ATK_KIND_HIZA_TUKI:
        case ATK_CK_WORK::ATK_KIND_SIRI_MOTI:
        case ATK_CK_WORK::ATK_KIND_SIBIRE:
        case ATK_CK_WORK::ATK_KIND_MEGUMI:
        case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
        case ATK_CK_WORK::ATK_KIND_KUSI:
        case ATK_CK_WORK::ATK_KIND_SUITORI:
        case ATK_CK_WORK::ATK_KIND_HIKIYOSE2:
            plGamanClear();
            setRno12(PL_RNO1_BOUND_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
        case ATK_CK_WORK::ATK_KIND_FLY:
        case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
        case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
            setRno12(PL_RNO1_FLY_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_HUTTOBI:
        case ATK_CK_WORK::ATK_KIND_FLY_FAR:
            setRno12(PL_RNO1_HUTTOBI_DAMAGE, 0);
            break;
        default:
            setRno12(PL_RNO1_BOUND_DAMAGE, 0);
            break;
        }
    } else {
        speedY = dmFlySpeedY;
        gravity = dmFlyAddY;
        if (get_PlId() == LORD_TADAKATSU) {
            setRno12(PL_RNO1_L_DAMAGE, 0);
            plFlag &= ~PLFLG_PIYO;
            return;
        }
        switch (dm.atk.kind) {
        case ATK_CK_WORK::ATK_KIND_WEAK:
        case ATK_CK_WORK::ATK_KIND_RENDA:
        case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
            plGamanClear();
            setRno12(PL_RNO1_L_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_HIKIYOSE:
            plGamanClear();
            setRno12(PL_RNO1_HIKIYOSE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_HAJIKI:
            setRno12(PL_RNO1_HUTTOBI_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_HUTTOBI:
            setRno12(PL_RNO1_HUTTOBI_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_DOWN:
            setRno12(PL_RNO1_DOWN_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
        case ATK_CK_WORK::ATK_KIND_FLY:
        case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
            setRno12(PL_RNO1_FLY_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
            setRno12(PL_RNO1_HUTTOBI_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_FLY_FAR:
            setRno12(PL_RNO1_HUTTOBI_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_YUKIDAMA:
            plGamanClear();
            setRno12(PL_RNO1_FLY_DAMAGE, 0);
            break;
        case ATK_CK_WORK::ATK_KIND_SIBIRE:
            setRno12(PL_RNO1_SIBIRE_DAMAGE, 0);
            break;
        default:
            setRno12(PL_RNO1_L_DAMAGE, 0);
            break;
        }
    }
}

/* Vertical speed and gravity of a character that is hit in the air. */
void cPl::fly_dm_moveY_set()
{
    if (check_EmPl()) {
        speedY = dmFlySpeedY2;
        gravity = dmFlyAddY2;
    } else {
        speedY = 0.3f;
        gravity = 0.05f;
    }
}

int cPl::ckInvincible()
{
    if (paramSkillFlg & PARAM_SKILL_INVINCIBLE)
        return 1;
    if (getDmCnt() > 0)
        return 1;
    return 0;
}

void cPl::invincibleMove()
{
    if (invincibleTime > 0)
        invincibleTime--;
}

f32 cPl::calcDefencePower()
{
    f32 power = 0.0f;
    if (!(spStatFlag & SP_STAT_NO_DEFENCE)) {
        power = defBasePower * defBasePowerRate + defEquipPower;
        if (spStatFlag & SP_STAT_DEFENCE)
            power += spStatDef;
        power += defEquipPower2;
    }
    return power * defRate;
}

void cPl::resetWepMove()
{
    for (u32 i = 0; i < defaultWepNum; i++)
        plWep[i]->wepFlag |= cPlWep::WEP_FLAG_RESET_MOVE;
}

void cPl::setDefaultWepAttack(u8 no)
{
    for (u32 i = 0; i < defaultWepNum; i++) {
        if (plWep[i]->wepNo == no)
            plWep[i]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
    }
}

/* 1 = the motion has passed this frame in the last call of moveMotion(). */
int cPl::motFramePassCheck(f32 frame)
{
    f32 now = motion.motion[MOTION_HALF_0].frame;
    f32 old = motion.motion[MOTION_HALF_0].oldFrame;
    if (motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE)
        return isStepOverRv(old, now, frame);
    return isStepOverFw(old, now, frame);
}

void cPl::superComboStartCheck()
{
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    if ((emflg & EMFLG_DIE_EVENT) || (plFlag & PLFLG_UMA) || rno1 == PL_RNO1_EVENT)
        return;
    int stat;
    if (plStatus & (PL_STATUS_RYUHA | PL_STATUS_ATTACK))
        stat = getPlPadStat(&seq);
    else
        stat = getPlPadStat(NULL);
    if (stat == PL_PAD_STAT_SP_COMBO) {
        if (spCheck()) {
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, this, 0);
            setDmCnt(2);
            plFlag &= ~PLFLG_PIYO;
            setRno12(PL_RNO1_SP_PREPARE, 0);
            plPadInputClear();
            SndSE.seReq2D(plCoreBankNo, CORE_SE_SP_START, 0);
            set_motStopTimer(0);
        } else {
            plPadInputClear();
        }
    }
}

int cPl::spCheck()
{
    if (!spDownCk(100))
        return 0;
    if (plFlag & PLFLG_SP_COMBO)
        return 0;
    if (plStatus & PL_STATUS_SP_COMBO)
        return 0;
    if (plFlag & PLFLG_AIR)
        return 0;
    return 1;
}

/* Uses up a part of the super combo gauge, in percent of one full gauge. */
int cPl::spDown(u32 percent)
{
    int num;
    if (equipFlag & PL_EQUIPFLG_FREE_GAUGE)
        return 1;
    if (percent >= 100)
        num = maxSuperComboGauge;
    else
        num = maxSuperComboGauge / 100 * percent;
    spSub(num, 1);
    return 1;
}

/* The part of the super combo gauge that can be used now: with PL_EQUIPFLG_HP_GAUGE, health makes up for what is missing. */
static inline int getUsableGauge(cPl *pl)
{
    int max = pl->maxSuperComboGauge;

    if (pl->superComboGaugeStock != 0)
        return max;
    int have = pl->superComboGauge;
    if (have >= max)
        return max;
    if (pl->equipFlag & PL_EQUIPFLG_HP_GAUGE) {
        int rest = max - have;
        if (pl->hp >= rest)
            return max;
        return have + pl->hp;
    }
    return have;
}

/* 1 = this part of the super combo gauge is available. */
int cPl::spDownCk(u32 percent)
{
    int need;

    if (percent >= 100)
        need = maxSuperComboGauge;
    else
        need = maxSuperComboGauge / 100 * percent;
    return getUsableGauge(this) >= need;
}

/* 1 = the player can start this one of the two equipped special attacks now. */
int cPl::ck_ryuhaStart(u8 idx)
{
    if (!ck_ryuhaStartSub(idx))
        return 0;
    if (!plRyuhaOkCk(ryuhaNo[idx]))
        return 0;
    return 1;
}

int cPl::ck_ryuhaStartSub(u8 idx)
{
    if (ryuhaNo[idx] == RYUHA_NONE)
        return 0;
    if (!check_EmPl()) {
        int type = ryuhaNo[idx] + CPL_ATK_TYPE_RYUHA0;
        PL_ATTACK_SKILL *skill = &plSkill->attack[type];
        if (!spDownCk(skill->useGauge))
            return 0;
    }
    if (plFlag & PLFLG_NO_RYUHA)
        return 0;
    return 1;
}

int cPl::plRyuhaOkCk(u8)
{
    return 1;
}

/* Adds to the super combo gauge; the surplus goes into the next stock. 1 = the gauge and all stocks are full. */
int cPl::spAdd(int num)
{
    if (emflg & EMFLG_DIE_EVENT)
        return 0;
    if (rno1 == PL_RNO1_EVENT)
        return 0;
    if (superComboGaugeStock >= maxSuperComboGaugeStock && superComboGauge >= maxSuperComboGauge) {
        superComboGaugeStock = maxSuperComboGaugeStock;
        superComboGauge = maxSuperComboGauge;
        return 1;
    }
    num = (int)((f32)num * superComboGaugeRate);
    if (num == 0)
        return 0;
    superComboGauge += num;
    if (superComboGauge >= maxSuperComboGauge) {
        plSeReq2D(PL_SE_BANK_CORE, CORE_SE_GAUGE_FULL, 0, pos);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_GAUGE_FULL, pos);
        if (superComboGaugeStock >= maxSuperComboGaugeStock) {
            superComboGauge = maxSuperComboGauge;
            return 1;
        }
        superComboGaugeStock++;
        superComboGauge -= maxSuperComboGauge;
    }
    return 0;
}

/* Takes from the super combo gauge. useHp: with PL_EQUIPFLG_HP_GAUGE, health pays for what is missing. 1 = a stock was used up. */
int cPl::spSub(int num, u8 useHp)
{
    if (emflg & EMFLG_DIE_EVENT)
        return 0;
    if (rno1 == PL_RNO1_EVENT)
        return 0;
    if (equipFlag & PL_EQUIPFLG_FREE_GAUGE)
        return 0;
    if (num > maxSuperComboGauge)
        num = maxSuperComboGauge;
    if (superComboGaugeStock <= 0 && superComboGauge < num && useHp && (equipFlag & PL_EQUIPFLG_HP_GAUGE)) {
        hpSub(num - superComboGauge);
        superComboGauge = num;
    }
    if (num == 0)
        return 0;
    superComboGauge -= num;
    if (superComboGauge < 0) {
        if (superComboGaugeStock > 0) {
            superComboGaugeStock--;
            superComboGauge = maxSuperComboGauge + superComboGauge;
            return 1;
        }
        superComboGauge = 0;
        superComboGaugeStock = 0;
    }
    return 0;
}

void cPl::hpAdd(int num)
{
    if ((emflg & EMFLG_DIE_EVENT) || rno1 == PL_RNO1_EVENT || (spStatFlag & SP_STAT_NO_HP_ADD) ||
        (equipFlag & PL_EQUIPFLG_NO_HP_ADD))
        return;
    hp += num;
    if (hp > initHp)
        hp = initHp;
}

void cPl::hpSub(int num)
{
    if ((emflg & EMFLG_DIE_EVENT) || rno1 == PL_RNO1_EVENT)
        return;
    hp -= num;
    if (hp < 0)
        hp = 0;
}

void cPl::setSuperComboEnv()
{
}

void cPl::resetSuperComboEnv()
{
}

void cPl::setAttackHitEm(cEnemy *em)
{
    copyVec(attackHitEmData, em->getPartsPtr(0)->getWMat2()[3]);
}

void cPl::setDamageEff()
{
    if (check_EmPl()) {
        hit_mark_eff_call();
    } else {
        VEC ang = {0.0f, dm.effAng, 0.0f, 1.0f}; /* not used */
        u32 effNo;

        ang[0] = GameRand_set_sp1_1() * (PI / 2.0f);
        switch (dm.atk.type) {
        case ATK_CK_WORK::ATK_TYPE_TAMA:
            effNo = EFF_DAMAGE_TAMA;
            break;
        case cEmBase::EM_ATK_TYPE_B:
        case cEmBase::EM_ATK_TYPE_DASH:
            effNo = EFF_DAMAGE;
            break;
        case cEmBase::EM_ATK_TYPE_S:
        default:
            effNo = EFF_DAMAGE;
            break;
        }
        if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_NONE)
            effect_sys.emi_set(effNo, NULL, NULL, getPartsPtr(PL_PARTS_TORSO)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
    u32 guard = 0;
    switch (dm.atk.attr) {
    case ATK_CK_WORK::ATK_ATTR_FIRE:
        guard = PL_EQUIPFLG_NO_FIRE;
        break;
    case ATK_CK_WORK::ATK_ATTR_DARK:
        guard = PL_EQUIPFLG_NO_DARK;
        break;
    case ATK_CK_WORK::ATK_ATTR_THUNDER:
        guard = PL_EQUIPFLG_NO_THUNDER;
        break;
    case ATK_CK_WORK::ATK_ATTR_ICE:
        guard = PL_EQUIPFLG_NO_ICE;
        break;
    }
    if (!(equipFlag & guard))
        zokusei_mark_eff_call();
}

/* The trails of the weapons on this side (0 = right, 1 = left). */
void cPl::setWepZanzouEff(u8 no)
{
    cEFF_SYSTEM::EFF_KIND effKind = rno1 == PL_RNO1_EVENT ? cEFF_SYSTEM::EFF_KIND_EVENT : cEFF_SYSTEM::EFF_KIND_0;
    for (u32 i = 0; i < defaultWepNum; i++) {
        if (plWep[i]->wepNo == no && plWep[i]->zanzouOn) {
            u32 kind;
            if (no != 0)
                kind = zanzouKindSub;
            else
                kind = zanzouKind;
            for (u32 j = 0; j < plWep[i]->get_zanzouEffCallPartsNum(); j++) {
                u32 effNo = plWep[i]->getZanzouEffNo(kind, j);
                int parts = plWep[i]->getZanzouEffCallParts(kind, j);
                if (effNo != cPlWep::ZANZOU_EFF_NONE)
                    effect_sys.emi_set(effNo, NULL, NULL, plWep[i]->getPartsPtr(parts)->worldMat, plWep[i], 0,
                                       effKind, cEFF_SYSTEM::EMI_SET_KEEP, 2);
            }
        }
    }
}

/* The sound of a swing with a weapon that has an element. */
void cPl::setWepAtkSe(u32 seq)
{
    u32 no;
    switch (wepAttr) {
    case ATK_CK_WORK::ATK_ATTR_FIRE:
        no = 0xB6;
        break;
    case ATK_CK_WORK::ATK_ATTR_THUNDER:
        no = 0xB8;
        break;
    case ATK_CK_WORK::ATK_ATTR_ICE:
        no = 0xB7;
        break;
    case ATK_CK_WORK::ATK_ATTR_DARK:
        no = 0xB9;
        break;
    case -1:
    default:
        return;
    }
    if (seq & PL_SEQ_ATK_SE) {
        if (plFlag & PLFLG_UMA)
            SndSE.seReq3D(Game.get_pRoom()->get_plComBankNo(), no, getWMat2()[3], 0, 0, 0, 0);
        else
            SndSE.seReq3D(Game.get_pRoom()->get_plComBankNo(), no, pos, 0, 0, 0, 0);
    }
}

/* The angle between from and to, at this part of the turn (0 to 1). */
f32 cPl::Ang_mult_late(f32 to, f32 from, f32 rate)
{
    from = Adjust_theta(from);
    to = Adjust_theta(to);
    f32 diff = Adjust_theta(to - from);
    return Adjust_theta(from + diff * rate);
}

void cPl::resetEvtCam()
{
}

void cPl::setCamParam(f32 a, f32 b, f32 c, f32 d, f32 e)
{
    camParam[0] = a;
    camParam[1] = b;
    camParam[2] = c;
    camParam[3] = d;
    camParam[4] = e;
}

/* The effects of the num items that the player picked up in this frame (ComboRewardCtrl): health, gauge, experience, or
   one more weapon or rare item for the result. ItemBaseData_Tbl: how much an item gives; itemHpRate: additional health,
   in percent. */
void cPl::getItem(u8 num)
{
    effect_sys.emi_set(EFF_GET_ITEM, NULL, NULL, getPartsPtr(PL_PARTS_TORSO)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    for (u8 i = 0; i < num; i++) {
        s16 kind = ComboRewardCtrl.get_ItemData(i);
        switch (kind) {
        case ITEM_LIFE:
        case ITEM_LIFE_BIG:
            hpAdd(ItemBaseData_Tbl[kind] + ItemBaseData_Tbl[kind] / 100 * itemHpRate);
            plSeReq3D(PL_SE_BANK_PL, PL_SE_GET_ITEM, pos);
            Game.get_pRoom()->get_pCockpit()->getItem.setPop(kind);
            break;
        case ITEM_GAUGE:
        case ITEM_GAUGE_BIG:
            addItemGauge += ItemBaseData_Tbl[kind];
            plSeReq3D(PL_SE_BANK_PL, PL_SE_GET_ITEM, pos);
            Game.get_pRoom()->get_pCockpit()->getItem.setPop(kind);
            break;
        case ITEM_WEAPON:
            add_GetItemNum();
            plSeReq3D(PL_SE_BANK_PL, PL_SE_GET_WEAPON, pos);
            Game.get_pRoom()->get_pCockpit()->getItem.setPop(kind);
            break;
        case ITEM_LIFE_GAUGE:
            hpAdd(ItemBaseData_Tbl[ITEM_LIFE_BIG]);
            addItemGauge += ItemBaseData_Tbl[ITEM_GAUGE_BIG];
            plSeReq3D(PL_SE_BANK_PL, PL_SE_GET_ITEM, pos);
            Game.get_pRoom()->get_pCockpit()->getItem.setPop(kind);
            break;
        case ITEM_RARE:
            add_GetItemRareNum();
            plSeReq3D(PL_SE_BANK_PL, PL_SE_GET_WEAPON, pos);
            Game.get_pRoom()->get_pCockpit()->getItem.setPop(kind);
            break;
        case ITEM_EXP_500:
            PlCtrl.addExpEnemy(500);
            plSeReq3D(PL_SE_BANK_PL, PL_SE_GET_ITEM, pos);
            Game.get_pRoom()->get_pCockpit()->getItem.setPop(kind);
            break;
        case ITEM_EXP_100:
            PlCtrl.addExpEnemy(100);
            Game.get_pRoom()->get_pCockpit()->getItem.setPop(kind);
            break;
        case ITEM_EXP_50:
            PlCtrl.addExpEnemy(50);
            Game.get_pRoom()->get_pCockpit()->getItem.setPop(kind);
            break;
        case ITEM_EXP_10:
            PlCtrl.addExpEnemy(10);
            Game.get_pRoom()->get_pCockpit()->getItem.setPop(kind);
            break;
        }
    }
}

/* out[0] = a position on the ground in front of from[0]: at the distance dist, or at the wall in between, and from there
   back by 1.415 * r. */
void cPl::setWarpPos(f32 dist, f32, f32 r, MTX from, MTX out)
{
    VEC dir;
    VEC to;
    VEC unit;
    VEC hitPos;
    VEC start;
    VEC end;
    MTX rot;
    u32 hit;

    dir[0] = 0.0f;
    dir[1] = 0.0f;
    dir[2] = dist;
    dir[3] = 1.0f;
    sceVu0RotMatrixY(rot, unitMat, ang[1]);
    sceVu0ApplyMatrix(dir, rot[0], dir);
    capVu0NormalizeW(unit, dir);
    capVu0AddVectorXYZ(to, from[0], dir);
    u32 *poly = cAD.HitCheck(hit, from[0], to, ATARI_WALL_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        copyVec(to, hitPos);
    }
    capVu0ScaleVector(dir, unit, r * 1.415f);
    capVu0SubVectorXYZ(to, to, dir);
    copyVec(start, to);
    copyVec(end, to);
    start[1] += 50.0f;
    end[1] -= FLOOR_DEPTH;
    poly = cAD.HitCheck(hit, start, end, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        to[1] = hitPos[1];
    } else {
        to[1] = from[1][0];
    }
    copyVec(out[0], to);
}

int cPl::ck_PlFlag(u32 bit)
{
    return (ckPlFlagBits & bit) != 0;
}

void cPl::set_plAtkWork(ATK_CK_WORK *work, f32 range, CPL_ATK_TYPE type, int step, u8 hitSe)
{
    work->type = type;
    work->no = step;
    work->range = range;
    work->flag = getAtkFlagSub(type, step);
    calcAttackAttrSub(&work->attr, type);
    work->power = calcAttackPowerSub(&work->attr, type, step);
    work->basaraUpTime = plSkill->attack[type].basaraUpTime[step - 1];
    work->kind = getAtkKindSub(type, step);
    work->powerType = plPowerType;
    work->hitSe = hitSe;
    int no = atkParamNoTbl[type * ATTACK_STEP_MAX + step - 1];
    if (no != 0)
        work->param = atkParamTbl[no];
}

int cPl::plAtkCk(ATK_CK_WORK *work, f32 *start, f32 *end)
{
    int hit = Attack_ck(*this, start, end, *work);
    if (hit) {
        setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
        plStatus |= PL_STATUS_ATK_HIT;
    }
    return hit;
}

int cPl::pl_AttackCk(ATK_CK_WORK *work, f32 range, f32 *start, f32 *end, CPL_ATK_TYPE type, int step, u8 hitSe)
{
    set_plAtkWork(work, range, type, step, hitSe);
    return plAtkCk(work, start, end);
}

int cPl::getAtkKind()
{
    return getAtkKindSub((CPL_ATK_TYPE)nowAttackType, attackStep);
}

int cPl::getAtkKindSub(CPL_ATK_TYPE type, int step)
{
    return attackKind[type][step - 1];
}

int cPl::getAtkAttr()
{
    return getAtkAttrSub((CPL_ATK_TYPE)nowAttackType);
}

int cPl::getAtkAttrSub(CPL_ATK_TYPE type)
{
    if (get_PlId() == LORD_TADAKATSU && type == CPL_ATK_TYPE_FIRE_SHOT)
        return ATK_CK_WORK::ATK_ATTR_FIRE;
    PL_ATTACK_SKILL *skill = &plSkill->attack[type];
    if (skill->useAttr) {
        switch (plAttr) {
        case ATK_CK_WORK::ATK_ATTR_FIRE:
            return ATK_CK_WORK::ATK_ATTR_FIRE;
        case ATK_CK_WORK::ATK_ATTR_THUNDER:
            return ATK_CK_WORK::ATK_ATTR_THUNDER;
        case ATK_CK_WORK::ATK_ATTR_ICE:
            return ATK_CK_WORK::ATK_ATTR_ICE;
        case ATK_CK_WORK::ATK_ATTR_DARK:
            return ATK_CK_WORK::ATK_ATTR_DARK;
        }
    }
    return ATK_CK_WORK::ATK_ATTR_NONE;
}

int cPl::getAtkFlag()
{
    return getAtkFlagSub((CPL_ATK_TYPE)nowAttackType, attackStep);
}

int cPl::getAtkFlagSub(CPL_ATK_TYPE type, int step)
{
    int on = 0;
    int off = 0;

    switch (type) {
    case CPL_ATK_TYPE_L:
    case CPL_ATK_TYPE_JUMP_L:
    case CPL_ATK_TYPE_JUMP_H:
    case CPL_ATK_TYPE_GUARD_HAJIKI:
        if ((plFlag & PLFLG_CRITICAL) || (equipFlag & PL_EQUIPFLG_CRITICAL)) {
            if (!check_EmPl())
                on = ATK_CK_WORK::ATK_FLAG_CRITICAL;
        }
        break;
    }
    if (get_PlId() == LORD_MASAMUNE && (plStatus & PL_STATUS_SP_COMBO))
        on |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK | ATK_CK_WORK::ATK_FLAG_NO_GUARD;
    if (equipFlag & PL_EQUIPFLG_FRIEND) {
        on |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        off = ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
    }
    return (attackFlag[type][step - 1] | on) & ~off;
}

void cPl::calcAttackAttr(u8 *attr)
{
    calcAttackAttrSub(attr, (CPL_ATK_TYPE)nowAttackType);
}

/* attr[0] = ATK_ATTR, attr[1] = the sound (ATK_CK_WORK::attr, se) */
void cPl::calcAttackAttrSub(u8 *attr, CPL_ATK_TYPE type)
{
    u8 se;
    attr[0] = getAtkAttrSub(type);
    if (attr[0] == ATK_CK_WORK::ATK_ATTR_NONE && type != CPL_ATK_TYPE_GUARD_HAJIKI) {
        u8 weaponAttr = ATK_CK_WORK::ATK_ATTR_NONE;
        if (!(plFlag & PLFLG_NO_WEP_ATTR)) {
            switch (wepAttr) {
            case ATK_CK_WORK::ATK_ATTR_FIRE:
                weaponAttr = ATK_CK_WORK::ATK_ATTR_FIRE;
                break;
            case ATK_CK_WORK::ATK_ATTR_DARK:
                weaponAttr = ATK_CK_WORK::ATK_ATTR_DARK;
                break;
            case ATK_CK_WORK::ATK_ATTR_THUNDER:
                weaponAttr = ATK_CK_WORK::ATK_ATTR_THUNDER;
                break;
            case ATK_CK_WORK::ATK_ATTR_ICE:
                weaponAttr = ATK_CK_WORK::ATK_ATTR_ICE;
                break;
            }
        }
        attr[0] = weaponAttr;
    }
    switch (type) {
    case CPL_ATK_TYPE_JUMP_H:
        se = ATK_CK_WORK::ATK_SE_PL_JUMP_H;
        break;
    case CPL_ATK_TYPE_JUMP_L:
        se = ATK_CK_WORK::ATK_SE_PL_JUMP_L;
        break;
    case CPL_ATK_TYPE_L2:
        se = ATK_CK_WORK::ATK_SE_PL_L2;
        break;
    case CPL_ATK_TYPE_SP:
        se = ATK_CK_WORK::ATK_SE_PL_SP;
        break;
    case CPL_ATK_TYPE_RYUHA0:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA0;
        break;
    case CPL_ATK_TYPE_RYUHA1:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA1;
        break;
    case CPL_ATK_TYPE_RYUHA2:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA2;
        break;
    case CPL_ATK_TYPE_RYUHA3:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA3;
        break;
    case CPL_ATK_TYPE_RYUHA4:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA4;
        break;
    case CPL_ATK_TYPE_RYUHA5:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA5;
        break;
    case CPL_ATK_TYPE_RYUHA6:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA6;
        break;
    case CPL_ATK_TYPE_RYUHA7:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA7;
        break;
    case CPL_ATK_TYPE_RYUHA8:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA8;
        break;
    case CPL_ATK_TYPE_RYUHA9:
        se = ATK_CK_WORK::ATK_SE_PL_RYUHA9;
        break;
    case CPL_ATK_TYPE_GUARD_HAJIKI:
        se = ATK_CK_WORK::ATK_SE_PL_GUARD_HAJIKI;
        break;
    case CPL_ATK_TYPE_L:
    default:
        se = ATK_CK_WORK::ATK_SE_PL_L;
        break;
    }
    attr[1] = se;
}

f32 cPl::calcAttackPower(u8 *attr)
{
    return calcAttackPowerSub(attr, (CPL_ATK_TYPE)nowAttackType, attackStep);
}

/* The power of a step (from 1) of an attack: base power, weapon, attack and equipment are added up, the bonuses of the
   moment are factors. The second attack only has its own power. attr is not used. */
f32 cPl::calcAttackPowerSub(u8 *attr, CPL_ATK_TYPE type, int step)
{
    if (type == CPL_ATK_TYPE_L2)
        return plSkill->attack[type].power[step - 1];
    f32 power = atkBasePower * atkBasePowerRate;
    if (check_EmPl()) {
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_EMPL_POWER) == 1) {
            if (nameId != -1)
                power *= 0.95f;
            else
                power *= 1.1f;
        }
    }
    power += atkWepPower;
    power += plSkill->attack[type].power[step - 1];
    power += atkEquipPower;
    if (spStatFlag & SP_STAT_ATK)
        power += spStatAtk;
    if (spStatFlag & SP_STAT_ATK_HALF)
        power *= 0.5f;
    if (plFlag & PLFLG_ATK_UP) {
        f32 rate[6] = { 1.0f, 1.1f, 1.2f, 1.4f, 1.6f, 2.0f };
        if (atkUpLevel >= 0)
            power *= rate[atkUpLevel % 6];
    }
    power *= atkRate;
    if (type == CPL_ATK_TYPE_GUARD_HAJIKI && (equipFlag & PL_EQUIPFLG_HAJIKI_DOUBLE))
        power *= 2.0f;
    if (plFlag & PLFLG_DEVIL)
        power *= 2.0f;
    if (plFlag & PLFLG_FEVER)
        power *= EmCtrl.getFeverDamageRate();
    if (plFlag & PLFLG_FEVER_2)
        power *= EmCtrl.getFeverDamageRate();
    return power;
}

void cPl::plSeReq3D(u8 bank, u32 no, f32 *p)
{
    u32 seNo = no;
    int bankNo = get_plSeBankNo(bank);
    if (check_EmPl())
        seNo = change_plEmSeCode(bank, no);
    SndSE.seReq3D(bankNo, seNo, p, 0, 0, 0, 0);
}

void cPl::plSeReq2D(u8 bank, u32 no, int kind, f32 *p)
{
    int bankNo = get_plSeBankNo(bank);
    if (check_EmPl()) {
        no = change_plEmSeCode(bank, no);
        SndSE.seReq3D(bankNo, no, p, 0, 0, 0, 0);
    } else {
        SndSE.seReq2D(bankNo, no, kind);
    }
}

/* The sound bank for PL_SE_BANK_...; for a character of the AI one bank takes the place of the first four. */
int cPl::get_plSeBankNo(u8 bank)
{
    u32 no = 0xFFFFFFFF;
    switch (bank) {
    case PL_SE_BANK_PL:
        if (check_EmPl())
            no = plEmBankNo;
        else
            no = plBankNo;
        break;
    case PL_SE_BANK_USERYUHA:
        if (check_EmPl())
            no = plEmBankNo;
        else
            no = get_useryuhaBankNo();
        break;
    case PL_SE_BANK_RYUHA0:
        if (check_EmPl())
            no = plEmBankNo;
        else
            no = ryuhaBankNo[0];
        break;
    case PL_SE_BANK_RYUHA1:
        if (check_EmPl())
            no = plEmBankNo;
        else
            no = ryuhaBankNo[1];
        break;
    case PL_SE_BANK_WEP:
        no = wepBankNo;
        break;
    case PL_SE_BANK_CORE:
        no = plCoreBankNo;
        break;
    case PL_SE_BANK_PLCOM:
        no = plplComBankNo;
        break;
    case PL_SE_BANK_PLEMCOM:
        no = plemComBankNo;
        break;
    }
    return no;
}

/* A character of the AI has the sounds of its special attacks in the same bank as its other ones: from 100 on, 20 for each. */
int cPl::change_plEmSeCode(u8 bank, u32 no)
{
    u32 seNo = no;
    u8 ryuha = RYUHA_NONE;
    switch (bank) {
    case PL_SE_BANK_USERYUHA:
        ryuha = ryuhaNo[useryuhaIdx];
        break;
    case PL_SE_BANK_RYUHA0:
        ryuha = ryuhaNo[0];
        break;
    case PL_SE_BANK_RYUHA1:
        ryuha = ryuhaNo[1];
        break;
    }
    if (ryuha != RYUHA_NONE) {
        seNo = ryuha * 20 + 100 + no;
    }
    return seNo;
}

/* The sound in the sequence of the motion: five bits for the bank (5 to 12 = the special attacks 0 to 7), then the
   number in the bank. All bits set = none. */
void cPl::seqSEChk()
{
    u32 bank = motion.motion[MOTION_HALF_0].se >> 11;
    u32 no = motion.motion[MOTION_HALF_0].se & 0x7FF;
    if (bank == 0x1F || no == 0x7FF)
        return;
    u32 seBank;
    switch (bank) {
    case 0:
        seBank = PL_SE_BANK_CORE;
        break;
    case 1:
        seBank = PL_SE_BANK_PLCOM;
        break;
    case 2:
        seBank = PL_SE_BANK_PLEMCOM;
        break;
    case 4:
        seBank = PL_SE_BANK_PL;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12: {
        u32 idx = 0xFFFFFFFF;
        for (u16 i = 0; i < RYUHA_USE_MAX; i++) {
            if (bank - 5 == ryuhaNo[i]) {
                idx = i;
                break;
            }
        }
        if (idx == 0xFFFFFFFF)
            return;
        seBank = idx + PL_SE_BANK_RYUHA0;
        break;
    }
    case 13:
        seBank = PL_SE_BANK_WEP;
        break;
    default:
        return;
    }
    if (plFlag & PLFLG_UMA)
        plSeReq3D(seBank, no, getWMat2()[3]);
    else
        plSeReq3D(seBank, no, pos);
}

/* The sound of a light attack or an attack in the air that hits. kind: ATK_CK_WORK::hitSe. */
void cPl::getlAttackHitCode(s8 step, u32 rnd, u8 kind, u32 *bank, u32 *no)
{
    u32 b;
    u32 n;
    int id = get_PlId();
    if ((id == LORD_ITSUKI && kind != 9) || (id == LORD_KASUGA && wepKind == 5)) {
        b = wepBankNo;
        n = 8;
    } else {
        switch (kind) {
        case 0:
            b = plplComBankNo;
            n = getlAttackHitCodeOffset(step, rnd) + 25;
            break;
        case 1:
            b = plplComBankNo;
            n = getlAttackHitCodeOffset(step, rnd) + 29;
            break;
        case 2:
            b = plplComBankNo;
            n = getlAttackHitCodeOffset(step, rnd) + 33;
            break;
        case 3:
            b = plplComBankNo;
            n = getlAttackHitCodeOffset(step, rnd) + 37;
            break;
        case 4:
            b = plplComBankNo;
            n = 42;
            break;
        case 5:
            b = plplComBankNo;
            n = 44;
            break;
        case 6:
            b = plplComBankNo;
            n = 46;
            break;
        case 7:
            b = plplComBankNo;
            n = 48;
            break;
        case 8:
            b = plplComBankNo;
            n = 49;
            break;
        case 9:
        case 10:
        default:
            b = plplComBankNo;
            n = PLCOM_SE_HIT;
            break;
        }
    }
    *bank = b;
    *no = n;
}

int cPl::getlAttackHitCodeOffset(s8 step, u32 rnd)
{
    int ofs;
    if (step == 4)
        ofs = 2;
    else if (step == 8)
        ofs = 3;
    else
        ofs = rnd & 1;
    return ofs;
}

void cPl::getl2AttackHitCode(s8 step, u32 *bank, u32 *no)
{
    *bank = get_plSeBankNo(PL_SE_BANK_PLCOM);
    *no = l2AttackHitSe[step - 1];
}

void cPl::getRyuhaHitCode(u8 ryuha, s8 step, u32 *bank, u32 *no)
{
    *bank = get_plSeBankNo(ryuhaHitSe[ryuha][step - 1].bank);
    *no = ryuhaHitSe[ryuha][step - 1].no;
    if (get_PlId() == LORD_KENSHIN && ryuha == 3 && step == 1)
        *no += GameRnd() & 1;
}

/* The sound of a hit by the super combo of this character: bank and number. */
void cPl::getSpHitCode(s8 step, u32 *bank, u32 *no)
{
    u32 b;
    u32 n;
    switch (get_PlId()) {
    case LORD_MASAMUNE:
        b = plplComBankNo;
        n = step <= 5 ? 27 : 28;
        break;
    case LORD_NOBUNAGA:
        b = plplComBankNo;
        n = 27;
        break;
    case LORD_NOUHIME:
    case LORD_SHINGEN:
        b = plplComBankNo;
        n = 44;
        break;
    case LORD_ITSUKI:
        b = wepBankNo;
        n = 8;
        break;
    case LORD_MITSUHIDE:
        b = plplComBankNo;
        n = 30;
        break;
    default:
        b = plplComBankNo;
        n = 50;
        break;
    }
    *bank = b;
    *no = n;
}

/* The sound of the hit that the character has taken; it depends on the attack and on the attacker. */
void cPl::setHitSe()
{
    u32 bank;
    u32 no;
    cPl *pl = PlCtrl.pPl;
    u32 rnd = GameRnd() & 7;

    if (dm.emflg & EMFLG_PL) {
        pl = PlCtrl.pPl;
    } else if (dm.emflg & (EMFLG_EMPL | EMFLG_EMPL_WEP)) {
        pl = NULL;
        /* looks for the attacker in the active groups */
        for (u32 i = 0; i < EmCtrl.actGroupNum; i++) {
            cEmGroupInfo::EM_GROUP_INFO *group = EmCtrl.actGroup[i];
            for (u32 j = 0; j < group->infoNum; j++) {
                if (group->info[j].emId == dm.uniqueId) {
                    if (group->info[j].em)
                        pl = (cPl *)group->info[j].em;
                    break;
                }
            }
        }
        if (pl == NULL) {
            bank = plplComBankNo;
            SndSE.seReq3D(bank, PLCOM_SE_HIT, pos, 0, 0, 0, 0);
            return;
        }
    }
    bank = plplComBankNo;
    switch (dm.atk.se) {
    case ATK_CK_WORK::ATK_SE_SWORD:
        no = (GameRnd() & 1) + SE_HIT_SWORD;
        break;
    case ATK_CK_WORK::ATK_SE_SPEAR:
        no = (GameRnd() & 1) + SE_HIT_SPEAR;
        break;
    case ATK_CK_WORK::ATK_SE_WEP002:
        no = SE_HIT_WEP002;
        break;
    case ATK_CK_WORK::ATK_SE_WEP005:
        no = SE_HIT_WEP005;
        break;
    case ATK_CK_WORK::ATK_SE_WEP015:
        no = SE_HIT_WEP015;
        break;
    case ATK_CK_WORK::ATK_SE_WEP009:
        no = SE_HIT_WEP009;
        break;
    case ATK_CK_WORK::ATK_SE_WEP003:
        no = SE_HIT_WEP003;
        break;
    case ATK_CK_WORK::ATK_SE_ASHI:
        bank = Game.get_pRoom()->get_stageBankNo();
        no = STAGE_SE_HIT_ASHI;
        break;
    case ATK_CK_WORK::ATK_SE_KAMA:
        bank = Game.get_pRoom()->get_stageBankNo();
        no = STAGE_SE_HIT_KAMA;
        break;
    case ATK_CK_WORK::ATK_SE_WEP010:
        no = SE_HIT_WEP010;
        break;
    case ATK_CK_WORK::ATK_SE_UMA:
        no = SE_HIT_UMA;
        break;
    case ATK_CK_WORK::ATK_SE_SMALL_GEAR:
        no = STAGE_SE_HIT_SMALL_GEAR;
        bank = Game.get_pRoom()->get_stageBankNo();
        break;
    case ATK_CK_WORK::ATK_SE_GEAR:
        no = Game.get_pRoom()->scrNo == STAGE_TAKAMATSU ? STAGE_SE_HIT_GEAR_TAKAMATSU : STAGE_SE_HIT_GEAR;
        bank = Game.get_pRoom()->get_stageBankNo();
        break;
    case ATK_CK_WORK::ATK_SE_PL_L:
    case ATK_CK_WORK::ATK_SE_PL_JUMP_H:
    case ATK_CK_WORK::ATK_SE_PL_JUMP_L:
        pl->getlAttackHitCode(dm.atk.no, rnd, dm.atk.hitSe, &bank, &no);
        break;
    case ATK_CK_WORK::ATK_SE_PL_L2:
        pl->getl2AttackHitCode(dm.atk.no, &bank, &no);
        break;
    case ATK_CK_WORK::ATK_SE_PL_SP:
        pl->getSpHitCode(dm.atk.no, &bank, &no);
        break;
    case ATK_CK_WORK::ATK_SE_PL_RYUHA0:
    case ATK_CK_WORK::ATK_SE_PL_RYUHA1:
    case ATK_CK_WORK::ATK_SE_PL_RYUHA2:
    case ATK_CK_WORK::ATK_SE_PL_RYUHA3:
    case ATK_CK_WORK::ATK_SE_PL_RYUHA4:
    case ATK_CK_WORK::ATK_SE_PL_RYUHA5:
    case ATK_CK_WORK::ATK_SE_PL_RYUHA6:
    case ATK_CK_WORK::ATK_SE_PL_RYUHA7:
    case ATK_CK_WORK::ATK_SE_PL_RYUHA8:
    case ATK_CK_WORK::ATK_SE_PL_RYUHA9:
        pl->getRyuhaHitCode(dm.atk.se - ATK_CK_WORK::ATK_SE_PL_RYUHA0, dm.atk.no, &bank, &no);
        break;
    default:
        return;
    }
    SndSE.seReq3D(bank, no, pos, 0, 0, 0, 0);
}

void cPl::blur_set_KARI()
{
    blurTime = 0;
    blurStep = 1;
}

/* Lines over the screen. Started by blur_set_KARI(). */
void cPl::blur_move_KARI()
{
    VEC col;
    col[0] = 255.0f;
    col[1] = 255.0f;
    col[2] = 255.0f;
    col[3] = 12.0f;
    switch (blurStep) {
    case 1: /* starts at full strength */
        blurTime = 0;
        blurPower = 80;
        filter_sys.ReqBlurEffLines(101, 10, 80, 30, 100, 100, 0, 0, 1, 10, 0, 360, col);
        blurStep++;
        /* fall through */
    case 2: /* after 100 frames fades out */
        blurTime++;
        if ((s16)blurTime >= 100) {
            blurPower -= 2;
            blurPower = blurPower < 1 ? 1 : (blurPower > 80 ? 80 : blurPower);
            col[3] *= 0.1f;
            filter_sys.ReqBlurEffLines(2, 10, blurPower, 30, 100, 100, 0, 0, 1, 10, 0, 360, col);
        }
        if (blurPower <= 1)
            blurStep = 0;
        break;
    }
}

/* The light of the stage during a super combo. dark = 1: dark, with black fog; 0: a little brighter than the normal light. */
void cPl::setSpComboLight(u8 dark, int time)
{
    VEC col;
    VEC init;
    VEC add;

    if (check_EmPl())
        return;
    int id = get_PlId();
    if (dark) {
        add[0] = 0.2f;
        add[1] = 0.2f;
        add[2] = 0.2f;
        add[3] = 0.0f;
        switch (id) {
        case LORD_TOSHIIE:
        case LORD_MITSUHIDE:
            add[0] = add[1] = add[2] = 0.25f;
            break;
        case LORD_RANMARU:
            add[0] = add[1] = add[2] = add[3];
            break;
        }
        copyVec(col, add);
        WorldLight.SetFogCol(0, 0, 0, time);
    } else {
        add[0] = 0.25f;
        add[1] = 0.25f;
        add[2] = 0.25f;
        add[3] = 0.0f;
        WorldLight.GetInitAmbScr(init);
        /* FAKE: that a switch with three cases stood here is certain, what was in it is not; the three lords are taken from the switch above */
        switch (id) {
        case LORD_TOSHIIE:
        case LORD_MITSUHIDE:
        case LORD_RANMARU:
            break;
        }
        capVu0AddVectorXYZ(col, init, add);
    }
    WorldLight.SetAmbScr(col, time);
    for (int i = 0; i < cWorldLight::CHR_MAX; i++) {
        if (i != id)
            WorldLight.SetAmbChr(col, 15, time); /* a slip: 15 in place of i */
    }
}

void cPl::retSpComboLight(int time)
{
    VEC col;
    u8 r;
    u8 g;
    u8 b;

    if (check_EmPl())
        return;
    int id = get_PlId();
    WorldLight.GetInitFog(&r, &g, &b);
    WorldLight.SetFogCol(r, g, b, time);
    WorldLight.GetInitAmbScr(col);
    WorldLight.SetAmbScr(col, time);
    WorldLight.GetInitAmbChr(col);
    for (int i = 0; i < cWorldLight::CHR_MAX; i++) {
        if (i != id)
            WorldLight.SetAmbChr(col, i, time);
    }
}

void cPl::padVibReq(u8 kind, u32 time, u32 delay, u32 power, u32 from, u32 to, u8 *data)
{
    if (check_EmPl())
        return;
    switch (kind) {
    case PL_VIB_0:
        Vib.setVib0(time, delay);
        break;
    case PL_VIB_1:
        Vib.setVib1(time, power, delay);
        break;
    case PL_VIB_2:
        Vib.setVib2(time, power, delay);
        break;
    case PL_VIB_FADE:
        Vib.setVibFade(time, from, to, delay);
        break;
    case PL_VIB_DATA:
        Vib.setVibData(data);
        break;
    case PL_VIB_STOP:
        Vib.setVibStop();
        break;
    }
}

int cPl::ck_Moribund()
{
    return hp <= HP_MORIBUND;
}

void cPl::setlAtkStep()
{
    if (plStatusOld & PL_STATUS_L_ATTACK) {
        if (attackStep >= 8)
            attackStep = 0;
    } else {
        attackStep = 0;
    }
}

void cPl::pl_to_normal()
{
    if (plFlag & PLFLG_AIR)
        setRno12(PL_RNO1_JUMP_D, 0);
    else
        setRno12(PL_RNO1_WAIT, 0);
}

void cPl::dm_to_normal()
{
    if (plFlag & PLFLG_PIYO)
        setRno12(PL_RNO1_PIYO, 0);
    else
        setRno12(PL_RNO1_WAIT, 0);
}

void cPl::addExp(int num)
{
    exp += num + eqAddExp;
}

void cPl::plResurrect()
{
    hp = initHp;
    emflg &= ~EMFLG_DIE_EVENT;
    effect_sys.emi_set(EFF_RESURRECT, NULL, NULL, getPartsPtr(PL_PARTS_TORSO)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    plSeReq3D(PL_SE_BANK_CORE, CORE_SE_SP_START, pos);
}

void cPl::plPiyoCk()
{
    if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_PIYO) {
        if (!(equipFlag & PL_EQUIPFLG_NO_PIYO))
            plFlag |= PLFLG_PIYO;
    } else {
        plFlag &= ~PLFLG_PIYO;
    }
}

void cPl::plDmCancelActionCk()
{
    if (plFlag & PLFLG_PIYO)
        return;
    if (check_EmPl() && rno1 == PL_RNO1_L_DAMAGE)
        return;
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Counts num hits for the combo; damage is not used. basaraUp: the hits also fill the super combo gauge, the more the longer the combo is. */
void cPl::addComboCounter(u32 num, u32 damage, u32 basaraUp)
{
    int comboTbl[8] = { 1, 99, 199, 299, 399, 400, 100000, -1 };
    f32 rateTbl[8] = { 1.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 5.0f, -1.0f };

    addComboNum += num;
    int combo = comboCounter + get_addComboCounter();
    if (combo > COMBO_MAX)
        combo = COMBO_MAX;
    if (basaraUp) {
        int up = 80;
        f32 rate = 0.0f;
        for (u16 i = 0; comboTbl[i] > 0; i++) {
            if (combo <= comboTbl[i]) {
                rate = rateTbl[i];
                break;
            }
        }
        if (rate < 0.0f)
            rate = 0.0f;
        addSuperComboGaugeNum += (int)(up * rate);
    }
}

void cPl::set_wepAtkAdj(ATTACK_POS_SCALE_TYPE type)
{
    for (u16 i = 0; i < (u32)defaultWepNum; i++)
        plWep[i]->set_attackPosScaleType(type);
}

void cPl::set_SpStatData(_SPSTAT_DATA *data)
{
    for (u16 i = 0; data[i].stat != 0; i++)
        set_SpStatData_1(data[i].stat, data[i].num);
}

void cPl::set_SpStatData_1(u32 stat, f32 num)
{
    switch (stat) {
    case SP_STAT_DM:
        spStatDm *= num;
        break;
    case SP_STAT_DEFENCE:
        spStatDef += num;
        break;
    case SP_STAT_ATK:
        spStatAtk += num;
        break;
    case SP_STAT_SPEED:
        spStatSpeed *= num;
        break;
    case SP_STAT_HP_SUB:
        spStatHpSub += (int)num;
        break;
    case SP_STAT_GAUGE_SUB:
        spStatGaugeSub += (int)num;
        break;
    }
    spStatFlag |= stat;
}

/* The actions of the AI: each one presses the buttons that a player would press (padTrg, padOn, padBit).
   0 = the action continues in the next frame, 1 = it is finished. */
int cPl::set_lAttack(EMPL_ACTION *, int step)
{
    if (!(plFlag & PLFLG_GROUND))
        return 0;
    if (attackStep <= step) {
        padTrg |= PL_PAD_L_ATTACK;
        return 0;
    }
    return 1;
}

/* One of the two equipped special attacks. */
int cPl::set_RyuhaAttack(EMPL_ACTION *, u32 no)
{
    if (no >= 3)
        return 1;
    if (!ck_ryuhaStart(no))
        return 1;
    switch (emplActStep) {
    case 0: /* presses the button until the special attack starts */
        ryuhaSel = no;
        if (ryuhaSel == 0)
            padTrg |= PL_PAD_RYUHA0;
        else
            padTrg |= PL_PAD_RYUHA1;
        if (nowAttackType == ryuhaNo[(u8)ryuhaSel] + CPL_ATK_TYPE_RYUHA0)
            emplActStep++;
        break;
    case 1: /* until it ends */
        if (nowAttackType != ryuhaNo[(u8)ryuhaSel] + CPL_ATK_TYPE_RYUHA0)
            return 1;
        break;
    }
    return 0;
}

/* A jump, then the light attack in the air. */
int cPl::set_lJumpAttack(EMPL_ACTION *)
{
    if (spStatFlag & SP_STAT_NO_JUMP)
        return 0;
    switch (emplActStep) {
    case 0: /* presses the jump button */
        emplActTimer = 0;
        padTrg |= PL_PAD_JUMP;
        padTrg &= ~(PL_PAD_L_ATTACK | PL_PAD_L2_ATTACK);
        emplActStep++;
        break;
    case 1: /* keeps pressing it until the character is in the air */
        if (plFlag & PLFLG_AIR) {
            emplActStep = 2;
        } else {
            padTrg |= PL_PAD_JUMP;
            padTrg &= ~(PL_PAD_L_ATTACK | PL_PAD_L2_ATTACK);
        }
        break;
    case 2: /* presses the attack button as soon as the character falls, until it lands */
        if (plStatusOld & PL_STATUS_JUMP_D) {
            padTrg |= PL_PAD_L_ATTACK;
            padTrg &= ~PL_PAD_JUMP;
            if (plStatusOld & PL_STATUS_JUMP_LAND) {
                padTrg &= ~PL_PAD_L_ATTACK;
                return 1;
            }
            if (plFlag & PLFLG_GROUND) {
                padTrg &= ~PL_PAD_L_ATTACK;
                return 1;
            }
        } else {
            padTrg |= PL_PAD_JUMP;
            padTrg &= ~(PL_PAD_L_ATTACK | PL_PAD_L2_ATTACK);
        }
        if (plStatusOld & PL_STATUS_JUMP_LAND) {
            padTrg &= ~PL_PAD_L_ATTACK;
            return 1;
        }
        if (plFlag & PLFLG_GROUND) {
            padTrg &= ~PL_PAD_L_ATTACK;
            return 1;
        }
        break;
    case 3: /* never reached */
        if ((plStatusOld & PL_STATUS_JUMP_LAND) || (plFlag & PLFLG_GROUND)) {
            padTrg &= ~PL_PAD_L_ATTACK;
            return 1;
        }
        break;
    }
    return 0;
}

/* A jump, then the heavy attack in the air. */
int cPl::set_hJumpAttack(EMPL_ACTION *)
{
    if (spStatFlag & SP_STAT_NO_JUMP)
        return 0;
    switch (emplActStep) {
    case 0: /* presses the jump button */
        emplActTimer = 0;
        padTrg |= PL_PAD_JUMP;
        padTrg &= ~(PL_PAD_L_ATTACK | PL_PAD_L2_ATTACK);
        emplActStep++;
        break;
    case 1: /* keeps pressing it until the character is in the air */
        if (plFlag & PLFLG_AIR) {
            emplActStep = 2;
        } else if (!(plStatusOld & PL_STATUS_JUMP_U)) {
            padTrg |= PL_PAD_JUMP;
            padTrg &= ~(PL_PAD_L_ATTACK | PL_PAD_L2_ATTACK);
        }
        break;
    case 2: /* presses the attack button as soon as the character falls, until the attack starts */
        if (plStatusOld & PL_STATUS_JUMP_D) {
            padTrg |= PL_PAD_L2_ATTACK;
            padTrg &= ~PL_PAD_JUMP;
            if (nowAttackType == CPL_ATK_TYPE_JUMP_H) {
                padTrg &= ~PL_PAD_L2_ATTACK;
                emplActStep++;
            }
        } else if (!(plStatusOld & PL_STATUS_JUMP_U)) {
            padTrg |= PL_PAD_JUMP;
            padTrg &= ~(PL_PAD_L_ATTACK | PL_PAD_L2_ATTACK);
        }
        if (plStatusOld & PL_STATUS_JUMP_LAND) {
            padTrg &= ~PL_PAD_L2_ATTACK;
            return 1;
        }
        if (plFlag & PLFLG_GROUND) {
            padTrg &= ~PL_PAD_L2_ATTACK;
            return 1;
        }
        break;
    case 3: /* until the character lands */
        if ((plStatusOld & PL_STATUS_JUMP_LAND) || (plFlag & PLFLG_GROUND)) {
            padTrg &= ~PL_PAD_L2_ATTACK;
            return 1;
        }
        break;
    }
    return 0;
}

int cPl::set_Move(EMPL_ACTION *act)
{
    if (targetDist > act->range) {
        padBit |= PL_PAD_BIT_MOVE;
        return 0;
    }
    return 1;
}

/* The AI's action EMPL_ACT_GUARD: holds the guard button until no hit has been guarded for act->num frames. Returns 1
   when it is finished. It stops early, depending on the last hit it took (dm.atk): at once after an attack from the air
   or the last attack of a combo, after 20 frames for a special attack, after 10 for an attack from a horse. */
int cPl::set_Guard(EMPL_ACTION *act)
{
    if (plStatusOld & PL_STATUS_NO_GUARD) {
        kaihiDir = 0;
        return 1;
    }
    if (!(plStatusOld & PL_STATUS_GUARD)) {
        emplActTimer++;
        switch (dm.atk.type) {
        case CPL_ATK_TYPE_L:
            if ((u8)dm.atk.no >= 8) {
                kaihiDir = 0;
                return 1;
            }
            break;
        case CPL_ATK_TYPE_GUARD_HAJIKI:
            return 1;
        case CPL_ATK_TYPE_JUMP_L:
        case CPL_ATK_TYPE_JUMP_H:
            kaihiDir = 0;
            return 1;
        case CPL_ATK_TYPE_RYUHA0:
        case CPL_ATK_TYPE_RYUHA1:
        case CPL_ATK_TYPE_RYUHA2:
        case CPL_ATK_TYPE_RYUHA3:
        case CPL_ATK_TYPE_RYUHA4:
        case CPL_ATK_TYPE_RYUHA5:
        case CPL_ATK_TYPE_RYUHA6:
        case CPL_ATK_TYPE_RYUHA7:
        case CPL_ATK_TYPE_RYUHA8:
        case CPL_ATK_TYPE_RYUHA9:
        case CPL_ATK_TYPE_SP:
            if (emplActTimer > 20) {
                kaihiDir = 0;
                return 1;
            }
            break;
        case CPL_ATK_TYPE_UMA:
            if (emplActTimer > 10) {
                kaihiDir = 0;
                return 1;
            }
            break;
        case CPL_ATK_TYPE_FIRE_SHOT:
            if ((u8)dm.atk.no >= 8) {
                kaihiDir = 0;
                return 1;
            }
            break;
        default:
            if ((u8)dm.atk.no >= 8) {
                kaihiDir = 0;
                return 1;
            }
            break;
        }
    } else {
        emplActTimer = 0;
    }
    if (emplActTimer < act->num) {
        padBit = 0;
        padTrg = 0;
        padOn |= PL_PAD_GUARD;
        return 0;
    }
    kaihiDir = 0;
    return 1;
}

int cPl::set_Wait(EMPL_ACTION *act)
{
    emplActTimer++;
    if (emplActTimer < act->num) {
        padTrg = 0;
        padBit = 0;
        return 0;
    }
    return 1;
}

int cPl::set_Ukagai(EMPL_ACTION *)
{
    return 1;
}

/* Dodges to the left; the next three functions do the same in the other directions. */
int cPl::set_Kaihi_L(EMPL_ACTION *)
{
    if (plStatusOld & PL_STATUS_NO_GUARD) {
        kaihiDir = 0;
        return 1;
    }
    switch (emplActStep) {
    case 0: /* holds the guard button and sets the direction */
        padOn |= PL_PAD_GUARD;
        kaihiDir |= PL_KAIHI_L;
        emplActStep++;
        /* fall through */
    case 1: /* until the dodge starts */
        padOn |= PL_PAD_GUARD;
        if (plStatusOld & PL_STATUS_KAIHI)
            emplActStep++;
        return 0;
    case 2: /* until the dodge ends */
        if (plStatusOld & PL_STATUS_KAIHI)
            return 0;
        break;
    }
    kaihiDir = 0;
    return 1;
}

int cPl::set_Kaihi_R(EMPL_ACTION *)
{
    if (plStatusOld & PL_STATUS_NO_GUARD) {
        kaihiDir = 0;
        return 1;
    }
    switch (emplActStep) {
    case 0: /* as in set_Kaihi_L() */
        padOn |= PL_PAD_GUARD;
        kaihiDir |= PL_KAIHI_R;
        emplActStep++;
        /* fall through */
    case 1:
        padOn |= PL_PAD_GUARD;
        if (plStatusOld & PL_STATUS_KAIHI)
            emplActStep++;
        return 0;
    case 2:
        if (plStatusOld & PL_STATUS_KAIHI)
            return 0;
        break;
    }
    kaihiDir = 0;
    return 1;
}

int cPl::set_Kaihi_M(EMPL_ACTION *)
{
    if (plStatusOld & PL_STATUS_NO_GUARD) {
        kaihiDir = 0;
        return 1;
    }
    switch (emplActStep) {
    case 0: /* as in set_Kaihi_L() */
        padOn |= PL_PAD_GUARD;
        kaihiDir |= PL_KAIHI_M;
        emplActStep++;
        /* fall through */
    case 1:
        padOn |= PL_PAD_GUARD;
        if (plStatusOld & PL_STATUS_KAIHI)
            emplActStep++;
        return 0;
    case 2:
        if (plStatusOld & PL_STATUS_KAIHI)
            return 0;
        break;
    }
    kaihiDir = 0;
    return 1;
}

int cPl::set_Kaihi_B(EMPL_ACTION *)
{
    if (plStatusOld & PL_STATUS_NO_GUARD) {
        kaihiDir = 0;
        return 1;
    }
    switch (emplActStep) {
    case 0: /* as in set_Kaihi_L() */
        padOn |= PL_PAD_GUARD;
        kaihiDir |= PL_KAIHI_B;
        emplActStep++;
        /* fall through */
    case 1:
        padOn |= PL_PAD_GUARD;
        if (plStatusOld & PL_STATUS_KAIHI)
            emplActStep++;
        return 0;
    case 2:
        if (plStatusOld & PL_STATUS_KAIHI)
            return 0;
        break;
    }
    kaihiDir = 0;
    return 1;
}

/* Tests the condition of an if: 1 = true. */
int cPl::set_IF(EMPL_ACTION *act)
{
    switch (act->ifKind) {
    case EMPL_ACTION::EMPL_IF_DIST:
        return set_Dist_Ck(act);
    case EMPL_ACTION::EMPL_IF_ANG:
        return set_Ang_Ck(act);
    case EMPL_ACTION::EMPL_IF_RND:
        return set_Rnd_Ck(act);
    case EMPL_ACTION::EMPL_IF_HP_3:
    case EMPL_ACTION::EMPL_IF_HP_4:
        return set_Hp_Ck(act);
    }
    return 1;
}

/* Charges up, or not, at random (act->num). */
int cPl::set_Tame(EMPL_ACTION *act)
{
    switch (emplActStep) {
    case 0: /* presses the button */
        if (!set_Rnd_Ck(act))
            return 1;
        emplActStep++;
        padOn |= PL_PAD_TAME;
        break;
    case 1: /* until the charging ends */
        if (rno1 == PL_RNO1_TAME)
            return 0;
        return 1;
    }
    return 0;
}

int cPl::set_Rnd_Ck(EMPL_ACTION *act)
{
    return (int)GameRnd() < act->num;
}

int cPl::set_Ang_Ck(EMPL_ACTION *act)
{
    return Dest_ck(pos, ang[1], targetPos, act->range * (PI / 180.0f)) != 0;
}

int cPl::set_Dist_Ck(EMPL_ACTION *act)
{
    if (targetDist < act->range)
        return 1;
    return 0;
}

int cPl::set_Hp_Ck(EMPL_ACTION *act)
{
    int num = act->num;
    return hp * 100 / initHp < num;
}

int cPl::set_AtkHit_Ck(EMPL_ACTION *act)
{
    return (atkHitBitOld >> act->num) & 1;
}

int cPl::set_Next_tbl(EMPL_ACTION *act)
{
    return act->nextNo;
}

/* Starts a new list of actions: one of the eight in row no of the table. */
void cPl::setNowAct(u32 no, EMPL_ACTION **tbl)
{
    nowAct = tbl[no * 8 + (GameRnd() & 7)];
    resetEmplActTblNo();
}

void cPl::resetEmplActTblNo()
{
    emplActTblNo = 0;
    emplActStep = 0;
    emplActTimer = 0;
}

void cPl::addEmplActTblNo()
{
    emplActTblNo++;
    emplActStep = 0;
    emplActTimer = 0;
    atkHitBitOld = atkHitBit;
    atkHitBit = 0;
}

/* The index in the list after the endif (getMyIfElse: after the else) that belongs to the if with this number. */
int cPl::getMyIfEnd(u16 no)
{
    u16 i = 0;
    while (1) {
        if (nowAct[getEmplActTblNo() + i].act == EMPL_ACTION::EMPL_ACT_ENDIF &&
            nowAct[getEmplActTblNo() + i].ifNo == no) {
            i++;
            break;
        }
        if (nowAct[getEmplActTblNo() + i].act == EMPL_ACTION::EMPL_ACT_END)
            break;
        i++;
    }
    u16 base = getEmplActTblNo();
    base += i;
    return base;
}

int cPl::getMyIfElse(u16 no)
{
    u16 i = 0;
    while (1) {
        if (nowAct[getEmplActTblNo() + i].act == EMPL_ACTION::EMPL_ACT_ELSE &&
            nowAct[getEmplActTblNo() + i].ifNo == no) {
            i++;
            break;
        }
        if (nowAct[getEmplActTblNo() + i].act == EMPL_ACTION::EMPL_ACT_END)
            break;
        i++;
    }
    u16 base = getEmplActTblNo();
    base += i;
    return base;
}

int cPl::getEmplActTblNo()
{
    return emplActTblNo;
}

/* The AI plays the character: it chooses a list of actions and carries them out one after the other. */
void cPl::eplSubMove()
{
    if (rno1 == PL_RNO1_EVENT) {
        padOn = 0;
        return;
    }
    if (emflg & EMFLG_DIE_EVENT) {
        padTrg = 0;
        padOn = 0;
        padBit = 0;
        return;
    }
    if (emflg & EMFLG_FRIEND)
        plFirst = 0;
    else
        plFirst = 1;
    int isCancel = 0; /* 1 = the character may break off the flinch from a light hit to dodge */
    Search_Target();
    padOn = 0;
    if (plStatusOld & PL_STATUS_ATK_HIT)
        atkHitBit |= PL_ATKHIT_HIT;
    if (PlCtrl.pPl->dmStatus & PL_DMST_DOWN)
        atkHitBit |= PL_ATKHIT_PL_DOWN;
    else
        atkHitBit &= ~PL_ATKHIT_PL_DOWN;
    if (PlCtrl.pPl->plStatus & PL_STATUS_ATTACK)
        atkHitBit |= PL_ATKHIT_PL_ATTACK;
    else
        atkHitBit &= ~PL_ATKHIT_PL_ATTACK;
    if (!(PlCtrl.pPl->plStatus & PL_STATUS_ATTACK) && emplKind > PL_EMPL_ATTACK) {
        setNowAct(0, atkTbl[atkTblNo]);
        emplKind = PL_EMPL_ATTACK;
    }
    if ((dmStatusOld & (PL_DMST_FLY | PL_DMST_HUTTOBI)) && emplKind != PL_EMPL_FLY_KAIHI) {
        emplActWait = 2;
        emplKind = PL_EMPL_ATTACK;
        padTrg = 0;
        padOn = 0;
        padBit = 0;
    }
    if (kaihiTimer > 0)
        kaihiTimer--;
    /* The player attacks near the character, or the character is being hit: does it dodge? */
    if (emplKind == PL_EMPL_ATTACK && noKaihi == 0) {
        if (!(plStatusOld & PL_STATUS_DM)) {
            if (kaihiTimer == 0 && !(plFlag & PLFLG_FEVER) && (emBaseFlg & EMBASEFLG_TARGET_PL)
                && (PlCtrl.pPl->plStatus & PL_STATUS_ATTACK) && targetDist <= 40.0f && PlCtrl.pPl->getId() != LORD_NOUHIME) {
                kaihiTimer = kaihiTime;
                if (!(plFlag & PLFLG_AIR) && nowAct[getEmplActTblNo()].act != EMPL_ACTION::EMPL_ACT_RYUHA0
                    && nowAct[getEmplActTblNo()].act != EMPL_ACTION::EMPL_ACT_RYUHA1
                    && nowAct[getEmplActTblNo()].act != EMPL_ACTION::EMPL_ACT_L_JUMP_ATTACK
                    && nowAct[getEmplActTblNo()].act != EMPL_ACTION::EMPL_ACT_H_JUMP_ATTACK
                    && nowAct[getEmplActTblNo()].act != EMPL_ACTION::EMPL_ACT_GUARD) {
                    nowAct = kaihiTbl[atkTblNo][GameRnd() & 7];
                    emplKind = PL_EMPL_KAIHI;
                    if (dmStatusOld & PL_DMST_L)
                        isCancel = 1;
                    resetEmplActTblNo();
                    padTrg = 0;
                    padOn = 0;
                    padBit = 0;
                    kaihiDir = 0;
                }
            }
        } else {
            u8 battles = Game.data.player[Game.selectPlayerNo].battleCounter[Game.mode];
            if (battles >= 10)
                battles = 8;
            if (!(dmStatusOld & (PL_DMST_FLY | PL_DMST_HUTTOBI))) {
                if ((u32)Game.get_pRoom()->get_gameNonStopCnt() % kaihi_rate_tbl[battles] == 0 && id != EM_ID_PL_TOP + LORD_TADAKATSU
                    && motStopTimer == 0 && dm.atk.type != CPL_ATK_TYPE_SP) {
                    if (GameRnd() > kaihi_rand_tbl[battles]) {
                        nowAct = kaihi_tbl[GameRnd() % 5];
                        emplKind = PL_EMPL_KAIHI;
                        if (dm.emflg & EMFLG_PL) {
                            VEC camPos;
                            VEC camAng;
                            copyVec(camAng, CamWork.get_ang());
                            copyVec(camPos, CamWork.get_pos());
                            f32 dir = Adjust_theta(camAng[1] - ang[1]);
                            if (dm.atk.type != CPL_ATK_TYPE_SP)
                                setDmCnt(10);
                            if (dir >= -PI / 4 && dir <= PI / 4)
                                nowAct = kaihi_tbl[0];
                            else if (dir >= PI / 4 && dir <= PI * 3 / 4)
                                nowAct = kaihi_tbl[2];
                            else if (dir >= -PI * 3 / 4 && dir <= -PI / 4)
                                nowAct = kaihi_tbl[3];
                            else if ((dir >= -PI && dir <= -PI * 3 / 4) || (dir >= PI * 3 / 4 && dir <= PI))
                                nowAct = kaihi_tbl[1];
                            if (dm.atk.type != CPL_ATK_TYPE_SP && (GameRnd() & 1))
                                nowAct = kaihi_tbl[GameRnd() % 5];
                            if ((dm.emflg & EMFLG_PL) && PlCtrl.pPl->getId() == LORD_NOUHIME && dm.atk.type == CPL_ATK_TYPE_L)
                                nowAct = kaihi_tbl[0];
                        }
                        padTrg = 0;
                        padOn = 0;
                        padBit = 0;
                        kaihiDir |= PL_KAIHI_DM;
                        resetEmplActTblNo();
                    } else {
                        if (dm.atk.type != CPL_ATK_TYPE_SP)
                            setDmCnt(10);
                        nowAct = kaihiTbl[atkTblNo][GameRnd() & 7];
                        emplKind = PL_EMPL_KAIHI;
                        if (dmStatusOld & PL_DMST_L)
                            isCancel = 1;
                        resetEmplActTblNo();
                        padTrg = 0;
                        padOn = 0;
                        padBit = 0;
                        kaihiDir = 0;
                    }
                }
            } else if (kaihiTimer == 0 && !(plFlag & PLFLG_FEVER) && motStopTimer == 0 && dm.atk.type != CPL_ATK_TYPE_SP
                       && (u32)Game.get_pRoom()->get_gameNonStopCnt() % fly_kaihi_rate_tbl[battles] == 0) {
                nowAct = flyKaihiTbl[atkTblNo][GameRnd() & 7];
                emplActWait = 0;
                emplKind = PL_EMPL_FLY_KAIHI;
                resetEmplActTblNo();
                padTrg = 0;
                padOn = 0;
                padBit = 0;
            }
        }
    }
    /* the next action of the list */
    if (emplActWait > 0)
        emplActWait--;
    if (emplActWait == 0) {
        u32 no;
        switch (nowAct[getEmplActTblNo()].act) {
        case EMPL_ACTION::EMPL_ACT_L_ATTACK:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case EMPL_ACTION::EMPL_ACT_L_ATTACK_LAST:
            if (set_lAttack(&nowAct[getEmplActTblNo()], nowAct[getEmplActTblNo()].act))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_RYUHA0:
            if (set_RyuhaAttack(&nowAct[getEmplActTblNo()], 0))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_RYUHA1:
            if (set_RyuhaAttack(&nowAct[getEmplActTblNo()], 1))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_L_JUMP_ATTACK:
            if (set_lJumpAttack(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_H_JUMP_ATTACK:
            if (set_hJumpAttack(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_MOVE:
            if (set_Move(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_WAIT:
            if (set_Wait(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_GUARD:
            if (set_Guard(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_KAIHI_M:
            if (set_Kaihi_M(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_KAIHI_B:
            if (set_Kaihi_B(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_KAIHI_R:
            if (set_Kaihi_R(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_KAIHI_L:
            if (set_Kaihi_L(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_UKAGAI:
            if (set_Ukagai(&nowAct[getEmplActTblNo()]))
                addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_IF:
            if (set_IF(&nowAct[getEmplActTblNo()])) {
                addEmplActTblNo();
            } else {
                int next = getMyIfElse(nowAct[getEmplActTblNo()].ifNo);
                resetEmplActTblNo();
                emplActTblNo = next;
            }
            break;
        case EMPL_ACTION::EMPL_ACT_ELSE: {
            int next = getMyIfEnd(nowAct[getEmplActTblNo()].ifNo);
            resetEmplActTblNo();
            emplActTblNo = next;
            break;
        }
        case EMPL_ACTION::EMPL_ACT_TAME:
            if (!set_Tame(&nowAct[getEmplActTblNo()]))
                break;
            /* fall through */
        case EMPL_ACTION::EMPL_ACT_ENDIF:
            addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_FEVER:
            plFlag |= PLFLG_FEVER_2;
            addEmplActTblNo();
            break;
        case EMPL_ACTION::EMPL_ACT_NEXT:
            plFlag &= ~PLFLG_FEVER;
            no = set_Next_tbl(&nowAct[getEmplActTblNo()]);
            switch (nowAct[getEmplActTblNo()].num) {
            case 0:
                setNowAct(no, atkTbl[atkTblNo]);
                emplKind = PL_EMPL_ATTACK;
                break;
            case 1:
                setNowAct(no, atkTbl2[atkTblNo]);
                emplKind = PL_EMPL_ATTACK;
                break;
            case 2:
                setNowAct(no, kaihiTbl[atkTblNo]);
                emplKind++;
                break;
            case 3:
                setNowAct(no, flyKaihiTbl[atkTblNo]);
                emplKind++;
                break;
            }
            break;
        case EMPL_ACTION::EMPL_ACT_END:
            plFlag &= ~PLFLG_FEVER;
            setNowAct(0, atkTbl[atkTblNo]);
            emplKind = PL_EMPL_ATTACK;
            break;
        }
    }
    if (isCancel == 1 && !(plFlag & PLFLG_PIYO))
        checkPadChangeAction(NULL);
    /* who has no target or has to stay presses no button */
    if (emflg & EMFLG_FRIEND) {
        if ((!targetOn && !(emBaseFlg & EMBASEFLG_EVENT_ROOT)) || (emBaseFlg & EMBASEFLG_STAY)) {
            padTrg = 0;
            padOn = 0;
            padBit = 0;
        }
    } else if ((!targetOn && !(emBaseFlg & EMBASEFLG_EVENT_ROOT)) || (emBaseFlg & EMBASEFLG_STAY)) {
        if (getId() != EM_ID_PL_TOP + LORD_TADAKATSU && !(emBaseFlg & EMBASEFLG_STAY)) {
            padTrg = 0;
            padOn = 0;
            padBit = 0;
        }
    }
    if (emflg & EMFLG_EVENT_WAIT) {
        padTrg = 0;
        padOn = 0;
        padBit = 0;
        plStatus |= PL_STATUS_NO_TURN;
    }
    if (targetDist == 0.0f && (emBaseFlg & EMBASEFLG_STAY)) {
        if (emBaseFlg & EMBASEFLG_CLIP) {
            padTrg = 0;
            padOn = 0;
            padBit = 0;
            plStatus |= PL_STATUS_NO_TURN;
        } else if (emflg & EMFLG_ENEMY) {
            targetDist = get_Vu0LengthAB(getWMat2()[3], PlCtrl.pPl->pos);
            targetOn = 1;
            copyVec(movePos, PlCtrl.pPl->pos);
        }
    }
    if (plStatusOld & PL_STATUS_DM)
        padBit = 0;
}

/* The lists of actions of the AI: one file for each character. */
enum
{
    FILE_EMPL_ACT = 4012,
    EMPL_ACT_LIST_NUM = 8 /* lists in one row of a table; one of them is chosen at random */
};

/* Turns the offset of a list in the file into its address. */
static inline void addAddress(EMPL_ACTION *&act, u32 *&file)
{
    act = (EMPL_ACTION *)((u32)act + (u32)file);
}

/* The file: two numbers, then two sets of four tables, each table after the number of its rows. */
void cPl::eplAlgLoad()
{
    u32 *file = (u32 *)FileReadAlloc(plKind + FILE_EMPL_ACT, cMemory::HEAP_EM_PLAYER, NULL);
    u32 *p = file;
    u32 i;
    u32 j;
    u32 num;

    field_0x167e = *p++;
    kaihiTime = *p++;
    noKaihi = 0;
    for (i = 0; i < 2; i++) {
        num = *p++;
        atkTbl[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num * EMPL_ACT_LIST_NUM; j++, p++)
            addAddress(atkTbl[i][j], file);
        num = *p++;
        atkTbl2[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num * EMPL_ACT_LIST_NUM; j++, p++)
            addAddress(atkTbl2[i][j], file);
        num = *p++;
        kaihiTbl[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num * EMPL_ACT_LIST_NUM; j++, p++)
            addAddress(kaihiTbl[i][j], file);
        num = *p++;
        flyKaihiTbl[i] = (EMPL_ACTION **)p;
        for (j = 0; j < num * EMPL_ACT_LIST_NUM; j++, p++)
            addAddress(flyKaihiTbl[i][j], file);
    }
}

/* The time in which every hit but that of a second attack (ATK_TYPE_L2) costs the character more health and counts more for
   the combo. It pauses while the character flies, lies on the ground or is stunned. */
void cPl::moveBasaraUpTimer()
{
    if (!(dmStatusOld & (PL_DMST_FLY | PL_DMST_FLY_BOUND | PL_DMST_FALL | PL_DMST_DOWN | PL_DMST_HUTTOBI)) && !(plFlag & PLFLG_PIYO) && basaraUpTime > 0)
        basaraUpTime--;
    if (basaraUpTime > 0 && ((dmStatusOld & (PL_DMST_FLY | PL_DMST_FLY_BOUND | PL_DMST_FALL | PL_DMST_HUTTOBI)) || (plFlag & PLFLG_PIYO)))
        basaraUpKeizokuTime++;
    else
        basaraUpKeizokuTime = 0;
}

void cPl::plRevival()
{
    plStatus = plStatusOld = 0;
    dmStatus = dmStatusOld = 0;
    spStatFlag = 0;
    SpStat_data_clear();
    emflg &= ~EMFLG_DIE_EVENT;
    emflg &= ~EMFLG_DIE;
    hp = initHp;
    dm.isHit = 0;
    setRno12(PL_RNO1_WAIT, 0);
    ShowSignal();
    Initialize();
    for (int i = 0; i < WEP_MAX; i++) {
        if (plWep[i])
            plWep[i]->Initialize();
    }
}

void cPl::kageDispSet(u8 on)
{
    effect_sys.eff_disp(on, PL_EFF_KAGE_BODY, cEFF_SYSTEM::EFF_NONE, NULL, this);
    effect_sys.eff_disp(on, PL_EFF_KAGE_LIMB, cEFF_SYSTEM::EFF_NONE, NULL, this);
    effect_sys.eff_disp(on, PL_EFF_KAGE_BODY_2, cEFF_SYSTEM::EFF_NONE, NULL, this);
    effect_sys.eff_disp(on, PL_EFF_BIG_KAGE_BODY, cEFF_SYSTEM::EFF_NONE, NULL, this);
    effect_sys.eff_disp(on, PL_EFF_BIG_KAGE_LIMB, cEFF_SYSTEM::EFF_NONE, NULL, this);
    effect_sys.eff_disp(on, PL_EFF_BIG_KAGE_BODY_2, cEFF_SYSTEM::EFF_NONE, NULL, this);
}

/* Resets the count of the damage that the character has withstood without flinching. */
void cPl::plGamanClear()
{
    gamanDamage = 0.0f;
    gamanOn = 0;
    gamanTime = 0;
}

void cPl::plSpComboEndProc()
{
    setDmCnt(16);
}

void cPl::plRyuhaGaugeDown(u8 idx)
{
    if (ryuhaNo[idx] != RYUHA_NONE) {
        int type = ryuhaNo[idx] + CPL_ATK_TYPE_RYUHA0;
        PL_ATTACK_SKILL *skill = &plSkill->attack[type];
        spDown(skill->useGauge);
    }
}

u8 cPl::get_ryuhaIdx(u8 no)
{
    int idx = 0xFF;
    for (u8 i = 0; i < RYUHA_USE_MAX; i++) {
        if (no == ryuhaNo[i]) {
            idx = i;
            break;
        }
    }
    return idx;
}

/* The button of a special attack; 0 = it is not equipped. */
int cPl::get_RyuhaBatton(u8 no)
{
    u16 batton = 0;
    u16 tbl[2] = { PL_PAD_BIT_ATTACK, PL_PAD_BIT_ATTACK_2 };
    int idx = get_ryuhaIdx(no);
    if (idx != 0xFF)
        batton = tbl[idx];
    return batton;
}

int cPl::ck_ComboTimerStop()
{
    if ((plFlag & (PLFLG_DEVIL | PLFLG_COMBO_TIMER_STOP)) || (plStatus & PL_STATUS_COMBO_TIMER_STOP))
        return 1;
    return 0;
}

u32 cPl::get_addComboCounter()
{
    int num = addComboNum;
    if (equipFlag & PL_EQUIPFLG_COMBO_DOUBLE)
        num *= 2;
    if (plFlag & PLFLG_DEVIL)
        num *= 3;
    return num;
}
