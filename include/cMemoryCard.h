#ifndef CMEMORYCARD_H
#define CMEMORYCARD_H

#include "types.h"
#include "cIdBase.h"
#include "SSCommon.h"
#include "cIdObject.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4G;
class cIdPoly4FT;
class cIdPoly4GT;

/* The tables of the screen (cMemoryCard_data) */

struct SSBgSpeedData
{
    f32 targetX; /* 0x00 */
    f32 targetY; /* 0x04 */
    f32 speedX;  /* 0x08 */
    f32 addX;    /* 0x0C */
    f32 speedY;  /* 0x10 */
    f32 addY;    /* 0x14 */
};

/* Where a text stands. */
struct SSLetterPosData
{
    f32 x;       /* 0x00 */
    f32 y;       /* 0x04 */
    f32 scaleX;  /* 0x08 */
    f32 scaleY;  /* 0x0C */
    u8 color;    /* 0x10: in mc_letter_color_data */
    u8 field_0x11[3]; /* 0x11: not used by any function */
};

/* Where a number stands. */
struct SSNumericalPosData
{
    f32 x;       /* 0x00 */
    f32 y;       /* 0x04 */
    f32 scaleX;  /* 0x08 */
    f32 scaleY;  /* 0x0C */
    u8 color;    /* 0x10 */
    u8 field_0x11[3]; /* 0x11: not used by any function */
    bool right;  /* 0x14: it ends at x */
    int digits;  /* 0x18 */
    u32 center;  /* 0x1C */
    int field_0x20; /* 0x20: not used by any function */
    u16 polyNum; /* 0x24 */
    u8 field_0x26[2]; /* 0x26: not used by any function */
};

extern SSPolyData memory_card_poly_data[];
extern SSBgSpeedData mc_type03_speed_data[]; /* GUESS: for ss_w_prog_type03(), nothing uses it */
extern SSBgSpeedData mc_BG_speed_data[];
extern SSLetterPosData mc_letter_pos_data[];
extern SSNumericalPosData mc_numerical_pos_data[];
extern f32 mc_letter_color_data[][4];

/* Saving and loading. */
class cMemoryCard : public cIdBase
{
public:
    enum STEP
    {
        STEP_INIT = 0,
        STEP_MAIN = 1,
        STEP_EXIT = 2,
        STEP_RELEASE = 3
    };
    /* Why the screen is open, cGame::memoryCardMode */
    enum MODE
    {
        MODE_RESULT = 0,      /* saves behind a battle */
        MODE_UNLOCK = 1,      /* says which characters can be chosen now, then as MODE_ENDING */
        MODE_ENDING = 2,      /* saves that the game was won */
        MODE_OPTION_LOAD = 3, /* from the menu of the options */
        MODE_OPTION_SAVE = 4,
        MODE_AUTO_LOAD = 5    /* when the game is started */
    };
    /* SetupMCMessage() */
    enum MESSAGE
    {
        MESSAGE_CURSOR_ON = 1, /* "Yes No" with the cursor */
        MESSAGE_CURSOR_OFF = 2,
        MESSAGE_ALL_OFF = 3,
        MESSAGE_QUIT_SAVE = 4,
        MESSAGE_OVERWRITE = 6,
        MESSAGE_NOT_SAVED = 7,
        MESSAGE_CLEAR_NOT_SAVED = 8,
        MESSAGE_NO_DATA_START = 9,
        MESSAGE_NO_CARD_START = 10,
        MESSAGE_LOAD = 11,
        MESSAGE_NO_CARD = 12,
        MESSAGE_NEXT_ON = 13, /* "Next" with its cursor */
        MESSAGE_NEXT_OFF = 14,
        MESSAGE_SAVE_CLEAR = 15,
        MESSAGE_CLEAR_NOT_SAVED_2 = 16,
        MESSAGE_NO_CARD_2 = 17,
        MESSAGE_SAVE = 18,
        MESSAGE_NO_DATA = 19,
        MESSAGE_SAVE_GAME = 20,
        MESSAGE_LOAD_FAILED = 21,
        MESSAGE_AUTO_LOAD_FAILED = 22
    };
    enum
    {
        BG_MAX = 12,
        WORK_MAX = 253,
        WORK_NONE = 0xFF,
        UNLOCK_MAX = 3
    };
    enum ANSWER
    {
        ANSWER_NONE = 0,
        ANSWER_YES = 1,
        ANSWER_NO = 2
    };
    enum
    {
        PAUSE_FULL = 0x80,   /* pauseAction: it is dark now, else SS_PAUSE_ACTION */
        BLACK_STEP_END = 0x63 /* SSBlackOut::step */
    };

    cMemoryCard();
    virtual ~cMemoryCard();
    virtual int execute();
    virtual void init();
    virtual void main();
    void move();
    void CheckDispNext();
    int UnlockPlayer();
    int CheckAllClear();
    int AskExitMC();
    int WaitSlotCard();
    void AfterResult();
    void AfterEnding();
    void AutoLoad();
    void OptionLoad();
    void SetupMCMessage(u8);
    void MCProcess();
    void MCPullCard();
    void MCExistCheck();
    void MC1stCheck();
    void exit();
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
    void ss_w_prog_type11(SSWk *);
    void ss_w_prog_type49(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    void ss_w_prog_type52(SSWk *);
    void ss_auto_repeat();
    void SetupDark(SSWk *, f32);
    int PickupPadData();
    void BG_Control();
    int BGmove_XY(BGWk *);
    void SetupMoveBG(u8);
    void select_YES_or_NO();
    void DispYESorNO();
    void initSubFunction();
    void BlackOut();
    void SetupDefaultData();
    void Setup1stMusicGalleryData();
    void Setup1stMovieGalleryData();
    void Setup1stPLData();
    void Setup1stGameData();
    int CheckEndingData(u16, u8);
    virtual void toRelease()
    {
        step = STEP_RELEASE;
        isReset = 1;
        releaseStep = 0;
    }

    int step;                     /* 0x530: STEP */
    u8 releaseStep;               /* 0x534 */
    u8 mode;                      /* 0x535: MODE */
    u8 modeStep;                  /* 0x536 */
    u8 subStep;                   /* 0x537 */
    u8 subStep2;                  /* 0x538: GUESS: only ever set to 0 */
    BGWk bg[BG_MAX];              /* 0x53C */
    /* The pictures of the parts, one list for each kind */
    cIdPoly4F *poly4F[1];         /* 0x98C */
    cIdPoly4G *poly4G[1];         /* 0x990 */
    cIdPoly4FT *poly4FT[250];     /* 0x994 */
    cIdPoly4GT *poly4GT[4];       /* 0xD7C */
    SSLetterFade letterFade;      /* 0xD8C */
    u8 workNum;                   /* 0xD94 */
    u8 activeNo[WORK_MAX];        /* 0xD95: the parts that are in use, WORK_NONE behind the last */
    u8 activeNoOld[WORK_MAX];     /* 0xE92: the same at the start of the frame */
    u8 *activeOldNow;             /* 0xF90: in activeNoOld */
    u8 *activeNow;                /* 0xF94: in activeNo */
    cLoadID loadId;               /* 0xF98 */
    s8 repeatStep;                /* 0x113C */
    s8 repeatTimer;               /* 0x113D */
    u8 field_0x113e[2];           /* 0x113E: not used by any function */
    s16 unlockTimer;              /* 0x1140: frames until a button is taken */
    u8 answer;                    /* 0x1142: ANSWER */
    u8 pauseAction;               /* 0x1143: SS_PAUSE_ACTION, PAUSE_FULL */
    u8 pauseStep;                 /* 0x1144 */
    f32 pauseAlpha;               /* 0x1148 */
    int unlockMsg[UNLOCK_MAX];    /* 0x114C: the texts for new characters, -1 = none */
    SSBlackOut blackOut;          /* 0x1158 */
    u8 existStep;                 /* 0x116C: MCExistCheck() */
    u8 field_0x116d;              /* 0x116D: only set to 0 */
    u8 field_0x116e;              /* 0x116E: not used by any function */
    u8 isNoSave;                  /* 0x116F: 1 = the player does not want to save or load */
    int cardState;                /* 0x1170: 0 = there is none, 1 = there is one, 2 = not known yet */
    u8 field_0x1174[3];           /* 0x1174: not used by any function */
    u8 isReset;                   /* 0x1177: the data goes back to what was saved */
    /* size 0x1180 */
};

int firstCheckSub();

#endif
