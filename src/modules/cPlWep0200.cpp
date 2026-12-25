/* The two spears of cPl02 and, with the weapons 3 to 5, the guards on his arms; also the hits of his kicks. */
#include "cObj.h"
#include "cPlWep0200.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "global.h"

enum /* WepKind */
{
    WEP_KIND_SPIN = 4,  /* its head turns around the shaft */
    WEP_KIND_TURNED = 5 /* the one in the right hand is held at an angle */
};

enum
{
    EFF_ZANZOU = 0x60
};

cPlWep0200::cPlWep0200()
{
}

cPlWep0200::~cPlWep0200()
{
}

void cPlWep0200::Initialize()
{
    /* The joints of the player that the weapons are attached to */
    int partsNo[4] = {PL_PARTS_HAND_R, PL_PARTS_HAND_L, PL_PARTS_ELBOW_R, PL_PARTS_ELBOW_L};

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, partsNo[wepNo]);
    attackNum = 2;
    keep_AttackTbl(2);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 4.0f);
    setAttackTbl(this, 1, 0, 4.0f, 0.0f, 0.0f, 12.0f);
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
    hitSe = 1;
}

void cPlWep0200::Release()
{
    commonRelease();
}

void cPlWep0200::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* The two attack points on the spear, larger or farther out than normal in the air and in the special attacks 0, 2 and 3.
   In the steps 2 and 3 of special attack 3 the right foot hits instead (attack()). */
void cPlWep0200::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 6.0f);
        setAttackTbl(this, 1, 0, 10.0f, 0.0f, 0.0f, 16.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_H:
        setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 4.0f);
        setAttackTbl(this, 1, 0, 10.0f, 0.0f, 0.0f, 12.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA0:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 10.0f);
            setAttackTbl(this, 1, 0, 10.0f, 0.0f, 0.0f, 20.0f);
            break;
        case 2:
            setAttackTbl(this, 1, 0, 15.0f, 0.0f, 0.0f, 20.0f);
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA2:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 5.0f);
            setAttackTbl(this, 1, 0, 10.0f, 0.0f, 0.0f, 20.0f);
            break;
        case 2:
            attackPartsNo[0] = 0;
            attackRange[0] = 6.0f;
            attackPos[1][0] = -20.0f; /* a slip: this sets x of the second attack point instead of the first */
            attackPos[0][1] = 0.0f;
            attackPos[0][2] = 0.0f;
            attackPos[0][3] = 1.0f;
            setAttackTbl(this, 1, 0, 6.0f, -20.0f, 0.0f, 0.0f);
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA3:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 15.0f);
            setAttackTbl(this, 1, 0, 5.0f, 0.0f, 0.0f, 20.0f);
            break;
        case 2:
            attackPlPartsNo[0] = PL_PARTS_FOOT_R;
            setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 0.0f);
            break;
        case 3:
            attackPlPartsNo[0] = PL_PARTS_FOOT_R;
            setAttackTbl(this, 0, 0, 10.0f, 0.0f, 0.0f, 0.0f);
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA4:
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 4.0f);
        setAttackTbl(this, 1, 0, 4.0f, 0.0f, 0.0f, 12.0f);
        break;
    }
}

void cPlWep0200::plWepCk()
{
    if (parentPl->get_WepKind() == WEP_KIND_SPIN && !subKind) {
        MTX rot;
        VEC pos;
        cParts *parts = getPartsPtr(1);

        sceVu0RotMatrixZ(rot, unitMat, 61.0f * (PI / 180.0f));
        copyVec(pos, parts->getLMat2()[3]);
        capVu0MulMatrix2(parts->getLMat2(), rot, parts->getLMat2());
        copyVec(parts->getLMat2()[3], pos);
    }
    if (parentPl->get_WepKind() == WEP_KIND_TURNED && !subKind) {
        if (wepNo == 0)
            ang[2] = 75.0f * (PI / 180.0f);
    }
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA3) {
        if (parentPl->get_attackStep() == 2)
            attackNum = 1;
        if (parentPl->get_attackStep() == 3)
            attackNum = 1;
    } else {
        attackNum = 2;
    }
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L) {
        setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 4.0f);
        setAttackTbl(this, 1, 0, 4.0f, 0.0f, 0.0f, 12.0f);
    }
}

/* In the steps 2 and 3 of the special attack 3 the right foot hits, not the weapon. */
void cPlWep0200::attack()
{
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA3) {
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            r0_ATK0();
            break;
        case 2:
            if (wepNo == 0)
                r0_ATK1();
            break;
        case 3:
            if (wepNo == 0)
                r0_ATK1();
            break;
        }
    } else {
        r0_ATK0();
    }
}

/* Attacks with the weapon. */
void cPlWep0200::r0_ATK0()
{
    VEC pos;
    VEC oldPos;
    u32 i = 0;

    if (!(wepFlag & WEP_FLAG_ATTACK))
        return;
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

/* Attacks with a joint of the player (attackPlPartsNo). */
void cPlWep0200::r0_ATK1()
{
    VEC pos;
    VEC oldPos;
    u32 i = 0;

    if (!(wepFlag & WEP_FLAG_ATTACK))
        return;
    for (i = 0; i < attackNum; i++) {
        ATK_CK_WORK work;

        parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)parentPl->get_nowAttackType(),
                                parentPl->get_attackStep(), hitSe);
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
