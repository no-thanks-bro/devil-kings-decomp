/* The weapons of cPl11: the cannons in his hands (weapon 5: megaphones), the book of his special attack 1 and the gun on a stand of his super combo. */
#include "cObj.h"
#include "cPlWep1100.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cPl11.h"
#include "caplib.h"
#include "global.h"

/* cPlWep1100::subKind: which weapon it is */
enum
{
    WEP_HAND,
    WEP_RYUHA1, /* shown only in the special attack 1 */
    WEP_SP      /* shown only in the super combo */
};

enum
{
    MOT_RYUHA1 = 140,       /* of the player */
    EFF_WEP_SP = 0x24A,
    SEQ_WEP_HIDE = 0x40000000
};

cPlWep1100::cPlWep1100()
{
}

cPlWep1100::~cPlWep1100()
{
}

void cPlWep1100::Initialize()
{
    int partsNo[2] = {PL_PARTS_HAND_R, PL_PARTS_HAND_L};

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    if (subKind == WEP_HAND)
        attachParent(parentPl, partsNo[wepNo]);
    else if (subKind == WEP_RYUHA1)
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    switch (subKind) {
    case WEP_HAND:
    case WEP_RYUHA1:
        attackNum = 2;
        keep_AttackTbl(2);
        attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
        setAttackTbl(this, 0, 0, 4.0f, 0.0f, -3.0f, 3.0f);
        setAttackTbl(this, 1, 0, 4.0f, 0.0f, -3.0f, -3.0f);
        break;
    case WEP_SP:
        attackNum = 1;
        keep_AttackTbl(1);
        attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
        setAttackTbl(this, 0, 1, 10.0f, 0.0f, 0.0f, 0.0f);
        break;
    }
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_COM_SHOT;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_COM_SHOT;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 34;
    hitSe = 2;
}

void cPlWep1100::Release()
{
    commonRelease();
}

void cPlWep1100::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep1100::r0_move()
{
    switch (subKind) {
    case WEP_HAND:
        Show();
        if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_SP ||
            parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA1)
            Hide();
        r0_move0();
        break;
    case WEP_RYUHA1:
        Hide();
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA1)
            Show();
        r0_move0();
        break;
    case WEP_SP:
        r0_move1();
        break;
    }
}

void cPlWep1100::r0_move0()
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
        if (subKind == WEP_HAND) {
            if (seqCallfreeChk(parentPl->motion.motion[MOTION_HALF_0].seqFlag, SEQ_WEP_HIDE))
                Hide();
        }
        break;
    }
}

void cPlWep1100::r0_move1()
{
    switch (rno1) {
    case 0: /* hidden until the super combo starts */
        Hide();
        if (parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_SP)
            break;
        rno1++;
        /* fall through */
    case 1:
        rno1++;
        Show();
        motion.setMotion(motionPtr, parentPl->motion.motion[MOTION_HALF_0].motionNo, NULL, 0, sequencePtr,
                         parentPl->motion.motion[MOTION_HALF_0].motionNo, 0.0f, 0.0f,
                         parentPl->motion.motion[MOTION_HALF_0].flag);
        effect_sys.emi_set(EFF_WEP_SP, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 2: { /* until the super combo ends; hits up to frame 61 and from 259 on */
        if (parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_SP) {
            rno1 = 0;
            break;
        }
        motion.moveMotion();
        f32 frame = motion.motion[MOTION_HALF_0].frame;
        if ((frame >= 0.0f && frame <= 61.0f) || frame >= 259.0f)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    }
    }
    copyVec(pos, parentPl->pos);
    copyVec(ang, parentPl->ang);
    copyVec(cParts::scale, parentPl->cParts::scale);
}

void cPlWep1100::attackPosScale(u32 no, VEC &attackPos, ATK_CK_WORK &work)
{
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_JUMP_L) {
        switch (no) {
        case 0:
            attackPos[2] = 17.0f;
            work.range = 4.0f;
            break;
        case 1:
            attackPos[2] = 27.0f;
            work.range = 2.0f;
            break;
        }
    }
}
