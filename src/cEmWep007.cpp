/* The wooden box on the back of an EM_TYPE_NIGE; it breaks when its owner dies. */
#include "cEmWep007.h"
#include "cEmCtrl.h"
#include "cEffSys.h"
#include "cEmBase.h"
#include "cGame.h"
#include "cRoom.h"
#include "cSndSE.h"

enum
{
    EFF_WEP007_DIE = 0x124,
    SE_WEP007_DIE = 20
};

void cEmWep007::move()
{
    switch (rno0) {
    case R0_INIT:
        r0_init();
        break;
    case R0_MOVE:
        emWepR0_move();
        break;
    case R0_DIE:
        emWepR0_die();
        break;
    }
}

void cEmWep007::emWepR0_move()
{
    if (oyaPtr && oyaPtr->isEmDie()) {
        setRno01(R0_DIE, 0);
        effect_sys.emi_set(EFF_WEP007_DIE, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        SndSE.seReq3D(Game.get_pRoom()->coreBankNo, SE_WEP007_DIE, pos, 0, 0, 0, 0);
    }
}

void cEmWep007::emWepR0_die()
{
    Hide();
}
