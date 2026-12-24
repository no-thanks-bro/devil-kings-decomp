#ifndef CSCRSETMDL_H
#define CSCRSETMDL_H

#include "cObj.h"

/* A model of the scenery that stands on its own: a gate, a bridge, a wheel. */
class cScrSetMdl : public cObj
{
public:
    void Forced_Hide_On() { forcedHide = 1; }
    void Forced_Hide_Off() { forcedHide = 0; }
    int check_Forced_Hide() { return forcedHide; }

    u8 field_0x340[0x20];
    int forcedHide; /* 0x360: not drawn, whatever else is said */
    u64 attr;       /* 0x368 */
};

#endif
