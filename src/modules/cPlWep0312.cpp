/* The cloak of cPl03 in his special attacks 1 and 4 and in his super combo, where it hits enemies. */
#include "cObj.h"
#include "cPlWep0312.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "libgraph.h"
#include "main.h"

/* The motions that the cloak shares with the player */
enum
{
    MOT_RYUHA1 = 150
};

cPlWep0312::cPlWep0312()
{
}

cPlWep0312::~cPlWep0312()
{
}

void cPlWep0312::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, PL_PARTS_NECK);
    attackNum = 1;
    keep_AttackTbl(1); /* a slip: up to four attack points are used (plWepCk) */
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 5.0f);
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
    hitSe = 9;
}

void cPlWep0312::Release()
{
    commonRelease();
}

void cPlWep0312::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* Changes the tables, as cPlWep0300 does. */
void cPlWep0312::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA1:
        setAttackTbl(this, 0, 5, 5.0f, 0.0f, 0.0f, 0.0f);
        setAttackTbl(this, 1, 4, 5.0f, 0.0f, 0.0f, 0.0f);
        setAttackTbl(this, 2, 3, 5.0f, 0.0f, 0.0f, 0.0f);
        setAttackTbl(this, 3, 2, 5.0f, 0.0f, 0.0f, 0.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA4:
        setAttackTbl(this, 0, 0, 20.0f, 0.0f, 0.0f, 3.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackTbl(this, 0, 5, 5.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 4, 5.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 2, 3, 5.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 3, 2, 5.0f, 0.0f, 0.0f, 0.0f);
            break;
        case 2:
            setAttackTbl(this, 0, 5, 8.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 4, 8.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 2, 3, 8.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 3, 2, 8.0f, 0.0f, 0.0f, 0.0f);
            break;
        }
        break;
    }
}

/* When the sequence of the player asks for it, starts the motion that belongs to the player's. The special attack 1
   and the super combo have four attack points. */
void cPlWep0312::plWepCk()
{
    u8 motionNo = 0;
    u32 seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;

    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA1
        || parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_SP)
        attackNum = 4;
    else
        attackNum = 1;
    u32 plMotNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
    if (plMotNo == MOT_RYUHA1)
        motionNo = MOT_RYUHA1;
    if (plMotNo == PL_MOT_SP_COMBO)
        motionNo = PL_MOT_SP_COMBO;
    if (seqCallfreeChk(seq, PL_SEQ_EFF))
        motion.setMotion(motionPtr, motionNo, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
}

/* The special attack 4 hits with the first joint, the others with the joints from 2 on; attackPartsNo is not used. */
void cPlWep0312::attack()
{
    u32 i = 0;

    if (wepFlag & WEP_FLAG_ATTACK) {
        for (i = 0; i < attackNum; i++) {
            VEC pos;
            VEC oldPos;
            ATK_CK_WORK work;
            cParts *parts;

            parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)parentPl->get_nowAttackType(),
                                    parentPl->get_attackStep(), hitSe);
            if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA4)
                parts = getPartsPtr(i);
            else
                parts = getPartsPtr(i + 2);
            copyVec(pos, attackPos[i]);
            if (attackPosScaleType != cPl::ATTACK_POS_SCALE_TYPE_L)
                attackPosScale(i, pos, work);
            sceVu0ApplyMatrix(oldPos, parts->get_oldWMat()[0], pos);
            sceVu0ApplyMatrix(pos, parts->getWMat2()[0], pos);
            if (Attack_ck(*this, pos, oldPos, work))
                parentPl->setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
        }
    }
}
