#ifndef SSCOMMON_H
#define SSCOMMON_H

#include "types.h"

/* The menu screens consist of parts: images, numbers and texts, described by one table. Each part has a type;
   the function ss_w_prog_type..() of the screen updates the parts of that type.

   Each screen is a class of its own with a copy of the same functions:
     move_ss_work()          updates the parts of orderNow[] and adds those that continue to orderNext[]
     ss_w_setup_init_data()  creates the parts from the table of the screen
     ss_w_transcation()      calls the function for the type of a part
     ss_w_...(polyKind, polyNo), ss_w_get_..., ss_w_set_...   one operation on the image of a part, for every SS_POLY_KIND
     FadeOut_Alpha(), SetupDark()    set the alpha or the brightness of an image
     move_XY(), move_widthXY(), BGmove_XY()   move a part, resize a part, move a layer by one step
     BG_Control()            handles the pause (SS_PAUSE_ACTION), then the layers (BGWk)
     ss_auto_repeat()        reads the controller; the arrow buttons repeat while they are held
     PickupPadData()         the arrow button of this frame
     BlackOut()              see SSBlackOut */

/* The screens use the same tables and layers, but not the same SSWk, the state of a part: SSWk.h, and
   SSWkMemoryCard.h for cMemoryCard. */
struct SSWk;

/* The sizes of the lists that each screen has */
enum
{
    WORK_MAX = 253,   /* parts, SSWk */
    BG_MAX = 12,      /* layers, BGWk */
    ORDER_NONE = 0xFF /* ends orderNow[] */
};

/* The sounds of the menus; cTitle has others for the cursor and the choice. */
enum
{
    SE_CURSOR = 0,
    SE_CANCEL = 2,
    SE_OK = 4,
    SE_NG = 10 /* this cannot be chosen */
};

/* The kind of a part: an image (from which list of the screen) or a text drawn with cMsgManager. */
enum SS_POLY_KIND
{
    SS_POLY_4F = 0,
    SS_POLY_4FT = 1,
    SS_POLY_4G = 2,
    SS_POLY_4GT = 3,
    SS_POLY_MSG = 4, /* 4 to 6 have no image */
    SS_POLY_MSG_2 = 5,
    SS_POLY_MSG_3 = 6,
    SS_POLY_END = 0xFF /* end of the table */
};

/* The request to a part, SSWk::action */
enum SS_ACTION
{
    SS_OFF = 0,
    SS_ON = 1,
    SS_FADE_OUT = 2,
    SS_FADE_IN = 3,
    SS_RELEASE = 4 /* the part is no longer needed */
};

/* SSWk::step of the parts without states of their own */
enum SS_STEP
{
    SS_STEP_OFF = 0,      /* waits for a request */
    SS_STEP_ON = 1,
    SS_STEP_MOVE = 2,     /* moving */
    SS_STEP_FADE_OUT = 2, /* of the parts that fade */
    SS_STEP_FADE_IN = 3,
    SS_STEP_END = 99      /* finished */
};

/* SSWk::step of the light around a cursor, a copy of the cursor that grows repeatedly */
enum SS_LIGHT_STEP
{
    SS_LIGHT_OFF = 0,
    SS_LIGHT_APPEAR = 1,
    SS_LIGHT_GROW = 2
};

/* The states of a button that repeats while it is held */
enum SS_REPEAT_STEP
{
    SS_REPEAT_START = 0,
    SS_REPEAT_RUN = 1
};

/* ss_auto_repeat() */
enum
{
    SS_STICK_MIN = 100,     /* above this value the left stick counts as an arrow button */
    SS_REPEAT_FIRST = 40,   /* frames until the first repeat, */
    SS_REPEAT_NEXT = 8      /* and between further repeats */
};

/* The arrow buttons */
#define SS_PAD_ARROWS (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft)

/* SSWk::action of an image of an item or a weapon, in addition to SS_ACTION */
enum SS_ITEM_ACTION
{
    SS_ITEM_SET = 2,  /* shows the item SSWk::arg; in cWeaponSelect the equipment that belongs to the kind of the part */
    SS_WEAPON_SET = 3 /* shows the weapon SSWk::arg */
};

/* SSWk::flag */
enum SS_FLAG
{
    SS_FLAG_DARK = 1 << 0,  /* fades out for a pause */
    SS_FLAG_BRIGHT = 1 << 3 /* visible again after a pause */
};

/* SSWk::kind of the parts that only fade in and out */
enum SS_KIND
{
    SS_KIND_SOUND = 99 /* plays a sound when it appears */
};

/* A row of the table with the parts of a screen. */
struct SS_W_DATA
{
    u8 polyKind;  /* 0x0: SS_POLY_KIND */
    u8 type;      /* 0x1: which ss_w_prog_type..() */
    u8 kind;      /* 0x2: which one of its type */
    u16 timer;    /* 0x4: frames until its action begins */
    u32 dataNo;   /* 0x8: id of its ID_POLY_DATA in the layout file (cLoadID); of a text or a number: see its type */
    u8 bgNo;      /* 0xC */
    u8 flag;      /* 0xD: SS_FLAG */
    /* size 0x10 */
};

/* A position or a speed, copied as one unit. */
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
    BG_STEP_PAD = 99 /* moved with the arrow buttons; never requested */
};

/* BGWk::action */
enum BG_ACTION
{
    BG_ACTION_MOVE = 1
};

/* BGWk::kind, the rows of the speed table: a layer slides out to the left and back in. cStageSelect has other rows, and
   row 0 of cMissionAccomplishment moves the map down. */
enum BG_SLIDE
{
    BG_SLIDE_OUT = 0,     /* by 300 pixels */
    BG_SLIDE_IN = 1,
    BG_SLIDE_TAB_OUT = 2, /* by 67 pixels: a row of a list */
    BG_SLIDE_TAB_IN = 3,
    BG_SLIDE_WIDE_TAB_OUT = 4, /* by 90 pixels */
    BG_SLIDE_WIDE_TAB_IN = 5
};

/* SetupMoveBG() */
enum MOVE_BG
{
    MOVE_BG_OUT = 0,
    MOVE_BG_IN = 1
};

/* A layer: the parts of a screen that are attached to it move with it. */
struct BGWk
{
    u8 step;            /* 0x00: BG_STEP */
    u8 field_0x01;      /* 0x01: not used */
    u8 isMoving;        /* 0x02 */
    u8 kind;            /* 0x03: row of the speed table */
    u8 request;         /* 0x04 */
    u8 action;          /* 0x05: BG_ACTION */
    u8 field_0x06[2];   /* 0x06: not used */
    s16 timer;          /* 0x08: frames until it starts */
    union
    {
        struct
        {
            f32 x;           /* 0x0C */
            f32 y;           /* 0x10 */
            f32 oldXY[3][2]; /* 0x14: positions in the last three frames, the newest first */
        };
        SS_XY pos[4];        /* 0x0C: the positions above as one array */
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

/* The movement of a part or a layer to its target position. */
struct SSMoveData
{
    f32 targetX; /* 0x00 */
    f32 targetY; /* 0x04 */
    f32 speedX;  /* 0x08 */
    f32 addX;    /* 0x0C */
    f32 speedY;  /* 0x10 */
    f32 addY;    /* 0x14 */
};

/* The position and style of a text. */
struct SSLetterData
{
    f32 x;      /* 0x00 */
    f32 y;      /* 0x04 */
    f32 scaleX; /* 0x08 */
    f32 scaleY; /* 0x0C */
    u8 color;   /* 0x10: row of the colour table */
};

/* The position and style of a number. */
struct SSNumberData
{
    f32 x;       /* 0x00 */
    f32 y;       /* 0x04 */
    f32 scaleX;  /* 0x08 */
    f32 scaleY;  /* 0x0C */
    u8 color;    /* 0x10: row of the colour table */
    bool isRight; /* 0x14: 1 = x is the right end */
    int digits;  /* 0x18: minimum number of digits, padded with 0 */
    u32 center;  /* 0x1C */
    int pri;     /* 0x20 */
    u16 polyNum; /* 0x24: maximum number of images */
};

/* One frame of a texture animation. */
struct SSUVData
{
    int field_0x0; /* 0x0: not used, 3 in most rows */
    int u;     /* 0x4: column of the frame */
    int v;     /* 0x8 */
    s16 timer; /* 0xC: duration in frames */
};

/* A bar in one colour. */
struct SSBarData
{
    f32 pos[3]; /* 0x0: GUESS: a position and a depth in GS coordinates; never read, and no bar is visible there */
    u32 color; /* 0xC */
};

/* The fade from and to black at the start and end of a screen. The music fades out with it, but not in. */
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
        STATE_END = 1,  /* completely black */
        STATE_START = 2 /* ready to fade in */
    };
    enum
    {
        ALPHA_MAX = 127,      /* completely black */
        MUSIC_FADE_TIME = 40, /* the music fades out */
        MUSIC_TIME = 45       /* musicTimer */
    };

    u8 step;       /* 0x00 */
    u8 kind;       /* 0x01 */
    u8 state;      /* 0x02 */
    u8 isBusy;     /* 0x03 */
    u8 field_0x04; /* 0x04: 0 or 1, set together with step at some fades; never read */
    s16 timer;     /* 0x06 */
    s16 musicTimer; /* 0x08: frames until the music is silent */
    int alpha;     /* 0x0C */
    int speed;     /* 0x10 */
};

/* The parts of a screen fade out while something covers it, SS_FLAG says which. */
enum SS_PAUSE_ACTION
{
    SS_PAUSE_NONE = 0,
    SS_PAUSE_DARK = 1,
    SS_PAUSE_BRIGHT = 2,
    SS_PAUSE_BRIGHT_PICTURE = 4, /* the texts stay hidden */
    SS_PAUSE_BRIGHT_NO_PAD = 8,  /* the buttons are ignored */
    SS_PAUSE_STAY = 0x80         /* the parts stay invisible */
};

/* pauseStep of the screens: the state for each SS_PAUSE_ACTION */
enum SS_PAUSE_STEP
{
    SS_PAUSE_START = 0,
    SS_PAUSE_FADE = 1,
    SS_PAUSE_FADE_END = 2
};

/* All texts of a screen fade in and out together. */
struct SSLetterFade
{
    enum
    {
        FADE_NONE = 0,
        FADE_IN = 1,
        FADE_OUT = 2
    };

    u8 action;   /* 0x0 */
    s8 isOn;     /* 0x1: 1 = the texts use alpha */
    s16 isAlpha; /* 0x2: set to 1 when alpha changes; never read */
    f32 alpha;   /* 0x4 */
};

/* Requests the image of every part in work[] (init() of cPlayerSelect and cStageSelect). */
#define SS_POLY_REQUEST() \
    for (i = 0; i < WORK_MAX; i++) { \
        if (work[i].use == 1) { \
            switch (work[i].polyKind) { \
            case SS_POLY_4F: \
                poly4F[work[i].polyNo] = grIdDrawManager->ReqIdPoly4F(); \
                break; \
            case SS_POLY_4FT: \
                poly4FT[work[i].polyNo] = grIdDrawManager->ReqIdPoly4FT(); \
                break; \
            case SS_POLY_4G: \
                poly4G[work[i].polyNo] = grIdDrawManager->ReqIdPoly4G(); \
                break; \
            case SS_POLY_4GT: \
                poly4GT[work[i].polyNo] = grIdDrawManager->ReqIdPoly4GT(); \
                break; \
            } \
        } else { \
            break; \
        } \
    }

#endif
