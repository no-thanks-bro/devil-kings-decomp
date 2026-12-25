/* The long gun of the special attack 1 of cPl04. */
#include "cObj.h"
#include "cPlWep0406.h"
#include "cPl04.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "caplib.h"

cPlWep0406::cPlWep0406()
{
}

cPlWep0406::~cPlWep0406()
{
}

void cPlWep0406::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 8.0f, 0.0f, 0.0f, 0.0f);
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 34;
    hitSe = 4;
}

void cPlWep0406::Release()
{
    commonRelease();
}

void cPlWep0406::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* The attack point is relative to the player, not to the gun. */
void cPlWep0406::attack()
{
    if (wepNo == 1) {
        ATK_CK_WORK work;
        VEC oldPos;
        VEC pos;

        parentPl->set_plAtkWork(&work, attackRange[0], (cPl::CPL_ATK_TYPE)parentPl->get_nowAttackType(),
                                parentPl->get_attackStep(), hitSe);
        pos = parentPl->pos;
        copyVec(pos, attackPos[0]);
        sceVu0ApplyMatrix(oldPos, parentPl->get_oldWMat()[0], pos);
        sceVu0ApplyMatrix(pos, parentPl->getWMat2()[0], pos);
        if (Attack_ck(*this, pos, oldPos, work)) {
            hitEm = getAtkHitEmPtr(atkHitEmNum - 1);
            parentPl->setAttackHitEm(hitEm);
        }
    }
}

void cPlWep0406::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

void cPlWep0406::plWepCk()
{
    if (parentPl->motion.getMotionNo(MOTION_HALF_0) == cPl04::MOT_RYUHA1 ||
        parentPl->motion.getMotionNo(MOTION_HALF_0) == cPl04::MOT_RYUHA1_LONG_SHOT ||
        parentPl->motion.getMotionNo(MOTION_HALF_0) == cPl04::MOT_RYUHA1_END ||
        parentPl->motion.getMotionNo(MOTION_HALF_0) == cPl04::MOT_RYUHA1_SHOT ||
        parentPl->motion.getMotionNo(MOTION_HALF_0) == cPl04::MOT_RYUHA1_SHOT_END) {
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackPos(this, 0, 25.0f, 0.0f, 4.0f, 30.0f);
            break;
        case 2:
            setAttackPos(this, 0, 40.0f, 0.0f, 50.0f, 50.0f);
            break;
        case 3:
            setAttackPos(this, 0, 40.0f, 0.0f, 50.0f, 50.0f);
            break;
        }
    }
}
