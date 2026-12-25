/* The USB mouse. */
#ifndef CMOUSE_H
#define CMOUSE_H

#include <new>
#include "types.h"

enum { MOUSE_BUTTON_MAX = 8 };

/* The state of the mouse. on to slowRep have one bit for each button. */
struct MOUSE_DATA
{
    bool alive;                     /* 0x00 */
    u8 x;                           /* 0x04: movement since the last update */
    u8 y;                           /* 0x05 */
    u8 wheel;                       /* 0x06 */
    u8 location;                    /* 0x07 */
    u8 no;                          /* 0x08 */
    s8 on;                          /* 0x09: held */
    s8 old;                         /* 0x0A: held in the last update */
    s8 trg;                         /* 0x0B: pressed in this update */
    s8 rel;                         /* 0x0C: released in this update */
    u8 dblClick;                    /* 0x0D: double click */
    u8 rep;                         /* 0x0E: repeats while the button is held */
    u8 slowRep;                     /* 0x0F: the same, at half the rate */
    s8 clickTime[MOUSE_BUTTON_MAX]; /* 0x10: time since the last click */
    s8 count[MOUSE_BUTTON_MAX];     /* 0x18: how long the button is held */
    s8 repeat;                      /* 0x20: one bit for each button: held long enough to repeat */
};

class cMouse
{
public:
    void update(s8 *data, u32 no, u32 location);

    static MOUSE_DATA mouse_data;
};

#endif
