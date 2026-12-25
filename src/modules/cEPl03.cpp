/* Nobunaga (cPl03), played by the AI. Some of his motions are faster, and his special attack 5 is weaker, most of all at DIFFICULTY_HARD. */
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
        setMotionSpeed(this, 1.5f);
    if (rno1 == PL_RNO1_RYUHA0)
        setMotionSpeed(this, 1.2f);
    if (rno1 == PL_RNO1_RYUHA2)
        setMotionSpeed(this, 1.4f);
    if (Game.GetRealDifficulty() == DIFFICULTY_HARD) {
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
