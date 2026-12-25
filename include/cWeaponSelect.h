#ifndef CWEAPONSELECT_H
#define CWEAPONSELECT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "SSWk.h"
#include "global.h"
#include "sub_id.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4FT;
class cIdPoly4G;
class cIdPoly4GT;

/* A text at the bottom of the screen. */
struct SSMsg
{
    u8 use;            /* 0x0 */
    s16 timer;         /* 0x2: frames until it appears */
    u32 msgNo;         /* 0x4 */
    int posNo;         /* 0x8: its row in ws_msg_pos_data */
    SSLetterFade fade; /* 0xC */
};

/* The choice of weapon and items before a battle. */
class cWeaponSelect : public cIdBase
{
public:
    /* step */
    enum
    {
        STEP_INIT = 0,
        STEP_MAIN = 1,
        STEP_EXIT = 2,
        STEP_RELEASE = 3
    };
    /* routine[1] of STEP_INIT */
    enum
    {
        INIT_LOAD = 0,
        INIT_END = 1
    };
    /* routine[0] of STEP_EXIT */
    enum
    {
        EXIT_START = 0,
        EXIT_END = 1
    };
    /* moveStep of STEP_RELEASE */
    enum RELEASE
    {
        RELEASE_START = 0,
        RELEASE_DARK = 1, /* until the screen is dark */
        RELEASE_FREE = 2, /* gives everything back */
        RELEASE_MOVIE_REQ = 3,
        RELEASE_MOVIE_WAIT = 4,
        RELEASE_MOVIE = 5,
        RELEASE_MOVIE_2_REQ = 6,
        RELEASE_MOVIE_2_WAIT = 7,
        RELEASE_MOVIE_2 = 8,
        RELEASE_END = 99
    };
    /* releaseStep of RELEASE_MOVIE and RELEASE_MOVIE_2 */
    enum
    {
        MOVIE_RUN = 0,
        MOVIE_1_OVER = 1, /* until the screen may get dark */
        MOVIE_1_DARK = 2,
        MOVIE_1_SKIP = 10, /* the player does not want to see it */
        MOVIE_1_STOP = 11,
        MOVIE_2_SKIP = 1,
        MOVIE_2_STOP = 2
    };
    enum
    {
        BLACK_OUT_END = 99 /* SSBlackOut::step behind the end */
    };
    enum
    {
        ORDER_NONE = 0xFF, /* the end of orderNow[] */
        WORK_MAX = 253,
        BG_MAX = 12,
        LIST_ITEM_MAX = 12, /* items on the screen at once */
        CURSOR_EFFECT_EQUIP = 2, /* cursorEffectNo: behind the lines of the first menu those of the equipment */
        CURSOR_EFFECT_MAX = 5,
        NUMBER_MAX = 30,
        MSG_MAX = 2
    };
    /* routine[0]: which part of the choice runs */
    enum
    {
        SELECT_MENU = 0,
        SELECT_EQUIP = 1,
        SELECT_YES_NO = 2,
        SELECT_TECH = 3,
        SELECT_WEAPON = 4,
        SELECT_ITEM = 5
    };
    /* routine[1] of the techniques, the weapons and the items */
    enum
    {
        CHOICE_START = 0, /* the list slides in */
        CHOICE_MAIN = 1,
        CHOICE_DETAIL = 2 /* what goes into the place, or what the weapon can do */
    };
    /* The sheets, places in bg[] */
    enum
    {
        BG_FIXED = 0,       /* it stays */
        BG_TECH_LIST = 1,   /* the lists come in from the right */
        BG_WEAPON_LIST = 2,
        BG_ITEM_LIST = 3,
        BG_EQUIP = 4,       /* the lines of the equipment: techniques, weapon, items */
        BG_STATUS = 8       /* level, gauges and numbers */
    };
    /* Rows of ws_type04_speed_data: the places in the lists, where the cursors stand */
    enum
    {
        SPEED_DATA_ITEM = 0,
        SPEED_DATA_WEAPON = 12,
        SPEED_DATA_TECH = 18
    };
    enum MENU
    {
        MENU_EQUIP = 0, /* "Prepare" */
        MENU_START = 1, /* "Engage" */
        MENU_MAX = 2
    };
    enum EQUIP
    {
        EQUIP_TECH = 0,
        EQUIP_WEAPON = 1,
        EQUIP_ITEM = 2,
        EQUIP_MAX = 3
    };
    enum RESULT
    {
        RESULT_NONE = 0,
        RESULT_OK = 1,
        RESULT_CANCEL = 2,
        RESULT_TECH_OFF = 3 /* a technique was taken off */
    };
    /* movieWk.action */
    enum
    {
        MOVIE_PLAY_2 = 0,
        MOVIE_PLAY = 1,
        MOVIE_STOP = 2,
        MOVIE_MOVE = 3,
        MOVIE_RELEASE = 4
    };
    /* movieWk.step */
    enum MOVIE_STEP
    {
        MOVIE_STEP_INIT = 0,
        MOVIE_STEP_RUN = 1,
        MOVIE_STEP_RELEASED = 2
    };
    /* movieWk.subStep */
    enum
    {
        MOVIE_REQUEST = 0,
        MOVIE_WAIT = 1 /* until it plays */
    };
    /* SSWk::step of the type 04 */
    enum SLIDE_STEP
    {
        SLIDE_NONE = 0,
        SLIDE_OUT = 1,
        SLIDE_IN = 2
    };
    /* and its subStep */
    enum
    {
        SLIDE_WAIT = 0,
        SLIDE_START = 1,
        SLIDE_MOVE = 2
    };
    /* SSWk::step of the type 53 */
    enum NAME_STEP
    {
        NAME_FADE_IN = 1,
        NAME_STAY = 2
    };
    enum INFO
    {
        INFO_NONE = 0,
        INFO_OPEN = 1,
        INFO_CLOSE = 2
    };
    /* places in work[] */
    enum WORK_NO
    {
        WORK_ENEMY_TEXT = 1,       /* "Enemy General" */
        WORK_EQUIP_MARK = 8,       /* 3: beside the chosen line of the equipment */
        WORK_ENEMY_NAME = 12,      /* and his name */
        WORK_TECH = 13,            /* 2: the names of the techniques that he has with him */
        WORK_ITEM_LIST = 15,       /* 12: the items to choose from */
        WORK_PL_ATTRIBUTE = 27,    /* the sign of what the character himself burns or freezes with */
        WORK_WEAPON_ATTRIBUTE = 28, /* the sign of what the weapon that he has with him burns or freezes with */
        WORK_WEAPON_LIST_ATTRIBUTE = 29, /* 6: the same of the weapons to choose from */
        WORK_WEAPON_PARAM_TEXT = 35, /* 6: "ATK" and "DEF" */
        WORK_WEAPON_LV_TEXT = 41,  /* 6: "LV" */
        WORK_WEAPON_PICTURE = 47,  /* 6 */
        WORK_TECH_LIST = 53,       /* the techniques to choose from */
        WORK_ITEM_SLOT = 59,       /* the items that he has with him */
        WORK_WEAPON_EQUIPPED = 62, /* the picture of the weapon that he has with him */
        WORK_MAP = 63,             /* of the stage; goes away while a list is open */
        WORK_TECH_FRAME = 67,      /* the empty frames of the techniques to choose from */
        WORK_PL_NAME = 77,
        WORK_BUTTON_OK = 80,
        WORK_BUTTON_BACK = 81,
        WORK_EQUIP_LIGHT = 82,     /* 3: over the chosen line of the equipment */
        WORK_TECH_SLOT_CURSOR = 85,
        WORK_ITEM_SLOT_CURSOR = 86,
        WORK_ITEM_CURSOR = 87,
        WORK_YES_NO_CURSOR = 88,
        WORK_WEAPON_CURSOR = 89,
        WORK_TECH_CURSOR = 90,
        WORK_WEAPON_CHECK = 91,    /* the tick at the weapon that he has with him */
        WORK_MENU_LIGHT = 92,      /* 2: the same two for the first menu */
        WORK_ITEM_BAR_MARK = 94,   /* on the bar beside the list of items */
        WORK_MENU_MARK = 95,
        WORK_ITEM_CHECK = 104,     /* 3: the ticks at the items that he has with him */
        WORK_WEAPON_SHADE = 117,   /* 6: over the picture, behind its numbers */
        WORK_YES_NO_SHADE = 123,   /* the dark behind the question */
        WORK_YES_NO = 124,         /* the question before the start: board, text, yes, no */
        PART_NO_ALPHA = 123,       /* its brightness stays as it is */
        WORK_LEVEL_GAUGE = 128,    /* life, attack and defence of the level */
        WORK_GAUGE = 131,          /* and with the weapon and the items */
        WORK_TECH_CHECK = 134,     /* 2: in the list, at those that he has with him */
        WORK_CURSOR_LIGHT = 136,   /* 5: a light that grows out of the cursor, one for each list */
        WORK_WIN_TEXT = 145,       /* 2: how the battle is won, how it is lost */
        WORK_WEAPON_EXPLAIN_LV_TEXT = 148, /* "LV" in the explanation */
        WORK_ITEM_EXPLAIN_LV_TEXT = 149,
        WORK_WEAPON_ELEMENT = 150, /* 6: "Fire", "Ice", ... */
        WORK_STATUS = 156,         /* numbers: level, combo stock, life, attack, defence */
        WORK_EQUIPPED_LV = 161,    /* and those of the weapon that he has with him */
        WORK_EQUIPPED_ATTACK = 162,
        WORK_EQUIPPED_DEFENCE = 163,
        WORK_WEAPON_ATTACK = 164,  /* 6 numbers */
        WORK_WEAPON_DEFENCE = 170, /* 6 */
        WORK_WEAPON_LV = 176,      /* 6 */
        WORK_ITEM_EXPLAIN_LV = 182, /* 4: the level of an item that everyone has */
        WORK_WEAPON_EXPLAIN_LV = 186, /* the level of the weapon under the cursor */
        WORK_PL_MEMBER = 187,      /* the names of the own side */
        WORK_EM_MEMBER = 200       /* and of the enemies */
    };

    cWeaponSelect();
    virtual ~cWeaponSelect();
    virtual int execute();
    virtual void init();
    void move();
    virtual void main();
    void select_MENU();
    void select_MENU3();
    void select_TECH();
    void select_WEAPON();
    void select_ITEM();
    int CheckSameITEM();
    void DispITEM1stExplan();
    void select_YES_or_NO();
    void Setup_Cursor_Pos(u8, f32, f32); /* return type ? */
    void exit();
    u8 CheckMoviePlay();
    int CheckAnimePlay();
    virtual void release();
    void move_ss_work();
    void ss_w_setup_init_data();
    void ss_w_transcation(SSWk *);
    void ss_w_SetCenter(SSWk *);
    void ss_w_get_UV(SSWk *, VEC &);
    void ss_w_set_UV(SSWk *, VEC &);
    void ss_w_get_XYWH(SSWk *, VEC &);
    void ss_w_set_XYWH(SSWk *, VEC &);
    void ss_w_DrawOff(u8, u16);
    void ss_w_DrawOn(u8, u16);
    void ss_w_update(u8, u16);
    void ss_w_Poly(cLoadID &, SSWk *);
    void ss_w_SetTex(SSWk *);
    void ss_w_prog_type00(SSWk *);
    void ss_w_prog_type01(SSWk *);
    void FadeOut_Alpha(SSWk *, f32);
    void ss_w_prog_type02(SSWk *);
    int move_widthXY(SSWk *);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void ss_w_prog_type05(SSWk *);
    void ss_w_prog_type06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    void ss_w_prog_type09(SSWk *);
    void ss_w_prog_type10(SSWk *);
    void ss_w_prog_type11(SSWk *);
    void ss_w_prog_type49(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    void ss_w_prog_type52(SSWk *);
    void ss_w_prog_type53(SSWk *);
    int move_XY(SSWk *);
    void ss_auto_repeat();
    int Substitution_Tex(u8, u32, u32);
    void SetupDark(SSWk *, f32);
    int PickupPadData();
    void BG_Control();
    int BGmove_XY(BGWk *);
    void UpdateBarStatus(u8, u8);
    void SetupMoveBG(u8);
    void MovieControl();
    void BlackOut();
    void SetupEffect(SSWk *, u32, s8, u8);
    void SetupEffectAllOff();
    void Setup_1stTech(u16);
    void SetupDCButton();
    virtual void toRelease()
    {
        step = STEP_RELEASE;
        moveStep = RELEASE_START;
        releaseStep = MOVIE_RUN;
        isStopEvent = 1;
    }

    int step;                                /* 0x530: STEP */
    u8 moveStep;                             /* 0x534: RELEASE */
    u8 releaseStep;                          /* 0x535: first what comes next (cGame::GAME_R1), then the step of the movie */
    u8 routine[4];                           /* 0x536: [0] SELECT_..., [1] CHOICE_... */
    u8 field_0x53a[0x6];                     /* 0x53A: padding */
    SSWk work[WORK_MAX];                     /* 0x540 */
    BGWk bg[BG_MAX];                         /* 0xE2A0 */
    SSWk movieWk;                            /* 0xE6F0: the movie, a part outside of the list */
    cIdPoly4F *poly4F[1];                    /* 0xE7D0: the pictures of work[], for each SS_POLY_KIND */
    cIdPoly4G *poly4G[1];                    /* 0xE7D4 */
    cIdPoly4FT *poly4FT[250];                /* 0xE7D8 */
    cIdPoly4GT *poly4GT[1];                  /* 0xEBC0 */
    u8 workNum;                              /* 0xEBC4 */
    u8 orderNext[WORK_MAX];                  /* 0xEBC5: the parts to move in the next frame */
    u8 orderNow[WORK_MAX];                   /* 0xECC2: and in this one */
    u8 *orderNowPos;                         /* 0xEDC0 */
    u8 *orderNextPos;                        /* 0xEDC4 */
    cLoadID loadId;                          /* 0xEDC8 */
    u16 padRepeat;                           /* 0xEF6C: as JOY_WORK::repeat, with the stick */
    s8 padRepeatStep;                        /* 0xEF6E */
    s8 padRepeatTimer;                       /* 0xEF6F */
    union
    {
        struct
        {
            int menuCursor;                          /* 0xEF70: MENU */
            int equipCursor;                         /* 0xEF74: EQUIP */
            int yesNoCursor;                         /* 0xEF78: 0 = yes */
            int techSlot;                            /* 0xEF7C: which of the techniques that he has with him */
            int techNo;                              /* 0xEF80: the technique that the cursor stands on */
            int weaponCursor;                        /* 0xEF84 */
            int itemSlot;                            /* 0xEF88: which of the items that he has with him */
            int itemPlace;                           /* 0xEF8C: the place on the screen, 0 to 11, that the cursor stands on */
        };
        int cursors[8];                      /* 0xEF70: all of them */
    };
    u8 field_0xef90[0xC];                    /* 0xEF90: not used */
    int itemCursor;                          /* 0xEF9C: the item that the cursor stands on: itemTop + itemPlace */
    u8 field_0xefa0[0x2];          /* 0xEFA0: not used */
    u16 field_0xefa2;              /* 0xEFA2: only set to 0, by exit() */
    u8 isMovieShown;                         /* 0xEFA4 */
    u8 field_0xefa5[0x3];          /* 0xEFA5: padding */
    int result;                              /* 0xEFA8: RESULT: what the part of the choice returned */
    cDrawNumber number[NUMBER_MAX];          /* 0xEFAC */
    cDrawNumber field_0xf9fc;                /* 0xF9FC: not used */
    cDrawNumber field_0xfa54;                /* 0xFA54: not used */
    u8 field_0xfaac[0x14];         /* 0xFAAC: not used */
    SSBlackOut blackOut;                     /* 0xFAC0 */
    u8 field_0xfad4[0x18E];        /* 0xFAD4: not used */
    u8 pauseAction;                          /* 0xFC62: SS_PAUSE_ACTION */
    u8 pauseStep;                            /* 0xFC63 */
    f32 pauseAlpha;                          /* 0xFC64 */
    u8 field_0xfc68[0x8];          /* 0xFC68: not used */
    int itemTop;                             /* 0xFC70: the first item of the list on the screen */
    u8 isInfoNG;                             /* 0xFC74: the window with the names of the two sides cannot be opened; nothing sets it to 0 */
    u8 isWeaponDetail;                       /* 0xFC75: the list of the weapons shows more about them */
    u8 field_0xfc76[0x2];          /* 0xFC76: padding */
    int infoRequest;                         /* 0xFC78: INFO: open or close that window */
    int movieFileNo;                         /* 0xFC7C: the movie in front of the battle, 0 = none */
    int movieFileNo2;                        /* 0xFC80: and the one behind it */
    u8 cursorEffectNo;                       /* 0xFC84: the light round the cursor that is on */
    u8 field_0xfc85[0x3];          /* 0xFC85: padding */
    JOY_WORK pad;                            /* 0xFC88 */
    SSMsg msg[MSG_MAX];                      /* 0xFCDC */
    u8 isStopEvent;                /* 0xFD04: 1 = the end stops a stream of the events too */
    /* size 0xFD10 */
};

/* The tables of the screen */
extern SSPolyData weapon_select_poly_data[]; /* its parts */
extern u16 ws_cursor_parent_data[];          /* the part that a light round the cursor belongs to */
extern SS_XY ws_cursor_correct_data[];
extern f32 ws_cursor_effect_data[][8];
extern f32 ws_cursor_effect_data2[];
extern SSMoveData ws_type03_speed_data[];
extern SSMoveData ws_type04_speed_data[];
extern SSMoveData ws_BG_speed_data[];
extern s16 MoveBGTimeData[2][9];
extern u8 Tech1stData[][2];
extern SSLetterData ws_letter_pos_data[];
extern SSLetterData ws_name_pos_data[];
extern SSNumberData ws_numerical_pos_data[];
extern f32 ws_letter_color_data[][4];
extern f32 ws_eff_correct_data[][2];
extern u32 ws_ItemTexData[];
extern SSLetterData ws_msg_pos_data[];
extern u16 ws_PLMemberData[][13];      /* the names of the own side, for each character */
extern u16 ws_EMMemberData[][10];      /* and of the enemies, for each stage */
extern SS_XY WS_Menu1CursorData[];
extern SS_XY WS_Menu2CursorData[];
extern SS_XY WS_Menu3CursorData[];
extern s8 WS_SelectWeaponCursorData[]; /* the weapon beside each one */
extern s8 WS_SelectItemCursorData[][16]; /* the row to the left and to the right of each one */
extern s8 WS_SelectTechCursorData[];   /* the technique beside each one */
extern u32 WS_MenuLetterData00[];      /* what the menus say about their rows */
extern u32 WS_MenuLetterData01[];
extern u32 ws_opening_movie_data[];
extern u32 WeaponAttrData[][6];             /* a text for each weapon of each character, 0 = none */
extern u16 convert_item_no[];          /* the number of an item in a battle */
extern SS_XY ITEM_EquipmentIcon_PosData[];
extern SS_XY EquipmentIcon_PosData[];
extern SS_XY TECH_EquipmentIcon_PosData[];
extern u8 WS_type07_FaceUVData[][2];
extern u8 WS_type07_TechUVData[][2];
extern u8 WS_type07_TechUVConvertData[][6];
extern u8 WS_type08_AttributeUVData[][2];
extern u8 WS_type08_WeaponUVData[][2];
extern u8 WS_type08_EMNameUVData[][2];
extern u8 WS_type09_ItemUVData[][2];
extern u8 WS_type10_ItemUVData[][2];

#endif
