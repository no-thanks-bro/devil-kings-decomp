#ifndef CIDOBJECT_H
#define CIDOBJECT_H

#include "types.h"

/* A picture of the menus and of the displays during the fight. */
class cIdObject
{
public:
    void SetPriority(int priority);
    void SetSquareRect(f32 left, f32 top, f32 width, f32 height);
    void SetRgba(f32 *rgba);
    void DrawOn();
    void DrawOff();

    u8 field_0x00[0xF0]; /* 0x00 */
};

#endif
