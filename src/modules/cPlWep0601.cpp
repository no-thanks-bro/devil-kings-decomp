/* In the left hand of cPl06: the empty sheath while the sword is drawn. Of the weapons 1 to 5 also the sheath with the sword
   in it (weapon 5: a bunch of roses). */
#include "cObj.h"
#include "cPlWep0601.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"

cPlWep0601::cPlWep0601()
{
}

cPlWep0601::~cPlWep0601()
{
}

void cPlWep0601::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, PL_PARTS_HAND_L);
    attackNum = 0;
    keep_AttackTbl(0);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    zanzouEffCallPartsNum = 1;
}

void cPlWep0601::Release()
{
    commonRelease();
}

void cPlWep0601::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0601::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

void cPlWep0601::plWepCk()
{
}
