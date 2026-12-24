/* The USB mouse. */
#ifndef CMOUSE_H
#define CMOUSE_H

#include <new>
#include "types.h"

enum { MOUSE_BUTTON_MAX = 8 };

/* One bit for each button. */
struct MOUSE_DATA
{
    bool alive;                     /* 0x00 */
    u8 x;                           /* 0x04: way since the last time */
    u8 y;                           /* 0x05 */
    u8 wheel;                       /* 0x06 */
    u8 location;                    /* 0x07 */
    u8 no;                          /* 0x08 */
    s8 on;                          /* 0x09: held */
    s8 old;                         /* 0x0A: held the last time */
    s8 trg;                         /* 0x0B: pressed now */
    s8 rel;                         /* 0x0C: let go now */
    u8 dblClick;                    /* 0x0D: pressed for the second time in a short time */
    u8 rep;                         /* 0x0E: repeats while it is held */
    u8 slowRep;                     /* 0x0F: the same, half as often */
    s8 clickTime[MOUSE_BUTTON_MAX]; /* 0x10: time since it was pressed */
    s8 count[MOUSE_BUTTON_MAX];     /* 0x18: how long it is held */
    s8 repeat;                      /* 0x20: held long enough for repeating */
};

class cMouse
{
public:
    void update(s8 *data, u32 no, u32 location);

    static MOUSE_DATA mouse_data;
};

#endif
