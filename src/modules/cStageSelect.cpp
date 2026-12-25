/* The map screen of the story mode. It shows the battles between the other lords and the attacks on the player; then
   the player chooses which lord to attack. The weapon select screen follows. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cStageSelect.h"
#include "cADX.h"
#include "cEffSys.h"
#include "emlSe.h"
#include "emlTsb.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cPlCtrl.h"
#include "cPlayerSelect.h"
#include "cRoomResult.h"
#include "cSndSE.h"
#include "cTitle.h"
#include "cVoice.h"
#include "cVram.h"
#include "global.h"
#include "libpad.h"
#include "main.h"
#include "main_sub.h"
#include "pad.h"
#include "sub_draw.h"

/* Numbers of files, sounds, effects and texts */
enum
{
    FILE_STAGE_SELECT_ID = 0x123,
    FILE_PL_PICTURE = 0x153, /* the image of LORD_MASAMUNE, which the file of the screen names, but no part
                                shows; the files of the other characters follow the same order */
    FILE_TITLE = 0x24D,      /* a smaller title of the first stage. The file of this screen names another one, so that
                                setNoLoadTexture() finds nothing. */
    FILE_MSG_TOP = 0x4AB,
    FILE_MSG_FONT = 0x4AF,
    SE_MSG = 2,
    SE_TITLE = 0x26,
    SE_WARNING = 0x28,
    SE_CONQUEST = 0x32,
    SE_CONQUEST_END = 0x34,
    SE_CPU_BATTLE_END = 0x36,
    SE_MSG_2 = 0x10,
    STREAM_CPU_BATTLE = 0xBC7,
    SE_SLIDE = 0x20, /* the lords slide in */
    EFFECT_AURA = 0x4E2,
    EFFECT_AURA_HOUJO = 0x4E3,
    EFFECT_AURA_ODA = 0x4E4,
    EFFECT_CONQUEST = 0x4E5,
    EFFECT_CONQUEST_END = 0x4E6,
    /* The texts over the map. Those of the battles between AI lords: MSG_LORD_MAX texts for each attacker,
       one for each defender. The first ones are like "Lark's army has invaded Azure Dragon's territory." */
    MSG_LORD_MAX = 15,
    MSG_CPU_BATTLE_END = 210, /* "Azure Dragon defeated." */
    MSG_DEFEATED = 420,       /* the same for the lord whom the player has defeated */
    MSG_SUBJUGATED = 440,     /* "Lark's territory subjugated." */
    MSG_ATTACK_1 = 500,       /* "An unknown enemy approaches." */
    MSG_ATTACK_2 = 501,
    MSG_HONNOUJI_2_1 = 502,   /* "Reaper has betrayed his Lord!" */
    MSG_HONNOUJI_2_2 = 503,
    MSG_HONNOUJI_1 = 504,     /* "Let the banquet of death begin." */
    MSG_HONNOUJI_2 = 505,
    MSG_SHINGEN_FLED = 555, /* "Red Minotaur's army has fled.": he has lost one of his two territories */
    MSG_SHINGEN_PART = 556,
    MSG_CPU_COUNTER = 600, /* the same two groups again, but the loser has attacked first: "Azure Dragon's army has
                              attacked Lark's territory." */
    MSG_DEFENDED = 520, /* "Successfully defended homeland." */
    MSG_EMPTY = 521     /* a text without words */
};

/* Textures in the file */
enum
{
    TEX_PANEL = 9, /* the image of each STAGE_PLACE */
    TEX_NUMBER = 61
};

enum
{
    DATA_TITLE = 114 /* the PolyData of WORK_TITLE */
};

#define PL_LEVEL_PARAM Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param

#define COUNTRY_ALL ((1 << COUNTRY_MAX) - 1) /* one bit per territory */

/* Starts or stops an effect on request. */
#define EFFECT_REQUEST(wk) \
    if ((wk)->request == 1) { \
        (wk)->request = 0; \
        switch ((wk)->action) { \
        case SS_ON: \
            (wk)->step = SS_STEP_ON; \
            (wk)->disp = 1; \
            (wk)->timer = 0; \
            break; \
        case SS_OFF: \
            (wk)->step = SS_STEP_OFF; \
            (wk)->disp = 0; \
            break; \
        } \
    }

cStageSelect::cStageSelect() : step(STEP_INIT)
{
}

cStageSelect::~cStageSelect()
{
}

/* Returns 1 when the screen is finished. */
int cStageSelect::execute()
{
    int end = 0;
    s16 i;

    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    ss_auto_repeat();
    if (step != STEP_INIT) {
        msgManager.startMsg();
        grIdStrManager->InitFrame();
    }
    ControlAsyncLoad();
    BG_Control();
    selectWk.step = SS_STEP_OFF;
    switch (step) {
    case STEP_INIT:
        init();
        break;
    case STEP_AFTER_RESULT:
    case STEP_AFTER_RESULT_2:
        after_result_main();
        break;
    case STEP_AFTER_DEFENCE:
        after_defence_main();
        break;
    case STEP_CPU_BATTLE:
        cpu_battle_main();
        break;
    case STEP_DEFENCE:
        defence_main();
        break;
    case STEP_HONNOUJI:
    case STEP_HONNOUJI_2:
        honnouji_main();
        break;
    case STEP_BEFORE:
        before_main();
        break;
    case STEP_MAIN:
        main();
        break;
    case STEP_EXIT:
        exit();
        break;
    case STEP_RELEASE:
        release();
        end = blackOut.state == SSBlackOut::STATE_END;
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
    for (i = 0; i < 1; i++) {
        if (msg[i].use == 1) {
            msg[i].timer--;
            if (msg[i].timer <= 0) {
                VEC rgba;
                SSLetterData *data;

                msg[i].timer = 0;
                data = &ss_msg_pos_data[msg[i].posNo];
                rgba = ss_letter_color_data[data->color];
                if (msg[i].fade.isOn)
                    rgba[3] = msg[i].fade.alpha;
                msgManager.drawMsgID(msg[i].no, data->x, data->y, data->scaleX, data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
            }
        }
    }
    LetterAlphaTransaction();
    FlashColorProcessing();
    if (step != STEP_RELEASE) {
        AuraProcessing();
        SelectProcessing();
        DecideProcessing();
        ConquestProcessing();
        FireProcessing();
        Warning_SE();
    }
    return end;
}

/* The fire on the territories of the lord who was attacked, or on the player's own. */
void cStageSelect::FireProcessing()
{
    SSWk *wk = &fireWk;
    s16 i;
    u32 bit;

    EFFECT_REQUEST(wk);
    switch (wk->step) {
    case SS_STEP_OFF:
        break;
    case SS_STEP_ON:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->timer = 3;
            switch (wk->kind) {
            case FIRE_TARGET:
                for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                    if (generalBackup[cpuTargetNo].countryFlag & bit)
                        SetupFireEffect(0, i, 6);
                }
                break;
            case FIRE_PLAYER:
                for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                    if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & bit)
                        SetupFireEffect(0, i, 6);
                }
                break;
            }
        }
        break;
    }
}

/* The glow on the territories of the player, of Houjo and of the Oda, each in its own colour. */
void cStageSelect::AuraProcessing()
{
    s16 n;
    s16 i;
    u32 bit;

    for (n = 0; n < AURA_MAX; n++) {
        SSWk *wk = &auraWk[n];

        EFFECT_REQUEST(wk);
        switch (wk->step) {
        case SS_STEP_OFF:
            break;
        case SS_STEP_ON:
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 24;
                switch (wk->kind) {
                case AURA_PLAYER:
                    for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                        if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & ~conquestFlag & bit) {
                            if (!CheckODATroops3(Game.selectPlayerNo))
                                SetupAuraEffect(EFFECT_AURA, i, 23);
                            else
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                        }
                    }
                    break;
                case AURA_HOUJO:
                    for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                        if (SELECT_PLAYER.resultLord[Game.mode] == LORD_HOUJO) {
                            if (conquestFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_HOUJO, i, 23);
                        } else {
                            if (SELECT_PLAYER.general[LORD_HOUJO].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_HOUJO, i, 23);
                        }
                    }
                    break;
                case AURA_ODA:
                    for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                        if (SELECT_PLAYER.resultLord[Game.mode] == LORD_NOBUNAGA) {
                            if (conquestFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                            if (SELECT_PLAYER.general[LORD_TOSHIIE].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                            if (SELECT_PLAYER.general[LORD_MITSUHIDE].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                        } else {
                            if (SELECT_PLAYER.general[LORD_NOBUNAGA].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                            if (SELECT_PLAYER.general[LORD_TOSHIIE].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                            if (SELECT_PLAYER.general[LORD_MITSUHIDE].countryFlag & bit)
                                SetupAuraEffect(EFFECT_AURA_ODA, i, 23);
                        }
                    }
                    break;
                }
            }
            break;
        }
    }
}

/* The distance of the effect from the point of its territory */
f32 AuraEffCorrectData[2] = { 6.0f, 6.0f };

/* Plays an effect on a territory. */
void cStageSelect::SetupAuraEffect(u32 no, u16 country, s8 priority)
{
    VEC pos;

    pos[0] = MapPointPosData[country][0] + AuraEffCorrectData[0];
    pos[1] = MapPointPosData[country][1] + AuraEffCorrectData[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    playEffectID(no, pos, priority, 0);
}

/* The effect on each territory that was just won */
void cStageSelect::ConquestProcessing()
{
    s16 i;
    SSWk *wk;

    for (i = 0; i < COUNTRY_MAX; i++) {
        wk = &conquestWk[i];
        EFFECT_REQUEST(wk);
        switch (wk->step) {
        case SS_STEP_OFF:
            break;
        case CONQUEST_GLOW_1: /* the effect, three times */
        case CONQUEST_GLOW_2:
        case CONQUEST_GLOW_3:
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 30;
                wk->step++;
                SetupAuraEffect(EFFECT_CONQUEST, wk->kind, 23);
            }
            break;
        case CONQUEST_GLOW_LAST: /* a different effect at the end */
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 1;
                wk->step++;
                SetupAuraEffect(EFFECT_CONQUEST_END, wk->kind, 23);
            }
            break;
        case CONQUEST_WAIT:
            wk->timer--;
            if (wk->timer <= 0) {
                wk->step = SS_STEP_OFF;
                conquestFlag = 0;
            }
            break;
        }
    }
}

/* The effect on the territories of the lord under the cursor */
void cStageSelect::SelectProcessing()
{
    SSWk *wk = &selectWk;
    s16 i;
    u32 bit;

    switch (wk->step) {
    case SS_STEP_OFF:
        break;
    case SS_STEP_ON:
        wk->timer--;
        if (wk->timer <= 0) {
            for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.general[selectLord].countryFlag & bit)
                    SetupAuraEffect(EFFECT_CONQUEST, i, 23);
                wk->timer = 30;
            }
        }
        break;
    }
}

/* The same effect six times once the lord is chosen; nothing starts it */
void cStageSelect::DecideProcessing()
{
    SSWk *wk = &decideWk;
    s16 i;
    u32 bit;

    switch (wk->step) {
    case SS_STEP_OFF:
        break;
    case DECIDE_GLOW_1: /* the effect, six times */
    case DECIDE_GLOW_2:
    case DECIDE_GLOW_3:
    case DECIDE_GLOW_4:
    case DECIDE_GLOW_5:
    case DECIDE_GLOW_6:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->step++;
            for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.general[selectLord].countryFlag & bit)
                    SetupAuraEffect(EFFECT_CONQUEST, i, 23);
                wk->timer = 10;
            }
        }
        break;
    case DECIDE_END:
        wk->step = SS_STEP_OFF;
        break;
    }
}

#define GAUGE_SET(gauge) \
    gauge[0] = PL_LEVEL_PARAM.life / GAUGE_LIFE_MAX * GAUGE_W; \
    gauge[1] = PL_LEVEL_PARAM.attack / GAUGE_ATTACK_MAX * GAUGE_W; \
    gauge[2] = PL_LEVEL_PARAM.defence / GAUGE_DEFENCE_MAX * GAUGE_W; \
    for (i = 0; i < 3; i++) { \
        work[WORK_GAUGE_LEVEL + i].action = SS_ON; \
        work[WORK_GAUGE_LEVEL + i].w = gauge[i]; \
    }

/* Builds the screen. Game.stageSelectStart decides the first step. */
void cStageSelect::init()
{
    VEC xywh;
    s16 i;
    s16 j;
    u32 bit;
    SSWk *wk;

    wk = work;
    isCountryStay = 0;
    selectCountryFlag = 0;
    blackOut.step = SSBlackOut::STEP_INIT;
    blackOut.kind = SSBlackOut::KIND_BRIGHT;
    blackOut.state = SSBlackOut::STATE_WAIT;
    for (j = 0; j < PLAYER_MAX; j++) {
        for (i = 0; i < PL_WEAPON_MAX; i++)
            Game.weaponData[j][i].level = Game.data.player[j].weaponLevel[i];
        PlCtrl.set_wepBaseData_ID(j, Game.weaponData[j]);
    }
    isCpuAnywhere = 0;
    Game.isWarResetUnsaved[Game.selectPlayerNo] = 0;
    commonInit();
    Sys.work = Sys.workNow;
    Set_bg_mode(1, 0, 0, 0);
    ss_w_setup_init_data();
    cVram_work.initIDMap();
    texManager.clear();
    SS_POLY_REQUEST();
    if (loadId.load(FILE_STAGE_SELECT_ID)) {
        texManager.init(loadId.getTexHeader()->num);
        if (Game.selectPlayerNo != LORD_MASAMUNE) {
            loadId.setNoLoadTexture(FILE_PL_PICTURE);
            loadId.loadReplaceTexture(FILE_PL_PICTURE, FILE_PL_PICTURE - 1 + Game.selectPlayerNo, &texManager);
        }
    }
    loadId.setNoLoadTexture(FILE_TITLE);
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
    cMsgManager *msgMan = &msgManager;
    msgMan->init(0);
    msgMan->priority = 1;
    msgMan->loadTex(FILE_MSG_FONT, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                    cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                    cMsgManager::FILE_NONE);
    msgMan->loadExternalFont(LANGUAGE_ENGLISH);
    msgMan->loadMsgData(FILE_MSG_TOP, FILE_MSG_TOP + 1, FILE_MSG_TOP + 2, FILE_MSG_TOP + 3);
    if (SELECT_PLAYER.battleNum[Game.mode] == 0)
        CheckODATroops(Game.selectPlayerNo);
    if (SELECT_PLAYER.extraStage == STAGE_NONE) {
        SetupNextBattleCountry();
        SetupNextEMList();
    } else {
        panelNum = 1;
    }
    work[WORK_PL_NAME + Game.selectPlayerNo].action = SS_ON;
    GAUGE_SET(xywh);
    for (j = 0; j < panelNum; j++) {
        work[WORK_PANEL + j].request = 1;
        work[WORK_PANEL + j].action = SS_ON;
        panelPos[j].x = work[WORK_PANEL + j].pos.x;
        panelPos[j].y = work[WORK_PANEL + j].pos.y;
        panelPos[j].w = work[WORK_PANEL + j].w;
        panelPos[j].h = work[WORK_PANEL + j].h;
    }
    work[WORK_HOMELAND].request = 1;
    work[WORK_HOMELAND].action = SS_ON;
    for (i = 0; i < 5; i++) {
        work[WORK_NUMBER + i].action = SS_ON;
        work[WORK_NUMBER + i].timer = 0;
    }
    for (i = 0; i < COUNTRY_MAX; i++) {
        work[WORK_COUNTRY_RING + i].request = 1;
        work[WORK_COUNTRY_RING + i].action = SS_ON;
        work[WORK_COUNTRY_RING + i].timer = 0;
    }
    for (i = 0; i < 1; i++) {
        msg[i].use = 0;
        msg[i].timer = 0;
        msg[i].no = 0;
        msg[i].posNo = 0;
        msg[i].fade.isOn = 0;
    }
    msg[1].use = 0;
    for (i = 0; i < COUNTRY_MAX; i++)
        work[WORK_SWORDS + i].add = work[WORK_SWORDS + i].pos;
    for (i = 0; i < COUNTRY_MAX; i++) {
        work[WORK_COUNTRY + i].request = 1;
        work[WORK_COUNTRY + i].action = MAP_LORD;
        work[WORK_COUNTRY + i].timer = 0;
    }
    moveStep = MOVE_STEP_START;
    subStep = SUB_STEP_START;
    cpuOrder = 0;
    conquestFlag = SELECT_PLAYER.countryFlag;
    switch (Game.stageSelectStart) {
    case cGame::START_MAP:
        step = STEP_MAIN;
        conquestFlag = 0;
        goto map_start; /* the lords are on the screen from the start here too */
    case cGame::START_AFTER_RESULT_2:
        step = STEP_AFTER_RESULT_2;
    map_start:
        for (i = BG_LORDS; i <= BG_HEAD; i++) {
            bg[i].request = 1;
            bg[i].action = BG_ACTION_MOVE;
            bg[i].kind = SLIDE_LORDS_AT_ONCE;
            bg[i].timer = 0;
        }
        for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
            if (SELECT_PLAYER.general[selectLord].countryFlag & bit) {
                work[WORK_COUNTRY + i].request = 1;
                work[WORK_COUNTRY + i].action = MAP_SELECT;
                work[WORK_COUNTRY + i].timer = 0;
            }
        }
        break;
    case cGame::START_AFTER_RESULT:
        step = STEP_AFTER_RESULT;
        bit = 1;
        for (i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
            if (SELECT_PLAYER.countryFlag & bit) {
                work[WORK_COUNTRY + i].request = 1;
                work[WORK_COUNTRY + i].action = MAP_RED;
                work[WORK_COUNTRY + i].timer = 0;
            }
        }
        work[WORK_HEAD_CONQUEST].request = 1;
        work[WORK_HEAD_CONQUEST].action = SS_ON;
        work[WORK_HEAD_CONQUEST].timer = 0;
        break;
    case cGame::START_AFTER_DEFENCE:
        step = STEP_AFTER_DEFENCE;
        bit = 1; /* FAKE: bit is not used in this case. Proven is only that the 1 in the lines below is held in the
                    register of bit, not how the source put it there. */
        conquestFlag = 0;
        work[WORK_HEAD_CONQUEST].request = 1;
        work[WORK_HEAD_CONQUEST].action = SS_ON;
        work[WORK_HEAD_CONQUEST].timer = 0;
        break;
    case cGame::START_HONNOUJI:
        step = STEP_HONNOUJI;
        bit = 1; /* FAKE: bit is not used in this case, see START_AFTER_DEFENCE */
        work[WORK_HEAD_CONQUEST].request = 1;
        work[WORK_HEAD_CONQUEST].action = SS_ON;
        work[WORK_HEAD_CONQUEST].timer = 0;
        panelLord[0] = PANEL_LORD_HONNOUJI_A;
        work[WORK_PANEL].request = 1;
        work[WORK_PANEL].action = SS_ON;
        work[WORK_PANEL].timer = 0;
        break;
    case cGame::START_HONNOUJI_2:
        step = STEP_HONNOUJI_2;
        bit = 1; /* FAKE: bit is not used in this case, see START_AFTER_DEFENCE */
        work[WORK_HEAD_CONQUEST].request = 1;
        work[WORK_HEAD_CONQUEST].action = SS_ON;
        work[WORK_HEAD_CONQUEST].timer = 0;
        panelLord[0] = PANEL_LORD_HONNOUJI_B;
        work[WORK_PANEL].request = 1;
        work[WORK_PANEL].action = SS_ON;
        work[WORK_PANEL].timer = 0;
        break;
    }
    blackOut.state = SSBlackOut::STATE_START;
    if (SELECT_PLAYER.extraStage == STAGE_NONE)
        Adx.changeStream(cADX::PURPOSE_BGM, cADX::STREAM_STAGE_SELECT, 0, 0, 0, 100, 100.0f, 0.0f);
    if (Game.stageSelectStart != cGame::START_HONNOUJI_2) {
        for (i = 0; i < 2; i++) {
            auraWk[i].kind = i;
            auraWk[i].request = 1;
            auraWk[i].action = SS_ON;
        }
        if (!CheckODATroops3(Game.selectPlayerNo)) {
            auraWk[2].request = 1;
            auraWk[2].action = SS_ON;
            auraWk[2].kind = AURA_ODA;
        }
    }
    for (i = 0; i < FLASH_MAX; i++) {
        wk = &flash[i];
        wk->no = i;
        wk->kind = i;
        flashState[i] = FLASH_WAIT;
    }
    flash[FLASH_OWN].kind = Game.selectPlayerNo + FLASH_DATA_LORD;
    move_ss_work();
}

/* The player chooses which lord to attack. */
void cStageSelect::main()
{
    commonMove();
    move();
}

/* Back from a battle: the territories that the player has won change their colour, then the next battle between AI lords is looked for. */
void cStageSelect::after_result_main()
{
    s16 i;
    u32 bit;

    commonMove();
    switch (moveStep) {
    case MOVE_STEP_START: /* until the text about the defeated lord appears; STEP_AFTER_RESULT_2 has no text */
        if (step == STEP_AFTER_RESULT_2) {
            moveStep = RESULT_CHANGE;
            subStep = RESULT_NEXT;
            break;
        }
        switch (subStep) {
        case SUB_STEP_START:
            subStep++;
            timer = 10;
            break;
        case RESULT_MSG_WAIT:
            timer--;
            if (timer <= 0) {
                moveStep++;
                subStep = SUB_STEP_START;
                timer = 120;
                msg[0].use = 1;
                msg[0].timer = 0;
                msg[0].posNo = 0;
                msg[0].fade.isOn = 0;
                msg[0].no = convert_after_result_msg_data[SELECT_PLAYER.resultLord[Game.mode]] + MSG_DEFEATED;
                if (SELECT_PLAYER.resultLord[Game.mode] == LORD_SHINGEN && SELECT_PLAYER.general[LORD_SHINGEN].isAlive == 1)
                    msg[0].no = MSG_SHINGEN_FLED;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
            }
            break;
        }
        break;
    case RESULT_CHANGE: /* the territories change hands */
        switch (subStep) {
        case SUB_STEP_START:
            subStep++;
            timer = 90;
            break;
        case RESULT_WAIT: /* until the territories that were won begin to flash */
            timer--;
            if (timer <= 0) {
                subStep++;
                timer = 60;
                bit = 1;
                seTimer = 1;
                for (i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                    if (SELECT_PLAYER.countryFlag & bit) {
                        work[WORK_COUNTRY + i].request = 1;
                        work[WORK_COUNTRY + i].action = MAP_ATTACK;
                        work[WORK_COUNTRY + i].timer = 0;
                        flash[FLASH_ATTACK].action = FLASH_START;
                        flash[FLASH_ATTACK].timer = 0;
                        conquestWk[i].kind = i;
                        conquestWk[i].request = 1;
                        conquestWk[i].action = SS_ON;
                    }
                }
            }
            break;
        case RESULT_FLASH: /* they flash, with a sound */
            if (flashState[FLASH_ATTACK] == FLASH_END) {
                subStep++;
                timer = 40;
                for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                    if (SELECT_PLAYER.countryFlag & bit) {
                        work[WORK_COUNTRY + i].request = 1;
                        work[WORK_COUNTRY + i].action = MAP_LORD;
                        work[WORK_COUNTRY + i].timer = 0;
                    }
                }
            } else {
                seTimer--;
                if (seTimer <= 0) {
                    seTimer = 8;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CONQUEST, 0);
                }
            }
            break;
        case RESULT_OWN_WAIT: /* until all territories of the player begin to flash */
            timer--;
            if (timer <= 0) {
                subStep++;
                for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                    if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & bit) {
                        work[WORK_COUNTRY + i].request = 1;
                        work[WORK_COUNTRY + i].action = MAP_OWN;
                        work[WORK_COUNTRY + i].timer = 0;
                    }
                }
                flash[FLASH_OWN].action = FLASH_START;
                flash[FLASH_OWN].timer = 0;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CONQUEST_END, 0);
            }
            break;
        case RESULT_OWN_FLASH: /* they flash */
            if (flashState[FLASH_OWN] == FLASH_END) {
                subStep++;
                timer = 120;
                msg[0].timer = 0;
                msg[0].no = convert_after_result_msg_data[SELECT_PLAYER.resultLord[Game.mode]] + MSG_SUBJUGATED;
                if (SELECT_PLAYER.resultLord[Game.mode] == LORD_SHINGEN && SELECT_PLAYER.general[LORD_SHINGEN].isAlive == 1)
                    msg[0].no = MSG_SHINGEN_PART;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG_2, 0);
            }
            break;
        case RESULT_READ: /* the text stays; after 30 frames a button ends it */
            timer--;
            if (timer < 90) {
                if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                    timer = 0;
                if (timer <= 0)
                    subStep++;
            }
            break;
        case RESULT_NEXT: /* chooses what follows: a battle between AI lords, an attack on the player, or the player's choice */
            for (i = 0; i < GENERAL_MAX; i++)
                generalBackup[i] = SELECT_PLAYER.general[i];
            for (i = 0; i < COUNTRY_MAX; i++)
                countryBackup[i] = SELECT_PLAYER.country[i];
            /* debug: holding up starts an attack on the player at once */
            if (Flg_ck(Sys.debugFlag, DBG_CPU_DATA) && (pad.on & SCE_PADLup)) {
                step = STEP_DEFENCE;
                moveStep = MOVE_STEP_START;
                subStep = SUB_STEP_START;
            } else if (setup_CPU_battle() == 1) {
                step = STEP_CPU_BATTLE;
                moveStep = MOVE_STEP_START;
                subStep = SUB_STEP_START;
                BackupCPUbattleControlStatus();
                BackLastControlStatus();
            } else {
                if (CPU_battle_defence_data[SELECT_PLAYER.progressNo] == SELECT_PLAYER.battleNum[Game.mode]) {
                    step = STEP_DEFENCE;
                    moveStep = MOVE_STEP_START;
                    subStep = SUB_STEP_START;
                } else {
                    step = STEP_BEFORE;
                    moveStep = MOVE_STEP_START;
                    subStep = SUB_STEP_START;
                }
            }
            break;
        }
        break;
    }
    move_ss_work();
}

/* The player has defended his territories: the fire goes out, then the next battle between AI lords is looked for. */
void cStageSelect::after_defence_main()
{
    s16 i;

    commonMove();
    switch (moveStep) {
    case MOVE_STEP_START: /* the fire burns, then the text appears */
        switch (subStep) {
        case SUB_STEP_START:
            subStep++;
            timer = 10;
            fireWk.request = 1;
            fireWk.action = SS_ON;
            fireWk.kind = FIRE_PLAYER;
            break;
        case DEFENDED_MSG_WAIT:
            timer--;
            if (timer <= 0) {
                moveStep++;
                subStep = SUB_STEP_START;
                timer = 120;
                msg[0].no = MSG_DEFENDED;
                msg[0].use = 1;
                msg[0].posNo = 0;
                msg[0].fade.isOn = 0;
                msg[0].timer = 0;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
            }
            break;
        }
        break;
    case DEFENDED_END: /* until the next battle */
        switch (subStep) {
        case SUB_STEP_START:
            subStep++;
            timer = 120;
            /* fall through */
        case DEFENDED_FIRE: /* until the fire goes out */
            timer--;
            if (timer <= 0) {
                subStep++;
                timer = 60;
                fireWk.request = 1;
                fireWk.action = SS_OFF;
            }
            break;
        case DEFENDED_FIRE_OUT: /* until the text disappears */
            timer--;
            if (timer <= 0) {
                subStep++;
                timer = 120;
                msg[0].no = MSG_EMPTY;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
            }
            break;
        case DEFENDED_READ: /* a pause; after 30 frames a button ends it */
            timer--;
            if (timer < 90) {
                if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                    timer = 1;
                if (timer <= 0)
                    subStep++;
            }
            break;
        case DEFENDED_NEXT: /* chooses what follows: a battle between AI lords, or the player's choice */
            for (i = 0; i < GENERAL_MAX; i++)
                generalBackup[i] = SELECT_PLAYER.general[i];
            for (i = 0; i < COUNTRY_MAX; i++)
                countryBackup[i] = SELECT_PLAYER.country[i];
            if (setup_CPU_battle() == 1) {
                step = STEP_CPU_BATTLE;
                moveStep = MOVE_STEP_START;
                subStep = SUB_STEP_START;
                BackupCPUbattleControlStatus();
                BackLastControlStatus();
            } else {
                step = STEP_BEFORE;
                moveStep = MOVE_STEP_START;
                subStep = SUB_STEP_START;
            }
            break;
        }
        break;
    }
    move_ss_work();
}

/* The player is attacked: a warning, his territories burn, then the battle in his own territory starts without a choice. */
void cStageSelect::defence_main()
{
    static u32 stage;
    s16 i;
    u32 bit;
    u32 no;

    commonMove();
    switch (moveStep) {
    case MOVE_STEP_START:
        moveStep++;
        isCountryStay = 1;
        work[WORK_RED_LIGHT].request = 1;
        work[WORK_RED_LIGHT].action = SS_FADE_IN;
        work[WORK_RED_LIGHT].timer = 0;
        work[WORK_RED_LIGHT].w = 562.0f;
        work[WORK_RED_LIGHT].h = 498.0f;
        msg[0].no = MSG_ATTACK_1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
        timer = 180;
        work[WORK_HEAD_STAGE].request = 1;
        work[WORK_HEAD_STAGE].action = SS_OFF;
        work[WORK_HEAD_STAGE].timer = 0;
        work[WORK_HEAD_DEFENCE].request = 1;
        work[WORK_HEAD_DEFENCE].action = SS_ON;
        work[WORK_HEAD_DEFENCE].timer = 0;
        fireWk.request = 1;
        fireWk.action = SS_ON;
        fireWk.kind = FIRE_PLAYER;
        for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
            if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & bit) {
                work[WORK_SWORDS + i].action = SS_ON;
                work[WORK_SWORDS + i].kind = 0;
            }
        }
        for (i = 1; i < PANEL_MAX; i++) {
            work[WORK_PANEL + i].request = 1;
            work[WORK_PANEL + i].action = SS_OFF;
            work[WORK_PANEL + i].timer = 0;
        }
        work[WORK_PANEL].request = 1;
        work[WORK_PANEL].action = PANEL_ENEMY;
        work[WORK_PANEL].timer = 0;
        for (i = 0; i < LORD_PICTURE_MAX; i++) {
            work[WORK_LORD + i].request = 1;
            work[WORK_LORD + i].action = SS_OFF;
            work[WORK_LORD + i].timer = 0;
            work[WORK_LORD_NAME + i].request = 1;
            work[WORK_LORD_NAME + i].action = SS_OFF;
            work[WORK_LORD_NAME + i].timer = 0;
        }
        for (i = 0; i < STAGE_NAME_MAX; i++) {
            work[WORK_STAGE_NAME + i].request = 1;
            work[WORK_STAGE_NAME + i].action = SS_OFF;
            work[WORK_STAGE_NAME + i].timer = 0;
        }
        work[WORK_STAGE_NAME_DEFENCE].request = 1;
        work[WORK_STAGE_NAME_DEFENCE].action = SS_ON;
        work[WORK_STAGE_NAME_DEFENCE].timer = 0;
        Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, 40, -1.0f);
        warning[0].step = SS_STEP_ON;
        warning[0].timer = 30;
        break;
    case ATTACK_MSG_1: /* until the first text is read; after 30 frames a button ends it */
        timer--;
        if (timer < 150) {
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                timer = 1;
            if (timer <= 0) {
                moveStep++;
                timer = 240;
                msg[0].no = MSG_ATTACK_2;
                timer = 240;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
            }
        }
        break;
    case ATTACK_MSG_2: /* the second text, in the same way */
        timer--;
        if (timer < 210) {
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                timer = 1;
            if (timer <= 0) {
                moveStep++;
                timer = 20;
                msg[0].use = 0;
                work[WORK_HEAD_CONQUEST].request = 1;
                work[WORK_HEAD_CONQUEST].action = SS_OFF;
                work[WORK_HEAD_CONQUEST].timer = 0;
            }
        }
        break;
    case ATTACK_SLIDE: /* the panel slides in */
        timer--;
        if (timer <= 0) {
            moveStep++;
            timer = 50;
            bg[BG_LORDS].request = 1;
            bg[BG_LORDS].action = BG_ACTION_MOVE;
            bg[BG_LORDS].kind = SLIDE_LORDS_IN;
            bg[BG_LORDS].timer = 0;
            bg[BG_HEAD].request = 1;
            bg[BG_HEAD].action = BG_ACTION_MOVE;
            bg[BG_HEAD].kind = SLIDE_LORDS_IN;
            bg[BG_HEAD].timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_SLIDE, 0);
            for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & bit) {
                    work[WORK_COUNTRY + i].request = 1;
                    work[WORK_COUNTRY + i].action = MAP_SELECT;
                    work[WORK_COUNTRY + i].timer = 0;
                }
            }
        }
        break;
    case ATTACK_VOICE: /* the voice of the player's character; the stage is set */
        timer--;
        if (timer <= 0) {
            moveStep++;
            timer = 20;
            no = Rnd() % 3 + 1;
            if (Game.selectPlayerNo == LORD_NOUHIME && no == 3)
                no = 2;
            Voice.playVoiceID(Game.selectPlayerNo, no, 0, 100);
            playSE(4, 0);
            stage = STAGE_DEFENCE;
            Game.selectRoom = stage;
            Game.set_roomNo(stage);
            Game.selectStage = stage;
            step = STEP_EXIT;
            moveStep = MOVE_STEP_START;
            loadWk.request = 1;
        }
        break;
    default: /* never reached */
        timer--;
        if (timer <= 0) {
            step = STEP_MAIN;
            moveStep = MOVE_STEP_START;
            subStep = SUB_STEP_START;
        }
        break;
    }
    move_ss_work();
}

/* The distance of the fire from the point of its territory */
f32 FireEffCorrectData[2] = { 12.0f, 12.0f };

void cStageSelect::SetupFireEffect(u32 no, u16 country, s8 priority)
{
    VEC pos;

    pos[0] = MapPointPosData[country][0] + FireEffCorrectData[0];
    pos[1] = MapPointPosData[country][1] + FireEffCorrectData[1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    playEffectID(no, pos, priority, 0);
}

/* An extra battle at the end of the war, shown like defence_main(): against Nobunaga, or against Mitsuhide, who has betrayed him. */
void cStageSelect::honnouji_main()
{
    static u32 stage;
    s16 i;
    u32 bit;
    u32 no;
    int pictureNo;
    int stageNameNo;

    commonMove();
    switch (moveStep) {
    case MOVE_STEP_START:
        moveStep++;
        msg[0].use = 1;
        msg[0].timer = 0;
        msg[0].posNo = 0;
        msg[0].fade.isOn = 0;
        work[WORK_RED_LIGHT].request = 1;
        work[WORK_RED_LIGHT].action = SS_FADE_IN;
        work[WORK_RED_LIGHT].timer = 0;
        work[WORK_RED_LIGHT].w = 562.0f;
        work[WORK_RED_LIGHT].h = 498.0f;
        switch (step) {
        case STEP_HONNOUJI_2:
            msg[0].no = MSG_HONNOUJI_2_1;
            pictureNo = LORD_PICTURE_MITSUHIDE;
            stageNameNo = PLACE_HONNOUJI_B;
            break;
        case STEP_HONNOUJI:
            msg[0].no = MSG_HONNOUJI_1;
            pictureNo = LORD_PICTURE_NOBUNAGA;
            stageNameNo = PLACE_HONNOUJI_A;
            break;
        }
        SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
        timer = 180;
        work[WORK_HEAD_STAGE].request = 1;
        work[WORK_HEAD_STAGE].action = SS_OFF;
        work[WORK_HEAD_STAGE].timer = 0;
        fireWk.request = 1;
        fireWk.action = SS_ON;
        fireWk.kind = FIRE_PLAYER;
        for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
            if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & bit) {
                work[WORK_SWORDS + i].action = SS_ON;
                work[WORK_SWORDS + i].kind = 0;
            }
        }
        for (i = 1; i < PANEL_MAX; i++) {
            work[WORK_PANEL + i].request = 1;
            work[WORK_PANEL + i].action = SS_OFF;
            work[WORK_PANEL + i].timer = 0;
        }
        for (i = 0; i < LORD_PICTURE_MAX; i++) {
            work[WORK_LORD + i].request = 1;
            work[WORK_LORD + i].action = SS_OFF;
            work[WORK_LORD + i].timer = 0;
            work[WORK_LORD_NAME + i].request = 1;
            work[WORK_LORD_NAME + i].action = SS_OFF;
            work[WORK_LORD_NAME + i].timer = 0;
        }
        work[WORK_LORD + pictureNo].request = 1;
        work[WORK_LORD + pictureNo].action = SS_ON;
        work[WORK_LORD + pictureNo].timer = 0;
        work[WORK_LORD_NAME + pictureNo].request = 1;
        work[WORK_LORD_NAME + pictureNo].action = SS_ON;
        work[WORK_LORD_NAME + pictureNo].timer = 0;
        for (i = 0; i < STAGE_NAME_MAX; i++) {
            work[WORK_STAGE_NAME + i].request = 1;
            work[WORK_STAGE_NAME + i].action = SS_OFF;
            work[WORK_STAGE_NAME + i].timer = 0;
        }
        work[WORK_STAGE_NAME + stageNameNo].request = 1;
        work[WORK_STAGE_NAME + stageNameNo].action = SS_ON;
        work[WORK_STAGE_NAME + stageNameNo].timer = 0;
        warning[0].step = SS_STEP_ON;
        warning[0].timer = 30;
        break;
    case ATTACK_MSG_1: /* until the first text is read; after 30 frames a button ends it */
        timer--;
        if (timer < 150) {
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                timer = 1;
            if (timer <= 0) {
                moveStep++;
                timer = 240;
                switch (step) {
                case STEP_HONNOUJI_2:
                    msg[0].no = MSG_HONNOUJI_2_2;
                    break;
                case STEP_HONNOUJI:
                    msg[0].no = MSG_HONNOUJI_2;
                    break;
                }
                timer = 240;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
            }
        }
        break;
    case ATTACK_MSG_2: /* the second text, in the same way */
        timer--;
        if (timer < 210) {
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                timer = 1;
            if (timer <= 0) {
                moveStep++;
                timer = 20;
                msg[0].use = 0;
                work[WORK_HEAD_CONQUEST].request = 1;
                work[WORK_HEAD_CONQUEST].action = SS_OFF;
                work[WORK_HEAD_CONQUEST].timer = 0;
            }
        }
        break;
    case ATTACK_SLIDE: /* the panel slides in */
        timer--;
        if (timer <= 0) {
            moveStep++;
            timer = 50;
            bg[BG_LORDS].request = 1;
            bg[BG_LORDS].action = BG_ACTION_MOVE;
            bg[BG_LORDS].kind = SLIDE_LORDS_IN;
            bg[BG_LORDS].timer = 0;
            bg[BG_HEAD].request = 1;
            bg[BG_HEAD].action = BG_ACTION_MOVE;
            bg[BG_HEAD].kind = SLIDE_LORDS_IN;
            bg[BG_HEAD].timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_SLIDE, 0);
        }
        break;
    case ATTACK_VOICE: /* the voice of the player's character; the stage is set */
        timer--;
        if (timer <= 0) {
            moveStep++;
            timer = 20;
            no = Rnd() % 3 + 1;
            if (Game.selectPlayerNo == LORD_NOUHIME && no == 3)
                no = 2;
            Voice.playVoiceID(Game.selectPlayerNo, no, 0, 100);
            playSE(4, 0);
            stage = SELECT_PLAYER.extraStage;
            Game.selectRoom = stage;
            Game.set_roomNo(stage);
            Game.selectStage = stage;
            switch (SELECT_PLAYER.extraStage) {
            case STAGE_HONNOUJI_A:
                SELECT_PLAYER.lastLord[Game.mode] = LORD_NOBUNAGA;
                break;
            case STAGE_HONNOUJI_B:
                SELECT_PLAYER.lastLord[Game.mode] = LORD_MITSUHIDE;
                break;
            default:
                SELECT_PLAYER.lastLord[Game.mode] = selectLord;
                break;
            }
            SELECT_PLAYER.countryFlag = 0;
            step = STEP_EXIT;
            moveStep = MOVE_STEP_START;
            loadWk.request = 1;
        }
        break;
    default: /* never reached */
        timer--;
        if (timer <= 0) {
            step = STEP_MAIN;
            moveStep = MOVE_STEP_START;
            subStep = SUB_STEP_START;
        }
        break;
    }
    move_ss_work();
}

/* One AI lord attacks another one and takes his territories; then the next battle is looked for. */
void cStageSelect::cpu_battle_main()
{
    s16 i;
    u32 bit;
    u8 msgNo = convert_after_result_msg_data[cpuNo];
    u8 targetMsgNo = convert_after_result_msg_data[cpuTargetNo];

    switch (moveStep) {
    case MOVE_STEP_START: /* the text: who attacks whom */
        moveStep++;
        if (Rnd() < 51)
            msgKind = MSG_CPU_COUNTER;
        else
            msgKind = 0;
        msg[0].no = msgNo * MSG_LORD_MAX + targetMsgNo + msgKind;
        timer = 60;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_MSG, 0);
        Adx.changeStream(cADX::PURPOSE_EVENT, STREAM_CPU_BATTLE, 0, 0, 0, 100, 100.0f, 0.0f);
        bg[BG_ATTACKING].request = 1;
        bg[BG_ATTACKING].action = BG_ACTION_MOVE;
        bg[BG_ATTACKING].kind = SLIDE_ATTACKING_IN;
        bg[BG_ATTACKING].timer = 40;
        break;
    case CPU_READ: /* until the text is read; swords appear on the territories of both lords */
        timer--;
        if (timer == 40) {
            for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (generalBackup[cpuNo].countryFlag & bit) {
                    work[WORK_SWORDS + i].request = 1;
                    work[WORK_SWORDS + i].action = SS_ON;
                    work[WORK_SWORDS + i].kind = 0;
                    work[WORK_SWORDS + i].timer = 0;
                }
                if (generalBackup[cpuTargetNo].countryFlag & bit) {
                    work[WORK_SWORDS + i].request = 1;
                    work[WORK_SWORDS + i].action = SS_ON;
                    work[WORK_SWORDS + i].kind = 0;
                    work[WORK_SWORDS + i].timer = 0;
                }
            }
        }
        if (timer < 10) {
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                timer = 1;
            if (timer <= 0) {
                moveStep++;
                fireWk.request = 1;
                fireWk.kind = FIRE_TARGET;
                fireWk.action = SS_ON;
                timer = 40;
            }
        }
        break;
    case CPU_FIRE: /* the territories of the defender burn; at the end they change hands */
        timer--;
        if (timer < 10) {
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                timer = 1;
            if (timer <= 0) {
                PushBackControlStatus();
                moveStep++;
                fireWk.request = 1;
                fireWk.action = SS_OFF;
                timer = 60;
                SetupNextBattleCountry();
                SetupNextEMList();
            }
        }
        break;
    case CPU_CHANGE: /* until the fire is out */
        timer--;
        if (timer <= 0) {
            moveStep++;
            for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.general[cpuNo].countryFlag & bit) {
                    work[WORK_COUNTRY + i].request = 1;
                    work[WORK_COUNTRY + i].action = MAP_WIN;
                    work[WORK_COUNTRY + i].timer = 0;
                }
                if (SELECT_PLAYER.general[cpuTargetNo].countryFlag & bit) {
                    work[WORK_COUNTRY + i].request = 1;
                    work[WORK_COUNTRY + i].action = MAP_LOSE;
                    work[WORK_COUNTRY + i].timer = 0;
                }
            }
            flash[FLASH_WINNER].kind = cpuNo + FLASH_DATA_LORD;
            flash[FLASH_WINNER].action = FLASH_START;
            flash[FLASH_WINNER].timer = 0;
            flash[FLASH_LOSER].kind = cpuTargetNo + FLASH_DATA_LORD;
            flash[FLASH_LOSER].action = FLASH_START;
            flash[FLASH_LOSER].timer = 0;
        }
        /* requested again in every frame of the wait, so its timer restarts: the word leaves 40 frames after the last request */
        bg[BG_ATTACKING].request = 1;
        bg[BG_ATTACKING].action = BG_ACTION_MOVE;
        bg[BG_ATTACKING].kind = SLIDE_ATTACKING_OUT;
        bg[BG_ATTACKING].timer = 40;
        break;
    case CPU_FLASH: /* the territories of the winner flash, then the text: who has won */
        if (flashState[FLASH_LOSER] == FLASH_END) {
            moveStep++;
            timer = 120;
            int target = targetMsgNo + MSG_CPU_BATTLE_END;
            msg[0].no = msgNo * MSG_LORD_MAX + target + msgKind;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CPU_BATTLE_END, 0);
        }
        break;
    case CPU_READ_END: /* until the text is read; then chooses what follows, as RESULT_NEXT */
        timer--;
        if (timer < 90) {
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                timer = 1;
            if (timer <= 0) {
                for (i = 0; i < COUNTRY_MAX; i++) {
                    work[WORK_SWORDS + i].request = 1;
                    work[WORK_SWORDS + i].action = SS_OFF;
                    work[WORK_SWORDS + i].kind = 0;
                }
                for (i = 0; i < GENERAL_MAX; i++)
                    generalBackup[i] = SELECT_PLAYER.general[i];
                for (i = 0; i < COUNTRY_MAX; i++)
                    countryBackup[i] = SELECT_PLAYER.country[i];
                if (setup_CPU_battle() == 1) {
                    step = STEP_CPU_BATTLE;
                    moveStep = MOVE_STEP_START;
                    subStep = SUB_STEP_START;
                    BackupCPUbattleControlStatus();
                    BackLastControlStatus();
                } else {
                    if (CPU_battle_defence_data[SELECT_PLAYER.progressNo] == SELECT_PLAYER.battleNum[Game.mode]) {
                        step = STEP_DEFENCE;
                        moveStep = MOVE_STEP_START;
                        subStep = SUB_STEP_START;
                    } else {
                        step = STEP_BEFORE;
                        moveStep = MOVE_STEP_START;
                        subStep = SUB_STEP_START;
                    }
                }
            }
        }
        break;
    }
    move_ss_work();
}

/* The lords slide in from the right before the player chooses. */
void cStageSelect::before_main()
{
    s16 i;
    u32 bit;

    commonMove();
    switch (moveStep) {
    case MOVE_STEP_START:
        moveStep++;
        timer = 20;
        msg[0].use = 0;
        work[WORK_HEAD_CONQUEST].request = 1;
        work[WORK_HEAD_CONQUEST].action = SS_OFF;
        work[WORK_HEAD_CONQUEST].timer = 0;
        /* fall through */
    case BEFORE_SLIDE: /* until the lords slide in */
        timer--;
        if (timer <= 0) {
            moveStep = MOVE_STEP_END;
            timer = 20;
            bg[BG_LORDS].request = 1;
            bg[BG_LORDS].action = BG_ACTION_MOVE;
            bg[BG_LORDS].kind = SLIDE_LORDS_IN;
            bg[BG_LORDS].timer = 0;
            bg[BG_HEAD].request = 1;
            bg[BG_HEAD].action = BG_ACTION_MOVE;
            bg[BG_HEAD].timer = 0;
            bg[BG_HEAD].kind = SLIDE_LORDS_IN;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_SLIDE, 0);
            for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
                if (SELECT_PLAYER.general[selectLord].countryFlag & bit) {
                    work[WORK_COUNTRY + i].request = 1;
                    work[WORK_COUNTRY + i].action = MAP_SELECT;
                    work[WORK_COUNTRY + i].timer = 0;
                }
            }
        }
        break;
    default: /* until the player may choose */
        timer--;
        if (timer <= 0) {
            step = STEP_MAIN;
            moveStep = MOVE_STEP_START;
            subStep = SUB_STEP_START;
        }
        break;
    }
    move_ss_work();
}

/* The cross button chooses the lord: the voice, the stage of the lord, and the music fades out. Otherwise the cursor moves. */
void cStageSelect::move()
{
    /* not used, like rink_room of cPlayerSelect */
    u8 convert[19][2] = {
        { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 }, { 5, 5 }, { 6, 6 }, { 7, 7 }, { 8, 8 }, { 9, 9 },
        { 10, 10 }, { 11, 11 }, { 12, 12 }, { 13, 13 }, { 14, 14 }, { 15, 15 }, { 16, 16 }, { 0, 17 }, { 18, 18 }
    };
    static u32 stage = Sys.startRoomNo;
    u32 no;
    int special;

    if (pad.trg & SCE_PADRdown) {
        no = Rnd() % 3 + 1;
        if (Game.selectPlayerNo == LORD_NOUHIME && no == 3)
            no = 2;
        Voice.playVoiceID(Game.selectPlayerNo, no, 0, 100);
        playSE(4, 0);
        stage = convert_stage_number_data[selectLord];
        if (selectLord == LORD_SHINGEN && selectCountryFlag == 1 << PLACE_NAGASHINO)
            stage = STAGE_NAGASHINO;
        Game.selectRoom = stage;
        Game.selectStage = convert_stage_name_data[selectLord];
        special = Setup_SpecialCombination();
        if (special != STAGE_NONE) {
            stage = special;
            Game.selectRoom = special;
        } else {
            special = STAGE_NONE; /* FAKE: special is STAGE_NONE already. Proven is only that something stood here
                                     that leaves no instructions, not what it was. */
        }
        Game.set_roomNo(stage);
        switch (SELECT_PLAYER.extraStage) {
        case STAGE_HONNOUJI_A:
            SELECT_PLAYER.lastLord[Game.mode] = LORD_NOBUNAGA;
            break;
        case STAGE_HONNOUJI_B:
            SELECT_PLAYER.lastLord[Game.mode] = LORD_MITSUHIDE;
            break;
        default:
            SELECT_PLAYER.lastLord[Game.mode] = selectLord;
            break;
        }
        step = STEP_EXIT;
        moveStep = MOVE_STEP_START;
        move_ss_work();
        loadWk.request = 1;
        Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, 150, -1.0f);
        blackOut.musicTimer = SSBlackOut::MUSIC_TIME;
    } else {
        select_EM();
        move_ss_work();
    }
}

/* Fades the message in or out; nothing requests it. */
void cStageSelect::LetterAlphaTransaction()
{
    switch (msg[0].fade.action) {
    case SSLetterFade::FADE_NONE:
        break;
    case SSLetterFade::FADE_IN:
        msg[0].fade.isAlpha = 1;
        msg[0].fade.alpha += 6.4f;
        if (msg[0].fade.alpha >= 128.0f) {
            msg[0].fade.alpha = 128.0f;
            msg[0].fade.action = SSLetterFade::FADE_NONE;
        }
        break;
    case SSLetterFade::FADE_OUT:
        msg[0].fade.isAlpha = 1;
        msg[0].fade.alpha -= 6.4f;
        if (msg[0].fade.alpha <= 0.0f) {
            msg[0].fade.alpha = 0.0f;
            msg[0].fade.action = SSLetterFade::FADE_NONE;
        }
        break;
    }
}

/* Frames until the title appears; the second value is set when it is in place, and has no effect */
u16 exit_title_time_data[8] = { 20, 15, 0, 0, 0, 0, 0, 0 };

/* The territories flash, the title of the battle falls onto the screen, then the weapon select screen follows. */
void cStageSelect::exit()
{
    s16 i;
    u32 bit;

    switch (moveStep) {
    case MOVE_STEP_START:
        if ((Game.countryStays = isCountryStay)) {
            moveStep = EXIT_TITLE_WAIT;
            timer = 30;
        } else {
            moveStep++;
            timer = 15;
            Game.lordEscapes = 0;
            /* Shingen may flee to his second territory */
            if (selectLord == LORD_SHINGEN && Game.selectPlayerNo != LORD_KENSHIN && CheckEscapeMODE() &&
                (SELECT_PLAYER.general[LORD_SHINGEN].countryFlag & SHINGEN_COUNTRIES) == SHINGEN_COUNTRIES) {
                u32 num = research_force_number();

                if (num < CPU_battle_judge_data[SELECT_PLAYER.progressNo][SELECT_PLAYER.battleNum[Game.mode]] || (Rnd() & 1))
                    Game.lordEscapes = 1;
            }
        }
        break;
    case EXIT_WAIT: /* until the territories flash */
        timer--;
        if (timer <= 0) {
            moveStep++;
            work[WORK_PANEL_FRAME].request = 1;
            work[WORK_PANEL_FRAME].action = MAP_ATTACK;
            work[WORK_PANEL_FRAME].timer = 0;
            flash[FLASH_ATTACK].action = FLASH_START;
            flash[FLASH_ATTACK].timer = 0;
            if (SELECT_PLAYER.extraStage == STAGE_NONE) {
                for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
                    if (SELECT_PLAYER.general[selectLord].countryFlag & bit) {
                        work[WORK_COUNTRY + i].request = 1;
                        work[WORK_COUNTRY + i].action = MAP_ATTACK;
                    }
                }
            }
        }
        break;
    case EXIT_FLASH: /* the territories that are attacked flash */
        if (flashState[FLASH_ATTACK] == FLASH_END) {
            moveStep++;
            timer = 30;
        }
        break;
    case EXIT_TITLE_WAIT: /* until the title appears */
        timer--;
        if (timer <= 0) {
            moveStep++;
            work[WORK_TITLE_BACK].request = 1;
            work[WORK_TITLE_BACK].action = SS_ON;
            work[WORK_TITLE_BACK].timer = 0;
            work[WORK_TITLE].request = 1;
            work[WORK_TITLE].action = SS_ON;
            work[WORK_TITLE].timer = exit_title_time_data[0];
            work[WORK_TITLE].kind = titleNo = 1;
            isTitleEnd = 0;
        }
        break;
    case EXIT_TITLE: /* the title falls and shakes */
        if (isTitleEnd == 1) {
            moveStep++;
            work[WORK_TITLE].request = 1;
            work[WORK_TITLE].timer = exit_title_time_data[titleNo];
            work[WORK_TITLE].kind = ++titleNo;
            isTitleEnd = 0;
            timer = 20;
        }
        break;
    default: /* a pause, then the weapon select screen */
        timer--;
        if (timer < 0) {
            step = STEP_RELEASE;
            moveStep = MOVE_STEP_START;
            Game.set_routine_1_next(cGame::R1_WEAPON_SELECT);
            nextR1 = cGame::R1_WEAPON_SELECT;
        }
        break;
    }
    move_ss_work();
}

/* Returns 1 when a defeated lord may escape: in the first four battles, and while the player does not hold Mikatagahara. */
int cStageSelect::CheckEscapeMODE()
{
    if (Game.gameMode == cGame::GAME_MODE_FREE)
        return 0;
    if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & (1 << PLACE_MIKATAGAHARA))
        return 0;
    return SELECT_PLAYER.battleNum[Game.mode] < 4;
}

/* The screen fades to black, then everything is released. */
void cStageSelect::release()
{
    s16 i;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (moveStep) {
    case MOVE_STEP_START:
        moveStep = RELEASE_DARK;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        blackOut.field_0x04 = 1;
        SetupOmikujiType();
        /* fall through */
    case RELEASE_DARK: /* until the screen is black */
        if (blackOut.state == SSBlackOut::STATE_END) {
            mlTsbStopAll();
            mlSeStopAll();
            fireWk.request = 1;
            fireWk.action = SS_OFF;
            moveStep = MOVE_STEP_END;
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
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
            for (i = 0; i < 5; i++) {
                work[WORK_NUMBER + i].request = 1;
                work[WORK_NUMBER + i].action = SS_RELEASE;
            }
            asyncLoad.releaseTexture(4);
            asyncLoad.release();
            move_ss_work();
        } else {
            move_ss_work();
        }
        break;
    case MOVE_STEP_END:
        break;
    }
}

/* Draws the lot for the extra difficulty. */
void cStageSelect::SetupOmikujiType()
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

/* A lord revolts: he serves nobody any more and takes his territories back. Nothing calls it. */
void cStageSelect::setup_Muhon(u8 no)
{
    s8 i;
    u32 bit;

    if (SELECT_PLAYER.general[no].isAlive != 0 && SELECT_PLAYER.general[no].master != LORD_NONE) {
        SELECT_PLAYER.general[no].master = LORD_NONE;
        for (bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
            if (SELECT_PLAYER.general[no].countryFlag & bit) {
                SELECT_PLAYER.general[SELECT_PLAYER.country[i].owner].countryFlag &= ~bit;
                SELECT_PLAYER.country[i].owner = no;
                SELECT_PLAYER.country[i].field_0x02 = 0xFF;
            }
        }
    }
}

/* Returns how many lords have a territory. */
int cStageSelect::research_force_number()
{
    s8 i;
    u8 num = 0;

    for (i = 0; i < GENERAL_MAX; i++)
        lordCountryNum[i] = 0;
    for (i = 0; i < COUNTRY_MAX; i++)
        lordCountryNum[SELECT_PLAYER.country[i].owner]++;
    for (i = 0; i < GENERAL_MAX; i++) {
        if (lordCountryNum[i] != 0)
            num++;
    }
    return num;
}

/* If the character is one of the Oda, he gets the territories of all of them, and 1 is returned. */
int cStageSelect::CheckODATroops(u16 no)
{
    switch (no) {
    case LORD_TOSHIIE:
    case LORD_NOBUNAGA:
    case LORD_NOUHIME:
    case LORD_RANMARU:
    case LORD_MITSUHIDE:
    case LORD_MATSU:
        SELECT_PLAYER.general[no].countryFlag = (1 << PLACE_ANEGAWA) | (1 << PLACE_HONNOUJI_A) | (1 << PLACE_YAMAZAKI);
        SELECT_PLAYER.country[PLACE_ANEGAWA].owner = no;
        SELECT_PLAYER.country[PLACE_HONNOUJI_A].owner = no;
        SELECT_PLAYER.country[PLACE_YAMAZAKI].owner = no;
        return 1;
    }
    return 0;
}

/* Returns 1 when both characters belong to the Oda. */
int cStageSelect::CheckODATroops2(u8 no, u8 no2)
{
    switch (no) {
    case LORD_TOSHIIE:
    case LORD_NOBUNAGA:
    case LORD_NOUHIME:
    case LORD_RANMARU:
    case LORD_MITSUHIDE:
    case LORD_MATSU:
        switch (no2) {
        case LORD_TOSHIIE:
        case LORD_NOBUNAGA:
        case LORD_NOUHIME:
        case LORD_RANMARU:
        case LORD_MITSUHIDE:
        case LORD_MATSU:
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Returns 1 for a character of the Oda. */
int cStageSelect::CheckODATroops3(u16 no)
{
    switch (no) {
    case LORD_TOSHIIE:
    case LORD_NOBUNAGA:
    case LORD_NOUHIME:
    case LORD_RANMARU:
    case LORD_MITSUHIDE:
    case LORD_MATSU:
        return 1;
    }
    return 0;
}

/* Returns the territories that this lord can attack, one bit each: the neighbours of his own, or with isAnywhere those of all living lords. */
int cStageSelect::research_next_country(u8 no, u8 isAnywhere)
{
    s16 i;
    int flag;
    int next;
    u32 mask;

    if (SELECT_PLAYER.general[no].isAlive != 1)
        return 0;
    next = SELECT_PLAYER.general[no].countryFlag;
    if (!(next & COUNTRY_ALL))
        return 0;
    if (isAnywhere == 1) {
        for (next = 0, i = 0; i < GENERAL_MAX; i++) {
            if (SELECT_PLAYER.general[i].isAlive == 1)
                next |= SELECT_PLAYER.general[i].countryFlag;
        }
        int target = next & COUNTRY_ALL;
        mask = ~SELECT_PLAYER.general[no].countryFlag;
        return target & mask;
    } else {
        flag = next;
        for (next = 0, mask = 1, i = 0; i < COUNTRY_MAX; i++, mask <<= 1) {
            COUNTRY_STATUS *country = &SELECT_PLAYER.country[i];

            if (flag & mask)
                next |= country->neighbourFlag;
        }
        int target = next & COUNTRY_ALL;
        mask = ~SELECT_PLAYER.general[no].countryFlag;
        return target & mask;
    }
}

/* Returns the first of these territories that can be attacked, 0xFF = none: its owner has a larger rank number, which
   means weaker, and is neither the player, nor the player's master, nor an ally of cpuNo. isAnywhere: allies are
   attacked too. */
int cStageSelect::research_battle_country(u8 rank, u32 countryFlag, u8 isAnywhere)
{
    s8 i;
    u32 bit;
    u8 owner;

    for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (countryFlag & bit) {
            owner = SELECT_PLAYER.country[i].owner;
            if (owner != Game.selectPlayerNo) {
                if (isAnywhere == 1 || !CheckODATroops2(cpuNo, owner)) {
                    if (SELECT_PLAYER.general[Game.selectPlayerNo].master == LORD_NONE) {
                        if (rank < SELECT_PLAYER.general[owner].rank)
                            return (u8)i;
                    } else if (owner != SELECT_PLAYER.general[Game.selectPlayerNo].master) {
                        if (rank < SELECT_PLAYER.general[owner].rank)
                            return (u8)i;
                    }
                }
            }
        }
    }
    return 0xFF;
}

/* Of the last AI attack that setup_CPU_battle() looked for: the territories that can be attacked (bit mask), and the
   chosen one. Nothing reads them. */
u32 next_c;
u32 battle_c;

/* Looks for a lord who attacks another one, and gives him the territories. Returns 0 when there is no battle. */
int cStageSelect::setup_CPU_battle()
{
    s16 n;
    s16 i;
    s16 j;
    u32 bit;
    u32 next;
    u32 battle;

    if (judge_CPU_battle()) {
        n = cpuOrder;
        for (i = 0; i < GENERAL_MAX * 4; i++, cpuOrder++) {
            if (n >= GENERAL_MAX) {
                cpuOrder = 0;
                n = 0;
            }
            cpuNo = Game.lordOfRank[n];
            if (check_worthy_CPU(cpuNo, i)) {
                next = research_next_country(cpuNo, isCpuAnywhere);
                if (next) {
                    next_c = next;
                    battle = research_battle_country(SELECT_PLAYER.general[cpuNo].rank, next, isCpuAnywhere);
                    battle_c = battle;
                    if (battle < GENERAL_MAX) {
                        cpuTargetNo = SELECT_PLAYER.country[battle].owner;
                        SELECT_PLAYER.general[cpuTargetNo].isAlive = 0;
                        SELECT_PLAYER.general[cpuNo].countryFlag |= SELECT_PLAYER.general[cpuTargetNo].countryFlag;
                        setup_WinLose_country_list();
                        for (bit = 1, j = 0; j < COUNTRY_MAX; j++, bit <<= 1) {
                            if (SELECT_PLAYER.general[cpuTargetNo].countryFlag & bit) {
                                SELECT_PLAYER.country[j].owner = cpuNo;
                                SELECT_PLAYER.country[j].field_0x02 = 0xFF;
                            }
                        }
                        SELECT_PLAYER.general[cpuTargetNo].countryFlag = 0;
                        cpuOrder++;
                        if (cpuOrder >= GENERAL_MAX)
                            cpuOrder = 0;
                        return 1;
                    }
                }
            }
            n++;
        }
    }
    return 0;
}

/* Stores the territories of both lords, and the owner of each territory. */
void cStageSelect::setup_WinLose_country_list()
{
    s16 i;
    s16 num;
    u32 bit;

    memset(cpuCountry, 0xFF, sizeof(cpuCountry));
    memset(cpuTargetCountry, 0xFF, sizeof(cpuTargetCountry));
    for (i = 0; i < COUNTRY_MAX; i++)
        countryOwnerOld[i] = SELECT_PLAYER.country[i].owner;
    for (bit = 1, i = 0, num = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (SELECT_PLAYER.general[cpuTargetNo].countryFlag & bit) {
            cpuTargetCountry[num] = i;
            num++;
        }
    }
    for (bit = 1, i = 0, num = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (SELECT_PLAYER.general[cpuNo].countryFlag & bit) {
            cpuCountry[num] = i;
            num++;
        }
    }
}

/* Returns 1 when this lord attacks now. count: how many lords were asked before; once it reaches GENERAL_MAX, chance
   no longer decides. A lord who serves another one never attacks. */
int cStageSelect::check_worthy_CPU(u8 no, s16 count)
{
    u32 rnd;

    if (count >= GENERAL_MAX)
        rnd = 0;
    else
        rnd = Rnd() & 0xF;
    if (rnd < SELECT_PLAYER.general[no].battleRate && no < GENERAL_MAX && no != Game.playerNo &&
        SELECT_PLAYER.general[no].isAlive == 1) {
        if (SELECT_PLAYER.general[no].master != LORD_NONE)
            return 0;
        else
            return 1;
    }
    return 0;
}

/* Moves the parts in the list and makes the list of the parts for the next frame. */
void cStageSelect::move_ss_work()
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

void cStageSelect::ss_w_setup_init_data()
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
        if (stage_select_poly_data[no].polyKind == SS_POLY_END)
            return;
        work[no].use = 1;
        work[no].no = no;
        work[no].polyKind = stage_select_poly_data[no].polyKind;
        work[no].type = stage_select_poly_data[no].type;
        work[no].kind = stage_select_poly_data[no].kind;
        work[no].timer = stage_select_poly_data[no].timer;
        work[no].polyNo = polyNum[stage_select_poly_data[no].polyKind];
        work[no].dataNo = stage_select_poly_data[no].dataNo;
        work[no].bgNo = stage_select_poly_data[no].bgNo;
        work[no].flag = stage_select_poly_data[no].flag;
        *orderNextPos = no;
        orderNextPos++;
        workNum++;
        polyNum[stage_select_poly_data[no].polyKind]++;
        no++;
    }
}

/* Updates a part of the screen, once per frame: its type decides which function does it. */
void cStageSelect::ss_w_transcation(SSWk *wk)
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
    case 50:
        ss_w_prog_type50(wk);
        break;
    case 51:
        ss_w_prog_type51(wk);
        break;
    }
}

void cStageSelect::ss_w_SetCenter(SSWk *wk)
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

void cStageSelect::ss_w_get_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->GetUV(uv);
        break;
    }
}

void cStageSelect::ss_w_set_UV(SSWk *wk, VEC &uv)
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

void cStageSelect::ss_w_get_XYWH(SSWk *wk, VEC &xywh)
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

void cStageSelect::ss_w_set_XYWH(SSWk *wk, VEC &xywh)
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

void cStageSelect::ss_w_DrawOff(u8 polyKind, u16 no)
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

void cStageSelect::ss_w_DrawOn(u8 polyKind, u16 no)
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

void cStageSelect::ss_w_update(u8 polyKind, u16 no)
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

void cStageSelect::ss_w_Poly(cLoadID &file, SSWk *wk)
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

void cStageSelect::ss_w_SetTex(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetTexManager(&texManager);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetTexManager(&texManager);
        break;
    }
}

/* A part that is visible from the start, or shown and hidden on request. */
void cStageSelect::ss_w_prog_type00(SSWk *wk)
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
    default:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case SS_OFF:
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                break;
            case SS_ON:
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            }
        }
        break;
    }
}

/* A part that is shown and hidden; KIND_HOMELAND goes to the player's territory, KIND_ARROW is visible only for a moment. */
void cStageSelect::ss_w_prog_type01(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_ON) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->step++;
                if (wk->kind == KIND_HOMELAND) {
                    SSWk *place = &work[WORK_COUNTRY_LIGHT + convert_stage_name_data[Game.selectPlayerNo]];
                    wk->pos = place->pos;
                }
            }
        }
        break;
    case SS_STEP_ON:
        if (wk->kind == KIND_ARROW) {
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

/* A territory on the map: its point has the colour of its lord, or flashes. */
void cStageSelect::ss_w_prog_type02(SSWk *wk)
{
    if (wk->request) {
        switch (wk->action) {
        case MAP_OFF:
            wk->step = MAP_STEP_WAIT;
            wk->timer = 0;
            break;
        case MAP_LORD:
            wk->step = MAP_STEP_LORD;
            wk->timer = 0;
            setup_MAP_color(wk, 1, SELECT_PLAYER.country[wk->kind].owner, wk->rgba);
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
            break;
        case MAP_SELECT:
            wk->step = MAP_STEP_SELECT;
            wk->timer = 0;
            wk->disp = 1;
            wk->arg = FLASH_SELECT;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_ATTACK:
            wk->step = MAP_STEP_ATTACK;
            wk->disp = 1;
            wk->arg = FLASH_ATTACK;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_LAST_LORD:
            wk->step = SS_STEP_END;
            setup_MAP_color(wk, 1, SELECT_PLAYER.lastLord[Game.mode], wk->rgba);
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_RED: {
            VEC rgba;

            wk->step = SS_STEP_END;
            rgba[0] = 127.0f;
            rgba[1] = 0.0f;
            rgba[2] = 0.0f;
            rgba[3] = 128.0f;
            poly4FT[wk->polyNo]->SetRgba(rgba);
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        }
        case MAP_OWN:
            wk->step = MAP_STEP_OWN;
            wk->timer = 2;
            wk->subStep = MAP_SELECT_WAIT;
            wk->disp = 1;
            wk->arg = FLASH_OWN;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_WIN:
            wk->step = MAP_STEP_WIN;
            wk->timer = 2;
            wk->subStep = MAP_SELECT_WAIT;
            wk->disp = 1;
            wk->arg = FLASH_WINNER;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_LOSE:
            wk->step = MAP_STEP_LOSE;
            wk->timer = 0;
            wk->disp = 1;
            wk->arg = FLASH_LOSER;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case MAP_FLASH:
            wk->step = MAP_STEP_ATTACK;
            break;
        }
        wk->request = 0;
        wk->subStep = MAP_SELECT_WAIT;
    }
    switch (wk->step) {
    case MAP_STEP_WAIT: /* until the timer ends, then the point is hidden */
        wk->timer--;
        if (wk->timer <= 0) {
            wk->step++;
            setup_DISP_OFF_type_06(wk);
        }
        break;
    case MAP_STEP_STAY: /* keeps its colour */
        break;
    case MAP_STEP_LORD: /* takes the colour of its lord */
        wk->timer--;
        if (wk->timer <= 0) {
            wk->step = SS_STEP_END;
            setup_MAP_color(wk, 1, SELECT_PLAYER.country[wk->kind].owner, wk->rgba);
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    case MAP_STEP_SELECT:
        switch (wk->subStep) {
        case MAP_SELECT_WAIT: /* starts the flash */
            wk->timer--;
            if (wk->timer <= 0) {
                wk->subStep++;
                flash[wk->arg].action = FLASH_START;
                flash[wk->arg].timer = 0;
            }
            break;
        case MAP_SELECT_FLASH:
            poly4FT[wk->polyNo]->SetRgba(flash[wk->arg].rgba);
            break;
        }
        break;
    case MAP_STEP_ATTACK: /* flashes with FLASH_ATTACK; it starts without a wait, so the colour of FLASH_SELECT is never taken */
        if (wk->subStep == MAP_SELECT_WAIT) {
            if (flashState[FLASH_ATTACK] == FLASH_WAIT)
                poly4FT[wk->polyNo]->SetRgba(flash[FLASH_SELECT].rgba);
            else
                poly4FT[wk->polyNo]->SetRgba(flash[FLASH_ATTACK].rgba);
        }
        break;
    case MAP_STEP_OWN:
        poly4FT[wk->polyNo]->SetRgba(flash[wk->arg].rgba);
        break;
    case MAP_STEP_WIN: /* flashes, then takes the colour of the winner */
        if (flashState[wk->arg] == FLASH_END) {
            wk->request = 0;
            wk->step = MAP_STEP_STAY;
            setup_MAP_color(wk, 1, cpuNo, wk->rgba);
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
        } else {
            wk->timer--;
            if (wk->timer < 0)
                poly4FT[wk->polyNo]->SetRgba(flash[wk->arg].rgba);
        }
        break;
    case MAP_STEP_LOSE: /* flashes, then takes the colour of the winner too */
        if (flashState[wk->arg] == FLASH_END) {
            wk->request = 0;
            wk->step = MAP_STEP_STAY;
            setup_MAP_color(wk, 1, cpuNo, wk->rgba);
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
        } else {
            wk->timer--;
            if (wk->timer < 0)
                poly4FT[wk->polyNo]->SetRgba(flash[wk->arg].rgba);
        }
        break;
    case SS_STEP_END:
        break;
    }
}

/* Fades each flashing colour to its second value and back; all territories that flash together share one. */
void cStageSelect::FlashColorProcessing()
{
    s16 i;
    s16 j;
    s16 rest;
    f32 *to;

    for (i = 0; i < FLASH_MAX; i++) {
        SSWk *wk = &flash[i];
        SSFlashData *data = &FlashColorData[wk->kind];

        flashState[i] = FLASH_WAIT;
        if (wk->action == FLASH_START) {
            wk->timer--;
            if (wk->timer > 0)
                continue;
            wk->step = FLASH_STEP_INIT;
            wk->action = SS_OFF;
        }
        flashState[i] = FLASH_RUN;
        switch (wk->step) {
        case FLASH_STEP_INIT:
            wk->step++;
            to = data->to[0].rgba;
            for (j = 0; j < 4; j++)
                wk->rgba[j] = *to++;
            wk->speed.x = data->to[0].speed;
            wk->add.x = data->to[0].add;
            wk->timer = data->to[0].timer;
            flashCount[i] = data->to[1].count;
            break;
        case FLASH_STEP_FORTH:
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 0;
                to = data->to[1].rgba;
                rest = 3;
                for (j = 0; j < 3; j++) {
                    wk->rgba[j] += wk->speed.x;
                    f32 end = *to++;
                    if (wk->speed.x < 0.0f) {
                        if (wk->rgba[j] <= end) {
                            wk->rgba[j] = end;
                            rest--;
                        }
                    } else {
                        if (wk->rgba[j] >= end) {
                            wk->rgba[j] = end;
                            rest--;
                        }
                    }
                }
                wk->speed.x += wk->add.x;
                if (rest == 0) {
                    if (flashCount[i] != FLASH_ENDLESS) {
                        flashCount[i]--;
                        if (flashCount[i] <= 0) {
                            wk->step = FLASH_STEP_END;
                            flashCount[i] = 0;
                            break;
                        }
                    }
                    wk->step = FLASH_STEP_BACK;
                    to = data->to[1].rgba;
                    for (j = 0; j < 4; j++)
                        wk->rgba[j] = *to++;
                    wk->speed.x = data->to[1].speed;
                    wk->add.x = data->to[1].add;
                    wk->timer = data->to[1].timer;
                }
            }
            break;
        case FLASH_STEP_BACK:
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 0;
                /* the territories of the loser take the colour of the winner */
                if (i == FLASH_LOSER)
                    data = &FlashColorData[FLASH_DATA_LORD + cpuNo];
                to = data->to[0].rgba;
                rest = 3;
                for (j = 0; j < 3; j++) {
                    wk->rgba[j] += wk->speed.x;
                    f32 end = *to++;
                    if (wk->speed.x < 0.0f) {
                        if (wk->rgba[j] <= end) {
                            wk->rgba[j] = end;
                            rest--;
                        }
                    } else {
                        if (wk->rgba[j] >= end) {
                            wk->rgba[j] = end;
                            rest--;
                        }
                    }
                }
                wk->speed.x += wk->add.x;
                if (rest == 0) {
                    if (flashCount[i] != FLASH_ENDLESS) {
                        flashCount[i]--;
                        if (flashCount[i] <= 0) {
                            wk->step = FLASH_STEP_END;
                            flashCount[i] = 0;
                            break;
                        }
                    }
                    wk->step = FLASH_STEP_FORTH;
                    to = data->to[0].rgba;
                    for (j = 0; j < 4; j++)
                        wk->rgba[j] = *to++;
                    wk->speed.x = data->to[0].speed;
                    wk->add.x = data->to[0].add;
                    wk->timer = data->to[0].timer;
                }
            }
            break;
        case FLASH_STEP_END:
            wk->step++;
            flashState[i] = FLASH_END;
            break;
        case FLASH_STEP_OVER:
            break;
        }
    }
}

/* Sets the next colour of a territory that flashes; SSWk::arg counts them. Returns 0 after the last one. Nothing calls it. */
int cStageSelect::setup_MAP_flash_color(SSWk *wk, u8 no)
{
    VEC rgba;

    wk->timer--;
    if (wk->timer > 0)
        return 1;
    if (map_flash_color_data[no].rgba[0] == SSMapFlashData::END)
        return 0;
    wk->arg++;
    if (map_flash_color_data[no].rgba[0] == SSMapFlashData::LORD) {
        wk->timer = map_flash_color_data[no].timer;
        setup_MAP_color(wk, 1, countryOwnerOld[wk->kind], rgba);
        poly4FT[wk->polyNo]->SetRgba(rgba);
        return 1;
    } else {
        rgba[0] = map_flash_color_data[no].rgba[0];
        rgba[1] = map_flash_color_data[no].rgba[1];
        rgba[2] = map_flash_color_data[no].rgba[2];
        rgba[3] = map_flash_color_data[no].rgba[3];
        wk->timer = map_flash_color_data[no].timer;
        poly4FT[wk->polyNo]->SetRgba(rgba);
        return 1;
    }
}

/* Gets the colour of a lord's territories. */
void cStageSelect::setup_MAP_color(SSWk *wk, u8, u16 lord, VEC &rgba)
{
    for (s16 i = 0; i < 3; i++)
        rgba[i] = stage_map_color_data[lord][i];
    rgba[3] = 127.0f;
}

/* A part that slides to its position; no part has this type. */
void cStageSelect::ss_w_prog_type03(SSWk *wk)
{
    VEC uv;   /* not used */
    VEC xywh; /* not used */

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF)
            wk->step = SLIDE_WAIT;
        break;
    case SLIDE_WAIT:
        wk->timer--;
        if (wk->timer != 0) {
            wk->step++;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            wk->targetX = ss_type03_speed_data[wk->kind].targetX;
            wk->targetY = ss_type03_speed_data[wk->kind].targetY;
            wk->speed.x = ss_type03_speed_data[wk->kind].speedX;
            wk->speed.y = ss_type03_speed_data[wk->kind].speedY;
            wk->add.x = ss_type03_speed_data[wk->kind].addX;
            wk->add.y = ss_type03_speed_data[wk->kind].addY;
        }
        break;
    case SLIDE_MOVE:
        if (move_XY(wk) == 0)
            wk->step++;
        break;
    }
}

/* A part that is shown and hidden, or whose alpha rises and falls all the time: the red light while the player is attacked. */
void cStageSelect::ss_w_prog_type04(SSWk *wk)
{
    if (wk->request == 1) {
        if (wk->action == SS_OFF)
            wk->step = SS_STEP_ON;
    }
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->request) {
            if (wk->action) {
                wk->timer--;
                if (wk->timer <= 0) {
                    wk->step++;
                    if (wk->action != SS_FADE_IN)
                        FadeOut_Alpha(wk, 128.0f);
                }
            }
        }
        break;
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->step = SS_STEP_FADE_OUT;
            wk->action = SS_OFF;
            wk->timer = 0;
            wk->alpha = 127.0f;
            wk->alphaSpeed = 1.5875f;
            wk->alphaMax = 31.75f;
            FadeOut_Alpha(wk, 127.0f);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->step = SS_STEP_FADE_IN;
            wk->disp = 1;
            wk->action = SS_ON;
            wk->timer = 0;
            wk->alpha = 0.0f;
            wk->alphaMax = 51.2f;
            wk->alphaSpeed = 51.2f / 60.0f;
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
        break;
    case SS_STEP_FADE_OUT: /* fades out, then in again, without an end */
        wk->timer--;
        if (wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= wk->alphaMax) {
                wk->step = SS_STEP_FADE_IN;
                wk->alpha = wk->alphaMax;
                FadeOut_Alpha(wk, wk->alpha);
                wk->alphaMax = 51.2f;
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    case SS_STEP_FADE_IN:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha += wk->alphaSpeed;
            if (wk->alpha >= wk->alphaMax) {
                wk->step = SS_STEP_FADE_OUT;
                wk->alpha = wk->alphaMax;
                FadeOut_Alpha(wk, wk->alpha);
                wk->alphaMax = 0.0f;
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    }
}

/* Sets only the alpha of an image. */
void cStageSelect::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* w, h, targetW, targetH, speedW, speedH, addW, addH */
f32 ss_type05_data[][8] = {
    { 512.0f, 1.0f, 512.0f, 512.0f, 0.0f, 20.0f, 0.0f, 10.0f },
};

/* A part that grows to its size: the black behind the title, from a line to the whole screen. */
void cStageSelect::ss_w_prog_type05(SSWk *wk)
{
    f32 *data;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_ON)
            wk->step = OPEN_WAIT;
        break;
    case OPEN_WAIT:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->request = 0;
            wk->step++;
            if (wk->dataNo != DATA_TITLE) {
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
            ss_w_SetCenter(wk);
            data = ss_type05_data[wk->kind];
            if (wk->kind < 2) {
                wk->w = *data++;
                wk->h = *data++;
            } else {
                data += 2;
            }
            wk->targetW = *data++;
            wk->targetH = *data++;
            wk->speedW = *data++;
            wk->speedH = *data++;
            wk->addW = *data++;
            wk->addH = *data;
        }
        break;
    case OPEN_GROW:
        if (move_widthXY(wk) == 0)
            wk->step = SS_STEP_END;
        break;
    default: /* until it is requested again */
        if (wk->request == 1)
            wk->step = OPEN_WAIT;
        break;
    }
}

/* The panel of a lord with an image of the stage; kind: its index in the row. The first panel is bright, the others
   are dark; they change places when the player turns the row. */
void cStageSelect::ss_w_prog_type06(SSWk *wk)
{
    static int texOld; /* not used */
    static int texNo;
    VEC xywh; /* not used */
    u8 no;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_ON) {
            wk->step = SS_STEP_ON;
            wk->request = 0;
            no = convert_stage_photo_data[panelLord[wk->kind]];
            if (panelLord[wk->kind] == LORD_SHINGEN)
                no = SelectSHINGENStage();
            if (SELECT_PLAYER.extraStage == STAGE_NONE) {
                switch (Game.selectPlayerNo) {
                case LORD_MITSUHIDE:
                    if (panelLord[wk->kind] == LORD_NOBUNAGA)
                        no = PLACE_HONNOUJI_B;
                    break;
                case LORD_NOBUNAGA:
                    if (panelLord[wk->kind] == LORD_MITSUHIDE)
                        no = PLACE_HONNOUJI_B;
                    break;
                case LORD_YUKIMURA:
                case LORD_SHINGEN:
                case LORD_SASUKE:
                    if (panelLord[wk->kind] == LORD_KENSHIN)
                        no = PLACE_KAWANAKAJIMA_B;
                    break;
                case LORD_KENSHIN:
                    if (panelLord[wk->kind] == LORD_SHINGEN)
                        no = PLACE_KAWANAKAJIMA_B;
                    break;
                }
            }
            texNo = no + TEX_PANEL;
            poly4FT[wk->polyNo]->SetVramInfo(texNo);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            if (wk->kind != 0)
                SetupDark(wk, 0.5f);
            else
                SetupDark(wk, 1.0f);
        }
        break;
    case SS_STEP_ON:
        if (wk->request == 1) {
            switch (wk->action) {
            case SS_OFF:
                wk->timer--;
                if (wk->timer < 0) {
                    wk->step = SS_STEP_OFF;
                    wk->request = 0;
                    wk->disp = 0;
                    ss_w_DrawOff(wk->polyKind, wk->polyNo);
                }
                break;
            case PANEL_ENEMY:
                wk->timer--;
                if (wk->timer < 0) {
                    wk->request = 0;
                    poly4FT[wk->polyNo]->SetVramInfo(TEX_PANEL + PLACE_DEFENCE);
                    ss_w_DrawOn(wk->polyKind, wk->polyNo);
                }
                break;
            case PANEL_MOVE:
                wk->timer--;
                if (wk->timer < 0) {
                    wk->request = 0;
                    poly4FT[wk->polyNo]->SetVramInfo(TEX_PANEL + PLACE_HONNOUJI_B);
                    ss_w_DrawOn(wk->polyKind, wk->polyNo);
                }
                break;
            case PANEL_HONNOUJI:
                wk->timer--;
                if (wk->timer < 0) {
                    wk->request = 0;
                    poly4FT[wk->polyNo]->SetVramInfo(TEX_PANEL + PLACE_HONNOUJI_A);
                    ss_w_DrawOn(wk->polyKind, wk->polyNo);
                }
                break;
            }
        }
        if (wk->action != PANEL_MOVE)
            break;
        wk->action = SS_ON;
        wk->step++;
        panelMoveNum++;
        SetupStagePanelNextPos(wk);
        if (panelPad == SCE_PADLright) {
            poly4FT[wk->polyNo]->SetPriority(wk->priority);
            if (wk->kind != 0)
                SetupDark(wk, 0.5f);
            else
                SetupDark(wk, 1.0f);
            if (wk->kind != 0)
                break;
        }
        /* fall through */
    case PANEL_STEP_START: /* until it moves */
        wk->timer--;
        if (wk->timer <= 0) {
            move_XY(wk);
            if (panelPad == SCE_PADLleft)
                poly4FT[wk->polyNo]->SetPriority(wk->priority);
            move_widthXY(wk);
            if (wk->kind != 0)
                SetupDark(wk, 0.5f);
            else
                SetupDark(wk, 1.0f);
            wk->timer--;
            if (wk->timer <= 0)
                wk->step++;
        }
        break;
    case PANEL_STEP_MOVE: /* until it is at its next position */
        if (move_XY(wk) == 0) {
            if (move_widthXY(wk) == 0) {
                wk->step = SS_STEP_ON;
                panelMoveNum--;
                if (panelPad == SCE_PADLleft) {
                    poly4FT[wk->polyNo]->SetPriority(wk->priority);
                    if (wk->kind != 0)
                        SetupDark(wk, 0.5f);
                    else
                        SetupDark(wk, 1.0f);
                }
            }
        }
        break;
    }
}

/* Shingen can have two territories: chooses the one that is nearer to the player, and returns its STAGE_PLACE. */
int cStageSelect::SelectSHINGENStage()
{
    int flag = SELECT_PLAYER.general[LORD_SHINGEN].countryFlag;

    if ((flag & SHINGEN_COUNTRIES) == SHINGEN_COUNTRIES) {
        int own = SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag;

        if (own & COUNTRY_PART_1) {
            selectCountryFlag = 1 << PLACE_KAWANAKAJIMA_A;
            return PLACE_KAWANAKAJIMA_A;
        } else if (own & COUNTRY_PART_2) {
            selectCountryFlag = 1 << PLACE_NAGASHINO;
            return PLACE_NAGASHINO;
        }
    } else if (!(flag & (1 << PLACE_KAWANAKAJIMA_A))) {
        selectCountryFlag = 1 << PLACE_NAGASHINO;
        return PLACE_NAGASHINO;
    }
    selectCountryFlag = 1 << PLACE_KAWANAKAJIMA_A;
    return PLACE_KAWANAKAJIMA_A;
}

/* Frames until each panel moves; to the left they depend on the number of panels. */
u16 StagePanelNextPosTimeDataR[cStageSelect::PANEL_MAX] = { 0, 0, 0, 0, 0 };
u16 StagePanelNextPosTimeDataL[cStageSelect::PANEL_MAX][cStageSelect::PANEL_MAX] = {
    { 0, 0, 0, 0, 0 },
    { 0, 3, 4, 0, 0 },
    { 0, 2, 3, 4, 0 },
    { 0, 1, 2, 3, 4 },
    { 0, 1, 2, 3, 4 },
};

/* Sets how the panel moves to the next position. */
void cStageSelect::SetupStagePanelNextPos(SSWk *wk)
{
    SSPanelMoveData *data;

    switch (panelPad) {
    case SCE_PADLright:
        wk->kind--;
        if (wk->kind == 0xFF)
            wk->kind = panelNum - 1;
        data = &photo_panel_Rdata[panelNum - 1][wk->kind];
        wk->timer = StagePanelNextPosTimeDataR[wk->kind];
        break;
    case SCE_PADLleft:
        wk->kind++;
        if (wk->kind >= panelNum)
            wk->kind = 0;
        data = &photo_panel_Ldata[panelNum - 1][wk->kind];
        wk->timer = StagePanelNextPosTimeDataL[panelNum - 1][wk->kind];
        break;
    }
    wk->targetX = panelPos[wk->kind].x;
    wk->targetY = panelPos[wk->kind].y;
    wk->targetW = panelPos[wk->kind].w;
    wk->targetH = panelPos[wk->kind].h;
    wk->speed.x = data->speedX;
    wk->speed.y = data->speedY;
    wk->add.x = data->addX;
    wk->add.y = data->addY;
    wk->speedW = data->speedW;
    wk->speedH = data->speedH;
    wk->addW = data->addW;
    wk->addH = data->addH;
    wk->priority = data->priority;
    if (wk->targetX == wk->pos.x)
        wk->targetX = wk->pos.x;
    if (wk->targetY == wk->pos.y)
        wk->targetY = wk->pos.y;
}

/* Sets the brightness of an image, 1.0f = full. */
void cStageSelect::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* Hides a part; only the territories use it. */
void cStageSelect::setup_DISP_OFF_type_06(SSWk *wk)
{
    wk->disp = 0;
    ss_w_DrawOff(wk->polyKind, wk->polyNo);
}

/* The frame around the first panel: takes one of the flashing colours, and disappears for a moment when the panels move. */
void cStageSelect::ss_w_prog_type07(SSWk *wk)
{
    switch (wk->step) {
    case COLOUR_INIT:
        wk->step = COLOUR_ON;
        wk->disp = 1;
        wk->arg = FLASH_FRAME;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    case COLOUR_ON:
        if (wk->request) {
            switch (wk->action) {
            case SS_OFF:
                wk->timer--;
                if (wk->timer <= 0) {
                    wk->request = 0;
                    wk->step = COLOUR_AWAY;
                    wk->disp = 0;
                    wk->timer = 8;
                    ss_w_DrawOff(wk->polyKind, wk->polyNo);
                    return;
                }
                break;
            case MAP_ATTACK:
                wk->timer--;
                if (wk->timer <= 0) {
                    wk->request = 0;
                    wk->arg = FLASH_ATTACK;
                }
                break;
            }
        }
        break;
    case COLOUR_AWAY:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->step = COLOUR_ON;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
    poly4FT[wk->polyNo]->SetRgba(flash[wk->arg].rgba);
}

#define TYPE08_SIZE_START(wk) \
    (wk)->w = *data++; \
    (wk)->h = *data++; \
    (wk)->targetW = *data++; \
    (wk)->targetH = *data++; \
    (wk)->speedW = *data++; \
    (wk)->speedH = *data++; \
    (wk)->addW = *data++; \
    (wk)->addH = *data

/* w, h, targetW, targetH, speedW, speedH, addW, addH. The first row is the fall of the title; the others, larger and
   smaller once more, are never used, see ss_w_prog_type08(). */
f32 ss_type08_data[][8] = {
    { 927.0f, 579.0f, 309.0f, 193.0f, -30.0f, -15.0f, -9.0f, -6.0f },
    { 309.0f, 193.0f, 339.9f, 212.3f, 100.0f, 100.0f, 0.0f, 0.0f },
    { 339.9f, 212.3f, 278.1f, 173.7f, -100.0f, -100.0f, 0.0f, 0.0f },
    { 278.1f, 173.7f, 309.0f, 193.0f, 100.0f, 100.0f, 0.0f, 0.0f },
};

ShakeParam SS_ShakeData = { { 15.0f, 15.0f, 0.0f, 0.0f }, { 0.75f, 0.8f, 0.0f, 0.0f }, { 1, 1, 0, 0 }, 0.4f };

/* The title of the battle: it shrinks to its size, then it shakes. */
void cStageSelect::ss_w_prog_type08(SSWk *wk)
{
    VEC out;
    f32 *data;

    switch (wk->step) {
    case SS_STEP_OFF: /* until its image is loaded */
        if (wk->action == SS_OFF)
            return;
        if (isTitleLoaded) {
            wk->step++;
            wk->subStep = TITLE_SIZE_STAY;
            wk->animeNo = 0;
            wk->speed = wk->pos; /* its position */
            shakeParam = SS_ShakeData;
            shake.init(&shakeParam, 2);
        }
        break;
    case TITLE_WAIT: /* until it appears */
        wk->timer--;
        if (wk->timer <= 0) {
            wk->step++;
            wk->request = 0;
            ss_w_SetCenter(wk);
            data = ss_type08_data[0];
            TYPE08_SIZE_START(wk);
            SndSE.seReq2D(Game.get_core0BankNo(), SE_TITLE, 0);
        }
        break;
    case TITLE_FALL: /* shrinks to its size */
        if (move_widthXY(wk) == 0) {
            wk->step++;
            wk->subStep = TITLE_SIZE_CHANGE;
            wk->timer = 0;
        }
        isTitleReady = 1;
        break;
    case TITLE_DOWN: /* one frame */
        wk->timer--;
        if (wk->timer <= 0) {
            wk->step++;
            wk->timer = 60;
        }
        isTitleReady = 1;
        break;
    case TITLE_SHAKE: /* shakes for 60 frames */
        shake.shake(out, 0);
        wk->pos.x = wk->speed.x + out[0];
        wk->pos.y = wk->speed.y + out[1];
        wk->timer--;
        if (wk->timer <= 0) {
            wk->step++;
            isTitleEnd = 1;
        }
        isTitleReady = 1;
        break;
    default:
        isTitleReady = 1;
        break;
    }
    switch (wk->subStep) {
    case TITLE_SIZE_STAY:
        break;
    case TITLE_SIZE_CHANGE:
        if (move_widthXY(wk) == 0) {
            wk->animeNo++;
            if (wk->animeNo >= 4) { /* a slip: the condition is the wrong way round, so the rows after the first one are never used */
                data = ss_type08_data[wk->animeNo];
                TYPE08_SIZE_START(wk);
            } else {
                wk->subStep = TITLE_SIZE_END;
            }
        }
        break;
    }
}

#define CURSOR_EFFECT_START(wk, w, h) \
    data = ss_cursor_effect_data[0]; \
    (wk)->speedW = *data++; \
    (wk)->speedH = *data++; \
    (wk)->addW = *data++; \
    (wk)->addH = *data++; \
    scaleW = *data++; \
    (wk)->targetW = (w) * scaleW; \
    scaleH = *data; \
    (wk)->targetH = (h) * scaleH

/* speedW, speedH, addW, addH, and the final size as a factor of the first size; only the first row is used */
f32 ss_cursor_effect_data[][6] = {
    { 0.4f, 0.4f, 0.0f, 0.0f, 1.7f, 1.7f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 1.1f, 1.1f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 1.1f, 1.1f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 1.1f, 1.1f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 1.1f, 1.1f },
};

/* not used */
f32 ss_cursor_effect_data2[5] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f };
f32 ss_cursor_correct_data[5][6] = { { 0.0f } };

/* A light that grows out of a territory, again and again; nothing requests it. */
void cStageSelect::ss_w_prog_type09(SSWk *wk)
{
    VEC uv;   /* not used */
    VEC xywh; /* not used */
    VEC rgba; /* not used */
    f32 *data;
    f32 scaleW;
    f32 scaleH;

    switch (wk->step) {
    case SS_LIGHT_OFF:
        if (wk->action == SS_OFF)
            return;
        wk->timer--;
        if (wk->timer > 0)
            return;
        wk->step++;
        CURSOR_EFFECT_START(wk, wk->w, wk->h);
        /* the size at the start */
        wk->speed.x = wk->w;
        wk->speed.y = wk->h;
        break;
    case SS_LIGHT_APPEAR:
        wk->step = SS_LIGHT_GROW;
        wk->disp = 1;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        /* fall through */
    case SS_LIGHT_GROW:
        if (wk->action == SS_OFF) {
            wk->step = SS_LIGHT_OFF;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
            return;
        }
        break;
    }
    if (move_widthXY(wk) == 0) {
        CURSOR_EFFECT_START(wk, wk->speed.x, wk->speed.y);
        wk->w = wk->speed.x;
        wk->h = wk->speed.y;
    }
}

/* Frames for which the swords are visible and hidden in turn, -1 = the end */
s16 SS_typ10FlashData[][12] = {
    { 20, 5, 20, 5, 20, 5, 20, -1, 0, 0, 0, 0 },
    { 20, 5, 20, 5, 20, 5, 20, -1, 0, 0, 0, 0 },
};

/* The two swords on a territory. They blink: they are moved below the screen and back. */
void cStageSelect::ss_w_prog_type10(SSWk *wk)
{
    if (wk->request) {
        wk->request = 0;
        if (wk->action == SS_ON)
            wk->step = SS_STEP_OFF;
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_END;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
    }
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_ON) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->step++;
                wk->timer = SS_typ10FlashData[wk->kind][0];
                wk->arg = 1;
                wk->disp = 1;
                wk->pos = wk->add;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
        }
        break;
    case BLINK_ON:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->timer = SS_typ10FlashData[wk->kind][wk->arg];
            if (wk->timer == -1) {
                wk->step = SS_STEP_END;
                wk->pos = wk->add;
                wk->pos.y += 500.0f;
            } else {
                wk->step = BLINK_AWAY;
                wk->arg++;
                wk->pos = wk->add;
                wk->pos.y += 500.0f;
            }
        }
        break;
    case BLINK_AWAY: /* hidden below the screen */
        wk->timer--;
        if (wk->timer <= 0) {
            wk->timer = SS_typ10FlashData[wk->kind][wk->arg];
            if (wk->timer == -1) {
                wk->step = SS_STEP_END;
                wk->pos = wk->add;
                wk->pos.y += 500.0f;
            } else {
                wk->step = BLINK_ON;
                wk->arg++;
                wk->pos = wk->add;
            }
        }
        break;
    }
}

void cStageSelect::ss_w_prog_type11(SSWk *)
{
    VEC xywh; /* not used */
}

/* A text; no part has this type. */
void cStageSelect::ss_w_prog_type50(SSWk *wk)
{
    SSLetterData *data = &ss_letter_pos_data[wk->kind];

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
            VEC rgba;

            rgba = ss_letter_color_data[data->color];
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX,
                                 data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
        }
        break;
    }
}

/* A number of the character's values, see NUMBER_KIND. */
void cStageSelect::ss_w_prog_type51(SSWk *wk)
{
    int value;
    SSNumberData *data = &ss_numerical_pos_data[wk->kind];

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        wk->timer--;
        if (wk->timer > 0)
            break;
        wk->disp = 1;
        wk->step++;
        switch (wk->kind) {
        case NUMBER_LEVEL:
        case NUMBER_COMBO:
        case NUMBER_LIFE:
        case NUMBER_ATTACK:
        case NUMBER_DEFENCE:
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
                return;
            case SS_RELEASE:
                wk->use = 0;
                wk->disp = 0;
                wk->number.drawOff();
                wk->number.release();
                return;
            }
        }
        switch (wk->kind) {
        case NUMBER_LEVEL:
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
        VEC rgba;
        rgba = ss_letter_color_data[data->color];
        wk->number.drawInt(value, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX,
                           data->scaleY, rgba, data->pri, data->isRight, data->digits, data->center, NULL, 0);
        break;
    }
}

/* Moves a part towards its target. Returns 0 when it is there. */
int cStageSelect::move_XY(SSWk *wk)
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
    return rest;
}

/* The same for the size. */
int cStageSelect::move_widthXY(SSWk *wk)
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

/* The left stick counts as the arrow buttons; a held button repeats. */
void cStageSelect::ss_auto_repeat()
{
    u32 on = 0;
    u16 stick = 0;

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
        padRepeatStep = SS_REPEAT_START;
        padRepeatTimer = 0;
        padRepeat = pad.trg;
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
                padRepeat = stick | pad.on;
            } else {
                padRepeat = pad.trg;
            }
            break;
        }
    }
}

/* Left and right move the panels; the first panel is the chosen lord. */
void cStageSelect::select_EM()
{
    u8 lords[COUNTRY_MAX]; /* filled, but never read */
    s16 i;
    s16 no;
    u32 bit;

    selectWk.step = SS_STEP_ON;
    if (nextLordNum == 1)
        return;
    if (!(padRepeat & (SCE_PADLleft | SCE_PADLright)))
        return;
    if (panelMoveNum > 0)
        return;
    if (padRepeat & SCE_PADLleft) {
        panelPad = SCE_PADLright;
        work[WORK_ARROW_LEFT].action = SS_ON;
        work[WORK_ARROW_LEFT].timer = 8;
        panelCursor++;
        if (panelCursor >= nextLordNum)
            panelCursor = 0;
    } else if (padRepeat & SCE_PADLright) {
        panelPad = SCE_PADLleft;
        work[WORK_ARROW_RIGHT].action = SS_ON;
        work[WORK_ARROW_RIGHT].timer = 8;
        panelCursor--;
        if (panelCursor < 0)
            panelCursor = nextLordNum - 1;
    }
    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    for (i = 0; i < panelCursor; i++)
        lords[i] = panelLord[i];
    no = panelCursor;
    for (i = 0; i < panelNum; i++) {
        panelLord[i] = nextLord[no];
        no++;
        if (no >= panelNum)
            no = 0;
    }
    for (i = 0; i < panelNum; i++)
        work[WORK_PANEL + i].action = PANEL_MOVE;
    work[WORK_PANEL_FRAME].request = 1;
    work[WORK_PANEL_FRAME].action = SS_OFF;
    work[WORK_PANEL_FRAME].timer = 0;
    selectLord = panelLord[0];
    for (i = 0; i < LORD_PICTURE_MAX; i++)
        work[WORK_LORD_NAME + i].action = SS_OFF;
    work[WORK_LORD_NAME + convert_EMID_to_name_data[selectLord]].action = SS_ON;
    for (i = 0; i < LORD_PICTURE_MAX; i++)
        work[WORK_LORD + i].action = SS_OFF;
    work[WORK_LORD + convert_EMID_to_name_data[selectLord]].action = SS_ON;
    SetupStageName();
    for (i = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (SELECT_PLAYER.general[selectLord].countryFlag & bit) {
            work[WORK_COUNTRY + i].request = 1;
            work[WORK_COUNTRY + i].action = MAP_SELECT;
        } else {
            work[WORK_COUNTRY + i].request = 1;
            work[WORK_COUNTRY + i].action = MAP_LORD;
        }
    }
}

/* Shows the name of the stage of the chosen lord. */
void cStageSelect::SetupStageName()
{
    s16 i;
    int isSpecial = 0;

    for (i = 0; i < STAGE_NAME_MAX; i++)
        work[WORK_STAGE_NAME + i].action = SS_OFF;
    if (selectLord == LORD_KENSHIN) {
        if (Game.selectPlayerNo == LORD_SHINGEN || Game.selectPlayerNo == LORD_YUKIMURA || Game.selectPlayerNo == LORD_SASUKE) {
            work[WORK_STAGE_NAME + PLACE_KAWANAKAJIMA_B].action = SS_ON;
            isSpecial = 1;
        }
    }
    if (!isSpecial) {
        if (selectLord != LORD_SHINGEN) {
            work[WORK_STAGE_NAME + convert_stage_name_data[selectLord]].action = SS_ON;
        } else {
            switch (selectCountryFlag) {
            case 1 << PLACE_NAGASHINO:
                work[WORK_STAGE_NAME + PLACE_NAGASHINO].action = SS_ON;
                break;
            case 1 << PLACE_KAWANAKAJIMA_A:
            default:
                work[WORK_STAGE_NAME + PLACE_KAWANAKAJIMA_A].action = SS_ON;
                break;
            }
        }
    }
}

/* Returns the stage if this character has a special one against the chosen lord, else STAGE_NONE. */
int cStageSelect::Setup_SpecialCombination()
{
    int stage = STAGE_NONE;

    if (selectLord == LORD_KENSHIN) {
        if (Game.selectPlayerNo == LORD_SHINGEN || Game.selectPlayerNo == LORD_YUKIMURA || Game.selectPlayerNo == LORD_SASUKE)
            stage = STAGE_KAWANAKAJIMA_B;
    }
    return stage;
}

/* Replaces a texture and builds the part again. */
int cStageSelect::Substitution_Tex(u8 no, u32 fileNo, u32 newFileNo)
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

/* Returns 1 when the AI lords go on with their battles: more lords are left than the course of the war wants,
   or more are next to the player than there are panels. */
int cStageSelect::judge_CPU_battle()
{
    s16 i;
    s16 j;
    s16 num;
    u32 bit;
    u32 next;
    int lordNum;
    int restNum;

    isCpuAnywhere = 0;
    lordNum = research_force_number();
    restNum = CPU_battle_judge_data[SELECT_PLAYER.progressNo][SELECT_PLAYER.battleNum[Game.mode]];
    if (restNum < 2 && lordNum > restNum) {
        isCpuAnywhere = 1;
        return 1;
    }
    next = research_next_country(Game.selectPlayerNo, 0);
    judgeLordNum = 0;
    for (i = 0, num = 0, bit = 1; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (next & bit) {
            if (num != 0) {
                for (j = 0; j < num; j++) {
                    if (CheckSameLord(i, num)) {
                        nextLord[num] = SELECT_PLAYER.country[i].owner;
                        num++;
                        judgeLordNum++;
                    }
                }
            } else {
                nextLord[0] = SELECT_PLAYER.country[i].owner;
                num++;
                judgeLordNum++;
            }
        }
    }
    if (judgeLordNum > PANEL_MAX)
        return 1;
    return lordNum > restNum;
}

/* The file with the title image of each STAGE */
u32 SS_load_tex_data[] = {
    0x2B6, 0x2B7, 0x2B8, 0x2B9, 0x2BA, 0x2BB, 0x2BC, 0x2BD, 0x2BE,
    0x2BF, 0x2C0, 0x2C1, 0x2C2, 0x2C3, 0x2C4, 0x2C5, 0x2C6, 0x2C7,
};

/* Loads the image with the title of the battle while the map is shown. */
void cStageSelect::ControlAsyncLoad()
{
    enum
    {
        STEP_START = 0,
        STEP_REQUEST = 1,
        STEP_LOAD = 2,
        STEP_ALL = 3,
        TEX_NO = 4,
        PRIORITY = 1
    };
    SSWk *wk;
    SSWk *load;

    grIdStrManager->InitFrame();
    wk = &work[WORK_TITLE];
    load = &loadWk;
    switch (load->step) {
    case STEP_START: /* until a title is requested */
        if (load->request == 0)
            break;
        Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
        load->step++;
        load->subStep = 0;
        load->request = 0;
        loadNo = Game.selectRoom;
        if (loadNo >= 18)
            loadNo = 0;
        loadTexNo = TEX_NO;
        isTitleLoaded = 0;
        asyncLoad.init();
        /* fall through */
    case STEP_REQUEST:
        load->step = STEP_LOAD;
        asyncLoad.registTexture(SS_load_tex_data[loadNo], loadTexNo, PRIORITY);
        break;
    case STEP_LOAD: /* until it is loaded */
        asyncLoad.loading();
        if (asyncLoad.isLoadEnd(loadTexNo) == 1) {
            load->step = STEP_ALL;
            isTitleLoaded = 1;
        }
        break;
    }
    if (load->subStep == 0 && isTitleReady && isTitleLoaded) {
        PolyData poly = loadId.getPolyDataID(wk->dataNo)->poly;
        ss_w_get_XYWH(wk, poly.xywh);
        ss_w_set_XYWH(wk, poly.xywh);
        asyncLoad.RegistPoly(TEX_NO, &poly);
    }
    switch (load->step) {
    case STEP_START:
    case STEP_ALL:
        break;
    case STEP_REQUEST:
    case STEP_LOAD:
        Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
        break;
    }
}

/* Moves the layers; the pause, which would fade the message out, is never requested. */
void cStageSelect::BG_Control()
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
            msg[0].fade.isOn = 1;
            msg[0].fade.alpha = 128.0f;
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
    msg[0].fade.alpha = pauseAlpha;
    for (i = 0; i < BG_MAX; i++) {
        wk = &bg[i];
        wk->isMoving = 0;
        xy = wk->pos;
        for (j = 3; j > 0; j--)
            xy[j] = xy[j - 1];
        if (wk->request) {
            wk->timer--;
            if (wk->timer > 0)
                return; /* the layers after it wait too */
            wk->request = 0;
            if (wk->action == BG_ACTION_MOVE) {
                wk->step = BG_STEP_MOVE;
                wk->targetX = ss_BG_speed_data[wk->kind].targetX;
                wk->targetY = ss_BG_speed_data[wk->kind].targetY;
                wk->speedX = ss_BG_speed_data[wk->kind].speedX;
                wk->speedY = ss_BG_speed_data[wk->kind].speedY;
                wk->addX = ss_BG_speed_data[wk->kind].addX;
                wk->addY = ss_BG_speed_data[wk->kind].addY;
            }
        }
        if (wk->step == BG_STEP_MOVE) {
            if (BGmove_XY(wk) == 0)
                wk->step = BG_STEP_STOP;
            else
                wk->isMoving = 1;
        }
    }
}

/* The same as move_XY(), for a layer. */
int cStageSelect::BGmove_XY(BGWk *wk)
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

f32 SS_MoveBGTimeData[12] = { 0.0f }; /* not used */

void cStageSelect::SetupMoveBG(u8)
{
}

/* The fade of the whole screen: from black at the start, to black at the end together with the music. */
void cStageSelect::BlackOut()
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
            if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) != cADX::CHANNEL_NONE) {
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_EVENT), cADX::FADE_OUT, SSBlackOut::MUSIC_FADE_TIME, -1.0f);
                blackOut.musicTimer = SSBlackOut::MUSIC_TIME;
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

/* Gives a panel to each lord next to the player, at most five. */
void cStageSelect::SetupNextBattleCountry()
{
    s16 i;
    s16 j;
    s16 num;
    u32 next;
    u32 bit = 1;

    next = research_next_country(Game.selectPlayerNo, 0);
    nextLordNum = 0;
    for (i = 0, num = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
        if (next & bit) {
            if (num != 0) {
                for (j = 0; j < num; j++) {
                    if (CheckSameLord(i, num)) {
                        nextLord[num] = SELECT_PLAYER.country[i].owner;
                        num++;
                        nextLordNum++;
                        if (nextLordNum >= PANEL_MAX) {
                            nextLordNum = PANEL_MAX;
                            goto end; /* the list is full: leaves both loops */
                        }
                    }
                }
            } else {
                nextLord[0] = SELECT_PLAYER.country[i].owner;
                num++;
                nextLordNum++;
                if (nextLordNum >= PANEL_MAX) {
                    nextLordNum = PANEL_MAX;
                    break;
                }
            }
        }
    }
end:
    for (i = 0; i < nextLordNum; i++)
        panelLord[i] = nextLord[i];
    selectLord = panelLord[0];
    panelNum = nextLordNum;
}

/* Returns 0 when the owner of this territory is in the list already. */
int cStageSelect::CheckSameLord(s16 country, s16 num)
{
    for (s16 i = 0; i < num; i++) {
        if (nextLord[i] == SELECT_PLAYER.country[country].owner)
            return 0;
    }
    return 1;
}

/* Puts the cursor on the first panel, and shows its lord and the panels. */
void cStageSelect::SetupNextEMList()
{
    s16 i;

    panelCursor = 0;
    SelectSHINGENStage();
    SetupStageName();
    for (i = 0; i < LORD_PICTURE_MAX; i++)
        work[WORK_LORD + i].action = SS_OFF;
    work[WORK_LORD + convert_EMID_to_name_data[selectLord]].action = SS_ON;
    for (i = 0; i < LORD_PICTURE_MAX; i++)
        work[WORK_LORD_NAME + i].action = SS_OFF;
    work[WORK_LORD_NAME + convert_EMID_to_name_data[selectLord]].action = SS_ON;
    for (i = 0; i < PANEL_MAX; i++) {
        work[WORK_PANEL + i].request = 1;
        work[WORK_PANEL + i].action = SS_OFF;
    }
    for (i = 0; i < panelNum; i++) {
        work[WORK_PANEL + i].step = SS_STEP_OFF;
        work[WORK_PANEL + i].request = 1;
        work[WORK_PANEL + i].action = SS_ON;
        panelPos[i].x = work[WORK_PANEL + i].pos.x;
        panelPos[i].y = work[WORK_PANEL + i].pos.y;
        panelPos[i].w = work[WORK_PANEL + i].w;
        panelPos[i].h = work[WORK_PANEL + i].h;
    }
}

/* The warning sound that repeats while the player is attacked */
void cStageSelect::Warning_SE()
{
    SSWk *wk = &warning[0];

    switch (wk->step) {
    case SS_STEP_OFF:
        break;
    case SS_STEP_ON:
        if (blackOut.step == SSBlackOut::STEP_NONE) {
            wk->step = SS_STEP_OFF;
        } else {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->timer = 120;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_WARNING, 0);
            }
        }
        break;
    }
}

/* Until a battle between AI lords has been shown, the map keeps the old owners of the territories. This stores the new state, */
void cStageSelect::BackupCPUbattleControlStatus()
{
    for (s16 i = 0; i < GENERAL_MAX; i++)
        countryFlagOld[i] = SELECT_PLAYER.general[i].countryFlag;
}

/* this restores the old state, */
void cStageSelect::BackLastControlStatus()
{
    for (s16 i = 0; i < GENERAL_MAX; i++)
        SELECT_PLAYER.general[i].countryFlag = generalBackup[i].countryFlag;
}

/* and this sets the new state again. */
void cStageSelect::PushBackControlStatus()
{
    for (s16 i = 0; i < GENERAL_MAX; i++)
        SELECT_PLAYER.general[i].countryFlag = countryFlagOld[i];
}
