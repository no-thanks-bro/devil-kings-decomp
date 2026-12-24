#ifndef CBOOTPADCHECK_H
#define CBOOTPADCHECK_H

#include "sub_mori.h"
#include "cIdBase.h"
#include "cPadWarning.h"

/* The message at the start of the program that a controller is needed. */
class cBootPadCheck : public cIdBase
{
public:
    enum STEP
    {
        STEP_INIT = 0,
        STEP_MAIN = 1,
        STEP_RELEASE = 2
    };
    enum ACTION
    {
        ACTION_RELEASE = 0,
        ACTION_INIT = 1,
        ACTION_START_FADE = 7,
        ACTION_PAD_CHECK = 8,
        ACTION_END_FADE = 9,
        ACTION_IDLE = 99
    };

    cBootPadCheck();
    virtual ~cBootPadCheck();
    virtual int execute(); /* 1 = it is over */
    virtual void toRelease() { step = STEP_RELEASE; }
    virtual void init();
    virtual void main();
    virtual void release();
    void move();
    void move_init();
    void move_release();
    void move_StartFade();
    void move_EndFade();
    void move_PadCheck();
    void move_idle();

    int step;                 /* 0x530: STEP */
    cActionCtrl action;       /* 0x534 */
    cMsgManager *pMsgManager; /* 0x548 */
    cIdPoly4F *bg;            /* 0x54C */
    PAD_FADE bgFade;          /* 0x550 */
    PAD_FADE msgFade;         /* 0x55C */
    /* size 0x570 */
};

#endif
