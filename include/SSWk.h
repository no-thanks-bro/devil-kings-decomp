#ifndef SSWK_H
#define SSWK_H

#include "sub_id.h"
#include "types.h"
#include "vec.h"

/* The screens of the menus are made of parts: pictures, numbers and texts that one table describes.
   Each part has a type, the function ss_w_prog_type..() of its screen that moves it. */

/* What a part is: a picture (which of the lists of the screen) or a text that is drawn with cMsgManager. */
enum SS_POLY_KIND
{
    SS_POLY_4F = 0,
    SS_POLY_4FT = 1,
    SS_POLY_4G = 2,
    SS_POLY_4GT = 3,
    SS_POLY_MSG = 4, /* 4 to 6 have no picture */
    SS_POLY_MSG_2 = 5,
    SS_POLY_MSG_3 = 6,
    SS_POLY_END = 0xFF /* ends the table */
};

/* What a part is asked to do, SSWk::action */
enum SS_ACTION
{
    SS_OFF = 0,
    SS_ON = 1,
    SS_FADE_OUT = 2,
    SS_FADE_IN = 3,
    SS_RELEASE = 4 /* it is not needed any more */
};

/* The same of a picture of an item or a weapon */
enum SS_ITEM_ACTION
{
    SS_ITEM_SET = 2,  /* show the item SSWk::arg */
    SS_WEAPON_SET = 3 /* and the weapon */
};

/* SSWk::flag */
enum SS_FLAG
{
    SS_FLAG_DARK = 1 << 0,  /* gets dark while the screen is paused */
    SS_FLAG_BRIGHT = 1 << 3 /* gets its full brightness back behind a pause */
};

/* A row of the table with the parts of a screen. */
struct SSPolyData
{
    u8 polyKind;  /* 0x0: SS_POLY_KIND */
    u8 type;      /* 0x1 */
    u8 kind;      /* 0x2 */
    u8 field_0x3;
    u16 timer;    /* 0x4 */
    u8 field_0x6[2];
    u32 dataNo;   /* 0x8: its PolyData in the file with the pictures */
    u8 bgNo;      /* 0xC */
    u8 flag;      /* 0xD: SS_FLAG */
    u8 field_0xe[2];
};

/* A place or a speed, copied as one. */
struct SS_XY
{
    f32 x;
    f32 y;
};

/* A part of a screen. */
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
    u8 field_0x0d;
    s16 timer;          /* 0x0E: frames until the action begins */
    SS_XY pos;          /* 0x10 */
    union
    {
        SS_XY speed;    /* 0x18 */
        struct
        {
            f32 fadeAlpha; /* 0x18: in cMemoryCard, which has the alpha here */
            f32 fadeEnd;   /* 0x1C: and where the fade ends */
        };
    };
    union
    {
        SS_XY add;      /* 0x20: to the speed in each frame */
        f32 fadeSpeed;  /* 0x20: in cMemoryCard */
    };
    f32 speedW;         /* 0x28 */
    f32 speedH;         /* 0x2C */
    f32 addW;           /* 0x30 */
    f32 addH;           /* 0x34 */
    f32 targetX;        /* 0x38 */
    f32 targetY;        /* 0x3C */
    union
    {
        f32 targetW;    /* 0x40 */
        f32 pictureW;   /* 0x40: in cMemoryCard: its size */
    };
    union
    {
        f32 targetH;    /* 0x44 */
        f32 pictureH;   /* 0x44 */
    };
    f32 w;              /* 0x48 */
    f32 h;              /* 0x4C */
    int priority;       /* 0x50: of the picture, when it is at its new place */
    u8 field_0x54[0xC];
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

/* A sheet that the parts of a screen lie on and move with. */
struct BGWk
{
    u8 step;            /* 0x00: 2 = it moves */
    u8 field_0x01;
    u8 isMoving;        /* 0x02 */
    u8 kind;            /* 0x03: which row of the table with the speeds */
    u8 request;         /* 0x04 */
    u8 action;          /* 0x05: 1 = move */
    u8 field_0x06[2];
    s16 timer;          /* 0x08: frames until it begins */
    union
    {
        struct
        {
            f32 x;           /* 0x0C */
            f32 y;           /* 0x10 */
            f32 oldXY[3][2]; /* 0x14: in the last three frames, the newest first */
        };
        SS_XY pos[4];        /* 0x0C: the same as one list */
    };
    f32 speedX;         /* 0x2C */
    f32 speedY;         /* 0x30 */
    f32 addX;           /* 0x34 */
    f32 addY;           /* 0x38 */
    u8 field_0x3c[0x10];
    f32 targetX;        /* 0x4C */
    f32 targetY;        /* 0x50 */
    u8 field_0x54[8];
    /* size 0x5C */
};

/* How a part or a sheet moves to its place. */
struct SSMoveData
{
    f32 targetX; /* 0x00 */
    f32 targetY; /* 0x04 */
    f32 speedX;  /* 0x08 */
    f32 addX;    /* 0x0C */
    f32 speedY;  /* 0x10 */
    f32 addY;    /* 0x14 */
};

/* Where a text stands. */
struct SSLetterData
{
    f32 x;      /* 0x00 */
    f32 y;      /* 0x04 */
    f32 scaleX; /* 0x08 */
    f32 scaleY; /* 0x0C */
    u8 color;   /* 0x10: its row in the table with the colours */
};

/* Where a number stands. */
struct SSNumberData
{
    f32 x;       /* 0x00 */
    f32 y;       /* 0x04 */
    f32 scaleX;  /* 0x08 */
    f32 scaleY;  /* 0x0C */
    u8 color;    /* 0x10: its row in the table with the colours */
    bool isRight; /* 0x14: it ends at x */
    int digits;  /* 0x18: filled up with 0 to so many */
    u32 center;  /* 0x1C */
    int pri;     /* 0x20 */
    u16 polyNum; /* 0x24: pictures it can take */
};

/* One picture of an animation inside of the texture. */
struct SSUVData
{
    int field_0x0;
    int u;     /* 0x4: its place, in pictures */
    int v;     /* 0x8 */
    s16 timer; /* 0xC: frames that it stays */
};

/* A bar in one colour. */
struct SSBarData
{
    f32 field_0x0[3];
    u32 color; /* 0xC */
};

/* The whole screen gets dark at its end and bright at its start, the music with it. */
struct SSBlackOut
{
    enum
    {
        STEP_NONE = 0,
        STEP_INIT = 1,
        STEP_FADE = 2,
        STEP_WAIT = 3,
        STEP_END = 99
    };
    enum
    {
        KIND_BRIGHT = 0,
        KIND_DARK = 1
    };
    enum
    {
        STATE_WAIT = 0,
        STATE_END = 1,  /* it is dark */
        STATE_START = 2 /* now it may get bright */
    };

    u8 step;       /* 0x00 */
    u8 kind;       /* 0x01 */
    u8 state;      /* 0x02 */
    u8 isBusy;     /* 0x03 */
    u8 isMovie;    /* 0x04: GUESS: a movie runs behind it */
    s16 timer;     /* 0x06 */
    s16 musicTimer; /* 0x08: until the music is silent */
    int alpha;     /* 0x0C */
    int speed;     /* 0x10 */
};

/* While something lies over the screen, all its parts are dark. */
enum SS_PAUSE_ACTION
{
    SS_PAUSE_NONE = 0,
    SS_PAUSE_DARK = 1,
    SS_PAUSE_BRIGHT = 2,
    SS_PAUSE_BRIGHT_PICTURE = 4, /* GUESS: the texts stay away */
    SS_PAUSE_BRIGHT_NO_PAD = 8,  /* and the buttons do nothing */
    SS_PAUSE_STAY = 0x80         /* it is dark and stays so */
};

/* The texts of a screen appear and go together. */
struct SSLetterFade
{
    u8 action;   /* 0x0: 1 = appear, 2 = go */
    s8 isOn;     /* 0x1: GUESS */
    s16 isAlpha; /* 0x2: GUESS: the texts take alpha */
    f32 alpha;   /* 0x4 */
};

#endif
