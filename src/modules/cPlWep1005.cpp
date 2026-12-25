/* One of the skulls that fly around cPl10 as armour in his special attack 4. */
#include "cObj.h"
#include "cPlWep1005.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cPl10.h"
#include "cPlMain.h"
#include "caplib.h"
#include "libgraph.h"
#include "main.h"

/* rno1 */
enum
{
    R1_ARMOR_HIDE,
    R1_ARMOR_START,
    R1_ARMOR_LOOP_INIT,
    R1_ARMOR_LOOP
};

enum
{
    MOT_ARMOR_START = 170, /* two motions for each piece */
    MOT_ARMOR_LOOP = 171
};

enum
{
    EFF_ZANZOU = 0x160,
    EFF_ARMOR_START = 0x413,
    EFF_ARMOR_SHOW = 0x416,
    EFF_ARMOR_LOOP = 0x417,
    EFF_ARMOR_BREAK = 0x465
};

cPlWep1005::cPlWep1005()
{
}

cPlWep1005::~cPlWep1005()
{
}

void cPlWep1005::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attackNum = 0;
    keep_AttackTbl(0);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 1;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    zanzouEff[1][0].partsNo = 1;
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

void cPlWep1005::Release()
{
    commonRelease();
}

void cPlWep1005::r0_init()
{
    rno0 = PL_RNO0_MOVE;
    armorScale = 1.0f;
    Hide();
}

/* A piece of the armour: appears at frame 75 of its first motion and stays until armor_end_ck(). */
void cPlWep1005::r0_move()
{
    if (parentPl->rno1 == PL_RNO1_EVENT) {
        Hide();
        return;
    }
    switch (rno1) {
    case R1_ARMOR_HIDE:
        Hide();
        if ((parentPl->plFlag & PLFLG_ARMOR) && subKind < parentPl->armorNum) {
            rno1++;
            u32 motionNo = MOT_ARMOR_START + subKind * 2;
            motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, 0);
            effect_sys.emi_set(EFF_ARMOR_START, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            seReq = parentPl->get_useryuhaIdx();
        }
        break;
    case R1_ARMOR_START: {
        Hide();
        if (armor_end_ck() == 1)
            return;
        if (motion.moveMotion() == _Motion::STATE_END)
            rno1++;
        f32 frame = motion.motion[MOTION_HALF_0].frame;
        if (isStepOverFw(motion.motion[MOTION_HALF_0].oldFrame, frame, 75.0f))
            effect_sys.emi_set(EFF_ARMOR_SHOW, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (frame >= 75.0f)
            Show();
        break;
    }
    case R1_ARMOR_LOOP_INIT: {
        rno1++;
        Show();
        u32 motionNo = MOT_ARMOR_LOOP + subKind * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_LOOP);
        ownMotion = 0;
    }
        /* fall through */
    case R1_ARMOR_LOOP:
        Show();
        if (armor_end_ck() == 1)
            return;
        motion.moveMotion();
        ownMotion %= 3;
        if (!ownMotion)
            effect_sys.emi_set(EFF_ARMOR_LOOP, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        ownMotion++;
        break;
    }

    MTX scaleMat;
    VEC scaleVec;

    sceVu0UnitMatrix(scaleMat);
    scaleVec[2] = armorScale;
    scaleVec[1] = armorScale;
    scaleVec[0] = armorScale;
    scaleVec[3] = 1.0f;
    capVu0MakeScaleMatrix(scaleMat, scaleVec);
    f32(*mat)[4] = getPartsPtr(0)->getLMat2();
    capVu0MulMatrix2(mat, mat, scaleMat);
    copyVec(pos, parentPl->getWMat2()[3]);
}

void cPlWep1005::attackPosScale(u32 no, VEC &, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        switch (no) {
        case 0:
            work.range = 14.0f;
            break;
        }
        break;
    }
}

/* Hides this piece and returns 1 when a hit has broken it, the special attack starts again or the player is defeated. */
int cPlWep1005::armor_end_ck()
{
    if (!(parentPl->plFlag & PLFLG_ARMOR) || parentPl->isEmDie() || subKind >= parentPl->armorNum) {
        rno1 = R1_ARMOR_HIDE;
        Hide();
        if (parentPl->nowDamage) {
            effect_sys.emi_set(EFF_ARMOR_BREAK, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            parentPl->plSeReq3D(cPl::PL_SE_BANK_RYUHA0 + seReq, 2, pos);
        }
        return 1;
    }
    return 0;
}
