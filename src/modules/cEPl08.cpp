/* Itsuki (cPl08), played by the AI. */
#include "cObj.h"
#include "cEPl08.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmBase.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cScroll.h"

cEPl08::cEPl08()
{
}

cEPl08::~cEPl08()
{
}

/* The light attack is faster than that of the player, and without the hammer this character never dodges. */
void cEPl08::sub_move()
{
    if (rno1 == PL_RNO1_L_ATTACK)
        setMotionSpeed(this, 1.2f);
    if (bareHand)
        noKaihi = 1;
    else
        noKaihi = 0;
    eplSubMove();
}
