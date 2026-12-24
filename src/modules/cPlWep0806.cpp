#include "cObj.h"
#include "cPlWep0806.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"

/* What it wears on its hand (GUESS), seen only in the attacks without the hammer. */
enum
{
    PARTS_PL_HAND_L = 13
};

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
    attachParent(parentPl, PARTS_PL_HAND_L);
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = 0;
    setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 5.0f);
    zanzouEffCallPartsNum = 1;
    hitNum = 9;
}

void cPlWep0806::Release()
{
    commonRelease();
}

void cPlWep0806::r0_init()
{
    rno0 = 1;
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
    if (attackPosScaleType == 0)
        setAttackTbl(this, 0, 0, 4.0f, 0.0f, 0.0f, 0.0f);
}
