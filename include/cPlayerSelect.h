#ifndef CPLAYERSELECT_H
#define CPLAYERSELECT_H

#include "types.h"
#include "cGame.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cIdStrManager.h"
#include "SSWk.h"
#include "global.h"
#include "sub_id.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4FT;
class cIdPoly4G;
class cIdPoly4GT;

/* A row of the table with the parts of a screen. */
struct SS_W_DATA
{
    u8 polyKind; /* 0x0: SS_POLY_KIND */
    u8 type;     /* 0x1: which ss_w_prog_type..() */
    u8 kind;     /* 0x2: which one of its type */
    u16 timer;   /* 0x4 */
    u32 dataNo;  /* 0x8: its PolyData in the file with the pictures */
    /* As in SSPolyData; 0 in every row, and this screen does not read them. */
    u8 bgNo;     /* 0xC */
    u8 flag;     /* 0xD: SS_FLAG */
    /* size 0x10 */
};

/* The picture of a character that is loaded while the screen runs. */
struct PS_LOAD_TEX_DATA
{
    u32 fileNo; /* 0x0 */
    u32 texNo;  /* 0x4: in cIdStrManager */
    u8 plNo;    /* 0x8 */
};

/* The choice of a character, in the free mode of a stage too, and of the difficulty. */
class cPlayerSelect : public cIdBase
{
public:
    enum
    {
        PART_MAX = 253,
        PART_NONE = 0xFF, /* ends moveList */
        BG_MAX = 12,
        POLY_4FT_MAX = 250,
        CURSOR_MAX = 12, /* characters side by side; it goes round */
        CURSOR_STAGE_MAX = 20,
        STAGE_MAX = 18, /* places in the free mode, STAGE_PLACE; the last one is "Border Patrol" */
        LOAD_MAX = 16
    };
    enum STEP
    {
        STEP_INIT = 0,
        STEP_STORY = 1,
        STEP_FREE = 2,
        STEP_RELEASE = 3
    };
    /* moveStep of STEP_STORY */
    enum MOVE_STORY
    {
        MOVE_PL = 0,
        MOVE_DIFFICULTY = 1
    };
    /* of STEP_FREE */
    enum MOVE_FREE
    {
        MOVE_FREE_PL = 0,
        MOVE_FREE_STAGE = 1,
        MOVE_FREE_DIFFICULTY = 2
    };
    /* and of STEP_INIT and STEP_RELEASE */
    enum MOVE_END
    {
        MOVE_START = 0,
        MOVE_WAIT = 1,
        MOVE_LOAD_WAIT = 2, /* until no file is on its way any more */
        MOVE_OVER = 99      /* the next part of the game may begin */
    };
    enum DIFF
    {
        DIFF_CONTINUE = 0, /* the war that he has begun, or a new one? */
        DIFF_SELECT = 1,
        DIFF_CONTINUE_END = 2,
        DIFF_NEW_END = 3
    };
    enum
    {
        DIFF_PARTS_CONTINUE = 99 /* for SetupDiffParts() */
    };
    enum
    {
        SS_CHANGE = 2 /* SSWk::action of the types that do not fade: show something else */
    };
    enum
    {
        KIND_SHORT = 99 /* SSWk::kind of the type 1: is shown only for a while */
    };
    /* SSWk::step of the type 07 */
    enum BOSS_STEP
    {
        BOSS_OF_STAGE = 1, /* the lord of the stage under the cursor */
        BOSS_NONE = 2      /* no stage is chosen yet */
    };
    /* SSWk::kind of the type 51, its row in ps_numerical_pos_data */
    enum NUMBER_KIND
    {
        NUMBER_LEVEL = 0,
        NUMBER_COMBO = 1,       /* how many times "Fury Drive" can be charged */
        NUMBER_LIFE = 2,
        NUMBER_ATTACK = 3,
        NUMBER_DEFENCE = 4,
        NUMBER_COUNTRY = 5,
        NUMBER_COUNTRY_MAX = 7, /* behind the "/", which is a picture; the row 6 stands at its place and is not used */
        NUMBER_FREE_LEVEL = 8 /* the level in the free mode */
    };
    enum
    {
        BLACK_OUT_END = 99 /* SSBlackOut::step behind the end */
    };

    cPlayerSelect();
    virtual ~cPlayerSelect();
    virtual int execute();
    virtual void init();
    int ConvertMapID(u32);
    virtual void main();
    void main_free();
    virtual void release();
    void SetupCPURanking();
    int SetupMAXCPU(u16);
    void move();
    void move_free_PL();
    void move_free_STAGE();
    void select_DIFFICULTY();
    void EraseDiffObject();
    void select_DIFFICULTY_F();
    void select_PL();
    void select_PLF();
    void select_STAGE();
    void select_DIFFICULTY_sub(u8, u8);
    void select_DIFFICULTY_F_sub();
    int PickupPadData();
    void move_ss_work();
    void ss_w_setup_init_data(SS_W_DATA *data);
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
    int move_XY(SSWk *);
    int move_widthXY(SSWk *);
    void ss_w_prog_type00(SSWk *);
    void ss_w_prog_type01(SSWk *);
    void ss_w_prog_type02(SSWk *);
    void SetupDark(SSWk *, f32);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void ss_w_prog_type05(SSWk *);
    void FadeOut_Alpha(SSWk *, f32);
    void ss_w_prog_type06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    void ss_w_prog_type09(SSWk *);
    void ss_w_prog_type10(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    int Substitution_Tex(u8, u32, u32);
    void ss_auto_repeat();
    int Reserch_ClearStageNum();
    int Setup_BattleCounter(s8);
    void SetupDiffParts(u8);
    void SetupDiffParts_F(u8);
    void SetupDiffCursor1stPos(u8);
    void ControlAsyncLoad();
    void BG_Control();
    void BlackOut();
    void SetupEffect(SSWk *, u32, s8, u8);
    void RenewalPLDataPS();
    void RenewalPLDataPSF();
    void SetupOmikujiType();
    void Setup1stStageCursor(u32);
    void SetupPlusParameter();
    int CheckSamePL();
    virtual void toRelease()
    {
        step = STEP_RELEASE;
        moveStep = MOVE_START;
        diffStep = DIFF_CONTINUE;
        isStopEvent = 1;
    }

    int step;                         /* 0x530: STEP */
    u8 moveStep;                      /* 0x534 */
    u8 diffStep;                      /* 0x535: DIFF */
    SSWk ssWk[PART_MAX];              /* 0x540 */
    BGWk bgWk[BG_MAX];                /* 0xE2A0 */
    cIdPoly4F *poly4F[1];             /* 0xE6F0 */
    cIdPoly4G *poly4G[1];             /* 0xE6F4 */
    cIdPoly4FT *poly4FT[POLY_4FT_MAX]; /* 0xE6F8 */
    cIdPoly4GT *poly4GT[1];           /* 0xEAE0 */
    u8 partNum;                       /* 0xEAE4 */
    u8 moveList[PART_MAX];            /* 0xEAE5: the parts that are moved, PART_NONE = the end */
    u8 moveListOld[PART_MAX];         /* 0xEBE2 */
    u8 *moveListOldPtr;               /* 0xECE0 */
    u8 *moveListPtr;                  /* 0xECE4 */
    cLoadID loadId;                   /* 0xECE8 */
    u16 repeatPad;                    /* 0xEE8C: pressed, and again and again while it is held */
    s8 repeatStep;                    /* 0xEE8E */
    s8 repeatTimer;                   /* 0xEE8F */
    int stageNo;                      /* 0xEE90: the place in the free mode, 0 to STAGE_MAX - 1 */
    int stageCursor;                  /* 0xEE94: the same as a place on the screen, four side by side, see RealCursorNo */
    s8 difficulty;                    /* 0xEE98: under the cursor */
    s8 yesNo;                         /* 0xEE99: which answer the cursor stands on: 0 = "Continue", 1 = "New Game" */
    u8 difficultyNum;                 /* 0xEE9A: GUESS: only set to 3, like GAME_SAVE_DATA::difficultyNum, which is the one that is used */
    u8 isAllStage;                    /* 0xEE9B: a character may fight in his homeland too, see CheckSamePL() */
    u8 field_0xee9c[2];               /* 0xEE9C: not used */
    u8 generalRank[22];               /* 0xEE9E: a new order of strength, see SetupCPURanking() */
    JOY_WORK pad;                     /* 0xEEB4 */
    s16 clearStageNum;                /* 0xEF08: how many bits clearStage has, see Reserch_ClearStageNum() */
    u16 cursorPad;                    /* 0xEF0A: the button that moved the cursor last */
    s16 cursor;                       /* 0xEF0C: 0 to CURSOR_MAX - 1 */
    u16 plNo;                         /* 0xEF0E: the character on it */
    u16 plNoOld;                      /* 0xEF10: in the last frame */
    u8 countryNum;                    /* 0xEF12: how many countries he holds */
    u8 field_0xef13[0x33];            /* 0xEF13: not used */
    s16 loadNo;                       /* 0xEF46: in PS_load_tex_data */
    s8 loadNum;                       /* 0xEF48: pictures that are there */
    int dispPlNo;                     /* 0xEF4C: whose big picture is drawn */
    s16 loadCount;                    /* 0xEF50: the same number as loadNum */
    u8 isStopEvent;                   /* 0xEF52: 1 = the end stops a stream of the events too */
    SSWk loadWk;                      /* 0xEF60: only its steps are used */
    cAsyncLoadRTManager asyncLoad;    /* 0xF040 */
    u8 field_0xf388[0x98];            /* 0xF388: not used */
    int stageMask;                    /* 0xF420: a bit for each place that can be chosen */
    int clearStage;                   /* 0xF424: a bit for each place whose stage was won */
    u8 field_0xf428;                  /* 0xF428: not used */
    u8 isReturnTitle;                 /* 0xF429: 1 = the player goes back to the title */
    SSBlackOut blackOut;              /* 0xF42C */
    /* size 0xF440 */
};

/* The tables of the screen */
extern SS_W_DATA player_select_poly_data[];
extern SS_W_DATA free_mode_select_poly_data[];
extern SSMoveData ps_type03_speed_data[]; /* named after ss_w_prog_type03(), but nothing uses it */
extern SSLetterData ps_letter_pos_data[];
extern SSNumberData ps_numerical_pos_data[];
extern f32 ps_letter_color_data[][4];
extern u8 OmikujiDiffData[7]; /* the difficulty of each lot */
extern int convert_stage_to_EMID_data[];
extern int FreeModeMaskStageData[]; /* the places that are not the homeland of the character */

#endif
