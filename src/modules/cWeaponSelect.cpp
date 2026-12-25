#include "cWeaponSelect.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cEffSys.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cMovie.h"
#include "cPlCtrl.h"
#include "cPlMain.h"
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
#include "cMsgManager.h"
#include "cIdStrManager.h"
#include "libc.h"
#include "include_asm.h"

/* Numbers of texts */
enum
{
    MSG_EQUIP_TECH = 1,
    MSG_EQUIP_WEAPON,
    MSG_EQUIP_ITEM,
    MSG_EQUIPPED, /* GUESS */
    MSG_MENU_EQUIP = 5,
    MSG_NO_ITEM = 0x14,
    MSG_NO_TECH = 0x1E,
    MSG_NO_WEAPON = 0x1F,
    MSG_NO_ITEM_IN_LIST = 0x20,
    MSG_ITEM_NAME = 0x64,
    MSG_WEAPON_NAME = 0xC8,
    MSG_TECH_NAME = 0x190,
    MSG_WEAPON_EXPLAIN = 0x258,
    MSG_STAGE = 0x2BC, /* the names of the stages, twice */
    MSG_STAGE_2 = 0x2D0,
    MSG_ITEM_EXPLAIN = 0x320,
    MSG_TECH_EXPLAIN = 0x384
};

/* The movies in front of a battle, numbers of files */
enum
{
    MOVIE_ANIME_1 = 0x17,
    MOVIE_ANIME_2,
    MOVIE_ANIME_3,
    MOVIE_ANIME_4,
    MOVIE_ANIME_5,
    MOVIE_ANIME_6,
    MOVIE_ANIME_7
};

/* Numbers of sounds, streams and effects */
enum
{
    SE_CURSOR = 0,
    SE_CANCEL = 2,
    SE_OK = 4,
    SE_NG = 10,
    SE_LIST = 20, /* a list opens */
    SE_EQUIP = 22,
    TEX_NUMBER = 15,
    STREAM_WEAPON_SELECT = 2,
    STREAM_START = 0x35,
    EFFECT_CURSOR = 0x4B8 /* GUESS */
};

enum
{
    ITEM_EMPTY = 0xFF,
    ITEM_1ST_MAX = 4, /* the first items */
    ITEM_TOP_MAX = 68 /* the last place of the list on the screen */
};

/* Numbers of files */
enum
{
    FILE_TECH_MOVIE = 0x20, /* the first one: six for each character */
    FILE_WEAPON_SELECT_ID = 0x129,
    TEX_PL = 0x1EA,      /* the first one: one for each character */
    TEX_PL_NAME = 0x1FA,
    TEX_LORD = 0x209,    /* GUESS: one for each stage */
    TEX_LORD_17 = 0x21D,
    TEX_STAGE = 0x24D,
    FILE_MSG = 0x4B5,
    FILE_MSG_TEX = 0x4B9
};

enum
{
    MOVIE_TEXTURE_ADDR = 0x3F00 /* its place in the memory of the GS */
};

/* The picture with the movie */
cIdPoly4FTM *pId4FTM = NULL;
f32 moviePolyX = 314.0f;
f32 moviePolyY = 238.0f;
f32 moviePolyW = 116.0f;
f32 moviePolyH = 101.5f;

int CHECK_BG = 11; /* not used */

/* The tables of the screen that are not in cWeaponSelect_data */
int weapon_dummy_data[6][5] = { /* not used */
    { 0, 300, 100, 0, 0 },
    { 0, 100, 50, 1, 0 },
    { 0, 100, 500, 2, 0 },
    { 0, 500, 350, 3, 0 },
    { 0, 600, 500, -1, 0 },
    { 0, 50, 400, -1, 0 },
};

int weapon_dummy_data2[6] = { 1, 2, 1, 1, 3, 4 }; /* not used */

u32 WS_MenuLetterData00[] = { MSG_MENU_EQUIP, 0 };

u32 WS_MenuLetterData01[] = { MSG_EQUIP_TECH, MSG_EQUIP_WEAPON, MSG_EQUIP_ITEM };

s8 WS_SelectTechCursorData[] = { 1, 0, 3, 2, 5, 4, 7, 6 };

SS_XY WS_Menu2CursorData[] = {
    { 168.0f, 144.0f }, { 168.0f, 170.0f },
};

u32 WS_MenuLetterData03[] = { 0, 1, 2, 3 }; /* not used */

s8 WS_SelectWeaponCursorData[] = { 1, 0, 3, 2, 5, 4 };

s8 WS_SelectItemCursorData[][16] = {
    { 3, 0, 1, 2, 7, 4, 5, 6, 11, 8, 9, 10, 15, 12, 13, 14 },
    { 1, 2, 3, 0, 5, 6, 7, 4, 9, 10, 11, 8, 13, 14, 15, 12 },
};

SS_XY WS_Menu3CursorData[] = {
    { 114.0f, 276.0f }, { 178.0f, 276.0f }, { 244.0f, 276.0f },
};

SS_XY WS_Menu1CursorData[] = {
    { 173.0f, 238.0f }, { 249.0f, 238.0f },
};

u32 ws_opening_movie_data[] = { 5, 5, 6, 4, 4, 6, 7, 4, 8, 6, 5, 9, 5, 10, 5, 7, 5, 5, 5, 5, 5 };

f32 ws_cursor_effect_data[][8] = {
    { 0.25f, 0.25f, 0.0f, 0.0f, 143.0f, 46.2f, 130.0f, 42.0f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 133.1f, 35.2f, 121.0f, 32.0f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 59.4f, 63.800003f, 54.0f, 58.0f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 70.4f, 81.4f, 64.0f, 74.0f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 133.1f, 80.3f, 121.0f, 73.0f },
};

f32 ws_cursor_effect_data2[] = { 5.0f, 5.0f, 5.0f, 5.0f, 5.0f };

SS_XY ws_cursor_correct_data[] = {
    { 65.0f, 21.0f }, { 60.5f, 16.0f }, { 27.0f, 29.0f }, { 32.0f, 37.0f }, { 60.5f, 36.5f },
};

u16 ws_cursor_parent_data[] = { cWeaponSelect::WORK_TECH_CURSOR, cWeaponSelect::WORK_TECH_SLOT_CURSOR, cWeaponSelect::WORK_ITEM_SLOT_CURSOR,
                                cWeaponSelect::WORK_ITEM_CURSOR, cWeaponSelect::WORK_WEAPON_CURSOR };

u8 WS_type07_FaceUVData[][2] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 },
    { 0, 1 }, { 1, 1 }, { 2, 1 },
    { 0, 2 }, { 1, 2 }, { 2, 2 },
    { 0, 3 }, { 1, 3 }, { 2, 3 },
    { 0, 4 }, { 1, 4 }, { 2, 4 },
    { 0, 5 }, { 1, 5 }, { 2, 5 },
    { 0, 6 }, { 1, 6 }, { 2, 6 },
};

u8 WS_type07_TechUVData[][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
    { 0, 2 }, { 1, 2 },
    { 0, 3 },
};

u8 WS_type07_TechUVConvertData[][6] = {
    { 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 4, 0, 0 },
    { 0, 1, 2, 3, 0, 0 },
    { 1, 2, 3, 5, 0, 0 },
    { 0, 1, 2, 4, 5, 0 },
    { 2, 1, 3, 0, 0, 0 },
    { 0, 1, 3, 0, 0, 0 },
    { 1, 2, 3, 4, 0, 0 },
    { 0, 1, 3, 4, 5, 0 },
    { 1, 2, 3, 4, 5, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 1, 2, 3, 4, 5, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 1, 2, 3, 4, 5 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0 },
};

u8 WS_type08_WeaponUVData[][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
    { 0, 2 }, { 1, 2 },
};

u8 WS_type08_AttributeUVData[][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
};

u8 WS_type08_EMNameUVData[][2] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 },
    { 0, 1 }, { 1, 1 }, { 2, 1 },
    { 0, 2 }, { 1, 2 }, { 2, 2 },
    { 0, 3 }, { 1, 3 }, { 2, 3 },
    { 0, 4 }, { 1, 4 }, { 2, 4 },
    { 0, 5 }, { 1, 5 }, { 2, 5 },
    { 0, 6 }, { 1, 6 }, { 2, 6 },
};

u8 WS_type09_ItemUVData[][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
};

u8 WS_type10_ItemUVData[][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
};

s16 MoveBGTimeData[2][9] = { 0 };

f32 ws_eff_correct_data[][2] = {
    { 18.0f, 126.0f }, { 19.0f, 356.0f }, { 26.0f, 170.0f }, { 26.0f, 234.0f }, { 26.0f, 302.0f },
};

u8 Tech1stData[][2] = {
    { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 },
    { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 },
    { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 }, { 0, 1 },
};

cWeaponSelect::cWeaponSelect() : step(STEP_INIT)
{
}

cWeaponSelect::~cWeaponSelect()
{
}

int cWeaponSelect::execute()
{
    int end = 0;
    s16 i;

    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    ss_auto_repeat();
    result = RESULT_NONE;
    infoRequest = INFO_NONE;
    Game.SetupPlusParameterW(Game.selectPlayerNo, Game.data.player[Game.selectPlayerNo].wepNo);
    for (i = 0; i < PLUS_ITEM_MAX; i++)
        Game.SetupPlusParameterI(Game.data.player[Game.selectPlayerNo].item[i], Game.data.itemLevel[Game.data.player[Game.selectPlayerNo].item[i]], i);
    if (step != STEP_INIT) {
        msgManager.startMsg();
        grIdStrManager->InitFrame();
        setMsgMargin(&msgManager, -2.0f, -10.0f);
    }
    BG_Control();
    switch (step) {
    case STEP_INIT:
        switch (routine[1]) {
        case 0:
            init();
            routine[1] = 1;
            break;
        case 1:
            step = STEP_MAIN;
            for (int j = 0; j < 4; j++)
                routine[j] = 0;
            Adx.changeStream(cADX::PURPOSE_BGM, STREAM_WEAPON_SELECT, 0, 0, 0, 100, 100.0f, 0.0f);
            break;
        }
        break;
    case STEP_MAIN:
        main();
        break;
    case STEP_EXIT:
        exit();
        break;
    case STEP_RELEASE:
        release();
        if (moveStep == RELEASE_END)
            end = 1;
        else
            end = 0;
        break;
    }
    MovieControl();
    BlackOut();
    return end;
}

void cWeaponSelect::init()
{
    VEC xywh;
    cMsgManager *msgManager;
    SSWk *top;
    SSWk *wk;
    s16 i;

    blackOut.step = SSBlackOut::STEP_INIT;
    blackOut.kind = SSBlackOut::KIND_BRIGHT;
    blackOut.state = SSBlackOut::STATE_WAIT;
    blackOut.isMovie = 1;
    for (i = 0; i < PL_WEAPON_MAX; i++) {
        int level = Game.data.player[Game.selectPlayerNo].weaponLevel[i];
        Game.weaponData[Game.selectPlayerNo][i].level = level;
    }
    PlCtrl.set_wepBaseData_ID(Game.selectPlayerNo, Game.weaponData[Game.selectPlayerNo]);
    /* The techniques that the level gives */
    for (i = 0; i < Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].ryuhaNum; i++)
        Game.data.player[Game.selectPlayerNo].hasRyuha[i] = 1;
    top = work;
    msgManager = &this->msgManager;

    commonInit();
    Sys.work = Sys.workNow;
    Set_bg_mode(1, 0, 0, 0);
    ss_w_setup_init_data();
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
    if (loadId.load(FILE_WEAPON_SELECT_ID)) {
        texManager.init(loadId.getTexHeader()->num);
        loadId.setNoLoadTexture(TEX_STAGE);
        loadId.setNoLoadTexture(TEX_LORD);
        loadId.setNoLoadTexture(TEX_PL_NAME);
        loadId.setNoLoadTexture(TEX_PL);
        loadId.loadReplaceTexture(TEX_STAGE, Game.selectRoom + TEX_STAGE, &texManager);
        if (Game.selectRoom == STAGE_KAWANAKAJIMA_B)
            loadId.loadReplaceTexture(TEX_LORD, TEX_LORD_17, &texManager);
        else
            loadId.loadReplaceTexture(TEX_LORD, Game.selectRoom + TEX_LORD, &texManager);
        loadId.loadReplaceTexture(TEX_PL_NAME, Game.selectPlayerNo + TEX_PL_NAME - 1, &texManager);
        loadId.loadReplaceTexture(TEX_PL, Game.selectPlayerNo + TEX_PL - 1, &texManager);
    }
    loadId.setNoLoadTexture(TEX_STAGE);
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
    msgManager->init(0);
    msgManager->priority = 4;
    msgManager->loadTex(FILE_MSG_TEX, FILE_MSG_TEX + 1, FILE_MSG_TEX + 2, FILE_MSG_TEX + 3, FILE_MSG_TEX + 4, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msgManager->loadExternalFont(LANGUAGE_ENGLISH);
    msgManager->loadMsgData(FILE_MSG, FILE_MSG + 1, FILE_MSG + 2, FILE_MSG + 3);
    texManager.registTexure(2, texManager.getRegistNum(), 9);
    for (i = 1; i < 8; i++)
        cursors[i] = 0;
    cursors[0] = MENU_START;
    for (i = 0; i < MENU_MAX; i++)
        work[WORK_MENU_ON + i].action = SS_OFF;
    for (i = 0; i < MENU_MAX; i++)
        work[WORK_MENU_TEXT + i].action = SS_OFF;
    work[WORK_EQUIP_SHEET].action = SS_ON;
    work[WORK_EQUIP_SHEET].timer = 0;
    work[77].action = SS_ON;
    work[12].request = 1;
    work[12].action = SS_ON;
    work[12].timer = 0;
    work[77].timer = 1;
    for (i = 0; i < RYUHA_USE_MAX; i++) {
        if (Game.data.player[Game.selectPlayerNo].ryuha[i] != RYUHA_NONE) {
            work[WORK_TECH + i].action = SS_ON;
            work[WORK_TECH + i].timer = 0;
            work[WORK_TECH_NAME + i].action = SS_ON;
            work[WORK_TECH_NAME + i].timer = 0;
        } else {
            work[WORK_TECH + i].action = SS_OFF;
            work[WORK_TECH_NAME + i].request = 1;
            work[WORK_TECH_NAME + i].action = SS_OFF;
        }
    }
    work[WORK_WEAPON_EQUIPPED].action = SS_ON;
    work[WORK_WEAPON_EQUIPPED].timer = 0;
    work[161].action = SS_ON;
    work[161].timer = 0;
    work[162].action = SS_ON;
    work[162].timer = 0;
    work[163].action = SS_ON;
    work[163].timer = 0;
    work[WORK_MENU_ON + menuCursor].action = SS_ON;
    work[WORK_MENU_ON + menuCursor].timer = 0;
    work[WORK_MENU_TEXT + menuCursor].action = SS_ON;
    work[WORK_MENU_TEXT + menuCursor].timer = 0;
    work[91].action = SS_ON;
    work[91].timer = 0;
    for (i = 0; i < 3; i++) {
        work[104 + i].action = SS_ON;
        work[104 + i].timer = 0;
    }
    work[94].action = SS_ON;
    work[94].timer = 0;
    for (i = 0; i < Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum; i++) {
        work[67 + i].action = SS_ON;
        work[67 + i].timer = 0;
    }
    for (i = 0; i < 2; i++) {
        work[WORK_WEAPON_MARK - 1 + i].action = SS_ON;
        work[WORK_WEAPON_MARK - 1 + i].timer = 0;
    }
    for (i = 0; i < PL_WEAPON_MAX; i++) {
        if (Game.data.player[Game.selectPlayerNo].weaponLevel[i]) {
            work[29 + i].action = SS_ON;
            work[29 + i].timer = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        work[156 + i].action = SS_ON;
        work[156 + i].timer = 1;
    }
    for (i = 0; i < 2; i++) {
        work[145 + i].action = SS_ON;
        work[145 + i].timer = 1;
    }
    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        work[WORK_ITEM_SLOT + i].action = SS_ON;
        work[WORK_ITEM_SLOT + i].timer = 0;
    }
    for (i = 0; i < LIST_ROW_MAX; i++) {
        work[WORK_ITEM_LIST + i].action = SS_ON;
        work[WORK_ITEM_LIST + i].timer = 0;
    }
    for (i = 0; i < PL_WEAPON_MAX; i++) {
        if (Game.data.player[Game.selectPlayerNo].weaponLevel[i]) {
            work[WORK_WEAPON + i].action = SS_ON;
            work[WORK_WEAPON + i].timer = 0;
            work[176 + i].action = SS_ON;
            work[176 + i].timer = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        work[136 + i].action = SS_ON;
        work[136 + i].timer = 0;
    }
    if (Game.countryStays == 0 && Game.selectRoom != STAGE_DEFENCE)
        work[1].action = SS_ON;
    for (i = 0; i < 5; i++)
        SetupEffect(wk, EFFECT_CURSOR, 9, i);
    SetupEffectAllOff();
    resumeEffectID(EFFECT_CURSOR, 1);
    cursorEffectNo = 1;
    xywh[0] = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.life / 80000.0f * 130.0f;
    xywh[1] = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.attack / 3000.0f * 130.0f;
    xywh[2] = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.defence / 3000.0f * 130.0f;
    for (i = 0; i < 6; i++) {
        work[WORK_LEVEL_GAUGE + i].action = SS_ON;
        work[WORK_LEVEL_GAUGE + i].w = xywh[i];
    }
    for (i = 0; i < 1; i++) {
        msg[i].use = 1;
        msg[i].timer = 0;
        msg[i].msgNo = 0;
        msg[i].posNo = 0;
        msg[i].fade.isOn = 0;
    }
    isMovieShown = 0;
    msg[1].use = 0;
    blackOut.state = SSBlackOut::STATE_START;
}

void cWeaponSelect::move()
{
    s16 i;
    VEC rgba;

    SetupDCButton();
    switch (routine[0]) {
    case SELECT_MENU:
        select_MENU();
        if (result == RESULT_OK) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            switch (menuCursor) {
            case MENU_EQUIP:
                routine[0] = SELECT_EQUIP;
                for (i = 1; i < 4; i++)
                    routine[i] = 0;
                equipCursor = 0;
                for (i = 0; i < MENU_MAX; i++)
                    work[WORK_MENU_ON + i].action = SS_OFF;
                work[WORK_EQUIP_TEXT + equipCursor].action = SS_ON;
                work[WORK_EQUIP_TEXT + equipCursor].timer = 0;
                for (i = 0; i < MENU_MAX; i++)
                    work[WORK_MENU_TEXT + i].action = SS_OFF;
                for (i = 0; i < EQUIP_MAX; i++)
                    work[WORK_EQUIP_ON + i].action = SS_OFF;
                work[WORK_EQUIP_ON + equipCursor].action = SS_ON;
                work[WORK_EQUIP_ON + equipCursor].timer = 0;
                SetupEffectAllOff();
                resumeEffectID(EFFECT_CURSOR, equipCursor + 2);
                cursorEffectNo = equipCursor + 2;
                msg[0].msgNo = WS_MenuLetterData01[equipCursor];
                msg[0].posNo = 0;
                msg[0].timer = 0;
                SetupMoveBG(0);
                break;
            case MENU_START:
                routine[0] = SELECT_YES_NO;
                for (i = 1; i < 4; i++)
                    routine[i] = 0;
                msg[0].use = 0;
                work[WORK_YES_NO + 2].action = SS_ON;
                work[WORK_YES_NO + 2].timer = 0;
                work[WORK_YES_NO + 3].action = SS_ON;
                work[WORK_YES_NO + 3].timer = 0;
                work[WORK_YES_NO + 1].action = SS_ON;
                work[WORK_YES_NO + 1].timer = 0;
                work[WORK_YES_NO].action = SS_ON;
                work[WORK_YES_NO].timer = 0;
                work[WORK_YES_NO_SHADE].request = 1;
                work[WORK_YES_NO_SHADE].action = 3;
                work[WORK_YES_NO_SHADE].timer = 0;
                work[WORK_YES_NO_SHADE].alphaMax = 64.0f;
                work[WORK_YES_NO_SHADE].alphaSpeed = 12.8f;
                yesNoCursor = 0;
                work[WORK_YES_NO_CURSOR].request = 1;
                work[WORK_YES_NO_CURSOR].action = 2;
                work[WORK_YES_NO_CURSOR].timer = 0;
                work[WORK_YES_NO_CURSOR].pos.x = WS_Menu1CursorData[0].x;
                work[WORK_YES_NO_CURSOR].pos.y = WS_Menu1CursorData[0].y;
                break;
            }
        }
        break;
    case SELECT_EQUIP:
        select_MENU3();
        if (pad.trg & SCE_PADRup) {
            routine[0] = SELECT_MENU;
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            SetupMoveBG(1);
            msg[0].msgNo = MSG_MENU_EQUIP;
            msg[0].posNo = 0;
            msg[0].timer = 0;
            for (i = 0; i < EQUIP_MAX; i++)
                work[WORK_EQUIP_TEXT + i].action = SS_OFF;
            for (i = 0; i < EQUIP_MAX; i++)
                work[WORK_EQUIP_ON + i].action = SS_OFF;
            menuCursor = 0;
            work[WORK_MENU_ON + menuCursor].action = SS_ON;
            work[WORK_MENU_ON + menuCursor].timer = 0;
            work[WORK_MENU_TEXT + menuCursor].action = SS_ON;
            work[WORK_MENU_TEXT + menuCursor].timer = 0;
            SetupEffectAllOff();
            resumeEffectID(EFFECT_CURSOR, 0);
            cursorEffectNo = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            move_ss_work();
            for (i = 0; i < MSG_MAX; i++) {
                if (msg[i].use == 1) {
                    msg[i].timer--;
                    if (msg[i].timer <= 0) {
                        SSLetterData *data;

                        msg[i].timer = 0;
                        data = &ws_msg_pos_data[msg[i].posNo];
                        rgba = ws_letter_color_data[data->color];
                        msgManager.drawMsgID(msg[i].msgNo, data->x, data->y, data->scaleX, data->scaleY, rgba, 0x20, 0, 0xFFFF);
                    }
                }
            }
            if (msg[0].use == 1 || msg[1].use == 1)
                return;
        }
        if (pad.trg & SCE_PADRdown) {
            isInfoNG = 1;
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_LIST, 0);
            switch (equipCursor) {
            case EQUIP_TECH:
                routine[0] = SELECT_TECH;
                for (i = 0; i < Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum; i++) {
                    work[WORK_TECH_LIST + i].request = 1;
                    work[WORK_TECH_LIST + i].action = SS_ON;
                    work[WORK_TECH_LIST + i].timer = 0;
                }
                bg[1].request = 1;
                bg[1].action = 1;
                bg[1].kind = 0;
                bg[1].timer = 0;
                break;
            case EQUIP_WEAPON:
                routine[0] = SELECT_WEAPON;
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                    if (Game.data.player[Game.selectPlayerNo].weaponLevel[i]) {
                        work[WORK_WEAPON_PICTURE + i].request = 1;
                        work[WORK_WEAPON_PICTURE + i].action = SS_ON;
                        work[WORK_WEAPON_PICTURE + i].timer = 0;
                    }
                }
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                }
                if (Game.data.player[Game.selectPlayerNo].weaponLevel[weaponCursor]) {
                    Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
                } else {
                    Game.plusWeapon.life = 0;
                    Game.plusWeapon.attack = 0;
                    Game.plusWeapon.defence = 0;
                }
                bg[2].request = 1;
                bg[2].action = 1;
                bg[2].kind = 0;
                bg[2].timer = 0;
                break;
            case EQUIP_ITEM:
                routine[0] = SELECT_ITEM;
                bg[3].request = 1;
                bg[3].action = 1;
                bg[3].kind = 0;
                bg[3].timer = 0;
                DispITEM1stExplan();
                break;
            }
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            work[WORK_EQUIP_SHEET].request = 1;
            work[WORK_EQUIP_SHEET].action = 2;
            work[WORK_EQUIP_SHEET].alphaSpeed = 12.8f;
        }
        break;
    case SELECT_YES_NO:
        select_YES_or_NO();
        switch (result) {
        case RESULT_OK:
            routine[0] = SELECT_MENU;
            step = STEP_EXIT;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            break;
        case RESULT_CANCEL:
            routine[0] = SELECT_MENU;
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            msg[0].use = 1;
            msg[0].msgNo = 0;
            msg[0].posNo = 0;
            msg[0].timer = 0;
            work[WORK_YES_NO + 2].action = SS_OFF;
            work[WORK_YES_NO + 3].action = SS_OFF;
            work[WORK_YES_NO_CURSOR].request = 1;
            work[WORK_YES_NO_CURSOR].action = SS_OFF;
            work[WORK_YES_NO_CURSOR].timer = 0;
            work[WORK_YES_NO + 1].action = SS_OFF;
            work[WORK_YES_NO].action = SS_OFF;
            work[WORK_YES_NO_SHADE].action = SS_OFF;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            break;
        }
        break;
    case SELECT_TECH:
        select_TECH();
        switch (result) {
        case RESULT_TECH_OFF:
            work[WORK_TECH + techCursor].request = 1;
            work[WORK_TECH + techCursor].action = SS_OFF;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            break;
        case RESULT_CANCEL:
            routine[0] = SELECT_EQUIP;
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            msg[0].msgNo = MSG_EQUIP_TECH;
            msg[0].posNo = 0;
            msg[0].timer = 0;
            msg[1].use = 0;
            bg[1].request = 1;
            bg[1].action = 1;
            bg[1].kind = 1;
            bg[1].timer = 0;
            work[WORK_TECH_SLOT_CURSOR].action = SS_OFF;
            work[WORK_EQUIP_SHEET].action = SS_ON;
            work[WORK_EQUIP_SHEET].timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            break;
        }
        break;
    case SELECT_WEAPON:
        select_WEAPON();
        switch (result) {
        case RESULT_OK:
            work[WORK_WEAPON_EQUIPPED].request = 1;
            work[WORK_WEAPON_EQUIPPED].action = 2;
            Game.data.player[Game.selectPlayerNo].wepNo = weaponCursor;
            Game.data.player[Game.selectPlayerNo].wepLevel = Game.data.player[Game.selectPlayerNo].weaponLevel[Game.data.player[Game.selectPlayerNo].wepNo];
            work[WORK_WEAPON_MARK].request = 1;
            work[WORK_WEAPON_MARK].action = 2;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_EQUIP, 0);
            break;
        case RESULT_CANCEL:
            routine[0] = SELECT_EQUIP;
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            msg[0].msgNo = MSG_EQUIP_WEAPON;
            msg[0].posNo = 0;
            msg[0].timer = 0;
            msg[1].use = 0;
            work[WORK_WEAPON_PLUS].request = 1;
            work[WORK_WEAPON_PLUS].action = SS_OFF;
            work[WORK_WEAPON_LEVEL].request = 1;
            work[WORK_WEAPON_LEVEL].action = SS_OFF;
            for (i = 0; i < PL_WEAPON_MAX; i++) {
                work[WORK_WEAPON_NAME + i].request = 1;
                work[WORK_WEAPON_NAME + i].action = SS_OFF;
            }
            work[WORK_WEAPON_CURSOR].action = SS_OFF;
            bg[2].request = 1;
            bg[2].action = 1;
            bg[2].kind = 1;
            bg[2].timer = 0;
            work[WORK_EQUIP_SHEET].action = SS_ON;
            work[WORK_EQUIP_SHEET].timer = 0;
            if (result == RESULT_CANCEL)
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            if (isWeaponDetail) {
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                    work[WORK_WEAPON_DETAIL_1 + i].action = SS_OFF;
                    work[WORK_WEAPON_DETAIL_2 + i].action = SS_OFF;
                    work[WORK_WEAPON_DETAIL_3 + i].action = SS_OFF;
                    work[WORK_WEAPON_DETAIL_4 + i].action = SS_OFF;
                    if (Game.data.player[Game.selectPlayerNo].weaponLevel[i])
                        SetupDark(&work[WORK_WEAPON_PICTURE + i], 1.0f);
                }
            }
            break;
        }
        break;
    case SELECT_ITEM:
        select_ITEM();
        if (result == RESULT_CANCEL) {
            routine[0] = SELECT_EQUIP;
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            msg[0].msgNo = MSG_EQUIP_ITEM;
            msg[0].posNo = 0;
            msg[0].timer = 0;
            msg[1].use = 0;
            bg[3].request = 1;
            bg[3].action = 1;
            bg[3].kind = 1;
            bg[3].timer = 0;
            work[WORK_EQUIP_SHEET].action = SS_ON;
            work[WORK_EQUIP_SHEET].timer = 0;
            work[WORK_ITEM_CURSOR].action = SS_OFF;
            work[WORK_ITEM_SLOT_CURSOR].action = SS_OFF;
            for (i = 0; i < ITEM_1ST_MAX; i++)
                work[WORK_ITEM_1ST + i].action = SS_OFF;
            work[WORK_ITEM_PICTURE].action = SS_OFF;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
        }
        break;
    }
    Game.SetupPlusParameter(Game.selectPlayerNo);
    for (i = 0; i < 3; i++)
        work[WORK_GAUGE + i].w = (&Game.gaugeLife)[i];
    move_ss_work();
    for (i = 0; i < MSG_MAX; i++) {
        if (msg[i].use == 1) {
            msg[i].timer--;
            if (msg[i].timer <= 0) {
                SSLetterData *data;

                msg[i].timer = 0;
                data = &ws_msg_pos_data[msg[i].posNo];
                rgba = ws_letter_color_data[data->color];
                msgManager.drawMsgID(msg[i].msgNo, data->x, data->y, data->scaleX, data->scaleY, rgba, 0x20, 0, 0xFFFF);
            }
        }
    }
}

void cWeaponSelect::main()
{
    s16 i;
    SSWk *wk;

    isInfoNG = 1;
    commonMove();
    move();
    if (!isInfoNG) {
        if (pad.trg & SCE_PADRright) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            if (pauseAction == SS_PAUSE_STAY) {
                infoRequest = INFO_CLOSE;
            } else {
                msg[0].use = 0;
                infoRequest = INFO_OPEN;
            }
        }
    }
    switch (infoRequest) {
    case INFO_NONE:
        break;
    case INFO_OPEN:
        pauseAction = SS_PAUSE_DARK;
        pauseStep = 0;
        for (i = 0; i < 13; i++) {
            if (ws_PLMemberData[Game.selectPlayerNo][i] == 0xFFFF)
                break;
            wk = &work[WORK_PL_MEMBER + i];
            wk->request = 1;
            wk->action = SS_ON;
            wk->timer = 5;
            wk->dataNo = ws_PLMemberData[Game.selectPlayerNo][i];
        }
        for (i = 1; i < 10; i++) {
            if (ws_EMMemberData[Game.selectRoom][i] == 0)
                break;
            wk = &work[WORK_EM_MEMBER + i];
            wk->request = 1;
            wk->action = SS_ON;
            wk->timer = 5;
            wk->dataNo = ws_EMMemberData[Game.selectRoom][i];
        }
        SetupEffectAllOff();
        break;
    case INFO_CLOSE:
        msg[0].use = 1;
        pauseAction = SS_PAUSE_BRIGHT_NO_PAD;
        pauseStep = 0;
        msg[0].fade.isOn = 0;
        for (i = 0; i < 13; i++) {
            if (ws_PLMemberData[Game.selectPlayerNo][i] == 0xFFFF)
                break;
            work[WORK_PL_MEMBER + i].request = 1;
            work[WORK_PL_MEMBER + i].action = SS_OFF;
            work[WORK_PL_MEMBER + i].timer = 0;
        }
        for (i = 0; i < 10; i++) {
            if (ws_EMMemberData[i] == 0)
                break;
            work[WORK_EM_MEMBER + i].request = 1;
            work[WORK_EM_MEMBER + i].action = SS_OFF;
            work[WORK_EM_MEMBER + i].timer = 0;
        }
        resumeEffectID(EFFECT_CURSOR, cursorEffectNo);
        break;
    }
}

void cWeaponSelect::select_MENU()
{
    s16 i;

    if (pad.trg & SCE_PADRdown) {
        result = RESULT_OK;
    } else if (padRepeat & (SCE_PADLup | SCE_PADLdown)) {
        menuCursor ^= 1;
        SetupEffectAllOff();
        resumeEffectID(EFFECT_CURSOR, menuCursor);
        cursorEffectNo = menuCursor;
        for (i = 0; i < MENU_MAX; i++)
            work[WORK_MENU_ON + i].action = SS_OFF;
        for (i = 0; i < MENU_MAX; i++)
            work[WORK_MENU_TEXT + i].action = SS_OFF;
        work[WORK_MENU_ON + menuCursor].action = SS_ON;
        work[WORK_MENU_ON + menuCursor].timer = 0;
        work[WORK_MENU_TEXT + menuCursor].action = SS_ON;
        work[WORK_MENU_TEXT + menuCursor].timer = 0;
        msg[0].msgNo = WS_MenuLetterData00[menuCursor];
        msg[0].posNo = 0;
        msg[0].timer = 0;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
}

void cWeaponSelect::select_MENU3()
{
    s16 i;

    if (padRepeat & SCE_PADLdown) {
        equipCursor++;
        if (equipCursor >= EQUIP_MAX)
            equipCursor = 0;
        SetupEffectAllOff();
        resumeEffectID(EFFECT_CURSOR, equipCursor + 2);
        cursorEffectNo = equipCursor + 2;
    } else if (padRepeat & SCE_PADLup) {
        equipCursor--;
        if (equipCursor < 0)
            equipCursor = EQUIP_MAX - 1;
        SetupEffectAllOff();
        resumeEffectID(EFFECT_CURSOR, equipCursor + 2);
        cursorEffectNo = equipCursor + 2;
    } else {
        return;
    }
        for (i = 0; i < EQUIP_MAX; i++)
        work[WORK_EQUIP_TEXT + i].action = SS_OFF;
    work[WORK_EQUIP_TEXT + equipCursor].action = SS_ON;
    work[WORK_EQUIP_TEXT + equipCursor].timer = 0;
    for (i = 0; i < EQUIP_MAX; i++)
        work[WORK_EQUIP_ON + i].action = SS_OFF;
    work[WORK_EQUIP_ON + equipCursor].action = SS_ON;
    work[WORK_EQUIP_ON + equipCursor].timer = 0;
    msg[0].msgNo = WS_MenuLetterData01[equipCursor];
    msg[0].posNo = 0;
    msg[0].timer = 0;
    msg[1].use = 0;
    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
}

void cWeaponSelect::select_TECH()
{
    SSWk *wk;
    VEC xywh; /* not used */
    VEC rgba;
    int next;

    switch (routine[1]) {
    case 0:
        if (bg[1].isMoving == 0) {
            wk = &work[WORK_TECH_SLOT_CURSOR];
            routine[1] = 1;
            work[WORK_TECH_SLOT_CURSOR].action = SS_ON;
            work[WORK_TECH_SLOT_CURSOR].timer = 0;
            wk->rgba[3] = 128.0f;
            SetupDark(wk, 1.0f);
        }
        return;
    case 1:
        if (pad.trg & SCE_PADRup) {
            result = RESULT_CANCEL;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            return;
        } else if (pad.trg & SCE_PADRleft) {
            result = RESULT_TECH_OFF;
            Game.data.player[Game.selectPlayerNo].ryuha[techCursor] = RYUHA_NONE;
            work[WORK_TECH_NAME + techCursor].request = 1;
            work[WORK_TECH_NAME + techCursor].action = SS_OFF;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            return;
        } else if (pad.trg & SCE_PADRright) {
            if (Game.data.player[Game.selectPlayerNo].ryuha[techCursor] != RYUHA_NONE) {
                movieWk.request = 1;
                movieWk.action = MOVIE_PLAY;
                movieWk.subStep = 0;
                movieWk.dataNo = FILE_TECH_MOVIE + (Game.selectPlayerNo * 6 + WS_type07_TechUVConvertData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].ryuha[techCursor]]);
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            return;
        } else if (pad.trg & SCE_PADRdown) {
            int select = 2;
            routine[1] = select;
            wk = &work[WORK_TECH_SLOT_CURSOR];
            wk->disp = 2;
            rgba = wk->rgba;
            rgba[0] = 18.0f;
            rgba[1] = 158.0f;
            rgba[2] = 157.0f;
            poly4FT[wk->polyNo]->SetRgba(rgba);
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            work[WORK_TECH_CURSOR].request = 1;
            work[WORK_TECH_CURSOR].action = SS_ON;
            work[WORK_TECH_CURSOR].timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
        } else if (padRepeat & (SCE_PADLup | SCE_PADLdown)) {
            techCursor ^= 1;
            work[WORK_TECH_SLOT_CURSOR].pos.x = WS_Menu2CursorData[techCursor].x;
            work[WORK_TECH_SLOT_CURSOR].pos.y = WS_Menu2CursorData[techCursor].y;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            return;
        } else {
            return;
        }
        break;
    case 2:
        if (pad.trg & SCE_PADRright) {
            if (Game.data.player[Game.selectPlayerNo].hasRyuha[techNo]) {
                movieWk.request = 1;
                movieWk.action = MOVIE_PLAY;
                movieWk.subStep = 0;
                movieWk.dataNo = FILE_TECH_MOVIE + (Game.selectPlayerNo * 6 + WS_type07_TechUVConvertData[Game.selectPlayerNo][techNo]);
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            return;
        } else if (pad.trg & SCE_PADRdown) {
            if (Game.data.player[Game.selectPlayerNo].hasRyuha[techNo]) {
                if (Game.data.player[Game.selectPlayerNo].ryuha[0] != techNo) {
                    if (Game.data.player[Game.selectPlayerNo].ryuha[1] != techNo) {
                        result = RESULT_OK;
                        Game.data.player[Game.selectPlayerNo].ryuha[techCursor] = techNo;
                        work[WORK_TECH + techCursor].request = 1;
                        work[WORK_TECH + techCursor].action = 2;
                        work[WORK_TECH_NAME + techCursor].action = SS_ON;
                        work[WORK_TECH_NAME + techCursor].timer = 0;
                        SndSE.seReq2D(Game.get_core0BankNo(), SE_EQUIP, 0);
                        goto back; /* FAKE: the way back is there only once, and stands before the last branch */
                    } else {
                        SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
                    }
                } else {
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
                }
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            return;
        } else if (pad.trg & SCE_PADRup) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
back:
            wk = &work[WORK_TECH_SLOT_CURSOR];
            work[WORK_TECH_CURSOR].action = SS_OFF;
            routine[1]--;
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
            wk->disp = 1;
            msg[0].msgNo = 1;
            msg[0].posNo = 0;
            msg[0].timer = 0;
            msg[1].use = 0;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            return;
        } else {
            switch (PickupPadData()) {
            case SCE_PADLup:
                techNo -= 2;
                if (techNo < 0) {
                    if (techNo & 1) {
                        if ((Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum - 1) & 1)
                            techNo = Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum - 1;
                        else
                            techNo = Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum - 2;
                    } else {
                        if ((Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum - 1) & 1)
                            techNo = Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum - 2;
                        else
                            techNo = Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum - 1;
                    }
                }
                movieWk.request = 1;
                movieWk.action = MOVIE_STOP;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                break;
            case SCE_PADLdown:
                techNo += 2;
                if (techNo > Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum - 1) {
                    if (techNo & 1)
                        techNo = 1;
                    else
                        techNo = 0;
                }
                movieWk.request = 1;
                movieWk.action = MOVIE_STOP;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                break;
            case SCE_PADLleft:
            case SCE_PADLright:
                next = WS_SelectTechCursorData[techNo];
                if (next < Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum) {
                    techNo = next;
                    movieWk.request = 1;
                    movieWk.action = MOVIE_STOP;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                }
                break;
            default:
                return;
            }
        }
        break;
    default:
        return;
    }
    work[WORK_TECH_CURSOR].pos.x = ws_type04_speed_data[techNo + 18].targetX;
    work[WORK_TECH_CURSOR].pos.y = ws_type04_speed_data[techNo + 18].targetY;
    if (Game.data.player[Game.selectPlayerNo].hasRyuha[techNo]) {
        msg[1].use = 1;
        msg[1].msgNo = (Game.selectPlayerNo * 8 + MSG_TECH_EXPLAIN) + WS_type07_TechUVConvertData[Game.selectPlayerNo][techNo];
        msg[1].posNo = 7;
        msg[1].timer = 0;
        msg[0].msgNo = (Game.selectPlayerNo * 8 + MSG_TECH_NAME) + WS_type07_TechUVConvertData[Game.selectPlayerNo][techNo];
        msg[0].posNo = 2;
        msg[0].timer = 0;
    } else {
        msg[0].msgNo = MSG_NO_TECH;
        msg[0].posNo = 0;
        msg[0].timer = 0;
        msg[1].use = 0;
    }
}

void cWeaponSelect::select_WEAPON()
{
    s16 i;
    VEC rgba; /* not used */

    if (pad.trg & SCE_PADRdown) {
        if (Game.data.player[Game.selectPlayerNo].weaponLevel[weaponCursor]) {
            result = RESULT_OK;
            Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
        } else {
            Game.plusWeapon.life = 0;
            Game.plusWeapon.attack = 0;
            Game.plusWeapon.defence = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
        }
        return;
    } else if (pad.trg & SCE_PADRup) {
        result = RESULT_CANCEL;
        return;
    }
    switch (routine[1]) {
    case 0:
        if (bg[2].isMoving == 0) {
            routine[1] = 1;
            work[WORK_WEAPON_CURSOR].action = SS_ON;
            work[WORK_WEAPON_CURSOR].timer = 0;
            isWeaponDetail = 0;
            goto select; /* FAKE: the choice is shown there only once, at the end of the next case */
        } else {
            if (Game.data.player[Game.selectPlayerNo].weaponLevel[weaponCursor]) {
                Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
            } else {
                Game.plusWeapon.life = 0;
                Game.plusWeapon.attack = 0;
                Game.plusWeapon.defence = 0;
            }
            return;
        }
    case 1:
        if (pad.trg & SCE_PADRright) {
            isWeaponDetail ^= 1;
            if (isWeaponDetail) {
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                    if (Game.data.player[Game.selectPlayerNo].weaponLevel[i]) {
                        work[WORK_WEAPON_DETAIL_1 + i].action = SS_ON;
                        work[WORK_WEAPON_DETAIL_1 + i].timer = 0;
                        work[WORK_WEAPON_DETAIL_2 + i].action = SS_ON;
                        work[WORK_WEAPON_DETAIL_2 + i].timer = 0;
                        work[WORK_WEAPON_DETAIL_3 + i].action = SS_ON;
                        work[WORK_WEAPON_DETAIL_3 + i].timer = 0;
                        work[WORK_WEAPON_DETAIL_4 + i].action = SS_ON;
                        work[WORK_WEAPON_DETAIL_4 + i].timer = 0;
                    }
                }
            } else {
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                    work[WORK_WEAPON_DETAIL_1 + i].action = SS_OFF;
                    work[WORK_WEAPON_DETAIL_2 + i].action = SS_OFF;
                    work[WORK_WEAPON_DETAIL_3 + i].action = SS_OFF;
                    work[WORK_WEAPON_DETAIL_4 + i].action = SS_OFF;
                    if (Game.data.player[Game.selectPlayerNo].weaponLevel[i])
                        SetupDark(&work[WORK_WEAPON_PICTURE + i], 1.0f);
                }
            }
            if (Game.data.player[Game.selectPlayerNo].weaponLevel[weaponCursor]) {
                Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
            } else {
                Game.plusWeapon.life = 0;
                Game.plusWeapon.attack = 0;
                Game.plusWeapon.defence = 0;
            }
            return;
        }
        switch (PickupPadData()) {
        case SCE_PADLup:
            weaponCursor -= 2;
            if (weaponCursor < 0) {
                if (weaponCursor & 1)
                    weaponCursor = 5;
                else
                    weaponCursor = 4;
            }
            break;
        case SCE_PADLdown:
            weaponCursor += 2;
            if (weaponCursor >= PL_WEAPON_MAX) {
                if (weaponCursor & 1)
                    weaponCursor = 1;
                else
                    weaponCursor = 0;
            }
            break;
        case SCE_PADLleft:
        case SCE_PADLright:
            if (WS_SelectTechCursorData[weaponCursor] < PL_WEAPON_MAX)
                weaponCursor = WS_SelectWeaponCursorData[weaponCursor];
            break;
        default:
            if (Game.data.player[Game.selectPlayerNo].weaponLevel[weaponCursor]) {
                Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
            } else {
                Game.plusWeapon.life = 0;
                Game.plusWeapon.attack = 0;
                Game.plusWeapon.defence = 0;
            }
            return;
        }
select:
        if (Game.data.player[Game.selectPlayerNo].weaponLevel[weaponCursor]) {
            Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
        } else {
            Game.plusWeapon.life = 0;
            Game.plusWeapon.attack = 0;
            Game.plusWeapon.defence = 0;
        }
        work[WORK_WEAPON_CURSOR].pos.x = ws_type04_speed_data[weaponCursor + 12].targetX;
        work[WORK_WEAPON_CURSOR].pos.y = ws_type04_speed_data[weaponCursor + 12].targetY;
        for (i = 0; i < PL_WEAPON_MAX; i++) {
            work[WORK_WEAPON_NAME + i].request = 1;
            work[WORK_WEAPON_NAME + i].action = SS_OFF;
        }
        if (Game.data.player[Game.selectPlayerNo].weaponLevel[weaponCursor]) {
            msg[1].use = 1;
            msg[1].msgNo = Game.selectPlayerNo * 6 + MSG_WEAPON_EXPLAIN + weaponCursor;
            msg[1].posNo = 7;
            msg[1].timer = 0;
            msg[0].msgNo = Game.selectPlayerNo * 6 + MSG_WEAPON_NAME + weaponCursor;
            msg[0].posNo = 2;
            msg[0].timer = 0;
            UpdateBarStatus(0, weaponCursor);
            work[WORK_WEAPON_PLUS].request = 1;
            work[WORK_WEAPON_PLUS].action = SS_ON;
            work[WORK_WEAPON_PLUS].timer = 0;
            work[WORK_WEAPON_LEVEL].request = 1;
            work[WORK_WEAPON_LEVEL].action = SS_ON;
            work[WORK_WEAPON_LEVEL].timer = 0;
            work[WORK_WEAPON_NAME + weaponCursor].request = 1;
            work[WORK_WEAPON_NAME + weaponCursor].action = SS_ON;
            work[WORK_WEAPON_NAME + weaponCursor].timer = 0;
        } else {
            msg[0].msgNo = MSG_NO_WEAPON;
            msg[0].posNo = 0;
            msg[0].timer = 0;
            msg[1].use = 0;
            work[WORK_WEAPON_PLUS].request = 1;
            work[WORK_WEAPON_PLUS].action = SS_OFF;
            work[WORK_WEAPON_PLUS].timer = 0;
            work[WORK_WEAPON_LEVEL].request = 1;
            work[WORK_WEAPON_LEVEL].action = SS_OFF;
            work[WORK_WEAPON_LEVEL].timer = 0;
        }
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
        return;
    case 2:
        if (Game.data.player[Game.selectPlayerNo].weaponLevel[weaponCursor])
            Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
        if (pad.trg & SCE_PADRright) {
            routine[1] = 1;
            for (i = 0; i < PL_WEAPON_MAX; i++) {
                work[WORK_WEAPON_DETAIL_1 + i].action = SS_OFF;
                work[WORK_WEAPON_DETAIL_2 + i].action = SS_OFF;
                work[WORK_WEAPON_DETAIL_3 + i].action = SS_OFF;
                work[WORK_WEAPON_DETAIL_4 + i].action = SS_OFF;
                if (Game.data.player[Game.selectPlayerNo].weaponLevel[i])
                    SetupDark(&work[WORK_WEAPON_PICTURE + i], 1.0f);
            }
        }
        return;
    default:
        return;
    }
}

void cWeaponSelect::select_ITEM()
{
    int row;
    int key;
    SSWk *wk;
    VEC xywh; /* not used */
    VEC rgba;
    s16 i;

    if (pad.on & SCE_PADR1)
        row = LIST_ROW_MAX;
    else
        row = 4;
    key = PickupPadData();
    switch (routine[1]) {
    case 0:
        if (bg[3].isMoving == 0) {
            wk = &work[WORK_ITEM_SLOT_CURSOR];
            routine[1] = 1;
            work[WORK_ITEM_SLOT_CURSOR].action = SS_ON;
            work[WORK_ITEM_SLOT_CURSOR].timer = 0;
            wk->rgba[3] = 128.0f;
            SetupDark(wk, 1.0f);
        }
        return;
    case 1:
        if (pad.trg & SCE_PADRup) {
            result = RESULT_CANCEL;
            return;
        } else if (pad.trg & SCE_PADRdown) {
            int select = 2;
            routine[1] = select;
            wk = &work[WORK_ITEM_SLOT_CURSOR];
            wk->disp = 2;
            rgba = wk->rgba;
            rgba[0] = 18.0f;
            rgba[1] = 158.0f;
            rgba[2] = 157.0f;
            rgba[3] = 128.0f;
            poly4FT[wk->polyNo]->SetRgba(rgba);
            work[WORK_ITEM_CURSOR].action = SS_ON;
            work[WORK_ITEM_CURSOR].timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
        } else if (pad.trg & SCE_PADRleft) {
            Game.data.player[Game.selectPlayerNo].item[itemSlot] = ITEM_EMPTY;
            work[WORK_ITEM_SLOT + itemSlot].request = 1;
            work[WORK_ITEM_SLOT + itemSlot].action = SS_OFF;
            msg[0].msgNo = MSG_NO_ITEM;
            msg[0].posNo = 0;
            msg[0].timer = 0;
            msg[1].use = 0;
            for (i = 0; i < ITEM_1ST_MAX; i++)
                work[WORK_ITEM_1ST + i].action = SS_OFF;
            work[WORK_ITEM_PICTURE].action = SS_OFF;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            return;
        } else {
            switch (key) {
            case SCE_PADLleft:
                itemSlot--;
                if (itemSlot < 0)
                    itemSlot = PLUS_ITEM_MAX - 1;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                break;
            case SCE_PADLright:
                itemSlot++;
                if (itemSlot >= PLUS_ITEM_MAX)
                    itemSlot = 0;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                break;
            case SCE_PADLup:
            case SCE_PADLdown:
                break;
            }
            if (key) {
                work[WORK_ITEM_SLOT_CURSOR].pos.x = WS_Menu3CursorData[itemSlot].x;
                work[WORK_ITEM_SLOT_CURSOR].pos.y = WS_Menu3CursorData[itemSlot].y;
                DispITEM1stExplan();
            }
            return;
        }
        break;
    case 2:
        itemCursor = itemRow + itemTop;
        if (pad.trg & SCE_PADRdown) {
            if (Game.data.itemLevel[itemCursor]) {
                if (Game.data.player[Game.selectPlayerNo].item[0] == itemCursor || Game.data.player[Game.selectPlayerNo].item[1] == itemCursor || Game.data.player[Game.selectPlayerNo].item[2] == itemCursor) {
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
                } else {
                    result = RESULT_OK;
                    Game.data.player[Game.selectPlayerNo].item[itemSlot] = itemCursor;
                    work[WORK_ITEM_SLOT + itemSlot].request = 1;
                    work[WORK_ITEM_SLOT + itemSlot].action = 2;
                    wk = &work[WORK_ITEM_SLOT_CURSOR];
                    rgba = wk->rgba;
                    rgba[3] = 128.0f;
                    poly4FT[wk->polyNo]->SetRgba(rgba);
                    work[WORK_ITEM_SLOT_CURSOR].disp = 1;
                    if (Game.data.itemLevel[itemCursor])
                        Game.SetupPlusParameterI(itemCursor, Game.data.itemLevel[itemCursor], itemSlot);
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_EQUIP, 0);
                    wk = &work[WORK_ITEM_CURSOR];
                    work[WORK_ITEM_CURSOR].action = SS_OFF;
                    routine[1]--;
                    wk->disp = 1;
                    poly4FT[wk->polyNo]->SetRgba(wk->rgba);
                }
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            return;
        } else if (pad.trg & SCE_PADRup) {
            routine[1] = 1;
            wk = &work[WORK_ITEM_SLOT_CURSOR];
            rgba = wk->rgba;
            rgba[3] = 128.0f;
            poly4FT[wk->polyNo]->SetRgba(rgba);
            work[WORK_ITEM_CURSOR].action = SS_OFF;
            work[WORK_ITEM_SLOT_CURSOR].disp = 1;
            DispITEM1stExplan();
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            return;
        } else {
            switch (key) {
            case SCE_PADLup:
                itemRow -= row;
                if (itemRow < 0) {
                    itemRow += row;
                    itemTop -= row;
                    if (row == LIST_ROW_MAX) {
                        if (itemTop >= -8)
                            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                    } else {
                        if (itemTop >= -3)
                            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                    }
                    if (itemTop < 0)
                        itemTop = 0;
                    for (i = 0; i < LIST_ROW_MAX; i++) {
                        work[WORK_ITEM_LIST + i].request = 1;
                        work[WORK_ITEM_LIST + i].action = 2;
                        work[WORK_ITEM_LIST + i].timer = 0;
                    }
                } else {
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                }
                break;
            case SCE_PADLdown:
                itemRow += row;
                if (itemRow >= LIST_ROW_MAX) {
                    itemRow -= row;
                    itemTop += row;
                    if (row == LIST_ROW_MAX) {
                        if (itemTop <= ITEM_TOP_MAX + 8)
                            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                    } else {
                        if (itemTop <= ITEM_TOP_MAX + 3)
                            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                    }
                    if (itemTop > ITEM_TOP_MAX)
                        itemTop = ITEM_TOP_MAX;
                    for (i = 0; i < LIST_ROW_MAX; i++) {
                        work[WORK_ITEM_LIST + i].request = 1;
                        work[WORK_ITEM_LIST + i].action = 2;
                        work[WORK_ITEM_LIST + i].timer = 0;
                    }
                } else {
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                }
                break;
            case SCE_PADLleft:
                itemRow = WS_SelectItemCursorData[0][itemRow];
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                break;
            case SCE_PADLright:
                itemRow = WS_SelectItemCursorData[1][itemRow];
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                break;
            default:
                if (CheckSameITEM()) {
                    if (Game.data.itemLevel[itemCursor])
                        Game.SetupPlusParameterI(itemCursor, Game.data.itemLevel[itemCursor], itemSlot);
                }
                return;
            }
        }
        break;
    default:
        return;
    }
    if (CheckSameITEM()) {
        if (Game.data.itemLevel[itemCursor])
            Game.SetupPlusParameterI(itemCursor, Game.data.itemLevel[itemCursor], itemSlot);
    }
    work[WORK_ITEM_CURSOR].pos.x = ws_type04_speed_data[itemRow].targetX;
    work[WORK_ITEM_CURSOR].pos.y = ws_type04_speed_data[itemRow].targetY;
    itemCursor = itemRow + itemTop;
    for (i = 0; i < ITEM_1ST_MAX; i++)
        work[WORK_ITEM_1ST + i].action = SS_OFF;
    work[WORK_ITEM_PICTURE].action = SS_OFF;
    if (Game.data.itemLevel[itemCursor]) {
        msg[1].use = 1;
        msg[1].msgNo = MSG_ITEM_EXPLAIN + itemCursor;
        msg[1].posNo = 7;
        msg[1].timer = 0;
        msg[0].msgNo = MSG_ITEM_NAME + itemCursor;
        msg[0].posNo = 2;
        msg[0].timer = 0;
        if (itemCursor < ITEM_1ST_MAX) {
            work[WORK_ITEM_1ST + itemCursor].request = 1;
            work[WORK_ITEM_1ST + itemCursor].action = SS_ON;
            work[WORK_ITEM_1ST + itemCursor].timer = 0;
            work[WORK_ITEM_PICTURE].request = 1;
            work[WORK_ITEM_PICTURE].action = SS_ON;
            work[WORK_ITEM_PICTURE].timer = 0;
            work[WORK_ITEM_PICTURE].kind = itemCursor + 20;
        }
    } else {
        msg[0].msgNo = MSG_NO_ITEM_IN_LIST;
        msg[1].use = 0;
        msg[0].posNo = 0;
        msg[0].timer = 0;
    }
}

int cWeaponSelect::CheckSameITEM()
{
    s16 i;

    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        if (itemCursor == Game.data.player[Game.selectPlayerNo].item[i])
            return 0;
    }
    return 1;
}

/* What the item is that the cursor stands on. */
void cWeaponSelect::DispITEM1stExplan()
{
    s16 i;
    u8 item;

    for (i = 0; i < ITEM_1ST_MAX; i++)
        work[WORK_ITEM_1ST + i].action = SS_OFF;
    work[WORK_ITEM_PICTURE].action = SS_OFF;
    if (Game.data.player[Game.selectPlayerNo].item[itemSlot] != ITEM_EMPTY) {
        item = Game.data.player[Game.selectPlayerNo].item[itemSlot];
        msg[0].msgNo = MSG_ITEM_NAME + item;
        msg[0].posNo = 2;
        msg[0].timer = 0;
        msg[1].use = 1;
        msg[1].msgNo = MSG_ITEM_EXPLAIN + item;
        msg[1].posNo = 7;
        msg[1].timer = 0;
        if (item < ITEM_1ST_MAX) {
            work[WORK_ITEM_1ST + item].request = 1;
            work[WORK_ITEM_1ST + item].action = SS_ON;
            work[WORK_ITEM_1ST + item].timer = 0;
            work[WORK_ITEM_PICTURE].request = 1;
            work[WORK_ITEM_PICTURE].action = SS_ON;
            work[WORK_ITEM_PICTURE].timer = 0;
            work[WORK_ITEM_PICTURE].kind = item + 20;
        }
    } else {
        msg[0].msgNo = MSG_NO_ITEM;
        msg[0].posNo = 0;
        msg[0].timer = 0;
        msg[1].use = 0;
    }
}

void cWeaponSelect::select_YES_or_NO()
{
    if (pad.trg & SCE_PADRdown) {
        if (yesNoCursor == 0)
            result = RESULT_OK;
        else
            result = RESULT_CANCEL;
    } else if (pad.trg & SCE_PADRup) {
        result = RESULT_CANCEL;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    } else if (padRepeat & (SCE_PADLleft | SCE_PADLright)) {
        yesNoCursor ^= 1;
        work[WORK_YES_NO_CURSOR].pos.x = WS_Menu1CursorData[yesNoCursor].x;
        work[WORK_YES_NO_CURSOR].pos.y = WS_Menu1CursorData[yesNoCursor].y;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
}

void cWeaponSelect::Setup_Cursor_Pos(u8 no, f32 x, f32 y)
{
    VEC xywh;
    SSWk *wk = &work[no];

    ss_w_get_XYWH(wk, xywh);
    xywh[0] = x;
    xywh[1] = y;
    ss_w_set_XYWH(wk, xywh);
}

void cWeaponSelect::exit()
{
    s16 i;
    u16 itemNo[PLUS_ITEM_MAX];

    if (routine[0] == 0) {
        routine[0] = 1;
        field_0xefa2 = 0;
        Game.set_ryuhaNo(0, Game.data.player[Game.selectPlayerNo].ryuha[0]);
        Game.set_ryuhaNo(1, Game.data.player[Game.selectPlayerNo].ryuha[1]);
        PlCtrl.set_PlLevel(Game.data.player[Game.selectPlayerNo].level);
        for (i = 0; i < PLUS_ITEM_MAX; i++) {
            if (Game.data.player[Game.selectPlayerNo].item[i] != ITEM_EMPTY)
                itemNo[i] = convert_item_no[Game.data.player[Game.selectPlayerNo].item[i]];
            else
                itemNo[i] = ITEM_EMPTY;
        }
        for (i = 0; i < PLUS_ITEM_MAX; i++) {
            PlCtrl.equip[i].no = itemNo[i];
            PlCtrl.equip[i].value = Game.data.itemLevel[Game.data.player[Game.selectPlayerNo].item[i]];
        }
        Game.set_plWepSet((PL_DEF_WEP_SET *)PlSelWepTbl[Game.playerNo][Game.get_plWepNo()]);
        Adx.changeStream(cADX::PURPOSE_EVENT, STREAM_START, 0, 0, 0, 100, 100.0f, 0.0f);
    } else {
        Game.set_routine_1_next(cGame::R1_ROOM_MAIN);
        step = STEP_RELEASE;
        releaseStep = cGame::R1_ROOM_MAIN;
        moveStep = 0;
    }
    Game.SetupPlusParameter(Game.selectPlayerNo);
    for (i = 0; i < 3; i++)
        work[WORK_GAUGE + i].w = (&Game.gaugeLife)[i];
    move_ss_work();
}

/* The movies in front of the battle: the opening of the character before his first one, and that of the stage. */
u8 cWeaponSelect::CheckMoviePlay()
{
    int anime;

    movieFileNo = 0;
    movieFileNo2 = 0;
    if (Game.gameMode == cGame::GAME_MODE_FREE)
        return 0;
    anime = CheckAnimePlay();
    if (Game.data.player[Game.selectPlayerNo].battleNum[Game.mode] == 0) {
        movieFileNo = ws_opening_movie_data[Game.selectPlayerNo];
        movieFileNo2 = anime;
        return 1;
    }
    movieFileNo = anime;
    return anime;
}

/* The movie for a character on the stage that belongs to him, 0 = none. */
int cWeaponSelect::CheckAnimePlay()
{
    switch (Game.selectPlayerNo) {
    case LORD_MASAMUNE:
        if (Game.selectRoom == STAGE_HONNOUJI_A)
            return MOVIE_ANIME_1;
        break;
    case LORD_YUKIMURA:
    case LORD_SHINGEN:
    case LORD_SASUKE:
        switch (Game.selectRoom) {
        case STAGE_MIKATAGAHARA:
            return MOVIE_ANIME_2;
        case STAGE_KAWANAKAJIMA_B:
            return MOVIE_ANIME_3;
        }
        break;
    case LORD_NOBUNAGA:
    case LORD_NOUHIME:
    case LORD_RANMARU:
        switch (Game.selectRoom) {
        case STAGE_HONNOUJI_B:
            return MOVIE_ANIME_4;
        case STAGE_NAGASHINO:
            return MOVIE_ANIME_5;
        }
        break;
    case LORD_KENSHIN:
    case LORD_KASUGA:
        if (Game.selectRoom == STAGE_KAWANAKAJIMA_A)
            return MOVIE_ANIME_3;
        break;
    case LORD_ITSUKI:
        if (Game.selectRoom == STAGE_XAVIER)
            return MOVIE_ANIME_6;
        break;
    case LORD_XAVIER:
        if (Game.selectRoom == STAGE_SAIHOKUTAN)
            return MOVIE_ANIME_6;
        break;
    case LORD_MITSUHIDE:
        if (Game.selectRoom == STAGE_HONNOUJI_A)
            return MOVIE_ANIME_4;
        break;
    case LORD_SHIMADSU:
        if (Game.selectRoom == STAGE_MIKATAGAHARA)
            return MOVIE_ANIME_7;
        break;
    case LORD_TADAKATSU:
        if (Game.selectRoom == STAGE_SAINANTAN)
            return MOVIE_ANIME_7;
        break;
    case LORD_TOSHIIE:
        break;
    case LORD_MATSU:
    case LORD_HOUJO:
    case LORD_MOURI:
    case LORD_TOKUGAWA:
    case LORD_CHOSOGABE:
    case LORD_IMAGAWA:
    default:
        return 0;
    }
    return 0;
}

void cWeaponSelect::release()
{
    s16 i;
    int status;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (moveStep) {
    case 0:
        moveStep++;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        blackOut.isMovie = 1;
        Game.musicGalleryNew[0] = 0;
        Game.musicGalleryNew[1] = 0;
        Game.difficulty[Game.selectPlayerNo] = Game.data.player[Game.selectPlayerNo].difficulty[Game.mode];
        if (++Game.battleStartNum[Game.mode] == 0)
            Game.battleStartNum[Game.mode] = 0xFF;
        break;
    case 1:
        if (blackOut.state) {
            moveStep++;
            if (isStopEvent)
                Game.ResetIDWork();
            for (i = 0; i < 31; i++) {
                work[156 + i].request = 1;
                work[156 + i].action = SS_OFF;
            }
        }
        break;
    case 2:
        if (releaseStep != cGame::R1_ROOM_MAIN || !CheckMoviePlay()) {
            moveStep = RELEASE_END;
        } else {
            moveStep++;
            if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) != cADX::CHANNEL_NONE)
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_EVENT), cADX::FADE_OUT, 50, -1.0f);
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
        effect_sys.eff_del(EFFECT_CURSOR, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
        movieWk.request = 1;
        movieWk.action = MOVIE_RELEASE;
        return;
    case 3:
        moveStep++;
        Movie.reqFullScreenTextureMovie(movieFileNo, 0);
        return;
    case 5:
        switch (releaseStep) {
        case 0:
            if ((pad.trg & SCE_PADstart) && blackOut.isBusy == 0) {
                releaseStep = 10;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.isMovie = 0;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                break;
            }
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                if (blackOut.isBusy == 0) {
                    releaseStep = 2;
                    blackOut.state = SSBlackOut::STATE_START;
                    blackOut.isMovie = 0;
                    blackOut.step = SSBlackOut::STEP_INIT;
                    blackOut.kind = SSBlackOut::KIND_DARK;
                } else {
                    releaseStep = 1;
                }
            }
            break;
        case 1:
            if (blackOut.isBusy == 0) {
                releaseStep++;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.isMovie = 0;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
            }
            break;
        case 2:
            if (blackOut.state == SSBlackOut::STATE_END) {
                releaseStep++;
                if (movieFileNo2 == 0) {
                    moveStep = RELEASE_END;
                } else {
                    releaseStep = 0;
                    moveStep++;
                }
            }
            break;
        case 10:
            if (blackOut.state == SSBlackOut::STATE_END) {
                releaseStep++;
                Movie.stopMovie();
            }
            break;
        case 11:
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                if (movieFileNo2 == 0) {
                    moveStep = RELEASE_END;
                } else {
                    releaseStep = 0;
                    moveStep++;
                }
            }
            break;
        }
        return;
    case 6:
        moveStep++;
        Movie.reqFullScreenTextureMovie(movieFileNo2, 0);
        return;
    case 4:
    case 7:
        if (Movie.getStatus() == cMovie::STATUS_PLAYING) {
            releaseStep = 0;
            moveStep++;
            blackOut.step = SSBlackOut::STEP_INIT;
            blackOut.kind = SSBlackOut::KIND_BRIGHT;
            blackOut.state = SSBlackOut::STATE_START;
            blackOut.isMovie = 0;
        }
        return;
    case 8:
        switch (releaseStep) {
        case 0:
            if ((pad.trg & SCE_PADstart) && blackOut.isBusy == 0) {
                releaseStep = 1;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.isMovie = 0;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                break;
            }
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                moveStep = RELEASE_END;
            }
            break;
        case 1:
            if (blackOut.state == SSBlackOut::STATE_END) {
                releaseStep = 2;
                Movie.stopMovie();
            }
            break;
        case 2:
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP)
                moveStep = RELEASE_END;
            break;
        }
        return;
    case RELEASE_END:
        return;
    }
    Game.SetupPlusParameter(Game.selectPlayerNo);
    for (i = 0; i < 3; i++)
        work[WORK_GAUGE + i].w = (&Game.gaugeLife)[i];
    move_ss_work();
}

void cWeaponSelect::move_ss_work()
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
                if ((wk->flag & SS_FLAG_DARK) && wk->disp == 1)
                    wk->arg = 1;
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

void cWeaponSelect::ss_w_setup_init_data()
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
        if (weapon_select_poly_data[no].polyKind == SS_POLY_END)
            return;
        work[no].use = 1;
        work[no].no = no;
        work[no].polyKind = weapon_select_poly_data[no].polyKind;
        work[no].type = weapon_select_poly_data[no].type;
        work[no].kind = weapon_select_poly_data[no].kind;
        work[no].timer = weapon_select_poly_data[no].timer;
        work[no].polyNo = polyNum[weapon_select_poly_data[no].polyKind];
        work[no].dataNo = weapon_select_poly_data[no].dataNo;
        work[no].bgNo = weapon_select_poly_data[no].bgNo;
        work[no].flag = weapon_select_poly_data[no].flag;
        *orderNextPos = no;
        orderNextPos++;
        workNum++;
        polyNum[weapon_select_poly_data[no].polyKind]++;
        no++;
    }
}

void cWeaponSelect::ss_w_transcation(SSWk *wk)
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
    case 53:
        ss_w_prog_type53(wk);
        break;
    }
}

void cWeaponSelect::ss_w_SetCenter(SSWk *wk)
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

void cWeaponSelect::ss_w_get_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->GetUV(uv);
        break;
    }
}

void cWeaponSelect::ss_w_set_UV(SSWk *wk, VEC &uv)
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

void cWeaponSelect::ss_w_get_XYWH(SSWk *wk, VEC &xywh)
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

void cWeaponSelect::ss_w_set_XYWH(SSWk *wk, VEC &xywh)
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

void cWeaponSelect::ss_w_DrawOff(u8 polyKind, u16 no)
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

void cWeaponSelect::ss_w_DrawOn(u8 polyKind, u16 no)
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

void cWeaponSelect::ss_w_update(u8 polyKind, u16 no)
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

void cWeaponSelect::ss_w_Poly(cLoadID &file, SSWk *wk)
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

void cWeaponSelect::ss_w_SetTex(SSWk *wk)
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

void cWeaponSelect::ss_w_prog_type00(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        wk->timer--;
        if (wk->timer < 0) {
            wk->step++;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* A picture that comes and goes. */
void cWeaponSelect::ss_w_prog_type01(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        if (wk->no != PART_NO_ALPHA)
            FadeOut_Alpha(wk, 128.0f);
        /* fall through */
    case 1:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->disp = 1;
            wk->alpha = 128.0f;
            wk->step = 2;
            wk->timer = 0;
            break;
        case SS_FADE_IN:
            wk->step = 3;
            wk->disp = 1;
            wk->action = SS_ON;
            wk->timer = 0;
            wk->alpha = 0.0f;
            FadeOut_Alpha(wk, wk->alpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_ON:
            if (wk->disp == 0) {
                wk->disp = 1;
                if (wk->no != PART_NO_ALPHA)
                    FadeOut_Alpha(wk, 128.0f);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
            break;
        case SS_OFF:
            if (wk->disp) {
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        }
        break;
    case 2:
        if (--wk->timer <= 0) {
            FadeOut_Alpha(wk, wk->alpha);
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= 0.0f) {
                wk->step = 0;
                wk->action = SS_OFF;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
        }
        break;
    case 3:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha += wk->alphaSpeed;
            if (wk->alphaMax >= wk->alphaSpeed) {
                wk->step = 1;
                FadeOut_Alpha(wk, wk->alphaMax);
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    }
}

void cWeaponSelect::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* A light round the cursor: it grows and fades, again and again. */
void cWeaponSelect::ss_w_prog_type02(SSWk *wk)
{
    VEC xywh[2]; /* not used */
    VEC rgba;
    f32 *data;
    s16 i;

    switch (wk->step) {
    case 0:
        if (work[ws_cursor_parent_data[wk->kind]].disp != 1)
            return;
        if (--wk->timer > 0)
            return;
        wk->step++;
        data = ws_cursor_effect_data[wk->kind];
        wk->speedW = *data++;
        wk->speedH = *data++;
        wk->addW = *data++;
        wk->addH = *data++;
        wk->targetW = *data++;
        wk->targetH = *data++;
        wk->w = *data++;
        wk->h = *data++;
        break;
    case 1:
        wk->step = 2;
        wk->disp = 1;
        wk->pos = work[ws_cursor_parent_data[wk->kind]].pos;
        wk->pos.x += ws_cursor_correct_data[wk->kind].x;
        wk->pos.y += ws_cursor_correct_data[wk->kind].y;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    case 2:
        if (work[ws_cursor_parent_data[wk->kind]].disp != 1 || wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
            return;
        }
        wk->pos = work[ws_cursor_parent_data[wk->kind]].pos;
        wk->pos.x += ws_cursor_correct_data[wk->kind].x;
        wk->pos.y += ws_cursor_correct_data[wk->kind].y;
        poly4FT[wk->polyNo]->GetRgba(rgba);
        for (i = 0; i < 3; i++)
            rgba[i] += ws_cursor_effect_data2[wk->kind];
        for (i = 0; i < 3; i++) {
            if (rgba[i] > 128.0f)
                rgba[i] = 0.0f;
        }
        poly4FT[wk->polyNo]->SetRgba(rgba);
        break;
    }
    if (move_widthXY(wk) == 0) {
        data = ws_cursor_effect_data[wk->kind];
        wk->speedW = *data++;
        wk->speedH = *data++;
        wk->addW = *data++;
        wk->addH = *data++;
        wk->targetW = *data++;
        wk->targetH = *data++;
        wk->w = *data++;
        wk->h = *data++;
        poly4FT[wk->polyNo]->GetRgba(rgba);
        for (int j = 0; j < 3; j++)
            rgba[j] = 0.0f;
        poly4FT[wk->polyNo]->SetRgba(rgba);
    }
}

int cWeaponSelect::move_widthXY(SSWk *wk)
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

/* A picture that gets dark and bright, again and again. */
void cWeaponSelect::ss_w_prog_type03(SSWk *wk)
{
    if (wk->request == 1) {
        if (wk->action == SS_OFF) {
            wk->step = 1;
            wk->request = 0;
        }
    }
    switch (wk->step) {
    case 0:
        if (wk->request && wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->request = 0;
                wk->step++;
                if (wk->action != SS_FADE_IN)
                    FadeOut_Alpha(wk, 128.0f);
            }
        }
        break;
    case 1:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->request = 0;
            wk->step = 2;
            wk->disp = 1;
            wk->action = SS_OFF;
            wk->timer = 0;
            wk->alphaSpeed = 1.6f;
            wk->alphaMax = 32.0f;
            wk->alpha = 128.0f;
            FadeOut_Alpha(wk, wk->alpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->request = 0;
            wk->step = 3;
            wk->disp = 1;
            wk->action = SS_ON;
            wk->timer = 0;
            wk->alpha = 32.0f;
            wk->alphaSpeed = 1.6f;
            wk->alphaMax = 128.0f;
            FadeOut_Alpha(wk, wk->alphaMax);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_ON:
            wk->request = 0;
            if (wk->disp == 0) {
                wk->disp = 1;
                FadeOut_Alpha(wk, 128.0f);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                if (wk->kind == 99)
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            }
            break;
        case SS_OFF:
            wk->request = 0;
            if (wk->disp == 1) {
                wk->step = 0;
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
            if (wk->alpha <= wk->alphaMax) {
                wk->step = 3;
                wk->alpha = wk->alphaMax;
                FadeOut_Alpha(wk, wk->alpha);
                wk->alphaMax = 128.0f;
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
                wk->step = 2;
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

/* A picture that comes in from the right and leaves to it. */
void cWeaponSelect::ss_w_prog_type04(SSWk *wk)
{
    VEC xywh[2]; /* not used */

    if (wk->request) {
        switch (wk->action) {
        case SS_OFF:
            wk->request = 0;
            wk->step = 1;
            wk->subStep = 0;
            break;
        case SS_ON:
            wk->request = 0;
            wk->step = 2;
            wk->subStep = 0;
            break;
        }
    }
    switch (wk->step) {
    case 0:
        break;
    case 1:
        switch (wk->subStep) {
        case 0:
            if (--wk->timer <= 0)
                wk->subStep++;
            break;
        case 1:
            if (--wk->timer) {
                wk->subStep++;
                wk->targetX = ws_type04_speed_data[wk->kind].targetX + 300.0f;
                wk->targetY = ws_type04_speed_data[wk->kind].targetY;
                wk->speed.x = -ws_type04_speed_data[wk->kind].speedX;
                wk->speed.y = -ws_type04_speed_data[wk->kind].speedY;
                wk->add.x = -ws_type04_speed_data[wk->kind].addX;
                wk->add.y = -ws_type04_speed_data[wk->kind].addY;
            }
            break;
        case 2:
            if (move_XY(wk) == 0) {
                wk->step = 0;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        }
        break;
    case 2:
        switch (wk->subStep) {
        case 0:
            if (--wk->timer <= 0)
                wk->subStep++;
            break;
        case 1:
            if (--wk->timer) {
                wk->subStep++;
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                wk->targetX = ws_type04_speed_data[wk->kind].targetX;
                wk->targetY = ws_type04_speed_data[wk->kind].targetY;
                wk->speed.x = ws_type04_speed_data[wk->kind].speedX;
                wk->speed.y = ws_type04_speed_data[wk->kind].speedY;
                wk->add.x = ws_type04_speed_data[wk->kind].addX;
                wk->add.y = ws_type04_speed_data[wk->kind].addY;
            }
            break;
        case 2:
            if (move_XY(wk) == 0)
                wk->step = 99;
            break;
        }
        break;
    }
}

/* The mark at the items, the weapon and the techniques that the character has on. */
void cWeaponSelect::ss_w_prog_type05(SSWk *wk)
{
    int item;

    switch (wk->step) {
    case 0:
        if (wk->action == SS_ON) {
            if (--wk->timer <= 0)
                wk->step++;
        }
        break;
    case 1:
        if (wk->action == SS_ON) {
            if (wk->disp == 0) {
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
            switch (wk->kind) {
            case 0:
            case 1:
            case 2:
                item = Game.data.player[Game.selectPlayerNo].item[wk->kind];
                if (item != ITEM_EMPTY && item >= itemTop && item < itemTop + LIST_ROW_MAX) {
                    wk->pos.x = ITEM_EquipmentIcon_PosData[item - itemTop].x;
                    wk->pos.y = ITEM_EquipmentIcon_PosData[item - itemTop].y;
                    wk->disp = 1;
                    ss_w_DrawOn(wk->polyKind, wk->polyNo);
                } else {
                    wk->disp = 0;
                    ss_w_DrawOff(wk->polyKind, wk->polyNo);
                }
                break;
            case 3:
                wk->pos.x = EquipmentIcon_PosData[Game.data.player[Game.selectPlayerNo].wepNo].x;
                wk->pos.y = EquipmentIcon_PosData[Game.data.player[Game.selectPlayerNo].wepNo].y;
                break;
            case 4:
                wk->pos.x = TECH_EquipmentIcon_PosData[Game.data.player[Game.selectPlayerNo].ryuha[0]].x;
                wk->pos.y = TECH_EquipmentIcon_PosData[Game.data.player[Game.selectPlayerNo].ryuha[0]].y;
                break;
            case 5:
                wk->pos.x = TECH_EquipmentIcon_PosData[Game.data.player[Game.selectPlayerNo].ryuha[1]].x;
                wk->pos.y = TECH_EquipmentIcon_PosData[Game.data.player[Game.selectPlayerNo].ryuha[1]].y;
                break;
            }
        } else if (wk->disp == 1) {
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* A picture that is there or not. */
void cWeaponSelect::ss_w_prog_type06(SSWk *wk)
{
    VEC xywh; /* not used */

    switch (wk->step) {
    case 0:
        if (wk->action == SS_ON) {
            if (--wk->timer <= 0)
                wk->step++;
        }
        break;
    case 1:
        if (wk->action == SS_ON) {
            if (wk->disp == 0) {
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
        } else if (wk->disp == 1) {
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* The faces of the two lords and the names of the techniques. */
void cWeaponSelect::ss_w_prog_type07(SSWk *wk)
{
    VEC uv;
    f32 w, h;
    u8 u, v;
    s8 no;

    switch (wk->step) {
    case 0:
        if (wk->kind == 7) {
            if (Game.countryStays == 1 || Game.selectRoom == STAGE_DEFENCE) {
                wk->step = 99;
                break;
            }
        }
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    case 1:
        ss_w_get_UV(wk, uv);
        h = uv[3] - uv[1];
        w = uv[2] - uv[0];
        switch (wk->kind) {
        case 8:
        case 9:
            wk->step = 99;
            no = Game.selectPlayerNo;
            u = WS_type07_FaceUVData[no][0];
            v = WS_type07_FaceUVData[no][1];
            break;
        case 10:
            wk->step = 99;
            no = Game.data.player[Game.selectPlayerNo].lastLord[Game.mode];
            u = WS_type07_FaceUVData[no][0];
            v = WS_type07_FaceUVData[no][1];
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            wk->step = 99;
            if (Game.data.player[Game.selectPlayerNo].hasRyuha[wk->kind])
                no = WS_type07_TechUVConvertData[Game.selectPlayerNo][wk->kind];
            else
                no = 6;
            u = WS_type07_TechUVData[no][0];
            v = WS_type07_TechUVData[no][1];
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

/* The signs of the weapons, their names and what is chosen. */
void cWeaponSelect::ss_w_prog_type08(SSWk *wk)
{
    VEC uv;
    f32 w, h;
    u8 u, v;
    int no;

    switch (wk->step) {
    case 0:
        if (wk->kind == 10) {
            if (Game.countryStays == 1 || Game.selectRoom == STAGE_DEFENCE) {
                wk->step = 99;
                break;
            }
        }
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->request = 1;
        wk->disp = 1;
        wk->action = SS_ITEM_SET;
        /* fall through */
    case 1:
        if (wk->request) {
            switch (wk->action) {
            case SS_ON:
                break;
            case SS_OFF:
                wk->request = 0;
                wk->step = 0;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                return;
            case SS_ITEM_SET:
                wk->request = 0;
                ss_w_get_UV(wk, uv);
                h = uv[3] - uv[1];
                w = uv[2] - uv[0];
                switch (wk->kind) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    no = Game.weaponData[Game.selectPlayerNo][wk->kind].attribute;
                    if (no == -1) {
                        wk->step = 0;
                        wk->disp = 0;
                        ss_w_DrawOff(wk->polyKind, wk->polyNo);
                        return;
                    }
                    u = WS_type08_AttributeUVData[no][0];
                    v = WS_type08_AttributeUVData[no][1];
                    break;
                case 6:
                    no = Game.weaponData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].wepNo].attribute;
                    if (no == -1) {
                        wk->step = 0;
                        wk->disp = 0;
                        ss_w_DrawOff(wk->polyKind, wk->polyNo);
                        return;
                    }
                    u = WS_type08_AttributeUVData[no][0];
                    v = WS_type08_AttributeUVData[no][1];
                    break;
                case 7:
                    no = Game.plAttr[Game.selectPlayerNo];
                    if (no == -1) {
                        wk->step = 0;
                        wk->disp = 0;
                        return;
                    }
                    u = WS_type08_AttributeUVData[no][0];
                    v = WS_type08_AttributeUVData[no][1];
                    break;
                case 9:
                    u = WS_type08_WeaponUVData[Game.data.player[Game.selectPlayerNo].wepNo][0];
                    v = WS_type08_WeaponUVData[Game.data.player[Game.selectPlayerNo].wepNo][1];
                    break;
                case 10:
                    u = WS_type08_EMNameUVData[Game.data.player[Game.selectPlayerNo].lastLord[Game.mode]][0];
                    v = WS_type08_EMNameUVData[Game.data.player[Game.selectPlayerNo].lastLord[Game.mode]][1];
                    break;
                case 11:
                    no = WS_type07_TechUVConvertData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].ryuha[0]];
                    u = WS_type07_TechUVData[no][0];
                    v = WS_type07_TechUVData[no][1];
                    break;
                case 12:
                    no = WS_type07_TechUVConvertData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].ryuha[1]];
                    u = WS_type07_TechUVData[no][0];
                    v = WS_type07_TechUVData[no][1];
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
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* A picture in the list of the items, dark for one that the player does not have. */
void cWeaponSelect::ss_w_prog_type09(SSWk *wk)
{
    static u32 texNo;
    VEC uv;
    VEC rgba;
    f32 w, h;
    s16 no;
    int i;
    s8 cell;

    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->request = 1;
        wk->disp = 1;
        wk->action = SS_ITEM_SET;
        /* fall through */
    case 1:
        if (wk->request) {
            wk->request = 0;
            ss_w_get_UV(wk, uv);
            h = uv[3] - uv[1];
            w = uv[2] - uv[0];
            switch (wk->action) {
            case SS_ON:
                break;
            case SS_OFF:
                wk->step = 0;
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                break;
            case SS_ITEM_SET:
                wk->action = SS_OFF;
                no = wk->kind + itemTop;
                i = no / 4;
                texNo = ws_ItemTexData[i];
                poly4FT[wk->polyNo]->SetVramInfo(texNo);
                cell = wk->kind % 4;
                /* FAKE: cell only in the second line */
                uv[0] = WS_type09_ItemUVData[wk->kind % 4][0] * w;
                uv[1] = WS_type09_ItemUVData[cell][1] * h;
                uv[2] = uv[0] + w;
                uv[3] = uv[1] + h;
                ss_w_set_UV(wk, uv);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                if (Game.data.itemLevel[no] == 0) {
                    rgba = wk->rgba;
                    for (i = 0; i < 3; i++)
                        rgba[i] = 0.0f;
                    rgba[3] = 32.0f;
                    poly4FT[wk->polyNo]->SetRgba(rgba);
                } else {
                    poly4FT[wk->polyNo]->SetRgba(wk->rgba);
                }
                break;
            }
        }
        break;
    }
}

/* One of the items that the character has on. */
void cWeaponSelect::ss_w_prog_type10(SSWk *wk)
{
    static u32 texNo;
    VEC uv;
    f32 w, h;
    u8 item;

    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->request = 1;
        wk->disp = 1;
        wk->action = SS_ITEM_SET;
        break;
    case 1:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case SS_ON:
                break;
            case SS_OFF:
off:
                wk->step = 0;
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                break;
            case SS_ITEM_SET:
                wk->action = SS_OFF;
                item = Game.data.player[Game.selectPlayerNo].item[wk->kind];
                if (item == ITEM_EMPTY)
                    goto off; /* FAKE: the same as without a picture, and there only once */
                texNo = ws_ItemTexData[item / 4];
                item %= 4;
                ss_w_get_UV(wk, uv);
                h = uv[3] - uv[1];
                w = uv[2] - uv[0];
                uv[0] = WS_type10_ItemUVData[item][0] * w;
                uv[1] = WS_type10_ItemUVData[item][1] * h;
                uv[2] = uv[0] + w;
                uv[3] = uv[1] + h;
                ss_w_set_UV(wk, uv);
                poly4FT[wk->polyNo]->SetVramInfo(texNo);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            }
        }
        break;
    }
}

/* The mark on the bar beside the list of the items. */
void cWeaponSelect::ss_w_prog_type11(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        wk->request = 0;
        wk->action = SS_OFF;
        /* fall through */
    case 1:
        if (wk->request && wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            wk->action = SS_OFF;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        } else {
            wk->pos.y = itemTop * 2.6323529f + 143.0f;
            wk->pos.x = 554.0f;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

void cWeaponSelect::ss_w_prog_type49(SSWk *)
{
}

void cWeaponSelect::ss_w_prog_type50(SSWk *)
{
}

/* A number. */
void cWeaponSelect::ss_w_prog_type51(SSWk *wk)
{
    VEC rgba;
    int value;
    SSNumberData *data;

    wk->number.initFrame();
    data = &ws_numerical_pos_data[wk->kind];
    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        wk->number.init(&texManager, TEX_NUMBER, data->polyNum, 12, 16, 0, NULL, NUM_TEX_10);
        /* fall through */
    case 1:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            wk->number.drawOff();
            wk->number.release();
            break;
        }
        switch (wk->kind) {
        case 0:
            value = Game.data.player[Game.selectPlayerNo].level + 1;
            break;
        case 1:
            value = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].comboStockMax;
            value++;
            break;
        case 2:
            value = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.life;
            value += Game.plusTotal.life;
            break;
        case 3:
            value = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.attack;
            value += Game.plusTotal.attack;
            break;
        case 4:
            value = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.defence;
            value += Game.plusTotal.defence;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            value = Game.data.player[Game.selectPlayerNo].weaponLevel[wk->dataNo];
            break;
        case 30:
            value = Game.data.player[Game.selectPlayerNo].weaponLevel[weaponCursor];
            if ((wk->flag & SS_FLAG_DARK) && msg[0].fade.isOn)
                rgba[3] = msg[0].fade.alpha;
            msgManager.drawInt(value, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, data->isRight,
                               data->digits, data->center);
            return;
        case 11:
            value = Game.weaponData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].wepNo].attack;
            break;
        case 12:
            value = Game.weaponData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].wepNo].defence;
            break;
        case 13:
            value = Game.data.player[Game.selectPlayerNo].wepLevel;
            break;
        case 14:
        case 16:
        case 18:
        case 20:
        case 22:
        case 24:
            value = Game.weaponData[Game.selectPlayerNo][wk->dataNo].attack;
            break;
        case 15:
        case 17:
        case 19:
        case 21:
        case 23:
        case 25:
            value = Game.weaponData[Game.selectPlayerNo][wk->dataNo].defence;
            break;
        case 26:
        case 27:
        case 28:
        case 29:
            value = Game.data.itemLevel[wk->dataNo];
            rgba = ws_letter_color_data[data->color];
            if ((wk->flag & SS_FLAG_DARK) && msg[0].fade.isOn)
                rgba[3] = msg[0].fade.alpha;
            msgManager.drawInt(value, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, data->isRight,
                               data->digits, data->center);
            return;
        default:
            return;
        }
        rgba = ws_letter_color_data[data->color];
        if ((wk->flag & SS_FLAG_DARK) && msg[0].fade.isOn)
            rgba[3] = msg[0].fade.alpha;
        wk->number.drawInt(value, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, data->pri, data->isRight,
                           data->digits, data->center, NULL, 0);
        break;
    }
}

void cWeaponSelect::ss_w_prog_type52(SSWk *wk)
{
    VEC rgba;
    u32 msgNo;
    SSLetterData *data;

    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        /* fall through */
    case 1:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            break;
        }
        switch (wk->kind) {
        case 0:
            data = &ws_letter_pos_data[wk->dataNo];
            msgNo = Game.selectPlayerNo * PL_WEAPON_MAX + MSG_WEAPON_EXPLAIN + Game.data.player[Game.selectPlayerNo].wepNo;
            break;
        case 1:
            msgNo = Game.selectRoom + MSG_STAGE;
            if (msgNo == MSG_STAGE + 16 || msgNo == MSG_STAGE + 7)
                data = &ws_letter_pos_data[wk->dataNo + 2];
            else
                data = &ws_letter_pos_data[wk->dataNo];
            break;
        case 2:
            msgNo = Game.selectRoom + MSG_STAGE_2;
            if (msgNo == MSG_STAGE_2 + 16 || msgNo == MSG_STAGE_2 + 11)
                data = &ws_letter_pos_data[wk->dataNo + 2];
            else
                data = &ws_letter_pos_data[wk->dataNo];
            break;
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
            data = &ws_letter_pos_data[wk->kind];
            msgNo = MSG_EQUIPPED;
            break;
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
            data = &ws_letter_pos_data[wk->kind];
            msgNo = WeaponAttrData[Game.selectPlayerNo][(u8)(wk->kind - 24)];
            if (msgNo == 0)
                return;
            break;
        }
        rgba = ws_letter_color_data[data->color];
        if ((wk->flag & SS_FLAG_DARK) && msg[0].fade.isOn)
            rgba[3] = msg[0].fade.alpha;
        msgManager.drawMsgID(msgNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, 0x20, 0,
                             0xFFFF);
        break;
    }
}

/* A name that gets bright. */
void cWeaponSelect::ss_w_prog_type53(SSWk *wk)
{
    VEC rgba;
    SSLetterData *data = &ws_name_pos_data[wk->kind];

    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        wk->timer = 0;
        wk->alpha = 0.0f;
        wk->alphaMax = 128.0f;
        wk->alphaSpeed = 12.8f;
        break;
    case 1:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            break;
        }
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha += wk->alphaSpeed;
            if (wk->alpha >= wk->alphaMax) {
                wk->alpha = wk->alphaMax;
                wk->step++;
            }
        }
        /* fall through */
    case 2:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            break;
        }
        rgba = ws_letter_color_data[data->color];
        rgba[3] = wk->alpha;
        msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, 0x20, 0,
                             cMsgManager::LINE_ALL);
        break;
    }
}

int cWeaponSelect::move_XY(SSWk *wk)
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

enum
{
    PAD_ARROWS = SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft
};

/* The buttons, with those that are held again and again. While the screen is dark only one works. */
void cWeaponSelect::ss_auto_repeat()
{
    enum
    {
        STICK_MIN = 100,
        TIME_FIRST = 40,
        TIME_NEXT = 8
    };
    u32 on = 0;
    u32 stick = 0;

    pad = Sys.pad[PAD_1];
    switch (pauseAction) {
    case SS_PAUSE_DARK:
    case SS_PAUSE_BRIGHT_NO_PAD:
        pad.trg = 0;
        pad.on = 0;
        padRepeat = 0;
        return;
    default:
        if ((pad.trg & SCE_PADRup) || (pad.trg & SCE_PADRright) || (pad.trg & SCE_PADRdown) || (pad.trg & SCE_PADRleft))
            pad.trg = SCE_PADRright;
        padRepeat = pad.trg = pad.trg & SCE_PADRright;
        return;
    case SS_PAUSE_NONE:
        if (Sys.pad[PAD_1].leftY > STICK_MIN) {
            stick = SCE_PADLup;
            on = SCE_PADLup;
        } else if (Sys.pad[PAD_1].leftY < -STICK_MIN) {
            stick = SCE_PADLdown;
            on = SCE_PADLdown;
        }
        if (Sys.pad[PAD_1].leftX > STICK_MIN) {
            stick = SCE_PADLright;
            on = SCE_PADLright;
        } else if (Sys.pad[PAD_1].leftX < -STICK_MIN) {
            stick = SCE_PADLleft;
            on = SCE_PADLleft;
        }
        on |= pad.on & PAD_ARROWS;
        if (!(on & PAD_ARROWS)) {
            padRepeatTimer = 0;
            padRepeat = pad.trg;
            padRepeatStep = 0;
        } else {
            switch (padRepeatStep) {
            case 0:
                padRepeatStep++;
                padRepeatTimer = TIME_FIRST;
                padRepeat = on;
                break;
            case 1:
                padRepeatTimer--;
                if (padRepeatTimer <= 0) {
                    padRepeatTimer = TIME_NEXT;
                    padRepeat = stick;
                    padRepeat |= pad.on;
                } else {
                    padRepeat = pad.trg;
                }
                break;
            }
        }
        break;
    }
}

int cWeaponSelect::Substitution_Tex(u8 no, u32 fileNo, u32 newFileNo)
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

void cWeaponSelect::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

int cWeaponSelect::PickupPadData()
{
    if (padRepeat & SCE_PADLup)
        return SCE_PADLup;
    if (padRepeat & SCE_PADLdown)
        return SCE_PADLdown;
    if (padRepeat & SCE_PADLleft)
        return SCE_PADLleft;
    if (padRepeat & SCE_PADLright)
        return SCE_PADLright;
}

void cWeaponSelect::BG_Control()
{
    s16 i;
    s16 j;
    BGWk *wk;
    SS_XY *xy; /* the place now, behind it those of the last three frames */

    switch (pauseAction) {
    case SS_PAUSE_DARK:
        switch (pauseStep) {
        case 0:
            pauseStep = 1;
            pauseAlpha = 128.0f;
            msg[0].fade.isOn = 1;
            msg[0].fade.alpha = 128.0f;
            /* fall through */
        case 1:
            pauseAlpha -= 12.8f;
            if (pauseAlpha <= 0.0f) {
                pauseAlpha = 0.0f;
                pauseStep = 2;
            }
            break;
        case 2:
            pauseAction = SS_PAUSE_STAY;
            break;
        }
        break;
    case SS_PAUSE_BRIGHT:
    case SS_PAUSE_BRIGHT_PICTURE:
    case SS_PAUSE_BRIGHT_NO_PAD:
        switch (pauseStep) {
        case 0:
            pauseStep = 1;
            break;
        case 1:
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
            if (--wk->timer > 0)
                return;
            wk->request = 0;
            if (wk->action == 1) {
                wk->step = 2;
                wk->targetX = ws_BG_speed_data[wk->kind].targetX;
                wk->targetY = ws_BG_speed_data[wk->kind].targetY;
                wk->speedX = ws_BG_speed_data[wk->kind].speedX;
                wk->speedY = ws_BG_speed_data[wk->kind].speedY;
                wk->addX = ws_BG_speed_data[wk->kind].addX;
                wk->addY = ws_BG_speed_data[wk->kind].addY;
            }
        }
        switch (wk->step) {
        case 1:
            break;
        case 2:
            if (BGmove_XY(wk) == 0)
                wk->step = 1;
            else
                wk->isMoving = 1;
            break;
        case 99:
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

int cWeaponSelect::BGmove_XY(BGWk *wk)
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

void cWeaponSelect::UpdateBarStatus(u8, u8)
{
}

/* Lets the sheets move, all but the first four one after the other. */
void cWeaponSelect::SetupMoveBG(u8 kind)
{
    s16 i;

    switch (kind) {
    case 0:
        for (i = 4; i < 8; i++) {
            bg[i].request = 1;
            bg[i].action = 1;
            bg[i].kind = 2;
            bg[i].timer = MoveBGTimeData[0][i];
        }
        break;
    case 1:
        for (i = 4; i < 8; i++) {
            bg[i].request = 1;
            bg[i].action = 1;
            bg[i].kind = 3;
            bg[i].timer = MoveBGTimeData[1][i];
        }
        break;
    }
}

/* The movie runs in a texture; its picture lies behind the screen until it plays. */
void cWeaponSelect::MovieControl()
{
    SSWk *wk = &movieWk;
    VEC rgba;
    int i;

    switch (wk->step) {
    case 0:
        wk->step = 1;
        for (i = 0; i < 4; i++)
            rgba[i] = 128.0f;
        pId4FTM = grIdDrawManager->ReqIdPoly4FTM();
        pId4FTM->SetPriority(31);
        pId4FTM->SetSquareRect(moviePolyX, moviePolyY, moviePolyX + moviePolyW, moviePolyY + moviePolyH);
        pId4FTM->SetRgba(rgba);
        pId4FTM->SetUV(0.0f, 0.0f, 1.0f, 0.75f);
        pId4FTM->DrawOn();
        pId4FTM->SetTexInfo(MOVIE_TEXTURE_ADDR, 128, SCE_GS_PSMCT32, 7, 7);
        break;
    case 1:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case MOVIE_PLAY_2:
            case MOVIE_PLAY:
                switch (wk->subStep) {
                case 0:
                    Movie.reqTextureMovie(wk->dataNo, MOVIE_TEXTURE_ADDR, cMovie::FLAG_LOOP);
                    if (isMovieShown == 0) {
                        wk->request = 1;
                        wk->subStep++;
                    } else {
                        pId4FTM->SetPriority(1);
                        isMovieShown++;
                    }
                    break;
                case 1:
                    if (Movie.getStatus() == cMovie::STATUS_PLAYING) {
                        pId4FTM->SetPriority(1);
                        isMovieShown++;
                    } else {
                        wk->request = 1;
                    }
                    break;
                }
                break;
            case MOVIE_STOP:
                pId4FTM->SetPriority(31);
                isMovieShown = 0;
                Movie.stopMovie();
                break;
            case MOVIE_MOVE:
                pId4FTM->SetPriority(31);
                isMovieShown = 0;
                pId4FTM->SetSquareRect(moviePolyX + 200.0f, moviePolyY, moviePolyX + 0.0f, moviePolyY + 0.0f);
                break;
            case MOVIE_RELEASE:
                wk->step = 2;
                grIdDrawManager->ReturnIdObject(pId4FTM);
                break;
            }
        }
        break;
    case 2:
        break;
    }
}

void cWeaponSelect::BlackOut()
{
    enum
    {
        ALPHA_MAX = 127,
        MUSIC_FADE_TIME = 40,
        MUSIC_TIME = 45
    };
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
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, MUSIC_FADE_TIME, -1.0f);
                blackOut.musicTimer = MUSIC_TIME;
            }
            if (isStopEvent) {
                if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) != cADX::CHANNEL_NONE) {
                    Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_EVENT), cADX::FADE_OUT, MUSIC_FADE_TIME, -1.0f);
                    blackOut.musicTimer = MUSIC_TIME;
                }
            }
        } else {
            blackOut.timer = 0;
            blackOut.alpha = ALPHA_MAX;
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
                if (blackOut.alpha >= ALPHA_MAX) {
                    blackOut.timer = 15;
                    blackOut.alpha = ALPHA_MAX;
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
            blackOut.state = SSBlackOut::STATE_END;
            blackOut.step = BLACK_OUT_END;
        }
        break;
    case BLACK_OUT_END:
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

void cWeaponSelect::SetupEffect(SSWk *wk, u32 no, s8 priority, u8 kind)
{
    VEC pos;

    pos[0] = ws_eff_correct_data[kind][0];
    pos[1] = ws_eff_correct_data[kind][1];
    pos[2] = 0.0f;
    pos[3] = 0.0f;
    playEffectID(no, pos, priority, kind);
}

void cWeaponSelect::SetupEffectAllOff()
{
    s16 i;

    for (i = 0; i < 5; i++)
        hideEffectID(EFFECT_CURSOR, i);
}

/* The two techniques that a character has from the start. */
void cWeaponSelect::Setup_1stTech(u16)
{
    s16 i;

    Game.data.player[Game.selectPlayerNo].ryuha[0] = Tech1stData[Game.selectPlayerNo][0];
    Game.data.player[Game.selectPlayerNo].ryuha[1] = Tech1stData[Game.selectPlayerNo][1];
    Game.data.player[Game.selectPlayerNo].hasRyuha[0] = 1;
    Game.data.player[Game.selectPlayerNo].hasRyuha[1] = 1;
    for (i = 2; i < 6; i++)
        Game.data.player[Game.selectPlayerNo].hasRyuha[i] = 0;
}

/* Shows what the two buttons below do at the moment. */
void cWeaponSelect::SetupDCButton()
{
    if (pauseAction & SS_PAUSE_STAY) {
        work[WORK_BUTTON_1].request = 1;
        work[WORK_BUTTON_1].action = SS_OFF;
        work[WORK_BUTTON_1].timer = 0;
        work[WORK_BUTTON_2].request = 1;
        work[WORK_BUTTON_2].action = SS_ON;
        work[WORK_BUTTON_2].timer = 0;
    } else {
        switch (routine[0]) {
        case 0:
            work[WORK_BUTTON_1].request = 1;
            work[WORK_BUTTON_1].action = SS_ON;
            work[WORK_BUTTON_1].timer = 0;
            work[WORK_BUTTON_2].request = 1;
            work[WORK_BUTTON_2].action = SS_OFF;
            work[WORK_BUTTON_2].timer = 0;
            break;
        case 1:
            work[WORK_BUTTON_1].request = 1;
            work[WORK_BUTTON_1].action = SS_ON;
            work[WORK_BUTTON_1].timer = 0;
            work[WORK_BUTTON_2].request = 1;
            work[WORK_BUTTON_2].action = SS_ON;
            work[WORK_BUTTON_2].timer = 0;
            break;
        }
    }
}

/* not used */
VEC stock_cursor_col;
int keep_message_id;
int keep_message_pos_ix;
