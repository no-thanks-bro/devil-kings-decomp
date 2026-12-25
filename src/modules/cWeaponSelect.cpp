/* The weapon select screen before a battle. The player chooses two special attacks, a weapon and three items ("Prepare"), then starts
   the battle ("Engage"). In the story mode a movie can follow before the battle. */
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

/* The numbers of the texts */
enum
{
    MSG_MENU_START = 0,
    MSG_EQUIP_TECH = 1,
    MSG_EQUIP_WEAPON,
    MSG_EQUIP_ITEM,
    MSG_LV,
    MSG_MENU_EQUIP = 5,
    MSG_NO_ITEM = 0x14,
    MSG_NO_TECH = 0x1E,
    MSG_NO_WEAPON = 0x1F,
    MSG_NO_ITEM_IN_LIST = 0x20,
    MSG_ITEM_EXPLAIN = 0x64,
    MSG_WEAPON_EXPLAIN = 0xC8,
    MSG_TECH_EXPLAIN = 0x190,
    MSG_WEAPON_NAME = 0x258,
    MSG_STAGE_WIN = 0x2BC,  /* how a battle is won, for each stage */
    MSG_STAGE_LOSE = 0x2D0, /* and how it is lost */
    MSG_ITEM_NAME = 0x320,
    MSG_TECH_NAME = 0x384
};

/* The rows of ws_msg_pos_data: msg[0] is the help or the explanation, msg[1] the name above it */
enum
{
    MSG_POS_HELP = 0,
    MSG_POS_EXPLAIN = 2,
    MSG_POS_NAME = 7
};

/* The movies before a battle, numbers of files: anime_00.sfd to anime_06.sfd */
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

/* The numbers of the sounds, streams and effects */
enum
{
    SE_LIST = 20, /* a list opens */
    SE_EQUIP = 22,
    TEX_NUMBER = 15,
    EFFECT_CURSOR = 0x4B8 /* at the chosen line of a menu: one for each row of ws_eff_correct_data */
};

enum
{
    ITEM_1ST_MAX = 4, /* the first items: they have levels */
    ITEM_TOP_MAX = ITEM_MAX - cWeaponSelect::LIST_ITEM_MAX, /* itemTop at the end of the list */
    ITEM_LINE = 4 /* items in a line of the list */
};

/* The numbers of the files */
enum
{
    FILE_TECH_MOVIE = 0x20,  /* pl00_00.sfd, the first movie of a special attack: six for each character */
    FILE_WEAPON_SELECT_ID = 0x129,
    /* The next textures are named in the file of the screen; init() loads those of the character and the stage instead. */
    TEX_WEAPON = 0x1EA,      /* the weapons of LORD_MASAMUNE, the file before it those of LORD_TOSHIIE */
    TEX_TECH_NAME = 0x1FA,   /* the names of the special attacks, in the same order */
    TEX_MAP = 0x209,         /* the map of the first stage */
    TEX_MAP_KAWANAKAJIMA_B = 0x21D, /* the map of the first stage, entered from the other side */
    TEX_STAGE = 0x24D,       /* the name of the first stage */
    FILE_MSG = 0x4B5,
    FILE_MSG_TEX = 0x4B9
};

enum
{
    MOVIE_TEXTURE_ADDR = 0x3F00 /* its address in GS memory */
};

/* The image that shows the movie */
cIdPoly4FTM *pId4FTM = NULL;
f32 moviePolyX = 314.0f;
f32 moviePolyY = 238.0f;
f32 moviePolyW = 116.0f;
f32 moviePolyH = 101.5f;

int CHECK_BG = 11; /* not used */

/* The tables of the screen that are not in cWeaponSelect_data.cpp */
int weapon_dummy_data[6][5] = { /* not used */
    { 0, 300, 100, 0, 0 },
    { 0, 100, 50, 1, 0 },
    { 0, 100, 500, 2, 0 },
    { 0, 500, 350, 3, 0 },
    { 0, 600, 500, -1, 0 },
    { 0, 50, 400, -1, 0 },
};

int weapon_dummy_data2[6] = { 1, 2, 1, 1, 3, 4 }; /* not used */

u32 WS_MenuLetterData00[] = { MSG_MENU_EQUIP, MSG_MENU_START };

u32 WS_MenuLetterData01[] = { MSG_EQUIP_TECH, MSG_EQUIP_WEAPON, MSG_EQUIP_ITEM };

/* The other special attack or weapon in the same line of the list, for each index */
s8 WS_SelectTechCursorData[] = { 1, 0, 3, 2, 5, 4, 7, 6 };

/* The positions of the cursor at the two special attack slots */
SS_XY WS_Menu2CursorData[] = {
    { 168.0f, 144.0f }, { 168.0f, 170.0f },
};

u32 WS_MenuLetterData03[] = { 0, 1, 2, 3 }; /* not used */

s8 WS_SelectWeaponCursorData[] = { 1, 0, 3, 2, 5, 4 };

/* The item to the left and to the right of each position, four in a line */
s8 WS_SelectItemCursorData[][16] = {
    { 3, 0, 1, 2, 7, 4, 5, 6, 11, 8, 9, 10, 15, 12, 13, 14 },
    { 1, 2, 3, 0, 5, 6, 7, 4, 9, 10, 11, 8, 13, 14, 15, 12 },
};

/* The positions of the cursor at the three item slots */
SS_XY WS_Menu3CursorData[] = {
    { 114.0f, 276.0f }, { 178.0f, 276.0f }, { 244.0f, 276.0f },
};

/* The positions of the cursor at "Yes" and "No" */
SS_XY WS_Menu1CursorData[] = {
    { 173.0f, 238.0f }, { 249.0f, 238.0f },
};

/* The opening movie of each character, numbers of files: 4 = oda_op.sfd, date_op, take_op, ken_op, itu_op, xavi_op, 10 = tada_op.sfd */
u32 ws_opening_movie_data[] = { 5, 5, 6, 4, 4, 6, 7, 4, 8, 6, 5, 9, 5, 10, 5, 7, 5, 5, 5, 5, 5 };

/* The light that grows out of each cursor: speedW, speedH, addW, addH, targetW, targetH, w, h */
f32 ws_cursor_effect_data[][8] = {
    { 0.25f, 0.25f, 0.0f, 0.0f, 143.0f, 46.2f, 130.0f, 42.0f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 133.1f, 35.2f, 121.0f, 32.0f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 59.4f, 63.800003f, 54.0f, 58.0f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 70.4f, 81.4f, 64.0f, 74.0f },
    { 0.25f, 0.25f, 0.0f, 0.0f, 133.1f, 80.3f, 121.0f, 73.0f },
};

/* How much brighter the light gets every frame */
f32 ws_cursor_effect_data2[] = { 5.0f, 5.0f, 5.0f, 5.0f, 5.0f };

/* The distance from the corner of the cursor to its middle */
SS_XY ws_cursor_correct_data[] = {
    { 65.0f, 21.0f }, { 60.5f, 16.0f }, { 27.0f, 29.0f }, { 32.0f, 37.0f }, { 60.5f, 36.5f },
};

u16 ws_cursor_parent_data[] = { cWeaponSelect::WORK_TECH_CURSOR, cWeaponSelect::WORK_TECH_SLOT_CURSOR, cWeaponSelect::WORK_ITEM_SLOT_CURSOR,
                                cWeaponSelect::WORK_ITEM_CURSOR, cWeaponSelect::WORK_WEAPON_CURSOR };

/* The positions of images in their textures, column and row. This one: by the number of the character. */
u8 WS_type07_FaceUVData[][2] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 },
    { 0, 1 }, { 1, 1 }, { 2, 1 },
    { 0, 2 }, { 1, 2 }, { 2, 2 },
    { 0, 3 }, { 1, 3 }, { 2, 3 },
    { 0, 4 }, { 1, 4 }, { 2, 4 },
    { 0, 5 }, { 1, 5 }, { 2, 5 },
    { 0, 6 }, { 1, 6 }, { 2, 6 },
};

/* The names of the special attacks of a character; the last image is "???" */
u8 WS_type07_TechUVData[][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
    { 0, 2 }, { 1, 2 },
    { 0, 3 },
};

/* The index of a special attack in the images, texts and movies, for each character in the order of learning */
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

/* The names of the enemy generals, by LORD_... */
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

/* The frames that each layer waits before it moves, out and in */
s16 MoveBGTimeData[2][9] = { 0 };

/* The positions of EFFECT_CURSOR: the two lines of the first menu, then the three of the equipment */
f32 ws_eff_correct_data[][2] = {
    { 18.0f, 126.0f }, { 19.0f, 356.0f }, { 26.0f, 170.0f }, { 26.0f, 234.0f }, { 26.0f, 302.0f },
};

/* The special attacks that each character has at the start */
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

/* One frame of the screen; returns 1 when it is finished. The values of the chosen weapon and items are calculated again
   every frame, so that the display always shows the current choice. */
int cWeaponSelect::execute()
{
    int end = 0;
    s16 i;

    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    ss_auto_repeat();
    result = RESULT_NONE;
    infoRequest = INFO_NONE;
    Game.SetupPlusParameterW(Game.selectPlayerNo, SELECT_PLAYER.wepNo);
    for (i = 0; i < PLUS_ITEM_MAX; i++)
        Game.SetupPlusParameterI(SELECT_PLAYER.item[i], Game.data.itemLevel[SELECT_PLAYER.item[i]], i);
    if (step != STEP_INIT) {
        msgManager.startMsg();
        grIdStrManager->InitFrame();
        setMsgMargin(&msgManager, -2.0f, -10.0f);
    }
    BG_Control();
    switch (step) {
    case STEP_INIT:
        switch (routine[1]) {
        case INIT_LOAD:
            init();
            routine[1] = INIT_END;
            break;
        case INIT_END:
            step = STEP_MAIN;
            for (int j = 0; j < 4; j++)
                routine[j] = 0;
            Adx.changeStream(cADX::PURPOSE_BGM, cADX::STREAM_MENU, 0, 0, 0, 100, 100.0f, 0.0f);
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

/* Loads the screen and turns on everything that is visible from the start. */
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
    blackOut.field_0x04 = 1;
    for (i = 0; i < PL_WEAPON_MAX; i++) {
        int level = SELECT_PLAYER.weaponLevel[i];
        Game.weaponData[Game.selectPlayerNo][i].level = level;
    }
    PlCtrl.set_wepBaseData_ID(Game.selectPlayerNo, Game.weaponData[Game.selectPlayerNo]);
    /* The special attacks that the level of the character gives */
    for (i = 0; i < Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].ryuhaNum; i++)
        SELECT_PLAYER.hasRyuha[i] = 1;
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
        loadId.setNoLoadTexture(TEX_MAP);
        loadId.setNoLoadTexture(TEX_TECH_NAME);
        loadId.setNoLoadTexture(TEX_WEAPON);
        loadId.loadReplaceTexture(TEX_STAGE, Game.selectRoom + TEX_STAGE, &texManager);
        if (Game.selectRoom == STAGE_KAWANAKAJIMA_B)
            loadId.loadReplaceTexture(TEX_MAP, TEX_MAP_KAWANAKAJIMA_B, &texManager);
        else
            loadId.loadReplaceTexture(TEX_MAP, Game.selectRoom + TEX_MAP, &texManager);
        loadId.loadReplaceTexture(TEX_TECH_NAME, Game.selectPlayerNo + TEX_TECH_NAME - 1, &texManager);
        loadId.loadReplaceTexture(TEX_WEAPON, Game.selectPlayerNo + TEX_WEAPON - 1, &texManager);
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
        work[WORK_MENU_LIGHT + i].action = SS_OFF;
    for (i = 0; i < MENU_MAX; i++)
        work[WORK_MENU_MARK + i].action = SS_OFF;
    work[WORK_MAP].action = SS_ON;
    work[WORK_MAP].timer = 0;
    work[WORK_PL_NAME].action = SS_ON;
    work[WORK_ENEMY_NAME].request = 1;
    work[WORK_ENEMY_NAME].action = SS_ON;
    work[WORK_ENEMY_NAME].timer = 0;
    work[WORK_PL_NAME].timer = 1;
    for (i = 0; i < RYUHA_USE_MAX; i++) {
        if (SELECT_PLAYER.ryuha[i] != RYUHA_NONE) {
            work[WORK_TECH + i].action = SS_ON;
            work[WORK_TECH + i].timer = 0;
            work[WORK_TECH_CHECK + i].action = SS_ON;
            work[WORK_TECH_CHECK + i].timer = 0;
        } else {
            work[WORK_TECH + i].action = SS_OFF;
            work[WORK_TECH_CHECK + i].request = 1;
            work[WORK_TECH_CHECK + i].action = SS_OFF;
        }
    }
    work[WORK_WEAPON_EQUIPPED].action = SS_ON;
    work[WORK_WEAPON_EQUIPPED].timer = 0;
    work[WORK_EQUIPPED_LV].action = SS_ON;
    work[WORK_EQUIPPED_LV].timer = 0;
    work[WORK_EQUIPPED_ATTACK].action = SS_ON;
    work[WORK_EQUIPPED_ATTACK].timer = 0;
    work[WORK_EQUIPPED_DEFENCE].action = SS_ON;
    work[WORK_EQUIPPED_DEFENCE].timer = 0;
    work[WORK_MENU_LIGHT + menuCursor].action = SS_ON;
    work[WORK_MENU_LIGHT + menuCursor].timer = 0;
    work[WORK_MENU_MARK + menuCursor].action = SS_ON;
    work[WORK_MENU_MARK + menuCursor].timer = 0;
    work[WORK_WEAPON_CHECK].action = SS_ON;
    work[WORK_WEAPON_CHECK].timer = 0;
    for (i = 0; i < 3; i++) {
        work[WORK_ITEM_CHECK + i].action = SS_ON;
        work[WORK_ITEM_CHECK + i].timer = 0;
    }
    work[WORK_ITEM_BAR_MARK].action = SS_ON;
    work[WORK_ITEM_BAR_MARK].timer = 0;
    for (i = 0; i < Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].ryuhaNum; i++) {
        work[WORK_TECH_FRAME + i].action = SS_ON;
        work[WORK_TECH_FRAME + i].timer = 0;
    }
    for (i = 0; i < 2; i++) {
        work[WORK_PL_ATTRIBUTE + i].action = SS_ON;
        work[WORK_PL_ATTRIBUTE + i].timer = 0;
    }
    for (i = 0; i < PL_WEAPON_MAX; i++) {
        if (SELECT_PLAYER.weaponLevel[i]) {
            work[WORK_WEAPON_LIST_ATTRIBUTE + i].action = SS_ON;
            work[WORK_WEAPON_LIST_ATTRIBUTE + i].timer = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        work[WORK_STATUS + i].action = SS_ON;
        work[WORK_STATUS + i].timer = 1;
    }
    for (i = 0; i < 2; i++) {
        work[WORK_WIN_TEXT + i].action = SS_ON;
        work[WORK_WIN_TEXT + i].timer = 1;
    }
    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        work[WORK_ITEM_SLOT + i].action = SS_ON;
        work[WORK_ITEM_SLOT + i].timer = 0;
    }
    for (i = 0; i < LIST_ITEM_MAX; i++) {
        work[WORK_ITEM_LIST + i].action = SS_ON;
        work[WORK_ITEM_LIST + i].timer = 0;
    }
    for (i = 0; i < PL_WEAPON_MAX; i++) {
        if (SELECT_PLAYER.weaponLevel[i]) {
            work[WORK_WEAPON_LV_TEXT + i].action = SS_ON;
            work[WORK_WEAPON_LV_TEXT + i].timer = 0;
            work[WORK_WEAPON_LV + i].action = SS_ON;
            work[WORK_WEAPON_LV + i].timer = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        work[WORK_CURSOR_LIGHT + i].action = SS_ON;
        work[WORK_CURSOR_LIGHT + i].timer = 0;
    }
    if (Game.countryStays == 0 && Game.selectRoom != STAGE_DEFENCE)
        work[WORK_ENEMY_TEXT].action = SS_ON;
    for (i = 0; i < CURSOR_EFFECT_MAX; i++)
        SetupEffect(wk, EFFECT_CURSOR, 9, i);
    SetupEffectAllOff();
    resumeEffectID(EFFECT_CURSOR, MENU_START);
    cursorEffectNo = MENU_START;
    xywh[0] = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.life / GAUGE_LIFE_MAX * GAUGE_W;
    xywh[1] = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.attack / GAUGE_ATTACK_MAX * GAUGE_W;
    xywh[2] = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.defence / GAUGE_DEFENCE_MAX * GAUGE_W;
    for (i = 0; i < 6; i++) {
        work[WORK_LEVEL_GAUGE + i].action = SS_ON;
        work[WORK_LEVEL_GAUGE + i].w = xywh[i]; /* xywh has values for the first three only; the others are
                                                   WORK_GAUGE, whose width is set again every frame */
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

/* Runs the current part of the menu and handles its result. */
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
                equipCursor = EQUIP_TECH;
                for (i = 0; i < MENU_MAX; i++)
                    work[WORK_MENU_LIGHT + i].action = SS_OFF;
                work[WORK_EQUIP_LIGHT + equipCursor].action = SS_ON;
                work[WORK_EQUIP_LIGHT + equipCursor].timer = 0;
                for (i = 0; i < MENU_MAX; i++)
                    work[WORK_MENU_MARK + i].action = SS_OFF;
                for (i = 0; i < EQUIP_MAX; i++)
                    work[WORK_EQUIP_MARK + i].action = SS_OFF;
                work[WORK_EQUIP_MARK + equipCursor].action = SS_ON;
                work[WORK_EQUIP_MARK + equipCursor].timer = 0;
                SetupEffectAllOff();
                resumeEffectID(EFFECT_CURSOR, CURSOR_EFFECT_EQUIP + equipCursor);
                cursorEffectNo = CURSOR_EFFECT_EQUIP + equipCursor;
                msg[0].msgNo = WS_MenuLetterData01[equipCursor];
                msg[0].posNo = MSG_POS_HELP;
                msg[0].timer = 0;
                SetupMoveBG(MOVE_BG_OUT);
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
                work[WORK_YES_NO_SHADE].action = SS_FADE_IN;
                work[WORK_YES_NO_SHADE].timer = 0;
                work[WORK_YES_NO_SHADE].alphaMax = 64.0f;
                work[WORK_YES_NO_SHADE].alphaSpeed = 12.8f;
                yesNoCursor = 0;
                work[WORK_YES_NO_CURSOR].request = 1;
                work[WORK_YES_NO_CURSOR].action = SS_FADE_OUT;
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
            SetupMoveBG(MOVE_BG_IN);
            msg[0].msgNo = MSG_MENU_EQUIP;
            msg[0].posNo = MSG_POS_HELP;
            msg[0].timer = 0;
            for (i = 0; i < EQUIP_MAX; i++)
                work[WORK_EQUIP_LIGHT + i].action = SS_OFF;
            for (i = 0; i < EQUIP_MAX; i++)
                work[WORK_EQUIP_MARK + i].action = SS_OFF;
            menuCursor = MENU_EQUIP;
            work[WORK_MENU_LIGHT + menuCursor].action = SS_ON;
            work[WORK_MENU_LIGHT + menuCursor].timer = 0;
            work[WORK_MENU_MARK + menuCursor].action = SS_ON;
            work[WORK_MENU_MARK + menuCursor].timer = 0;
            SetupEffectAllOff();
            resumeEffectID(EFFECT_CURSOR, MENU_EQUIP);
            cursorEffectNo = MENU_EQUIP;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            /* the end of the function comes here already, without the gauges */
            move_ss_work();
            for (i = 0; i < MSG_MAX; i++) {
                if (msg[i].use == 1) {
                    msg[i].timer--;
                    if (msg[i].timer <= 0) {
                        SSLetterData *data;

                        msg[i].timer = 0;
                        data = &ws_msg_pos_data[msg[i].posNo];
                        rgba = ws_letter_color_data[data->color];
                        msgManager.drawMsgID(msg[i].msgNo, data->x, data->y, data->scaleX, data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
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
                bg[BG_TECH_LIST].request = 1;
                bg[BG_TECH_LIST].action = BG_ACTION_MOVE;
                bg[BG_TECH_LIST].kind = BG_SLIDE_OUT;
                bg[BG_TECH_LIST].timer = 0;
                break;
            case EQUIP_WEAPON:
                routine[0] = SELECT_WEAPON;
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                    if (SELECT_PLAYER.weaponLevel[i]) {
                        work[WORK_WEAPON_PICTURE + i].request = 1;
                        work[WORK_WEAPON_PICTURE + i].action = SS_ON;
                        work[WORK_WEAPON_PICTURE + i].timer = 0;
                    }
                }
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                }
                if (SELECT_PLAYER.weaponLevel[weaponCursor]) {
                    Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
                } else {
                    Game.plusWeapon.life = 0;
                    Game.plusWeapon.attack = 0;
                    Game.plusWeapon.defence = 0;
                }
                bg[BG_WEAPON_LIST].request = 1;
                bg[BG_WEAPON_LIST].action = BG_ACTION_MOVE;
                bg[BG_WEAPON_LIST].kind = BG_SLIDE_OUT;
                bg[BG_WEAPON_LIST].timer = 0;
                break;
            case EQUIP_ITEM:
                routine[0] = SELECT_ITEM;
                bg[BG_ITEM_LIST].request = 1;
                bg[BG_ITEM_LIST].action = BG_ACTION_MOVE;
                bg[BG_ITEM_LIST].kind = BG_SLIDE_OUT;
                bg[BG_ITEM_LIST].timer = 0;
                DispITEM1stExplan();
                break;
            }
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            work[WORK_MAP].request = 1;
            work[WORK_MAP].action = SS_FADE_OUT;
            work[WORK_MAP].alphaSpeed = 12.8f;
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
            msg[0].msgNo = MSG_MENU_START;
            msg[0].posNo = MSG_POS_HELP;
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
            work[WORK_TECH + techSlot].request = 1;
            work[WORK_TECH + techSlot].action = SS_OFF;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            break;
        case RESULT_CANCEL:
            routine[0] = SELECT_EQUIP;
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            msg[0].msgNo = MSG_EQUIP_TECH;
            msg[0].posNo = MSG_POS_HELP;
            msg[0].timer = 0;
            msg[1].use = 0;
            bg[BG_TECH_LIST].request = 1;
            bg[BG_TECH_LIST].action = BG_ACTION_MOVE;
            bg[BG_TECH_LIST].kind = BG_SLIDE_IN;
            bg[BG_TECH_LIST].timer = 0;
            work[WORK_TECH_SLOT_CURSOR].action = SS_OFF;
            work[WORK_MAP].action = SS_ON;
            work[WORK_MAP].timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            break;
        }
        break;
    case SELECT_WEAPON:
        select_WEAPON();
        switch (result) {
        case RESULT_OK:
            work[WORK_WEAPON_EQUIPPED].request = 1;
            work[WORK_WEAPON_EQUIPPED].action = SS_ITEM_SET;
            SELECT_PLAYER.wepNo = weaponCursor;
            SELECT_PLAYER.wepLevel = SELECT_PLAYER.weaponLevel[SELECT_PLAYER.wepNo];
            work[WORK_WEAPON_ATTRIBUTE].request = 1;
            work[WORK_WEAPON_ATTRIBUTE].action = SS_ITEM_SET;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_EQUIP, 0);
            break;
        case RESULT_CANCEL:
            routine[0] = SELECT_EQUIP;
            for (i = 1; i < 4; i++)
                routine[i] = 0;
            msg[0].msgNo = MSG_EQUIP_WEAPON;
            msg[0].posNo = MSG_POS_HELP;
            msg[0].timer = 0;
            msg[1].use = 0;
            work[WORK_WEAPON_EXPLAIN_LV].request = 1;
            work[WORK_WEAPON_EXPLAIN_LV].action = SS_OFF;
            work[WORK_WEAPON_EXPLAIN_LV_TEXT].request = 1;
            work[WORK_WEAPON_EXPLAIN_LV_TEXT].action = SS_OFF;
            for (i = 0; i < PL_WEAPON_MAX; i++) {
                work[WORK_WEAPON_ELEMENT + i].request = 1;
                work[WORK_WEAPON_ELEMENT + i].action = SS_OFF;
            }
            work[WORK_WEAPON_CURSOR].action = SS_OFF;
            bg[BG_WEAPON_LIST].request = 1;
            bg[BG_WEAPON_LIST].action = BG_ACTION_MOVE;
            bg[BG_WEAPON_LIST].kind = BG_SLIDE_IN;
            bg[BG_WEAPON_LIST].timer = 0;
            work[WORK_MAP].action = SS_ON;
            work[WORK_MAP].timer = 0;
            if (result == RESULT_CANCEL)
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            if (isWeaponDetail) {
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                    work[WORK_WEAPON_PARAM_TEXT + i].action = SS_OFF;
                    work[WORK_WEAPON_ATTACK + i].action = SS_OFF;
                    work[WORK_WEAPON_DEFENCE + i].action = SS_OFF;
                    work[WORK_WEAPON_SHADE + i].action = SS_OFF;
                    if (SELECT_PLAYER.weaponLevel[i])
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
            msg[0].posNo = MSG_POS_HELP;
            msg[0].timer = 0;
            msg[1].use = 0;
            bg[BG_ITEM_LIST].request = 1;
            bg[BG_ITEM_LIST].action = BG_ACTION_MOVE;
            bg[BG_ITEM_LIST].kind = BG_SLIDE_IN;
            bg[BG_ITEM_LIST].timer = 0;
            work[WORK_MAP].action = SS_ON;
            work[WORK_MAP].timer = 0;
            work[WORK_ITEM_CURSOR].action = SS_OFF;
            work[WORK_ITEM_SLOT_CURSOR].action = SS_OFF;
            for (i = 0; i < ITEM_1ST_MAX; i++)
                work[WORK_ITEM_EXPLAIN_LV + i].action = SS_OFF;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].action = SS_OFF;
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
                msgManager.drawMsgID(msg[i].msgNo, data->x, data->y, data->scaleX, data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
            }
        }
    }
}

/* One frame of the menu, and the window with the names of both sides. isInfoNG is always 1 here, so the window never opens. */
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
        pauseStep = SS_PAUSE_START;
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
        pauseStep = SS_PAUSE_START;
        msg[0].fade.isOn = 0;
        for (i = 0; i < 13; i++) {
            if (ws_PLMemberData[Game.selectPlayerNo][i] == 0xFFFF)
                break;
            work[WORK_PL_MEMBER + i].request = 1;
            work[WORK_PL_MEMBER + i].action = SS_OFF;
            work[WORK_PL_MEMBER + i].timer = 0;
        }
        for (i = 0; i < 10; i++) {
            if (ws_EMMemberData[i] == 0) /* a slip: a row of the table, never 0, instead of ws_EMMemberData[Game.selectRoom][i] */
                break;
            work[WORK_EM_MEMBER + i].request = 1;
            work[WORK_EM_MEMBER + i].action = SS_OFF;
            work[WORK_EM_MEMBER + i].timer = 0;
        }
        resumeEffectID(EFFECT_CURSOR, cursorEffectNo);
        break;
    }
}

/* The first menu: "Prepare" (change the equipment) or "Engage" (start the battle). */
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
            work[WORK_MENU_LIGHT + i].action = SS_OFF;
        for (i = 0; i < MENU_MAX; i++)
            work[WORK_MENU_MARK + i].action = SS_OFF;
        work[WORK_MENU_LIGHT + menuCursor].action = SS_ON;
        work[WORK_MENU_LIGHT + menuCursor].timer = 0;
        work[WORK_MENU_MARK + menuCursor].action = SS_ON;
        work[WORK_MENU_MARK + menuCursor].timer = 0;
        msg[0].msgNo = WS_MenuLetterData00[menuCursor];
        msg[0].posNo = MSG_POS_HELP;
        msg[0].timer = 0;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
}

/* The equipment menu: special attacks, weapon or items. */
void cWeaponSelect::select_MENU3()
{
    s16 i;

    if (padRepeat & SCE_PADLdown) {
        equipCursor++;
        if (equipCursor >= EQUIP_MAX)
            equipCursor = EQUIP_TECH;
        SetupEffectAllOff();
        resumeEffectID(EFFECT_CURSOR, CURSOR_EFFECT_EQUIP + equipCursor);
        cursorEffectNo = CURSOR_EFFECT_EQUIP + equipCursor;
    } else if (padRepeat & SCE_PADLup) {
        equipCursor--;
        if (equipCursor < 0)
            equipCursor = EQUIP_MAX - 1;
        SetupEffectAllOff();
        resumeEffectID(EFFECT_CURSOR, CURSOR_EFFECT_EQUIP + equipCursor);
        cursorEffectNo = CURSOR_EFFECT_EQUIP + equipCursor;
    } else {
        return;
    }
    for (i = 0; i < EQUIP_MAX; i++)
        work[WORK_EQUIP_LIGHT + i].action = SS_OFF;
    work[WORK_EQUIP_LIGHT + equipCursor].action = SS_ON;
    work[WORK_EQUIP_LIGHT + equipCursor].timer = 0;
    for (i = 0; i < EQUIP_MAX; i++)
        work[WORK_EQUIP_MARK + i].action = SS_OFF;
    work[WORK_EQUIP_MARK + equipCursor].action = SS_ON;
    work[WORK_EQUIP_MARK + equipCursor].timer = 0;
    msg[0].msgNo = WS_MenuLetterData01[equipCursor];
    msg[0].posNo = MSG_POS_HELP;
    msg[0].timer = 0;
    msg[1].use = 0;
    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
}

/* The special attacks: first the slot, then the special attack for it. Circle shows the special attack as a movie, square empties
   the slot. */
void cWeaponSelect::select_TECH()
{
    SSWk *wk;
    VEC xywh; /* not used */
    VEC rgba;
    int next;

    switch (routine[1]) {
    case CHOICE_START: /* until the list has slid in */
        if (bg[BG_TECH_LIST].isMoving == 0) {
            wk = &work[WORK_TECH_SLOT_CURSOR];
            routine[1] = CHOICE_MAIN;
            work[WORK_TECH_SLOT_CURSOR].action = SS_ON;
            work[WORK_TECH_SLOT_CURSOR].timer = 0;
            wk->rgba[3] = 128.0f;
            SetupDark(wk, 1.0f);
        }
        return;
    case CHOICE_MAIN: /* chooses one of the two slots */
        if (pad.trg & SCE_PADRup) {
            result = RESULT_CANCEL;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            return;
        } else if (pad.trg & SCE_PADRleft) {
            result = RESULT_TECH_OFF;
            SELECT_PLAYER.ryuha[techSlot] = RYUHA_NONE;
            work[WORK_TECH_CHECK + techSlot].request = 1;
            work[WORK_TECH_CHECK + techSlot].action = SS_OFF;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            return;
        } else if (pad.trg & SCE_PADRright) {
            if (SELECT_PLAYER.ryuha[techSlot] != RYUHA_NONE) {
                movieWk.request = 1;
                movieWk.action = MOVIE_PLAY;
                movieWk.subStep = MOVIE_REQUEST;
                movieWk.dataNo = FILE_TECH_MOVIE + (Game.selectPlayerNo * 6 + WS_type07_TechUVConvertData[Game.selectPlayerNo][SELECT_PLAYER.ryuha[techSlot]]);
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            return;
        } else if (pad.trg & SCE_PADRdown) {
            routine[1]++;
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
            techSlot ^= 1;
            work[WORK_TECH_SLOT_CURSOR].pos.x = WS_Menu2CursorData[techSlot].x;
            work[WORK_TECH_SLOT_CURSOR].pos.y = WS_Menu2CursorData[techSlot].y;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            return;
        } else {
            return;
        }
        break;
    case CHOICE_DETAIL: /* chooses the special attack for the slot */
        if (pad.trg & SCE_PADRright) {
            if (SELECT_PLAYER.hasRyuha[techNo]) {
                movieWk.request = 1;
                movieWk.action = MOVIE_PLAY;
                movieWk.subStep = MOVIE_REQUEST;
                movieWk.dataNo = FILE_TECH_MOVIE + (Game.selectPlayerNo * 6 + WS_type07_TechUVConvertData[Game.selectPlayerNo][techNo]);
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            return;
        } else if (pad.trg & SCE_PADRdown) {
            if (SELECT_PLAYER.hasRyuha[techNo]) {
                if (SELECT_PLAYER.ryuha[0] != techNo) {
                    if (SELECT_PLAYER.ryuha[1] != techNo) {
                        result = RESULT_OK;
                        SELECT_PLAYER.ryuha[techSlot] = techNo;
                        work[WORK_TECH + techSlot].request = 1;
                        work[WORK_TECH + techSlot].action = SS_ITEM_SET;
                        work[WORK_TECH_CHECK + techSlot].action = SS_ON;
                        work[WORK_TECH_CHECK + techSlot].timer = 0;
                        SndSE.seReq2D(Game.get_core0BankNo(), SE_EQUIP, 0);
                        goto leave_list; /* the special attack is equipped: back to the slots, as with triangle */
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
leave_list:
            wk = &work[WORK_TECH_SLOT_CURSOR];
            work[WORK_TECH_CURSOR].action = SS_OFF;
            routine[1]--;
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
            wk->disp = 1;
            msg[0].msgNo = MSG_EQUIP_TECH;
            msg[0].posNo = MSG_POS_HELP;
            msg[0].timer = 0;
            msg[1].use = 0;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            return;
        } else {
            switch (PickupPadData()) {
            case SCE_PADLup:
                techNo -= 2; /* the list has two columns; above the first line comes the end of the same column */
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
    work[WORK_TECH_CURSOR].pos.x = ws_type04_speed_data[SPEED_DATA_TECH + techNo].targetX;
    work[WORK_TECH_CURSOR].pos.y = ws_type04_speed_data[SPEED_DATA_TECH + techNo].targetY;
    if (SELECT_PLAYER.hasRyuha[techNo]) {
        msg[1].use = 1;
        msg[1].msgNo = (Game.selectPlayerNo * 8 + MSG_TECH_NAME) + WS_type07_TechUVConvertData[Game.selectPlayerNo][techNo];
        msg[1].posNo = MSG_POS_NAME;
        msg[1].timer = 0;
        msg[0].msgNo = (Game.selectPlayerNo * 8 + MSG_TECH_EXPLAIN) + WS_type07_TechUVConvertData[Game.selectPlayerNo][techNo];
        msg[0].posNo = MSG_POS_EXPLAIN;
        msg[0].timer = 0;
    } else {
        msg[0].msgNo = MSG_NO_TECH;
        msg[0].posNo = MSG_POS_HELP;
        msg[0].timer = 0;
        msg[1].use = 0;
    }
}

/* The weapons: cross equips the weapon under the cursor, circle shows the attack and defence of all. */
void cWeaponSelect::select_WEAPON()
{
    s16 i;
    VEC rgba; /* not used */

    if (pad.trg & SCE_PADRdown) {
        if (SELECT_PLAYER.weaponLevel[weaponCursor]) {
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
    case CHOICE_START: /* until the list has slid in */
        if (bg[BG_WEAPON_LIST].isMoving == 0) {
            routine[1] = CHOICE_MAIN;
            work[WORK_WEAPON_CURSOR].action = SS_ON;
            work[WORK_WEAPON_CURSOR].timer = 0;
            isWeaponDetail = 0;
            goto show_weapon; /* shows the weapon under the cursor, as after a move of the cursor */
        } else {
            if (SELECT_PLAYER.weaponLevel[weaponCursor]) {
                Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
            } else {
                Game.plusWeapon.life = 0;
                Game.plusWeapon.attack = 0;
                Game.plusWeapon.defence = 0;
            }
            return;
        }
    case CHOICE_MAIN:
        if (pad.trg & SCE_PADRright) {
            isWeaponDetail ^= 1;
            if (isWeaponDetail) {
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                    if (SELECT_PLAYER.weaponLevel[i]) {
                        work[WORK_WEAPON_PARAM_TEXT + i].action = SS_ON;
                        work[WORK_WEAPON_PARAM_TEXT + i].timer = 0;
                        work[WORK_WEAPON_ATTACK + i].action = SS_ON;
                        work[WORK_WEAPON_ATTACK + i].timer = 0;
                        work[WORK_WEAPON_DEFENCE + i].action = SS_ON;
                        work[WORK_WEAPON_DEFENCE + i].timer = 0;
                        work[WORK_WEAPON_SHADE + i].action = SS_ON;
                        work[WORK_WEAPON_SHADE + i].timer = 0;
                    }
                }
            } else {
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                    work[WORK_WEAPON_PARAM_TEXT + i].action = SS_OFF;
                    work[WORK_WEAPON_ATTACK + i].action = SS_OFF;
                    work[WORK_WEAPON_DEFENCE + i].action = SS_OFF;
                    work[WORK_WEAPON_SHADE + i].action = SS_OFF;
                    if (SELECT_PLAYER.weaponLevel[i])
                        SetupDark(&work[WORK_WEAPON_PICTURE + i], 1.0f);
                }
            }
            if (SELECT_PLAYER.weaponLevel[weaponCursor]) {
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
            if (WS_SelectTechCursorData[weaponCursor] < PL_WEAPON_MAX) /* the table of the special attacks; always true here */
                weaponCursor = WS_SelectWeaponCursorData[weaponCursor];
            break;
        default:
            if (SELECT_PLAYER.weaponLevel[weaponCursor]) {
                Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
            } else {
                Game.plusWeapon.life = 0;
                Game.plusWeapon.attack = 0;
                Game.plusWeapon.defence = 0;
            }
            return;
        }
show_weapon:
        if (SELECT_PLAYER.weaponLevel[weaponCursor]) {
            Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
        } else {
            Game.plusWeapon.life = 0;
            Game.plusWeapon.attack = 0;
            Game.plusWeapon.defence = 0;
        }
        work[WORK_WEAPON_CURSOR].pos.x = ws_type04_speed_data[SPEED_DATA_WEAPON + weaponCursor].targetX;
        work[WORK_WEAPON_CURSOR].pos.y = ws_type04_speed_data[SPEED_DATA_WEAPON + weaponCursor].targetY;
        for (i = 0; i < PL_WEAPON_MAX; i++) {
            work[WORK_WEAPON_ELEMENT + i].request = 1;
            work[WORK_WEAPON_ELEMENT + i].action = SS_OFF;
        }
        if (SELECT_PLAYER.weaponLevel[weaponCursor]) {
            msg[1].use = 1;
            msg[1].msgNo = Game.selectPlayerNo * 6 + MSG_WEAPON_NAME + weaponCursor;
            msg[1].posNo = MSG_POS_NAME;
            msg[1].timer = 0;
            msg[0].msgNo = Game.selectPlayerNo * 6 + MSG_WEAPON_EXPLAIN + weaponCursor;
            msg[0].posNo = MSG_POS_EXPLAIN;
            msg[0].timer = 0;
            UpdateBarStatus(0, weaponCursor);
            work[WORK_WEAPON_EXPLAIN_LV].request = 1;
            work[WORK_WEAPON_EXPLAIN_LV].action = SS_ON;
            work[WORK_WEAPON_EXPLAIN_LV].timer = 0;
            work[WORK_WEAPON_EXPLAIN_LV_TEXT].request = 1;
            work[WORK_WEAPON_EXPLAIN_LV_TEXT].action = SS_ON;
            work[WORK_WEAPON_EXPLAIN_LV_TEXT].timer = 0;
            work[WORK_WEAPON_ELEMENT + weaponCursor].request = 1;
            work[WORK_WEAPON_ELEMENT + weaponCursor].action = SS_ON;
            work[WORK_WEAPON_ELEMENT + weaponCursor].timer = 0;
        } else {
            msg[0].msgNo = MSG_NO_WEAPON;
            msg[0].posNo = MSG_POS_HELP;
            msg[0].timer = 0;
            msg[1].use = 0;
            work[WORK_WEAPON_EXPLAIN_LV].request = 1;
            work[WORK_WEAPON_EXPLAIN_LV].action = SS_OFF;
            work[WORK_WEAPON_EXPLAIN_LV].timer = 0;
            work[WORK_WEAPON_EXPLAIN_LV_TEXT].request = 1;
            work[WORK_WEAPON_EXPLAIN_LV_TEXT].action = SS_OFF;
            work[WORK_WEAPON_EXPLAIN_LV_TEXT].timer = 0;
        }
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
        return;
    case CHOICE_DETAIL: /* never reached */
        if (SELECT_PLAYER.weaponLevel[weaponCursor])
            Game.SetupPlusParameterW(Game.selectPlayerNo, weaponCursor);
        if (pad.trg & SCE_PADRright) {
            routine[1] = CHOICE_MAIN;
            for (i = 0; i < PL_WEAPON_MAX; i++) {
                work[WORK_WEAPON_PARAM_TEXT + i].action = SS_OFF;
                work[WORK_WEAPON_ATTACK + i].action = SS_OFF;
                work[WORK_WEAPON_DEFENCE + i].action = SS_OFF;
                work[WORK_WEAPON_SHADE + i].action = SS_OFF;
                if (SELECT_PLAYER.weaponLevel[i])
                    SetupDark(&work[WORK_WEAPON_PICTURE + i], 1.0f);
            }
        }
        return;
    default:
        return;
    }
}

/* The items: first the slot, then the item for it. Square empties the slot. */
void cWeaponSelect::select_ITEM()
{
    int jump; /* up and down move by a line, with R1 by a whole page */
    int key;
    SSWk *wk;
    VEC xywh; /* not used */
    VEC rgba;
    s16 i;

    if (pad.on & SCE_PADR1)
        jump = LIST_ITEM_MAX;
    else
        jump = ITEM_LINE;
    key = PickupPadData();
    switch (routine[1]) {
    case CHOICE_START: /* until the list has slid in */
        if (bg[BG_ITEM_LIST].isMoving == 0) {
            wk = &work[WORK_ITEM_SLOT_CURSOR];
            routine[1] = CHOICE_MAIN;
            work[WORK_ITEM_SLOT_CURSOR].action = SS_ON;
            work[WORK_ITEM_SLOT_CURSOR].timer = 0;
            wk->rgba[3] = 128.0f;
            SetupDark(wk, 1.0f);
        }
        return;
    case CHOICE_MAIN: /* chooses one of the three slots */
        if (pad.trg & SCE_PADRup) {
            result = RESULT_CANCEL;
            return;
        } else if (pad.trg & SCE_PADRdown) {
            routine[1]++;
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
            SELECT_PLAYER.item[itemSlot] = ITEM_NONE;
            work[WORK_ITEM_SLOT + itemSlot].request = 1;
            work[WORK_ITEM_SLOT + itemSlot].action = SS_OFF;
            msg[0].msgNo = MSG_NO_ITEM;
            msg[0].posNo = MSG_POS_HELP;
            msg[0].timer = 0;
            msg[1].use = 0;
            for (i = 0; i < ITEM_1ST_MAX; i++)
                work[WORK_ITEM_EXPLAIN_LV + i].action = SS_OFF;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].action = SS_OFF;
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
    case CHOICE_DETAIL: /* chooses the item for the slot */
        itemCursor = itemPlace + itemTop;
        if (pad.trg & SCE_PADRdown) {
            if (Game.data.itemLevel[itemCursor]) {
                if (SELECT_PLAYER.item[0] == itemCursor || SELECT_PLAYER.item[1] == itemCursor || SELECT_PLAYER.item[2] == itemCursor) {
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
                } else {
                    result = RESULT_OK;
                    SELECT_PLAYER.item[itemSlot] = itemCursor;
                    work[WORK_ITEM_SLOT + itemSlot].request = 1;
                    work[WORK_ITEM_SLOT + itemSlot].action = SS_ITEM_SET;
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
            routine[1] = CHOICE_MAIN;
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
                itemPlace -= jump;
                if (itemPlace < 0) {
                    itemPlace += jump;
                    itemTop -= jump;
                    /* no sound if the list was at its start already */
                    if (jump == LIST_ITEM_MAX) {
                        if (itemTop >= -8)
                            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                    } else {
                        if (itemTop >= -3)
                            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                    }
                    if (itemTop < 0)
                        itemTop = 0;
                    for (i = 0; i < LIST_ITEM_MAX; i++) {
                        work[WORK_ITEM_LIST + i].request = 1;
                        work[WORK_ITEM_LIST + i].action = SS_ITEM_SET;
                        work[WORK_ITEM_LIST + i].timer = 0;
                    }
                } else {
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                }
                break;
            case SCE_PADLdown:
                itemPlace += jump;
                if (itemPlace >= LIST_ITEM_MAX) {
                    itemPlace -= jump;
                    itemTop += jump;
                    if (jump == LIST_ITEM_MAX) {
                        if (itemTop <= ITEM_TOP_MAX + 8)
                            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                    } else {
                        if (itemTop <= ITEM_TOP_MAX + 3)
                            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                    }
                    if (itemTop > ITEM_TOP_MAX)
                        itemTop = ITEM_TOP_MAX;
                    for (i = 0; i < LIST_ITEM_MAX; i++) {
                        work[WORK_ITEM_LIST + i].request = 1;
                        work[WORK_ITEM_LIST + i].action = SS_ITEM_SET;
                        work[WORK_ITEM_LIST + i].timer = 0;
                    }
                } else {
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                }
                break;
            case SCE_PADLleft:
                itemPlace = WS_SelectItemCursorData[0][itemPlace];
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                break;
            case SCE_PADLright:
                itemPlace = WS_SelectItemCursorData[1][itemPlace];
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
    work[WORK_ITEM_CURSOR].pos.x = ws_type04_speed_data[SPEED_DATA_ITEM + itemPlace].targetX;
    work[WORK_ITEM_CURSOR].pos.y = ws_type04_speed_data[SPEED_DATA_ITEM + itemPlace].targetY;
    itemCursor = itemPlace + itemTop;
    for (i = 0; i < ITEM_1ST_MAX; i++)
        work[WORK_ITEM_EXPLAIN_LV + i].action = SS_OFF;
    work[WORK_ITEM_EXPLAIN_LV_TEXT].action = SS_OFF;
    if (Game.data.itemLevel[itemCursor]) {
        msg[1].use = 1;
        msg[1].msgNo = MSG_ITEM_NAME + itemCursor;
        msg[1].posNo = MSG_POS_NAME;
        msg[1].timer = 0;
        msg[0].msgNo = MSG_ITEM_EXPLAIN + itemCursor;
        msg[0].posNo = MSG_POS_EXPLAIN;
        msg[0].timer = 0;
        if (itemCursor < ITEM_1ST_MAX) {
            work[WORK_ITEM_EXPLAIN_LV + itemCursor].request = 1;
            work[WORK_ITEM_EXPLAIN_LV + itemCursor].action = SS_ON;
            work[WORK_ITEM_EXPLAIN_LV + itemCursor].timer = 0;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].request = 1;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].action = SS_ON;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].timer = 0;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].kind = itemCursor + 20;
        }
    } else {
        msg[0].msgNo = MSG_NO_ITEM_IN_LIST;
        msg[1].use = 0;
        msg[0].posNo = MSG_POS_HELP;
        msg[0].timer = 0;
    }
}

/* Returns 0 when the item under the cursor is equipped already. */
int cWeaponSelect::CheckSameITEM()
{
    s16 i;

    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        if (itemCursor == SELECT_PLAYER.item[i])
            return 0;
    }
    return 1;
}

/* Shows the name and the explanation of the item in the slot under the cursor. */
void cWeaponSelect::DispITEM1stExplan()
{
    s16 i;
    u8 item;

    for (i = 0; i < ITEM_1ST_MAX; i++)
        work[WORK_ITEM_EXPLAIN_LV + i].action = SS_OFF;
    work[WORK_ITEM_EXPLAIN_LV_TEXT].action = SS_OFF;
    if (SELECT_PLAYER.item[itemSlot] != ITEM_NONE) {
        item = SELECT_PLAYER.item[itemSlot];
        msg[0].msgNo = MSG_ITEM_EXPLAIN + item;
        msg[0].posNo = MSG_POS_EXPLAIN;
        msg[0].timer = 0;
        msg[1].use = 1;
        msg[1].msgNo = MSG_ITEM_NAME + item;
        msg[1].posNo = MSG_POS_NAME;
        msg[1].timer = 0;
        if (item < ITEM_1ST_MAX) {
            work[WORK_ITEM_EXPLAIN_LV + item].request = 1;
            work[WORK_ITEM_EXPLAIN_LV + item].action = SS_ON;
            work[WORK_ITEM_EXPLAIN_LV + item].timer = 0;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].request = 1;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].action = SS_ON;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].timer = 0;
            work[WORK_ITEM_EXPLAIN_LV_TEXT].kind = item + 20;
        }
    } else {
        msg[0].msgNo = MSG_NO_ITEM;
        msg[0].posNo = MSG_POS_HELP;
        msg[0].timer = 0;
        msg[1].use = 0;
    }
}

/* The question "Engage the enemy?" */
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

/* Moves an image to another position. */
void cWeaponSelect::Setup_Cursor_Pos(u8 no, f32 x, f32 y)
{
    VEC xywh;
    SSWk *wk = &work[no];

    ss_w_get_XYWH(wk, xywh);
    xywh[0] = x;
    xywh[1] = y;
    ss_w_set_XYWH(wk, xywh);
}

/* The player has confirmed: the first frame hands the equipment over to the battle, the second one starts the end of the screen. */
void cWeaponSelect::exit()
{
    s16 i;
    u16 itemNo[PLUS_ITEM_MAX];

    if (routine[0] == EXIT_START) { /* only in the first frame */
        routine[0] = EXIT_END;
        field_0xefa2 = 0;
        Game.set_ryuhaNo(0, SELECT_PLAYER.ryuha[0]);
        Game.set_ryuhaNo(1, SELECT_PLAYER.ryuha[1]);
        PlCtrl.set_PlLevel(SELECT_PLAYER.level);
        for (i = 0; i < PLUS_ITEM_MAX; i++) {
            if (SELECT_PLAYER.item[i] != ITEM_NONE)
                itemNo[i] = convert_item_no[SELECT_PLAYER.item[i]];
            else
                itemNo[i] = ITEM_NONE;
        }
        for (i = 0; i < PLUS_ITEM_MAX; i++) {
            PlCtrl.equip[i].no = itemNo[i];
            PlCtrl.equip[i].value = Game.data.itemLevel[SELECT_PLAYER.item[i]]; /* for an empty slot too: this reads past the end of the list */
        }
        Game.set_plWepSet((PL_DEF_WEP_SET *)PlSelWepTbl[Game.playerNo][Game.get_plWepNo()]);
        Adx.changeStream(cADX::PURPOSE_EVENT, cADX::STREAM_EVENT, 0, 0, 0, 100, 100.0f, 0.0f);
    } else {
        Game.set_routine_1_next(cGame::R1_ROOM_MAIN);
        step = STEP_RELEASE;
        releaseStep = cGame::R1_ROOM_MAIN;
        moveStep = RELEASE_START;
    }
    Game.SetupPlusParameter(Game.selectPlayerNo);
    for (i = 0; i < 3; i++)
        work[WORK_GAUGE + i].w = (&Game.gaugeLife)[i];
    move_ss_work();
}

/* Chooses the movies before the battle: the opening of the character before the first battle, and the movie of the
   stage. Returns 0 when there is none. */
u8 cWeaponSelect::CheckMoviePlay()
{
    int anime;

    movieFileNo = 0;
    movieFileNo2 = 0;
    if (Game.gameMode == cGame::GAME_MODE_FREE)
        return 0;
    anime = CheckAnimePlay();
    if (SELECT_PLAYER.battleNum[Game.mode] == 0) {
        movieFileNo = ws_opening_movie_data[Game.selectPlayerNo];
        movieFileNo2 = anime;
        return 1;
    }
    movieFileNo = anime;
    return anime;
}

/* Returns the movie for this character on this stage, 0 = none. */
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

/* The end: the screen fades to black and is released, then the movies before the battle play; start skips them. */
void cWeaponSelect::release()
{
    s16 i;
    int status;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (moveStep) {
    case RELEASE_START:
        moveStep++;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        blackOut.field_0x04 = 1;
        Game.musicGalleryNew[0] = 0;
        Game.musicGalleryNew[1] = 0;
        Game.difficulty[Game.selectPlayerNo] = SELECT_PLAYER.difficulty[Game.mode];
        if (++Game.battleStartNum[Game.mode] == 0)
            Game.battleStartNum[Game.mode] = 0xFF;
        break;
    case RELEASE_DARK: /* until the screen is black */
        if (blackOut.state) {
            moveStep++;
            if (isStopEvent)
                Game.ResetIDWork();
            for (i = 0; i < WORK_PL_MEMBER - WORK_STATUS; i++) { /* all numbers */
                work[WORK_STATUS + i].request = 1;
                work[WORK_STATUS + i].action = SS_OFF;
            }
        }
        break;
    case RELEASE_FREE: /* releases everything; without a movie this is the end */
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
    case RELEASE_MOVIE_REQ:
        moveStep++;
        Movie.reqFullScreenTextureMovie(movieFileNo, 0);
        return;
    case RELEASE_MOVIE: /* until the movie ends or start is pressed */
        switch (releaseStep) {
        case MOVIE_RUN:
            if ((pad.trg & SCE_PADstart) && blackOut.isBusy == 0) {
                releaseStep = MOVIE_1_SKIP;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.field_0x04 = 0;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                break;
            }
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                if (blackOut.isBusy == 0) {
                    releaseStep = MOVIE_1_DARK;
                    blackOut.state = SSBlackOut::STATE_START;
                    blackOut.field_0x04 = 0;
                    blackOut.step = SSBlackOut::STEP_INIT;
                    blackOut.kind = SSBlackOut::KIND_DARK;
                } else {
                    releaseStep = MOVIE_1_OVER;
                }
            }
            break;
        case MOVIE_1_OVER: /* until the screen may fade to black */
            if (blackOut.isBusy == 0) {
                releaseStep++;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.field_0x04 = 0;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
            }
            break;
        case MOVIE_1_DARK: /* until the screen is black, then the second movie or the end */
            if (blackOut.state == SSBlackOut::STATE_END) {
                releaseStep++;
                if (movieFileNo2 == 0) {
                    moveStep = RELEASE_END;
                } else {
                    releaseStep = MOVIE_RUN;
                    moveStep++;
                }
            }
            break;
        case MOVIE_1_SKIP: /* start was pressed: until the screen is black */
            if (blackOut.state == SSBlackOut::STATE_END) {
                releaseStep++;
                Movie.stopMovie();
            }
            break;
        case MOVIE_1_STOP: /* until the movie has stopped */
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                if (movieFileNo2 == 0) {
                    moveStep = RELEASE_END;
                } else {
                    releaseStep = MOVIE_RUN;
                    moveStep++;
                }
            }
            break;
        }
        return;
    case RELEASE_MOVIE_2_REQ:
        moveStep++;
        Movie.reqFullScreenTextureMovie(movieFileNo2, 0);
        return;
    case RELEASE_MOVIE_WAIT: /* until the movie plays */
    case RELEASE_MOVIE_2_WAIT:
        if (Movie.getStatus() == cMovie::STATUS_PLAYING) {
            releaseStep = MOVIE_RUN;
            moveStep++;
            blackOut.step = SSBlackOut::STEP_INIT;
            blackOut.kind = SSBlackOut::KIND_BRIGHT;
            blackOut.state = SSBlackOut::STATE_START;
            blackOut.field_0x04 = 0;
        }
        return;
    case RELEASE_MOVIE_2: /* the second movie; only start fades to black */
        switch (releaseStep) {
        case MOVIE_RUN:
            if ((pad.trg & SCE_PADstart) && blackOut.isBusy == 0) {
                releaseStep = MOVIE_2_SKIP;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.field_0x04 = 0;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                break;
            }
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                moveStep = RELEASE_END;
            }
            break;
        case MOVIE_2_SKIP: /* until the screen is black */
            if (blackOut.state == SSBlackOut::STATE_END) {
                releaseStep = MOVIE_2_STOP;
                Movie.stopMovie();
            }
            break;
        case MOVIE_2_STOP: /* until the movie has stopped */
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

/* Moves all parts, puts the images at the positions of their layers, and fades them for a pause. */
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

/* Sets up the parts from their table. */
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

/* Updates a part of the screen, once per frame: its type decides which function does it. */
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

/* An image that is always visible. */
void cWeaponSelect::ss_w_prog_type00(SSWk *wk)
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

/* An image that is shown and hidden. */
void cWeaponSelect::ss_w_prog_type01(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        if (wk->no != PART_NO_ALPHA)
            FadeOut_Alpha(wk, 128.0f);
        /* fall through */
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->disp = 1;
            wk->alpha = 128.0f;
            wk->step = SS_STEP_FADE_OUT;
            wk->timer = 0;
            break;
        case SS_FADE_IN:
            wk->step = SS_STEP_FADE_IN;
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
    case SS_STEP_FADE_OUT:
        if (--wk->timer <= 0) {
            FadeOut_Alpha(wk, wk->alpha);
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= 0.0f) {
                wk->step = SS_STEP_OFF;
                wk->action = SS_OFF;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
        }
        break;
    case SS_STEP_FADE_IN:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha += wk->alphaSpeed;
            if (wk->alphaMax >= wk->alphaSpeed) { /* a slip: alphaSpeed is compared instead of alpha, so the image has its full alpha at once */
                wk->step = SS_STEP_ON;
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

/* A light that grows out of a cursor and gets brighter, again and again. It is hidden without its cursor, or while
   that cursor only marks a slot (SSWk::disp 2). */
void cWeaponSelect::ss_w_prog_type02(SSWk *wk)
{
    VEC xywh[2]; /* not used */
    VEC rgba;
    f32 *data;
    s16 i;

    switch (wk->step) {
    case SS_LIGHT_OFF: /* until its cursor is visible */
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
    case SS_LIGHT_APPEAR:
        wk->step = SS_LIGHT_GROW;
        wk->disp = 1;
        wk->pos = work[ws_cursor_parent_data[wk->kind]].pos;
        wk->pos.x += ws_cursor_correct_data[wk->kind].x;
        wk->pos.y += ws_cursor_correct_data[wk->kind].y;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    case SS_LIGHT_GROW: /* brighter every frame, then from black again */
        if (work[ws_cursor_parent_data[wk->kind]].disp != 1 || wk->action == SS_OFF) {
            wk->step = SS_LIGHT_OFF;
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

/* Changes the size of a part towards its target. Returns 0 when it is reached. */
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

/* An image that fades out and in all the time: the cursor at "Yes" and "No". */
void cWeaponSelect::ss_w_prog_type03(SSWk *wk)
{
    if (wk->request == 1) {
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_ON;
            wk->request = 0;
        }
    }
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->request && wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->request = 0;
                wk->step++;
                if (wk->action != SS_FADE_IN)
                    FadeOut_Alpha(wk, 128.0f);
            }
        }
        break;
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->request = 0;
            wk->step = SS_STEP_FADE_OUT;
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
            wk->step = SS_STEP_FADE_IN;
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
                if (wk->kind == SS_KIND_SOUND)
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            }
            break;
        case SS_OFF:
            wk->request = 0;
            if (wk->disp == 1) {
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        }
        break;
    case SS_STEP_FADE_OUT: /* fades out, then in again, without an end */
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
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
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha += wk->alphaSpeed;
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

/* An image that slides in from the right and out again. No part has this type. */
void cWeaponSelect::ss_w_prog_type04(SSWk *wk)
{
    VEC xywh[2]; /* not used */

    if (wk->request) {
        switch (wk->action) {
        case SS_OFF:
            wk->request = 0;
            wk->step = SLIDE_OUT;
            wk->subStep = SLIDE_WAIT;
            break;
        case SS_ON:
            wk->request = 0;
            wk->step = SLIDE_IN;
            wk->subStep = SLIDE_WAIT;
            break;
        }
    }
    switch (wk->step) {
    case SLIDE_NONE:
        break;
    case SLIDE_OUT:
        switch (wk->subStep) {
        case SLIDE_WAIT:
            if (--wk->timer <= 0)
                wk->subStep++;
            break;
        case SLIDE_START:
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
        case SLIDE_MOVE:
            if (move_XY(wk) == 0) {
                wk->step = SLIDE_NONE;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        }
        break;
    case SLIDE_IN:
        switch (wk->subStep) {
        case SLIDE_WAIT:
            if (--wk->timer <= 0)
                wk->subStep++;
            break;
        case SLIDE_START:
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
        case SLIDE_MOVE:
            if (move_XY(wk) == 0)
                wk->step = SS_STEP_END;
            break;
        }
        break;
    }
}

/* The tick in the lists, at the equipped items, weapon and special attacks. */
void cWeaponSelect::ss_w_prog_type05(SSWk *wk)
{
    int item;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_ON) {
            if (--wk->timer <= 0)
                wk->step++;
        }
        break;
    case SS_STEP_ON:
        if (wk->action == SS_ON) {
            if (wk->disp == 0) {
                wk->disp = 1;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
            switch (wk->kind) {
            case 0: /* the items */
            case 1:
            case 2:
                item = SELECT_PLAYER.item[wk->kind];
                if (item != ITEM_NONE && item >= itemTop && item < itemTop + LIST_ITEM_MAX) {
                    wk->pos.x = ITEM_EquipmentIcon_PosData[item - itemTop].x;
                    wk->pos.y = ITEM_EquipmentIcon_PosData[item - itemTop].y;
                    wk->disp = 1;
                    ss_w_DrawOn(wk->polyKind, wk->polyNo);
                } else {
                    wk->disp = 0;
                    ss_w_DrawOff(wk->polyKind, wk->polyNo);
                }
                break;
            case 3: /* the weapon */
                wk->pos.x = EquipmentIcon_PosData[SELECT_PLAYER.wepNo].x;
                wk->pos.y = EquipmentIcon_PosData[SELECT_PLAYER.wepNo].y;
                break;
            case 4: /* the special attacks */
                wk->pos.x = TECH_EquipmentIcon_PosData[SELECT_PLAYER.ryuha[0]].x;
                wk->pos.y = TECH_EquipmentIcon_PosData[SELECT_PLAYER.ryuha[0]].y;
                break;
            case 5:
                wk->pos.x = TECH_EquipmentIcon_PosData[SELECT_PLAYER.ryuha[1]].x;
                wk->pos.y = TECH_EquipmentIcon_PosData[SELECT_PLAYER.ryuha[1]].y;
                break;
            }
        } else if (wk->disp == 1) {
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* The image of a weapon in the list. */
void cWeaponSelect::ss_w_prog_type06(SSWk *wk)
{
    VEC xywh; /* not used */

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_ON) {
            if (--wk->timer <= 0)
                wk->step++;
        }
        break;
    case SS_STEP_ON:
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

/* The name of the character, and the names of the special attacks in the list. */
void cWeaponSelect::ss_w_prog_type07(SSWk *wk)
{
    VEC uv;
    f32 w, h;
    u8 u, v;
    s8 no;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->kind == 7) {
            if (Game.countryStays == 1 || Game.selectRoom == STAGE_DEFENCE) {
                wk->step = SS_STEP_END;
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
    case SS_STEP_ON:
        ss_w_get_UV(wk, uv);
        h = uv[3] - uv[1];
        w = uv[2] - uv[0];
        switch (wk->kind) {
        case 8: /* the character */
        case 9:
            wk->step = SS_STEP_END;
            no = Game.selectPlayerNo;
            u = WS_type07_FaceUVData[no][0];
            v = WS_type07_FaceUVData[no][1];
            break;
        case 10: /* the enemy; no part has this kind */
            wk->step = SS_STEP_END;
            no = SELECT_PLAYER.lastLord[Game.mode];
            u = WS_type07_FaceUVData[no][0];
            v = WS_type07_FaceUVData[no][1];
            break;
        case 0: /* the special attacks */
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            wk->step = SS_STEP_END;
            if (SELECT_PLAYER.hasRyuha[wk->kind])
                no = WS_type07_TechUVConvertData[Game.selectPlayerNo][wk->kind];
            else
                no = 6; /* not learned yet: "???" */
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

/* An image out of a texture with several: the equipped weapon and special attacks, the signs of the elements, the name of the enemy general. */
void cWeaponSelect::ss_w_prog_type08(SSWk *wk)
{
    VEC uv;
    f32 w, h;
    u8 u, v;
    int no;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->kind == 10) {
            if (Game.countryStays == 1 || Game.selectRoom == STAGE_DEFENCE) {
                wk->step = SS_STEP_END;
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
    case SS_STEP_ON:
        if (wk->request) {
            switch (wk->action) {
            case SS_ON:
                break;
            case SS_OFF:
                wk->request = 0;
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                return;
            case SS_ITEM_SET:
                wk->request = 0;
                ss_w_get_UV(wk, uv);
                h = uv[3] - uv[1];
                w = uv[2] - uv[0];
                switch (wk->kind) {
                case 0: /* the elements of the weapons in the list */
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    no = Game.weaponData[Game.selectPlayerNo][wk->kind].attribute;
                    if (no == -1) {
                        wk->step = SS_STEP_OFF;
                        wk->disp = 0;
                        ss_w_DrawOff(wk->polyKind, wk->polyNo);
                        return;
                    }
                    u = WS_type08_AttributeUVData[no][0];
                    v = WS_type08_AttributeUVData[no][1];
                    break;
                case 6: /* the element of the equipped weapon */
                    no = Game.weaponData[Game.selectPlayerNo][SELECT_PLAYER.wepNo].attribute;
                    if (no == -1) {
                        wk->step = SS_STEP_OFF;
                        wk->disp = 0;
                        ss_w_DrawOff(wk->polyKind, wk->polyNo);
                        return;
                    }
                    u = WS_type08_AttributeUVData[no][0];
                    v = WS_type08_AttributeUVData[no][1];
                    break;
                case 7: /* the element of the character */
                    no = Game.plAttr[Game.selectPlayerNo];
                    if (no == -1) {
                        wk->step = SS_STEP_OFF;
                        wk->disp = 0;
                        return;
                    }
                    u = WS_type08_AttributeUVData[no][0];
                    v = WS_type08_AttributeUVData[no][1];
                    break;
                case 9: /* the equipped weapon */
                    u = WS_type08_WeaponUVData[SELECT_PLAYER.wepNo][0];
                    v = WS_type08_WeaponUVData[SELECT_PLAYER.wepNo][1];
                    break;
                case 10: /* the enemy general */
                    u = WS_type08_EMNameUVData[SELECT_PLAYER.lastLord[Game.mode]][0];
                    v = WS_type08_EMNameUVData[SELECT_PLAYER.lastLord[Game.mode]][1];
                    break;
                case 11: /* the equipped special attacks */
                    no = WS_type07_TechUVConvertData[Game.selectPlayerNo][SELECT_PLAYER.ryuha[0]];
                    u = WS_type07_TechUVData[no][0];
                    v = WS_type07_TechUVData[no][1];
                    break;
                case 12:
                    no = WS_type07_TechUVConvertData[Game.selectPlayerNo][SELECT_PLAYER.ryuha[1]];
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

/* The image of an item in the list, only a faint black shape for an item that the player does not have. */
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
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->request = 1;
        wk->disp = 1;
        wk->action = SS_ITEM_SET;
        /* fall through */
    case SS_STEP_ON:
        if (wk->request) {
            wk->request = 0;
            ss_w_get_UV(wk, uv);
            h = uv[3] - uv[1];
            w = uv[2] - uv[0];
            switch (wk->action) {
            case SS_ON:
                break;
            case SS_OFF:
                wk->step = SS_STEP_OFF;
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
                /* FAKE: the same index is written in two ways, once as wk->kind % 4 and once as cell. Proven is only
                   that the game works it out in two ways, not how they were written. */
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

/* The image of an equipped item. */
void cWeaponSelect::ss_w_prog_type10(SSWk *wk)
{
    static u32 texNo;
    VEC uv;
    f32 w, h;
    u8 item;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->request = 1;
        wk->disp = 1;
        wk->action = SS_ITEM_SET;
        break;
    case SS_STEP_ON:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case SS_ON:
                break;
            case SS_OFF:
hide:
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                break;
            case SS_ITEM_SET:
                wk->action = SS_OFF;
                item = SELECT_PLAYER.item[wk->kind];
                if (item == ITEM_NONE)
                    goto hide; /* an empty slot has no image: hides it, as SS_OFF */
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

/* The mark on the bar beside the list of items. */
void cWeaponSelect::ss_w_prog_type11(SSWk *wk)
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
            wk->pos.y = itemTop * (179.0f / ITEM_TOP_MAX) + 143.0f;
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

/* A number. The levels in the explanation are drawn in the font of the texts. */
void cWeaponSelect::ss_w_prog_type51(SSWk *wk)
{
    VEC rgba;
    int value;
    SSNumberData *data;

    wk->number.initFrame();
    data = &ws_numerical_pos_data[wk->kind];
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        wk->number.init(&texManager, TEX_NUMBER, data->polyNum, 12, 16, 0, NULL, NUM_TEX_10);
        /* fall through */
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            wk->number.drawOff();
            wk->number.release();
            break;
        }
        switch (wk->kind) {
        case 0: /* the values of the character */
            value = SELECT_PLAYER.level + 1;
            break;
        case 1:
            value = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].comboStockMax;
            value++;
            break;
        case 2:
            value = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.life;
            value += Game.plusTotal.life;
            break;
        case 3:
            value = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.attack;
            value += Game.plusTotal.attack;
            break;
        case 4:
            value = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.defence;
            value += Game.plusTotal.defence;
            break;
        case 5: /* the levels of the weapons in the list */
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            value = SELECT_PLAYER.weaponLevel[wk->dataNo];
            break;
        case 30: /* the level of the weapon under the cursor; rgba gets no colour here */
            value = SELECT_PLAYER.weaponLevel[weaponCursor];
            if ((wk->flag & SS_FLAG_DARK) && msg[0].fade.isOn)
                rgba[3] = msg[0].fade.alpha;
            msgManager.drawInt(value, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, data->isRight,
                               data->digits, data->center);
            return;
        case 11: /* the equipped weapon */
            value = Game.weaponData[Game.selectPlayerNo][SELECT_PLAYER.wepNo].attack;
            break;
        case 12:
            value = Game.weaponData[Game.selectPlayerNo][SELECT_PLAYER.wepNo].defence;
            break;
        case 13:
            value = SELECT_PLAYER.wepLevel;
            break;
        case 14: /* the attack of the weapons in the list */
        case 16:
        case 18:
        case 20:
        case 22:
        case 24:
            value = Game.weaponData[Game.selectPlayerNo][wk->dataNo].attack;
            break;
        case 15: /* the defence of the weapons in the list */
        case 17:
        case 19:
        case 21:
        case 23:
        case 25:
            value = Game.weaponData[Game.selectPlayerNo][wk->dataNo].defence;
            break;
        case 26: /* the level of an item that has levels */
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

/* A text. */
void cWeaponSelect::ss_w_prog_type52(SSWk *wk)
{
    VEC rgba;
    u32 msgNo;
    SSLetterData *data;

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
            break;
        }
        switch (wk->kind) {
        case 0: /* the name of the equipped weapon; nothing turns it on */
            data = &ws_letter_pos_data[wk->dataNo];
            msgNo = Game.selectPlayerNo * PL_WEAPON_MAX + MSG_WEAPON_NAME + SELECT_PLAYER.wepNo;
            break;
        case 1: /* how the battle is won; two stages have smaller letters, and two in case 2, not the same ones */
            msgNo = Game.selectRoom + MSG_STAGE_WIN;
            if (msgNo == MSG_STAGE_WIN + STAGE_DEFENCE || msgNo == MSG_STAGE_WIN + STAGE_SHIKOKU)
                data = &ws_letter_pos_data[wk->dataNo + 2];
            else
                data = &ws_letter_pos_data[wk->dataNo];
            break;
        case 2: /* how the battle is lost */
            msgNo = Game.selectRoom + MSG_STAGE_LOSE;
            if (msgNo == MSG_STAGE_LOSE + STAGE_DEFENCE || msgNo == MSG_STAGE_LOSE + STAGE_NAGASHINO)
                data = &ws_letter_pos_data[wk->dataNo + 2];
            else
                data = &ws_letter_pos_data[wk->dataNo];
            break;
        case 19: /* "LV" of the weapon, then "LV" of the items */
        case 20:
        case 21:
        case 22:
        case 23:
            data = &ws_letter_pos_data[wk->kind];
            msgNo = MSG_LV;
            break;
        case 24: /* the elements of the weapons */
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
        msgManager.drawMsgID(msgNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0,
                             cMsgManager::LINE_ALL);
        break;
    }
}

/* A name in the window with both sides; it fades in. */
void cWeaponSelect::ss_w_prog_type53(SSWk *wk)
{
    VEC rgba;
    SSLetterData *data = &ws_name_pos_data[wk->kind];

    switch (wk->step) {
    case SS_STEP_OFF:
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
    case NAME_FADE_IN: /* fades in */
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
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
    case NAME_STAY:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            break;
        }
        rgba = ws_letter_color_data[data->color];
        rgba[3] = wk->alpha;
        msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba,
                             cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
        break;
    }
}

/* Moves a part of the screen by its speed and stops it at its target. Returns in how many directions (x, y) it still
   moves. */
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

/* Reads the buttons, and repeats held ones. While the menu stays dark for a pause, each of the four right buttons counts
   as circle and nothing else works; during the fades nothing works. */
void cWeaponSelect::ss_auto_repeat()
{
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
        break;
    }
}

/* Replaces the texture of a part. */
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

/* Sets the brightness of an image, 1.0f = full. */
void cWeaponSelect::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* Returns the arrow button that is pressed. Without one there is no return; the result is then that of the last test, 0. */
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

/* Fades the screen out for a pause (it comes back without a fade), and moves the layers. */
void cWeaponSelect::BG_Control()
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
            if (--wk->timer > 0)
                return; /* the layers after it wait too */
            wk->request = 0;
            if (wk->action == BG_ACTION_MOVE) {
                wk->step = BG_STEP_MOVE;
                wk->targetX = ws_BG_speed_data[wk->kind].targetX;
                wk->targetY = ws_BG_speed_data[wk->kind].targetY;
                wk->speedX = ws_BG_speed_data[wk->kind].speedX;
                wk->speedY = ws_BG_speed_data[wk->kind].speedY;
                wk->addX = ws_BG_speed_data[wk->kind].addX;
                wk->addY = ws_BG_speed_data[wk->kind].addY;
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

/* Moves a layer by one step. Returns 0 when it has reached its target. */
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

/* The lines of the equipment slide to the left while the equipment menu is open, and back again. */
void cWeaponSelect::SetupMoveBG(u8 kind)
{
    s16 i;

    switch (kind) {
    case MOVE_BG_OUT:
        for (i = BG_EQUIP; i < BG_STATUS; i++) {
            bg[i].request = 1;
            bg[i].action = BG_ACTION_MOVE;
            bg[i].kind = BG_SLIDE_TAB_OUT;
            bg[i].timer = MoveBGTimeData[0][i];
        }
        break;
    case MOVE_BG_IN:
        for (i = BG_EQUIP; i < BG_STATUS; i++) {
            bg[i].request = 1;
            bg[i].action = BG_ACTION_MOVE;
            bg[i].kind = BG_SLIDE_TAB_IN;
            bg[i].timer = MoveBGTimeData[1][i];
        }
        break;
    }
}

/* The movie runs in a texture; its image is behind the screen until the movie plays. */
void cWeaponSelect::MovieControl()
{
    SSWk *wk = &movieWk;
    VEC rgba;
    int i;

    switch (wk->step) {
    case MOVIE_STEP_INIT:
        wk->step = MOVIE_STEP_RUN;
        for (i = 0; i < 4; i++)
            rgba[i] = 128.0f;
        pId4FTM = grIdDrawManager->ReqIdPoly4FTM();
        pId4FTM->SetPriority(cIdObject::PRIORITY_BACK);
        pId4FTM->SetSquareRect(moviePolyX, moviePolyY, moviePolyX + moviePolyW, moviePolyY + moviePolyH);
        pId4FTM->SetRgba(rgba);
        pId4FTM->SetUV(0.0f, 0.0f, 1.0f, 0.75f);
        pId4FTM->DrawOn();
        pId4FTM->SetTexInfo(MOVIE_TEXTURE_ADDR, 128, SCE_GS_PSMCT32, 7, 7);
        break;
    case MOVIE_STEP_RUN:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case MOVIE_PLAY_2:
            case MOVIE_PLAY:
                switch (wk->subStep) {
                case MOVIE_REQUEST:
                    Movie.reqTextureMovie(wk->dataNo, MOVIE_TEXTURE_ADDR, cMovie::FLAG_LOOP);
                    if (isMovieShown == 0) {
                        wk->request = 1;
                        wk->subStep++;
                    } else {
                        pId4FTM->SetPriority(1);
                        isMovieShown++;
                    }
                    break;
                case MOVIE_WAIT: /* until the movie plays */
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
                pId4FTM->SetPriority(cIdObject::PRIORITY_BACK);
                isMovieShown = 0;
                Movie.stopMovie();
                break;
            case MOVIE_MOVE:
                pId4FTM->SetPriority(cIdObject::PRIORITY_BACK);
                isMovieShown = 0;
                pId4FTM->SetSquareRect(moviePolyX + 200.0f, moviePolyY, moviePolyX + 0.0f, moviePolyY + 0.0f);
                break;
            case MOVIE_RELEASE:
                wk->step = MOVIE_STEP_RELEASED;
                grIdDrawManager->ReturnIdObject(pId4FTM);
                break;
            }
        }
        break;
    case MOVIE_STEP_RELEASED:
        break;
    }
}

/* Fades the whole screen in from black, or to black together with the music and, after toRelease(), the stream of the
   events. */
void cWeaponSelect::BlackOut()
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

/* Starts the light at one line of the menus. */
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

    for (i = 0; i < CURSOR_EFFECT_MAX; i++)
        hideEffectID(EFFECT_CURSOR, i);
}

/* Gives the character the two special attacks of the start. */
void cWeaponSelect::Setup_1stTech(u16)
{
    s16 i;

    SELECT_PLAYER.ryuha[0] = Tech1stData[Game.selectPlayerNo][0];
    SELECT_PLAYER.ryuha[1] = Tech1stData[Game.selectPlayerNo][1];
    SELECT_PLAYER.hasRyuha[0] = 1;
    SELECT_PLAYER.hasRyuha[1] = 1;
    for (i = 2; i < 6; i++)
        SELECT_PLAYER.hasRyuha[i] = 0;
}

/* Shows which of the two button hints at the bottom apply now. */
void cWeaponSelect::SetupDCButton()
{
    if (pauseAction & SS_PAUSE_STAY) {
        work[WORK_BUTTON_OK].request = 1;
        work[WORK_BUTTON_OK].action = SS_OFF;
        work[WORK_BUTTON_OK].timer = 0;
        work[WORK_BUTTON_BACK].request = 1;
        work[WORK_BUTTON_BACK].action = SS_ON;
        work[WORK_BUTTON_BACK].timer = 0;
    } else {
        switch (routine[0]) {
        case SELECT_MENU:
            work[WORK_BUTTON_OK].request = 1;
            work[WORK_BUTTON_OK].action = SS_ON;
            work[WORK_BUTTON_OK].timer = 0;
            work[WORK_BUTTON_BACK].request = 1;
            work[WORK_BUTTON_BACK].action = SS_OFF;
            work[WORK_BUTTON_BACK].timer = 0;
            break;
        case SELECT_EQUIP:
            work[WORK_BUTTON_OK].request = 1;
            work[WORK_BUTTON_OK].action = SS_ON;
            work[WORK_BUTTON_OK].timer = 0;
            work[WORK_BUTTON_BACK].request = 1;
            work[WORK_BUTTON_BACK].action = SS_ON;
            work[WORK_BUTTON_BACK].timer = 0;
            break;
        }
    }
}

/* not used */
VEC stock_cursor_col;
int keep_message_id;
int keep_message_pos_ix;
