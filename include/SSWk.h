#ifndef SSWK_H
#define SSWK_H

#include "SSCommon.h"
#include "sub_id.h"
#include "types.h"
#include "vec.h"

/* A part of a screen (all but cMemoryCard). */
struct SSWk
{
    u8 use;             /* 0x00: 1 = there is one */
    u8 disp;            /* 0x01: 1 = it is shown; a cursor of cWeaponSelect: 2 = shown, but the player is in the list beside it */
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
    s16 timer;          /* 0x0E: frames until the action begins */
    SS_XY pos;          /* 0x10 */
    SS_XY speed;        /* 0x18 */
    SS_XY add;          /* 0x20: to the speed in each frame */
    f32 speedW;         /* 0x28 */
    f32 speedH;         /* 0x2C */
    f32 addW;           /* 0x30 */
    f32 addH;           /* 0x34 */
    f32 targetX;        /* 0x38 */
    f32 targetY;        /* 0x3C */
    f32 targetW;        /* 0x40 */
    f32 targetH;        /* 0x44 */
    f32 w;              /* 0x48 */
    f32 h;              /* 0x4C */
    int priority;       /* 0x50: of the picture, when it is at its new place */
    VEC rgba;           /* 0x60 */
    f32 alphaSpeed;     /* 0x70 */
    f32 alpha;          /* 0x74 */
    f32 alphaMax;       /* 0x78: where a fade in ends */
    u8 polyKind;        /* 0x7C: SS_POLY_KIND */
    u8 polyNo;          /* 0x7D: its place among the pictures of this kind */
    u32 dataNo;         /* 0x80: its PolyData in the file with the pictures */
    u8 bgNo;            /* 0x84: the BGWk that it moves with */
    u8 flag;            /* 0x85: SS_FLAG */
    cDrawNumber number; /* 0x88 */
    /* size 0xE0 */
};

#endif
