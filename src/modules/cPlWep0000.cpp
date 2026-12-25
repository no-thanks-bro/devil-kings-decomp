/* The spear of cPl00. Weapon 5, a swordfish, has a motion of its own. */
#include "cObj.h"
#include "cPlWep0000.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "libgraph.h"
#include "main.h"

enum
{
    EFF_ZANZOU = 0x277,
    EFF_WEP5 = 0x46B
};

enum
{
    WEP_KIND_MOTION = 5 /* the weapon that has a motion of its own */
};

cPlWep0000::cPlWep0000()
{
}

cPlWep0000::~cPlWep0000()
{
}

void cPlWep0000::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    if (wepNo != 0)
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    else
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    attackNum = 3;
    keep_AttackTbl(3);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 0.0f);
    setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 10.0f);
    setAttackTbl(this, 2, 0, 5.0f, 0.0f, 0.0f, 15.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    if (parentPl->get_WepKind() == WEP_KIND_MOTION)
        zanzouEff[0][0].effNo = ZANZOU_EFF_NONE;
    else
        zanzouEff[0][0].effNo = EFF_ZANZOU;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = ZANZOU_EFF_NONE;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 1;
}

void cPlWep0000::Release()
{
    commonRelease();
}

void cPlWep0000::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0000::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA3:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 12.0f);
            setAttackTbl(this, 2, 0, 5.0f, 0.0f, 0.0f, 18.0f);
            break;
        case 2:
            setAttackTbl(this, 0, 0, 7.0f, 0.0f, 0.0f, 8.0f);
            setAttackTbl(this, 1, 0, 7.0f, 0.0f, 0.0f, 12.0f);
            setAttackTbl(this, 2, 0, 7.0f, 0.0f, 0.0f, 18.0f);
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 10.0f, 15.0f);
        setAttackTbl(this, 1, 0, 24.0f, 0.0f, 10.0f, 32.0f);
        setAttackTbl(this, 2, 0, 35.0f, 0.0f, 10.0f, 46.0f);
        break;
    }
}

/* Sets the attack points of the light attacks and of the heavy attack in the air. Starts the motion of weapon 5 again when it has ended
   or the sequence of the player asks for it; in a cutscene it stays at its start. */
void cPlWep0000::plWepCk()
{
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L) {
        setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 0.0f);
        setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 12.0f);
        setAttackTbl(this, 2, 0, 5.0f, 0.0f, 0.0f, 18.0f);
    }
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_JUMP) {
        setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 0.0f);
        setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 12.0f);
        setAttackTbl(this, 2, 0, 5.0f, 0.0f, 0.0f, 18.0f);
    }
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_H_ATTACK_JUMP_LOOP) {
        setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 0.0f);
        setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 12.0f);
        setAttackTbl(this, 2, 0, 5.0f, 0.0f, 0.0f, 18.0f);
    }
    if (ownMotion == 0 && parentPl->get_WepKind() == WEP_KIND_MOTION) {
        motion.setMotion(motionPtr, 0, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        ownMotion = 1;
        ownMotionTime = GameRnd() % 20 + 40;
        seReq = 1;
        effect_sys.emi_set(EFF_WEP5, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
    u32 seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;
    if (parentPl->rno1 != PL_RNO1_EVENT) {
        if (parentPl->get_WepKind() == WEP_KIND_MOTION && seqCallfreeChk(seq, PL_SEQ_EFF_2)) {
            motion.setMotion(motionPtr, 0, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
            motion.moveMotion();
        }
    } else {
        if (parentPl->get_WepKind() == WEP_KIND_MOTION) {
            motion.setMotion(motionPtr, 0, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
            motion.moveMotion();
        }
    }
}

/* Plays the motion of weapon 5; during the super combo it is cut short after 40 to 59 frames. */
void cPlWep0000::r0_move()
{
    if (parentPl->rno1 == PL_RNO1_EVENT)
        return;
    if (parentPl->get_WepKind() == WEP_KIND_MOTION && ownMotion == 1) {
        if (parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_SP) {
            if (motion.moveMotion() == _Motion::STATE_END)
                ownMotion = 0;
        } else {
            motion.moveMotion();
            if (--ownMotionTime == 0)
                ownMotion = 0;
        }
    }
}

/* In the super combo the attack points are relative to the player, otherwise to the weapon. */
void cPlWep0000::attack()
{
    VEC pos;
    VEC oldPos;
    u32 i = 0;
    u32 j = 0;

    if (parentPl->motion.motion[MOTION_HALF_0].motionNo != PL_MOT_SP_COMBO) {
        if (!(wepFlag & WEP_FLAG_ATTACK))
            return;
        for (j = 0; j < attackNum; j++) {
            ATK_CK_WORK work;
            VEC oldPos;
            VEC pos;
            int type;
            int step;

            if (wepStatus & WEP_STATUS_OWN_ATTACK) {
                type = ownAttackType;
                step = ownAttackStep;
            } else {
                type = parentPl->get_nowAttackType();
                step = parentPl->get_attackStep();
            }
            parentPl->set_plAtkWork(&work, attackRange[j], (cPl::CPL_ATK_TYPE)type, step, hitSe);
            cParts *parts = getPartsPtr(attackPartsNo[j]);
            copyVec(pos, attackPos[j]);
            if (attackPosScaleType != cPl::ATTACK_POS_SCALE_TYPE_L)
                attackPosScale(j, pos, work);
            sceVu0ApplyMatrix(oldPos, parts->get_oldLMat()[0], pos);
            sceVu0ApplyMatrix(pos, parts->getWMat2()[0], pos);
            if (Attack_ck(*this, pos, oldPos, work))
                parentPl->setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
        }
    } else {
        if (!(wepFlag & WEP_FLAG_ATTACK))
            return;
        for (i = 0; i < attackNum; i++) {
            ATK_CK_WORK work;

            parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)parentPl->get_nowAttackType(),
                                    parentPl->get_attackStep(), hitSe);
            oldPos = parentPl->pos;
            pos = parentPl->pos;
            copyVec(pos, attackPos[i]);
            if (attackPosScaleType != cPl::ATTACK_POS_SCALE_TYPE_L)
                attackPosScale(i, pos, work);
            sceVu0ApplyMatrix(oldPos, parentPl->get_oldWMat()[0], pos);
            sceVu0ApplyMatrix(pos, parentPl->getWMat2()[0], pos);
            if (Attack_ck(*this, pos, oldPos, work))
                parentPl->setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
        }
    }
}
