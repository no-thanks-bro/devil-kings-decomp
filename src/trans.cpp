/* Draws a frame of a battle or of the menus, and can stop the battle for the developers. */
#include "trans.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cIdDrawManager.h"
#include "cIdStrManager.h"
#include "cPartsMangager.h"
#include "cScroll.h"
#include "eeregs.h"
#include "global.h"
#include "libpad.h"
#include "otw.h"

enum
{
    SLOW_RUN = 0,
    SLOW_STOPPED = 1,
    SLOW_ONE_FRAME = 2
};

static u32 slowStep = SLOW_RUN;
u32 g_waitCt = 0; /* for the developers: the time when the models begin to be drawn */

/* For the developers: start on the second controller stops the battle and lets it go on, select moves it on by one frame. */
void SlowStop()
{
    switch (slowStep) {
    case SLOW_RUN:
        if (Sys.pad[1].trg & SCE_PADstart) {
            SlowStopFlagSet(1);
            slowStep = SLOW_STOPPED;
        }
        break;
    case SLOW_STOPPED:
        if (Sys.pad[1].trg & SCE_PADstart) {
            SlowStopFlagSet(0);
            slowStep = SLOW_RUN;
        } else if (Sys.pad[1].repeatSlow & SCE_PADselect) {
            SlowStopFlagSet(0);
            slowStep = SLOW_ONE_FRAME;
        }
        break;
    case SLOW_ONE_FRAME:
        SlowStopFlagSet(1);
        slowStep = SLOW_STOPPED;
        break;
    }
}

void SlowStopFlagSet(u32 on)
{
    if (on == 1) {
        Flg_on(Sys.stopFlag, STOP_PLAYER);
        Flg_on(Sys.stopFlag, STOP_SUB_CHAR);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        Flg_on(Sys.stopFlag, STOP_VIBRATE);
        Flg_on(Sys.stopFlag, STOP_OBJ);
        Flg_on(Sys.stopFlag, STOP_CAMERA);
        Flg_on(Sys.stopFlag, STOP_BG);
        Flg_on(Sys.stopFlag, STOP_MESSAGE);
        Flg_on(Sys.stopFlag, STOP_SCENARIO);
        Flg_on(Sys.stopFlag, STOP_COCKPIT);
        Flg_on(Sys.stopFlag, STOP_EFF00);
        Flg_on(Sys.stopFlag, STOP_EFF01);
        Flg_on(Sys.stopFlag, STOP_EFF02);
        Flg_on(Sys.stopFlag, STOP_EFF03);
        Flg_on(Sys.stopFlag, STOP_EVENT);
    } else {
        Flg_off(Sys.stopFlag, STOP_PLAYER);
        Flg_off(Sys.stopFlag, STOP_SUB_CHAR);
        Flg_off(Sys.stopFlag, STOP_ENEMY);
        Flg_off(Sys.stopFlag, STOP_VIBRATE);
        Flg_off(Sys.stopFlag, STOP_OBJ);
        Flg_off(Sys.stopFlag, STOP_CAMERA);
        Flg_off(Sys.stopFlag, STOP_BG);
        Flg_off(Sys.stopFlag, STOP_MESSAGE);
        Flg_off(Sys.stopFlag, STOP_SCENARIO);
        Flg_off(Sys.stopFlag, STOP_COCKPIT);
        Flg_off(Sys.stopFlag, STOP_EFF00);
        Flg_off(Sys.stopFlag, STOP_EFF01);
        Flg_off(Sys.stopFlag, STOP_EFF02);
        Flg_off(Sys.stopFlag, STOP_EFF03);
        Flg_off(Sys.stopFlag, STOP_EVENT);
    }
}

void Trans()
{
    g_rScr->Trans();
    cOtw_tag.initializeID();
    effect_sys.eff_trans();
    g_waitCt = *T0_COUNT;
    grPartsManager->SetOT();
    grIdDrawManager->SetOT();
    grIdStrManager->SetOTUnderFilter();
}

void DebTrans()
{
    g_rScr->Trans();
    grPartsManager->SetOT();
    grIdStrManager->SetOTUnderFilter();
    effect_sys.eff_trans();
}

void TransId()
{
}
