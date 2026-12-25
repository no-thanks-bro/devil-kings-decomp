/* The screen at the end of a story. The last territories become the player's on the map, the words "Total Conquest"
   appear, and a list shows the time and the defeated enemies of every battle. The movie of the ending, the staff roll
   and the memory card screen follow. */
#include "cObj.h"
#include "cMissionAccomplishment.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cEffSys.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdStrManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cMemoryCard.h"
#include "cMovie.h"
#include "cPlCtrl.h"
#include "cSndSE.h"
#include "cStageSelect.h"
#include "cVram.h"
#include "global.h"
#include "libpad.h"
#include "main_sub.h"
#include "pad.h"
#include "sub_draw.h"

/* The numbers of the files, sounds and effects */
enum
{
    FILE_MISSION_ID = 0x12F,
    TEX_FIGURE = 0x153,  /* one file per character for this and the next two */
    TEX_FACE = 0x297,    /* the face with the name beside the bar */
    TEX_NAME = 0x2A7,    /* the large name */
    FILE_MSG = 0x4C6,
    FILE_MSG_REPLACE = 0x4C7,
    FILE_MSG_FONT = 0x4C8,
    FILE_MSG_ASCII = 0x4C9,
    FILE_MSG_TEX = 0x4CA,
    MOVIE_ENDING = 3,
    MOVIE_STAFF_ROLL = 30,
    STREAM_ENDING = 0xB1,
    SE_LETTER = 12,
    SE_MAP = 50,
    SE_DOWN = 28,
    TEX_NUMBER = 0x15,
    EFFECT_TITLE = 0x4AE,
    EFFECT_CONQUEST_END = 0x4E6
};

enum
{
    EXIT_END = 99,           /* exitStep */
    RELEASE_DARK = 60,       /* exitStep of release() */
    RELEASE_MOVIE_WAIT = 61,
    RELEASE_PARTS = 70,
    RELEASE_DELAY = 71,
    TITLE_OFF = 0,           /* step of ss_w_prog_type08() */
    TITLE_WAIT = 1,
    TITLE_COME = 2,
    TITLE_THERE = 3,
    TITLE_FALL = 4,
    TITLE_DOWN = 5,
    TITLE_SHAKE = 6,
    TITLE_STAY = 7,
    TITLE_SIZE_STAY = 0,     /* its subStep */
    TITLE_SIZE_CHANGE = 1,
    TITLE_SIZE_END = 99,
    VRAM_STAGE_NAME = 3,     /* the texture with the name of the first stage, the others follow */
    MAP_OWNER = 3,           /* actions of a territory on the map: the colour of its owner; nothing requests it */
    MAP_FLASH = 4,           /* nothing requests this one either, nor the next */
    MAP_SELECT = 6,
    MAP_ATTACK = 7,          /* flashes: the territory was won in the last battle */
    MAP_LAST_LORD = 8,       /* the colour of the lord who was defeated last */
    MAP_OWN = 9,             /* flashes in the colour of the player's character */
    MAP_STEP_OFF = 0,        /* the steps of a territory */
    MAP_STEP_HIDDEN = 1,
    MAP_STEP_ON_LATER = 2,
    MAP_STEP_SELECT = 3,
    MAP_STEP_ATTACK = 4,
    MAP_STEP_OWN = 5,
    MAP_STEP_STAY = 99,
    FLASH_START = 6,         /* action of flash[] */
    FLASH_STEP_INIT = 0,     /* its steps: from one colour to the other and back */
    FLASH_STEP_FORTH = 1,
    FLASH_STEP_BACK = 2,
    FLASH_STEP_END = 99,
    TIMING_OFF = 0,          /* step of timing[] */
    TIMING_RUN = 1,
    FLASH_WAIT = 0,          /* flashState[] */
    FLASH_RUN = 1,
    FLASH_END = 2,
    FLASH_ENDLESS = 0x7FFF,  /* flashCount[] */
    FRAME_SEC = 60,
    FRAME_MIN = 60 * FRAME_SEC,
    FRAME_HOUR = 60 * FRAME_MIN
};

#define EXP_BAR_W 280.0f

s16 uso_eff_time_data[2] = { 299, 279 };

/* The voice of the character after the victory, a stream number. Only the first PLAYER_MAX rows are used; some of the others repeat the first one. */
u32 WinVoiceData[] = {
    238, 358, 471, 611, 746, 874, 1011, 1135, 1266,
    1376, 1504, 1622, 1732, 2294, 1946, 2065, 2189, 238,
    2293, 2375, 238, 238, 2478, 2729, 2916, 3083, 3164,
};

f32 MA_ScoreMultiData[] = { 1.0f, 1.3f, 1.5f, 2.0f }; /* not used */

/* The ending movie of each character */
u32 EndingMovieData[] = {
    12, 12, 13, 11, 15, 16, 17, 19,
    20, 18, 12, 21, 12, 22, 12, 14,
    12, 12, 12, 12, 12,
};

/* Column and row of each character in the texture with the faces */
u8 MA_type07_FaceUVData[][2] = {
    { 0, 0 }, { 1, 0 }, { 0, 1 }, { 1, 1 },
    { 0, 2 }, { 1, 2 }, { 0, 3 }, { 1, 3 },
    { 0, 4 }, { 1, 4 }, { 0, 5 }, { 1, 5 },
    { 0, 6 }, { 1, 6 }, { 0, 7 }, { 1, 7 },
    { 0, 8 }, { 1, 8 }, { 0, 9 }, { 1, 9 },
    { 0, 10 }, { 1, 10 }, { 0, 11 }, { 1, 11 },
};

/* The same for the special attacks; the last one: not learned yet */
u8 MA_type07_TechUVData[7][2] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 }, { 3, 0 },
    { 0, 1 }, { 1, 1 }, { 2, 1 },
};

/* Like RR_type05_data of cRoomResult, for the words "Total" and "Conquest" */
f32 ma_type08_data[4][8] = {
    { 1.2f, 1.2f, 1.0f, 1.0f, -30.0f, -15.0f, -9.0f, -6.0f },
    { 1.0f, 1.0f, 1.1f, 1.1f, 100.0f, 100.0f, 0.0f, 0.0f },
    { 1.1f, 1.1f, 0.9f, 0.9f, -100.0f, -100.0f, 0.0f, 0.0f },
    { 0.9f, 0.9f, 1.0f, 1.0f, 100.0f, 100.0f, 0.0f, 0.0f },
};

/* Only one row: for the second word ss_w_prog_type08() reads past its end, but then takes the first row */
ShakeParam MA_ShakeData[] = {
    { { 15.0f, 15.0f, 0.0f, 0.0f }, { 0.75f, 0.8f, 0.0f, 0.0f }, { 1, 1, 0, 0 }, 0.4f },
};

/* Column and row of an item in its texture of four */
u8 MA_type10_ItemUVData[4][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
};

/* Column and row of each weapon */
u8 MA_type10_WeaponUVData[][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
    { 0, 2 }, { 1, 2 },
};

/* The frames that each layer waits before it moves, for SetupMoveBG() */
s16 MA_MoveBGTimeData[2][9] = { { 0 } };

f32 ma_eff_correct_data2[][2] = { { 20.0f, 16.0f }, { 20.0f, 16.0f }, { 20.0f, 16.0f } }; /* not used */

/* The distance of an effect from the corner of its part, for SetupEffect() */
f32 ma_eff_correct_data[5][2] = { { 0.0f } };

/* The distance of an effect from the point of its territory, for SetupAuraEffect() */
f32 MAAuraEffCorrectData[4] = { 6.0f, 6.0f, 0.0f, 0.0f };

cMissionAccomplishment::cMissionAccomplishment() : step(STEP_INIT)
{
}

cMissionAccomplishment::~cMissionAccomplishment()
{
}

int cMissionAccomplishment::execute()
{
    int end = 0;
    s16 i;

    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    ss_auto_repeat();
    if (step != STEP_INIT) {
        msgManager.startMsg();
        grIdStrManager->InitFrame();
    }
    BG_Control();
    switch (step) {
    case STEP_INIT:
        init();
        break;
    case STEP_MAIN:
        main();
        break;
    case STEP_SCORE:
        score_main();
        break;
    case STEP_EXIT:
        exit();
        break;
    case STEP_RELEASE:
        release();
        end = exitStep == EXIT_END;
        break;
    }
    Game.SetupPlusParameterW(Game.selectPlayerNo, SELECT_PLAYER.wepNo);
    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        u8 item = SELECT_PLAYER.item[i];
        Game.SetupPlusParameterI(item, Game.data.itemLevel[item], i);
    }
    Game.SetupPlusParameter(Game.selectPlayerNo);
    f32 *gauge = &Game.gaugeLife;
    for (i = 0; i < 3; i++)
        work[WORK_GAUGE + i].w = gauge[i];
    BlackOut();
    LetterAlphaTransaction();
    FlashColorProcessing();
    TimingPrpcessing();
    return end;
}

/* Counts the ending, loads the images and the texts, and sets up the map: the territories of the last battle still
   have the colour of the defeated lord. */
void cMissionAccomplishment::init()
{
    cMsgManager *msg = &msgManager;
    VEC xywh;
    SSWk *top = work;
    SSWk *wk;
    int bit;
    s16 i;

    Game.RecordMovieGalleryData(MOVIE_ENDING);
    UpdateEndingData();
    blackOut.step = SSBlackOut::STEP_INIT;
    blackOut.kind = SSBlackOut::KIND_BRIGHT;
    blackOut.state = SSBlackOut::STATE_WAIT;
    blackOut.field_0x04 = 0;
    isReleased = 0;
    bg[BG_RESULT].y += 500.0f; /* off the screen until score_move() */
    for (s16 no = 0; no < PLAYER_MAX; no++) {
        for (i = 0; i < PL_WEAPON_MAX; i++)
            Game.weaponData[no][i].level = Game.data.player[no].weaponLevel[i];
        PlCtrl.set_wepBaseData_ID(no, Game.weaponData[no]);
    }
    for (i = 0; i < TIMING_MAX; i++) {
        timing[i].kind = i; /* TIMING_KIND */
        timing[i].step = TIMING_OFF;
    }
    commonInit();
    Sys.work = Sys.workNow;
    Set_bg_mode(1, 0, 0, 0);
    ss_w_setup_init_data();
    step = STEP_MAIN;
    cVram_work.initIDMap();
    texManager.clear();
    for (i = 0; i < WORK_MAX; i++) {
        if (work[i].use == 1) {
            switch (work[i].polyKind) {
            case SS_POLY_4F:
                poly4F[work[i].polyNo] = grIdDrawManager->ReqIdPoly4F();
                break;
            case SS_POLY_4FT:
                poly4FT[work[i].polyNo] = grIdDrawManager->ReqIdPoly4FT();
                break;
            case SS_POLY_4G:
                poly4G[work[i].polyNo] = grIdDrawManager->ReqIdPoly4G();
                break;
            case SS_POLY_4GT:
                poly4GT[work[i].polyNo] = grIdDrawManager->ReqIdPoly4GT();
                break;
            }
        } else {
            break;
        }
    }
    if (loadId.load(FILE_MISSION_ID)) {
        texManager.init(loadId.getTexHeader()->num);
        if (Game.selectPlayerNo != LORD_MASAMUNE) {
            loadId.setNoLoadTexture(TEX_FIGURE);
            loadId.setNoLoadTexture(TEX_NAME);
            loadId.setNoLoadTexture(TEX_FACE);
            loadId.loadReplaceTexture(TEX_FIGURE, Game.selectPlayerNo + TEX_FIGURE - 1, &texManager);
            loadId.loadReplaceTexture(TEX_NAME, Game.selectPlayerNo + TEX_NAME - 1, &texManager);
            loadId.loadReplaceTexture(TEX_FACE, Game.selectPlayerNo + TEX_FACE - 1, &texManager);
        }
    }
    loadId.settingTexManager(&texManager, true);
    wk = top;
    for (i = 0; i < WORK_MAX; i++) {
        if (wk->use == 1) {
            switch (wk->polyKind) {
            case SS_POLY_MSG:
            case SS_POLY_MSG_2:
            case SS_POLY_MSG_3:
                break;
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
            }
        } else {
            break;
        }
        wk++;
    }
    msg->init(0);
    msg->priority = 1;
    msg->loadTex(FILE_MSG_TEX, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                       cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msg->loadExternalFont(LANGUAGE_ENGLISH);
    msg->loadMsgData(FILE_MSG, FILE_MSG_REPLACE, FILE_MSG_FONT, FILE_MSG_ASCII);
    for (int j = 0; j < 8; j++)
        cursor[j] = 0;
    bit = 1;
    for (i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (SELECT_PLAYER.countryFlag & bit) {
            work[WORK_COUNTRY + i].request = 1;
            work[WORK_COUNTRY + i].action = MAP_LAST_LORD;
            work[WORK_COUNTRY + i].timer = 0;
        } else {
            work[WORK_COUNTRY + i].request = 1;
            work[WORK_COUNTRY + i].action = SS_ON;
            work[WORK_COUNTRY + i].timer = 0;
        }
    }
    work[WORK_MAP].request = 1;
    work[WORK_MAP].action = SS_ON;
    work[WORK_MAP].timer = 0;
    /* the widths of the three bars */
    xywh[0] = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.life / GAUGE_LIFE_MAX * GAUGE_W;
    xywh[1] = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.attack / GAUGE_ATTACK_MAX * GAUGE_W;
    xywh[2] = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.defence / GAUGE_DEFENCE_MAX * GAUGE_W;
    for (i = 0; i < 3; i++) {
        work[WORK_LEVEL_BAR + i].action = SS_ON;
        work[WORK_LEVEL_BAR + i].w = xywh[i];
    }
    for (i = 0; i < 5; i++) {
        work[WORK_STATUS + i].action = SS_ON;
        work[WORK_STATUS + i].timer = 0;
    }
    work[WORK_FACE].action = SS_ON;
    work[WORK_LEVEL].action = SS_ON;
    work[WORK_EXP_BAR].w = Game.expBarW;
    blackOut.state = SSBlackOut::STATE_START;
    isMsg = 0;
    msgPos = 0;
    letterFade.isOn = 0;
    for (i = 0; i < FLASH_MAX; i++) {
        SSWk *fl = &flash[i];
        fl->no = i;
        fl->kind = i;
        flashState[i] = FLASH_WAIT;
    }
    wk = &flash[FLASH_OWN];
    wk->kind = Game.selectPlayerNo + FLASH_DATA_LORD;
    if (SELECT_PLAYER.battleNum[Game.mode] >= BATTLE_MAX)
        SELECT_PLAYER.battleNum[Game.mode] = BATTLE_MAX;
    Adx.changeStream(cADX::PURPOSE_BGM, STREAM_ENDING, 0, 0, 0, 100, 100.0f, 0.0f);
}

void cMissionAccomplishment::main()
{
    commonMove();
    move();
    move_ss_work();
}

void cMissionAccomplishment::score_main()
{
    commonMove();
    score_move();
}

/* The map: the last territories become the player's, the character appears, the words "Total Conquest" come in, and the character speaks. */
void cMissionAccomplishment::move()
{
    SSWk *wk;
    int bit;
    s16 i;

    switch (moveStep) {
    case MOVE_START:
        moveStep++;
        timer = 90;
        break;
    case MOVE_DELAY: /* until the territories of the last battle flash */
        if (--timer <= 0) {
            moveStep++;
            seTimer = 1;
            timer = 60;
            for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.countryFlag & bit) {
                    work[WORK_COUNTRY + i].request = 1;
                    work[WORK_COUNTRY + i].action = MAP_ATTACK;
                    work[WORK_COUNTRY + i].timer = 0;
                    flash[FLASH_ATTACK].action = FLASH_START;
                    flash[FLASH_ATTACK].timer = 0;
                }
            }
        }
        break;
    case MOVE_FLASH_WON: /* they flash, then they take the player's colour */
        if (flashState[FLASH_ATTACK] == FLASH_END) {
            bit = 1;
            moveStep++;
            timer = 40;
            timing[TIMING_CONQUEST].step = TIMING_RUN;
            timing[TIMING_CONQUEST].timer = 10;
            for (i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.countryFlag & bit) {
                    work[WORK_COUNTRY + i].request = 1;
                    work[WORK_COUNTRY + i].action = SS_ON;
                    work[WORK_COUNTRY + i].timer = 0;
                }
            }
        } else if (--seTimer <= 0) {
            seTimer = 4;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_MAP, 0);
        }
        break;
    case MOVE_FLASH_ALL: /* after a pause all territories flash, and the character appears */
        if (--timer <= 0) {
            moveStep++;
            timer = 60;
            flash[FLASH_OWN].action = FLASH_START;
            flash[FLASH_OWN].timer = 0;
            for (i = 0; i < COUNTRY_MAX; i++) {
                work[WORK_COUNTRY + i].request = 1;
                work[WORK_COUNTRY + i].action = MAP_OWN;
                work[WORK_COUNTRY + i].timer = 0;
            }
            work[WORK_FIGURE].request = 1;
            work[WORK_FIGURE].action = SS_FADE_IN;
            work[WORK_FIGURE].timer = 0;
            work[WORK_FIGURE].alpha = 0.0f;
            work[WORK_FIGURE].alphaSpeed = 1.6f;
            work[WORK_FIGURE].alphaMax = 128.0f;
            work[WORK_NAME].request = 1;
            work[WORK_NAME].action = SS_FADE_IN;
            work[WORK_NAME].timer = 20;
            work[WORK_NAME].alpha = 0.0f;
            work[WORK_NAME].alphaSpeed = 1.6f;
            work[WORK_NAME].alphaMax = 128.0f;
            work[WORK_FIGURE_BACK].request = 1;
            work[WORK_FIGURE_BACK].action = SS_FADE_IN;
            work[WORK_FIGURE_BACK].timer = 0;
            work[WORK_FIGURE_BACK].alpha = 0.0f;
            work[WORK_FIGURE_BACK].alphaSpeed = 1.6f;
            work[WORK_FIGURE_BACK].alphaMax = 128.0f;
            work[WORK_FIGURE_BACK].w = 562.0f;
            work[WORK_FIGURE_BACK].h = 498.0f;
        }
        break;
    case MOVE_TITLE: /* after a pause the words "Total" and "Conquest" come in */
        if (--timer <= 0) {
            moveStep++;
            timer = 90;
            for (i = 0; i < 2; i++) {
                work[WORK_TOTAL_CONQUEST + i].request = 1;
                work[WORK_TOTAL_CONQUEST + i].action = SS_ON;
                work[WORK_TOTAL_CONQUEST + i].timer = 30;
            }
        }
        break;
    case MOVE_FLASH_AGAIN: /* after a pause all territories flash once more */
        if (--timer <= 0) {
            moveStep++;
            timer = 300;
            flash[FLASH_OWN].action = FLASH_START;
            flash[FLASH_OWN].timer = 0;
        }
        break;
    case MOVE_VOICE: /* an effect hides that the status disappears; then the character speaks */
        timer--;
        if (timer == uso_eff_time_data[0]) {
            SetupEffect(wk, EFFECT_TITLE, 12, 0); /* wk is never set, but with 0 it is not read */
            bg[BG_STATUS].y += 500.0f;
        }
        if (timer == uso_eff_time_data[1])
            Adx.changeStream(cADX::PURPOSE_EVENT, WinVoiceData[Game.selectPlayerNo], 0, 0, 0, 100, 100.0f, 0.0f);
        if (CheckVoiceFinish() && timer <= 0) {
            moveStep++;
            timer = 60;
        }
        break;
    case MOVE_WAIT: /* a pause */
        if (--timer <= 0) {
            moveStep++;
            blackOut.step = SSBlackOut::STEP_INIT;
            blackOut.kind = SSBlackOut::KIND_DARK;
            blackOut.state = SSBlackOut::STATE_WAIT;
            blackOut.field_0x04 = 0;
        }
        break;
    case MOVE_DARK: /* until the screen is black */
        if (blackOut.state == SSBlackOut::STATE_END) {
            step = STEP_SCORE;
            moveStep = 0;
            moveSubStep = 0;
            timer = 20;
            for (i = 0; i < WORK_STATUS - WORK_MAP; i++) {
                work[WORK_MAP + i].request = 1;
                work[WORK_MAP + i].action = SS_OFF;
                work[WORK_MAP + i].timer = 0;
            }
            for (i = 0; i < 5; i++) {
                work[WORK_STATUS + i].request = 1;
                work[WORK_STATUS + i].action = SS_RELEASE;
            }
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            Adx.changeStream(cADX::PURPOSE_BGM, cADX::STREAM_MENU, 0, 0, 0, 100, 100.0f, 0.0f);
        }
        break;
    }
    move_ss_work();
}

/* Returns 1 when the voice of the character is finished. */
int cMissionAccomplishment::CheckVoiceFinish()
{
    cADX::ADXT_CHANNEL channel = Adx.getChannelByPurpose(cADX::PURPOSE_EVENT);

    if (Adx.stream[channel].fileNo == WinVoiceData[Game.selectPlayerNo] && Adx.isAlive(channel))
        return 0;
    return 1;
}

/* The list of the battles with their time and the defeated enemies, line by line. */
void cMissionAccomplishment::score_move()
{
    u32 frame;
    s16 delay;
    s16 i;

    switch (moveStep) {
    case SCORE_DELAY: /* a pause, then the totals */
        if (--timer <= 0) {
            blackOut.step = SSBlackOut::STEP_INIT;
            blackOut.kind = SSBlackOut::KIND_BRIGHT;
            blackOut.state = SSBlackOut::STATE_START;
            moveStep++;
            timer = 0;
            totalKO = 0;
            totalTime.hour = 0;
            totalTime.min = 0;
            totalTime.sec = 0;
            for (i = 0; i < SELECT_PLAYER.battleNum[Game.mode]; i++) {
                totalKO += SELECT_PLAYER.battle[i].KONum;
                frame = SELECT_PLAYER.battle[i].frame;
                battleTime[i].hour = frame / FRAME_HOUR;
                frame -= battleTime[i].hour * FRAME_HOUR;
                battleTime[i].min = frame / FRAME_MIN;
                frame -= battleTime[i].min * FRAME_MIN;
                battleTime[i].sec = frame / FRAME_SEC;
                totalTime.sec += battleTime[i].sec;
                if (totalTime.sec >= 60) {
                    totalTime.sec -= 60;
                    totalTime.min++;
                }
                totalTime.min += battleTime[i].min;
                if (totalTime.min >= 60) {
                    totalTime.min -= 60;
                    totalTime.hour++;
                }
                totalTime.hour += battleTime[i].hour;
            }
        }
        break;
    case SCORE_SHOW: /* requests the lines, each a little later than the one before */
        moveStep = SCORE_WAIT;
        timer = 1200;
        bg[BG_RESULT].y -= 500.0f;
        for (i = 0, delay = 50; i < SELECT_PLAYER.battleNum[Game.mode]; i++, delay += 8) {
            work[WORK_STAGE_NAME + i].request = 1;
            work[WORK_STAGE_NAME + i].action = SS_ON;
            work[WORK_STAGE_NAME + i].timer = delay;
        }
        work[WORK_TOTAL].request = 1;
        work[WORK_TOTAL].action = SS_ON;
        work[WORK_TOTAL].timer = delay + 10;
        for (i = 0, delay = 50; i < SELECT_PLAYER.battleNum[Game.mode] * 2; i += 2, delay += 8) {
            work[WORK_BATTLE_TEXT + i].request = 1;
            work[WORK_BATTLE_TEXT + i].action = SS_ON;
            work[WORK_BATTLE_TEXT + i].timer = delay;
            work[WORK_BATTLE_TEXT + 1 + i].request = 1;
            work[WORK_BATTLE_TEXT + 1 + i].action = SS_ON;
            work[WORK_BATTLE_TEXT + 1 + i].timer = delay;
        }
        work[WORK_TOTAL_TEXT].request = 1;
        work[WORK_TOTAL_TEXT].action = SS_ON;
        work[WORK_TOTAL_TEXT].timer = delay + 10;
        work[WORK_TOTAL_TEXT + 1].request = 1;
        work[WORK_TOTAL_TEXT + 1].action = SS_ON;
        work[WORK_TOTAL_TEXT + 1].timer = delay + 10;
        for (i = 0, delay = 50; i < SELECT_PLAYER.battleNum[Game.mode] * 4; i += 4, delay += 8) {
            work[WORK_BATTLE_TIME + i].request = 1;
            work[WORK_BATTLE_TIME + i].action = SS_ON;
            work[WORK_BATTLE_TIME + i].timer = delay;
            work[WORK_BATTLE_TIME + 1 + i].request = 1;
            work[WORK_BATTLE_TIME + 1 + i].action = SS_ON;
            work[WORK_BATTLE_TIME + 1 + i].timer = delay;
            work[WORK_BATTLE_TIME + 2 + i].request = 1;
            work[WORK_BATTLE_TIME + 2 + i].action = SS_ON;
            work[WORK_BATTLE_TIME + 2 + i].timer = delay;
            work[WORK_BATTLE_TIME + 3 + i].request = 1;
            work[WORK_BATTLE_TIME + 3 + i].action = SS_ON;
            work[WORK_BATTLE_TIME + 3 + i].timer = delay;
        }
        work[WORK_TOTAL_TIME].request = 1;
        work[WORK_TOTAL_TIME].action = SS_ON;
        work[WORK_TOTAL_TIME].timer = delay + 10;
        work[WORK_TOTAL_TIME + 1].request = 1;
        work[WORK_TOTAL_TIME + 1].action = SS_ON;
        work[WORK_TOTAL_TIME + 1].timer = delay + 10;
        work[WORK_TOTAL_TIME + 2].request = 1;
        work[WORK_TOTAL_TIME + 2].action = SS_ON;
        work[WORK_TOTAL_TIME + 2].timer = delay + 10;
        work[WORK_TOTAL_TIME + 3].request = 1;
        work[WORK_TOTAL_TIME + 3].action = SS_ON;
        work[WORK_TOTAL_TIME + 3].timer = delay + 10;
        break;
    case SCORE_WAIT: /* until a button is pressed, after 300 frames at the earliest */
        timer--;
        if (timer < 0)
            timer = 0;
        if (timer < 900 && (pad.trg & (SCE_PADstart | SCE_PADRdown))) {
            timer = 0;
            step = STEP_EXIT;
            moveStep = 0;
            moveSubStep = 0;
        }
        break;
    }
    move_ss_work();
}

/* Fades the texts in or out together; nothing requests it. */
void cMissionAccomplishment::LetterAlphaTransaction()
{
    switch (letterFade.action) {
    case SSLetterFade::FADE_NONE:
        break;
    case SSLetterFade::FADE_IN:
        letterFade.isAlpha = 1;
        letterFade.alpha += 6.4f;
        if (letterFade.alpha >= 128.0f) {
            letterFade.alpha = 128.0f;
            letterFade.action = SSLetterFade::FADE_NONE;
        }
        break;
    case SSLetterFade::FADE_OUT:
        letterFade.isAlpha = 1;
        letterFade.alpha -= 6.4f;
        if (letterFade.alpha <= 0.0f) {
            letterFade.alpha = 0.0f;
            letterFade.action = SSLetterFade::FADE_NONE;
        }
        break;
    }
}

/* Returns the level that the character reaches with addExp. Nothing calls it. */
int cMissionAccomplishment::SearchTargetLevel()
{
    for (u8 level = SELECT_PLAYER.level; level < PL_LEVEL_MAX; level++) {
        if (Game.levelData[Game.selectPlayerNo][level].exp > SELECT_PLAYER.exp + addExp)
            return level;
    }
    return PL_LEVEL_MAX - 1;
}

/* Returns the length of the bar for exp, from the last level to the next one. Nothing calls it: init() takes cGame::expBarW. */
f32 cMissionAccomplishment::Setup1stExpBar(u32 exp, u8 level)
{
    f32 value[2]; /* the whole bar, then the filled part */

    if (level == 0) {
        value[1] = exp;
        value[0] = Game.levelData[Game.selectPlayerNo][level].exp;
        expBarScale = EXP_BAR_W / value[0];
        return expBarScale * value[1];
    }
    if (level >= PL_LEVEL_MAX - 1)
        return EXP_BAR_W;
    value[1] = exp - Game.levelData[Game.selectPlayerNo][level - 1].exp;
    value[0] = Game.levelData[Game.selectPlayerNo][level].exp - Game.levelData[Game.selectPlayerNo][level - 1].exp;
    expBarScale = EXP_BAR_W / value[0];
    return expBarScale * value[1];
}

/* Moves an image to another position. Nothing calls it. */
void cMissionAccomplishment::Setup_Cursor_Pos(u8 no, f32 x, f32 y)
{
    VEC xywh;
    SSWk *wk = &work[no];

    ss_w_get_XYWH(wk, xywh);
    xywh[0] = x;
    xywh[1] = y;
    ss_w_set_XYWH(wk, xywh);
}

/* The screen fades to black, a movie that still plays is stopped, then everything is released, unless exit() has done it already. */
void cMissionAccomplishment::release()
{
    s16 i;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (exitStep) {
    case 0: /* a movie that still plays has to be stopped first */
        switch (Movie.getStatus()) {
        case cMovie::STATUS_NONE:
        case cMovie::STATUS_STOP:
            exitStep = RELEASE_PARTS;
            if (!blackOut.isBusy) {
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_WAIT;
                blackOut.field_0x04 = 1;
            }
            break;
        default:
            if (!blackOut.isBusy) {
                exitStep = RELEASE_DARK;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.field_0x04 = 0;
            }
            break;
        }
        break;
    case RELEASE_DARK: /* until the screen is black */
        if (blackOut.state == SSBlackOut::STATE_END) {
            exitStep = RELEASE_MOVIE_WAIT;
            Movie.stopMovie();
        }
        break;
    case RELEASE_MOVIE_WAIT: /* until the movie has stopped */
        switch (Movie.getStatus()) {
        case cMovie::STATUS_NONE:
        case cMovie::STATUS_STOP:
            exitStep = RELEASE_PARTS;
            break;
        }
        break;
    case RELEASE_PARTS: /* until the screen is black, then releases everything */
        if (blackOut.state == SSBlackOut::STATE_END) {
            exitStep = RELEASE_DELAY;
            timer = 20;
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            if (!isReleased) {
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
                for (i = 0; i < WORK_LEVEL + 1 - WORK_STATUS; i++) {
                    work[WORK_STATUS + i].request = 1;
                    work[WORK_STATUS + i].action = SS_RELEASE;
                }
                for (i = 0; i < WORK_TOTAL_TEXT + 2 - WORK_BATTLE_TEXT; i++) {
                    work[WORK_BATTLE_TEXT + i].request = 1;
                    work[WORK_BATTLE_TEXT + i].action = SS_OFF;
                }
                msgManager.release();
                commonRelease();
                move_ss_work();
            }
        }
        break;
    case RELEASE_DELAY: /* a pause */
        if (--timer <= 0)
            exitStep = EXIT_END;
        break;
    }
}

/* The end of the screen: fades to black, plays the ending movie of the character and the staff roll, then the memory
   card screen follows. Start skips each movie. */
void cMissionAccomplishment::exit()
{
    int status;
    s16 i;

    switch (exitStep) {
    case 0:
        exitStep++;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        blackOut.field_0x04 = 1;
        Game.set_routine_1_next(cGame::R1_MEMORY_CARD);
        Game.memoryCardMode = cMemoryCard::MODE_UNLOCK;
        SELECT_PLAYER.endingNum++;
        /* GUESS: the limit. It has no effect, since a u8 is never outside of it; sure is only that a statement without an effect set the number here */
        SELECT_PLAYER.endingNum = SELECT_PLAYER.endingNum < 0 ? 0 : (SELECT_PLAYER.endingNum > 255 ? 255 : SELECT_PLAYER.endingNum);
        break;
    case 1: /* until the screen is black */
        if (blackOut.state != SSBlackOut::STATE_WAIT) {
            exitStep++;
            work[WORK_LEVEL].request = 1;
            work[WORK_LEVEL].action = SS_RELEASE;
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
        }
        break;
    case 2: /* releases everything */
        exitStep++;
        endingMovie = EndingMovieData[Game.selectPlayerNo];
        staffRollMovie = MOVIE_STAFF_ROLL;
        for (i = 0; i < WORK_LEVEL + 1 - WORK_STATUS; i++) {
            work[WORK_STATUS + i].request = 1;
            work[WORK_STATUS + i].action = SS_RELEASE;
        }
        for (i = 0; i < WORK_TOTAL_TEXT + 2 - WORK_BATTLE_TEXT; i++) {
            work[WORK_BATTLE_TEXT + i].request = 1;
            work[WORK_BATTLE_TEXT + i].action = SS_OFF;
        }
        for (i = 0; i < TIME_MAX; i++) {
            work[WORK_STAGE_NAME + i].request = 1;
            work[WORK_STAGE_NAME + i].action = SS_OFF;
        }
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
        msgManager.release();
        commonRelease();
        effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
        isReleased = 1;
        return;
    case 3: /* the ending movie of the character */
        exitStep++;
        Movie.reqFullScreenTextureMovie(endingMovie, 0);
        return;
    case 4: /* until the movie plays */
        if (Movie.getStatus() == cMovie::STATUS_PLAYING) {
            exitStep++;
            exitSubStep = 0;
            blackOut.step = SSBlackOut::STEP_INIT;
            blackOut.kind = SSBlackOut::KIND_BRIGHT;
            blackOut.state = SSBlackOut::STATE_START;
            blackOut.field_0x04 = 0;
        }
        return;
    case 5: /* until the movie ends or start is pressed */
        switch (exitSubStep) {
        case 0: /* the movie plays */
            if ((pad.trg & SCE_PADstart) && !blackOut.isBusy) {
                exitSubStep = 10;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.field_0x04 = 0;
            } else {
                status = Movie.getStatus();
                if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                    if (!blackOut.isBusy) {
                        exitSubStep = 2;
                        blackOut.step = SSBlackOut::STEP_INIT;
                        blackOut.kind = SSBlackOut::KIND_DARK;
                        blackOut.state = SSBlackOut::STATE_START;
                        blackOut.field_0x04 = 0;
                    } else {
                        exitSubStep = 1;
                    }
                }
            }
            break;
        case 1: /* the movie has ended: until the screen may fade to black */
            if (!blackOut.isBusy) {
                exitSubStep++;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.field_0x04 = 0;
            }
            break;
        case 2: /* until the screen is black */
            if (blackOut.state == SSBlackOut::STATE_END) {
                exitSubStep++;
                if (!staffRollMovie) {
                    step = STEP_RELEASE;
                    exitStep = EXIT_END;
                } else {
                    exitStep++;
                    exitSubStep = 0;
                }
            }
            break;
        case 10: /* start was pressed: until the screen is black */
            if (blackOut.state == SSBlackOut::STATE_END) {
                exitSubStep++;
                Movie.stopMovie();
            }
            break;
        case 11: /* until the movie has stopped */
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                if (staffRollMovie) {
                    exitStep++;
                    exitSubStep = 0;
                } else {
                    step = STEP_RELEASE;
                    exitStep = EXIT_END;
                }
            }
            break;
        }
        return;
    case 6: /* the staff roll, in the same way */
        exitStep++;
        Movie.reqFullScreenTextureMovie(staffRollMovie, 0);
        return;
    case 7: /* until the movie plays */
        if (Movie.getStatus() == cMovie::STATUS_PLAYING) {
            exitStep++;
            exitSubStep = 0;
            blackOut.step = SSBlackOut::STEP_INIT;
            blackOut.kind = SSBlackOut::KIND_BRIGHT;
            blackOut.state = SSBlackOut::STATE_START;
            blackOut.field_0x04 = 0;
        }
        return;
    case 8: /* until the movie ends or start is pressed; only start fades to black */
        switch (exitSubStep) {
        case 0:
            if ((pad.trg & SCE_PADstart) && !blackOut.isBusy) {
                exitSubStep = 1;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.field_0x04 = 0;
            } else {
                status = Movie.getStatus();
                if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                    step = STEP_RELEASE;
                    exitStep = EXIT_END;
                }
            }
            break;
        case 1: /* start was pressed: until the screen is black */
            if (blackOut.state == SSBlackOut::STATE_END) {
                exitSubStep = 2;
                Movie.stopMovie();
            }
            break;
        case 2: /* until the movie has stopped */
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                step = STEP_RELEASE;
                exitStep = EXIT_END;
            }
            break;
        }
        return;
    case EXIT_END:
        return;
    case 70: /* never reached: only release() has this step */
        switch (Movie.getStatus()) {
        case cMovie::STATUS_NONE:
        case cMovie::STATUS_STOP:
            step = STEP_RELEASE;
            exitStep = EXIT_END;
            break;
        }
        break;
    }
    move_ss_work();
}

/* Moves the parts in the list and makes the list of the parts for the next frame. */
void cMissionAccomplishment::move_ss_work()
{
    VEC xywh;
    SSWk *wk;
    u8 no;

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
        case SS_POLY_MSG:
        case SS_POLY_MSG_2:
        case SS_POLY_MSG_3:
            switch (pauseAction) {
            case SS_PAUSE_DARK:
                if (wk->disp == 1) {
                    wk->action = SS_OFF;
                    wk->arg = 1;
                }
                break;
            case SS_PAUSE_BRIGHT:
            case SS_PAUSE_BRIGHT_NO_PAD:
                if (wk->arg == 1) {
                    wk->action = SS_ON;
                    wk->timer = 0;
                    wk->arg = 0;
                }
                break;
            case SS_PAUSE_BRIGHT_PICTURE:
                break;
            }
            break;
        default:
            ss_w_get_XYWH(wk, xywh);
            xywh[0] = wk->pos.x + bg[wk->bgNo].x;
            xywh[1] = wk->pos.y + bg[wk->bgNo].y;
            xywh[2] = wk->w;
            xywh[3] = wk->h;
            ss_w_set_XYWH(wk, xywh);
            switch (pauseAction) {
            case SS_PAUSE_DARK:
                if ((wk->flag & SS_FLAG_DARK) && wk->disp == 1)
                    FadeOut_Alpha(wk, pauseAlpha);
                break;
            case SS_PAUSE_BRIGHT:
            case SS_PAUSE_BRIGHT_PICTURE:
            case SS_PAUSE_BRIGHT_NO_PAD:
                if ((wk->flag & SS_FLAG_BRIGHT) && wk->disp == 1)
                    FadeOut_Alpha(wk, 128.0f);
                break;
            }
            break;
        }
        if (wk->use == 1) {
            *orderNextPos = no;
            orderNextPos++;
        }
        orderNowPos++;
    }
}

void cMissionAccomplishment::ss_w_setup_init_data()
{
    u16 polyNum[100];
    int i;
    s16 no;

    for (i = 0; i < 100; i++)
        polyNum[i] = 0;
    for (i = 0; i < WORK_MAX; i++)
        orderNext[i] = ORDER_NONE;
    orderNextPos = orderNext;
    no = 0;
    while (1) {
        if (mission_accomplishment_poly_data[no].polyKind == SS_POLY_END)
            return;
        work[no].use = 1;
        work[no].no = no;
        work[no].polyKind = mission_accomplishment_poly_data[no].polyKind;
        work[no].type = mission_accomplishment_poly_data[no].type;
        work[no].kind = mission_accomplishment_poly_data[no].kind;
        work[no].timer = mission_accomplishment_poly_data[no].timer;
        work[no].polyNo = polyNum[mission_accomplishment_poly_data[no].polyKind];
        work[no].dataNo = mission_accomplishment_poly_data[no].dataNo;
        work[no].bgNo = mission_accomplishment_poly_data[no].bgNo;
        work[no].flag = mission_accomplishment_poly_data[no].flag;
        *orderNextPos = no;
        orderNextPos++;
        workNum++;
        polyNum[mission_accomplishment_poly_data[no].polyKind]++;
        no++;
    }
}

/* Updates a part of the screen, once per frame: its type decides which function does it. */
void cMissionAccomplishment::ss_w_transcation(SSWk *wk)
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
    case 11:
        ss_w_prog_type11(wk);
        break;
    case 49:
        ss_w_prog_type49(wk);
        break;
    case 50:
        ss_w_prog_type50(wk);
        break;
    case 51:
        ss_w_prog_type51(wk);
        break;
    case 52:
        ss_w_prog_type52(wk);
        break;
    }
}

/* Nothing calls it. */
void cMissionAccomplishment::ss_w_SetCenter(SSWk *wk)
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

void cMissionAccomplishment::ss_w_get_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->GetUV(uv);
        break;
    }
}

void cMissionAccomplishment::ss_w_set_UV(SSWk *wk, VEC &uv)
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

void cMissionAccomplishment::ss_w_get_XYWH(SSWk *wk, VEC &xywh)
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

void cMissionAccomplishment::ss_w_set_XYWH(SSWk *wk, VEC &xywh)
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

void cMissionAccomplishment::ss_w_DrawOff(u8 polyKind, u16 no)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[no]->DrawOff();
        break;
    case SS_POLY_4FT:
        poly4FT[no]->DrawOff();
        break;
    case SS_POLY_4G:
        poly4G[no]->DrawOff();
        break;
    case SS_POLY_4GT:
        poly4GT[no]->DrawOff();
        break;
    }
}

void cMissionAccomplishment::ss_w_DrawOn(u8 polyKind, u16 no)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[no]->DrawOn();
        break;
    case SS_POLY_4FT:
        poly4FT[no]->DrawOn();
        break;
    case SS_POLY_4G:
        poly4G[no]->DrawOn();
        break;
    case SS_POLY_4GT:
        poly4GT[no]->DrawOn();
        break;
    }
}

void cMissionAccomplishment::ss_w_update(u8 polyKind, u16 no)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[no]->update();
        break;
    case SS_POLY_4FT:
        poly4FT[no]->update();
        break;
    case SS_POLY_4G:
        poly4G[no]->update();
        break;
    case SS_POLY_4GT:
        poly4GT[no]->update();
        break;
    }
}

/* The only caller passes SSWk::polyNo, not the index in work[], as in cRoomResult; but no part reaches it. */
void cMissionAccomplishment::ss_w_Release(u8 polyKind, u16 no)
{
    switch (polyKind) {
    case SS_POLY_4F:
        grIdDrawManager->ReturnIdObject(poly4F[work[no].polyNo]);
        break;
    case SS_POLY_4FT:
        grIdDrawManager->ReturnIdObject(poly4FT[work[no].polyNo]);
        break;
    case SS_POLY_4G:
        grIdDrawManager->ReturnIdObject(poly4G[work[no].polyNo]);
        break;
    case SS_POLY_4GT:
        grIdDrawManager->ReturnIdObject(poly4GT[work[no].polyNo]);
        break;
    }
}

void cMissionAccomplishment::ss_w_Poly(cLoadID &file, SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->setPoly(&file.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->setPoly(&file.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->setPoly(&file.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->setPoly(&file.getPolyDataID(wk->dataNo)->poly);
        break;
    }
}

void cMissionAccomplishment::ss_w_SetTex(SSWk *wk)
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

/* An image that is visible from the start. */
void cMissionAccomplishment::ss_w_prog_type00(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (--wk->timer < 0) {
            wk->action = SS_OFF;
            wk->request = 0;
            wk->step++;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    case SS_STEP_ON:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case SS_FADE_OUT:
                wk->step = SS_STEP_FADE_OUT;
                wk->action = SS_OFF;
                wk->alpha = 128.0f;
                FadeOut_Alpha(wk, wk->alpha);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            case SS_FADE_IN:
                wk->step = SS_STEP_FADE_IN;
                wk->action = SS_OFF;
                wk->alpha = 0.0f;
                FadeOut_Alpha(wk, wk->alpha);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            case SS_ON:
                if (wk->disp == 0) {
                    wk->disp = 1;
                    FadeOut_Alpha(wk, 128.0f);
                    ss_w_DrawOn(wk->polyKind, wk->polyNo);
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
        }
        break;
    case SS_STEP_FADE_OUT:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= 0.0f) {
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    case SS_STEP_FADE_IN:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha += wk->alphaSpeed;
            if (wk->alpha >= 128.0f) {
                wk->step = SS_STEP_ON;
                FadeOut_Alpha(wk, 128.0f);
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    }
}

/* An image that is shown on request. */
void cMissionAccomplishment::ss_w_prog_type01(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->request && wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step++;
                if (wk->action != SS_FADE_IN)
                    FadeOut_Alpha(wk, 128.0f);
            }
        }
        break;
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->step = SS_STEP_FADE_OUT;
            wk->action = SS_OFF;
            wk->timer = 0;
            wk->alpha = 128.0f;
            FadeOut_Alpha(wk, wk->alpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->step = SS_STEP_FADE_IN;
            wk->disp = 1;
            wk->action = SS_ON;
            wk->timer = 0;
            FadeOut_Alpha(wk, 0.0f);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_ON:
            if (wk->disp == 0) {
                wk->disp = 1;
                FadeOut_Alpha(wk, 128.0f);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                if (wk->kind == SS_KIND_SOUND)
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_LETTER, 0);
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
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= 0.0f) {
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    case SS_STEP_FADE_IN:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha += wk->alphaSpeed;
            if (wk->alpha >= wk->alphaMax) {
                wk->step = SS_STEP_ON;
                FadeOut_Alpha(wk, wk->alphaMax);
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    }
}

void cMissionAccomplishment::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* A territory on the map. */
void cMissionAccomplishment::ss_w_prog_type02(SSWk *wk)
{
    if (wk->request) {
        switch (wk->action) {
        case SS_OFF:
            wk->step = MAP_STEP_OFF;
            wk->timer = 0;
            break;
        case SS_ON:
            wk->step = MAP_STEP_STAY;
            setup_MAP_color(wk, 1, Game.selectPlayerNo, wk->rgba);
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_LAST_LORD:
            wk->step = MAP_STEP_STAY;
            setup_MAP_color(wk, 1, SELECT_PLAYER.lastLord[Game.mode], wk->rgba);
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_SELECT:
            wk->step = MAP_STEP_SELECT;
            wk->disp = 1;
            wk->timer = 0;
            wk->arg = FLASH_SELECT;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_OWN:
            wk->timer = 0;
            wk->step = MAP_STEP_OWN;
            wk->disp = 1;
            wk->arg = FLASH_OWN;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_ATTACK:
            wk->step = MAP_STEP_ATTACK;
            wk->disp = 1;
            wk->arg = FLASH_ATTACK;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_OWNER: {
            VEC rgba;

            wk->step = MAP_STEP_SELECT;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            setup_MAP_color(wk, 0, SELECT_PLAYER.country[wk->kind].owner, rgba);
            poly4FT[wk->polyNo]->SetRgba(rgba);
            break;
        }
        case MAP_FLASH:
            wk->step = MAP_STEP_ATTACK;
            break;
        }
        wk->request = 0;
        wk->subStep = 0;
    }
    switch (wk->step) {
    case MAP_STEP_OFF: /* until the timer ends, then the point is hidden */
        if (--wk->timer <= 0) {
            wk->step = MAP_STEP_HIDDEN;
            wk->disp = 0;
            wk->action = SS_OFF;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    case MAP_STEP_HIDDEN:
        break;
    case MAP_STEP_ON_LATER: /* never reached */
        if (--wk->timer <= 0) {
            wk->step = MAP_STEP_STAY;
            setup_MAP_color(wk, 1, Game.selectPlayerNo, wk->rgba);
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    case MAP_STEP_SELECT:
        switch (wk->subStep) {
        case 0:
            if (--wk->timer <= 0) {
                wk->subStep++;
                flash[wk->arg].action = FLASH_START;
                flash[wk->arg].timer = 0;
            }
            break;
        case 1:
            poly4FT[wk->polyNo]->SetRgba(flash[wk->arg].rgba);
            break;
        }
        break;
    case MAP_STEP_ATTACK: /* flashes with FLASH_ATTACK; it starts without a wait, so the colour of FLASH_SELECT is never taken */
        switch (wk->subStep) {
        case 0:
            if (flashState[FLASH_ATTACK] == FLASH_WAIT)
                poly4FT[wk->polyNo]->SetRgba(flash[FLASH_SELECT].rgba);
            else
                poly4FT[wk->polyNo]->SetRgba(flash[FLASH_ATTACK].rgba);
            break;
        }
        break;
    case MAP_STEP_OWN:
        poly4FT[wk->polyNo]->SetRgba(flash[wk->arg].rgba);
        break;
    case MAP_STEP_STAY:
        break;
    }
}

/* Gets the colour of the lord no; wk and kind are not used. */
void cMissionAccomplishment::setup_MAP_color(SSWk *wk, u8 kind, u16 no, VEC &rgba)
{
    for (s16 i = 0; i < 3; i++)
        rgba[i] = stage_map_color_data[no][i];
    rgba[3] = 127.0f;
}

/* An image that moves to its position. No part has this type. */
void cMissionAccomplishment::ss_w_prog_type03(SSWk *wk)
{
    VEC xywh[2]; /* not used */

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            wk->step = SS_STEP_ON;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    case SS_STEP_ON:
        if (wk->request) {
            if (--wk->timer <= 0) {
                wk->step++;
                wk->targetX = ma_type03_speed_data[wk->kind].targetX;
                wk->targetY = ma_type03_speed_data[wk->kind].targetY;
                wk->speed.x = ma_type03_speed_data[wk->kind].speedX;
                wk->speed.y = ma_type03_speed_data[wk->kind].speedY;
                wk->add.x = ma_type03_speed_data[wk->kind].addX;
                wk->add.y = ma_type03_speed_data[wk->kind].addY;
            }
        }
        break;
    case SS_STEP_MOVE:
        if (move_XY(wk) == 0)
            wk->step++;
        break;
    default:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            wk->action = SS_OFF;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

void cMissionAccomplishment::ss_w_prog_type04(SSWk *wk)
{
}

void cMissionAccomplishment::ss_w_prog_type05(SSWk *wk)
{
}

/* A weapon of the character, dark if the player does not have it. No part has this type. */
void cMissionAccomplishment::ss_w_prog_type06(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_ON) {
            if (--wk->timer <= 0) {
                wk->step++;
                if (SELECT_PLAYER.weaponLevel[wk->kind] == 0)
                    SetupDark(wk, 0.2f);
            }
        }
        break;
    case SS_STEP_ON:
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

/* The face of the character and the special attacks. No part has this type. */
void cMissionAccomplishment::ss_w_prog_type07(SSWk *wk)
{
    VEC uv;
    f32 w, h;
    u8 u, v;
    s8 no;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step++;
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
        }
        break;
    case SS_STEP_ON:
        ss_w_get_UV(wk, uv);
        h = uv[3] - uv[1];
        w = uv[2] - uv[0];
        switch (wk->kind) {
        case KIND_FACE:
            wk->step = SS_STEP_END;
            no = Game.selectPlayerNo;
            u = MA_type07_FaceUVData[no][0];
            v = MA_type07_FaceUVData[no][1];
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            wk->step = SS_STEP_END;
            if (SELECT_PLAYER.hasRyuha[wk->kind])
                no = wk->kind;
            else
                no = 6;
            u = MA_type07_TechUVData[no][0];
            v = MA_type07_TechUVData[no][1];
            break;
        }
        uv[0] = u * w;
        uv[1] = v * h;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        ss_w_set_UV(wk, uv);
        ss_w_update(wk->polyKind, wk->polyNo);
        break;
    }
}

/* The words "Total" and "Conquest": each comes in from its side, shrinks to its size, then shakes. */
void cMissionAccomplishment::ss_w_prog_type08(SSWk *wk)
{
    VEC xywh[2]; /* not used */
    VEC move;
    f32 *data;
    f32 rate;

    switch (wk->step) {
    case TITLE_OFF:
        if (wk->action == SS_OFF)
            return;
        wk->step++;
        wk->subStep = TITLE_SIZE_STAY;
        wk->disp = 1;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    case TITLE_WAIT: /* until it is requested */
        if (wk->request) {
            if (--wk->timer <= 0) {
                wk->step++;
                wk->targetX = ma_type03_speed_data[wk->kind].targetX;
                wk->targetY = ma_type03_speed_data[wk->kind].targetY;
                wk->speed.x = ma_type03_speed_data[wk->kind].speedX;
                wk->speed.y = ma_type03_speed_data[wk->kind].speedY;
                wk->add.x = ma_type03_speed_data[wk->kind].addX;
                wk->add.y = ma_type03_speed_data[wk->kind].addY;
            }
        }
        break;
    case TITLE_COME: /* moves to its position */
        if (move_XY(wk) == 0) {
            wk->step++;
            wk->subStep = TITLE_SIZE_STAY;
            wk->animeNo = 0;
            wk->animeCount = 0;
            wk->speed = wk->pos; /* the position around which it shakes */
            shakeParam = MA_ShakeData[wk->kind];
            shakeParam = MA_ShakeData[0]; /* both shake in the same way */
            shake[wk->kind].init(&shakeParam, 2);
        }
        break;
    case TITLE_THERE: /* stays there for a moment */
        if (--wk->timer <= 0) {
            wk->step++;
            wk->request = 0;
            wk->add.x = wk->w; /* its full size, from here on */
            wk->add.y = wk->h;
            data = ma_type08_data[0];
            rate = *data++;
            wk->w = wk->add.x * rate;
            rate = *data++;
            wk->h = wk->add.y * rate;
            rate = *data++;
            wk->targetW = wk->add.x * rate;
            rate = *data++;
            wk->targetH = wk->add.y * rate;
            wk->speedW = *data++;
            wk->speedH = *data++;
            wk->addW = *data++;
            wk->addH = *data++;
        }
        break;
    case TITLE_FALL: /* shrinks to its size */
        if (move_widthXY(wk) == 0) {
            wk->step++;
            wk->subStep = TITLE_SIZE_CHANGE;
            wk->timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_DOWN, 0);
        }
        break;
    case TITLE_DOWN: /* one frame */
        if (--wk->timer <= 0) {
            wk->timer = 60;
            wk->step++;
        }
        break;
    case TITLE_SHAKE: /* shakes for 60 frames */
        shake[wk->kind].shake(move, false);
        wk->pos.x = wk->speed.x + move[0];
        wk->pos.y = wk->speed.y + move[1];
        if (--wk->timer <= 0)
            wk->step++;
        break;
    case TITLE_STAY: /* until it is hidden */
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_END;
            wk->disp = 0;
            wk->action = SS_OFF;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    }
    switch (wk->subStep) {
    case TITLE_SIZE_STAY:
        break;
    case TITLE_SIZE_CHANGE:
        if (move_widthXY(wk) == 0) {
            if (++wk->animeNo >= 4) { /* a slip: the condition is the wrong way round, so the rows after the first one are never used */
                data = ma_type08_data[wk->animeNo];
                rate = *data++;
                wk->w = wk->add.x * rate;
                rate = *data++;
                wk->h = wk->add.y * rate;
                rate = *data++;
                wk->targetW = wk->add.x * rate;
                rate = *data++;
                wk->targetH = wk->add.y * rate;
                wk->speedW = *data++;
                wk->speedH = *data++;
                wk->addW = *data++;
                wk->addH = *data++;
            } else {
                wk->subStep = TITLE_SIZE_END;
            }
        }
        break;
    }
    switch (wk->animeCount) { /* it stays 0 */
    case 0:
        break;
    case 1:
        if (--wk->arg == 0)
            wk->animeCount++;
        break;
    }
}

/* Changes the size of a part towards its target. Returns 0 when it is reached. */
int cMissionAccomplishment::move_widthXY(SSWk *wk)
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

/* The name of the stage of a battle. */
void cMissionAccomplishment::ss_w_prog_type09(SSWk *wk)
{
    static u32 texNo;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        wk->step = SS_STEP_ON;
        /* fall through */
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        } else {
            if (--wk->timer < 0) {
                wk->disp = 1;
                wk->step++;
                texNo = SELECT_PLAYER.battle[wk->kind].no + VRAM_STAGE_NAME;
                poly4FT[wk->polyNo]->SetVramInfo(texNo);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
        }
        break;
    }
}

/* The image of an item or a weapon. No part has this type. */
void cMissionAccomplishment::ss_w_prog_type10(SSWk *wk)
{
    static u32 texNo;
    VEC uv;
    f32 w, h;
    u8 tmp0, tmp1; /* the index and the column of the image; for an item they are the other way round */

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step++;
                wk->request = 1;
                wk->disp = 1;
            }
        }
        break;
    case SS_STEP_ON:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case SS_ON:
                break;
            case SS_OFF:
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                break;
            case SS_ITEM_SET: {
                u8 col;

                wk->action = SS_OFF;
                tmp1 = wk->arg;
                texNo = ma_ItemTexData[tmp1 / 4];
                col = tmp1 % 4;
                ss_w_get_UV(wk, uv);
                h = uv[3] - uv[1];
                w = uv[2] - uv[0];
                tmp0 = MA_type10_ItemUVData[col][0];
                uv[0] = tmp0 * w;
                uv[1] = MA_type10_ItemUVData[col][1] * h;
                uv[2] = uv[0] + w;
                uv[3] = uv[1] + h;
                ss_w_set_UV(wk, uv);
                poly4FT[wk->polyNo]->SetVramInfo(texNo);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            }
            case SS_WEAPON_SET:
                wk->action = SS_OFF;
                tmp0 = wk->arg;
                ss_w_get_UV(wk, uv);
                h = uv[3] - uv[1];
                w = uv[2] - uv[0];
                tmp1 = MA_type10_WeaponUVData[tmp0][0];
                uv[0] = tmp1 * w;
                uv[1] = MA_type10_WeaponUVData[tmp0][1] * h;
                uv[2] = uv[0] + w;
                uv[3] = uv[1] + h;
                ss_w_set_UV(wk, uv);
                ss_w_update(wk->polyKind, wk->polyNo);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            case SS_RELEASE:
                wk->use = 0;
                ss_w_Release(wk->polyKind, wk->polyNo);
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                break;
            }
        }
        break;
    }
}

/* Gives a part the image of an item. Nothing calls it. */
void cMissionAccomplishment::Setup_ItemUV(u16 no, u8 item)
{
    static u32 texNo;
    VEC uv;
    f32 w, h;
    SSWk *wk = &work[no];

    texNo = ma_ItemTexData[item / 4];
    item %= 4;
    ss_w_get_UV(wk, uv);
    h = uv[3] - uv[1];
    w = uv[2] - uv[0];
    uv[0] = MA_type10_ItemUVData[item][0] * w;
    uv[1] = MA_type10_ItemUVData[item][1] * h;
    uv[2] = uv[0] + w;
    uv[3] = uv[1] + h;
    ss_w_set_UV(wk, uv);
    poly4FT[wk->polyNo]->SetVramInfo(texNo);
}

/* The mark on the bar beside a list. No part has this type. */
void cMissionAccomplishment::ss_w_prog_type11(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        wk->request = 0;
        wk->action = SS_OFF;
        /* fall through */
    case SS_STEP_ON:
        if (wk->request && wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            wk->action = SS_OFF;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        } else {
            wk->pos.y = listTop * 2.9264705f + 123.0f;
            wk->pos.x = 546.0f;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* A bar in one colour. No part has this type. */
void cMissionAccomplishment::ss_w_prog_type49(SSWk *wk)
{
    VEC pos[4];

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        /* fall through */
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
        } else {
            pos = barPos[wk->kind];
            for (s16 i = 0; i < 4; i++) {
                pos[i][0] = barPos[wk->kind][i][0] + bg[wk->bgNo].oldXY[0][0];
                pos[i][1] = barPos[wk->kind][i][1] + bg[wk->bgNo].oldXY[0][1] * 0.5f;
            }
            Draw_Poly_2d(pos, MA_BarData[wk->kind].color);
        }
        break;
    }
}

/* A text; letterFade could change its alpha, but is never on. */
void cMissionAccomplishment::ss_w_prog_type50(SSWk *wk)
{
    VEC rgba;
    SSLetterData *data = &ma_letter_pos_data[wk->kind];

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step++;
                wk->disp = 1;
            }
        }
        break;
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
        } else {
            rgba = ma_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba,
                                 cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
        }
        break;
    }
}

/* A number: NUMBER_KIND. */
void cMissionAccomplishment::ss_w_prog_type51(SSWk *wk)
{
    VEC rgba;
    int value;
    SSNumberData *data = &ma_numerical_pos_data[wk->kind];
    u32 no;
    cMsgManager *msg;

    switch (wk->step) {
    case SS_STEP_OFF:
        switch (wk->action) {
        case SS_OFF:
        case SS_RELEASE:
            return;
        case SS_ON:
        default:
            break;
        }
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        switch (wk->kind) {
        /* a sound for the first number of each line */
        case 0:
        case 4:
        case 8:
        case 12:
        case 16:
        case 20:
        case 24:
        case 28:
        case NUMBER_TOTAL_HOUR:
            SndSE.seReq2D(Game.get_core0BankNo(), SE_LETTER, 0);
            break;
        case NUMBER_LEVEL:
        case NUMBER_COMBO:
        case NUMBER_LIFE:
        case NUMBER_ATTACK:
        case NUMBER_DEFENCE:
        case NUMBER_RESULT_LEVEL:
            wk->number.init(&texManager, TEX_NUMBER, data->polyNum, 12, 16, 0, NULL, NUM_TEX_10);
            break;
        }
        /* fall through */
    case SS_STEP_ON:
        if (wk->request) {
            switch (wk->action) {
            case SS_OFF:
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                wk->number.drawOff();
                return;
            case SS_RELEASE:
                wk->use = 0;
                wk->disp = 0;
                wk->number.drawOff();
                wk->number.release();
                return;
            }
        }
        no = wk->kind / 4; /* 0 to 31: hours, minutes, seconds and defeated enemies of each battle */
        switch (wk->kind) {
        case 0:
        case 4:
        case 8:
        case 12:
        case 16:
        case 20:
        case 24:
        case 28:
            value = battleTime[no].hour;
            break;
        case 1:
        case 5:
        case 9:
        case 13:
        case 17:
        case 21:
        case 25:
        case 29:
            value = battleTime[no].min;
            break;
        case 2:
        case 6:
        case 10:
        case 14:
        case 18:
        case 22:
        case 26:
        case 30:
            value = battleTime[no].sec;
            break;
        case 3:
        case 7:
        case 11:
        case 15:
        case 19:
        case 23:
        case 27:
        case 31:
            value = SELECT_PLAYER.battle[no].KONum;
            break;
        case NUMBER_TOTAL_HOUR:
            value = totalTime.hour;
            break;
        case NUMBER_TOTAL_MIN:
            value = totalTime.min;
            break;
        case NUMBER_TOTAL_SEC:
            value = totalTime.sec;
            break;
        case NUMBER_TOTAL_KO:
            value = totalKO;
            break;
        case NUMBER_LEVEL:
        case NUMBER_RESULT_LEVEL:
            value = SELECT_PLAYER.level + 1;
            break;
        case NUMBER_COMBO:
            value = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].comboStockMax;
            value++;
            break;
        case NUMBER_LIFE:
            value = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.life;
            value += Game.plusTotal.life;
            break;
        case NUMBER_ATTACK:
            value = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.attack;
            value += Game.plusTotal.attack;
            break;
        case NUMBER_DEFENCE:
            value = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.defence;
            value += Game.plusTotal.defence;
            break;
        }
        rgba = ma_letter_color_data[data->color];
        if (letterFade.isOn)
            rgba[3] = letterFade.alpha;
        switch (wk->kind) {
        case NUMBER_LEVEL:
        case NUMBER_COMBO:
        case NUMBER_LIFE:
        case NUMBER_ATTACK:
        case NUMBER_DEFENCE:
        case NUMBER_RESULT_LEVEL:
            wk->number.drawInt(value, data->x + 0.0f + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX,
                               data->scaleY, rgba, data->pri, data->isRight, data->digits, data->center, NULL, 0);
            break;
        default:
            msg = &msgManager;
            msg->marginX = 0.5f;
            msg->marginY = -2.0f;
            msg->drawInt(value, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, data->isRight,
                         data->digits, data->center);
            msg->marginX = -2.0f;
            msg->marginY = -2.0f;
            break;
        }
        break;
    }
}

/* A text that does not fade. No part has this type. */
void cMissionAccomplishment::ss_w_prog_type52(SSWk *wk)
{
    VEC rgba;
    SSLetterData *data = &ma_letter_pos_data[wk->kind];

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step++;
                wk->disp = 1;
            }
        }
        break;
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
        } else {
            rgba = ma_letter_color_data[0];
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba,
                                 cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
        }
        break;
    }
}

/* Moves a part towards its target. Returns 0 when it is there. */
int cMissionAccomplishment::move_XY(SSWk *wk)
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
        if (wk->targetY <= wk->pos.y) {
            wk->pos.y = wk->targetY;
            rest--;
        }
    } else {
        if (wk->targetY >= wk->pos.y) {
            wk->pos.y = wk->targetY;
            rest--;
        }
    }
    return rest;
}

/* The left stick counts as the arrow buttons; a held button repeats. */
void cMissionAccomplishment::ss_auto_repeat()
{
    u16 hold = 0;
    u16 stick = 0;

    pad = Sys.pad[PAD_1];
    switch (pauseAction) {
    case SS_PAUSE_BRIGHT_NO_PAD:
        pad.trg = 0;
        pad.on = 0;
        padRepeat = 0;
        break;
    default:
        pad.on &= SCE_PADRright;
        pad.trg &= SCE_PADRright;
        padRepeat = pad.trg;
        break;
    case SS_PAUSE_NONE:
        if (Sys.pad[PAD_1].leftY > SS_STICK_MIN) {
            stick = SCE_PADLup;
            hold = SCE_PADLup;
        } else if (Sys.pad[PAD_1].leftY < -SS_STICK_MIN) {
            stick = SCE_PADLdown;
            hold = SCE_PADLdown;
        }
        if (Sys.pad[PAD_1].leftX > SS_STICK_MIN) {
            stick = SCE_PADLright;
            hold = SCE_PADLright;
        } else if (Sys.pad[PAD_1].leftX < -SS_STICK_MIN) {
            stick = SCE_PADLleft;
            hold = SCE_PADLleft;
        }
        hold |= pad.on & SS_PAD_ARROWS;
        if ((hold & SS_PAD_ARROWS) == 0) {
            padRepeat = pad.trg;
            padRepeatTimer = 0;
            padRepeatStep = SS_REPEAT_START;
        } else {
            switch (padRepeatStep) {
            case SS_REPEAT_START:
                padRepeatStep++;
                padRepeatTimer = SS_REPEAT_FIRST;
                padRepeat = hold;
                break;
            case SS_REPEAT_RUN:
                if (--padRepeatTimer <= 0) {
                    padRepeatTimer = SS_REPEAT_NEXT;
                    padRepeat = pad.on | stick;
                } else {
                    padRepeat = pad.trg;
                }
                break;
            }
        }
        break;
    }
}

/* Replaces a texture and builds the part again. Nothing calls it. */
int cMissionAccomplishment::Substitution_Tex(u8 no, u32 fileNo, u32 newFileNo)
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

/* Sets the brightness of an image, 1.0f = full. */
void cMissionAccomplishment::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* Returns the arrow button of this frame, only one of them. Nothing calls it. */
int cMissionAccomplishment::PickupPadData()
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

/* Moves the layers; the fade for a pause is never requested. */
void cMissionAccomplishment::BG_Control()
{
    s16 i;
    s16 j;
    BGWk *wk;
    SS_XY *xy; /* the position now, followed by those of the last three frames */

    switch (pauseAction) {
    case SS_PAUSE_DARK:
        switch (pauseStep) {
        case SS_PAUSE_START:
            pauseStep = SS_PAUSE_FADE;
            pauseAlpha = 128.0f;
            /* fall through */
        case SS_PAUSE_FADE:
            pauseAlpha -= 12.8f;
            if (pauseAlpha <= 0.0f) {
                pauseAlpha = 0.0f;
                pauseStep = SS_PAUSE_FADE_END;
            }
            break;
        case SS_PAUSE_FADE_END:
            pauseAction = SS_PAUSE_STAY;
            break;
        }
        break;
    case SS_PAUSE_BRIGHT:
    case SS_PAUSE_BRIGHT_PICTURE:
    case SS_PAUSE_BRIGHT_NO_PAD:
        switch (pauseStep) {
        case SS_PAUSE_START:
            pauseStep = SS_PAUSE_FADE;
            break;
        case SS_PAUSE_FADE:
            pauseAction = SS_PAUSE_NONE;
            break;
        }
        break;
    case SS_PAUSE_STAY:
        break;
    }
    for (i = 0; i < BG_MAX; i++) {
        wk = &bg[i];
        wk->isMoving = 0;
        xy = wk->pos;
        for (j = 3; j > 0; j--)
            xy[j] = xy[j - 1];
        if (wk->request) {
            if (--wk->timer > 0)
                return; /* the layers after it wait too */
            wk->request = 0;
            if (wk->action == BG_ACTION_MOVE) {
                wk->step = BG_STEP_MOVE;
                wk->targetX = ma_BG_speed_data[wk->kind].targetX;
                wk->targetY = ma_BG_speed_data[wk->kind].targetY;
                wk->speedX = ma_BG_speed_data[wk->kind].speedX;
                wk->speedY = ma_BG_speed_data[wk->kind].speedY;
                wk->addX = ma_BG_speed_data[wk->kind].addX;
                wk->addY = ma_BG_speed_data[wk->kind].addY;
            }
        }
        switch (wk->step) {
        case BG_STEP_STOP:
            break;
        case BG_STEP_MOVE:
            if (BGmove_XY(wk) == 0)
                wk->step = BG_STEP_STOP;
            else
                wk->isMoving = 1;
            break;
        case BG_STEP_PAD:
            wk->speedX = 0.0f;
            wk->speedY = 0.0f;
            if (pad.on & SCE_PADLleft) {
                wk->x -= 4.0f;
                wk->speedX -= 4.0f;
            }
            if (pad.on & SCE_PADLright) {
                wk->x += 4.0f;
                wk->speedX += 4.0f;
            }
            if (pad.on & SCE_PADLup) {
                wk->y -= 2.0f;
                wk->speedY -= 2.0f;
            }
            if (pad.on & SCE_PADLdown) {
                wk->y += 2.0f;
                wk->speedY += 2.0f;
            }
            break;
        }
    }
}

/* Returns 0 when the layer is at its target. */
int cMissionAccomplishment::BGmove_XY(BGWk *wk)
{
    u8 rest = 2;

    wk->x += wk->speedX;
    wk->y += wk->speedY;
    wk->speedX += wk->addX;
    wk->speedY += wk->addY;
    if (wk->speedX > 0.0f) {
        if (wk->x >= wk->targetX) {
            wk->x = wk->targetX;
            rest--;
        }
    } else {
        if (wk->x <= wk->targetX) {
            wk->x = wk->targetX;
            rest--;
        }
    }
    if (wk->speedY > 0.0f) {
        if (wk->targetY <= wk->y) {
            wk->y = wk->targetY;
            rest--;
        }
    } else {
        if (wk->targetY >= wk->y) {
            wk->y = wk->targetY;
            rest--;
        }
    }
    return rest;
}

/* Layers 5 to 9 slide out or back in, see MOVE_BG. Nothing calls it. */
void cMissionAccomplishment::SetupMoveBG(u8 kind)
{
    s16 i;

    switch (kind) {
    case MOVE_BG_OUT:
        for (i = 5; i < 10; i++) {
            bg[i].request = 1;
            bg[i].action = BG_ACTION_MOVE;
            bg[i].kind = BG_SLIDE_TAB_OUT;
            bg[i].timer = MA_MoveBGTimeData[0][i];
        }
        bg[9].kind = BG_SLIDE_WIDE_TAB_OUT;
        break;
    case MOVE_BG_IN:
        for (i = 5; i < 10; i++) {
            bg[i].request = 1;
            bg[i].action = BG_ACTION_MOVE;
            bg[i].kind = BG_SLIDE_TAB_IN;
            bg[i].timer = MA_MoveBGTimeData[1][i];
        }
        bg[9].kind = BG_SLIDE_WIDE_TAB_IN;
        break;
    }
}

/* The fade of the whole screen: from black, or to black together with the music. */
void cMissionAccomplishment::BlackOut()
{
    f32 pos[4][4];

    blackOut.isBusy = 1;
    switch (blackOut.step) {
    case SSBlackOut::STEP_NONE:
        blackOut.isBusy = 0;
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
            if (isAborted) {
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
            if (--blackOut.timer <= 0) {
                blackOut.timer = 1;
                blackOut.alpha += blackOut.speed;
                if (blackOut.alpha >= SSBlackOut::ALPHA_MAX) {
                    blackOut.step++;
                    blackOut.timer = 15;
                    blackOut.alpha = SSBlackOut::ALPHA_MAX;
                }
            }
            break;
        case SSBlackOut::KIND_BRIGHT:
            if (blackOut.state == SSBlackOut::STATE_START) {
                if (--blackOut.timer <= 0) {
                    blackOut.timer = 1;
                    blackOut.alpha += blackOut.speed;
                    if (blackOut.alpha <= 0) {
                        blackOut.timer = 0;
                        blackOut.step++;
                        blackOut.alpha = 0;
                        blackOut.state = SSBlackOut::STATE_WAIT;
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
            blackOut.state = SSBlackOut::STATE_END;
            blackOut.step = SSBlackOut::STEP_END;
        }
        break;
    case SSBlackOut::STEP_END:
        blackOut.isBusy = 0;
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

/* Fades each flashing colour to its second value and back. */
void cMissionAccomplishment::FlashColorProcessing()
{
    s16 i;
    s16 j;
    s16 rest;
    SSWk *fl;
    SSFlashColor *data;
    f32 *end;
    f32 value;

    for (i = 0; i < FLASH_MAX; i++) {
        fl = &flash[i];
        data = FlashColorData[fl->kind].to;
        flashState[i] = FLASH_WAIT;
        if (fl->action == FLASH_START) {
            if (--fl->timer > 0)
                return; /* the colours after it wait too */
            fl->step = FLASH_STEP_INIT;
            fl->action = SS_OFF;
        }
        flashState[i] = FLASH_RUN;
        switch (fl->step) {
        case FLASH_STEP_INIT:
            fl->step = FLASH_STEP_FORTH;
            end = data[0].rgba;
            for (j = 0; j < 4; j++)
                fl->rgba[j] = *end++;
            fl->speed.x = data[0].speed;
            fl->add.x = data[0].add;
            fl->timer = data[0].timer;
            flashCount[i] = data[1].count;
            break;
        case FLASH_STEP_FORTH:
            if (--fl->timer <= 0) {
                fl->timer = 0;
                end = data[1].rgba;
                rest = 3; /* red, green and blue: how many have not reached their end */
                for (j = 0; j < 3; j++) {
                    fl->rgba[j] += fl->speed.x;
                    value = *end++;
                    if (fl->speed.x < 0.0f) {
                        if (fl->rgba[j] <= value) {
                            fl->rgba[j] = value;
                            rest--;
                        }
                    } else {
                        if (fl->rgba[j] >= value) {
                            fl->rgba[j] = value;
                            rest--;
                        }
                    }
                }
                fl->speed.x += fl->add.x;
                if (rest == 0) {
                    if (flashCount[i] != FLASH_ENDLESS) {
                        if (--flashCount[i] <= 0) {
                            fl->step = FLASH_STEP_END;
                            flashCount[i] = 0;
                            break;
                        }
                    }
                    fl->step = FLASH_STEP_BACK;
                    end = data[1].rgba;
                    for (j = 0; j < 4; j++)
                        fl->rgba[j] = *end++;
                    fl->speed.x = data[1].speed;
                    fl->add.x = data[1].add;
                    fl->timer = data[1].timer;
                }
            }
            break;
        case FLASH_STEP_BACK:
            if (--fl->timer <= 0) {
                fl->timer = 0;
                end = data[0].rgba;
                rest = 3;
                for (j = 0; j < 3; j++) {
                    fl->rgba[j] += fl->speed.x;
                    value = *end++;
                    if (fl->speed.x < 0.0f) {
                        if (fl->rgba[j] <= value) {
                            fl->rgba[j] = value;
                            rest--;
                        }
                    } else {
                        if (fl->rgba[j] >= value) {
                            fl->rgba[j] = value;
                            rest--;
                        }
                    }
                }
                fl->speed.x += fl->add.x;
                if (rest == 0) {
                    if (flashCount[i] != FLASH_ENDLESS) {
                        if (--flashCount[i] <= 0) {
                            fl->step = FLASH_STEP_END;
                            flashCount[i] = 0;
                            break;
                        }
                    }
                    fl->step = FLASH_STEP_FORTH;
                    end = data[0].rgba;
                    for (j = 0; j < 4; j++)
                        fl->rgba[j] = *end++;
                    fl->speed.x = data[0].speed;
                    fl->add.x = data[0].add;
                    fl->timer = data[0].timer;
                }
            }
            break;
        case FLASH_STEP_END:
            flashState[i] = FLASH_END;
            break;
        }
    }
}

/* Plays an effect. correct: the row of ma_eff_correct_data that is added to the position of the part; with 0 the effect is at 0, 0. */
void cMissionAccomplishment::SetupEffect(SSWk *wk, u32 no, s8 priority, u8 correct)
{
    VEC pos;

    if (correct == 0) {
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        pos[3] = 0.0f;
    } else {
        pos[0] = wk->pos.x + ma_eff_correct_data[correct][0];
        pos[1] = wk->pos.y + ma_eff_correct_data[correct][1];
        pos[2] = 0.0f;
        pos[3] = 0.0f;
    }
    playEffectID(no, pos, priority, 0);
}

/* Counts this ending for its difficulty, and adds the cleared stages to those of the gallery. */
void cMissionAccomplishment::UpdateEndingData()
{
    if (Game.data.ending[SELECT_PLAYER.difficulty[Game.mode]][Game.selectPlayerNo] < 0xFF)
        Game.data.ending[SELECT_PLAYER.difficulty[Game.mode]][Game.selectPlayerNo]++;
    Game.data.clearStageGallery |= Game.data.clearStage;
}

/* Nothing calls it. */
void cMissionAccomplishment::CheckDifficultyMax()
{
}

/* Plays an effect on a territory of the map. */
void cMissionAccomplishment::SetupAuraEffect(u32 no, u16 country, s8 priority)
{
    VEC pos;

    pos[0] = MapPointPosData[country][0] + MAAuraEffCorrectData[0];
    pos[1] = MapPointPosData[country][1] + MAAuraEffCorrectData[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    playEffectID(no, pos, priority, 0);
}

/* The effects and movements that start some time after they were requested, see TIMING_KIND. */
void cMissionAccomplishment::TimingPrpcessing()
{
    s16 i;
    s16 j;
    SSWk *wk;

    for (i = 0; i < TIMING_MAX; i++) {
        wk = &timing[i];
        switch (wk->step) {
        case TIMING_OFF:
            break;
        case TIMING_RUN:
            if (--wk->timer < 0) {
                switch (wk->kind) {
                case TIMING_CONQUEST:
                    wk->step = TIMING_OFF;
                    for (j = 0; j < COUNTRY_MAX; j++)
                        SetupAuraEffect(EFFECT_CONQUEST_END, j, 1);
                    timing[TIMING_MAP].step = TIMING_RUN;
                    timing[TIMING_MAP].timer = 35;
                    break;
                case TIMING_MAP:
                    wk->step = TIMING_OFF;
                    bg[BG_MAP].request = 1;
                    bg[BG_MAP].action = BG_ACTION_MOVE;
                    bg[BG_MAP].kind = 0; /* the map moves down by 70 pixels */
                    bg[BG_MAP].timer = 0;
                    break;
                }
            }
            break;
        }
    }
}
