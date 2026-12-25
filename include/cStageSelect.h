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

/* One of the two ends of a colour that changes back and forth. */
struct SSFlashColor
{
    f32 rgba[4]; /* 0x00: the colour at the start */
    f32 speed;   /* 0x10: speed of the change to the other colour */
    f32 add;     /* 0x14: added to the speed every frame */
    s16 timer;   /* 0x18: frames until it starts */
    s16 count;   /* 0x1A: in the second one: number of changes, two for each flash; or cStageSelect::FLASH_ENDLESS */
};

/* A flashing colour: changes from the first to the second one and back again. */
struct SSFlashData
{
    SSFlashColor to[2];
};

/* One colour of a territory that changes hands. */
struct SSMapFlashData
{
    enum
    {
        LORD = 888, /* rgba[0]: the colour of its previous ruler */
        END = 999
    };
    f32 rgba[4]; /* 0x00 */
    u8 timer;    /* 0x10 */
};

/* How the panel of a ruler moves to the next position. */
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

/* The stages. The first 15 are also the territories (COUNTRY_STATUS), in the order of the map from the north-east to
   the south-west. The free mode shows PLACE_DEFENCE first, then the others in this order. The names are those of STAGE. */
enum STAGE_PLACE
{
    PLACE_SAIHOKUTAN = 0,
    PLACE_KASUGAYAMA = 1,
    PLACE_SURIAGEHARA = 2,
    PLACE_ODAWARA = 3,
    PLACE_KAWANAKAJIMA_A = 4,
    PLACE_NAGASHINO = 5,
    PLACE_MIKATAGAHARA = 6,
    PLACE_ANEGAWA = 7,
    PLACE_OKEHAZAMA = 8,
    PLACE_HONNOUJI_A = 9,
    PLACE_YAMAZAKI = 10,
    PLACE_TAKAMATSU = 11,
    PLACE_SHIKOKU = 12,
    PLACE_XAVIER = 13,
    PLACE_SAINANTAN = 14,
    PLACE_KAWANAKAJIMA_B = 15,
    PLACE_HONNOUJI_B = 16,
    PLACE_DEFENCE = 17 /* "Border Patrol" */
};

/* The map with the territories. */
class cStageSelect : public cIdBase
{
public:
    enum
    {
        BLACK_OUT_END = 99 /* SSBlackOut::step after the end */
    };
    enum
    {
        FLASH_MAX = 7,
        AURA_MAX = 3,
        MSG_MAX = 2,
        PANEL_MAX = 5 /* rulers to choose from */
    };
    /* panelLord[] when it is not a LORD: the additional battles at the end of the war */
    enum
    {
        PANEL_LORD_HONNOUJI_A = 21,
        PANEL_LORD_HONNOUJI_B = 22
    };
    /* The layers, bg[] */
    enum BG_NO
    {
        BG_FIXED = 0,
        BG_LORDS = 1,    /* the images and names of the rulers, the panels; at first outside the right edge of the screen */
        BG_HEAD = 2,     /* the headline: "Road to Conquest", and to the right of it "Battle Stage" */
        BG_ATTACKING = 3 /* the word "Attacking", outside the right edge of the screen */
    };
    enum STEP
    {
        STEP_INIT = 0,
        STEP_AFTER_RESULT = 1,   /* after a battle that was won */
        STEP_AFTER_RESULT_2 = 2, /* only chooses what follows; never used */
        STEP_AFTER_DEFENCE = 3,
        STEP_HONNOUJI = 4,
        STEP_HONNOUJI_2 = 5,
        STEP_CPU_BATTLE = 6,     /* the other rulers fight each other */
        STEP_DEFENCE = 7,        /* the player is attacked */
        STEP_BEFORE = 8,
        STEP_MAIN = 9,           /* the player chooses whom to attack */
        STEP_EXIT = 10,
        STEP_RELEASE = 11
    };
    /* The indices in work[] */
    enum
    {
        LORD_PICTURE_MAX = 14, /* convert_EMID_to_name_data gives the index for each ruler */
        LORD_PICTURE_NOBUNAGA = 8,
        LORD_PICTURE_MITSUHIDE = 9,
        STAGE_NAME_MAX = 17
    };
    /* SSWk::kind of ss_w_prog_type01() */
    enum
    {
        KIND_HOMELAND = 98, /* moves to the homeland of the player's character */
        KIND_ARROW = 99     /* shown only for a while */
    };
    enum WORK_NO
    {
        WORK_HEAD_STAGE = 2,    /* the headline "Battle Stage" */
        WORK_LORD = 3,          /* LORD_PICTURE_MAX: the images of the rulers */
        WORK_PANEL = 18,        /* 5: the rulers to choose from, each with an image of his stage */
        WORK_ARROW_RIGHT = 25,
        WORK_ARROW_LEFT = 26,
        WORK_PL_NAME = 27,      /* 16: the name of the player's character */
        WORK_LORD_NAME = 43,    /* LORD_PICTURE_MAX */
        WORK_COUNTRY = 59,      /* 15: a point on the map in the colour of the ruler */
        WORK_GAUGE_LEVEL = 74,  /* 3: health, attack, defence of the character alone */
        WORK_TITLE_BACK = 78,   /* black behind the title of the battle: grows from a line to the whole screen */
        WORK_TITLE = 79,        /* a separate file for each stage */
        WORK_STAGE_NAME = 80,   /* STAGE_NAME_MAX: the names of the stages, STAGE_PLACE */
        WORK_STAGE_NAME_DEFENCE = 97,
        WORK_PANEL_FRAME = 98,    /* around the first panel */
        WORK_COUNTRY_LIGHT = 102, /* 15: a light that grows out of the territory */
        WORK_HOMELAND = 117,      /* the homeland of the player's character */
        WORK_HEAD_CONQUEST = 118, /* the headline "Road to Conquest" */
        WORK_RED_LIGHT = 119,     /* over the whole screen while the player is attacked, and before the additional battles */
        WORK_HEAD_DEFENCE = 120,  /* the headline "Defensive Battle" */
        WORK_SWORDS = 122,        /* 15: two swords on each territory with a battle */
        WORK_GAUGE = 137,         /* 3: health, attack, defence including the weapon and the items */
        WORK_COUNTRY_RING = 140,  /* 15: around the point */
        WORK_NUMBER = 155         /* 5: NUMBER_KIND */
    };
    /* BGWk::kind, the rows of ss_BG_speed_data */
    enum SLIDE_KIND
    {
        SLIDE_LORDS_AT_ONCE = 0, /* the rulers are shown without a movement, */
        SLIDE_LORDS_IN = 1,      /* or come in from the right; BG_HEAD moves the same way to its second headline */
        SLIDE_ATTACKING_IN = 2,
        SLIDE_ATTACKING_OUT = 3
    };
    /* The state of a territory on the map, SSWk::action of work[WORK_COUNTRY..] */
    enum MAP_ACTION
    {
        MAP_OFF = 0,
        MAP_LORD = 1,       /* the colour of its ruler */
        MAP_FLASH = 4,      /* never requested */
        MAP_SELECT = 6,     /* flashes: its ruler is selected, or the player is attacked */
        MAP_ATTACK = 7,     /* flashes: its ruler is attacked, or it was won in the last battle */
        MAP_LAST_LORD = 8,  /* the colour of the previous ruler; never requested */
        MAP_OWN = 9,        /* flashes: it belongs to the player */
        MAP_LOSE = 10,      /* its ruler has lost; no territory gets it, because the loser has none left by then */
        MAP_WIN = 11,       /* flashes: its ruler has won */
        MAP_RED = 12        /* was won in the last battle, before it flashes */
    };
    /* The state of a panel with a ruler, SSWk::action of work[WORK_PANEL..]; also SS_OFF and SS_ON. With
       SSWk::request only the image changes. */
    enum PANEL_ACTION
    {
        PANEL_ENEMY = 2,   /* the image of PLACE_DEFENCE: the player is attacked */
        PANEL_MOVE = 3,    /* moves to the next position when the row turns; the image that a request would show is PLACE_HONNOUJI_B */
        PANEL_HONNOUJI = 4 /* the image of PLACE_HONNOUJI_A; never requested */
    };
    /* moveStep; the values between these two are different in each STEP */
    enum
    {
        MOVE_STEP_START = 0,
        MOVE_STEP_END = 99
    };
    enum
    {
        SUB_STEP_START = 0
    };
    /* STEP_AFTER_RESULT: moveStep, then subStep before and in RESULT_CHANGE */
    enum
    {
        RESULT_CHANGE = 1
    };
    enum
    {
        RESULT_MSG_WAIT = 1
    };
    enum
    {
        RESULT_WAIT = 1,
        RESULT_FLASH = 2,
        RESULT_OWN_WAIT = 3,
        RESULT_OWN_FLASH = 4,
        RESULT_READ = 5,
        RESULT_NEXT = 6
    };
    /* STEP_AFTER_DEFENCE: the same, before and in DEFENDED_END */
    enum
    {
        DEFENDED_END = 1
    };
    enum
    {
        DEFENDED_MSG_WAIT = 1
    };
    enum
    {
        DEFENDED_FIRE = 1,
        DEFENDED_FIRE_OUT = 2,
        DEFENDED_READ = 3,
        DEFENDED_NEXT = 4
    };
    /* STEP_DEFENCE, STEP_HONNOUJI and STEP_HONNOUJI_2: moveStep */
    enum
    {
        ATTACK_MSG_1 = 1,
        ATTACK_MSG_2 = 2,
        ATTACK_SLIDE = 3,
        ATTACK_VOICE = 4
    };
    /* STEP_CPU_BATTLE: moveStep */
    enum
    {
        CPU_READ = 1,
        CPU_FIRE = 2,
        CPU_CHANGE = 3,
        CPU_FLASH = 4,
        CPU_READ_END = 5
    };
    /* STEP_BEFORE: moveStep */
    enum
    {
        BEFORE_SLIDE = 1
    };
    /* STEP_EXIT: moveStep */
    enum
    {
        EXIT_WAIT = 1,
        EXIT_FLASH = 2,
        EXIT_TITLE_WAIT = 3,
        EXIT_TITLE = 4
    };
    /* STEP_RELEASE: moveStep */
    enum
    {
        RELEASE_DARK = 1
    };
    /* fireWk.kind: whose territories burn */
    enum FIRE_KIND
    {
        FIRE_TARGET = 0, /* the territories of cpuTargetNo */
        FIRE_PLAYER = 1
    };
    /* auraWk[].kind: whose territories glow */
    enum AURA_KIND
    {
        AURA_PLAYER = 0,
        AURA_HOUJO = 1,
        AURA_ODA = 2
    };
    /* conquestWk[].step: the effect appears three times, then a different one at the end */
    enum CONQUEST_STEP
    {
        CONQUEST_GLOW_1 = 1,
        CONQUEST_GLOW_2 = 2,
        CONQUEST_GLOW_3 = 3,
        CONQUEST_GLOW_LAST = 4,
        CONQUEST_WAIT = 5
    };
    /* decideWk.step: the effect appears six times */
    enum DECIDE_STEP
    {
        DECIDE_GLOW_1 = 1,
        DECIDE_GLOW_2 = 2,
        DECIDE_GLOW_3 = 3,
        DECIDE_GLOW_4 = 4,
        DECIDE_GLOW_5 = 5,
        DECIDE_GLOW_6 = 6,
        DECIDE_END = 7
    };
    /* SSWk::step of the parts, for the types with more steps than SS_STEP. Type 02, a territory: */
    enum MAP_STEP
    {
        MAP_STEP_WAIT = 0,
        MAP_STEP_STAY = 1,
        MAP_STEP_LORD = 2,
        MAP_STEP_SELECT = 3,
        MAP_STEP_ATTACK = 4,
        MAP_STEP_OWN = 5,
        MAP_STEP_WIN = 6,
        MAP_STEP_LOSE = 7
    };
    /* subStep of MAP_STEP_SELECT */
    enum
    {
        MAP_SELECT_WAIT = 0,
        MAP_SELECT_FLASH = 1
    };
    /* Type 03: moves to its position */
    enum SLIDE_STEP
    {
        SLIDE_WAIT = 1,
        SLIDE_MOVE = 2
    };
    /* Type 05: grows */
    enum OPEN_STEP
    {
        OPEN_WAIT = 1,
        OPEN_GROW = 2
    };
    /* Type 06: the panel of a ruler moves to the next position */
    enum PANEL_STEP
    {
        PANEL_STEP_START = 2,
        PANEL_STEP_MOVE = 3
    };
    /* Type 07: uses a flashing colour */
    enum COLOUR_STEP
    {
        COLOUR_INIT = 0,
        COLOUR_ON = 1,
        COLOUR_AWAY = 2 /* for a moment */
    };
    /* Type 08: the title */
    enum TITLE_STEP
    {
        TITLE_WAIT = 1,
        TITLE_FALL = 2, /* shrinks to its normal size */
        TITLE_DOWN = 3,
        TITLE_SHAKE = 4
    };
    /* subStep: the title should grow and shrink once more, but see ss_w_prog_type08() */
    enum
    {
        TITLE_SIZE_STAY = 0,
        TITLE_SIZE_CHANGE = 1,
        TITLE_SIZE_END = 99
    };
    /* Type 10: blinks */
    enum BLINK_STEP
    {
        BLINK_ON = 1,
        BLINK_AWAY = 2
    };
    /* SSWk::kind of type 51, its row in ss_numerical_pos_data */
    enum NUMBER_KIND
    {
        NUMBER_LEVEL = 0,
        NUMBER_COMBO = 1, /* how many times "Fury Drive" can be charged */
        NUMBER_LIFE = 2,
        NUMBER_ATTACK = 3,
        NUMBER_DEFENCE = 4
    };
    /* The flashing colours, flash[] */
    enum FLASH_NO
    {
        FLASH_SELECT = 0, /* the territories of the selected ruler, or of the player who is attacked */
        FLASH_FRAME = 1,  /* the frame around the first panel */
        FLASH_ATTACK = 2, /* the territories of a ruler who is attacked, and those that were won */
        FLASH_3 = 3,      /* not used */
        FLASH_OWN = 4,    /* the territories of the player */
        FLASH_LOSER = 5,  /* meant for the territories of cpuTargetNo, see MAP_LOSE; only its end is waited for */
        FLASH_WINNER = 6, /* the territories of cpuNo; all three in the colours of their owners */
        FLASH_DATA_LORD = 4 /* SSWk::kind: the row of the first ruler in FlashColorData */
    };
    enum
    {
        FLASH_START = 6 /* SSWk::action of flash[] */
    };
    /* flash[].step */
    enum FLASH_STEP
    {
        FLASH_STEP_INIT = 0,
        FLASH_STEP_FORTH = 1, /* change to the second colour */
        FLASH_STEP_BACK = 2,  /* change back to the first one */
        FLASH_STEP_END = 99,
        FLASH_STEP_OVER = 100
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
        int posNo;         /* 0x8: row in ss_msg_pos_data */
        SSLetterFade fade; /* 0xC */
        /* size 0x14 */
    };
    /* The position of a panel. */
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
        moveStep = MOVE_STEP_START;
        subStep = SUB_STEP_START;
        isStopEvent = 1;
    }

    int step;                                /* 0x530: STEP */
    s16 timer;                               /* 0x534 */
    u16 padRepeat;                           /* 0x536: like JOY_WORK::repeat, including the stick */
    s8 padRepeatStep;                        /* 0x538 */
    s8 padRepeatTimer;                       /* 0x539 */
    u8 cpuCountry[COUNTRY_MAX];              /* 0x53A: the territories of cpuNo with those he wins, 0xFF = end of the list */
    u8 cpuTargetCountry[COUNTRY_MAX];        /* 0x549: the territories that cpuTargetNo loses */
    u16 countryOwnerOld[COUNTRY_MAX];        /* 0x558: the owners before the battle between AI rulers */
    u8 cpuNo;                                /* 0x576: the AI ruler who attacks */
    u8 cpuTargetNo;                          /* 0x577: the ruler he attacks */
    u8 field_0x578[0x8];                     /* 0x578: padding */
    SSWk work[WORK_MAX];                     /* 0x580 */
    BGWk bg[BG_MAX];                         /* 0xE2E0 */
    SSWk flash[FLASH_MAX];                   /* 0xE730: the flashing colours, see FlashColorProcessing() */
    SSWk warning[1];                         /* 0xED50: the sound of a warning, see Warning_SE() */
    cIdPoly4F *poly4F[1];                    /* 0xEE30: the images of work[], for each SS_POLY_KIND */
    cIdPoly4G *poly4G[1];                    /* 0xEE34 */
    cIdPoly4FT *poly4FT[250];                /* 0xEE38 */
    cIdPoly4GT *poly4GT[1];                  /* 0xF220 */
    u8 workNum;                              /* 0xF224 */
    u8 orderNext[WORK_MAX];                  /* 0xF225: the parts to move in the next frame */
    u8 orderNow[WORK_MAX];                   /* 0xF322: the parts to move in this frame */
    u8 *orderNowPos;                         /* 0xF420 */
    u8 *orderNextPos;                        /* 0xF424 */
    cLoadID loadId;                          /* 0xF428 */
    u8 pauseAction;                          /* 0xF5CC: SS_PAUSE_ACTION */
    u8 pauseStep;                            /* 0xF5CD */
    f32 pauseAlpha;                          /* 0xF5D0 */
    int conquestFlag;                        /* 0xF5D4: bit mask of the territories that were won just now */
    int countryFlagOld[GENERAL_MAX];         /* 0xF5D8: GENERAL_STATUS::countryFlag of each ruler after a battle between AI rulers,
                                                until that battle has been shown */
    SSBlackOut blackOut;                     /* 0xF62C */
    u8 moveStep;                             /* 0xF640 */
    u8 subStep;                              /* 0xF641 */
    u8 nextLord[COUNTRY_MAX];                /* 0xF642: the rulers whose territories border on the player's */
    u8 panelLord[COUNTRY_MAX];               /* 0xF651: the rulers on the panels */
    u8 nextLordNum;                          /* 0xF660 */
    u8 judgeLordNum;                         /* 0xF661: number of rulers next to the player, counted in judge_CPU_battle() */
    u8 panelNum;                             /* 0xF662 */
    s8 panelCursor;                          /* 0xF663 */
    int selectLord;                          /* 0xF664: the ruler on the first panel, whom the player attacks */
    u8 field_0xf668[0x2];                    /* 0xF668: not used */
    u16 panelPad;                            /* 0xF66A: the direction in which the panels move, SCE_PADLright or
                                                SCE_PADLleft; opposite to the button */
    u8 lordCountryNum[GENERAL_MAX];          /* 0xF66C: number of territories of each ruler */
    s8 panelMoveNum;                         /* 0xF681: number of panels that are moving now */
    u8 titleNo;                              /* 0xF682: number of parts of the title that have started */
    u8 isTitleEnd;                           /* 0xF683: 1 = the part that started last is in place, the next one can start */
    u8 cpuOrder;                             /* 0xF684: index in cGame::lordOfRank at which the search for an attacker continues */
    u8 field_0xf685[0x3];                    /* 0xF685: padding */
    int nextR1;                              /* 0xF688: cGame::GAME_R1 */
    JOY_WORK pad;                            /* 0xF68C: the first controller */
    MSG msg[MSG_MAX];                        /* 0xF6E0 */
    PANEL_POS panelPos[PANEL_MAX];           /* 0xF708 */
    s16 loadNo;                              /* 0xF758: index in SS_load_tex_data */
    s16 loadTexNo;                           /* 0xF75A: index of the texture */
    u8 field_0xf75c[0x4];                    /* 0xF75C: padding */
    /* These are no parts of the screen: they control effects and the loading of an image. */
    SSWk loadWk;                             /* 0xF760 */
    SSWk fireWk;                             /* 0xF840: see FireProcessing() */
    SSWk auraWk[AURA_MAX];                   /* 0xF920: see AuraProcessing() */
    SSWk conquestWk[COUNTRY_MAX];            /* 0xFBC0: see ConquestProcessing() */
    SSWk selectWk;                           /* 0x108E0: see SelectProcessing() */
    SSWk decideWk;                           /* 0x109C0: see DecideProcessing() */
    cAsyncLoadRTManager asyncLoad;           /* 0x10AA0 */
    u8 field_0x10de8[0x98];                  /* 0x10DE8: not used */
    u8 isTitleReady;                         /* 0x10E80: 1 = the title is far enough that its image can appear */
    u8 isTitleLoaded;                        /* 0x10E81 */
    u8 isCountryStay;                        /* 0x10E82: copied to cGame::countryStays */
    u8 field_0x10e83[0x1];                   /* 0x10E83: padding */
    s16 flashCount[FLASH_MAX];               /* 0x10E84: changes of colour left in flash[], two for each flash; or FLASH_ENDLESS */
    u8 flashState[FLASH_MAX];                /* 0x10E92: FLASH_STATE */
    cShake shake;                            /* 0x10EA0: of the title */
    cShake field_0x10f20;                    /* 0x10F20: not used */
    ShakeParam shakeParam;                   /* 0x10FA0 */
    GENERAL_STATUS generalBackup[GENERAL_MAX]; /* 0x10FE0: the state before the battle between AI rulers */
    COUNTRY_STATUS countryBackup[COUNTRY_MAX]; /* 0x110DC */
    int selectCountryFlag;                   /* 0x11154: for Shingen, who has two territories: bit of the one that is attacked */
    s8 seTimer;                              /* 0x11158: frames until the sound of the won territories is repeated */
    u8 isStopEvent;                          /* 0x11159: only set, by toRelease(); never read */
    u8 field_0x1115a[0x2];                   /* 0x1115A: padding */
    int msgKind;                             /* 0x1115C: added to the texts of a battle between AI rulers: 0 or MSG_CPU_COUNTER */
    u8 isCpuAnywhere;                        /* 0x11160: 1 = the AI rulers can attack territories that do not border on theirs */
    /* size 0x11170 */
};

/* The tables of cStageSelect_data */
extern SS_W_DATA stage_select_poly_data[]; /* the table of its parts */
extern u8 convert_stage_photo_data[];
extern u8 convert_stage_name_data[]; /* the stage of each ruler, STAGE_PLACE */
extern int convert_stage_number_data[]; /* the stage of each ruler, STAGE */
extern int convert_stage_to_stage_data[];
extern int convert_stage_to_stage_data2[];
extern u8 convert_EMID_to_name_data[];
extern u8 convert_after_result_msg_data[];
extern f32 stage_map_color_data[][3];
extern SSMapFlashData map_flash_color_data[];
extern u8 CPU_battle_judge_data[][BATTLE_MAX]; /* by the number of battles fought: how many rulers the AI battles leave */
extern u8 CPUProgressData[][4];
extern u8 CPU_battle_defence_data[];             /* the number of battles fought when the player is attacked */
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
