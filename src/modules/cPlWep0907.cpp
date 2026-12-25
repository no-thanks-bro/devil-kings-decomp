/* The bird that carries cPl09 while he glides. */
#include "cObj.h"
#include "cPlWep0907.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"

enum
{
    MOT_FLY,
    MOT_FLY_END
};

enum
{
    EFF_WING = 0x15A,
    EFF_WING_FLASH = 0x252 /* a flash and feathers, when the wings appear and when they vanish */
};

/* rno1 */
enum
{
    R1_HIDE,
    R1_READY,
    R1_FLY_START,
    R1_FLY,
    R1_END_START,
    R1_END
};

cPlWep0907::cPlWep0907()
{
}

cPlWep0907::~cPlWep0907()
{
}

void cPlWep0907::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attackNum = 2;
    keep_AttackTbl(2);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 0.0f);
    setAttackTbl(this, 1, 0, 2.0f, 0.0f, 0.0f, 20.0f);
    zanzouEffCallPartsNum = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 34;
}

void cPlWep0907::Release()
{
    commonRelease();
}

void cPlWep0907::r0_init()
{
    rno0 = PL_RNO0_MOVE;
    Hide();
}

/* Hidden until the player glides; then the flight, with a sound every 23 frames, and the motion at the end. */
void cPlWep0907::r0_move()
{
    if (parentPl->rno1 == PL_RNO1_EVENT) {
        Hide();
        return;
    }
    if (rno1 >= R1_READY && rno1 <= R1_FLY && (parentPl->plStatus & PL_STATUS_DM)) {
        rno1 = R1_HIDE;
        effect_sys.eff_del(EFF_WING_FLASH, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(0)->worldMat, this, 0);
        effect_sys.eff_del(EFF_WING, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(0)->worldMat, this, 0);
    }
    switch (rno1) {
    case R1_HIDE:
        Hide();
        if (parentPl->plStatus & PL_STATUS_KAKKU)
            rno1++;
        break;
    case R1_READY:
        Hide();
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_KAKKU)
            rno1++;
        break;
    case R1_FLY_START:
        rno1++;
        Show();
        motion.setMotion(motionPtr, MOT_FLY, NULL, 0, sequencePtr, MOT_FLY, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE |
                         _Motion::FLAG_LOOP);
        effect_sys.emi_set(EFF_WING_FLASH, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0,
                           0);
        effect_sys.emi_set(EFF_WING, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        ownMotion = 0;
        /* fall through */
    case R1_FLY:
        Show();
        motion.moveMotion();
        if (!(parentPl->plStatus & PL_STATUS_KAKKU)) {
            rno1++;
        } else if (--ownMotion <= 0) {
            ownMotion = 23;
            parentPl->plSeReq3D(cPl::PL_SE_BANK_PL, 7, pos);
        }
        copyVec(pos, parentPl->pos);
        copyVec(ang, parentPl->ang);
        break;
    case R1_END_START:
        rno1++;
        Show();
        motion.setMotion(motionPtr, MOT_FLY_END, NULL, 0, sequencePtr, MOT_FLY_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        parentPl->plSeReq3D(cPl::PL_SE_BANK_PL, 8, pos);
        /* fall through */
    case R1_END:
        Show();
        if (parentPl->plStatus & PL_STATUS_KAKKU) {
            rno1 = R1_READY;
            Hide();
            effect_sys.emi_set(EFF_WING_FLASH, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0,
                               0, 0);
            effect_sys.eff_del(EFF_WING, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(0)->worldMat, this, 0);
        } else if (motion.moveMotion() == _Motion::STATE_END) {
            rno1 = R1_HIDE;
            Hide();
            effect_sys.emi_set(EFF_WING_FLASH, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0,
                               0, 0);
            effect_sys.eff_del(EFF_WING, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(0)->worldMat, this, 0);
        }
        break;
    }
}

void cPlWep0907::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}
