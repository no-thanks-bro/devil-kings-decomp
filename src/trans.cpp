#include "trans.h"
#include "global.h"
#include "include_asm.h"
#include "libpad.h"

enum
{
    SLOW_RUN = 0,
    SLOW_STOPPED = 1,
    SLOW_ONE_FRAME = 2
};

static u32 slowStep = SLOW_RUN;

/* For the developers: the second controller stops the battle (start) and goes on by one frame (select). */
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

INCLUDE_ASM(Trans__Fv);

INCLUDE_ASM(DebTrans__Fv);

INCLUDE_ASM(TransId__Fv);
