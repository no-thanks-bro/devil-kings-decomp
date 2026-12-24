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

#endif
