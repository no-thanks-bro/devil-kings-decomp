/* Nouhime (cPl04), played by the AI. */
#include "cObj.h"
#include "cEPl04.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cScroll.h"
#include "em_sub.h"

cEPl04::cEPl04()
{
}

cEPl04::~cEPl04()
{
}

void cEPl04::sub_move()
{
    if (rno1 == PL_RNO1_RYUHA2 && nextOn == 1) {
        if (!Dest_ck(pos, ang[1], targetPos, 16.0f * (PI / 180.0f)))
            nextOn = 0;
    }
    eplSubMove();
}
