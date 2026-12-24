#ifndef CCLOTH_H
#define CCLOTH_H

#include "types.h"

class cEnemy;

/* A ball at a joint that a cloth can not go through. */
struct CLOTH_ATARI
{
    f32 radius;           /* 0x00 */
    f32 pos[3];           /* 0x04: seen from the joint */
    u8 partsNo;           /* 0x10: from CLOTH_ATARI_PARENT on: the joint of the model that this one hangs on */
    u8 field_0x11[0x3];   /* 0x11: not used by any function */
    /* size 0x14 */
};

/* A piece of cloth or hair in a file of cloth data: joints that hang on each other. The pointers are offsets until it is
   loaded. */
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
    u8 *left;            /* 0x08: the neighbours of each, CLOTH_NONE = nothing. GUESS: which one is on which side */
    u8 *right;           /* 0x0C */
    u8 *left2;           /* 0x10: the neighbours one further */
    u8 *right2;          /* 0x14 */
    u8 *parentNo;        /* 0x18: what each hangs on */
    u8 *childNo;         /* 0x1C: what hangs on it */
    u8 field_0x20[0x8];  /* 0x20: not used by any function */
    f32 *limitAng;       /* 0x28: how far each may turn, NULL = no limit */
    u8 field_0x2c[0x8];  /* 0x2C: not used by any function */
    CLOTH_ATARI *atari;  /* 0x34: what it can not go through */
    u32 numAtari;        /* 0x38 */
    f32 gravity;         /* 0x3C */
    f32 resist;          /* 0x40: how much of the speed is kept */
    u32 windState;       /* 0x44 */
    f32 windPower;       /* 0x48 */
    f32 spring;          /* 0x4C */
    f32 moveRate;        /* 0x50: how much it stays behind when the model moves */
    u8 field_0x54[0x8];  /* 0x54: not used by any function */
    u32 flag;            /* 0x5C: CLOTH_FLAG */
    /* size 0x60 */
};

/* The file: the number of pieces, the pieces, their data. */
struct CLOTH_FILE
{
    u32 num;
    CLOTH_INFO info[1];
};

/* Lets the cloth hang straight down; length: of the last joints. */
void PenClothSet(cEnemy *em, CLOTH_INFO *info, f32 length);
void PenClothReset(cEnemy *em, CLOTH_INFO *info);
void PenClothMove3(cEnemy *em, CLOTH_INFO *info, u32 noWind);
/* Pushes the line from pos to parentPos out of the balls, without turning it. */
int penClothAtCkParallel(f32 *pos, f32 *parentPos, cEnemy *em, CLOTH_INFO *info);

#endif
