/* The hammer of cPl08, which grows during some attacks. With subKind 1 it is put away and the bare hand hits instead. */
#include "cObj.h"
#include "cPlWep0800.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "libgraph.h"
#include "main.h"

enum
{
    PARTS_WEP = 0,
    PARTS_WEP_HEAD = 1
};

/* The motion of the player that sets the head back to its normal size */
enum
{
    MOT_RYUHA3_3 = 192
};

/* What the sequences of the player ask for (_Motion::seqFlag) */
enum
{
    SEQ_WEP_GROW = 0x4000000,
    SEQ_WEP_SHRINK = 0x8000000,
    SEQ_WEP_SHOW = 0x10000000
};

enum
{
    WEP_KIND_BIG = 5 /* the weapon that grows most */
};

cPlWep0800::cPlWep0800()
{
}

cPlWep0800::~cPlWep0800()
{
}

void cPlWep0800::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    attackNum = 2;
    keep_AttackTbl(2);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 4.0f);
    setAttackTbl(this, 1, 0, 6.0f, 0.0f, 0.0f, 10.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][1].partsNo = 0;
    zanzouEff[0][1].effNo = ZANZOU_EFF_NONE;
    zanzouEff[1][1].partsNo = 0;
    zanzouEff[1][1].effNo = ZANZOU_EFF_NONE;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
}

void cPlWep0800::Release()
{
    commonRelease();
}

void cPlWep0800::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

/* Attack point 0 is near the hand, point 1 at the head of the hammer. In the special attacks 3 and 4 point 1 reaches far
   beyond the hammer itself, up to 200 in the last step of 4, where the ground shakes. */
void cPlWep0800::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        setAttackTbl(this, 0, 0, 2.0f, 0.0f, 0.0f, 4.0f);
        setAttackTbl(this, 1, 0, 4.0f, 0.0f, 0.0f, 10.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_H:
        setAttackTbl(this, 0, 0, 2.0f, 0.0f, 0.0f, 4.0f);
        setAttackTbl(this, 1, 0, 8.0f, 0.0f, 0.0f, 10.0f);
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA2:
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA3:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackTbl(this, 0, 0, 2.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 1, 20.0f, 0.0f, 0.0f, 0.0f);
            break;
        case 2:
            setAttackTbl(this, 0, 0, 2.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 1, 35.0f, 0.0f, 0.0f, 0.0f);
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA4:
        switch (parentPl->get_attackStep()) {
        case 0:
        case 1:
            setAttackTbl(this, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 1, 4.0f, 0.0f, 0.0f, 10.0f);
            break;
        case 2:
            setAttackTbl(this, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 1, 120.0f, 0.0f, 20.0f, 100.0f);
            break;
        case 3:
            setAttackTbl(this, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
            setAttackTbl(this, 1, 1, 200.0f, 0.0f, 16.0f, 140.0f);
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA0:
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA1:
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 4.0f);
        setAttackTbl(this, 1, 0, 6.0f, 0.0f, 0.0f, 10.0f);
        break;
    }
}

/* The size of the hammer, which grows and shrinks during the attacks of the player (ownMotion: the size was changed), and its attack points. */
void cPlWep0800::plWepCk()
{
    int type = parentPl->get_nowAttackType();
    u32 seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;

    if (type == cPl::CPL_ATK_TYPE_L) {
        ownMotion = 1;
        if (seqCallfreeChk(seq, SEQ_WEP_GROW)) {
            partsScale += 0.1f;
            setPartsScale(PARTS_WEP, partsScale);
        }
        if (seqCallfreeChk(seq, SEQ_WEP_SHRINK)) {
            partsScale -= 0.1f;
            setPartsScale(PARTS_WEP, partsScale);
        }
    } else if (type == cPl::CPL_ATK_TYPE_RYUHA3) {
        ownMotion = 1;
        if (seqCallfreeChk(seq, SEQ_WEP_GROW)) {
            if (parentPl->get_WepKind() == WEP_KIND_BIG)
                partsScale += 1.8f;
            else
                partsScale += 0.11f;
            setPartsScale(PARTS_WEP_HEAD, partsScale);
        }
        if (seqCallfreeChk(seq, SEQ_WEP_SHRINK)) {
            partsScale -= 0.25f;
            setPartsScale(PARTS_WEP_HEAD, partsScale);
        }
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA3_3) {
            partsScale = 1.0f;
            setPartsScale(PARTS_WEP_HEAD, partsScale);
        }
    } else if (type == cPl::CPL_ATK_TYPE_SP) {
        ownMotion = 1;
        partsScale = 1.5f;
        setPartsScale(PARTS_WEP, partsScale);
        partsScale = 1.0f;
        setPartsScale(PARTS_WEP_HEAD, partsScale);
    } else {
        partsScale = 1.0f;
        if (ownMotion) {
            setPartsScale(PARTS_WEP, partsScale);
            setPartsScale(PARTS_WEP_HEAD, partsScale);
        }
    }
    if (seqCallfreeChk(seq, SEQ_WEP_SHOW)) {
        if (parentPl->get_WepKind() == WEP_KIND_BIG)
            setPartsScale(PARTS_WEP_HEAD, 11.7f);
    }
    if (subKind == 0) {
        if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L) {
            setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 4.0f);
            setAttackTbl(this, 1, 0, 6.0f, 0.0f, 0.0f, 10.0f);
        }
    } else {
        if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L) {
            switch (parentPl->get_attackStep()) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 0.0f);
                setAttackTbl(this, 1, 0, 4.0f, 0.0f, 0.0f, 0.0f);
                break;
            case 8:
                setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 0.0f);
                setAttackTbl(this, 1, 0, 12.0f, 0.0f, 0.0f, 0.0f);
                break;
            }
        }
    }
}

void cPlWep0800::setPartsScale(u32 no, f32 rate)
{
    cParts *parts = getPartsPtr(no);
    parts->scale[0] = rate;
    parts->scale[1] = rate;
    parts->scale[2] = rate;
}

/* The same as in cObj, but each joint has its own scale too. */
void cPlWep0800::PartsWorldCalcCore()
{
    cParts *parts = child;
    f32 (*world)[4] = getWMat2();
    sceVu0UnitMatrix(world);
    sceVu0RotMatrixX(world, world, ang[0]);
    sceVu0RotMatrixY(world, world, ang[1]);
    sceVu0RotMatrixZ(world, world, ang[2]);
    capVu0AddVectorXYZ(world[3], world[3], pos);
    MTX scaleMat;
    sceVu0UnitMatrix(scaleMat);
    scaleMat[0][0] = cParts::scale[0];
    scaleMat[1][1] = cParts::scale[1];
    scaleMat[2][2] = cParts::scale[2];
    capVu0MulMatrix2(world, world, scaleMat);
    if (parentFlag & PARENT_ATTACHED) {
        cParts *joint = parentObj->getPartsPtr(parentPartsNo);
        capVu0MulMatrix2(world, joint->getWMat2(), world);
    }
    for (int i = 0; i < numParts; i++) {
        f32 (*mat)[4];
        cParts *parent = parts->parent;
        if (parent) {
            capVu0MulMatrix2(parts->getGMat2(), parent->getGMat2(), parts->getLMat2());
            sceVu0UnitMatrix(scaleMat);
            scaleMat[0][0] = parts->scale[0];
            scaleMat[1][1] = parts->scale[1];
            scaleMat[2][2] = parts->scale[2];
            capVu0MulMatrix2(parts->getGMat2(), parts->getGMat2(), scaleMat);
            mat = parts->getGMat2();
        } else {
            mat = parts->getGMat2();
            copyMtx(parts->getWMat2(), world);
        }
        capVu0MulMatrix2(parts->getWMat2(), world, mat);
        capVu0MulMatrix2(parts->skinMat, mat, parts->bindMat);
        parts = parts->child;
    }
}

/* Like cPlWep::attack(), but the hammer and the bare hand have different hit sounds, and the range for the AI is not larger. */
void cPlWep0800::attack()
{
    if (!(wepFlag & WEP_FLAG_ATTACK))
        return;
    for (u32 i = 0; i < attackNum; i++) {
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
        if (subKind)
            parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)type, step, 9);
        else
            parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)type, step, 0);
        cParts *parts = getPartsPtr(attackPartsNo[i]);
        copyVec(pos, attackPos[i]);
        if (attackPosScaleType != cPl::ATTACK_POS_SCALE_TYPE_L)
            attackPosScale(i, pos, work);
        sceVu0ApplyMatrix(oldPos, parts->get_oldLMat()[0], pos);
        sceVu0ApplyMatrix(pos, parts->getWMat2()[0], pos);
        if (Attack_ck(*this, pos, oldPos, work)) {
            parentPl->plStatus |= PL_STATUS_ATK_HIT;
            parentPl->setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
        }
    }
}
