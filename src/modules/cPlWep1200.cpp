/* The great sword of cPl12, and the jar in his left hand (subKind 1). */
#include "cObj.h"
#include "cPlWep1200.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"

/* The trails, by cPl::zanzouKind (the left weapon: zanzouKindSub) */
enum
{
    EFF_ZANZOU = 0x284,
    EFF_ZANZOU_2 = 0x2EA
};

/* rno1 of the jar */
enum
{
    R1_HIDE,
    R1_START,
    R1_SHOW
};

cPlWep1200::cPlWep1200()
{
}

cPlWep1200::~cPlWep1200()
{
}

void cPlWep1200::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    if (subKind == 1)
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    else if (wepNo != 0)
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    else
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    attackNum = 2;
    keep_AttackTbl(2);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 8.0f, 0.0f, 0.0f, 6.0f);
    setAttackTbl(this, 1, 0, 8.0f, 0.0f, 0.0f, 16.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_ZANZOU_2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 0;
}

void cPlWep1200::Release()
{
    commonRelease();
}

void cPlWep1200::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep1200::r0_move()
{
    switch (subKind) {
    case 0:
        r0_move0();
        break;
    case 1:
        r0_move1();
        break;
    }
}

void cPlWep1200::r0_move0()
{
    if (wepFlag & WEP_FLAG_RESET_MOVE)
        rno1 = 0;
    switch (rno1) {
    case 0:
        motion.setMotion(motionPtr, parentPl->motion.motion[MOTION_HALF_0].motionNo, NULL, 0, sequencePtr,
                         parentPl->motion.motion[MOTION_HALF_0].motionNo, 0.0f, 0.0f,
                         parentPl->motion.motion[MOTION_HALF_0].flag);
        rno1 = 1;
        /* fall through */
    case 1:
        motion.moveMotion();
        break;
    }
}

/* The jar, shown only while the sequence of the player asks for it. */
void cPlWep1200::r0_move1()
{
    u32 seq;

    switch (rno1) {
    case R1_HIDE:
        Hide();
        seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;
        if (!(seq & PL_SEQ_EFF))
            break;
        rno1++;
        /* fall through */
    case R1_START:
        rno1++;
        motion.setMotion(motionPtr, parentPl->motion.motion[MOTION_HALF_0].motionNo, NULL, 0, sequencePtr,
                         parentPl->motion.motion[MOTION_HALF_0].motionNo, 0.0f, 0.0f,
                         parentPl->motion.motion[MOTION_HALF_0].flag);
        /* fall through */
    case R1_SHOW:
        Show();
        seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & PL_SEQ_EFF)
            break;
        rno1 = R1_HIDE;
        Hide();
        break;
    }
}

/* Larger attack points for the first light attack on foot and for the one in the air. */
void cPlWep1200::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_L:
        if (parentPl->plFlag & PLFLG_UMA)
            break;
        if (work.no == 1) {
            switch (no) {
            case 0:
                pos[2] = 4.0f;
                work.range = 12.0f;
                break;
            case 1:
                pos[2] = 14.0f;
                work.range = 12.0f;
                break;
            }
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        switch (no) {
        case 0:
            pos[2] = 8.0f;
            work.range = 9.0f;
            break;
        case 1:
            pos[2] = 20.0f;
            work.range = 9.0f;
            break;
        }
        break;
    }
}
