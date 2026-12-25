#ifndef CSTAGESELECT_H
#define CSTAGESELECT_H

#include "types.h"
#include "cGame.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cIdStrManager.h"
#include "global.h"
#include "SSWk.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4FT;
class cIdPoly4G;
class cIdPoly4GT;

/* One of the two ends that a colour goes to and fro between. */
struct SSFlashColor
{
    f32 rgba[4]; /* 0x00: where it begins */
    f32 speed;   /* 0x10: from here to the other one */
    f32 add;     /* 0x14: to the speed in each frame */
    s16 timer;   /* 0x18: frames until it begins */
    s16 count;   /* 0x1A: of the second: how often, cStageSelect::FLASH_ENDLESS */
};

/* A colour that flashes: from the first of the two to the second one, and back again. */
struct SSFlashData
{
    SSFlashColor to[2];
};

/* One colour of a country that changes hands. */
struct SSMapFlashData
{
    enum
    {
        LORD = 888, /* rgba[0]: the colour of the lord who had it */
        END = 999
    };
    f32 rgba[4]; /* 0x00 */
    u8 timer;    /* 0x10 */
};

/* How the panel of a lord moves to the place next to it. */
struct SSPanelMoveData
{
    f32 speedX;   /* 0x00 */
    f32 speedY;   /* 0x04 */
    f32 addX;     /* 0x08 */
    f32 addY;     /* 0x0C */
    f32 speedW;   /* 0x10 */
    f32 speedH;   /* 0x14 */
    f32 addW;     /* 0x18 */
    f32 addH;     /* 0x1C */
    int priority; /* 0x20 */
};

/* The map with the countries. */
class cStageSelect : public cIdBase
{
public:
    enum
    {
        BLACK_OUT_END = 99 /* SSBlackOut::step behind the end */
    };
    enum
    {
        ORDER_NONE = 0xFF, /* the end of orderNow[] */
        WORK_MAX = 253,
        BG_MAX = 12,
        FLASH_MAX = 7,
        AURA_MAX = 3,
        MSG_MAX = 2,
        PANEL_MAX = 5 /* lords to choose from */
    };
    enum STEP
    {
        STEP_INIT = 0,
        STEP_AFTER_RESULT = 1,   /* back from a battle; GUESS: 1 = the attack was won */
        STEP_AFTER_RESULT_2 = 2,
        STEP_AFTER_DEFENCE = 3,
        STEP_HONNOUJI = 4,
        STEP_HONNOUJI_2 = 5,
        STEP_CPU_BATTLE = 6,     /* the other lords fight each other */
        STEP_DEFENCE = 7,        /* one of them attacks the player */
        STEP_BEFORE = 8,
        STEP_MAIN = 9,           /* the player chooses whom he attacks */
        STEP_EXIT = 10,
        STEP_RELEASE = 11
    };
    /* The places in work[] */
    enum WORK_NO
    {
        WORK_NAME = 3,         /* 14: the names of the lords' countries */
        WORK_PANEL = 18,       /* 5: the lords to choose from */
        WORK_ARROW_RIGHT = 25,
        WORK_ARROW_LEFT = 26,
        WORK_PL = 27,          /* 16: GUESS: the picture of the player's character */
        WORK_NAME_2 = 43,      /* 14: the same names once more */
        WORK_COUNTRY = 59,     /* 15 */
        WORK_GAUGE_LEVEL = 74, /* 3: life, attack, defence of the character alone */
        WORK_TITLE = 78,       /* GUESS: what is written over the map at the end */
        WORK_TITLE_LETTER = 79, /* GUESS */
        WORK_STAGE_NAME = 80,  /* 17 */
        WORK_98 = 98,
        WORK_PLAYER_PLACE = 102, /* 15: GUESS: a place on each country */
        WORK_118 = 118,
        WORK_WARNING = 119,    /* GUESS: the screen gets red when the player is attacked */
        WORK_MARK = 122,       /* 15: GUESS: a mark on each country that is attacked */
        WORK_GAUGE = 137,      /* 3: life, attack, defence with weapon and items */
        WORK_FILE = 155        /* 5: GUESS: the pictures with a file of their own */
    };
    /* BGWk::kind, the rows of ss_BG_speed_data */
    enum BG_KIND
    {
        MAP_SLIDE_GONE = 0,      /* the sheet is away at once */
        MAP_SLIDE_OUT = 1,       /* it goes to the left */
        MAP_SLIDE_PANEL_OUT = 2, /* the same for a small one */
        MAP_SLIDE_PANEL_IN = 3   /* and back */
    };
    /* What a country on the map does, SSWk::action of work[WORK_COUNTRY..] */
    enum MAP_ACTION
    {
        MAP_OFF = 0,
        MAP_LORD = 1,       /* the colour of its lord */
        MAP_FLASH = 4,
        MAP_SELECT = 6,     /* flashes: the lord is chosen, */
        MAP_ATTACK = 7,     /* he is attacked, */
        MAP_LAST_LORD = 8,  /* the colour of the lord who had it before */
        MAP_OWN = 9,        /* flashes: it belongs to the player now, */
        MAP_LOSE = 10,      /* it is lost, */
        MAP_WIN = 11,       /* its lord has won */
        MAP_RED = 12
    };
    /* What a panel with a lord does, SSWk::action of work[WORK_PANEL..]; SS_OFF and SS_ON too */
    enum PANEL_ACTION
    {
        PANEL_ENEMY = 2,   /* GUESS: other colours, for the lord who attacks */
        PANEL_MOVE = 3,    /* goes to its next place, the row was turned */
        PANEL_COLOUR_4 = 4 /* a third table of colours; nothing asks for it */
    };
    enum
    {
        MOVE_STEP_END = 99 /* moveStep: nothing more happens */
    };
    /* The colours that flash */
    enum
    {
        FLASH_START = 6 /* SSWk::action of flash[] */
    };
    enum FLASH_STATE
    {
        FLASH_WAIT = 0,
        FLASH_RUN = 1,
        FLASH_END = 2
    };
    enum
    {
        FLASH_ENDLESS = 0x7FFF
    };
    /* A text on the map. */
    struct MSG
    {
        u8 use;            /* 0x0 */
        s16 timer;         /* 0x2: frames until it appears */
        u32 no;            /* 0x4 */
        int posNo;         /* 0x8: its row in ss_msg_pos_data */
        SSLetterFade fade; /* 0xC */
        /* size 0x14 */
    };
    /* Where the panel of a lord stands. */
    struct PANEL_POS
    {
        f32 x;
        f32 y;
        f32 w;
        f32 h;
    };

    cStageSelect();
    virtual ~cStageSelect();
    virtual int execute();
    void FireProcessing();
    void AuraProcessing();
    void SetupAuraEffect(u32, u16, s8);
    void ConquestProcessing();
    void SelectProcessing();
    void DecideProcessing();
    virtual void init();
    virtual void main();
    void after_result_main();
    void after_defence_main();
    void defence_main();
    void SetupFireEffect(u32, u16, s8);
    void honnouji_main();
    void cpu_battle_main();
    void before_main();
    void move();
    void LetterAlphaTransaction();
    void exit();
    int CheckEscapeMODE();
    virtual void release();
    void SetupOmikujiType();
    void setup_Muhon(u8);
    int research_force_number();
    int CheckODATroops(u16);
    int CheckODATroops2(u8, u8);
    int CheckODATroops3(u16);
    int research_next_country(u8, u8);
    int research_battle_country(u8, u32, u8);
    int setup_CPU_battle();
    void setup_WinLose_country_list();
    int check_worthy_CPU(u8, s16);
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
    void ss_w_prog_type02(SSWk *);
    void FlashColorProcessing();
    int setup_MAP_flash_color(SSWk *, u8);
    void setup_MAP_color(SSWk *, u8, u16, VEC &);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void FadeOut_Alpha(SSWk *, f32);
    void ss_w_prog_type05(SSWk *);
    void ss_w_prog_type06(SSWk *);
    int SelectSHINGENStage();
    void SetupStagePanelNextPos(SSWk *);
    void SetupDark(SSWk *, f32);
    void setup_DISP_OFF_type_06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    void ss_w_prog_type09(SSWk *);
    void ss_w_prog_type10(SSWk *);
    void ss_w_prog_type11(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    int move_XY(SSWk *);
    int move_widthXY(SSWk *);
    void ss_auto_repeat();
    void select_EM();
    void SetupStageName();
    int Setup_SpecialCombination();
    int Substitution_Tex(u8, u32, u32);
    int judge_CPU_battle();
    void ControlAsyncLoad();
    void BG_Control();
    int BGmove_XY(BGWk *);
    void SetupMoveBG(u8);
    void BlackOut();
    void SetupNextBattleCountry();
    int CheckSameLord(s16, s16);
    void SetupNextEMList();
    void Warning_SE();
    void BackupCPUbattleControlStatus();
    void BackLastControlStatus();
    void PushBackControlStatus();
    virtual void toRelease()
    {
        step = STEP_RELEASE;
        moveStep = 0;
        subStep = 0;
        isStopEvent = 1;
    }

    int step;                                /* 0x530: STEP */
    s16 timer;                               /* 0x534 */
    u16 padRepeat;                           /* 0x536: as JOY_WORK::repeat, with the stick */
    s8 repeatStep;                           /* 0x538 */
    s8 repeatTimer;                          /* 0x539 */
    u8 cpuCountry[COUNTRY_MAX];              /* 0x53A: the countries of cpuNo, 0xFF = no more */
    u8 cpuTargetCountry[COUNTRY_MAX];        /* 0x549: and those of cpuTargetNo */
    u16 countryOwnerOld[COUNTRY_MAX];        /* 0x558: before the battle of the CPU */
    u8 cpuNo;                                /* 0x576: the lord of the CPU who attacks */
    u8 cpuTargetNo;                          /* 0x577: and the one he attacks */
    u8 field_0x578[0x8];                     /* 0x578 */
    SSWk work[WORK_MAX];                     /* 0x580 */
    BGWk bg[BG_MAX];                         /* 0xE2E0 */
    SSWk flash[FLASH_MAX];                   /* 0xE730: the colours that flash, see FlashColorProcessing() */
    SSWk warning[1];                         /* 0xED50: the sound of a warning, see Warning_SE() */
    cIdPoly4F *poly4F[1];                    /* 0xEE30: the pictures of work[], for each SS_POLY_KIND */
    cIdPoly4G *poly4G[1];                    /* 0xEE34 */
    cIdPoly4FT *poly4FT[250];                /* 0xEE38 */
    cIdPoly4GT *poly4GT[1];                  /* 0xF220 */
    u8 workNum;                              /* 0xF224 */
    u8 orderNext[WORK_MAX];                  /* 0xF225: the parts to move in the next frame */
    u8 orderNow[WORK_MAX];                   /* 0xF322: and in this one */
    u8 *orderNowPos;                         /* 0xF420 */
    u8 *orderNextPos;                        /* 0xF424 */
    cLoadID loadId;                          /* 0xF428 */
    u8 pauseAction;                          /* 0xF5CC: SS_PAUSE_ACTION */
    u8 pauseStep;                            /* 0xF5CD */
    f32 pauseAlpha;                          /* 0xF5D0 */
    int conquestFlag;                        /* 0xF5D4: a bit for each country that was won just now */
    int countryFlagOld[GENERAL_MAX];         /* 0xF5D8: GENERAL_STATUS::countryFlag of each lord */
    SSBlackOut blackOut;                     /* 0xF62C */
    u8 moveStep;                             /* 0xF640 */
    u8 subStep;                              /* 0xF641 */
    u8 nextLord[COUNTRY_MAX];                /* 0xF642: the lords next to the player */
    u8 panelLord[COUNTRY_MAX];               /* 0xF651: the ones on the panels */
    u8 nextLordNum;                          /* 0xF660 */
    u8 judgeLordNum;                         /* 0xF661: the same, counted in judge_CPU_battle() */
    u8 panelNum;                             /* 0xF662 */
    s8 panelCursor;                          /* 0xF663 */
    int selectLord;                          /* 0xF664: the one that is attacked */
    u8 field_0xf668[0x2];                    /* 0xF668 */
    u16 panelPad;                            /* 0xF66A: which way the panels move, SCE_PADLright or SCE_PADLleft; the other way than the button */
    u8 lordCountryNum[GENERAL_MAX];          /* 0xF66C: how many countries each lord has */
    s8 panelMoveNum;                         /* 0xF681: so many panels move at the moment */
    u8 titleNo;                              /* 0xF682: GUESS: which part of the title comes next */
    u8 isTitleEnd;                           /* 0xF683: the last one is there */
    u8 cpuOrder;                             /* 0xF684: the place in cGame::generalState where the search for an attacker goes on */
    u8 field_0xf685[0x3];                    /* 0xF685 */
    int nextR1;                              /* 0xF688: cGame::GAME_R1 */
    JOY_WORK pad;                            /* 0xF68C: the first controller */
    MSG msg[MSG_MAX];                        /* 0xF6E0 */
    PANEL_POS panelPos[PANEL_MAX];           /* 0xF708 */
    s16 loadNo;                              /* 0xF758: in SS_load_tex_data */
    s16 loadTexNo;                           /* 0xF75A: the place of the texture */
    u8 field_0xf75c[0x4];                    /* 0xF75C */
    /* Of these only the steps are used. */
    SSWk loadWk;                             /* 0xF760 */
    SSWk fireWk;                             /* 0xF840: see FireProcessing() */
    SSWk auraWk[AURA_MAX];                   /* 0xF920: see AuraProcessing() */
    SSWk conquestWk[COUNTRY_MAX];            /* 0xFBC0: see ConquestProcessing() */
    SSWk selectWk;                           /* 0x108E0: see SelectProcessing() */
    SSWk decideWk;                           /* 0x109C0: see DecideProcessing() */
    cAsyncLoadRTManager asyncLoad;           /* 0x10AA0 */
    u8 field_0x10de8[0x98];                  /* 0x10DE8 */
    u8 isTitleReady;                         /* 0x10E80: the title has come so far that its picture may appear */
    u8 isTitleLoaded;                        /* 0x10E81 */
    u8 isCountryStay;                        /* 0x10E82: GUESS: goes to cGame::countryStays */
    u8 field_0x10e83[0x1];                   /* 0x10E83 */
    s16 flashCount[FLASH_MAX];               /* 0x10E84: how often flash[] gets bright and dark again, FLASH_ENDLESS */
    u8 flashState[FLASH_MAX];                /* 0x10E92: FLASH_STATE */
    cShake shake;                            /* 0x10EA0: of the title */
    cShake field_0x10f20;                    /* 0x10F20 */
    ShakeParam shakeParam;                   /* 0x10FA0 */
    GENERAL_STATUS generalBackup[GENERAL_MAX]; /* 0x10FE0: before the battle of the CPU */
    COUNTRY_STATUS countryBackup[COUNTRY_MAX]; /* 0x110DC */
    int selectCountryFlag;                   /* 0x11154: GUESS: a bit for the country that is attacked */
    s8 seTimer;                              /* 0x11158: until the sound of the won countries comes again */
    u8 isStopEvent;                          /* 0x11159: 1 = the end stops a stream of the events too */
    u8 field_0x1115a[0x2];                   /* 0x1115A */
    int msgKind;                             /* 0x1115C: added to the texts of a battle of the CPU, 0 or MSG_CPU_BATTLE_RARE */
    u8 isCpuAnywhere;                        /* 0x11160: the lords of the CPU may attack countries that are not next to theirs */
    /* size 0x11170 */
};

/* The tables of cStageSelect_data */
extern SSPolyData stage_select_poly_data[]; /* the table of its parts */
extern u8 convert_stage_photo_data[];
extern u8 convert_stage_name_data[];
extern int convert_stage_number_data[]; /* the stage of each lord */
extern int convert_stage_to_stage_data[];
extern int convert_stage_to_stage_data2[];
extern u8 convert_EMID_to_name_data[];
extern u8 convert_after_result_msg_data[];
extern f32 stage_map_color_data[][3];
extern SSMapFlashData map_flash_color_data[];
extern u8 CPU_battle_judge_data[][BATTLE_MAX]; /* how many lords are left when the CPU stops its battles */
extern u8 CPUProgressData[][4];
extern u8 CPU_battle_defence_data[];             /* the battle in which the player is attacked */
extern u8 CPU_power_rank_data[][GENERAL_MAX];
extern SSMoveData ss_type03_speed_data[];
extern SSLetterData ss_letter_pos_data[];
extern f32 ss_letter_color_data[][4];
extern SSNumberData ss_numerical_pos_data[];
extern SSLetterData ss_msg_pos_data[];
extern SSPanelMoveData photo_panel_Rdata[][cStageSelect::PANEL_MAX];
extern SSPanelMoveData photo_panel_Ldata[][cStageSelect::PANEL_MAX];
extern SSMoveData ss_BG_speed_data[];
extern SSFlashData FlashColorData[];
extern u8 CPU_power_rank_data2[][GENERAL_MAX];
extern f32 MapPointPosData[COUNTRY_MAX][2];

#endif
