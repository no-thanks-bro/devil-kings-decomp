#ifndef CMISSIONACCOMPLISHMENT_H
#define CMISSIONACCOMPLISHMENT_H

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

/* What is shown when all countries are won: the map with them, the result of each battle, then the ending. */
class cMissionAccomplishment : public cIdBase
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
    /* moveStep while the step is STEP_MAIN: move(), the map */
    enum MOVE_STEP
    {
        MOVE_START = 0,
        MOVE_DELAY = 1,
        MOVE_FLASH_WON = 2,  /* the countries of the last battle flash, then they take his colour */
        MOVE_FLASH_ALL = 3,  /* all flash, and the character appears */
        MOVE_TITLE = 4,      /* the words "Total" and "Conquest" come in */
        MOVE_FLASH_AGAIN = 5,
        MOVE_VOICE = 6,      /* an effect hides that the status goes away; he speaks */
        MOVE_WAIT = 7,
        MOVE_DARK = 8
    };
    /* STEP_SCORE: score_move(), the battles */
    enum SCORE_STEP
    {
        SCORE_DELAY = 0,
        SCORE_SHOW = 1,
        SCORE_WAIT = 2
    };
    enum
    {
        WORK_MAX = 253,
        BG_MAX = 12,
        FLASH_MAX = 5,
        TIMING_MAX = 8,
        TIME_MAX = 8, /* battles of a story */
        ORDER_NONE = 0xFF, /* ends orderNow */
        SHAKE_MAX = 5,
        BAR_MAX = 6
    };
    /* The sheets that move */
    enum BG_NO
    {
        BG_MAP = 2,    /* goes down when all countries are his */
        BG_RESULT = 3, /* the pictures of the list with the battles; below the screen until then */
        BG_STATUS = 4  /* the parchment "Road to Conquest" and the strength of the character */
    };
    /* The colours that flash, flash[]: as in cStageSelect */
    enum FLASH_NO
    {
        FLASH_SELECT = 0,
        FLASH_ATTACK = 2,   /* the countries of the last battle */
        FLASH_OWN = 4,      /* all, in his colour */
        FLASH_DATA_LORD = 4 /* SSWk::kind: the row of the first lord in FlashColorData */
    };
    /* SSWk::kind of ss_w_prog_type51(), the rows of ma_numerical_pos_data. 0 to 31: four for each battle, 32 to 35: the same of the sum */
    enum NUMBER_KIND
    {
        NUMBER_TOTAL_HOUR = 32,
        NUMBER_TOTAL_MIN = 33,
        NUMBER_TOTAL_SEC = 34,
        NUMBER_TOTAL_KO = 35,
        NUMBER_LEVEL = 36,
        NUMBER_COMBO = 37,       /* how many times "Fury Drive" can be charged */
        NUMBER_LIFE = 38,
        NUMBER_ATTACK = 39,
        NUMBER_DEFENCE = 40,
        NUMBER_RESULT_LEVEL = 41 /* the level under the battles */
    };
    /* SSWk::kind of ss_w_prog_type07(); before it the six places of the skills */
    enum FACE_KIND
    {
        KIND_FACE = 8
    };
    /* timing[], SSWk::kind */
    enum TIMING_KIND
    {
        TIMING_CONQUEST = 0, /* an effect on each country */
        TIMING_MAP = 1       /* the map goes down */
    };
    /* The places in work[] */
    enum WORK_NO
    {
        WORK_STAGE_NAME = 3,     /* 8: where the battles were */
        WORK_TOTAL = 12,         /* "Total" */
        WORK_FACE = 13,          /* his face and name */
        WORK_EXP_BAR = 16,
        WORK_BATTLE_TEXT = 17,   /* 2 for each battle and 2 for the sum: the signs between hour, minute and second, and "Kills" */
        WORK_TOTAL_TEXT = 33,
        WORK_MAP = 35,           /* the ground of the map */
        WORK_COUNTRY = 36,       /* 15: the points in the colour of the lord */
        WORK_COUNTRY_RING = 51,  /* 15: round them */
        WORK_FIGURE = 67,        /* the character */
        WORK_NAME = 68,          /* and his name, large */
        WORK_TOTAL_CONQUEST = 69, /* 2: the words "Total" and "Conquest", they come in and shake */
        WORK_LEVEL_BAR = 71,     /* 3: life, attack, defence of his level alone */
        WORK_FIGURE_BACK = 76,   /* as large as the screen, behind the character */
        WORK_GAUGE = 77,         /* 3: the same with weapon and items */
        WORK_STATUS = 80,        /* 5 numbers: NUMBER_LEVEL to NUMBER_DEFENCE */
        WORK_BATTLE_TIME = 85,   /* 4 for each battle and 4 for the sum */
        WORK_TOTAL_TIME = 117,
        WORK_LEVEL = 121         /* NUMBER_RESULT_LEVEL */
    };
    /* How long something took. */
    struct TIME
    {
        u32 hour;
        u32 min;
        u32 sec;
    };

    cMissionAccomplishment();
    virtual ~cMissionAccomplishment();
    virtual int execute();
    virtual void init();
    virtual void main();
    void score_main();
    void move();
    int CheckVoiceFinish();
    void score_move();
    void LetterAlphaTransaction();
    int SearchTargetLevel();
    f32 Setup1stExpBar(u32, u8);
    void Setup_Cursor_Pos(u8, f32, f32); /* return type ? */
    virtual void release();
    void exit();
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
    void setup_MAP_color(SSWk *, u8, u16, VEC &);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void ss_w_prog_type05(SSWk *);
    void ss_w_prog_type06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    int move_widthXY(SSWk *);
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
    void BlackOut();
    void FlashColorProcessing();
    void SetupEffect(SSWk *, u32, s8, u8);
    void UpdateEndingData();
    void CheckDifficultyMax();
    void SetupAuraEffect(u32, u16, s8);
    void TimingPrpcessing();
    virtual void toRelease()
    {
        step = STEP_RELEASE;
        exitStep = 0;
        exitSubStep = 0;
        isAborted = 1;
    }

    int step;                                /* 0x530: STEP */
    u8 exitStep;                             /* 0x534: of exit() and release() */
    u8 exitSubStep;                          /* 0x535 */
    u8 moveStep;                             /* 0x536: of move() and score_move() */
    u8 moveSubStep;                          /* 0x537: only set to 0 */
    u8 field_0x538[8];                       /* 0x538: padding */
    SSWk work[WORK_MAX];                     /* 0x540 */
    BGWk bg[BG_MAX];                         /* 0xE2A0 */
    SSWk flash[FLASH_MAX];                   /* 0xE6F0: the colours that flash, see FlashColorProcessing() */
    SSWk timing[TIMING_MAX];                 /* 0xEB50: what happens later, see TimingPrpcessing() */
    s16 flashCount[FLASH_MAX];               /* 0xF250: how often it still flashes */
    u8 flashState[FLASH_MAX];                /* 0xF25A */
    cIdPoly4F *poly4F[1];                    /* 0xF260: the pictures of work[], for each SS_POLY_KIND */
    cIdPoly4G *poly4G[1];                    /* 0xF264 */
    cIdPoly4FT *poly4FT[250];                /* 0xF268 */
    cIdPoly4GT *poly4GT[1];                  /* 0xF650 */
    u8 workNum;                              /* 0xF654 */
    u8 orderNext[WORK_MAX];                  /* 0xF655: the parts to move in the next frame */
    u8 orderNow[WORK_MAX];                   /* 0xF752: and in this one */
    u8 *orderNowPos;                         /* 0xF850 */
    u8 *orderNextPos;                        /* 0xF854 */
    cLoadID loadId;                          /* 0xF858 */
    u16 padRepeat;                           /* 0xF9FC: as JOY_WORK::repeat, with the stick */
    s8 padRepeatStep;                        /* 0xF9FE */
    s8 padRepeatTimer;                       /* 0xF9FF */
    int cursor[8];                           /* 0xFA00: as in cRoomResult; only set to 0 */
    u8 field_0xfa20[0x12];                   /* 0xFA20: not used */
    s16 timer;                               /* 0xFA32: of move() and score_move() */
    u8 field_0xfa34[0xA0];                   /* 0xFA34: not used */
    f32 addExp;                              /* 0xFAD4: experience that still comes on top; nothing sets it, cRoomResult has given it already */
    u8 field_0xfad8[0x14];                   /* 0xFAD8: not used */
    f32 expBarScale;                         /* 0xFAEC: width of the bar for one point of experience */
    SSBlackOut blackOut;                     /* 0xFAF0 */
    u8 field_0xfb04[0xC];                    /* 0xFB04: not used */
    f32 barPos[BAR_MAX][4][4];               /* 0xFB10: the corners of the bars, see ss_w_prog_type49() */
    u8 field_0xfc90[2];                      /* 0xFC90: not used */
    u8 pauseAction;                          /* 0xFC92: SS_PAUSE_ACTION */
    u8 pauseStep;                            /* 0xFC93 */
    f32 pauseAlpha;                          /* 0xFC94 */
    u8 field_0xfc98[8];                      /* 0xFC98: not used */
    int listTop;                             /* 0xFCA0: the first line of a list on the screen, for ss_w_prog_type11() (as cWeaponSelect::itemTop); nothing sets it, no part has this type */
    u8 field_0xfca4[8];                   /* 0xFCA4: not used */
    JOY_WORK pad;                            /* 0xFCAC: the first controller */
    u8 isMsg;                                /* 0xFD00: as in cRoomResult; only set to 0 */
    u8 field_0xfd01[7];                      /* 0xFD01: not used */
    int msgPos;                              /* 0xFD08: as in cRoomResult; only set to 0 */
    SSLetterFade letterFade;                 /* 0xFD0C */
    u8 field_0xfd14[0x1BC];                  /* 0xFD14: not used */
    cShake shake[SHAKE_MAX];                 /* 0xFED0 */
    ShakeParam shakeParam;                   /* 0x10150 */
    TIME battleTime[TIME_MAX];               /* 0x10190 */
    TIME totalTime;                          /* 0x101F0 */
    int totalKO;                             /* 0x101FC: beaten enemies */
    u32 endingMovie;                         /* 0x10200 */
    u32 staffRollMovie;                      /* 0x10204: GUESS; 0 = none */
    s8 seTimer;                              /* 0x10208: until the next sound of the map */
    u8 isAborted;                            /* 0x10209: the voice goes too */
    u8 isReleased;                           /* 0x1020A: the pictures are already given back */
    /* size 0x10210 */
};

/* The tables of cMissionAccomplishment_data */
extern SSPolyData mission_accomplishment_poly_data[];
extern SSMoveData ma_type03_speed_data[];
extern SSMoveData ma_BG_speed_data[];
extern SSLetterData ma_letter_pos_data[];
extern SSNumberData ma_numerical_pos_data[];
extern f32 ma_letter_color_data[][4];
extern SSBarData MA_BarData[];
extern u32 ma_ItemTexData[];
extern s16 uso_eff_time_data[2]; /* what the timer of MOVE_VOICE shows when the effect and when the voice begins */
extern u32 WinVoiceData[PLAYER_MAX];
extern u32 EndingMovieData[PLAYER_MAX];
extern u8 MA_type07_FaceUVData[PLAYER_MAX][2];
extern u8 MA_type07_TechUVData[7][2];
extern f32 ma_type08_data[4][8];
extern ShakeParam MA_ShakeData[2];
extern u8 MA_type10_ItemUVData[4][2];
extern u8 MA_type10_WeaponUVData[][2];
extern s16 MA_MoveBGTimeData[2][9];
extern f32 ma_eff_correct_data[5][2];
extern f32 MAAuraEffCorrectData[4];

#endif
