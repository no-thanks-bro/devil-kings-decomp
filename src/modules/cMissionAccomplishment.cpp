/* The end of a story: the map with the countries, the result of every battle, then the movies of the ending. */
#include "cMissionAccomplishment.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cADX.h"
#include "cEffSys.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdStrManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cMovie.h"
#include "cPlCtrl.h"
#include "cSndSE.h"
#include "cVram.h"
#include "global.h"
#include "libpad.h"
#include "main_sub.h"
#include "include_asm.h"

/* Numbers of files, sounds and effects */
enum
{
    FILE_MISSION_ID = 0x12F,
    TEX_NAME = 0x153,       /* these three are there once for each character */
    TEX_NAME_SHADOW = 0x297, /* GUESS */
    TEX_NAME_BACK = 0x2A7,  /* GUESS */
    FILE_MSG = 0x4C6,
    FILE_MSG_REPLACE = 0x4C7,
    FILE_MSG_FONT = 0x4C8,
    FILE_MSG_ASCII = 0x4C9,
    FILE_MSG_TEX = 0x4CA,
    MOVIE_ENDING = 3,
    STREAM_RESULT = 2,
    STREAM_ENDING = 0xB1,
    SE_LETTER = 12,
    SE_MAP = 50,
    EFFECT_TITLE = 0x4AE
};

enum
{
    EXIT_END = 99,       /* exitStep */
    COUNTRY_FLASH = 7,     /* actions of a country on the map */
    COUNTRY_HELD = 8,      /* in the colour of the lord who had it */
    COUNTRY_FLASH_ALL = 9,
    FLASH_START = 6,       /* action of flash[] */
    FLASH_END = 2,         /* flashState[] */
    FRAME_SEC = 60,
    FRAME_MIN = 60 * FRAME_SEC,
    FRAME_HOUR = 60 * FRAME_MIN
};

extern SSPolyData mission_accomplishment_poly_data[];
extern s16 uso_eff_time_data[2]; /* what the timer shows when the effect and the voice begin */
extern u32 WinVoiceData[PLAYER_MAX];
extern u32 EndingMovieData[PLAYER_MAX];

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
    Game.SetupPlusParameterW(Game.selectPlayerNo, Game.data.player[Game.selectPlayerNo].wepNo);
    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        u8 item = Game.data.player[Game.selectPlayerNo].item[i];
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
    blackOut.isMovie = 0;
    isReleased = 0;
    bg[3].y += 500.0f;
    for (s16 no = 0; no < PLAYER_MAX; no++) {
        for (i = 0; i < PL_WEAPON_MAX; i++)
            Game.weaponData[no][i].level = Game.data.player[no].weaponLevel[i];
        PlCtrl.set_wepBaseData_ID(no, Game.weaponData[no]);
    }
    for (i = 0; i < TIMING_MAX; i++) {
        timing[i].kind = i;
        timing[i].step = 0;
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
        if (Game.selectPlayerNo != 1) {
            loadId.setNoLoadTexture(TEX_NAME);
            loadId.setNoLoadTexture(TEX_NAME_BACK);
            loadId.setNoLoadTexture(TEX_NAME_SHADOW);
            loadId.loadReplaceTexture(TEX_NAME, Game.selectPlayerNo + TEX_NAME - 1, &texManager);
            loadId.loadReplaceTexture(TEX_NAME_BACK, Game.selectPlayerNo + TEX_NAME_BACK - 1, &texManager);
            loadId.loadReplaceTexture(TEX_NAME_SHADOW, Game.selectPlayerNo + TEX_NAME_SHADOW - 1, &texManager);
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
                wk->x = xywh[0];
                wk->y = xywh[1];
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
        field_0xfa00[j] = 0;
    bit = 1;
    for (i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (Game.data.player[Game.selectPlayerNo].countryFlag & bit) {
            work[WORK_COUNTRY + i].request = 1;
            work[WORK_COUNTRY + i].action = COUNTRY_HELD;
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
    xywh[0] = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.life / 80000.0f * 130.0f;
    xywh[1] = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.attack / 3000.0f * 130.0f;
    xywh[2] = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.defence / 3000.0f * 130.0f;
    for (i = 0; i < 3; i++) {
        work[WORK_LEVEL_BAR + i].action = SS_ON;
        work[WORK_LEVEL_BAR + i].w = xywh[i];
    }
    for (i = 0; i < 5; i++) {
        work[WORK_80 + i].action = SS_ON;
        work[WORK_80 + i].timer = 0;
    }
    work[WORK_13].action = SS_ON;
    work[WORK_TITLE].action = SS_ON;
    work[WORK_EXP_BAR].w = Game.expBarW;
    blackOut.state = SSBlackOut::STATE_START;
    field_0xfd00 = 0;
    field_0xfd08 = 0;
    letterFade.isOn = 0;
    for (i = 0; i < FLASH_MAX; i++) {
        SSWk *fl = &flash[i];
        fl->no = i;
        fl->kind = i;
        flashState[i] = 0;
    }
    wk = &flash[4];
    wk->kind = Game.selectPlayerNo + 4;
    if (Game.data.player[Game.selectPlayerNo].battleNum[Game.mode] >= BATTLE_MAX)
        Game.data.player[Game.selectPlayerNo].battleNum[Game.mode] = BATTLE_MAX;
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

void cMissionAccomplishment::move()
{
    SSWk *wk;
    int bit;
    s16 i;

    switch (moveStep) {
    case 0:
        moveStep++;
        timer = 90;
        break;
    case 1:
        if (--timer <= 0) {
            moveStep++;
            seTimer = 1;
            timer = 60;
            for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (Game.data.player[Game.selectPlayerNo].countryFlag & bit) {
                    work[WORK_COUNTRY + i].request = 1;
                    work[WORK_COUNTRY + i].action = COUNTRY_FLASH;
                    work[WORK_COUNTRY + i].timer = 0;
                    flash[2].action = FLASH_START;
                    flash[2].timer = 0;
                }
            }
        }
        break;
    case 2:
        if (flashState[2] == FLASH_END) {
            bit = 1;
            moveStep++;
            timer = 40;
            timing[0].step = 1;
            timing[0].timer = 10;
            for (i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (Game.data.player[Game.selectPlayerNo].countryFlag & bit) {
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
    case 3:
        if (--timer <= 0) {
            moveStep++;
            timer = 60;
            flash[4].action = FLASH_START;
            flash[4].timer = 0;
            for (i = 0; i < COUNTRY_MAX; i++) {
                work[WORK_COUNTRY + i].request = 1;
                work[WORK_COUNTRY + i].action = COUNTRY_FLASH_ALL;
                work[WORK_COUNTRY + i].timer = 0;
            }
            work[WORK_NAME_BACK].request = 1;
            work[WORK_NAME_BACK].action = SS_FADE_IN;
            work[WORK_NAME_BACK].timer = 0;
            work[WORK_NAME_BACK].alpha = 0.0f;
            work[WORK_NAME_BACK].alphaSpeed = 1.6f;
            work[WORK_NAME_BACK].alphaMax = 128.0f;
            work[WORK_NAME].request = 1;
            work[WORK_NAME].action = SS_FADE_IN;
            work[WORK_NAME].timer = 20;
            work[WORK_NAME].alpha = 0.0f;
            work[WORK_NAME].alphaSpeed = 1.6f;
            work[WORK_NAME].alphaMax = 128.0f;
            work[WORK_NAME_SHADOW].request = 1;
            work[WORK_NAME_SHADOW].action = SS_FADE_IN;
            work[WORK_NAME_SHADOW].timer = 0;
            work[WORK_NAME_SHADOW].alpha = 0.0f;
            work[WORK_NAME_SHADOW].alphaSpeed = 1.6f;
            work[WORK_NAME_SHADOW].alphaMax = 128.0f;
            work[WORK_NAME_SHADOW].w = 562.0f;
            work[WORK_NAME_SHADOW].h = 498.0f;
        }
        break;
    case 4:
        if (--timer <= 0) {
            moveStep++;
            timer = 90;
            for (i = 0; i < 2; i++) {
                work[WORK_69 + i].request = 1;
                work[WORK_69 + i].action = SS_ON;
                work[WORK_69 + i].timer = 30;
            }
        }
        break;
    case 5:
        if (--timer <= 0) {
            moveStep++;
            timer = 300;
            flash[4].action = FLASH_START;
            flash[4].timer = 0;
        }
        break;
    case 6:
        timer--;
        if (timer == uso_eff_time_data[0]) {
            SetupEffect(wk, EFFECT_TITLE, 12, 0);
            bg[4].y += 500.0f;
        }
        if (timer == uso_eff_time_data[1])
            Adx.changeStream(cADX::PURPOSE_EVENT, WinVoiceData[Game.selectPlayerNo], 0, 0, 0, 100, 100.0f, 0.0f);
        if (CheckVoiceFinish() && timer <= 0) {
            moveStep++;
            timer = 60;
        }
        break;
    case 7:
        if (--timer <= 0) {
            moveStep++;
            blackOut.step = SSBlackOut::STEP_INIT;
            blackOut.kind = SSBlackOut::KIND_DARK;
            blackOut.state = SSBlackOut::STATE_WAIT;
            blackOut.isMovie = 0;
        }
        break;
    case 8:
        if (blackOut.state == SSBlackOut::STATE_END) {
            step = STEP_SCORE;
            moveStep = 0;
            moveSubStep = 0;
            timer = 20;
            for (i = 0; i < 45; i++) {
                work[WORK_MAP + i].request = 1;
                work[WORK_MAP + i].action = SS_OFF;
                work[WORK_MAP + i].timer = 0;
            }
            for (i = 0; i < 5; i++) {
                work[WORK_80 + i].request = 1;
                work[WORK_80 + i].action = 4;
            }
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            Adx.changeStream(cADX::PURPOSE_BGM, STREAM_RESULT, 0, 0, 0, 100, 100.0f, 0.0f);
        }
        break;
    }
    move_ss_work();
}

int cMissionAccomplishment::CheckVoiceFinish()
{
    cADX::ADXT_CHANNEL channel = Adx.getChannelByPurpose(cADX::PURPOSE_EVENT);

    if (Adx.stream[channel].fileNo == WinVoiceData[Game.selectPlayerNo] && Adx.isAlive(channel))
        return 0;
    return 1;
}

void cMissionAccomplishment::score_move()
{
    u32 frame;
    s16 delay;
    s16 i;

    switch (moveStep) {
    case 0:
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
            for (i = 0; i < Game.data.player[Game.selectPlayerNo].battleNum[Game.mode]; i++) {
                totalKO += Game.data.player[Game.selectPlayerNo].battle[i].KONum;
                frame = Game.data.player[Game.selectPlayerNo].battle[i].frame;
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
    case 1:
        moveStep = 2;
        timer = 1200;
        bg[3].y -= 500.0f;
        for (i = 0, delay = 50; i < Game.data.player[Game.selectPlayerNo].battleNum[Game.mode]; i++, delay += 8) {
            work[WORK_BATTLE + i].request = 1;
            work[WORK_BATTLE + i].action = SS_ON;
            work[WORK_BATTLE + i].timer = delay;
        }
        work[WORK_TOTAL].request = 1;
        work[WORK_TOTAL].action = SS_ON;
        work[WORK_TOTAL].timer = delay + 10;
        for (i = 0, delay = 50; i < Game.data.player[Game.selectPlayerNo].battleNum[Game.mode] * 2; i += 2, delay += 8) {
            work[WORK_BATTLE_SCORE + i].request = 1;
            work[WORK_BATTLE_SCORE + i].action = SS_ON;
            work[WORK_BATTLE_SCORE + i].timer = delay;
            work[WORK_BATTLE_SCORE + 1 + i].request = 1;
            work[WORK_BATTLE_SCORE + 1 + i].action = SS_ON;
            work[WORK_BATTLE_SCORE + 1 + i].timer = delay;
        }
        work[WORK_TOTAL_SCORE].request = 1;
        work[WORK_TOTAL_SCORE].action = SS_ON;
        work[WORK_TOTAL_SCORE].timer = delay + 10;
        work[WORK_TOTAL_SCORE + 1].request = 1;
        work[WORK_TOTAL_SCORE + 1].action = SS_ON;
        work[WORK_TOTAL_SCORE + 1].timer = delay + 10;
        for (i = 0, delay = 50; i < Game.data.player[Game.selectPlayerNo].battleNum[Game.mode] * 4; i += 4, delay += 8) {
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
    case 2:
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

void cMissionAccomplishment::LetterAlphaTransaction()
{
    switch (letterFade.action) {
    case 0:
        break;
    case 1:
        letterFade.isAlpha = 1;
        letterFade.alpha += 6.4f;
        if (letterFade.alpha >= 128.0f) {
            letterFade.alpha = 128.0f;
            letterFade.action = 0;
        }
        break;
    case 2:
        letterFade.isAlpha = 1;
        letterFade.alpha -= 6.4f;
        if (letterFade.alpha <= 0.0f) {
            letterFade.alpha = 0.0f;
            letterFade.action = 0;
        }
        break;
    }
}

int cMissionAccomplishment::SearchTargetLevel()
{
    for (u8 level = Game.data.player[Game.selectPlayerNo].level; level < PL_LEVEL_MAX; level++) {
        if (Game.levelData[Game.selectPlayerNo][level].exp > Game.data.player[Game.selectPlayerNo].exp + addExp)
            return level;
    }
    return PL_LEVEL_MAX - 1;
}

/* The length of the bar for exp, from the last level to the next one. */
f32 cMissionAccomplishment::Setup1stExpBar(u32 exp, u8 level)
{
    f32 value[2]; /* the whole bar, its part */

    if (level == 0) {
        value[1] = exp;
        value[0] = Game.levelData[Game.selectPlayerNo][level].exp;
        expBarScale = 280.0f / value[0];
        return expBarScale * value[1];
    }
    if (level >= PL_LEVEL_MAX - 1)
        return 280.0f;
    value[1] = exp - Game.levelData[Game.selectPlayerNo][level - 1].exp;
    value[0] = Game.levelData[Game.selectPlayerNo][level].exp - Game.levelData[Game.selectPlayerNo][level - 1].exp;
    expBarScale = 280.0f / value[0];
    return expBarScale * value[1];
}

void cMissionAccomplishment::Setup_Cursor_Pos(u8 no, f32 x, f32 y)
{
    VEC xywh;
    SSWk *wk = &work[no];

    ss_w_get_XYWH(wk, xywh);
    xywh[0] = x;
    xywh[1] = y;
    ss_w_set_XYWH(wk, xywh);
}

void cMissionAccomplishment::release()
{
    s16 i;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (exitStep) {
    case 0:
        switch (Movie.getStatus()) {
        case cMovie::STATUS_NONE:
        case cMovie::STATUS_STOP:
            exitStep = 70;
            if (!blackOut.isBusy) {
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_WAIT;
                blackOut.isMovie = 1;
            }
            break;
        default:
            if (!blackOut.isBusy) {
                exitStep = 60;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.isMovie = 0;
            }
            break;
        }
        break;
    case 60:
        if (blackOut.state == SSBlackOut::STATE_END) {
            exitStep = 61;
            Movie.stopMovie();
        }
        break;
    case 61:
        switch (Movie.getStatus()) {
        case cMovie::STATUS_NONE:
        case cMovie::STATUS_STOP:
            exitStep = 70;
            break;
        }
        break;
    case 70:
        if (blackOut.state == SSBlackOut::STATE_END) {
            exitStep = 71;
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
                for (i = 0; i < 42; i++) {
                    work[WORK_80 + i].request = 1;
                    work[WORK_80 + i].action = 4;
                }
                for (i = 0; i < 18; i++) {
                    work[WORK_BATTLE_SCORE + i].request = 1;
                    work[WORK_BATTLE_SCORE + i].action = SS_OFF;
                }
                msgManager.release();
                commonRelease();
                move_ss_work();
            }
        }
        break;
    case 71:
        if (--timer <= 0)
            exitStep = EXIT_END;
        break;
    }
}

INCLUDE_ASM(exit__22cMissionAccomplishment);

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
            xywh[0] = wk->x + bg[wk->bgNo].x;
            xywh[1] = wk->y + bg[wk->bgNo].y;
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

void cMissionAccomplishment::ss_w_SetCenter(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->SetCenterXYWH(0x11);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetCenterXYWH(0x11);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->SetCenterXYWH(0x11);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetCenterXYWH(0x11);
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

/* A picture that is there from the start. */
void cMissionAccomplishment::ss_w_prog_type00(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        if (--wk->timer < 0) {
            wk->action = SS_OFF;
            wk->request = 0;
            wk->step++;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    case 1:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case SS_FADE_OUT:
                wk->step = 2;
                wk->action = SS_OFF;
                wk->alpha = 128.0f;
                FadeOut_Alpha(wk, wk->alpha);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            case SS_FADE_IN:
                wk->step = 3;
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
    case 2:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= 0.0f) {
                wk->step = 0;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    case 3:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha += wk->alphaSpeed;
            if (wk->alpha >= 128.0f) {
                wk->step = 1;
                FadeOut_Alpha(wk, 128.0f);
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    }
}

/* A picture that comes when it is asked for. */
void cMissionAccomplishment::ss_w_prog_type01(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        if (wk->request && wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step++;
                if (wk->action != SS_FADE_IN)
                    FadeOut_Alpha(wk, 128.0f);
            }
        }
        break;
    case 1:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->step = 2;
            wk->action = SS_OFF;
            wk->timer = 0;
            wk->alpha = 128.0f;
            FadeOut_Alpha(wk, wk->alpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->step = 3;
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
                if (wk->kind == 99)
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
    case 2:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= 0.0f) {
                wk->step = 0;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    case 3:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha += wk->alphaSpeed;
            if (wk->alpha >= wk->alphaMax) {
                wk->step = 1;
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

INCLUDE_ASM(ss_w_prog_type02__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(setup_MAP_color__22cMissionAccomplishmentP4SSWkUcUsRA3_f);

INCLUDE_ASM(ss_w_prog_type03__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type04__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type05__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type06__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type07__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type08__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(move_widthXY__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type09__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type10__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(Setup_ItemUV__22cMissionAccomplishmentUsUc);

INCLUDE_ASM(ss_w_prog_type11__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type49__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type50__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type51__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_w_prog_type52__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(move_XY__22cMissionAccomplishmentP4SSWk);

INCLUDE_ASM(ss_auto_repeat__22cMissionAccomplishment);

INCLUDE_ASM(Substitution_Tex__22cMissionAccomplishmentUcUiUi);

INCLUDE_ASM(SetupDark__22cMissionAccomplishmentP4SSWkf);

INCLUDE_ASM(PickupPadData__22cMissionAccomplishment);

INCLUDE_ASM(BG_Control__22cMissionAccomplishment);

INCLUDE_ASM(BGmove_XY__22cMissionAccomplishmentP4BGWk);

INCLUDE_ASM(SetupMoveBG__22cMissionAccomplishmentUc);

INCLUDE_ASM(BlackOut__22cMissionAccomplishment);

INCLUDE_ASM(FlashColorProcessing__22cMissionAccomplishment);

INCLUDE_ASM(SetupEffect__22cMissionAccomplishmentP4SSWkUiScUc);

INCLUDE_ASM(UpdateEndingData__22cMissionAccomplishment);

INCLUDE_ASM(CheckDifficultyMax__22cMissionAccomplishment);

INCLUDE_ASM(SetupAuraEffect__22cMissionAccomplishmentUiUsSc);

INCLUDE_ASM(TimingPrpcessing__22cMissionAccomplishment);
