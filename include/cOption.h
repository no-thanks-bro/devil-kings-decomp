#ifndef COPTION_H
#define COPTION_H

#include "types.h"
#include "CockpitParts_Pause.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "pad.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

/* The images that are always switched on: the background (0) and the images on it, 4 to 15 a stripe behind each position
   of the list; 1 and 2 are empty. They have the numbers of the file. */
class cIdPolyOption_Common : public cIdPolyGroup
{
public:
    enum
    {
        PART_MAX = 16
    };

    cIdPolyOption_Common();
    ~cIdPolyOption_Common();
    void init();

    cIdPoly4FT *partPoly[PART_MAX]; /* 0x54 */
    /* size 0x94 */
};

/* The bright stripe behind the selected line, one for each position. */
class cIdPolyOption_Select : public cIdPolyGroup
{
public:
    enum
    {
        PART_MAX = 12
    };

    cIdPolyOption_Select();
    ~cIdPolyOption_Select();
    void init();

    cIdPoly4FT *partPoly[PART_MAX]; /* 0x54 */
    /* size 0x84 */
};

class cIdPolyOption_Option : public cIdPolyGroup
{
public:
    cIdPolyOption_Option();
    ~cIdPolyOption_Option();
    void init();

    cIdPoly4FT *titlePoly; /* 0x54: "Options" */
    cIdPoly4FT *helpPoly;  /* 0x58: the line with the help for the buttons */
    cIdPoly4FT *okPoly;    /* 0x5C: the same again, not visible */
    cIdPoly4FT *backPoly;  /* 0x60 */
    /* size 0x64 */
};

class cIdPolyOption_KeyConfig : public cIdPolyGroup
{
public:
    enum
    {
        BUTTON_MAX = 8
    };

    cIdPolyOption_KeyConfig();
    ~cIdPolyOption_KeyConfig();
    void init();

    cIdPoly4FT *titlePoly;              /* 0x54: "Button Configuration" */
    cIdPoly4FT *buttonPoly[BUTTON_MAX]; /* 0x58: the button of each line */
    cIdPoly4FT *helpPoly;               /* 0x78 */
    /* size 0x7C */
};

class cIdPolyOption_Confirm : public cIdPolyGroup
{
public:
    cIdPolyOption_Confirm();
    ~cIdPolyOption_Confirm();
    void init();

    cIdPoly4FT *fadePoly;   /* 0x54: darkens the screen, also when the options open and close */
    cIdPoly4FT *boardPoly;  /* 0x58: behind the question */
    cIdPoly4FT *cursorPoly; /* 0x5C */
    /* size 0x60 */
};

/* The options: the settings, the buttons, and the question whether to restore the defaults. */
class cOption : public cIdBase
{
public:
    enum
    {
        ACTION_FADE = 7,
        ACTION_OPTION_INIT = 8,
        ACTION_OPTION = 9,
        ACTION_KEY_CONFIG_INIT = 10,
        ACTION_KEY_CONFIG = 11,
        ACTION_CONFIRM_INIT = 12,
        ACTION_CONFIRM = 13,
        ACTION_FADE_END = 14,
        ACTION_RELEASE = 15
    };
    /* The lines of the three lists. */
    enum
    {
        OPTION_KEY_CONFIG = 0,
        OPTION_VIBRATION = 1,
        OPTION_SOUND = 2,
        OPTION_BGM = 3,
        OPTION_SE = 4,
        OPTION_VOICE = 5,
        OPTION_LIFE_BAR = 6,
        OPTION_CAMERA = 7,
        OPTION_SAVE = 8,
        OPTION_LOAD = 9,
        OPTION_DEFAULT = 10,
        OPTION_MAX = 11
    };
    enum
    {
        KEY_ATTACK = 0,   /* "Normal Attack" */
        KEY_ATTACK_2 = 1, /* "Special Attack" */
        KEY_SPECIAL = 2,  /* "Fury Drive" */
        KEY_JUMP = 3,
        KEY_BOOST = 4,
        KEY_GUARD = 5,
        KEY_CAMERA = 6,
        KEY_CAMERA_2 = 7,
        KEY_DEFAULT = 8,
        KEY_MAX = 9
    };
    enum
    {
        CONFIRM_DEFAULT = 0,
        CONFIRM_MAX = 1
    };
    /* The images of the buttons */
    enum
    {
        BUTTON_UV_SQUARE = 0,
        BUTTON_UV_TRIANGLE = 1,
        BUTTON_UV_CROSS = 2,
        BUTTON_UV_CIRCLE = 3,
        BUTTON_UV_R1 = 4,
        BUTTON_UV_R2 = 5,
        BUTTON_UV_L1 = 6,
        BUTTON_UV_L2 = 7,
        BUTTON_UV_MAX = 8
    };

    cOption();
    virtual ~cOption();
    virtual int execute();
    virtual void toRelease() { action.setAction(ACTION_RELEASE); }
    virtual void init();
    virtual void main() {}
    virtual void release();
    /* uv: receives a copy, may be 0. */
    f32 *getButtonUV(u32 no, f32 *uv);
    void setIDPoly();
    /* The move functions return 1 when another action starts. */
    int move_Fade();
    int move_Fade_end();
    /* Sets the lines to the current settings; a switch is 0 for the answer on the left: "On", "Normal", "Yes". */
    void update_Option();
    void init_Option();
    void _draw_Option();
    int move_Option();
    void update_KeyConfig();
    void init_KeyConfig();
    void _draw_KeyConfig();
    int move_KeyConfig();
    void init_Confirm();
    void _draw_Confirm();
    int move_Confirm();
    /* Makes the cursor blink. */
    void move_Cursor();
    void update();

    cActionCtrl action;                    /* 0x530 */
    int startLine;                         /* 0x544: the line of the options on which the cursor starts */
    cIdPoly4F base;                        /* 0x550: the parent of all images */
    cIdPolyOption_Common commonPoly;       /* 0x630 */
    cIdPolyOption_Select selectPoly;       /* 0x6C4 */
    cIdPolyOption_Option optionPoly;       /* 0x748 */
    cIdPolyOption_KeyConfig keyConfigPoly; /* 0x7AC */
    cIdPolyOption_Confirm confirmPoly;     /* 0x828 */
    cSelectList optionList;                /* 0x888 */
    cSelectList keyConfigList;             /* 0xB18 */
    cSelectList confirmList;               /* 0xDA8 */
    cSelectList *nowList;                  /* 0x1038 */
    cBlockBar bgmBar;                      /* 0x1040 */
    cBlockBar seBar;                       /* 0x1220 */
    cBlockBar voiceBar;                    /* 0x1400 */
    cLoadID loadID;                        /* 0x15E0 */
    f32 fadeAlpha;                         /* 0x1784: of fadePoly when everything is dark */
    f32 confirmAlpha;                      /* 0x1788: of fadePoly behind the question */
    u8 fadePriority;                       /* 0x178C: of fadePoly behind the question */
    const f32 *cursorPos;                  /* 0x1790: 0 = no cursor */
    int selectNo;                          /* 0x1794: in selectPoly */
    f32 cursorAlpha;                       /* 0x1798 */
    f32 cursorAlphaAdd;                    /* 0x179C */
    u32 confirmReturn;                     /* 0x17A0: the action after the question */
    int confirmMsg;                        /* 0x17A4: the text of the question, index in f_ConfirmMsg */
    int confirmAll;                        /* 0x17A8: 1 = the question is about all options, 0 = only about the buttons */
    VEC buttonUV[BUTTON_UV_MAX];           /* 0x17B0 */
    int fadeEndAction;                     /* 0x1830: the action that was running before ACTION_FADE_END */
    /* size 0x1840 */
};

/* Assigns a button to a line; the line that had it gets the old button. */
void SetKeyConfig(cPadCheck::PAD_BUTTON_MEANING meaning, u32 no, u32 button);

/* The image of cIdPolyOption_Select for each line. */
extern int f_SelectPosTable2_option[cOption::OPTION_MAX];
extern int f_SelectPosTable2_keyconfig[cOption::KEY_MAX];
/* The positions of the cursor: x, y, width. */
extern VEC f_SelectPos2_Confirm[2];

#endif
