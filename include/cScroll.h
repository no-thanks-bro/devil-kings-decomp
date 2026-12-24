#ifndef CSCROLL_H
#define CSCROLL_H

#include "types.h"

/* The ground of a room, in blocks that are drawn near the camera. */
class cScroll
{
public:
    void SetClipDistEvent();
    void SetClipDistGame();
    void SetEvClip(int no);

    u8 field_0x000[0x1C];
    int clipGame; /* 0x1C: 0 while an event has its own distance of view */
};

extern cScroll *g_rScr;

#endif
