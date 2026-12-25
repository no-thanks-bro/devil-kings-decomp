#ifndef CCLOTH_H
#define CCLOTH_H

#include "types.h"

class cEnemy;

/* A sphere at a joint that the cloth cannot pass through. */
struct CLOTH_ATARI
{
    f32 radius;           /* 0x00 */
    f32 pos[3];           /* 0x04: in the space of the joint */
    u8 partsNo;           /* 0x10: CLOTH_ATARI_PARENT and above: the joint that this model is attached to */
    /* size 0x14 */
};

/* A piece of cloth or hair in a cloth file: a net of joints. The pointers are offsets until it is loaded. */
struct CLOTH_INFO
{
    enum CLOTH_FLAG
    {
        CLOTH_WIND = 0x40000000,
        CLOTH_STOP = 0x80000000 /* for one frame */
    };
    enum /* windState */
    {
        WIND_START = 0,
        WIND_UP = 1,
        WIND_DOWN = 2
    };
    enum
    {
        CLOTH_NONE = 0xFF, /* no joint */
        CLOTH_ATARI_PARENT = 100
    };

    u32 num;             /* 0x00 */
    u8 *partsNo;         /* 0x04: the joints */
    u8 *left;            /* 0x08: this and the next three members are NULL in every file: the neighbours of each joint, CLOTH_NONE = none. GUESS: which one is on which side */
    u8 *right;           /* 0x0C */
    u8 *left2;           /* 0x10: the neighbours two joints away */
    u8 *right2;          /* 0x14 */
    u8 *parentNo;        /* 0x18: the parent of each joint */
    u8 *childNo;         /* 0x1C: the child of each joint */
    u8 field_0x20[0x8];  /* 0x20: not used */
    f32 *limitAng;       /* 0x28: the maximum angle of each joint, NULL = no limit */
    u8 field_0x2c[0x8];  /* 0x2C: not used */
    CLOTH_ATARI *atari;  /* 0x34: the spheres that it cannot pass through */
    u32 numAtari;        /* 0x38 */
    f32 gravity;         /* 0x3C */
    f32 resist;          /* 0x40: how much of the movement in a frame is taken back in the next one (half of this) */
    u32 windState;       /* 0x44 */
    f32 windPower;       /* 0x48 */
    f32 spring;          /* 0x4C */
    f32 moveRate;        /* 0x50: how much it lags behind the movement of the model */
    u8 field_0x54[0x8];  /* 0x54: not used */
    u32 flag;            /* 0x5C: CLOTH_FLAG */
    /* size 0x60 */
};

/* The file: the number of pieces, the pieces and their data. */
struct CLOTH_FILE
{
    u32 num;
    CLOTH_INFO info[1];
};

/* Resets the cloth to the pose of the model. A joint without parent and child in the net hangs straight down and has the length "length". */
void PenClothSet(cEnemy *em, CLOTH_INFO *info, f32 length);
void PenClothReset(cEnemy *em, CLOTH_INFO *info);
void PenClothMove3(cEnemy *em, CLOTH_INFO *info, u32 noWind);
/* Pushes the line from pos to parentPos out of the spheres without turning it. */
int penClothAtCkParallel(f32 *pos, f32 *parentPos, cEnemy *em, CLOTH_INFO *info);

#endif
