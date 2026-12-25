/* Masamune (cPl01), played by the AI. */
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

/* The gauge is always full, and dodging is faster. With all six swords he neither dodges nor charges up. */
void cEPl01::sub_move()
{
    oldSuperComboGauge = maxSuperComboGauge;
    superComboGauge = maxSuperComboGauge;
    if (rno1 == PL_RNO1_KAIHI)
        setMotionSpeed(this, 1.5f);
    if (rno1 == PL_RNO1_RYUHA2)
        plStatus |= PL_STATUS_NO_TURN;
    if (ck_PlFlag(CK_ROKU) == 1)
        kaihiTimer = 10;
    eplSubMove();
    if (ck_PlFlag(CK_ROKU) == 1)
        padOn &= ~PL_PAD_TAME;
}
