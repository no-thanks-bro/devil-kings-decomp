#ifndef CYARARE_H
#define CYARARE_H

#include "types.h"
#include "vec.h"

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

    enum /* flag */
    {
        YARARE_USED = 1
    };

    VEC pos;        /* 0x000: seen from its part */
    u32 flag;       /* 0x010 */
    u16 partsNo;    /* 0x014 */
    u16 field_0x16; /* 0x016 ? */
    f32 field_0x18; /* 0x018 */
    f32 field_0x1c; /* 0x01C */
    cYarare *next;  /* 0x020: list of its owner */
    /* 0x024: virtual table */
    /* size 0x30 */
};

#endif
