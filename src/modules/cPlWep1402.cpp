/* The sheath with the sword in it, in the left hand of cPl14 while the sword is not drawn; of weapon 0 only. */
#include "cObj.h"
#include "cPlWep1402.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"

enum
{
    FILE_CLOTH_PL14_WEP = 0xF94
};

enum
{
    WEP_KIND_NO_CLOTH = 5 /* the weapon without a cloth */
};

cPlWep1402::cPlWep1402()
{
}

cPlWep1402::~cPlWep1402()
{
}

void cPlWep1402::Initialize()
{
    if (parentPl->get_WepKind() != WEP_KIND_NO_CLOTH)
        loadClothData(FILE_CLOTH_PL14_WEP);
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

void cPlWep1402::Release()
{
    commonRelease();
}

void cPlWep1402::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep1402::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

void cPlWep1402::plWepCk()
{
}
