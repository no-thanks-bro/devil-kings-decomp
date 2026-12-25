/* In the left hand of cPl14: the empty sheath while the sword is drawn. Of the weapons 1 to 5 also the sheath with the sword
   in it (weapon 5: a pot). */
#include "cObj.h"
#include "cPlWep1401.h"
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

cPlWep1401::cPlWep1401()
{
}

cPlWep1401::~cPlWep1401()
{
}

void cPlWep1401::Initialize()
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

void cPlWep1401::Release()
{
    commonRelease();
}

void cPlWep1401::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep1401::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

void cPlWep1401::plWepCk()
{
}
