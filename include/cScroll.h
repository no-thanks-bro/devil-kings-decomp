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
    int GetDrawBlockIndexByIndex(int no, int x, int z);

    u8 field_0x000[0x1C];
    int clipGame; /* 0x1C: 0 while an event has its own distance of view */
    f32 fogOfs;   /* 0x20: GUESS: is added to the fog of the ground */
    u8 field_0x024[0x8];
    f32 field_0x02c; /* 0x2C: how far the models of the scenery are seen */
    f32 field_0x030; /* 0x30: the same for those whose texture moves */
};

extern cScroll *g_rScr;

#endif
