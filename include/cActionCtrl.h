#ifndef CACTIONCTRL_H
#define CACTIONCTRL_H

#include "types.h"

/* The step in which a display or a menu is, and for how long. */
class cActionCtrl
{
public:
    cActionCtrl();
    ~cActionCtrl();
    void setAction(u32 action);
    u32 getAction();
    u32 getPrevAction();
    f32 getFrame();
    f32 getFrameEnable();
    f32 addFrame();
    void clearFrame();

    u8 field_0x00[0x14]; /* 0x00 */
    /* size 0x14: the members of cPadWarning_Cockpit begin there */
};

#endif
