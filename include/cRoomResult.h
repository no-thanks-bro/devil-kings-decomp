#ifndef CROOMRESULT_H
#define CROOMRESULT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cGame.h"
#include "global.h"
#include "SSWk.h"
#include "sub_mori.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4FT;
class cIdPoly4G;
class cIdPoly4GT;

/* The results of a battle. */
class cRoomResult : public cIdBase
{
public:
    enum STEP
    {
        STEP_INIT = 0,
        STEP_MAIN = 1,
        STEP_SCORE = 2,
        STEP_EXIT = 3,
        STEP_RELEASE = 4
    };
    /* moveStep while the step is STEP_MAIN: move() */
    enum MOVE_STEP
    {
        MOVE_APPEAR = 0,   /* the boxes appear one after another, then the text MSG_OPEN_BOX */
        MOVE_OPEN = 1,     /* the button was pressed: each box gets the time at which it opens */
        MOVE_SHOW = 2,     /* when all are open, the cursor appears */
        MOVE_CURSOR = 3,
        MOVE_NO_BOX = 4    /* there were no boxes */
    };
    /* STEP_SCORE: score_move() */
    enum SCORE_STEP
    {
        SCORE_CLEAR = 0,  /* the treasures disappear */
        SCORE_APPEAR = 1,
        SCORE_COUNT = 2   /* the experience is counted up */
    };
    /* moveSubStep of SCORE_COUNT */
    enum COUNT_STEP
    {
        COUNT_WAIT = 0,  /* until all numbers of the list are shown */
        COUNT_DELAY = 1,
        COUNT_RUN = 2,
        COUNT_LEVEL_MAX = 3 /* the highest level is reached, only the number still increases */
    };
    /* STEP_EXIT: exit(), the window at the end */
    enum WINDOW_STEP
    {
        WINDOW_WAIT = 0,  /* waits for the button that opens it */
        WINDOW_LEVEL = 1, /* the effects of the new level */
        WINDOW_EXIT = 2,  /* "Exit Battle Results." */
        WINDOW_LEAVE = 3
    };
    enum
    {
        SHAKE_MAX = 5,
        BAR_MAX = 6,
        TRESURE_MAX = 30,
        TRESURE_LINE = 6, /* treasures per line of the list */
        ITEM_LEVEL_MAX = 4 /* only the first four items have a level */
    };
    /* The rows of levelMsg */
    enum LEVEL_MSG_KIND
    {
        LEVEL_MSG_LIFE = 0,
        LEVEL_MSG_COMBO = 1,
        LEVEL_MSG_SKILL = 2,
        LEVEL_MSG_KIND_MAX = 3
    };
    /* SSWk::kind of the marks on the boxes, the rows of rr_uv_anime_data */
    enum MARK_KIND
    {
        MARK_LEVEL_UP = 0, /* an arrow */
        MARK_NEW = 1,      /* a star */
        MARK_DISCARDED = 2 /* a cross */
    };
    /* SSWk::kind of ss_w_prog_type51(), the rows of rr_numerical_pos_data */
    enum NUMBER_KIND
    {
        NUMBER_ITEM_LEVEL = 0,   /* 4 */
        NUMBER_WEAPON_LEVEL = 4,
        NUMBER_KO = 5,           /* "Total Killed" */
        NUMBER_KO_EXP = 6,
        NUMBER_KO_2 = 7,         /* used by no part: "Siege Points" shows only its experience */
        NUMBER_EVENT_EXP = 8,
        NUMBER_FRIEND = 9,       /* "Surviving Officers" */
        NUMBER_FRIEND_EXP = 10,
        NUMBER_SPECIAL_EXP = 11, /* "Special Bonus" */
        NUMBER_SMALL = 12,       /* "Spoils" */
        NUMBER_LARGE = 13,
        NUMBER_TRESURE_EXP = 14,
        NUMBER_EQUIP_EXP_0 = 15, /* "Equipped Items" */
        NUMBER_EQUIP_EXP_1 = 16,
        NUMBER_EQUIP_EXP_2 = 17,
        NUMBER_SUBTOTAL = 18,    /* "Experience Subtotal" */
        NUMBER_RATE = 19,        /* "Difficulty Modifier" */
        NUMBER_TOTAL_SCORE = 20, /* "Total Experience": the subtotal, */
        NUMBER_TOTAL_RATE = 21,  /* the modifier */
        NUMBER_TOTAL = 22,       /* and the result */
        NUMBER_LEVEL = 23,       /* of the character */
        NUMBER_TRESURE_LEVEL = 24
    };
    /* SSWk::kind of the texts, the rows of rr_letter_pos_data */
    enum TEXT_KIND
    {
        TEXT_ITEM_LEVEL = 26, /* 4 */
        TEXT_WEAPON_ATTR = 30 /* 6: ss_w_prog_type52() */
    };
    /* SSWk::kind of ss_w_prog_type07(); the smaller values are the six positions of the skills */
    enum FACE_KIND
    {
        KIND_FACE = 8
    };
    /* The indices in work[], with the text in the images */
    enum WORK_NO
    {
        WORK_BOARD = 2,          /* 4: the strips of paper at the top and at the bottom; the last two are not visible */
        WORK_WEAPON = 6,         /* the image of the selected treasure, if it is a weapon */
        WORK_SPOILS_HEADING = 8,  /* "Spoils of War" */
        WORK_BUTTON = 9,
        WORK_BOX = 10,           /* 30 */
        WORK_BOX_WEAPON = 40,    /* 30: their contents */
        WORK_ITEM = 70,          /* the same, if it is an item or experience */
        WORK_MSG_BACK = 71,       /* 2: behind the text at the bottom */
        WORK_CURSOR = 73,
        WORK_HELP_OPEN = 74,     /* "Open" */
        WORK_HELP_NEXT = 75,     /* "See Battle Results" */
        WORK_BOX_ITEM = 76,      /* 30 */
        WORK_SCORE_BACK = 106,
        WORK_STATE = 107,        /* 4: of the selected treasure */
        WORK_STATE_DISCARDED = 107, /* "Discarded" */
        WORK_STATE_NEW = 108,    /* "New Item" */
        WORK_STATE_LEVEL_UP = 109, /* "Higher Level Item" */
        WORK_STATE_EXP = 110,    /* "Spoils" */
        WORK_SCORE = 111,        /* 7: "Battle Results", stage, face, frame of the bar, "LV", bar, a line */
        WORK_STAGE_NAME = 112,
        WORK_EXP_BAR = 116,
        WORK_SCORE_TEXT = 117,   /* 38: the lines and words of the list */
        WORK_TOTAL_SIGNS = 148,  /* "EXP x =" in the line "Total Experience" */
        WORK_EQUIP = 155,        /* 3: the equipped items */
        WORK_LEVEL_TEXT = 158,   /* "LV" */
        WORK_WINDOW = 159,       /* the window at the end */
        WORK_WINDOW_DARK = 160,
        WORK_WINDOW_TEXT = 161,
        WORK_WINDOW_HELP = 162,
        WORK_SPECIAL = 163,      /* the result of the special mission */
        WORK_EQUIP_NAME = 164,   /* 3 */
        WORK_DIFFICULTY = 167,
        WORK_EQUIP_BONUS = 168,  /* 3: "Bonus" */
        WORK_EQUIP_FAILED = 171, /* 3: "Failed" */
        WORK_LEGEND = 174,       /* 6: the legend of the marks on the boxes: star, "New Item", arrow, "Higher Level", cross, "Discarded" */
        WORK_BOX_STATE = 180,    /* 30 */
        WORK_LEGEND_BACK = 210,
        WORK_OMIKUJI = 211,      /* the lot that was drawn for the difficulty */
        WORK_ITEM_LEVEL_TEXT = 212,   /* "LV" */
        WORK_WEAPON_LEVEL_TEXT = 213, /* "LV" */
        WORK_WEAPON_ATTR = 214,  /* 6 */
        WORK_ITEM_LEVEL = 220,   /* 4 */
        WORK_WEAPON_LEVEL = 224,
        WORK_LEVEL = 225,
        WORK_COUNT_LEVEL = 226,  /* countLevel */
        WORK_SCORE_NUMBER = 227, /* 17 */
        WORK_TOTAL = 241,        /* 2: NUMBER_TOTAL_SCORE, NUMBER_TOTAL_RATE */
        WORK_LAST_NUMBER = 243   /* NUMBER_TOTAL */
    };
    /* TRESURE::kind */
    enum TRESURE_KIND
    {
        TRESURE_WEAPON = 0,
        TRESURE_ITEM = 1,
        TRESURE_EXP = 2
    };
    /* How a treasure compares with what the character already has. */
    enum TRESURE_STATE
    {
        TRESURE_NEW = 1,
        TRESURE_LEVEL_UP = 2, /* he had it at a lower level */
        TRESURE_LOWER = 3,    /* he has a better one */
        TRESURE_SAME = 4,
        TRESURE_IS_EXP = 5
    };
    /* The contents of a box. */
    struct TRESURE
    {
        u8 isRare; /* 0x0: 1 = a rare treasure */
        u8 kind;   /* 0x1: TRESURE_KIND */
        u8 no;     /* 0x2 */
        u8 level;  /* 0x3 */
    };
    /* The experience for an equipped item. */
    struct EQUIP_EXP
    {
        u8 flag; /* 0x0: PL_EQUIP_WORK::priceFlag: 1 = "Bonus", 0 = "Failed" */
        int exp; /* 0x4 */
    };

    cRoomResult();
    virtual ~cRoomResult();
    virtual int execute();
    virtual void init();
    int CheckTAKEDA();
    virtual void main();
    void score_main();
    void move();
    void score_move();
    void LetterAlphaTransaction();
    void Correct_TotalScorePos();
    int SearchTargetLevel();
    f32 Setup1stExpBar(u32, u8);
    void Setup_Cursor_Pos(u8, f32, f32);
    void exit();
    int CheckMissionAccomplishment();
    int CheckExtraStage(u16);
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
    void ss_w_Release(u8, u16);
    void ss_w_Poly(cLoadID &, SSWk *);
    void ss_w_SetTex(SSWk *);
    void ss_w_prog_type00(SSWk *);
    void ss_w_prog_type01(SSWk *);
    void FadeOut_Alpha(SSWk *, f32);
    void ss_w_prog_type02(SSWk *);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void ss_w_prog_type05(SSWk *);
    void ss_w_prog_type06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    void ss_w_prog_type09(SSWk *);
    void ss_w_prog_type10(SSWk *);
    void Setup_ItemUV(u16, u8);
    void ss_w_prog_type11(SSWk *);
    void ss_w_prog_type49(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    void ss_w_prog_type52(SSWk *);
    int move_XY(SSWk *);
    void ss_auto_repeat();
    int Substitution_Tex(u8, u32, u32);
    void SetupDark(SSWk *, f32);
    int PickupPadData();
    void BG_Control();
    int BGmove_XY(BGWk *);
    void SetupMoveBG(u8);
    void Setup_ScoreContents();
    int CheckSPIetmCombination();
    void SetupTresure();
    void SetupTresureDetail(u8, u8, u8);
    int CheckITEMUnlock(u8);
    int DecideTresureType00(u16, u8);
    void SetupItemStatus();
    int move_item_cursor();
    void BlackOut();
    void SetupEffect(SSWk *, u32, s8, u8);
    int move_widthXY(SSWk *);
    void CheckWeaponLV();
    void CheckItemLV();
    void UpdateClearData();
    virtual void toRelease()
    {
        step = STEP_RELEASE;
        exitStep = 0;
        isAborted = 1;
    }

    int step;                      /* 0x530: STEP */
    u8 exitStep;                   /* 0x534: step of release() */
    u8 moveStep;                   /* 0x535: MOVE_STEP, SCORE_STEP, WINDOW_STEP */
    u8 moveSubStep;                /* 0x536 */
    u8 field_0x537[9];             /* 0x537: padding */
    SSWk work[WORK_MAX];           /* 0x540 */
    BGWk bg[BG_MAX];               /* 0xE2A0 */
    cIdPoly4F *poly4F[1];          /* 0xE6F0: the images of work[], for each SS_POLY_KIND */
    cIdPoly4G *poly4G[1];          /* 0xE6F4 */
    cIdPoly4FT *poly4FT[250];      /* 0xE6F8 */
    cIdPoly4GT *poly4GT[1];        /* 0xEAE0 */
    u8 workNum;                    /* 0xEAE4 */
    u8 orderNext[WORK_MAX];        /* 0xEAE5: the parts to move in the next frame */
    u8 orderNow[WORK_MAX];         /* 0xEBE2: the parts to move in this frame */
    u8 *orderNowPos;               /* 0xECE0 */
    u8 *orderNextPos;              /* 0xECE4 */
    cLoadID loadId;                /* 0xECE8 */
    u16 padRepeat;                 /* 0xEE8C: like JOY_WORK::repeat, including the stick */
    s8 padRepeatStep;              /* 0xEE8E */
    s8 padRepeatTimer;             /* 0xEE8F */
    int cursor[8];                 /* 0xEE90: [0] = the selected box in tresure[], the others only set to 0 */
    u8 field_0xeeb0[0x12];         /* 0xEEB0: not used */
    s16 timer;                     /* 0xEEC2 */
    s16 seTimer;                   /* 0xEEC4: frames until the next sound of the counter */
    u8 field_0xeec6[0xA];          /* 0xEEC6: padding */
    cShake shake[SHAKE_MAX];       /* 0xEED0 */
    ShakeParam shakeParam;         /* 0xF150 */
    u8 field_0xf190[0x8C];         /* 0xF190: not used */
    u32 score;                     /* 0xF21C: total experience of the battle, "Experience Subtotal" */
    u32 countExp;                  /* 0xF220: his experience while the bar is filling; at the end it is set to addExp, which is never read */
    u32 countSpeed;                /* 0xF224: experience added per frame */
    f32 addExp;                    /* 0xF228: the experience he receives, "Total Experience": score * scoreRate */
    int countRest;                 /* 0xF22C: the part of addExp still to be counted */
    f32 countAddExp;               /* 0xF230: the part of addExp already counted, the number that increases */
    f32 scoreRate;                 /* 0xF234: ScoreMultiData of the difficulty */
    u8 targetLevel;                /* 0xF238: the level at the end */
    u8 countLevel;                 /* 0xF239: the level shown now */
    f32 targetBarW;                /* 0xF23C: length of the bar at the end */
    f32 barW;                      /* 0xF240: current length of the bar */
    f32 expBarScale;               /* 0xF244: width of the bar per point of experience */
    SSBlackOut blackOut;           /* 0xF248 */
    u8 field_0xf25c[4];            /* 0xF25C: not used */
    f32 barPos[BAR_MAX][4][4];     /* 0xF260: the corners of the bars, see ss_w_prog_type49() */
    u8 field_0xf3e0[2];            /* 0xF3E0: not used */
    u8 pauseAction;                /* 0xF3E2: SS_PAUSE_ACTION */
    u8 pauseStep;                  /* 0xF3E3 */
    f32 pauseAlpha;                /* 0xF3E4 */
    u8 field_0xf3e8[8];            /* 0xF3E8: not used */
    int listTop;                   /* 0xF3F0: the first visible line of a list, for ss_w_prog_type11() (like
                                      cWeaponSelect::itemTop); never set, no part has this type */
    u8 field_0xf3f4[8];         /* 0xF3F4: not used */
    JOY_WORK pad;                  /* 0xF3FC: the first controller */
    u8 isMsg;                      /* 0xF450: 1 = a text is shown at the bottom */
    u8 field_0xf451;               /* 0xF451: padding */
    s16 msgTimer;                  /* 0xF452: frames until it appears */
    int msgNo;                     /* 0xF454 */
    int msgPos;                    /* 0xF458: MSG_POS: a row of rr_msg_pos_data */
    SSLetterFade letterFade;       /* 0xF45C */
    TRESURE tresure[TRESURE_MAX];  /* 0xF464 */
    u8 tresureUse[TRESURE_MAX];    /* 0xF4DC: 1 = the cursor can select it */
    int KONum;                     /* 0xF4FC: number of defeated enemies */
    int KOExp;                     /* 0xF500: the experience for them */
    int friendNum;                 /* 0xF504: number of units of the player's side that are on the map at the end */
    int friendExp;                 /* 0xF508 */
    u8 field_0xf50c[4];            /* 0xF50C: not used */
    int eventExp;                  /* 0xF510: "Siege Points" */
    u8 isSpecial;                  /* 0xF514: 1 = the special mission was completed */
    int specialExp;                /* 0xF518 */
    int expSmallNum;               /* 0xF51C: number of treasures worth 30 points of experience */
    int expLargeNum;               /* 0xF520: number of treasures worth 100 points */
    int tresureExp;                /* 0xF524: the experience for both */
    EQUIP_EXP equipExp[PLUS_ITEM_MAX]; /* 0xF528 */
    u32 boxNum;                    /* 0xF540: number of ordinary boxes; the rare ones follow them */
    u32 rareBoxNum;                /* 0xF544: number of rare boxes found */
    u32 allBoxNum;                 /* 0xF548: both */
    u8 tresureState[TRESURE_MAX];  /* 0xF54C: TRESURE_STATE */
    u8 field_0xf56a[2];            /* 0xF56A: not used */
    s16 openRest;                  /* 0xF56C: number of boxes that still have to appear, then to open; in SCORE_COUNT: 1 = all numbers are shown */
    s16 openNum;                   /* 0xF56E: number of boxes on the screen */
    u8 tresureLevel;               /* 0xF570: of the selected treasure */
    u8 oldLevel;                   /* 0xF571: the level before the battle */
    u8 oldItemLevel[ITEM_MAX];     /* 0xF572 */
    u8 oldWeaponLevel[PL_WEAPON_MAX]; /* 0xF5C2 */
    u8 isItemSet;                  /* 0xF5C8: CheckSPIetmCombination() */
    u16 levelMsg[LEVEL_MSG_KIND_MAX][PL_WEAPON_MAX]; /* 0xF5CA: the texts about the effects of the new level */
    u16 levelMsgList[LEVEL_MSG_KIND_MAX * PL_WEAPON_MAX]; /* 0xF5EE: the same without gaps */
    u16 levelMsgNo;                /* 0xF612: index of the text shown */
    int restCountry;               /* 0xF614: see CheckTAKEDA(): the territories that remain with Shingen */
    int takenCountry;              /* 0xF618: the territories of Shingen that go to the winner */
    u8 isAborted;                  /* 0xF61C: 1 = ended by toRelease(): STREAM_EVENT fades out too, and the data goes back to the last saved state */
    u8 extraStage;                 /* 0xF61D: PLAYER_STATUS::extraStage at the start */
    u8 field_0xf61e[0x2];          /* 0xF61E: padding */
    /* size 0xF620 */
};

/* From value on, a number has this many more digits after the first one. */
struct FIGURE_DATA
{
    u32 value;
    int figures;
};

/* The tables of cRoomResult_data */
extern SS_W_DATA room_result_poly_data[];
extern SSMoveData rr_type03_speed_data[];
extern SSMoveData rr_BG_speed_data[];
extern SSLetterData rr_letter_pos_data[];
extern SSLetterData rr_msg_pos_data[];
extern SSNumberData rr_numerical_pos_data[];
extern f32 rr_letter_color_data[][4];
extern SSBarData RR_BarData[];
extern u32 rr_ItemTexData[];
extern int rr_SpcialBonusData[];
extern SSUVData rr_uv_anime_data[][4];
extern u16 TresureType00Data[][2][3];
extern u16 TresureDataTypeData[];
extern u8 TresureType01Data[2][3][6];
extern u8 TresureType02Data[2][7][6];
extern u16 TresureITEMOmikujiData[][2]; /* the probability of a lot (of 0x100, the sum of all rows up to this one), and the lot */
extern u16 TresureITEMData[][7][4];
extern u16 TresureWEAPONData[][6][5];
extern u16 ValuableTresureITEMData[][30][2];
extern u32 OmikujiTexData[7];
extern FIGURE_DATA FigureSearchData[9];
extern u8 RR_UVanimeMaxData[];
extern f32 ScoreMultiData[];
extern s16 TC_side_L_data[5];
extern s16 TC_side_R_data[5];
extern u8 RR_type07_FaceUVData[][2];
extern u8 RR_type07_TechUVData[7][2];
extern u8 RR_type10_ItemUVData[4][2];
extern u8 RR_type10_WeaponUVData[][2];
extern s16 RR_MoveBGTimeData[2][9];
extern f32 rr_eff_correct_data[][2];
extern f32 RR_type05_data[4][8];
extern ShakeParam RR_ShakeData[5];
extern u32 WeaponAttrData[PLAYER_MAX][PL_WEAPON_MAX];

#endif
