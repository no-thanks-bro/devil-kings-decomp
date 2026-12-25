/* The snowman on the left hand of cPl08, shown while charging up and in the heavy attack in the air without the hammer. */
#include "cObj.h"
#include "cPlWep0806.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"

cPlWep0806::cPlWep0806()
{
}

cPlWep0806::~cPlWep0806()
{
}

void cPlWep0806::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, PL_PARTS_HAND_L);
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 5.0f);
    zanzouEffCallPartsNum = 1;
    hitSe = 9;
}

void cPlWep0806::Release()
{
    commonRelease();
}

void cPlWep0806::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0806::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_H:
        setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 0.0f);
        break;
    }
}

void cPlWep0806::plWepCk()
{
    if (attackPosScaleType == cPl::ATTACK_POS_SCALE_TYPE_L)
        setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 0.0f);
}
