#include "cObj.h"
#include "cPlWep0312.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "libgraph.h"
#include "main.h"

enum
{
    EFF_ZANZOU = 0xC5
};

/* The motions of the player that it has too */
enum
{
    MOT_SP_COMBO = 110,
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
    attachParent(parentPl, PL_PARTS_BODY);
    attackNum = 1;
    keep_AttackTbl(1); /* a slip: it uses four places (plWepCk) */
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 5.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_ZANZOU;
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

/* Its motion follows that of the player when the sequence asks for it. In the style 1 and in the super combo four places
   strike. */
void cPlWep0312::plWepCk()
{
    u8 motNo = 0;
    u32 seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;

    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA1
        || parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_SP)
        attackNum = 4;
    else
        attackNum = 1;
    u32 plMotNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
    if (plMotNo == MOT_RYUHA1)
        motNo = MOT_RYUHA1;
    if (plMotNo == MOT_SP_COMBO)
        motNo = MOT_SP_COMBO;
    if (seqCallfreeChk(seq, PL_SEQ_EFF))
        motion.setMotion(motionPtr, motNo, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
}

/* In the style 4 the first part strikes, else the parts from 2 on; attackPartsNo is not used. */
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
