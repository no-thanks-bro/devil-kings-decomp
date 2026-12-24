#ifndef CLOGO_H
#define CLOGO_H

#include "cIdBase.h"
#include "cIdPoly4FT.h"

/* The three pictures with the names of the companies. */
class cLogo : public cIdBase
{
public:
    enum STEP
    {
        STEP_INIT = 0,
        STEP_MAIN = 1,
        STEP_RELEASE = 2
    };
    enum MOVE
    {
        MOVE_INIT_0 = 0,
        MOVE_FADE_0 = 1,
        MOVE_END_0 = 2,
        MOVE_INIT_1 = 3,
        MOVE_FADE_1 = 4,
        MOVE_END_1 = 5,
        MOVE_INIT_2 = 6,
        MOVE_FADE_2 = 7,
        MOVE_END_2 = 8
    };
    enum
    {
        LOGO_NUM = 3
    };

    cLogo();
    virtual ~cLogo();
    virtual int execute(); /* 1 = it is over */
    virtual void toRelease() { step = STEP_RELEASE; }
    virtual void init();
    virtual void main();
    virtual void release();
    void move();

    int step;                   /* 0x530: STEP */
    u32 moveStep;               /* 0x534: MOVE */
    cIdPoly4FT *logo[LOGO_NUM]; /* 0x538 */
    f32 fadeSpeed;              /* 0x544: for each frame, below 0 when it gets darker */
    VEC rgba;                   /* 0x550 */
    int waitFrame;              /* 0x560 */
    /* size 0x570 */
};

#endif
