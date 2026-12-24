#include "cObj.h"
#include "cEPl01.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cScroll.h"

EPL_SP_ACT sp_act[] = {
    {PL_RNO1_TAME, 300},
    {SP_ACT_END},
};

cEPl01::cEPl01()
{
}

cEPl01::~cEPl01()
{
}

void cEPl01::sub_move()
{
    oldSuperComboGauge = maxSuperComboGauge;
    superComboGauge = maxSuperComboGauge;
    if (rno1 == PL_RNO1_KAIHI)
        motion.motion[MOTION_HALF_0].speed = (motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE) ? -1.5f : 1.5f;
    if (rno1 == PL_RNO1_RYUHA2)
        plStatus |= PL_STATUS_STAND_UP;
    if (ck_PlFlag(CK_PLFLG_ROKU) == 1)
        kaihiTimer = 10;
    eplSubMove();
    if (ck_PlFlag(CK_PLFLG_ROKU) == 1)
        padOn &= ~PL_PAD_TAME;
}
