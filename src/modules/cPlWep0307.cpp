/* One of the four objects that fly around cPl03 in his special attack 3 (chaos). */
#include "cObj.h"
#include "cPlWep0307.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "main.h"

enum
{
    EFF_ZANZOU = 0xC5,
    EFF_CHAOS_END = 0x1E5,
    EFF_CHAOS_FULL = 0x1E7,
    EFF_CHAOS_HIT = 0x264
};

enum
{
    MOT_CHAOS = 0, /* one for each subKind */
    MOT_CHAOS_END = 5
};

cPlWep0307::cPlWep0307()
{
}

cPlWep0307::~cPlWep0307()
{
}

void cPlWep0307::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 1.0f, 0.0f, 0.0f, 0.0f);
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
}

void cPlWep0307::Release()
{
    commonRelease();
}

void cPlWep0307::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0307::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

/* Follows the player and plays the first motion in a loop; with CHAOS_END it changes to the last one. */
void cPlWep0307::plWepCk()
{
    copyVec(pos, parentPl->pos);
    if (ownMotion == 0) {
        if (ownMotionTime == 0) {
            ownMotionTime = 1;
            motion.setMotion(motionPtr, MOT_CHAOS + subKind, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        }
    }
    if (ownMotion & CHAOS_END) {
        if (ownMotionTime == 1) {
            ownMotionTime = 2;
            motion.setMotion(motionPtr, MOT_CHAOS_END + subKind, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
            if (ownMotion & CHAOS_FULL) {
                effect_sys.eff_del(EFF_CHAOS_FULL, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(0)->worldMat, this, 0);
                effect_sys.emi_set(EFF_CHAOS_END, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
    }
}

/* Sets CHAOS_HIT when the last motion has ended; a full one (CHAOS_FULL) then starts the effect of its attack. */
void cPlWep0307::r0_move()
{
    if (!(ownMotion & CHAOS_HIT)) {
        if (motion.moveMotion() == _Motion::STATE_END) {
            effect_sys.eff_del(EFF_CHAOS_END, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(0)->worldMat, this, 0);
            if (ownMotion & CHAOS_FULL)
                effect_sys.emi_set(EFF_CHAOS_HIT, NULL, NULL, parentPl->getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            ownMotion |= CHAOS_HIT;
        }
    }
}
