#ifndef COCKPITPARTS_PAUSE_H
#define COCKPITPARTS_PAUSE_H

#include "types.h"
#include "cCockpitParts.h"
#include "cIdObject.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

/* A volume as ten blocks side by side. */
class cBlockBar : public cIdPolyGroup
{
public:
    enum
    {
        BLOCK_MAX = 10
    };

    cBlockBar();
    ~cBlockBar();
    void init(bool isTexture, cTexManager *texManager);
    void setPolyTemplete(const PolyData *empty, const PolyData *full);
    /* space: the distance between two blocks. */
    void setOffset(f32 x, f32 y, f32 space);
    void setBlock(int num);

    cIdPoly4F *blockPoly[BLOCK_MAX];     /* 0x054: this or blockTexPoly is used, depending on isTexture */
    cIdPoly4FT *blockTexPoly[BLOCK_MAX]; /* 0x07C */
    cTexManager *texManager;             /* 0x0A4 */
    int isTexture;                       /* 0x0A8 */
    PolyData emptyData;                  /* 0x0B0 */
    PolyData fullData;                   /* 0x140 */
    int blockNum;                        /* 0x1D0: number of full blocks */
    f32 offsetX;                         /* 0x1D4 */
    f32 offsetY;                         /* 0x1D8 */
    f32 space;                           /* 0x1DC */
    /* size 0x1E0 */
};

/* The images that all pages of the pause menu share. */
class cIdPolyGroupe_Common : public cIdPolyGroup
{
public:
    cIdPolyGroupe_Common();
    ~cIdPolyGroupe_Common();
    void init();

    cIdPoly4F *backPoly;       /* 0x54: darkens the battle */
    cIdPoly4FT *buttonBarPoly; /* 0x58: the strip behind the buttons at the bottom */
    cIdPoly4FT *cursorPoly;    /* 0x5C */
    /* size 0x60 */
};

class cIdPolyGroup_Menu : public cIdPolyGroup
{
public:
    cIdPolyGroup_Menu();
    ~cIdPolyGroup_Menu();
    void init();

    cIdPoly4FT *stageNamePoly;    /* 0x54: the name of the stage */
    cIdPoly4FT *winIconPoly;      /* 0x58: a crown, above the condition for winning */
    cIdPoly4FT *loseIconPoly;     /* 0x5C: a skull, above the condition for losing */
    cIdPoly4FT *plFacePoly;       /* 0x60 */
    cIdPoly4FT *plNamePoly;       /* 0x64 */
    cIdPoly4FT *emFacePoly;       /* 0x68: opposite the player; in STAGE_DEFENCE it has another position */
    cIdPoly4FT *emNamePoly;       /* 0x6C */
    cIdPoly4FT *vsPoly;           /* 0x70: "VS" between the two faces */
    cIdPoly4FT *selectButtonPoly; /* 0x74: the buttons, each before its text: the direction buttons */
    cIdPoly4FT *okButtonPoly;     /* 0x78: cross */
    cIdPoly4FT *startButtonPoly;  /* 0x7C: START */
    /* size 0x80 */
};

class cIdPolyGroup_Option : public cIdPolyGroup
{
public:
    cIdPolyGroup_Option();
    ~cIdPolyGroup_Option();
    void init();

    cIdPoly4FT *buttonBar2Poly;    /* 0x54: a second strip above the one of cIdPolyGroupe_Common */
    cIdPoly4FT *titlePoly;         /* 0x58: "Options" */
    cIdPoly4FT *selectButtonPoly;  /* 0x5C: the direction buttons */
    cIdPoly4FT *defaultButtonPoly; /* 0x60: square: restores the defaults */
    cIdPoly4FT *cancelButtonPoly;  /* 0x64: triangle */
    /* size 0x68 */
};

class cIdPolyGroup_Confirm : public cIdPolyGroup
{
public:
    cIdPolyGroup_Confirm();
    ~cIdPolyGroup_Confirm();
    void init();

    cIdPoly4FT *selectButtonPoly; /* 0x54: the direction buttons */
    cIdPoly4FT *okButtonPoly;     /* 0x58: cross */
    cIdPoly4FT *cancelButtonPoly; /* 0x5C: triangle */
    /* size 0x60 */
};

/* The pause menu of a battle: the map with the objectives, the options, and the question whether to give up. */
class cCockpit_Pause : public cCockpitParts
{
public:
    enum
    {
        ACTION_FADE = 7,
        ACTION_MENU_INIT = 8,
        ACTION_MENU = 9,
        ACTION_OPTION_INIT = 10,
        ACTION_OPTION = 11,
        ACTION_CONFIRM_INIT = 12,
        ACTION_CONFIRM = 13,
        ACTION_FADE_END = 14 /* back to the title screen */
    };
    /* The lines of the three lists. */
    enum
    {
        MENU_OPTION = 0,
        MENU_BACK_TITLE = 1,
        MENU_MAX = 2
    };
    enum
    {
        OPTION_VIBRATION = 0,
        OPTION_BGM = 1,
        OPTION_SE = 2,
        OPTION_VOICE = 3,
        OPTION_LIFE_BAR = 4,
        OPTION_MAX = 5
    };
    enum
    {
        CONFIRM_BACK_TITLE = 0,
        CONFIRM_MAX = 1
    };
    /* The three volumes. */
    enum
    {
        BAR_BGM = 0,
        BAR_SE = 1,
        BAR_VOICE = 2,
        BAR_MAX = 3
    };

    cCockpit_Pause();
    virtual ~cCockpit_Pause();
    int setPause();
    int isEndPause();
    void init(cLoadID *loadID);
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void setIDPoly(cLoadID *loadID);
    void release();
    virtual void move();
    void init_Pause();
    void move_Fade();
    void move_Fade_end();
    void init_Menu();
    void move_Menu();
    /* Sets the option lines to the current settings. */
    void update_Option();
    void init_Option();
    void move_Option();
    void init_Confirm();
    void _draw_Confirm();
    void move_Confirm();
    void end_Pause();
    /* Makes the cursor blink. */
    void move_Cursor();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 1; }
    virtual int getWorkSize() { return 1; }
    int isSelectBackTitle() { return selectBackTitle; }

    PolyData poly[1];                 /* 0x120 */
    u8 workData[1];                   /* 0x1B0: not used, getWorkSize() bytes */
    f32 backAlpha;                    /* 0x1B4: alpha at the end of the fade */
    int isPause;                      /* 0x1B8 */
    int selectBackTitle;              /* 0x1BC */
    VEC emFaceXYWH;                   /* 0x1C0: as in the file */
    int isMultiGauge;                 /* 0x1D0: 1 = the gauge was shown before the pause */
    f32 multiGauge;                   /* 0x1D4 */
    const f32 *cursorPos;             /* 0x1D8 */
    f32 cursorAlpha;                  /* 0x1DC */
    f32 cursorAlphaAdd;               /* 0x1E0 */
    cIdPolyGroupe_Common commonPoly;  /* 0x1E4 */
    cIdPolyGroup_Menu menuPoly;       /* 0x244 */
    cIdPolyGroup_Option optionPoly;   /* 0x2C4 */
    cIdPolyGroup_Confirm confirmPoly; /* 0x32C */
    cSelectList menuList;             /* 0x38C */
    cSelectList optionList;           /* 0x61C */
    cSelectList confirmList;          /* 0x8AC */
    cSelectList *nowList;             /* 0xB3C */
    cBlockBar bgmBar;                 /* 0xB40 */
    cBlockBar seBar;                  /* 0xD20 */
    cBlockBar voiceBar;               /* 0xF00 */
    /* size 0x10E0 */
};

/* The position of the cursor on each line: x, y, width. */
extern VEC f_SelectPosTable_menu[cCockpit_Pause::MENU_MAX];
extern VEC f_SelectPosTable_option[cCockpit_Pause::OPTION_MAX];
extern VEC f_SubSelectPos_Confirm[2];
/* The distances between two letters and between two lines. */
extern f32 f_TextMargin_Confirm[2];

void TestVibration();
/* Returns x, y and scale of the map of a stage in the pause menu. */
f32 *GetPauseMapInfo(u32 roomNo);

#endif
