#ifndef CTITLE_H
#define CTITLE_H

#include "types.h"
#include "cIdBase.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4FTM.h"

/* The title screen and its menu, and the movies that play while no button is pressed. */
class cTitle : public cIdBase
{
public:
    enum STEP
    {
        STEP_INIT = 0,
        STEP_MAIN = 1,
        STEP_RELEASE = 2
    };
    enum MOVE
    {
        MOVE_DEMO_REQ = 0,      /* one of the movies in Syu_Movie, a different one each time, then the title screen */
        MOVE_DEMO = 1,
        MOVE_DEMO_END = 2,
        MOVE_LOGO_REQ = 3,      /* the movie in which the title appears; never reached */
        MOVE_LOGO = 4,
        MOVE_LOGO_END = 5,
        MOVE_TITLE_REQ = 6,
        MOVE_TITLE_WAIT = 7,
        MOVE_TITLE = 8,         /* waits for the start button; otherwise goes back to the movies */
        MOVE_WIPE = 9,          /* a black brush stroke moves over the title from the right and covers it */
        MOVE_MENU_INIT = 10,
        MOVE_MENU = 11,         /* the stroke moves out to the left, then the player chooses */
        MOVE_END = 12,          /* fades to black; another part of the game follows */
        MOVE_PLAY_DEMO_REQ = 13, /* a movie that explains the game, then back to the menu */
        MOVE_PLAY_DEMO = 14,
        MOVE_PLAY_DEMO_END = 15
    };
    enum ITEM
    {
        ITEM_STORY = 0,     /* "Conquest" */
        ITEM_FREE = 1,      /* "Free Battle" */
        ITEM_PLAY_DEMO = 2, /* a movie that explains the game */
        ITEM_GALLERY = 3,
        ITEM_OPTION = 4,
        ITEM_MAX = 5
    };
    /* poly; _ON = the item is selected, _CURSOR = its copy that grows and fades out again and again (MovePolygon) */
    enum POLY
    {
        POLY_BACK = 0,
        POLY_STORY = 1,
        POLY_STORY_ON = 2,
        POLY_FREE = 3,
        POLY_FREE_ON = 4,
        POLY_GALLERY = 5,
        POLY_GALLERY_ON = 6,
        POLY_OPTION = 7,
        POLY_OPTION_ON = 8,
        POLY_TITLE = 9,
        POLY_START = 10,
        POLY_COPYRIGHT = 11, /* the first half of the line under the title */
        POLY_BRUSH_LEFT = 12,
        POLY_BRUSH = 13,
        POLY_BRUSH_RIGHT = 14,
        POLY_RIGHTS = 15,    /* the second half of the line */
        POLY_STORY_CURSOR = 16,
        POLY_FREE_CURSOR = 17,
        POLY_GALLERY_CURSOR = 18,
        POLY_OPTION_CURSOR = 19,
        POLY_PLAY_DEMO = 20,
        POLY_PLAY_DEMO_ON = 21,
        POLY_PLAY_DEMO_CURSOR = 22,
        POLY_NUM = 23
    };

    cTitle();
    virtual ~cTitle();
    virtual int execute(); /* 1 = finished */
    virtual void init();
    virtual void main();
    virtual void release();
    void move();
    virtual void toRelease() { step = STEP_RELEASE; }

    int step;                   /* 0x530: STEP */
    u32 moveStep;               /* 0x534: MOVE */
    cIdPoly4FTM moviePoly;      /* 0x540: not used by any function */
    cIdPoly4FT *poly[POLY_NUM]; /* 0x660: POLY */
    cIdPoly4F *white;           /* 0x6BC: covers the whole screen */
    cIdPoly4F *black;           /* 0x6C0: covers the whole screen */
    int field_0x6c4;            /* 0x6C4: only set to 0 */
    f32 startSpeed;             /* 0x6C8: "press start" gets brighter and darker by this */
    VEC startRgba;              /* 0x6D0 */
    f32 whiteSpeed;             /* 0x6E0 */
    VEC whiteRgba;              /* 0x6F0 */
    f32 blackSpeed;             /* 0x700 */
    VEC blackRgba;              /* 0x710 */
    f32 wipeSpeed;              /* 0x720 */
    VEC wipeLeftXywh;           /* 0x730 */
    VEC wipeXywh;               /* 0x740 */
    VEC wipeRightXywh;          /* 0x750 */
    int item;                   /* 0x760: ITEM */
    int itemOld;                /* 0x764: item in the previous frame, to detect a change */
    int demoNo;                 /* 0x768: index of the next movie in Syu_Movie */
    u32 frame;                  /* 0x76C: frames since the title appeared */
    /* size 0x770 */
};

#endif
