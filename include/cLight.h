#ifndef CLIGHT_H
#define CLIGHT_H

#include "types.h"

/* Nothing in the game uses it; only what the constructor sets is known. */
class cLight
{
public:
    cLight();
    ~cLight();

    int field_0x00;     /* 0x000: only set to 0 */
    f32 field_0x04;     /* 0x004: only set to 1000 */
    int field_0x08;     /* 0x008: only set to 0 */
    f32 field_0x0c;     /* 0x00C: only set to 1 */
    f32 field_0x10;     /* 0x010: only set to 0.25 */
    f32 field_0x14;     /* 0x014: only set to 0.25 */
    f32 field_0x18;     /* 0x018: only set to 0.25 */
    f32 field_0x1c;     /* 0x01C: only set to 1 */
    u8 field_0x20[0x8]; /* 0x020: not used by any function */
    f32 field_0x28;     /* 0x028: only set to 100 */
    f32 field_0x2c;     /* 0x02C: only set to 1 */
    /* size 0x30 or more */
};

#endif
