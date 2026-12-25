#ifndef CYARARE_H
#define CYARARE_H

#include "vec.h"

class SET_YARARE;
class cEnemy;

/* A ball around a joint of a model where a blow can hit it. */
class cYarare
{
public:
    cYarare() { next = NULL; }
    cYarare(u16 partsNo, u16 kind, f32 radius, f32 x, f32 y, f32 z);
    void setYarareToSetYarare(SET_YARARE &obj);
    void setYarareToObj(cEnemy &obj);
    void setYarareParam(u16 partsNo, u16 kind, f32 radius, f32 *pos);
    void setYarareParam(u16 partsNo, u16 kind, f32 radius, f32 x, f32 y, f32 z);
    virtual ~cYarare() {}

    enum /* flag */
    {
        YARARE_USED = 1
    };

    VEC pos;        /* 0x00: seen from the joint */
    u32 flag;       /* 0x10 */
    u16 partsNo;    /* 0x14 */
    u16 kind;       /* 0x16: always 0; nothing reads it */
    f32 radius;     /* 0x18 */
    f32 radiusSq;   /* 0x1C */
    cYarare *next;  /* 0x20: list of its owner */
    /* 0x24: virtual table */
    /* size 0x30 */
};

#endif
