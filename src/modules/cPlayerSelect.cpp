/* The character select screen of the story mode and of the free mode. In the story mode the player chooses a
   character, continues or starts a war and chooses the difficulty; the map screen follows. In the free mode the player
   chooses a character, a stage and the difficulty; the weapon select screen follows. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cPlayerSelect.h"
#include "cADX.h"
#include "cEffSys.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cMemoryCard.h"
#include "cPlCtrl.h"
#include "cRoomResult.h"
#include "cSndSE.h"
#include "cStageSelect.h"
#include "cTitle.h"
#include "cVoice.h"
#include "cVram.h"
#include "global.h"
#include "libpad.h"
#include "main.h"
#include "main_sub.h"
#include "pad.h"
#include "sub_draw.h"

/* The numbers of the files, effects and texts */
enum
{
    FILE_PLAYER_SELECT_ID = 0x125,
    FILE_FREE_SELECT_ID = 0x127,
    FILE_PL_PICTURE = 0x153, /* the large image that both files name; ControlAsyncLoad() loads the right one instead */
    FILE_MSG_TOP = 0x4B0,
    FILE_MSG_FONT = 0x4B4,
    EFFECT_PL = 0x4BA,       /* on the large image when the character changes */
    MSG_DIFFICULTY_NONE = 20, /* "Undecided"; the texts before it are the armies of the characters */
    MSG_DIFFICULTY = 21       /* "Easy", the others follow */
};

/* The indices of some parts in work[] */
enum
{
    WORK_ICON = 5,        /* the small images of the characters around the cursor */
    WORK_ICON_NUM = 8,
    WORK_FREE_ICON = 7,
    WORK_FREE_ICON_NUM = 7,
    WORK_STAGE_BOSS = 14, /* the lord of the stage under the cursor */
    WORK_STAGE_NAME = 15,
    WORK_PL_NAME = 15,    /* one for each character */
    WORK_FREE_HEAD_LAND = 17, /* a second "Land" over the one that is always visible, while the stage is chosen; both look the same */
    WORK_FREE_ARROW_UP = 18, /* the dark arrow above the characters; it is always visible, because its type does not hide it */
    WORK_FREE_UP = 20,    /* the bright arrows, visible for a moment after the button */
    WORK_FREE_DOWN = 21,
    WORK_FREE_PL_NAME = 22, /* one for each character */
    WORK_GAUGE = 32,      /* 3: the bars for health, attack and defence of the character alone */
    WORK_FREE_PICTURE = 38, /* the large image of the character */
    WORK_FREE_PL_CURSOR = 39, /* the frame around the character */
    WORK_LEFT = 42,       /* like WORK_FREE_UP */
    WORK_RIGHT = 43,
    WORK_PICTURE = 47,    /* like WORK_FREE_PICTURE */
    WORK_DIFF_BACK = 53,  /* darkens everything behind the question */
    WORK_DIFF_CURSOR = 54,
    WORK_DIFF_BOARD_2 = 55, /* the board behind two answers */
    WORK_DIFF_BOARD_3 = 56, /* the board behind three and four answers */
    WORK_DIFF_BOARD_4 = 57, /* the lower part of the board, added for four answers */
    WORK_CONTINUE = 58,   /* "Continue" */
    WORK_NEW_GAME = 59,   /* "New Game" */
    WORK_DIFF_2 = 60,     /* two difficulties: the headline, then the names */
    WORK_DIFF_3 = 63,     /* the same for three and four; there are always three, and the fourth has no image of its own */
    WORK_DIFF_NUM = 15,   /* the number of parts from WORK_DIFF_BACK on */
    WORK_STAGE_CURSOR = 58,
    WORK_DIFF_F_BACK = 62,
    WORK_DIFF_F_CURSOR = 63,
    WORK_DIFF_F_2 = 64,   /* two difficulties: the board, the names, the headline */
    WORK_DIFF_F_3 = 68,   /* the same for three and four; the last part, for the fourth, is a second "Hard" */
    WORK_DIFF_F_NUM = 12, /* the number of parts from WORK_DIFF_F_BACK on */
    WORK_PLUS_GAUGE = 69, /* the bars with weapon and items */
    WORK_DIFF_NAME = 72,  /* the text with the difficulty */
    WORK_ARMY = 73,       /* the text with the army of the character */
    WORK_NUMBER = 74,     /* 7: the numbers of the character */
    WORK_STAGE_LIGHT = 74, /* the light that grows out of the cursor */
    WORK_STAGE_HOMELAND = 75, /* a white frame with a diagonal line over each stage that is the homeland of the character */
    WORK_STAGE_HOMELAND_NUM = 13,
    WORK_STAGE_BOSS_NONE = 95, /* shown instead of WORK_STAGE_BOSS while the character is chosen */
    WORK_FREE_LEVEL = 96
};

/* The rows of PS_StageBossData after those of the stages: a text instead of the lord */
enum
{
    STAGE_BOSS_HOMELAND = 18, /* "Cannot select homeland" */
    STAGE_BOSS_NONE = 19,   /* "Player Selection": the character is chosen first */
    STAGE_BOSS_UNKNOWN = 20 /* "Not Available": the stage has not been cleared yet */
};

/* The textures in the files of the story mode and of the free mode */
enum
{
    TEX_ICON = 6,         /* the small images, one for each character */
    TEX_FREE_ICON = 2,
    TEX_STAGE_NAME = 21,
    TEX_NUMBER = 24,
    TEX_FREE_NUMBER = 47
};

/* The names of the stages, counted from TEX_STAGE_NAME */
enum
{
    STAGE_NAME_UNKNOWN = 22, /* "???" */
    STAGE_NAME_DEFENCE = 27   /* of PLACE_DEFENCE */
};

/* Shows a part at once. */
#define WORK_ON(no) \
    work[no].request = 1; \
    work[no].action = SS_ON; \
    work[no].timer = 0

#define WORK_POS(no, table) \
    work[no].pos.x = (table)[0]; \
    work[no].pos.y = (table)[1]

/* The names of the lords for debugging */
const char *CharacterNameTbl[GENERAL_MAX] = {
    "TOSHIIE", "MASAMUNE", "YUKIMURA", "NOBUNAGA", "NOUHIME", "SHINGEN", "KENSHIN",
    "RANMARU", "ITSUKI", "SASUKE", "MITSUHIDE", "XAVIER", "SHIMADSU", "TADAKATSU",
    "MATSU", "KASUGA", "HOUJO", "MOURI", "TOKUGAWA", "CHOSOGABE", "IMAGAWA"
};

s8 control_battle_counter = 0;

int test_no;
int test_max_no;
u8 disp_whole;         /* the large image of the character is shown */
u8 complete_whole[23]; /* the large image of the character is loaded */

cPlayerSelect::cPlayerSelect()
    : step(STEP_INIT), isStopEvent(0)
{
}

cPlayerSelect::~cPlayerSelect()
{
}

/* Returns 1 when the screen is finished. */
int cPlayerSelect::execute()
{
    int end = 0;

    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    ss_auto_repeat();
    if (step != STEP_INIT) {
        cMsgManager *msg = &msgManager;
        msg->startMsg();
        grIdStrManager->InitFrame();
        msg->isProportional = 1;
    }
    BG_Control();
    ControlAsyncLoad();
    plNoOld = plNo;
    switch (step) {
    case STEP_INIT:
        init();
        break;
    case STEP_STORY:
        main();
        break;
    case STEP_FREE:
        main_free();
        break;
    case STEP_RELEASE:
        release();
        if (blackOut.state == SSBlackOut::STATE_END) {
            if (moveStep == MOVE_OVER)
                end = 1;
            else
                end = 0;
        }
        break;
    }
    BlackOut();
    return end;
}

/* The lengths of the bars: health, attack and defence of the character at the current level */
#define PL_LEVEL_PARAM Game.levelData[plNo][Game.data.player[plNo].level].param
#define GAUGE_SET(gauge) \
    gauge[0] = PL_LEVEL_PARAM.life / GAUGE_LIFE_MAX * GAUGE_W; \
    gauge[1] = PL_LEVEL_PARAM.attack / GAUGE_ATTACK_MAX * GAUGE_W; \
    gauge[2] = PL_LEVEL_PARAM.defence / GAUGE_DEFENCE_MAX * GAUGE_W; \
    for (i = 0; i < 3; i++) { \
        work[WORK_GAUGE + i].action = SS_ON; \
        work[WORK_GAUGE + i].w = gauge[i]; \
    }

/* Builds the screen, then waits for the first three large images. */
void cPlayerSelect::init()
{
    VEC xywh;
    s16 i;
    s16 j;
    SSWk *wk;

    if (moveStep == MOVE_WAIT) {
        if (loadNum < 3)
            return;
        disp_whole = 1;
        blackOut.state = SSBlackOut::STATE_START;
        if (Game.gameMode == cGame::GAME_MODE_STORY) {
            step = STEP_STORY;
            Game.mode = 0;
            Adx.changeStream(cADX::PURPOSE_BGM, cADX::STREAM_MENU, 0, 0, 0, 100, 100.0f, 0.0f);
        } else {
            step = STEP_FREE;
            Game.mode = 1;
            Adx.changeStream(cADX::PURPOSE_BGM, cADX::STREAM_STAGE_SELECT, 0, 0, 0, 100, 100.0f, 0.0f);
        }
        moveStep = MOVE_START;
        diffStep = DIFF_CONTINUE;
    } else {
        moveStep = MOVE_WAIT;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_BRIGHT;
        blackOut.state = SSBlackOut::STATE_WAIT;
        wk = work;
        for (j = 0; j < PLAYER_MAX; j++) {
            for (i = 0; i < PL_WEAPON_MAX; i++)
                Game.weaponData[j][i].level = Game.data.player[j].weaponLevel[i];
            PlCtrl.set_wepBaseData_ID(j, Game.weaponData[j]);
        }
        for (i = 0; i < PLAYER_MAX; i++) {
            Game.battleCounter[i] = Game.data.player[i].battleCounter[Game.mode];
            Game.extraStage[i] = Game.data.player[i].extraStage;
            Game.countryNum[i] = Game.data.player[i].countryNum;
        }
        commonInit();
        Sys.work = Sys.workNow;
        difficulty = DIFFICULTY_NORMAL;
        difficultyNum = 3;
        Set_bg_mode(1, 0, 0, 0);
        if (Game.gameMode == cGame::GAME_MODE_STORY) {
            ss_w_setup_init_data(player_select_poly_data);
            cVram_work.initIDMap();
            texManager.clear();
            plNo = Game.playerId[0];
            Game.selectPlayerNo = plNo;
            cursor = 0;
            SS_POLY_REQUEST();
            if (loadId.load(FILE_PLAYER_SELECT_ID)) {
                texManager.init(loadId.getTexHeader()->num);
                loadId.setNoLoadTexture(FILE_PL_PICTURE);
            }
            loadId.settingTexManager(&texManager, true);
            wk = work;
            for (i = 0; i < WORK_MAX; i++, wk++) {
                if (wk->use == 1) {
                    switch (wk->polyKind) {
                    default:
                        ss_w_SetTex(wk);
                        ss_w_Poly(loadId, wk);
                        ss_w_update(wk->polyKind, wk->polyNo);
                        ss_w_DrawOff(wk->polyKind, wk->polyNo);
                        ss_w_get_XYWH(wk, xywh);
                        wk->pos.x = xywh[0];
                        wk->pos.y = xywh[1];
                        wk->w = xywh[2];
                        wk->h = xywh[3];
                        wk->bgNo = 0;
                        break;
                    case SS_POLY_MSG:
                    case SS_POLY_MSG_2:
                    case SS_POLY_MSG_3:
                        break;
                    }
                } else {
                    break;
                }
            }
            cMsgManager *msg = &msgManager;
            msg->priority = 6;
            msg->loadTex(FILE_MSG_FONT, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                         cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
            msg->loadExternalFont(LANGUAGE_ENGLISH);
            msg->loadMsgData(FILE_MSG_TOP, FILE_MSG_TOP + 1, FILE_MSG_TOP + 2, FILE_MSG_TOP + 3);
            work[WORK_PL_NAME + plNo].action = SS_ON;
            work[WORK_DIFF_NAME].action = SS_ON;
            work[WORK_ARMY].action = SS_ON;
            GAUGE_SET(xywh);
            /* one more than there are numbers */
            for (i = 0; i < 8; i++)
                work[WORK_NUMBER + i].action = SS_ON;
        } else {
            clearStage = stageMask = ConvertMapID(Game.data.clearStage);
            clearStageNum = Reserch_ClearStageNum();
            Setup1stStageCursor(clearStage);
            ss_w_setup_init_data(free_mode_select_poly_data);
            cVram_work.initIDMap();
            texManager.clear();
            plNo = Game.playerId[1];
            Game.selectPlayerNo = plNo;
            if (CheckSamePL() == 1)
                isAllStage = 1;
            else
                isAllStage = 0;
            SS_POLY_REQUEST();
            if (loadId.load(FILE_FREE_SELECT_ID)) {
                texManager.init(loadId.getTexHeader()->num);
                loadId.setNoLoadTexture(FILE_PL_PICTURE);
            }
            loadId.settingTexManager(&texManager, true);
            wk = work;
            for (i = 0; i < WORK_MAX; i++, wk++) {
                if (wk->use == 1) {
                    switch (wk->polyKind) {
                    default:
                        ss_w_SetTex(wk);
                        ss_w_Poly(loadId, wk);
                        ss_w_update(wk->polyKind, wk->polyNo);
                        ss_w_DrawOff(wk->polyKind, wk->polyNo);
                        ss_w_get_XYWH(wk, xywh);
                        wk->pos.x = xywh[0];
                        wk->pos.y = xywh[1];
                        wk->w = xywh[2];
                        wk->h = xywh[3];
                        poly4FT[wk->polyNo]->GetRgba(wk->rgba);
                        break;
                    case SS_POLY_MSG:
                    case SS_POLY_MSG_2:
                    case SS_POLY_MSG_3:
                        break;
                    }
                } else {
                    break;
                }
            }
            work[WORK_FREE_HEAD_LAND].action = SS_OFF;
            work[WORK_FREE_ARROW_UP].action = SS_ON;
            work[WORK_FREE_PL_CURSOR].action = SS_ON;
            work[WORK_FREE_PL_NAME + Game.selectPlayerNo].action = SS_ON;
            work[WORK_FREE_LEVEL].action = SS_ON;
            work[WORK_STAGE_BOSS_NONE].action = SS_ON;
            work[WORK_FREE_LEVEL].timer = 0;
            work[WORK_STAGE_BOSS_NONE].timer = 0;
            cursor = Game.freeCursor;
            for (i = WORK_FREE_ICON; i < WORK_FREE_ICON + WORK_FREE_ICON_NUM; i++)
                work[i].action = SS_CHANGE;
        }
    }
}

/* Converts a bit mask with one bit per STAGE into one with a bit per STAGE_PLACE. */
int cPlayerSelect::ConvertMapID(u32 stage)
{
    int mask = 0;
    u32 bit = 1;

    for (s16 i = 0; i < STAGE_MAX; i++, bit <<= 1) {
        if (stage & bit)
            mask |= convert_stage_to_stage_data2[i];
    }
    return mask;
}

void cPlayerSelect::main()
{
    commonMove();
    switch (moveStep) {
    case MOVE_PL:
        move();
        break;
    case MOVE_DIFFICULTY:
        select_DIFFICULTY();
        break;
    }
}

void cPlayerSelect::main_free()
{
    commonMove();
    switch (moveStep) {
    case MOVE_FREE_PL:
        move_free_PL();
        break;
    case MOVE_FREE_STAGE:
        move_free_STAGE();
        break;
    case MOVE_FREE_DIFFICULTY:
        select_DIFFICULTY_F();
        break;
    }
}

/* The screen fades to black, the choice is stored in Game, and everything is released. */
void cPlayerSelect::release()
{
    s16 i;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (moveStep) {
    case MOVE_START:
        moveStep = MOVE_WAIT;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        Game.selectPlayerNo = Game.playerNo;
        SetupCPURanking();
        if (Game.gameMode == cGame::GAME_MODE_FREE) {
            Game.playerId[1] = plNo;
            Game.freeCursor = cursor;
        } else {
            Game.playerId[0] = plNo;
        }
        Game.lordEscapes = 0;
        /* fall through */
    case MOVE_WAIT:
        if (blackOut.state == SSBlackOut::STATE_END) {
            moveStep++;
            commonRelease();
            for (i = 0; i < WORK_MAX; i++) {
                if (work[i].use == 1) {
                    switch (work[i].polyKind) {
                    case SS_POLY_4F:
                        grIdDrawManager->ReturnIdObject(poly4F[work[i].polyNo]);
                        break;
                    case SS_POLY_4FT:
                        grIdDrawManager->ReturnIdObject(poly4FT[work[i].polyNo]);
                        break;
                    case SS_POLY_4G:
                        grIdDrawManager->ReturnIdObject(poly4G[work[i].polyNo]);
                        break;
                    case SS_POLY_4GT:
                        grIdDrawManager->ReturnIdObject(poly4GT[work[i].polyNo]);
                        break;
                    }
                }
            }
            asyncLoad.releaseTexture(4);
            if (Game.gameMode == cGame::GAME_MODE_STORY) {
                for (i = 0; i < 7; i++) {
                    work[WORK_NUMBER + i].request = 1;
                    work[WORK_NUMBER + i].action = SS_OFF;
                }
            } else {
                /* i is WORK_MAX here: the level is not hidden, and the two bytes are written behind the whole object */
                work[WORK_FREE_LEVEL + i].request = 1;
                work[WORK_FREE_LEVEL + i].action = SS_OFF;
            }
        }
        move_ss_work();
        break;
    case MOVE_LOAD_WAIT:
        if (asyncLoad.release() == 1)
            moveStep = MOVE_OVER;
        effect_sys.eff_del(EFFECT_PL, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
        if (isReturnTitle == 1) {
            for (i = 0; i < PLAYER_MAX; i++)
                Game.freeLevel[i] = FREE_LEVEL_STORY;
        }
        break;
    }
}

/* Sets the ranks of the lords: the fixed ones of the character in the first war, the old ones while a war goes on,
   and random ones for a new war. */
void cPlayerSelect::SetupCPURanking()
{
    s8 i;
    u8 no;

    if (SELECT_PLAYER.endingNum == 0) {
        for (i = 0; i < GENERAL_MAX; i++) {
            no = SELECT_PLAYER.general[i].rank = CPU_power_rank_data[Game.selectPlayerNo][i];
            if (no < GENERAL_MAX)
                Game.lordOfRank[no] = i;
        }
    } else if (SELECT_PLAYER.battleNum[Game.mode] != 0) {
        for (i = 0; i < GENERAL_MAX; i++) {
            no = SELECT_PLAYER.general[i].rank;
            if (no < GENERAL_MAX)
                Game.lordOfRank[no] = i;
        }
    } else {
        u8 rankNo = Rnd() & 0x1F;
        SELECT_PLAYER.rankNo = rankNo;
        for (i = 0; i < GENERAL_MAX; i++)
            generalRank[i] = CPU_power_rank_data2[rankNo][i];
        int max = SetupMAXCPU(Game.selectPlayerNo);
        if (max != LORD_NONE)
            generalRank[max] = 0;
        for (i = 0; i < GENERAL_MAX; i++) {
            no = SELECT_PLAYER.general[i].rank = generalRank[i];
            if (no < GENERAL_MAX)
                Game.lordOfRank[no] = i;
        }
    }
    SELECT_PLAYER.general[Game.selectPlayerNo].isAlive = 1;
    SELECT_PLAYER.general[Game.selectPlayerNo].isPlayer = 1;
}

/* Chooses the lord who gets the first rank in a new war: one whom the player has not defeated yet, searched from a random one on. */
int cPlayerSelect::SetupMAXCPU(u16)
{
    u8 no = Rnd() % 20;
    u32 bit = 1 << no;

    for (s16 i = 0; i < GENERAL_MAX; i++, bit <<= 1) {
        if (bit & (1 << GENERAL_MAX)) {
            bit = 1;
            no = 0;
        }
        if (!(SELECT_PLAYER.defeatedLordFlag & bit) && generalRank[no] != 0xFF)
            return no;
        no++;
    }
    return LORD_NONE;
}

/* The player chooses a character. Cross opens the questions (continue or new game if the
   character has a war, else the difficulty), triangle returns to the title. */
void cPlayerSelect::move()
{
    static s8 no = 1;
    int isOk = 0;

    select_PL();
    Game.selectPlayerNo = plNo;
    if (pad.trg & SCE_PADRdown) {
        no = plNo;
        Game.selectPlayerNo = no;
        yesNo = 0;
        isOk = 1;
        Voice.playVoiceID(no, 0, 0, 100);
        SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
    }
    move_ss_work();
    if (isOk == 1) {
        no = plNo;
        Game.playerNo = Game.selectPlayerNo = no;
        moveStep = MOVE_DIFFICULTY;
        diffStep = DIFF_CONTINUE;
        yesNo = 0;
        disp_whole = 0;
        if (Game.data.player[plNo].difficulty[Game.mode] != DIFFICULTY_NONE) {
            SetupDiffParts(DIFF_PARTS_CONTINUE);
        } else {
            diffStep = DIFF_SELECT;
            SetupDiffParts(Game.data.difficultyNum);
        }
    }
    if (pad.trg & SCE_PADRup) {
        step = STEP_RELEASE;
        moveStep = MOVE_START;
        Game.set_routine_1_next(cGame::R1_TITLE);
        Game.setTitleR1(cTitle::MOVE_MENU_INIT);
        isReturnTitle = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    }
}

/* The player chooses a character in the free mode. Cross continues to the stages, triangle returns to the title. The
   homeland of the character is barred. */
void cPlayerSelect::move_free_PL()
{
    static s8 no = 1;
    int isOk = 0;
    u32 mask;
    s16 i;

    select_PLF();
    Game.selectPlayerNo = plNo;
    mask = FreeModeMaskStageData[plNo];
    if (isAllStage == 1)
        mask = 0xFFFFFFFF;
    stageMask = clearStage & mask;
    for (i = 0; i < WORK_STAGE_HOMELAND_NUM; i++)
        work[WORK_STAGE_HOMELAND + i].action = SS_OFF;
    if (!isAllStage) {
        mask = ~mask;
        for (i = 0; i < WORK_STAGE_HOMELAND_NUM; i++) {
            int bit = 1 << work[WORK_STAGE_HOMELAND + i].kind;
            if (clearStage & mask & bit)
                work[WORK_STAGE_HOMELAND + i].action = SS_ON;
        }
    }
    if (pad.trg & SCE_PADRdown) {
        no = plNo;
        Game.selectPlayerNo = no;
        isOk = 1;
        Voice.playVoiceID(no, 0, 0, 100);
        SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
    }
    move_ss_work();
    if (isOk == 1) {
        no = plNo;
        Game.playerNo = Game.selectPlayerNo = no;
        work[WORK_FREE_PL_CURSOR].action = SS_OFF;
        moveStep = MOVE_FREE_STAGE;
        work[WORK_STAGE_CURSOR].action = SS_ON;
        work[WORK_STAGE_LIGHT].action = SS_ON;
        work[WORK_STAGE_BOSS].action = SS_ON;
        work[WORK_STAGE_NAME].action = SS_ON;
        work[WORK_STAGE_BOSS_NONE].action = SS_OFF;
        work[WORK_FREE_ARROW_UP].action = SS_OFF;
        work[WORK_FREE_HEAD_LAND].action = SS_ON;
    } else if (pad.trg & SCE_PADRup) {
        step = STEP_RELEASE;
        moveStep = MOVE_START;
        disp_whole = 0;
        Game.set_routine_1_next(cGame::R1_TITLE);
        Game.setTitleR1(cTitle::MOVE_MENU_INIT);
        isReturnTitle = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    }
}

/* Nothing uses it. */
u8 rink_room[19][2] = {
    { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 }, { 5, 5 }, { 6, 6 }, { 7, 7 }, { 8, 8 }, { 9, 9 },
    { 10, 10 }, { 11, 11 }, { 12, 12 }, { 13, 13 }, { 14, 14 }, { 15, 15 }, { 16, 16 }, { 0, 17 }, { 18, 18 }
};

/* The STAGE_PLACE at each position of the cursor, -1 = none */
int RealCursorNo[cPlayerSelect::CURSOR_STAGE_MAX] = {
    -1, -1, 17, 0,
    1, 2, 3, 4,
    5, 6, 7, 8,
    9, 10, 11, 12,
    13, 14, 15, 16
};

/* The positions of the cursor on the answers: "Continue" and "New Game", then two, three and four difficulties */
f32 PS_YES_NO_CursorData[4][4][2] = {
    { { 256.0f, 192.0f }, { 256.0f, 262.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 246.0f, 242.0f }, { 246.0f, 280.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 254.0f, 221.0f }, { 254.0f, 261.0f }, { 254.0f, 297.0f }, { 0.0f, 0.0f } },
    { { 246.0f, 209.0f }, { 246.0f, 243.0f }, { 246.0f, 279.0f }, { 246.0f, 314.0f } }
};

/* Nothing uses it. */
f32 kari_type02_data[2] = { 1.0f, 0.1f };
/* How the light around the cursor grows: speedW, speedH, addW, addH, targetW, targetH, w, h */
f32 cursor_effect_data[8] = { 0.25f, 0.25f, 0.0f, 0.0f, 72.6f, 60.5f, 66.0f, 55.0f };
/* How much brighter the light gets every frame; the second value is not used */
f32 cursor_effect_data2[2] = { 5.0f, 1.0f };
/* The brightness of a cleared stage, and of the others */
f32 kari_type06_data[2] = { 0.6f, 0.0f };
/* The position of the lord of each stage, or of the text instead of him, in the texture: column, row */
u8 PS_StageBossData[STAGE_BOSS_UNKNOWN + 1][2] = {
    { 0, 5 }, { 0, 4 }, { 0, 1 }, { 0, 9 }, { 0, 3 }, { 0, 3 }, { 1, 1 },
    { 0, 0 }, { 1, 3 }, { 0, 2 }, { 0, 6 }, { 1, 0 }, { 1, 2 }, { 0, 7 },
    { 0, 8 }, { 0, 4 }, { 0, 6 }, { 1, 7 }, { 1, 4 }, { 1, 5 }, { 1, 6 }
};

/* targetX, targetY, speedX, addX, speedY, addY; no part has type 8 */
SSMoveData ps_type08_speed_data[2] = {
    { 45.0f, 173.0f, -2.0f, 0.0f, 0.0f, 0.0f },
    { 158.0f, 173.0f, 2.0f, 0.0f, 0.0f, 0.0f }
};

/* The position of the cursor on each stage */
f32 PS_CursorPosData[cPlayerSelect::STAGE_MAX][2] = {
    { 457.0f, 100.0f },
    { 254.0f, 156.0f }, { 321.0f, 156.0f }, { 389.0f, 156.0f }, { 457.0f, 156.0f },
    { 254.0f, 211.0f }, { 321.0f, 211.0f }, { 389.0f, 211.0f }, { 457.0f, 211.0f },
    { 254.0f, 265.0f }, { 321.0f, 265.0f }, { 389.0f, 265.0f }, { 457.0f, 265.0f },
    { 254.0f, 320.0f }, { 321.0f, 320.0f }, { 389.0f, 320.0f }, { 457.0f, 320.0f },
    { 389.0f, 100.0f }
};

/* PLAYER_STATUS::battleCounter in the free mode, for each difficulty */
u8 BattleCounterData[4] = { 5, 5, 5, 5 };
/* The positions of the parts from WORK_DIFF_3 on when there are three difficulties: headline, easy, normal, hard */
f32 DiffPartsPosData[4][2] = {
    { 256.0f, 165.0f }, { 255.0f, 215.0f }, { 256.0f, 255.0f }, { 256.0f, 290.0f }
};

/* The positions of the parts from WORK_DIFF_F_3 on, in the free mode: board, easy, normal, hard, headline */
f32 DiffPartsFPosData[5][2] = {
    { 256.0f, 217.0f }, { 255.0f, 198.0f }, { 256.0f, 237.0f }, { 256.0f, 278.0f }, { 256.0f, 152.0f }
};

/* The positions of the cursor for two, three and four difficulties in the story mode. Never used:
   only the free mode calls SetupDiffCursor1stPos(), which reads it; the story mode takes PS_YES_NO_CursorData. */
f32 PS_Dcursor_PosData[3][4][2] = {
    { { 256.0f, 208.0f }, { 256.0f, 238.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 254.0f, 221.0f }, { 254.0f, 256.0f }, { 254.0f, 297.0f }, { 0.0f, 0.0f } },
    { { 256.0f, 208.0f }, { 256.0f, 238.0f }, { 256.0f, 271.0f }, { 256.0f, 306.0f } }
};

/* The positions of the cursor for two, three and four difficulties in the free mode */
f32 PSF_Dcursor_PosData[3][4][2] = {
    { { 256.0f, 231.0f }, { 256.0f, 267.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f } },
    { { 257.0f, 213.0f }, { 257.0f, 252.0f }, { 257.0f, 292.0f }, { 0.0f, 0.0f } },
    { { 256.0f, 202.0f }, { 256.0f, 231.0f }, { 256.0f, 267.0f }, { 256.0f, 293.0f } }
};

/* The large images of the characters */
PS_LOAD_TEX_DATA PS_load_tex_data[cPlayerSelect::LOAD_MAX] = {
    { 0x152, 4, 0 }, { 0x153, 5, 1 }, { 0x154, 6, 2 }, { 0x155, 7, 3 },
    { 0x156, 8, 4 }, { 0x157, 9, 5 }, { 0x158, 10, 6 }, { 0x159, 11, 7 },
    { 0x15A, 12, 8 }, { 0x15B, 13, 9 }, { 0x15C, 14, 10 }, { 0x15D, 15, 11 },
    { 0x15E, 16, 12 }, { 0x15F, 17, 13 }, { 0x160, 18, 14 }, { 0x161, 19, 15 }
};

/* The distance of the effect from the position of the large image; only the first row is used */
f32 plf_eff_correct_data[GENERAL_MAX][2] = { { 130.0f, 120.0f } };
f32 pl_eff_correct_data[GENERAL_MAX][2] = { { 130.0f, 120.0f } };
/* The difficulty of each lot; the last one is that of OMIKUJI_NONE */
u8 OmikujiDiffData[7] = {
    DIFFICULTY_HARD, DIFFICULTY_NORMAL, DIFFICULTY_EASY, DIFFICULTY_NORMAL, DIFFICULTY_HARD, DIFFICULTY_NORMAL, DIFFICULTY_HARD
};
/* The value of stageCursor for each STAGE_PLACE, the reverse of RealCursorNo */
int InsideCursorNo[cPlayerSelect::STAGE_MAX] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 2 };
/* 1 = the ending of this character must be seen before every character may fight in the homeland */
u8 SamePLData[PLAYER_MAX] = { 0, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1 };

/* The player chooses a stage. Cross continues to the difficulty, triangle returns to the characters. */
void cPlayerSelect::move_free_STAGE()
{
    int isOk = 0;

    select_STAGE();
    if (pad.trg & SCE_PADRdown) {
        int bit = 1 << stageNo;
        if (stageMask & bit) {
            isOk = 1;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
        } else {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
        }
    }
    move_ss_work();
    if (isOk == 1) {
        moveStep++;
        SetupDiffParts_F(Game.data.difficultyNum);
        work[WORK_FREE_ARROW_UP].action = SS_ON;
        work[WORK_FREE_HEAD_LAND].action = SS_OFF;
        work[WORK_STAGE_CURSOR].action = SS_OFF;
        work[WORK_STAGE_LIGHT].action = SS_OFF;
    } else if (pad.trg & SCE_PADRup) {
        moveStep = MOVE_FREE_PL;
        work[WORK_STAGE_BOSS].action = SS_OFF;
        work[WORK_STAGE_CURSOR].action = SS_OFF;
        work[WORK_STAGE_LIGHT].action = SS_OFF;
        work[WORK_STAGE_NAME].action = SS_OFF;
        work[WORK_STAGE_BOSS_NONE].action = SS_ON;
        work[WORK_STAGE_BOSS_NONE].timer = 0;
        work[WORK_FREE_HEAD_LAND].action = SS_OFF;
        work[WORK_FREE_ARROW_UP].action = SS_ON;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
        work[WORK_FREE_PL_CURSOR].action = SS_ON;
        stageMask = Game.data.clearStage; /* without ConvertMapID(), but move_free_PL() sets it again */
    }
}

/* The questions before a story: "Continue" or "New Game" if the character has a war, then the difficulty of a new war. */
void cPlayerSelect::select_DIFFICULTY()
{
    int isOk = 0;
    int isCancel = 0;

    if (pad.trg & SCE_PADRdown) {
        isOk = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
    } else if (pad.trg & SCE_PADRup) {
        isCancel = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    }
    switch (diffStep) {
    case DIFF_CONTINUE:
        select_DIFFICULTY_sub(DIFF_PARTS_CONTINUE, 0);
        if (isOk == 1) {
            if (yesNo == 0) {
                diffStep = DIFF_CONTINUE_END;
                switch (SELECT_PLAYER.extraStage) {
                case STAGE_HONNOUJI_A:
                    Game.stageSelectStart = cGame::START_HONNOUJI;
                    break;
                case STAGE_HONNOUJI_B:
                    Game.stageSelectStart = cGame::START_HONNOUJI_2;
                    break;
                default:
                    if (CPU_battle_defence_data[SELECT_PLAYER.progressNo] == SELECT_PLAYER.battleNum[Game.mode] - 1)
                        Game.stageSelectStart = cGame::START_AFTER_DEFENCE;
                    else if (SELECT_PLAYER.battleNum[Game.mode] == 0)
                        Game.stageSelectStart = cGame::START_MAP;
                    else
                        Game.stageSelectStart = cGame::START_AFTER_RESULT;
                    break;
                }
            } else {
                diffStep = DIFF_SELECT;
                difficulty = DIFFICULTY_NORMAL;
                work[WORK_CONTINUE].request = 1;
                work[WORK_CONTINUE].action = SS_OFF;
                work[WORK_NEW_GAME].request = 1;
                work[WORK_NEW_GAME].action = SS_OFF;
                work[WORK_DIFF_BOARD_2].request = 1;
                work[WORK_DIFF_BOARD_2].action = SS_OFF;
                SetupDiffParts(Game.data.difficultyNum);
                Game.stageSelectStart = cGame::START_MAP;
            }
        } else if (isCancel == 1) {
            EraseDiffObject();
            moveStep = MOVE_PL;
            diffStep = DIFF_CONTINUE;
            disp_whole = 1;
        }
        break;
    case DIFF_SELECT:
        select_DIFFICULTY_sub(Game.data.difficultyNum, Game.data.difficultyNum);
        if (isOk == 1) {
            diffStep = DIFF_NEW_END;
            SELECT_PLAYER.difficulty[Game.mode] = difficulty;
        } else if (isCancel == 1) {
            if (Game.isWarResetUnsaved[Game.selectPlayerNo] != 1) {
                if (Game.save.player[plNo].difficulty[Game.mode] != DIFFICULTY_NONE) {
                    diffStep = DIFF_CONTINUE;
                    difficulty = DIFFICULTY_NORMAL;
                    EraseDiffObject();
                    SetupDiffParts(DIFF_PARTS_CONTINUE);
                } else {
                    EraseDiffObject();
                    moveStep = MOVE_PL;
                    diffStep = DIFF_CONTINUE;
                    disp_whole = 1;
                }
            } else {
                EraseDiffObject();
                moveStep = MOVE_PL;
                diffStep = DIFF_CONTINUE;
                disp_whole = 1;
            }
        }
        break;
    case DIFF_CONTINUE_END:
        step = STEP_RELEASE;
        moveStep = MOVE_START;
        isReturnTitle = 0;
        if (Game.gameMode == cGame::GAME_MODE_STORY)
            Game.set_routine_1_next(cGame::R1_STAGE_SELECT);
        break;
    case DIFF_NEW_END:
        step = STEP_RELEASE;
        moveStep = MOVE_START;
        isReturnTitle = 0;
        if (Game.gameMode == cGame::GAME_MODE_STORY)
            Game.set_routine_1_next(cGame::R1_STAGE_SELECT);
        RenewalPLDataPS();
        SELECT_PLAYER.difficulty[Game.mode] = difficulty;
        Game.stageSelectStart = cGame::START_MAP;
        break;
    }
    move_ss_work();
}

/* Hides the question. */
void cPlayerSelect::EraseDiffObject()
{
    for (s16 i = 0; i < WORK_DIFF_NUM; i++) {
        work[WORK_DIFF_BACK + i].request = 1;
        work[WORK_DIFF_BACK + i].action = SS_OFF;
    }
    work[WORK_DIFF_CURSOR].request = 1;
    work[WORK_DIFF_CURSOR].action = SS_OFF;
    work[WORK_DIFF_CURSOR].timer = 0;
}

/* The difficulty in the free mode. Cross continues to the weapon select screen, triangle returns to the stages. */
void cPlayerSelect::select_DIFFICULTY_F()
{
    int isOk = 0;
    int stage;

    select_DIFFICULTY_F_sub();
    if (pad.trg & SCE_PADRdown) {
        isOk = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
    }
    move_ss_work();
    if (isOk == 1) {
        SELECT_PLAYER.difficulty[Game.mode] = difficulty;
        step = STEP_RELEASE;
        moveStep = MOVE_START;
        isReturnTitle = 0;
        Game.set_routine_1_next(cGame::R1_WEAPON_SELECT);
        Game.selectStage = stageNo;
        stage = convert_stage_to_stage_data[stageNo];
        Game.selectRoom = stage;
        Game.roomNo = stage;
        RenewalPLDataPSF();
        SELECT_PLAYER.difficulty[Game.mode] = difficulty;
        SetupOmikujiType();
        SELECT_PLAYER.lastLord[Game.mode] = convert_stage_to_EMID_data[stageNo];
        SELECT_PLAYER.battleCounter[Game.mode] = Setup_BattleCounter(SELECT_PLAYER.difficulty[Game.mode]);
    } else if (pad.trg & SCE_PADRup) {
        for (s16 i = 0; i < WORK_DIFF_F_NUM; i++) {
            work[WORK_DIFF_F_BACK + i].request = 1;
            work[WORK_DIFF_F_BACK + i].action = SS_OFF;
            work[WORK_DIFF_F_BACK + i].timer = 0;
        }
        work[WORK_DIFF_F_CURSOR].request = 1;
        work[WORK_DIFF_F_CURSOR].action = SS_OFF;
        work[WORK_DIFF_F_CURSOR].timer = 0;
        disp_whole = 1;
        work[WORK_STAGE_CURSOR].action = SS_ON;
        work[WORK_STAGE_LIGHT].action = SS_ON;
        moveStep = MOVE_FREE_STAGE;
        work[WORK_FREE_HEAD_LAND].request = 1;
        work[WORK_FREE_HEAD_LAND].action = SS_ON;
        work[WORK_FREE_HEAD_LAND].timer = 0;
        work[WORK_FREE_ARROW_UP].request = 1;
        work[WORK_FREE_ARROW_UP].action = SS_OFF;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    }
}

/* Moves the cursor until it finds a character that can be chosen. */
#define CURSOR_NEXT(button, partNo) \
    cursorPad = button; \
    work[partNo].action = SS_ON; \
    work[partNo].timer = 8; \
    cursor++; \
    if (cursor >= CURSOR_MAX) \
        cursor = 0; \
    plNo = Game.ConvertPLID(cursor); \
    bit = 1 << cursor; \
    for (i = 0; i < CURSOR_MAX; i++) { \
        if (!(Game.data.usablePlayer & bit)) { \
            cursor++; \
            if (cursor >= CURSOR_MAX) \
                cursor = 0; \
            bit = 1 << cursor; \
        } else { \
            plNo = Game.ConvertPLID(cursor); \
            break; \
        } \
    }
#define CURSOR_BACK(button, partNo) \
    cursorPad = button; \
    work[partNo].action = SS_ON; \
    work[partNo].timer = 8; \
    cursor--; \
    if (cursor < 0) \
        cursor = CURSOR_MAX - 1; \
    plNo = Game.ConvertPLID(cursor); \
    bit = 1 << cursor; \
    for (i = 0; i < CURSOR_MAX; i++) { \
        if (!(Game.data.usablePlayer & bit)) { \
            cursor--; \
            if (cursor < 0) \
                cursor = CURSOR_MAX - 1; \
            bit = 1 << cursor; \
        } else { \
            plNo = Game.ConvertPLID(cursor); \
            break; \
        } \
    }

/* Moves the cursor to another character, and shows the name, the bars and the large image. */
void cPlayerSelect::select_PL()
{
    VEC gauge;
    int bit;
    s16 i;

    if (padRepeat & (SCE_PADLright | SCE_PADLleft)) {
        if (padRepeat & SCE_PADLright) {
            CURSOR_NEXT(SCE_PADLright, WORK_RIGHT)
        } else if (padRepeat & SCE_PADLleft) {
            CURSOR_BACK(SCE_PADLleft, WORK_LEFT)
        }
        for (i = WORK_ICON; i < WORK_ICON + WORK_ICON_NUM; i++)
            work[i].action = SS_CHANGE;
        for (i = 0; i < PLAYER_MAX; i++)
            work[WORK_PL_NAME + i].action = SS_OFF;
        work[WORK_PL_NAME + plNo].action = SS_ON;
        GAUGE_SET(gauge);
        work[WORK_PL_NAME + plNo].action = SS_ON;
        SetupEffect(&work[WORK_PICTURE], EFFECT_PL, 11, plNo);
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
}

/* Moves the cursor to another character in the free mode, where they are in a column. */
void cPlayerSelect::select_PLF()
{
    int bit;
    s16 i;

    if (padRepeat & (SCE_PADLdown | SCE_PADLup)) {
        if (padRepeat & SCE_PADLdown) {
            CURSOR_NEXT(SCE_PADLdown, WORK_FREE_DOWN)
        } else if (padRepeat & SCE_PADLup) {
            CURSOR_BACK(SCE_PADLup, WORK_FREE_UP)
        }
        for (i = WORK_FREE_ICON; i < WORK_FREE_ICON + WORK_FREE_ICON_NUM; i++)
            work[i].action = SS_CHANGE;
        for (i = WORK_FREE_PL_NAME; i < WORK_FREE_PL_NAME + PLAYER_MAX; i++)
            work[i].action = SS_OFF;
        work[WORK_FREE_PL_NAME + plNo].action = SS_ON;
        SetupEffect(&work[WORK_FREE_PICTURE], EFFECT_PL, 11, plNo);
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
}

/* Moves the cursor to another stage. The stages are in five lines of four; the first two positions of the first line are empty. */
void cPlayerSelect::select_STAGE()
{
    if (clearStageNum >= 2) {
        switch (PickupPadData()) {
        case SCE_PADLup:
            stageCursor -= 4;
            if (stageCursor < 0)
                stageCursor += CURSOR_STAGE_MAX;
            switch (stageCursor) {
            case 0: /* these two positions of the first line are empty: on to the last line */
            case 1:
                stageCursor += 16;
                break;
            }
            break;
        case SCE_PADLdown:
            stageCursor += 4;
            if (stageCursor >= CURSOR_STAGE_MAX)
                stageCursor -= CURSOR_STAGE_MAX;
            switch (stageCursor) {
            case 0: /* on to the second line */
            case 1:
                stageCursor += 4;
                break;
            }
            break;
        case SCE_PADLleft:
            stageCursor--;
            switch (stageCursor) { /* past the left end of a line: to its right end */
            case 1:
                stageCursor = 3;
                break;
            case 3:
                stageCursor = 7;
                break;
            case 7:
                stageCursor = 11;
                break;
            case 11:
                stageCursor = 15;
                break;
            case 15:
                stageCursor = 19;
                break;
            }
            break;
        case SCE_PADLright:
            stageCursor++;
            switch (stageCursor) { /* past the right end of a line: to its left end */
            case 4:
                stageCursor = 2;
                break;
            case 8:
                stageCursor = 4;
                break;
            case 12:
                stageCursor = 8;
                break;
            case 16:
                stageCursor = 12;
                break;
            case 20:
                stageCursor = 16;
                break;
            }
            break;
        default:
            return;
        }
        stageNo = RealCursorNo[stageCursor];
        work[WORK_STAGE_CURSOR].request = 1;
        work[WORK_STAGE_LIGHT].request = 1;
        work[WORK_STAGE_NAME].action = SS_CHANGE;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
}

/* Moves the cursor on the answers. kind: the number of difficulties, or DIFF_PARTS_CONTINUE; num: the number of difficulties */
void cPlayerSelect::select_DIFFICULTY_sub(u8 kind, u8 num)
{
    int button = PickupPadData();

    switch (kind) {
    case 2:
    case 3:
    case 4:
        switch (button) {
        case SCE_PADLup:
            difficulty--;
            if (difficulty < 0)
                difficulty = Game.data.difficultyNum - 1;
            break;
        case SCE_PADLdown:
            difficulty++;
            if (difficulty >= Game.data.difficultyNum)
                difficulty = DIFFICULTY_EASY;
            break;
        default:
            return;
        }
        WORK_POS(WORK_DIFF_CURSOR, PS_YES_NO_CursorData[num - 1][difficulty]);
        break;
    case DIFF_PARTS_CONTINUE:
        switch (button) {
        case SCE_PADLup:
        case SCE_PADLdown:
            yesNo ^= 1;
            WORK_POS(WORK_DIFF_CURSOR, PS_YES_NO_CursorData[0][yesNo]);
            break;
        default:
            return;
        }
        break;
    }
    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
}

void cPlayerSelect::select_DIFFICULTY_F_sub()
{
    switch (PickupPadData()) {
    case SCE_PADLup:
        difficulty--;
        if (difficulty < 0)
            difficulty = Game.data.difficultyNum - 1;
        break;
    case SCE_PADLdown:
        difficulty++;
        if (difficulty >= Game.data.difficultyNum)
            difficulty = DIFFICULTY_EASY;
        break;
    default:
        return;
    }
    SetupDiffCursor1stPos(difficulty);
    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
}

/* Returns the arrow button of this frame, only one of them. */
int cPlayerSelect::PickupPadData()
{
    if (padRepeat & SCE_PADLup)
        return SCE_PADLup;
    if (padRepeat & SCE_PADLdown)
        return SCE_PADLdown;
    if (padRepeat & SCE_PADLleft)
        return SCE_PADLleft;
    if (padRepeat & SCE_PADLright)
        return SCE_PADLright;
    /* without an arrow button there is no return */
}

/* Moves the parts in the list and makes the list of the parts for the next frame. */
void cPlayerSelect::move_ss_work()
{
    VEC xywh;
    SSWk *wk;
    u8 no;

    SetupPlusParameter();
    orderNextPos = orderNext;
    for (no = 0; no < WORK_MAX; no++) {
        orderNow[no] = orderNext[no];
        orderNext[no] = ORDER_NONE;
    }
    orderNowPos = orderNow;
    for (;;) {
        no = *orderNowPos;
        if (no == ORDER_NONE)
            return;
        wk = &work[no];
        ss_w_transcation(wk);
        switch (wk->polyKind) {
        default:
            ss_w_get_XYWH(wk, xywh);
            xywh[0] = wk->pos.x + bg[wk->bgNo].x;
            xywh[1] = wk->pos.y + bg[wk->bgNo].y;
            xywh[2] = wk->w;
            xywh[3] = wk->h;
            ss_w_set_XYWH(wk, xywh);
            break;
        case SS_POLY_MSG:
        case SS_POLY_MSG_2:
        case SS_POLY_MSG_3:
            break;
        }
        if (wk->use == 1) {
            *orderNextPos = no;
            orderNextPos++;
        }
        orderNowPos++;
    }
}

void cPlayerSelect::ss_w_setup_init_data(SS_W_DATA *data)
{
    u16 num[100];
    int k;
    s16 i;

    for (k = 0; k < 100; k++)
        num[k] = 0;
    for (k = 0; k < WORK_MAX; k++)
        orderNext[k] = ORDER_NONE;
    orderNextPos = orderNext;
    i = 0;
    while (1) {
        if (data[i].polyKind == SS_POLY_END)
            return;
        work[i].no = i;
        work[i].use = 1;
        work[i].polyKind = data[i].polyKind;
        work[i].type = data[i].type;
        work[i].kind = data[i].kind;
        work[i].timer = data[i].timer;
        work[i].polyNo = num[data[i].polyKind];
        work[i].dataNo = data[i].dataNo;
        *orderNextPos = i;
        orderNextPos++;
        workNum++;
        num[data[i].polyKind]++;
        i++;
    }
}

void cPlayerSelect::ss_w_transcation(SSWk *wk)
{
    switch (wk->type) {
    case 0:
        ss_w_prog_type00(wk);
        break;
    case 1:
        ss_w_prog_type01(wk);
        break;
    case 2:
        ss_w_prog_type02(wk);
        break;
    case 3:
        ss_w_prog_type03(wk);
        break;
    case 4:
        ss_w_prog_type04(wk);
        break;
    case 5:
        ss_w_prog_type05(wk);
        break;
    case 6:
        ss_w_prog_type06(wk);
        break;
    case 7:
        ss_w_prog_type07(wk);
        break;
    case 8:
        ss_w_prog_type08(wk);
        break;
    case 9:
        ss_w_prog_type09(wk);
        break;
    case 10:
        ss_w_prog_type10(wk);
        break;
    case 50:
        ss_w_prog_type50(wk);
        break;
    case 51:
        ss_w_prog_type51(wk);
        break;
    }
}

void cPlayerSelect::ss_w_SetCenter(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    }
}

void cPlayerSelect::ss_w_get_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->GetUV(uv);
        break;
    }
}

void cPlayerSelect::ss_w_set_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetUV(uv);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetUV(uv);
        break;
    }
}

void cPlayerSelect::ss_w_get_XYWH(SSWk *wk, VEC &xywh)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    }
}

void cPlayerSelect::ss_w_set_XYWH(SSWk *wk, VEC &xywh)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        break;
    }
}

void cPlayerSelect::ss_w_DrawOff(u8 polyKind, u16 polyNo)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[polyNo]->DrawOff();
        break;
    case SS_POLY_4FT:
        poly4FT[polyNo]->DrawOff();
        break;
    case SS_POLY_4G:
        poly4G[polyNo]->DrawOff();
        break;
    case SS_POLY_4GT:
        poly4GT[polyNo]->DrawOff();
        break;
    }
}

void cPlayerSelect::ss_w_DrawOn(u8 polyKind, u16 polyNo)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[polyNo]->DrawOn();
        break;
    case SS_POLY_4FT:
        poly4FT[polyNo]->DrawOn();
        break;
    case SS_POLY_4G:
        poly4G[polyNo]->DrawOn();
        break;
    case SS_POLY_4GT:
        poly4GT[polyNo]->DrawOn();
        break;
    }
}

void cPlayerSelect::ss_w_update(u8 polyKind, u16 polyNo)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[polyNo]->update();
        break;
    case SS_POLY_4FT:
        poly4FT[polyNo]->update();
        break;
    case SS_POLY_4G:
        poly4G[polyNo]->update();
        break;
    case SS_POLY_4GT:
        poly4GT[polyNo]->update();
        break;
    }
}

void cPlayerSelect::ss_w_Poly(cLoadID &loadId, SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    }
}

void cPlayerSelect::ss_w_SetTex(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetTexManager(&texManager);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetTexManager(&texManager);
        break;
    }
}

/* Moves a part towards its target. Returns 0 when it is there. */
int cPlayerSelect::move_XY(SSWk *wk)
{
    u8 rest = 2;

    wk->pos.x += wk->speed.x;
    wk->pos.y += wk->speed.y;
    wk->speed.x += wk->add.x;
    wk->speed.y += wk->add.y;
    if (wk->speed.x > 0.0f) {
        if (wk->pos.x >= wk->targetX) {
            wk->pos.x = wk->targetX;
            rest--;
        }
    } else {
        if (wk->pos.x <= wk->targetX) {
            wk->pos.x = wk->targetX;
            rest--;
        }
    }
    if (wk->speed.y > 0.0f) {
        if (wk->pos.y >= wk->targetY) {
            wk->pos.y = wk->targetY;
            rest--;
        }
    } else {
        if (wk->targetY >= wk->pos.y) {
            wk->pos.y = wk->targetY;
            rest--;
        }
    }
    ss_w_update(wk->polyKind, wk->polyNo);
    return rest;
}

/* The same for the size. */
int cPlayerSelect::move_widthXY(SSWk *wk)
{
    u8 rest = 2;

    if (wk->targetW == wk->w) {
        rest--;
    } else {
        wk->w += wk->speedW;
        if (wk->speedW > 0.0f) {
            if (wk->w >= wk->targetW)
                wk->w = wk->targetW;
        } else {
            if (wk->w <= wk->targetW)
                wk->w = wk->targetW;
        }
    }
    if (wk->targetH == wk->h) {
        rest--;
    } else {
        wk->h += wk->speedH;
        if (wk->speedH > 0.0f) {
            if (wk->h >= wk->targetH)
                wk->h = wk->targetH;
        } else {
            if (wk->h <= wk->targetH)
                wk->h = wk->targetH;
        }
    }
    wk->speedW += wk->addW;
    wk->speedH += wk->addH;
    return rest;
}

/* A part that appears after its timer and stays. */
void cPlayerSelect::ss_w_prog_type00(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        wk->timer--;
        if (wk->timer < 0) {
            wk->step++;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* A part that is shown and hidden; with KIND_SHORT it is visible only for a moment. */
void cPlayerSelect::ss_w_prog_type01(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_ON)
            wk->step = SS_STEP_ON;
        break;
    case SS_STEP_ON:
        if (wk->kind == KIND_SHORT) {
            wk->timer--;
            if (wk->timer <= 0)
                wk->action = SS_OFF;
        }
        if (wk->action == SS_ON) {
            if (wk->disp == 0) {
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
        } else {
            if (wk->disp == 1) {
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
        }
        break;
    }
}

/* The small image of a character; kind: the distance from the cursor in the row, 0xFF = the one before the cursor.
   All are dark except the one under the cursor; a character that cannot be chosen yet is invisible. */
void cPlayerSelect::ss_w_prog_type02(SSWk *wk)
{
    static int texNo;
    static int texTop;
    static int texOld[2]; /* not used */
    VEC rgba;

    switch (wk->step) {
    case SS_STEP_ON:
        if (wk->action != SS_CHANGE)
            break;
        /* fall through */
    case SS_STEP_OFF:
        wk->step = SS_STEP_ON;
        wk->action = SS_ON;
        texNo = wk->kind;
        if (wk->kind == 0xFF) {
            if (cursor == 0)
                texNo = Game.ConvertPLID(CURSOR_MAX - 1);
            else
                texNo = Game.ConvertPLID(cursor - 1);
        } else {
            s16 no = cursor + wk->kind;
            if (no >= CURSOR_MAX)
                no -= CURSOR_MAX;
            texNo = Game.ConvertPLID(no);
        }
        if (wk->kind != 0) {
            int bit = 1;
            bit <<= Game.ConvertPLID2(texNo);
            if (!(Game.data.usablePlayer & bit))
                FadeOut_Alpha(wk, 0.0f);
            else
                SetupDark(wk, 0.6f);
        } else {
            SetupDark(wk, 1.0f);
        }
        if (Game.gameMode == cGame::GAME_MODE_STORY)
            texTop = TEX_ICON;
        else
            texTop = TEX_FREE_ICON;
        texNo += texTop;
        poly4FT[wk->polyNo]->SetVramInfo(texNo);
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    }
}

/* Sets the brightness of an image, 1.0f = full. */
void cPlayerSelect::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

#define CURSOR_EFFECT_START(wk) \
    data = cursor_effect_data; \
    wk->speedW = *data++; \
    wk->speedH = *data++; \
    wk->addW = *data++; \
    wk->addH = *data++; \
    wk->targetW = *data++; \
    wk->targetH = *data++; \
    wk->w = *data++; \
    wk->h = *data

/* A copy of the cursor that grows out of it and gets brighter, again and again. */
void cPlayerSelect::ss_w_prog_type03(SSWk *wk)
{
    VEC uv;   /* not used */
    VEC xywh; /* not used */
    VEC rgba;
    f32 *data;
    s16 i;

    switch (wk->step) {
    case SS_LIGHT_OFF:
        if (wk->action == SS_OFF)
            return;
        wk->step = SS_LIGHT_APPEAR;
        CURSOR_EFFECT_START(wk);
        break;
    case SS_LIGHT_APPEAR:
        wk->disp = 1;
        wk->step = SS_LIGHT_GROW;
        wk->pos = work[WORK_STAGE_CURSOR].pos;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    case SS_LIGHT_GROW:
        if (wk->action == SS_OFF) {
            wk->step = SS_LIGHT_OFF;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
            return;
        }
        wk->pos = work[WORK_STAGE_CURSOR].pos;
        poly4FT[wk->polyNo]->GetRgba(rgba);
        for (i = 0; i < 3; i++)
            rgba[i] += cursor_effect_data2[0];
        for (i = 0; i < 3; i++) {
            if (rgba[i] > 128.0f)
                rgba[i] = 0.0f;
        }
        poly4FT[wk->polyNo]->SetRgba(rgba);
        break;
    }
    if (move_widthXY(wk) == 0) {
        CURSOR_EFFECT_START(wk);
        poly4FT[wk->polyNo]->GetRgba(rgba);
        for (i = 0; i < 3; i++)
            rgba[i] = 0.0f;
        poly4FT[wk->polyNo]->SetRgba(rgba);
    }
}

void cPlayerSelect::ss_w_prog_type04(SSWk *)
{
}

/* A part that fades out and in all the time: the cursor on the answers. */
void cPlayerSelect::ss_w_prog_type05(SSWk *wk)
{
    if (wk->request == 1) {
        if (wk->action == SS_OFF)
            wk->step = SS_STEP_ON;
    }
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->request != 0 && wk->action != SS_OFF) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->step++;
                if (wk->action != SS_FADE_IN)
                    FadeOut_Alpha(wk, 128.0f);
            }
        }
        break;
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_CHANGE:
            wk->action = SS_OFF;
            wk->timer = 0;
            wk->step = SS_STEP_FADE_OUT;
            wk->alphaSpeed = 1.6f;
            wk->alphaMax = 32.0f;
            wk->alpha = 128.0f;
            FadeOut_Alpha(wk, 128.0f);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->timer = 0;
            wk->disp = 1;
            wk->action = SS_ON;
            wk->step = SS_STEP_FADE_IN;
            wk->alpha = 32.0f;
            wk->alphaSpeed = 1.6f;
            wk->alphaMax = 128.0f;
            FadeOut_Alpha(wk, 128.0f);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_ON:
            if (wk->disp == 0) {
                wk->disp = 1;
                FadeOut_Alpha(wk, 128.0f);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                if (wk->kind == SS_KIND_SOUND)
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            }
            break;
        case SS_OFF:
            if (wk->disp == 1) {
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        }
        break;
    case SS_STEP_FADE_OUT:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->alpha -= wk->alphaSpeed;
            wk->timer = 1;
            if (wk->alpha <= wk->alphaMax) {
                wk->step = SS_STEP_FADE_IN;
                wk->alpha = wk->alphaMax;
                FadeOut_Alpha(wk, wk->alpha);
                wk->alphaMax = 128.0f;
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    case SS_STEP_FADE_IN:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->alpha += wk->alphaSpeed;
            wk->timer = 1;
            if (wk->alpha >= wk->alphaMax) {
                wk->step = SS_STEP_FADE_OUT;
                wk->alpha = wk->alphaMax;
                FadeOut_Alpha(wk, wk->alpha);
                wk->alphaMax = 32.0f;
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    }
}

/* Sets only the alpha of an image. */
void cPlayerSelect::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* The image of a stage; kind: its STAGE_PLACE. It is visible only after the stage was cleared, and brightest under the cursor. */
void cPlayerSelect::ss_w_prog_type06(SSWk *wk)
{
    VEC rgba;
    u32 bit;
    s16 i;

    switch (wk->step) {
    case SS_STEP_OFF:
        wk->step++;
        wk->disp = 1;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        /* fall through */
    case SS_STEP_ON:
        if (wk->kind != stageNo) {
            bit = 1 << wk->kind;
            if (!(clearStage & bit)) {
                for (i = 0; i < 3; i++)
                    rgba[i] = kari_type06_data[1] * 127.0f;
                rgba[3] = 0.0f;
            } else {
                for (i = 0; i < 3; i++)
                    rgba[i] = kari_type06_data[0] * 127.0f;
                rgba[3] = 127.0f;
            }
        } else {
            bit = 1 << wk->kind;
            if (!(clearStage & bit)) {
                for (i = 0; i < 3; i++)
                    rgba[i] = kari_type06_data[1] * 127.0f;
                rgba[3] = 0.0f;
            } else {
                for (i = 0; i < 4; i++)
                    rgba[i] = 127.0f;
            }
        }
        break;
    }
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* Shows the part of the texture that PS_StageBossData gives. */
#define STAGE_BOSS_UV(wk, no) \
    ss_w_get_UV(wk, uv); \
    h = uv[3] - uv[1]; \
    w = uv[2] - uv[0]; \
    column = PS_StageBossData[no][0]; \
    row = PS_StageBossData[no][1]; \
    uv[0] = column * w; \
    uv[1] = row * h; \
    uv[2] = uv[0] + w; \
    uv[3] = uv[1] + h; \
    ss_w_set_UV(wk, uv); \
    ss_w_update(wk->polyKind, wk->polyNo); \
    ss_w_DrawOn(wk->polyKind, wk->polyNo)

/* The lord of the stage under the cursor; kind 1: the text while the character is chosen. */
void cPlayerSelect::ss_w_prog_type07(SSWk *wk)
{
    VEC uv;
    f32 w;
    f32 h;
    u8 column;
    u8 row;
    s8 no;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            wk->disp = 1;
            if (wk->kind == 1) {
                wk->step = BOSS_NONE;
                STAGE_BOSS_UV(wk, STAGE_BOSS_NONE);
            } else {
                wk->step = BOSS_OF_STAGE;
            }
        }
        break;
    case BOSS_OF_STAGE:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->subStep = 0;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        } else {
            int bit = 1 << stageNo;
            if (isAllStage == 0 && (clearStage & ~FreeModeMaskStageData[plNo] & bit))
                no = STAGE_BOSS_HOMELAND;
            else if (!(clearStage & bit))
                no = STAGE_BOSS_UNKNOWN;
            else if (stageNo == PLACE_DEFENCE)
                no = PLACE_DEFENCE; /* the same as stageNo */
            else
                no = stageNo;
            STAGE_BOSS_UV(wk, no);
        }
        break;
    case BOSS_NONE:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* A part that moves away on request and then jumps back to its position. No part has this type. */
void cPlayerSelect::ss_w_prog_type08(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            wk->timer--;
            if (wk->timer < 0) {
                wk->disp = 1;
                wk->step++;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
        }
        break;
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_ON:
            break;
        case SS_OFF:
            wk->timer--;
            if (wk->timer < 0) {
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        case SS_CHANGE:
            wk->timer--;
            if (wk->timer < 0) {
                wk->step++;
                wk->targetX = ps_type08_speed_data[wk->kind].targetX;
                wk->targetY = ps_type08_speed_data[wk->kind].targetY;
                wk->speed.x = ps_type08_speed_data[wk->kind].speedX;
                wk->speed.y = ps_type08_speed_data[wk->kind].speedY;
                wk->add.x = ps_type08_speed_data[wk->kind].addX;
                wk->add.y = ps_type08_speed_data[wk->kind].addY;
                /* the old position */
                wk->speedW = wk->pos.x;
                wk->speedH = wk->pos.y;
            }
            break;
        }
        break;
    case SS_STEP_MOVE:
        if (move_XY(wk) == 0) {
            wk->step = SS_STEP_ON;
            wk->action = SS_ON;
            wk->pos.x = wk->speedW;
            wk->pos.y = wk->speedH;
        }
        break;
    }
}

/* The cursor on the stages. */
void cPlayerSelect::ss_w_prog_type09(SSWk *wk)
{
    VEC xywh;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            wk->step++;
            wk->disp = 1;
            wk->pos.x = PS_CursorPosData[stageNo][0];
            wk->pos.y = PS_CursorPosData[stageNo][1];
        }
        break;
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        } else {
            wk->pos.x = PS_CursorPosData[stageNo][0];
            wk->pos.y = PS_CursorPosData[stageNo][1];
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* The name of the stage under the cursor. */
void cPlayerSelect::ss_w_prog_type10(SSWk *wk)
{
    VEC xywh;
    s8 no;

    switch (wk->step) {
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
            break;
        }
        if (wk->action != SS_CHANGE)
            break;
        /* fall through */
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            wk->step = SS_STEP_ON;
            wk->action = SS_ON;
            int bit = 1 << stageNo;
            if (!(clearStage & bit))
                no = STAGE_NAME_UNKNOWN;
            else if (stageNo == PLACE_DEFENCE)
                no = STAGE_NAME_DEFENCE;
            else
                no = stageNo;
            poly4FT[wk->polyNo]->SetVramInfo(no + TEX_STAGE_NAME);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* A text: the difficulty (kind 0) or the army of the character (kind 1). */
void cPlayerSelect::ss_w_prog_type50(SSWk *wk)
{
    SSLetterData *data = &ps_letter_pos_data[wk->kind];

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->disp = 1;
                wk->step++;
            }
        }
        break;
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
        } else {
            switch (wk->kind) {
            case 0: /* the difficulty of the character's war */
                if (Game.save.player[plNo].difficulty[Game.mode] == DIFFICULTY_NONE || Game.isWarResetUnsaved[Game.selectPlayerNo] == 1)
                    wk->dataNo = MSG_DIFFICULTY_NONE;
                else
                    wk->dataNo = Game.data.player[plNo].difficulty[Game.mode] + MSG_DIFFICULTY;
                break;
            case 1: /* the army of the character */
                wk->dataNo = plNo;
                break;
            }
            VEC rgba;
            rgba = ps_letter_color_data[data->color];
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1],
                                 data->scaleX, data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
        }
        break;
    }
}

/* A number of the character, see NUMBER_KIND. */
void cPlayerSelect::ss_w_prog_type51(SSWk *wk)
{
    SSNumberData *data;
    int value;
    u8 level = Game.data.player[plNo].level;

    if (plNo != plNoOld)
        countryNum = Game.data.player[plNo].countryNum;
    if (Game.gameMode == cGame::GAME_MODE_FREE) {
        if (Game.freeLevel[plNo] != FREE_LEVEL_STORY)
            level = Game.freeLevel[plNo];
    }
    wk->number.initFrame();
    data = &ps_numerical_pos_data[wk->kind];
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        wk->timer--;
        if (wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        if (wk->kind == NUMBER_COUNTRY)
            countryNum = Game.data.player[plNo].countryNum;
        if (Game.gameMode == cGame::GAME_MODE_FREE)
            wk->number.init(&texManager, TEX_FREE_NUMBER, data->polyNum, 12, 16, 0, NULL, NUM_TEX_10);
        else
            wk->number.init(&texManager, TEX_NUMBER, data->polyNum, 12, 16, 0, NULL, NUM_TEX_10);
            /* fall through */
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            wk->number.drawOff();
            wk->number.release();
        } else {
            switch (wk->kind) {
            case NUMBER_LEVEL:
            case NUMBER_FREE_LEVEL:
                value = level + 1;
                break;
            case NUMBER_COMBO:
                value = Game.levelData[plNo][level].comboStockMax;
                value++;
                break;
            case NUMBER_LIFE:
                value = Game.levelData[plNo][level].param.life;
                value += Game.plusTotal.life;
                break;
            case NUMBER_ATTACK:
                value = Game.levelData[plNo][level].param.attack;
                value += Game.plusTotal.attack;
                break;
            case NUMBER_DEFENCE:
                value = Game.levelData[plNo][level].param.defence;
                value += Game.plusTotal.defence;
                break;
            case NUMBER_COUNTRY:
                value = countryNum;
                break;
            case NUMBER_COUNTRY_MAX:
                value = COUNTRY_MAX;
                break;
            }
            VEC rgba;
            rgba = ps_letter_color_data[data->color];
            wk->number.drawInt(value, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX,
                               data->scaleY, rgba, data->pri, data->isRight, data->digits, data->center, NULL, 0);
        }
        break;
    }
}

/* Replaces a texture and builds the part again. Nothing calls it. */
int cPlayerSelect::Substitution_Tex(u8 no, u32 fileNo, u32 newFileNo)
{
    SSWk *wk = &work[no];

    if (!wk->use)
        return 0;
    loadId.loadReplaceTexture(fileNo, newFileNo, &texManager);
    ss_w_SetTex(wk);
    ss_w_Poly(loadId, wk);
    ss_w_update(wk->polyKind, wk->polyNo);
    return 1;
}

/* The left stick counts as the arrow buttons; a held button repeats. */
void cPlayerSelect::ss_auto_repeat()
{
    u32 on = 0;
    u32 stick = 0;

    pad = Sys.pad[PAD_1];
    if (Sys.pad[PAD_1].leftY > SS_STICK_MIN) {
        stick = SCE_PADLup;
        on = SCE_PADLup;
    } else if (Sys.pad[PAD_1].leftY < -SS_STICK_MIN) {
        stick = SCE_PADLdown;
        on = SCE_PADLdown;
    }
    if (Sys.pad[PAD_1].leftX > SS_STICK_MIN) {
        stick = SCE_PADLright;
        on = SCE_PADLright;
    } else if (Sys.pad[PAD_1].leftX < -SS_STICK_MIN) {
        stick = SCE_PADLleft;
        on = SCE_PADLleft;
    }
    on |= pad.on & SS_PAD_ARROWS;
    if (!(on & SS_PAD_ARROWS)) {
        padRepeatTimer = 0;
        padRepeat = pad.trg;
        padRepeatStep = SS_REPEAT_START;
    } else {
        switch (padRepeatStep) {
        case SS_REPEAT_START:
            padRepeatStep++;
            padRepeatTimer = SS_REPEAT_FIRST;
            padRepeat = on;
            break;
        case SS_REPEAT_RUN:
            padRepeatTimer--;
            if (padRepeatTimer <= 0) {
                padRepeatTimer = SS_REPEAT_NEXT;
                padRepeat = stick;
                padRepeat |= pad.on;
            } else {
                padRepeat = pad.trg;
            }
            break;
        }
    }
}

/* Returns how many stages have been cleared; PLACE_DEFENCE is not counted. */
int cPlayerSelect::Reserch_ClearStageNum()
{
    s16 num = 0;
    u32 bit = 1;

    for (s16 i = 0; i < PLACE_DEFENCE; i++) {
        if (stageMask & bit)
            num++;
        bit <<= 1;
    }
    return num;
}

/* Returns the strength of the enemies in the free mode, as a number of battles already fought. */
int cPlayerSelect::Setup_BattleCounter(s8 difficulty)
{
    if (Game.gameMode == cGame::GAME_MODE_STORY)
        return 0;
    return BattleCounterData[difficulty];
}

/* Shows the question for the difficulty. kind: the number of difficulties, or DIFF_PARTS_CONTINUE; then a counter for the parts */
void cPlayerSelect::SetupDiffParts(u8 kind)
{
    work[WORK_DIFF_CURSOR].action = SS_FADE_IN;
    work[WORK_DIFF_BACK].request = 1;
    work[WORK_DIFF_BACK].action = SS_ON;
    work[WORK_DIFF_BACK].timer = 0;
    work[WORK_DIFF_CURSOR].request = 1;
    work[WORK_DIFF_CURSOR].timer = 0;
    switch (kind) {
    case 2:
        WORK_ON(WORK_DIFF_BOARD_2);
        for (kind = 0; kind < 3; kind++) {
            WORK_ON(WORK_DIFF_2 + kind);
        }
        WORK_POS(WORK_DIFF_CURSOR, PS_YES_NO_CursorData[1][difficulty]);
        break;
    case 3:
        WORK_ON(WORK_DIFF_BOARD_3);
        for (kind = 0; kind < 4; kind++) {
            WORK_ON(WORK_DIFF_3 + kind);
            WORK_POS(WORK_DIFF_3 + kind, DiffPartsPosData[kind]);
        }
        WORK_POS(WORK_DIFF_CURSOR, PS_YES_NO_CursorData[2][difficulty]);
        break;
    case 4:
        WORK_ON(WORK_DIFF_BOARD_3);
        WORK_ON(WORK_DIFF_BOARD_4);
        for (kind = 0; kind < 5; kind++) {
            WORK_ON(WORK_DIFF_3 + kind);
        }
        WORK_POS(WORK_DIFF_CURSOR, PS_YES_NO_CursorData[3][difficulty]);
        break;
    case DIFF_PARTS_CONTINUE:
        WORK_ON(WORK_DIFF_BOARD_2);
        WORK_ON(WORK_CONTINUE);
        WORK_ON(WORK_NEW_GAME);
        WORK_POS(WORK_DIFF_CURSOR, PS_YES_NO_CursorData[0][yesNo]);
        break;
    }
}

/* Shows the question for the difficulty in the free mode. kind: the number of difficulties, then a counter for the parts */
void cPlayerSelect::SetupDiffParts_F(u8 kind)
{
    WORK_ON(WORK_DIFF_F_BACK);
    work[WORK_DIFF_F_CURSOR].request = 1;
    work[WORK_DIFF_F_CURSOR].action = SS_FADE_IN;
    work[WORK_DIFF_F_CURSOR].timer = 0;
    disp_whole = 0;
    switch (kind) {
    case 2:
        for (kind = 0; kind < 4; kind++) {
            WORK_ON(WORK_DIFF_F_2 + kind);
        }
        break;
    case 3:
        for (kind = 0; kind < 5; kind++) {
            WORK_ON(WORK_DIFF_F_3 + kind);
            WORK_POS(WORK_DIFF_F_3 + kind, DiffPartsFPosData[kind]);
        }
        break;
    case 4:
        for (kind = 0; kind < 6; kind++) {
            WORK_ON(WORK_DIFF_F_3 + kind);
        }
        break;
    }
    SetupDiffCursor1stPos(difficulty);
}

/* Puts the cursor on a difficulty, at the start and after each move. Only the free mode calls it. */
void cPlayerSelect::SetupDiffCursor1stPos(u8 no)
{
    u8 kind;

    kind = Game.data.difficultyNum;
    kind -= 2;
    if (Game.gameMode == cGame::GAME_MODE_STORY) {
        WORK_POS(WORK_DIFF_CURSOR, PS_Dcursor_PosData[kind][no]);
    } else {
        WORK_POS(WORK_DIFF_F_CURSOR, PSF_Dcursor_PosData[kind][no]);
    }
}

/* Loads the large images of all characters one after the other, starting with the one before the chosen character,
   and draws the image of the character under the cursor once it is loaded. */
void cPlayerSelect::ControlAsyncLoad()
{
    enum
    {
        STEP_START = 0,
        STEP_REQUEST = 1,
        STEP_LOAD = 2,
        STEP_ALL = 3,
        TEX_TOP = 4,
        PRIORITY = 9
    };
    SSWk *wk;
    SSWk *load;

    grIdStrManager->InitFrame();
    load = &loadWk;
    wk = &work[WORK_PICTURE];
    if (Game.gameMode == cGame::GAME_MODE_FREE)
        wk = &work[WORK_FREE_PICTURE];
    dispPlNo = plNo;
    switch (load->step) {
    case STEP_START:
        load->subStep = 0;
        load->request = 0;
        loadNum = 0;
        if (Game.gameMode == cGame::GAME_MODE_FREE)
            loadNo = Game.playerId[1];
        else
            loadNo = Game.playerId[0];
        loadNo--;
        if (loadNo < 0)
            loadNo = 0;
        loadCount = 0;
        for (s16 i = 0; i < 23; i++)
            complete_whole[i] = 0;
        asyncLoad.init();
        /* fall through */
    case STEP_REQUEST:
        load->step = STEP_LOAD;
        asyncLoad.registTexture(PS_load_tex_data[loadNo].fileNo, PS_load_tex_data[loadNo].texNo, PRIORITY);
        break;
    case STEP_LOAD:
        asyncLoad.loading();
        if (asyncLoad.isLoadEnd(PS_load_tex_data[loadNo].texNo) == 1) {
            complete_whole[PS_load_tex_data[loadNo].plNo] = 1;
            loadNo++;
            loadNum++;
            if (loadNo >= LOAD_MAX)
                loadNo = 0;
            loadCount++;
            if (loadCount >= LOAD_MAX)
                load->step = STEP_ALL;
            else
                load->step = STEP_REQUEST;
        }
        break;
    }
    if (load->subStep == 0 && disp_whole && complete_whole[dispPlNo]) {
        PolyData poly = loadId.getPolyDataID(wk->dataNo)->poly;
        asyncLoad.RegistPoly(dispPlNo + TEX_TOP, &poly);
    }
    if (load->step != STEP_ALL)
        Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
}

void cPlayerSelect::BG_Control()
{
}

/* The fade of the whole screen: from black at the start, to black at the end together with the music. */
void cPlayerSelect::BlackOut()
{
    f32 pos[4][4];

    switch (blackOut.step) {
    case SSBlackOut::STEP_NONE:
        return;
    case SSBlackOut::STEP_INIT:
        blackOut.step = SSBlackOut::STEP_FADE;
        if (blackOut.kind == SSBlackOut::KIND_DARK) {
            blackOut.timer = 0;
            blackOut.alpha = 0;
            blackOut.speed = 16;
            if (Adx.getChannelByPurpose(cADX::PURPOSE_BGM) != cADX::CHANNEL_NONE) {
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, SSBlackOut::MUSIC_FADE_TIME, -1.0f);
                blackOut.musicTimer = SSBlackOut::MUSIC_TIME;
            }
            if (isStopEvent) {
                if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) != cADX::CHANNEL_NONE) {
                    Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_EVENT), cADX::FADE_OUT, SSBlackOut::MUSIC_FADE_TIME, -1.0f);
                    blackOut.musicTimer = SSBlackOut::MUSIC_TIME;
                }
            }
        } else {
            blackOut.timer = 0;
            blackOut.alpha = SSBlackOut::ALPHA_MAX;
            blackOut.speed = -4;
        }
        break;
    case SSBlackOut::STEP_FADE:
        blackOut.musicTimer--;
        switch (blackOut.kind) {
        case SSBlackOut::KIND_DARK:
            blackOut.timer--;
            if (blackOut.timer <= 0) {
                blackOut.timer = 1;
                blackOut.alpha += blackOut.speed;
                if (blackOut.alpha >= SSBlackOut::ALPHA_MAX) {
                    blackOut.timer = 15;
                    blackOut.alpha = SSBlackOut::ALPHA_MAX;
                    blackOut.step++;
                }
            }
            break;
        case SSBlackOut::KIND_BRIGHT:
            if (blackOut.state == SSBlackOut::STATE_START) {
                blackOut.timer--;
                if (blackOut.timer <= 0) {
                    blackOut.timer = 1;
                    blackOut.alpha += blackOut.speed;
                    if (blackOut.alpha <= 0) {
                        blackOut.state = SSBlackOut::STATE_WAIT;
                        blackOut.timer = 0;
                        blackOut.alpha = 0;
                        blackOut.step++;
                    }
                }
            }
            break;
        }
        break;
    case SSBlackOut::STEP_WAIT:
        blackOut.musicTimer--;
        blackOut.timer--;
        if (blackOut.timer <= 0 && blackOut.musicTimer <= 0) {
            blackOut.step = BLACK_OUT_END;
            blackOut.state = SSBlackOut::STATE_END;
        }
        break;
    case BLACK_OUT_END:
        break;
    }
    pos[0][0] = -10.0f;
    pos[0][1] = -10.0f;
    pos[0][2] = 65535.0f;
    pos[0][3] = 1.0f;
    pos[1][0] = 522.0f;
    pos[1][1] = -10.0f;
    pos[1][2] = 65535.0f;
    pos[1][3] = 1.0f;
    pos[2][0] = -10.0f;
    pos[2][1] = 234.0f;
    pos[2][2] = 65535.0f;
    pos[2][3] = 1.0f;
    pos[3][0] = 522.0f;
    pos[3][1] = 234.0f;
    pos[3][2] = 65535.0f;
    pos[3][3] = 1.0f;
    Draw_Poly_2d(pos, blackOut.alpha << 24);
}

/* Plays an effect on the large image of a character. */
void cPlayerSelect::SetupEffect(SSWk *wk, u32 no, s8 priority, u8)
{
    VEC pos;
    f32 add[2];

    if (Game.gameMode == cGame::GAME_MODE_FREE) {
        add[0] = plf_eff_correct_data[0][0];
        add[1] = plf_eff_correct_data[0][1];
    } else {
        add[0] = pl_eff_correct_data[0][0];
        add[1] = pl_eff_correct_data[0][1];
    }
    pos[0] = wk->pos.x + add[0];
    pos[1] = wk->pos.y + add[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    playEffectID(no, pos, priority, 0);
}

/* Resets the data of the character for a new war. */
void cPlayerSelect::RenewalPLDataPS()
{
    SELECT_PLAYER.battleNum[Game.mode] = 0;
    SELECT_PLAYER.battleCounter[Game.mode] = 0;
    SELECT_PLAYER.extraStage = STAGE_NONE;
    SELECT_PLAYER.countryNum = FirstCountryNum[Game.selectPlayerNo];
    Game.init_country_status(Game.selectPlayerNo);
    Game.init_general_status(Game.selectPlayerNo);
    SELECT_PLAYER.progressNo = CPUProgressData[plNo][Rnd() & 3];
}

/* The character takes the level and the experience of the free mode into the battle. */
void cPlayerSelect::RenewalPLDataPSF()
{
    if (Game.freeLevel[plNo] != FREE_LEVEL_STORY) {
        SELECT_PLAYER.level = Game.freeLevel[plNo];
        SELECT_PLAYER.exp = Game.freeExp[plNo];
    }
}

/* Draws the lot for the extra difficulty, which decides the real one. */
void cPlayerSelect::SetupOmikujiType()
{
    if (SELECT_PLAYER.difficulty[Game.mode] == DIFFICULTY_EXTRA) {
        int rnd = Rnd();
        for (s16 i = 0; i < 7; i++) {
            if ((u16)rnd < TresureITEMOmikujiData[i][0]) {
                Game.omikujiType = TresureITEMOmikujiData[i][1];
                break;
            }
        }
    } else {
        Game.omikujiType = OMIKUJI_NONE;
    }
    SELECT_PLAYER.difficultyExtra[Game.mode] = OmikujiDiffData[Game.omikujiType];
}

/* Puts the cursor on the first cleared stage. */
void cPlayerSelect::Setup1stStageCursor(u32 mask)
{
    u32 bit = 1;

    if (clearStageNum == 0) {
        stageNo = 0;
        stageCursor = 3;
    } else {
        for (s16 i = 0; i < CURSOR_STAGE_MAX; i++) {
            if (mask & bit) {
                stageNo = i;
                stageCursor = InsideCursorNo[i];
                return;
            }
            bit <<= 1;
        }
    }
}

/* Sets the bars with weapon and items, only in the story mode. */
void cPlayerSelect::SetupPlusParameter()
{
    s16 i;

    if (Game.gameMode == cGame::GAME_MODE_STORY) {
        Game.SetupPlusParameterW(plNo, Game.data.player[plNo].wepNo);
        for (i = 0; i < PLUS_ITEM_MAX; i++)
            Game.SetupPlusParameterI(Game.data.player[plNo].item[i], Game.data.itemLevel[Game.data.player[plNo].item[i]], i);
        Game.SetupPlusParameter(plNo);
        for (i = 0; i < 3; i++)
            work[WORK_PLUS_GAUGE + i].w = (&Game.gaugeLife)[i];
    }
}

/* Returns 1 when the endings of all characters marked in SamePLData have been seen: then every character may fight in the homeland too. */
int cPlayerSelect::CheckSamePL()
{
    for (s16 i = 0; i < PLAYER_MAX; i++) {
        if (SamePLData[i] != 0) {
            if (!Game.CheckEndingData(i, ENDING_ANY))
                return 0;
        }
    }
    return 1;
}
