#ifndef CYARARE_H
#define CYARARE_H

#include "types.h"

class SET_YARARE;
class cEnemy;

class cYarare
{
public:
    cYarare(u16, u16, f32, f32, f32, f32);
    void setYarareToSetYarare(SET_YARARE &);
    void setYarareToObj(cEnemy &);
    void setYarareParam(u16, u16, f32, f32 *);
    void setYarareParam(u16, u16, f32, f32, f32, f32);
    virtual ~cYarare() {}

    f32 field_0x00; /* 0x000 */
    f32 field_0x04; /* 0x004 */
    f32 field_0x08; /* 0x008 */
    f32 field_0x0c; /* 0x00C */
    f32 field_0x10; /* 0x010 ? */
    u16 partsNo;    /* 0x014 */
    u16 field_0x16; /* 0x016 ? */
    f32 field_0x18; /* 0x018 */
    f32 field_0x1c; /* 0x01C */
    cYarare *next;  /* 0x020: list of its owner */
    /* 0x024: virtual table */
    /* size 0x28 */
};

#endif
