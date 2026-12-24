#ifndef PAD_H
#define PAD_H

#include "types.h"

/* The two controllers. */
class classPAD_WORK
{
public:
    void Pad_act_set(u32 action, u32 time);
    void Pad_act_all_stop();

private:
    int field_0x000[300]; /* 0x000 */
};

/* The buttons by what they do, not by their place. */
class cPadCheck
{
public:
    enum PAD_BUTTON_MEANING
    {
        BUTTON_SKIP = 7 /* GUESS: ends a scene or a panel */
    };
    enum PAD_TIMING
    {
        TIMING_PUSH = 0
    };
    int checkPad(PAD_BUTTON_MEANING button, PAD_TIMING timing);
};

extern cPadCheck PadCheck;

#endif
