/* The two guns of cPl04; also the hits of her kicks and punches. */
#include "cObj.h"
#include "cPlWep0400.h"
#include "cPl04.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "caplib.h"

cPlWep0400::cPlWep0400()
{
}

cPlWep0400::~cPlWep0400()
{
}

void cPlWep0400::Initialize()
{
    int partsNo[2] = {PL_PARTS_HAND_R, PL_PARTS_HAND_L};

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, partsNo[wepNo]);
    attackNum = 1;
    keep_AttackTbl(1); /* a slip: the special attack 5 uses four attack points (plWepCk) */
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 20.0f * 0.01f, 0.0f, 0.0f, 0.0f);
    zanzouEffCallPartsNum = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 4;
}

void cPlWep0400::Release()
{
    commonRelease();
}

void cPlWep0400::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* What hits instead of the bullets, see attack(): the right foot in the heavy attack in the air and in special attack 0,
   the long gun in 1, hands and right knee in 3, four points along the guns in 5, and in the super combo everything within
   60. */
void cPlWep0400::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        setAttackTbl(this, 0, 0, 20.0f * 0.01f, 0.0f, 0.0f, 0.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_H:
        attackPlPartsNo[0] = PL_PARTS_FOOT_R;
        setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 0.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA0:
        attackPlPartsNo[0] = PL_PARTS_FOOT_R;
        setAttackTbl(this, 0, 0, 8.0f, 0.0f, 0.0f, 6.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA1:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackPos(this, 0, 25.0f, 0.0f, 4.0f, 30.0f);
            break;
        case 2:
            setAttackPos(this, 0, 40.0f, 0.0f, 50.0f, 50.0f);
            break;
        case 3:
            setAttackPos(this, 0, 10.0f, 0.0f, 0.0f, 42.0f);
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA2:
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA3:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
            if (wepNo == 0)
                attackPlPartsNo[0] = PL_PARTS_HAND_R;
            if (wepNo == 1)
                attackPlPartsNo[0] = PL_PARTS_HAND_L;
            setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 1.0f);
            break;
        case 3:
            if (wepNo == 0)
                attackPlPartsNo[0] = PL_PARTS_KNEE_R;
            setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 1.0f);
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA4:
        setAttackTbl(this, 0, 0, 2.0f, 0.0f, 0.0f, 0.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA5:
        setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 8.0f);
        setAttackTbl(this, 1, 0, 4.0f, 0.0f, 0.0f, 16.0f);
        setAttackTbl(this, 2, 0, 4.0f, 0.0f, 0.0f, 24.0f);
        setAttackTbl(this, 3, 0, 4.0f, 0.0f, 0.0f, 32.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        setAttackTbl(this, 0, 0, 60.0f, 0.0f, 0.0f, 0.0f);
        break;
    }
}

/* Sets the attack points for the attack or motion of the moment. */
void cPlWep0400::plWepCk()
{
    zanzouEffCallPartsNum = 1;
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA2)
        zanzouEffCallPartsNum = 2;
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA5)
        attackNum = 4;
    else
        attackNum = 1;
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L || attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_RYUHA4)
        setAttackTbl(this, 0, 0, 20.0f * 0.01f, 0.0f, 0.0f, 0.0f);
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_UMA_L_ATTACK)
        setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 15.0f);
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_JUMP)
        setAttackTbl(this, 0, 0, 20.0f * 0.01f, 0.0f, 0.0f, 0.0f);
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_H_ATTACK_JUMP_LOOP) {
        attackPlPartsNo[0] = PL_PARTS_FOOT_R;
        setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 0.0f);
    }
    if (parentPl->motion.getMotionNo(MOTION_HALF_0) == cPl04::MOT_RYUHA1_SHOT ||
        parentPl->motion.getMotionNo(MOTION_HALF_0) == cPl04::MOT_RYUHA1_SHOT_END) {
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            setAttackPos(this, 0, 12.0f, 0.0f, 0.0f, 42.0f);
            break;
        }
    }
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == cPl04::MOT_COMBO + 2 && parentPl->get_attackStep() == 2)
        setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 1.0f);
}

/* Chooses what hits: a bullet, the gun itself, or a joint of the player. */
void cPlWep0400::attack()
{
    if (wepFlag & WEP_FLAG_SHOT) {
        if (wepNo == 0)
            r0_ATK0();
        if (wepNo == 1)
            r0_ATK0();
    }
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_JUMP_H) {
        if (wepNo == 0)
            r0_ATK2();
    }
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA0)
        r0_ATK2();
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA1)
        r0_ATK1();
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA3) {
        if (wepNo == 0)
            r0_ATK2();
        if (wepNo == 1)
            r0_ATK2();
    }
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_L2) {
        if (wepNo == 0)
            r0_ATK2();
        if (wepNo == 1)
            r0_ATK2();
    }
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA5)
        r0_ATK1();
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_SP)
        r0_ATK2();
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_UMA_L_ATTACK) {
        if (wepNo == 0)
            r0_ATK1();
        if (wepNo == 1)
            r0_ATK1();
    }
}

/* A bullet: hits the target at once if no wall is in between; there is no projectile. */
void cPlWep0400::r0_ATK0()
{
    VEC targetPos;
    VEC start;
    VEC end;
    SEARCH_TOBI_TARGET_DATA data;
    u16 partsNo;

    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_L ||
        parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_JUMP_L ||
        parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA4) {
        u8 all = ownMotion != 0;

        hitSe = 4;
        data.range = 80.0f * (PI / 180.0f);
        data.dist = 20.0f;
        cEnemyHuman *target = EmCtrl.SearchTobiTarget(*parentPl, data, partsNo, all);
        if (target == NULL) {
            data.range = 15.0f * (PI / 180.0f);
            data.dist = 120.0f;
            target = EmCtrl.SearchTobiTarget(*parentPl, data, partsNo, all);
            if (target == NULL)
                return;
        }
        copyVec(targetPos, getShotTargetParts(target, partsNo)->getWMat2()[3]);
        start[0] = parentPl->pos[0];
        start[1] = parentPl->pos[1] + 5.0f;
        start[2] = parentPl->pos[2];
        start[3] = 1.0f;
        end[0] = targetPos[0];
        end[1] = targetPos[1] + 5.0f;
        end[2] = targetPos[2];
        end[3] = 1.0f;
        if (cAD.HitCheck(start, end, ATARI_SHOT, 0) == 1)
            return;
        for (u32 i = 0; i < attackNum; i++) {
            ATK_CK_WORK work;

            parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)parentPl->get_nowAttackType(),
                                    parentPl->get_attackStep(), hitSe);
            if (Attack_ck(*this, targetPos, targetPos, work)) {
                hitEm = getAtkHitEmPtr(atkHitEmNum - 1);
                parentPl->setAttackHitEm(hitEm);
            }
        }
    }
}

/* Attacks with the gun itself. */
void cPlWep0400::r0_ATK1()
{
    VEC pos;
    VEC oldPos;
    u32 i = 0;

    if (!(wepFlag & WEP_FLAG_ATTACK))
        return;
    hitSe = 4;
    for (i = 0; i < attackNum; i++) {
        ATK_CK_WORK work;

        parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)parentPl->get_nowAttackType(),
                                parentPl->get_attackStep(), hitSe);
        cParts *parts = getPartsPtr(attackPartsNo[i]);
        copyVec(pos, attackPos[i]);
        if (attackPosScaleType != cPl::ATTACK_POS_SCALE_TYPE_L)
            attackPosScale(i, pos, work);
        sceVu0ApplyMatrix(oldPos, parts->get_oldWMat()[0], pos);
        sceVu0ApplyMatrix(pos, parts->getWMat2()[0], pos);
        if (Attack_ck(*this, pos, oldPos, work))
            parentPl->setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
    }
}

/* Attacks with a joint of the player: a hand, a knee or a foot (attackPlPartsNo). */
void cPlWep0400::r0_ATK2()
{
    VEC pos;
    VEC oldPos;
    u32 i = 0;

    if (!(wepFlag & WEP_FLAG_ATTACK))
        return;
    hitSe = 10;
    for (i = 0; i < attackNum; i++) {
        ATK_CK_WORK work;

        parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)parentPl->get_nowAttackType(),
                                parentPl->get_attackStep(), 9);
        cParts *parts = parentPl->getPartsPtr((int)attackPlPartsNo[i]);
        copyVec(pos, attackPos[i]);
        if (attackPosScaleType != cPl::ATTACK_POS_SCALE_TYPE_L)
            attackPosScale(i, pos, work);
        sceVu0ApplyMatrix(oldPos, parts->get_oldWMat()[0], pos);
        sceVu0ApplyMatrix(pos, parts->getWMat2()[0], pos);
        if (Attack_ck(*this, pos, oldPos, work))
            parentPl->setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
    }
}
