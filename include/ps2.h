#ifndef PS2_H
#define PS2_H

#include "pad.h"

class classPS2
{
public:
    classPAD_WORK pad; /* 0x000 */
    u8 field_0x4b0[0x14]; /* 0x4B0 */
};

extern classPS2 c_ps2;

#endif
