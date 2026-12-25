/* The two bladed stars of cPl09; weapon 5: two records. */
#include "cObj.h"
#include "cPlWep0900.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"

/* cPl::plEventFileCode: the cutscenes in which the weapons do not follow the motions of the player: he is defeated (0x7A2),
   or he is an enemy (0x7A6) */
enum
{
    EVENT_7A2 = 0x7A2,
    EVENT_7A6 = 0x7A6
};

enum
{
    SEQ_HIDE = 0x40000000 /* a bit of _Motion::seqFlag */
};

/* The trails, by cPl::zanzouKind (the left weapon: zanzouKindSub) */
enum
{
    EFF_ZANZOU = 0x160,
    EFF_ZANZOU_2 = 0x9F,
    EFF_ZANZOU_3 = 0x88,
    EFF_ZANZOU_4 = 0x1D3
};

cPlWep0900::cPlWep0900()
{
}

cPlWep0900::~cPlWep0900()
{
}

void cPlWep0900::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    if (wepNo != 0)
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    else
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 1, 7.0f, 0.0f, 0.0f, 5.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 1;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    zanzouEff[1][0].partsNo = 1;
    zanzouEff[1][0].effNo = EFF_ZANZOU_2;
    zanzouEff[2][0].partsNo = 1;
    zanzouEff[2][0].effNo = EFF_ZANZOU_3;
    zanzouEff[3][0].partsNo = 1;
    zanzouEff[3][0].effNo = EFF_ZANZOU_4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 3;
}

void cPlWep0900::Release()
{
    commonRelease();
}

void cPlWep0900::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* Plays the motion with the number of the player's motion, in two cutscenes and in special attack 3 the motion 0 (right) or
   1 (left). The left weapon is hidden while the player glides. */
void cPlWep0900::r0_move()
{
    alpha = parentPl->alpha;
    if (wepFlag & WEP_FLAG_RESET_MOVE)
        rno1 = 0;
    if (parentPl->state & OBJ_SHOW)
        Show();
    else
        Hide();
    if (wepNo != 0 && (parentPl->plStatus & PL_STATUS_KAKKU))
        Hide();
    switch (rno1) {
    case 0: {
        int motionNo;
        int fileCode = parentPl->plEventFileCode;
        if (parentPl->rno1 == PL_RNO1_EVENT && (fileCode == EVENT_7A6 || fileCode == EVENT_7A2))
            motionNo = wepNo != 0;
        else if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA3)
            motionNo = wepNo != 0;
        else if (wepNo != 0)
            motionNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
        else
            motionNo = getSetMotNo();
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f,
                         parentPl->motion.motion[MOTION_HALF_0].flag);
        rno1 = 1;
    }
        /* fall through */
    case 1:
        motion.moveMotion();
        if (seqCallfreeChk(parentPl->motion.motion[MOTION_HALF_0].seqFlag, SEQ_HIDE))
            Hide();
        break;
    }
}

/* For the right weapon the motions of standing and running are swapped. */
int cPlWep0900::getSetMotNo()
{
    int motionNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;

    switch (motionNo) {
    case PL_MOT_WAIT:
        return PL_MOT_RUN;
    case PL_MOT_RUN:
        return PL_MOT_WAIT;
    }
    return motionNo;
}

void cPlWep0900::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        if (no == 0) {
            pos[2] = 12.0f;
            work.range = 9.0f;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        if (no == 0)
            work.range = 8.0f;
        break;
    }
}
