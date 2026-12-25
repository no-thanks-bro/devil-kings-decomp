/* The sword of cPl14; weapon 5 is a ladle. */
#include "cObj.h"
#include "cPlWep1400.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "libgraph.h"

enum
{
    EFF_ZANZOU = 0x2F0
};

cPlWep1400::cPlWep1400()
{
}

cPlWep1400::~cPlWep1400()
{
}

void cPlWep1400::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, PL_PARTS_HAND_R);
    attackNum = 2;
    keep_AttackTbl(2); /* a slip: the special attack 3 uses three attack points (plWepCk) */
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 10.0f, 0.0f, 8.0f, 10.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_ZANZOU;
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

void cPlWep1400::Release()
{
    commonRelease();
}

void cPlWep1400::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* The attack points are relative to the player, not to the blade (attack()). Usually one in front of her; special attack
   3 has three, one in front and one on each side; the super combo hits everything within 40, 80 or 60, depending on its
   part (subKind). */
void cPlWep1400::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 5.0f, 10.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_H:
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 15.0f, 10.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA1:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            attackRange[0] = 15.0f;
            attackPos[0][0] = 0.0f;
            attackPos[0][1] = 10.0f;
            attackPos[0][2] = 15.0f;
            break;
        case 2:
            attackRange[0] = 14.0f;
            attackPos[0][0] = 0.0f;
            attackPos[0][1] = 10.0f;
            attackPos[0][2] = 5.0f;
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA2:
        attackRange[0] = 14.0f;
        attackPos[0][0] = 0.0f;
        attackPos[0][1] = 10.0f;
        attackPos[0][2] = 5.0f;
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA3:
        setAttackTbl(this, 0, 0, 24.0f, 0.0f, 0.0f, 30.0f);
        setAttackTbl(this, 1, 0, 24.0f, 30.0f, 0.0f, 24.0f);
        setAttackTbl(this, 2, 0, 24.0f, -30.0f, 0.0f, 24.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        switch (subKind) {
        case SP_REACH_40:
            setAttackTbl(this, 0, 0, 40.0f, 0.0f, 0.0f, 0.0f);
            break;
        case SP_REACH_80:
            setAttackTbl(this, 0, 0, 80.0f, 0.0f, 0.0f, 0.0f);
            break;
        case SP_REACH_60:
            setAttackTbl(this, 0, 0, 60.0f, 0.0f, 0.0f, 0.0f);
            break;
        }
        break;
    }
}

void cPlWep1400::plWepCk()
{
    attackNum = 1;
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA3)
        attackNum = 3;
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L) {
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 8.0f, 10.0f);
    }
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_JUMP) {
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 5.0f, 10.0f);
    }
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_H_ATTACK_JUMP_LOOP) {
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 15.0f, 10.0f);
    }
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_UMA_L_ATTACK) {
        setAttackTbl(this, 0, 0, 8.0f, 0.0f, 0.0f, -15.0f);
    }
}

/* On horseback the attack points are relative to the weapon, otherwise to the player. */
void cPlWep1400::attack()
{
    VEC pos;
    VEC oldPos;
    u32 i = 0;
    u32 j = 0;

    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_UMA_L_ATTACK) {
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
