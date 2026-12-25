#ifndef SSCOMMON_H
#define SSCOMMON_H

#include "types.h"

/* The screens of the menus are made of parts: pictures, numbers and texts that one table describes.
   Each part has a type, the function ss_w_prog_type..() of its screen that moves it.

   Each screen is a class of its own with a copy of the same functions:
     move_ss_work()          moves the parts of orderNow[] and writes into orderNext[] those that go on
     ss_w_setup_init_data()  makes the parts from the table of the screen
     ss_w_transcation()      calls the function for the type of a part
     ss_w_...(polyKind, polyNo), ss_w_get_..., ss_w_set_...   do one thing with the picture of a part, whatever its SS_POLY_KIND
     FadeOut_Alpha(), SetupDark()    set the alpha or the brightness of a picture
     move_XY(), move_widthXY(), BGmove_XY()   a step of a part to its place or its size, of a sheet to its place
     BG_Control()            the pause (SS_PAUSE_ACTION), then the sheets (BGWk)
     ss_auto_repeat()        reads the controller; the arrow buttons count again and again while they are held
     PickupPadData()         the arrow button of this frame
     BlackOut()              see SSBlackOut */

/* The screens have the same tables and sheets; what they keep of a part, SSWk, is not the same in all of them:
   SSWk.h, and SSWkMemoryCard.h for cMemoryCard. */
struct SSWk;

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

/* SSWk::step of the parts that need no steps of their own */
enum SS_STEP
{
    SS_STEP_OFF = 0,      /* waits until it is asked for */
    SS_STEP_ON = 1,
    SS_STEP_MOVE = 2,     /* on its way */
    SS_STEP_FADE_OUT = 2, /* of a part that gets dark and bright by turns */
    SS_STEP_FADE_IN = 3,
    SS_STEP_END = 99      /* nothing more happens */
};

/* SSWk::step of a light round a cursor, a copy of it that grows again and again */
enum SS_LIGHT_STEP
{
    SS_LIGHT_OFF = 0,
    SS_LIGHT_APPEAR = 1,
    SS_LIGHT_GROW = 2
};

/* What a button does that is held */
enum SS_REPEAT_STEP
{
    SS_REPEAT_START = 0,
    SS_REPEAT_RUN = 1
};

/* ss_auto_repeat() */
enum
{
    SS_STICK_MIN = 100,     /* beyond it the left stick counts as an arrow button */
    SS_REPEAT_FIRST = 40,   /* frames until a held button counts again, */
    SS_REPEAT_NEXT = 8      /* and from then on */
};

/* SSWk::action of a picture of an item or a weapon, besides SS_ACTION */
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

/* SSWk::kind of the parts that only appear and fade */
enum SS_KIND
{
    SS_KIND_SOUND = 99 /* a sound is heard when it appears */
};

/* A row of the table with the parts of a screen. */
struct SS_W_DATA
{
    u8 polyKind;  /* 0x0: SS_POLY_KIND */
    u8 type;      /* 0x1: which ss_w_prog_type..() */
    u8 kind;      /* 0x2: which one of its type */
    u16 timer;    /* 0x4: frames until its action begins */
    u32 dataNo;   /* 0x8: its PolyData in the file with the pictures */
    u8 bgNo;      /* 0xC */
    u8 flag;      /* 0xD: SS_FLAG */
    /* size 0x10 */
};
typedef SS_W_DATA SSPolyData;

/* A place or a speed, copied as one. */
struct SS_XY
{
    f32 x;
    f32 y;
};

/* BGWk::step */
enum BG_STEP
{
    BG_STEP_NONE = 0, /* it has not moved yet */
    BG_STEP_STOP = 1,
    BG_STEP_MOVE = 2,
    BG_STEP_PAD = 99 /* moved with the arrow buttons; nothing asks for it */
};

/* BGWk::action */
enum BG_ACTION
{
    BG_ACTION_MOVE = 1
};

/* BGWk::kind, the rows of the table with the speeds: a sheet goes to the left and comes back; not in cStageSelect */
enum BG_SLIDE
{
    BG_SLIDE_OUT = 0,     /* by 300 dots */
    BG_SLIDE_IN = 1,
    BG_SLIDE_TAB_OUT = 2, /* by 67: a row of a list */
    BG_SLIDE_TAB_IN = 3,
    BG_SLIDE_WIDE_TAB_OUT = 4, /* by 90 */
    BG_SLIDE_WIDE_TAB_IN = 5
};

/* SetupMoveBG() */
enum MOVE_BG
{
    MOVE_BG_OUT = 0,
    MOVE_BG_IN = 1
};

/* A sheet that the parts of a screen lie on and move with. */
struct BGWk
{
    u8 step;            /* 0x00: BG_STEP */
    u8 field_0x01;      /* 0x01: not used */
    u8 isMoving;        /* 0x02 */
    u8 kind;            /* 0x03: which row of the table with the speeds */
    u8 request;         /* 0x04 */
    u8 action;          /* 0x05: BG_ACTION */
    u8 field_0x06[2];   /* 0x06: not used */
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
    u8 field_0x3c[0x10]; /* 0x3C: not used */
    f32 targetX;        /* 0x4C */
    f32 targetY;        /* 0x50 */
    u8 field_0x54[8];   /* 0x54: not used */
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
    int field_0x0; /* 0x0: not used, 3 in most rows */
    int u;     /* 0x4: its place, in pictures */
    int v;     /* 0x8 */
    s16 timer; /* 0xC: frames that it stays */
};

/* A bar in one colour. */
struct SSBarData
{
    f32 pos[3]; /* 0x0: GUESS: a place and a depth as the GS counts them; nothing reads it, and no bar is seen there */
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
    u8 field_0x04; /* 0x04: 0 or 1, set with step at some fades; no function reads it */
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
    SS_PAUSE_BRIGHT_PICTURE = 4, /* the texts stay away */
    SS_PAUSE_BRIGHT_NO_PAD = 8,  /* and the buttons do nothing */
    SS_PAUSE_STAY = 0x80         /* it is dark and stays so */
};

/* pauseStep of the screens, for each SS_PAUSE_ACTION */
enum SS_PAUSE_STEP
{
    SS_PAUSE_START = 0,
    SS_PAUSE_FADE = 1,
    SS_PAUSE_FADE_END = 2
};

/* The texts of a screen appear and go together. */
struct SSLetterFade
{
    enum
    {
        FADE_NONE = 0,
        FADE_IN = 1,
        FADE_OUT = 2
    };

    u8 action;   /* 0x0 */
    s8 isOn;     /* 0x1: the texts take alpha */
    s16 isAlpha; /* 0x2: 1 = alpha changes; no function reads it */
    f32 alpha;   /* 0x4 */
};

#endif
