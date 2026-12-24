#ifndef CLIGHT_H
#define CLIGHT_H

#include "types.h"

class cLight
{
public:
    cLight();
    ~cLight();

    int field_0x00;     /* 0x000 ? */
    f32 field_0x04;     /* 0x004 ? */
    int field_0x08;     /* 0x008 ? */
    f32 field_0x0c;     /* 0x00C ? */
    f32 field_0x10;     /* 0x010 ? */
    f32 field_0x14;     /* 0x014 ? */
    f32 field_0x18;     /* 0x018 ? */
    f32 field_0x1c;     /* 0x01C ? */
    u8 field_0x20[0x8]; /* 0x020 */
    f32 field_0x28;     /* 0x028 ? */
    f32 field_0x2c;     /* 0x02C ? */
    /* size 0x30 or more */
};

#endif
