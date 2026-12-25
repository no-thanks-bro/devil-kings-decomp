/* Mitsuhide (cPl10), played by the AI. */
#include "cObj.h"
#include "cEPl10.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmBase.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cScroll.h"

cEPl10::cEPl10()
{
}

cEPl10::~cEPl10()
{
}

/* Dodges, attacks and runs faster than the player. */
void cEPl10::sub_move()
{
    if (rno1 == PL_RNO1_KAIHI)
        setMotionSpeed(this, 1.5f);
    if (rno1 == PL_RNO1_L_ATTACK)
        setMotionSpeed(this, 1.2f);
    if (rno1 == PL_RNO1_RUN)
        setMotionSpeed(this, 1.5f);
    eplSubMove();
}
