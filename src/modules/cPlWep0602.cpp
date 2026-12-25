/* The sheath with the sword in it, in the left hand of cPl06 while the sword is not drawn; of weapon 0 only. */
#include "cObj.h"
#include "cPlWep0602.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"

cPlWep0602::cPlWep0602()
{
}

cPlWep0602::~cPlWep0602()
{
}

void cPlWep0602::Initialize()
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

void cPlWep0602::Release()
{
    commonRelease();
}

void cPlWep0602::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0602::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

void cPlWep0602::plWepCk()
{
}
