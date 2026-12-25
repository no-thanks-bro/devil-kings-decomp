#ifndef SSWKMEMORYCARD_H
#define SSWKMEMORYCARD_H

#include "SSCommon.h"
#include "sub_id.h"
#include "types.h"

/* The state of a part of the cMemoryCard screen. */
struct SSWk
{
    u8 use;             /* 0x00: 1 = in use */
    u8 disp;            /* 0x01: 1 = visible */
    u8 step;            /* 0x02: the current state, defined by its type */
    u8 subStep;         /* 0x03 */
    u8 animeNo;         /* 0x04 */
    u8 animeCount;      /* 0x05 */
    u8 no;              /* 0x06: index in the list */
    u8 type;            /* 0x07: selects ss_w_prog_type..() */
    u8 kind;            /* 0x08: variant within its type */
    u8 request;         /* 0x09: 1 = there is a new action */
    u8 action;          /* 0x0A: SS_ACTION; some types define more */
    u8 arg;             /* 0x0B: argument of the action; of a text: 1 = hidden by a pause */
    u8 uvNo;            /* 0x0C: current frame of its animation */
    u8 field_0x0d;      /* 0x0D: padding */
    s16 timer;          /* 0x0E: frames until the action starts, or until the next change */
    SS_XY pos;          /* 0x10 */
    f32 fadeAlpha;      /* 0x18 */
    f32 fadeEnd;        /* 0x1C: the alpha at the end of the fade */
    f32 fadeSpeed;      /* 0x20 */
    u8 field_0x24[0x1C]; /* 0x24: not used */
    f32 imageW;         /* 0x40: size of the image */
    f32 imageH;         /* 0x44 */
    u8 field_0x48[0x34]; /* 0x48: not used */
    u8 polyKind;        /* 0x7C: SS_POLY_KIND */
    u8 polyNo;          /* 0x7D: index among the images of this kind */
    u32 dataNo;         /* 0x80: id of its ID_POLY_DATA in the layout file (cLoadID), or number of its text */
    u8 bgNo;            /* 0x84: the layer it is attached to (BGWk) */
    u8 flag;            /* 0x85: SS_FLAG */
    cDrawNumber number; /* 0x88 */
    /* size 0xE0 */
};

#endif
