#ifndef SSWK_H
#define SSWK_H

#include "SSCommon.h"
#include "sub_id.h"
#include "types.h"
#include "vec.h"

/* The state of a part of a screen (all screens but cMemoryCard). */
struct SSWk
{
    u8 use;             /* 0x00: 1 = in use */
    u8 disp;            /* 0x01: 1 = visible; a cursor of cWeaponSelect: 2 = visible, but the player is in the list next to it */
    u8 step;            /* 0x02: the current state, defined by its type */
    u8 subStep;         /* 0x03 */
    u8 animeNo;         /* 0x04 */
    u8 animeCount;      /* 0x05 */
    u8 no;              /* 0x06: index in the list */
    u8 type;            /* 0x07: selects ss_w_prog_type..() */
    u8 kind;            /* 0x08: variant within its type */
    u8 request;         /* 0x09: 1 = there is a new action */
    u8 action;          /* 0x0A: SS_ACTION; some types define more */
    u8 arg;             /* 0x0B: argument of the action; of a text: 1 = hidden by a pause; of a territory: its colour in flash[] */
    u8 uvNo;            /* 0x0C: current frame of its animation */
    s16 timer;          /* 0x0E: frames until the action starts */
    SS_XY pos;          /* 0x10 */
    SS_XY speed;        /* 0x18 */
    SS_XY add;          /* 0x20: added to the speed every frame */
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
    int priority;       /* 0x50: priority of the image at its new position */
    VEC rgba;           /* 0x60 */
    f32 alphaSpeed;     /* 0x70 */
    f32 alpha;          /* 0x74 */
    f32 alphaMax;       /* 0x78: the alpha at the end of a fade-in */
    u8 polyKind;        /* 0x7C: SS_POLY_KIND */
    u8 polyNo;          /* 0x7D: index among the images of this kind */
    u32 dataNo;         /* 0x80: id of its ID_POLY_DATA in the layout file (cLoadID) */
    u8 bgNo;            /* 0x84: the layer it is attached to (BGWk) */
    u8 flag;            /* 0x85: SS_FLAG */
    cDrawNumber number; /* 0x88 */
    /* size 0xE0 */
};

#endif
