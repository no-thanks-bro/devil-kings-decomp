#include "cPadWarning.h"
#include "include_asm.h"

cPadWarning_Cockpit::cPadWarning_Cockpit()
{
    pMsgManager = NULL;
    bg = NULL;
    setAction(ACTION_IDLE);
}

cPadWarning_Cockpit::~cPadWarning_Cockpit()
{
    release();
}

INCLUDE_ASM(init__19cPadWarning_CockpitP11cMsgManager);

INCLUDE_ASM(release__19cPadWarning_Cockpit);

int cPadWarning_Cockpit::setWarning()
{
    if (getAction() == ACTION_IDLE) {
        setAction(ACTION_INIT);
        return 1;
    }
    return 0;
}

int cPadWarning_Cockpit::isEndWarning()
{
    return getAction() == ACTION_IDLE;
}

void cPadWarning_Cockpit::move()
{
    int again;

    do {
        again = 0;
        switch (getAction()) {
        case ACTION_INIT:
            move_init();
            again = 1;
            break;
        case ACTION_START_FADE:
            move_StartFade();
            break;
        case ACTION_PAD_CHECK:
            move_PadCheck();
            break;
        case ACTION_END_FADE:
            move_EndFade();
            break;
        case ACTION_RELEASE:
            move_release();
            again = 1;
            break;
        case ACTION_IDLE:
            move_idle();
            break;
        }
        addFrame();
    } while (again);
}

INCLUDE_ASM(move_init__19cPadWarning_Cockpit);

INCLUDE_ASM(move_release__19cPadWarning_Cockpit);

INCLUDE_ASM(move_StartFade__19cPadWarning_Cockpit);

INCLUDE_ASM(move_EndFade__19cPadWarning_Cockpit);

INCLUDE_ASM(move_PadCheck__19cPadWarning_Cockpit);

void cPadWarning_Cockpit::move_idle()
{
}

INCLUDE_ASM(__static_initialization_and_destruction_0$cPadWarning);

INCLUDE_ASM(_GLOBAL_$I$D__muhon_prog_cPadWarning.cppD0aaaa);

INCLUDE_ASM(_GLOBAL_$D$D__muhon_prog_cPadWarning.cpp6Qbaaa);
