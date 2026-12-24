#include "cObj.h"
#include "cEPl03.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cScroll.h"

cEPl03::cEPl03()
{
}

cEPl03::~cEPl03()
{
}

void cEPl03::sub_move()
{
    if (rno1 == PL_RNO1_KAIHI)
        motion.motion[MOTION_HALF_0].speed = (motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE) ? -1.5f : 1.5f;
    if (rno1 == PL_RNO1_RYUHA0)
        motion.motion[MOTION_HALF_0].speed = (motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE) ? -1.2f : 1.2f;
    if (rno1 == PL_RNO1_RYUHA2)
        motion.motion[MOTION_HALF_0].speed = (motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE) ? -1.4f : 1.4f;
    if (Game.GetRealDifficulty() == 2) {
        if (rno1 == PL_RNO1_RYUHA5)
            atkBasePowerRate = 0.25f;
        else
            atkBasePowerRate = 1.0f;
    } else {
        if (rno1 == PL_RNO1_RYUHA5)
            atkBasePowerRate = 0.5f;
        else
            atkBasePowerRate = 1.0f;
    }
    eplSubMove();
}
