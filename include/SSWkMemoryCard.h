#ifndef SSWKMEMORYCARD_H
#define SSWKMEMORYCARD_H

#include "SSCommon.h"
#include "sub_id.h"
#include "types.h"

/* A part of the screen of cMemoryCard. */
struct SSWk
{
    u8 use;             /* 0x00: 1 = there is one */
    u8 disp;            /* 0x01: 1 = it is shown */
    u8 step;            /* 0x02: what its type does at the moment */
    u8 subStep;         /* 0x03 */
    u8 animeNo;         /* 0x04 */
    u8 animeCount;      /* 0x05 */
    u8 no;              /* 0x06: its place in the list */
    u8 type;            /* 0x07: which ss_w_prog_type..() */
    u8 kind;            /* 0x08: which one of its type */
    u8 request;         /* 0x09: action is new */
    u8 action;          /* 0x0A: SS_ACTION; some types have more */
    u8 arg;             /* 0x0B: for the action; of a text: 1 = hidden by a pause */
    u8 uvNo;            /* 0x0C: the picture of its animation */
    u8 field_0x0d;      /* 0x0D: padding */
    s16 timer;          /* 0x0E: frames until the action begins */
    SS_XY pos;          /* 0x10 */
    f32 fadeAlpha;      /* 0x18 */
    f32 fadeEnd;        /* 0x1C: the alpha at which the fade ends */
    f32 fadeSpeed;      /* 0x20 */
    u8 field_0x24[0x1C]; /* 0x24: not used */
    f32 pictureW;       /* 0x40: its size */
    f32 pictureH;       /* 0x44 */
    u8 field_0x48[0x34]; /* 0x48: not used */
    u8 polyKind;        /* 0x7C: SS_POLY_KIND */
    u8 polyNo;          /* 0x7D: its place among the pictures of this kind */
    u32 dataNo;         /* 0x80: its PolyData in the file with the pictures */
    u8 bgNo;            /* 0x84: the BGWk that it moves with */
    u8 flag;            /* 0x85: SS_FLAG */
    cDrawNumber number; /* 0x88 */
    /* size 0xE0 */
};

#endif
