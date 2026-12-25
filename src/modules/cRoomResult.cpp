/* The result of a battle: the score, the contents of the boxes and the experience. */
#include "cObj.h"
#include "cRoomResult.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdStrManager.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cMemoryCard.h"
#include "cPlCtrl.h"
#include "cVram.h"
#include "cWeaponSelect.h"
#include "main.h"
#include "main_sub.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cSndSE.h"
#include "cADX.h"
#include "global.h"
#include "libc.h"
#include "libpad.h"
#include "pad.h"
#include "sub_draw.h"

/* File, sound, effect and text numbers */
enum
{
    FILE_RESULT_ID = 0x12B,
    TEX_NUMBER = 0x21,
    TEX_OMIKUJI = 0x162,
    TEX_WEAPON = 0x1EA, /* the weapons of each character */
    TEX_TITLE = 0x24D,  /* a smaller name of the first stage; the file of this screen does not name it, so that
                           setNoLoadTexture() finds nothing */
    TEX_STAGE = 0x26C,  /* the name of each stage */
    FILE_MSG = 0x4BE,
    FILE_MSG_REPLACE = 0x4BF,
    FILE_MSG_FONT = 0x4C0,
    FILE_MSG_ASCII = 0x4C1,
    FILE_MSG_TEX = 0x4C2,
    SE_LETTER = 12,
    SE_COUNT = 14,
    SE_WINDOW = 16,
    SE_PAGE = 18,
    SE_DOWN = 28,
    SE_BOX_OPEN = 42,
    SE_LEVEL = 46,
    EFFECT_BOX_OPEN = 0x107,
    EFFECT_405 = 0x405, /* only removed here, this screen does not start it */
    EFFECT_NEW = 0x494,
    EFFECT_LEVEL_UP = 0x495,
    EFFECT_LEVEL = 0x4A5,
    MSG_OPEN_BOX = 0,   /* asks for the button */
    MSG_NO_BOX = 1,
    MSG_DIFFICULTY = 20,
    MSG_ITEM_SET = 30,  /* "Did not receive the usual Lottery damage." */
    MSG_WINDOW_HELP = 40,
    MSG_ITEM = 100,
    MSG_WEAPON = 200, /* six for each character */
    MSG_SPECIAL_FAILED = 300, /* for each stage */
    MSG_ITEM_NAME = 400,
    MSG_SPECIAL_DONE = 500,
    MSG_SKILL = 600,  /* eight for each character */
    MSG_LIFE_UP = 750,
    MSG_COMBO_UP = 751,
    MSG_EXIT = 760,
    MSG_NONE = 0xFFFF
};

enum
{
    RELEASE_END = 99,            /* exitStep */
    UV_START = 0,             /* step of ss_w_prog_type08() */
    UV_WAIT = 1,
    UV_RUN = 2,
    UV_FADE_OUT = 3,
    LOT_OFF = 0,              /* step of ss_w_prog_type05() */
    LOT_WAIT = 1,
    LOT_FALL = 2,             /* shrinks to its size */
    LOT_DOWN = 3,
    LOT_SHAKE = 4,
    LOT_STAY = 5,
    LOT_SIZE_STAY = 0,        /* its subStep */
    LOT_SIZE_CHANGE = 1,
    LOT_SIZE_END = 99,
    MSG_POS_BOX = 0,          /* msgPos */
    MSG_POS_TRESURE = 2,
    EFFECT_POS_BOX = 0,       /* SetupEffect(): rows of rr_eff_correct_data */
    EFFECT_POS_NEW = 1,
    EFFECT_POS_LEVEL_UP = 2,
    EFFECT_POS_BAR = 3,       /* not relative to a part: on the experience bar */
    EXP_SMALL = 30,           /* the experience of ITEM_EXP_SMALL, */
    EXP_LARGE = 100,          /* of ITEM_EXP_LARGE, */
    EXP_FRIEND = 100,         /* and of each unit of friendNum */
    EXP_ITEM_SET = 20000,
    EXTRA_COUNTRY = 1 << 9,
    ITEM_EXP_SMALL = 80,      /* not items: experience */
    ITEM_EXP_LARGE = 81,
    WEAPON_LEVEL_HIGH = 80,
    VALUABLE_ITEM = 80        /* from here on: a row of ValuableTresureITEMData */
};

#define EXP_BAR_W 280.0f

/* The columns of a row of TresureWEAPONData and TresureITEMData: one possible content of a box */
enum
{
    TRESURE_RATE = 0,      /* below this number of Rnd(), 0 to 255 */
    TRESURE_NO = 1,
    TRESURE_LEVEL_MIN = 2,
    TRESURE_LEVEL_MAX = 3,
    TRESURE_IS_HIGH_RARE = 4 /* only for weapons: a level from WEAPON_LEVEL_HIGH on comes only half as often */
};

/* DecideTresureType00() */
enum FIND
{
    FIND_WEAPON = 0,
    FIND_ITEM = 1,
    FIND_EXP_SMALL = 2,
    FIND_EXP_LARGE = 3
};

/* The columns of a row of ValuableTresureITEMData */
enum
{
    VALUABLE_NO = 0,
    VALUABLE_UNLOCK = 1 /* see CheckITEMUnlock() */
};

int interval_time = 3; /* not used */
int CHECK_BG_RR = 11; /* not used */
int ScoreUnitData[16] = { 10, 500, 100, 500, 1000 }; /* not used */
int ResultContentsUsoData[] = { 540, 7, 8, 3, 5 }; /* not used */

/* The factor of the experience for each difficulty */
f32 ScoreMultiData[] = { 0.7f, 1.0f, 1.5f, 1.0f };

/* How many digits a number has after its first one, by its value: Correct_TotalScorePos() */
FIGURE_DATA FigureSearchData[9] = {
    { 1000000000, 9 }, { 100000000, 8 }, { 10000000, 7 }, { 1000000, 6 }, { 100000, 5 },
    { 10000, 4 }, { 1000, 3 }, { 100, 2 }, { 10, 1 },
};

/* w, h, targetW, targetH relative to the size of the image, speedW, speedH, addW, addH: the first row shrinks it to its size, the others
   would make it larger, smaller and normal again */
f32 RR_type05_data[4][8] = {
    { 3.0f, 3.0f, 1.0f, 1.0f, -20.0f, -10.0f, -6.0f, -4.0f },
    { 1.0f, 1.0f, 1.1f, 1.1f, 100.0f, 100.0f, 0.0f, 0.0f },
    { 1.1f, 1.1f, 0.9f, 0.9f, -100.0f, -100.0f, 0.0f, 0.0f },
    { 0.9f, 0.9f, 1.0f, 1.0f, 100.0f, 100.0f, 0.0f, 0.0f },
};

ShakeParam RR_ShakeData[5] = {
    { { 15.0f, 15.0f, 0.0f, 0.0f }, { 0.75f, 0.8f, 0.0f, 0.0f }, { 1, 1, 0, 0 }, 0.4f },
    { { 15.0f, 15.0f, 0.0f, 0.0f }, { 0.75f, 0.8f, 0.0f, 0.0f }, { 1, 1, 0, 0 }, 0.4f },
    { { 15.0f, 15.0f, 0.0f, 0.0f }, { 0.75f, 0.8f, 0.0f, 0.0f }, { 1, 1, 0, 0 }, 0.4f },
    { { 15.0f, 15.0f, 0.0f, 0.0f }, { 0.75f, 0.8f, 0.0f, 0.0f }, { 1, 1, 0, 0 }, 0.4f },
    { { 15.0f, 15.0f, 0.0f, 0.0f }, { 0.75f, 0.8f, 0.0f, 0.0f }, { 1, 1, 0, 0 }, 0.4f },
};

/* Column and row of each character in the texture with the faces */
u8 RR_type07_FaceUVData[][2] = {
    { 0, 0 }, { 1, 0 }, { 0, 1 }, { 1, 1 },
    { 0, 2 }, { 1, 2 }, { 0, 3 }, { 1, 3 },
    { 0, 4 }, { 1, 4 }, { 0, 5 }, { 1, 5 },
    { 0, 6 }, { 1, 6 }, { 0, 7 }, { 1, 7 },
    { 0, 8 }, { 1, 8 }, { 0, 9 }, { 1, 9 },
    { 0, 10 }, { 1, 10 }, { 0, 11 }, { 1, 11 },
};

/* Column and row of each special attack in the texture; the last one: not learned yet */
u8 RR_type07_TechUVData[7][2] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 }, { 3, 0 },
    { 0, 1 }, { 1, 1 }, { 2, 1 },
};

/* The last frame of each animation of rr_uv_anime_data */
u8 RR_UVanimeMaxData[] = { 3, 3, 3, 3 };

/* Column and row of an item among the four of its texture */
u8 RR_type10_ItemUVData[4][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
};

/* Column and row of each weapon in the texture of the character */
u8 RR_type10_WeaponUVData[][2] = {
    { 0, 0 }, { 1, 0 },
    { 0, 1 }, { 1, 1 },
    { 0, 2 }, { 1, 2 },
};

/* When each layer starts to move: MOVE_BG */
s16 RR_MoveBGTimeData[2][9] = { { 0 } };

u8 OmikujiMultiData[] = { 3, 1, 0, 1, 3, 1, 3 }; /* not used */

/* The first and the last box of each line */
s16 TC_side_L_data[5] = { 0, 6, 12, 18, 24 };
s16 TC_side_R_data[5] = { 5, 11, 17, 23, 29 };

/* From the corner of a part to its effect: SetupEffect() */
f32 rr_eff_correct_data[][2] = {
    { 20.0f, 16.0f }, { 20.0f, 16.0f }, { 20.0f, 16.0f }, { 0.0f, 0.0f },
};

/* By cGame::omikujiType */
u32 OmikujiTexData[7] = {
    TEX_OMIKUJI + 4, TEX_OMIKUJI + 3, TEX_OMIKUJI + 2, TEX_OMIKUJI + 2,
    TEX_OMIKUJI + 2, TEX_OMIKUJI + 1, TEX_OMIKUJI,
};

cRoomResult::cRoomResult() : step(STEP_INIT)
{
}

cRoomResult::~cRoomResult()
{
}

int cRoomResult::execute()
{
    int end = 0;

    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    pad = pad; /* does nothing; ss_auto_repeat() reads the controller */
    ss_auto_repeat();
    if (step != STEP_INIT) {
        msgManager.startMsg();
        grIdStrManager->InitFrame();
        setMsgMargin(&msgManager, -2.0f, -10.0f);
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
        end = blackOut.state == SSBlackOut::STATE_END;
        break;
    }
    BlackOut();
    LetterAlphaTransaction();
    return end;
}

/* Loads the images and the texts and prepares the boxes. The player gets all the contents here already, the screen only shows them
   afterwards; only the experience is added later. */
void cRoomResult::init()
{
    VEC xywh;
    SSWk *wk;
    cMsgManager *msg;
    s16 i;
    s16 num;
    s16 delay;

    memset(Game.itemNew, 0, sizeof(Game.itemNew));
    memset(Game.weaponNew, 0, sizeof(Game.weaponNew));
    memset(tresureUse, 0, sizeof(tresureUse));
    memset(tresureState, 0, sizeof(tresureState));
    blackOut.step = SSBlackOut::STEP_INIT;
    blackOut.kind = SSBlackOut::KIND_BRIGHT;
    blackOut.state = SSBlackOut::STATE_WAIT;
    if (Game.gameMode == cGame::GAME_MODE_STORY) {
        extraStage = SELECT_PLAYER.extraStage;
        SELECT_PLAYER.extraStage = STAGE_NONE;
    }
    Game.data.musicGallery[0] |= Game.musicGalleryNew[0];
    Game.data.musicGallery[1] |= Game.musicGalleryNew[1];
    Setup_ScoreContents();
    UpdateClearData();
    oldLevel = SELECT_PLAYER.level;
    memset(levelMsg[LEVEL_MSG_LIFE], MSG_NONE, sizeof(levelMsg[LEVEL_MSG_LIFE]));
    memset(levelMsg[LEVEL_MSG_COMBO], MSG_NONE, sizeof(levelMsg[LEVEL_MSG_COMBO]));
    memset(levelMsg[LEVEL_MSG_SKILL], MSG_NONE, sizeof(levelMsg[LEVEL_MSG_SKILL]));
    memset(levelMsgList, MSG_NONE, sizeof(levelMsgList));
    SELECT_PLAYER.resultLord[Game.mode] = SELECT_PLAYER.lastLord[Game.mode];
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
    if (loadId.load(FILE_RESULT_ID)) {
        texManager.init(loadId.getTexHeader()->num);
        cGame *game = &Game;
        loadId.setNoLoadTexture(TEX_STAGE);
        loadId.setNoLoadTexture(TEX_WEAPON);
        if (game->omikujiType != OMIKUJI_NONE)
            loadId.setNoLoadTexture(TEX_OMIKUJI);
        loadId.loadReplaceTexture(TEX_STAGE, game->selectRoom + TEX_STAGE, &texManager);
        loadId.loadReplaceTexture(TEX_WEAPON, game->selectPlayerNo + TEX_WEAPON - 1, &texManager);
        if (game->omikujiType != OMIKUJI_NONE)
            loadId.loadReplaceTexture(TEX_OMIKUJI, OmikujiTexData[game->omikujiType], &texManager);
    }
    loadId.setNoLoadTexture(TEX_TITLE);
    loadId.settingTexManager(&texManager, true);
    wk = work;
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
    msg = &msgManager;
    msg->init(0);
    msg->priority = 1;
    msg->loadTex(FILE_MSG_TEX, FILE_MSG_TEX + 1, FILE_MSG_TEX + 2, FILE_MSG_TEX + 3, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                 cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msg->loadExternalFont(LANGUAGE_ENGLISH);
    msg->loadMsgData(FILE_MSG, FILE_MSG_REPLACE, FILE_MSG_FONT, FILE_MSG_ASCII);
    for (int j = 0; j < 8; j++)
        cursor[j] = 0;
    openRest = 0;
    num = allBoxNum;
    if (num > TRESURE_MAX)
        num = TRESURE_MAX;
    for (i = 0, delay = 20; i < num; i++, delay += 2) {
        work[WORK_BOX + i].action = SS_ON;
        work[WORK_BOX + i].timer = delay;
        openRest++;
    }
    openNum = openRest;
    SetupItemStatus();
    for (i = 0; i < 4; i++) {
        work[WORK_BOARD + i].action = SS_ON;
        work[WORK_BOARD + i].timer = 0;
    }
    if (allBoxNum != 0) {
        moveStep = MOVE_APPEAR;
        moveSubStep = 0;
        work[WORK_HELP_OPEN].request = 1;
        work[WORK_HELP_OPEN].action = SS_ON;
        work[WORK_HELP_OPEN].timer = 0;
    } else {
        moveStep = MOVE_NO_BOX;
        moveSubStep = 0;
        work[WORK_HELP_NEXT].request = 1;
        work[WORK_HELP_NEXT].action = SS_ON;
        work[WORK_HELP_NEXT].timer = 0;
    }
    work[WORK_LEGEND_BACK].request = 1;
    work[WORK_LEGEND_BACK].action = SS_ON;
    work[WORK_LEGEND_BACK].timer = 0;
    isMsg = 0;
    msgPos = MSG_POS_BOX;
    letterFade.isOn = 0;
    blackOut.state = SSBlackOut::STATE_START;
    Adx.changeStream(cADX::PURPOSE_BGM, cADX::STREAM_MENU, 0, 0, 0, 100, 100.0f, 0.0f);
}

/* When Shingen escapes: his territories are in two parts, and the winner gets only the part in which he has a territory
   himself. Returns 1 if they are divided. */
int cRoomResult::CheckTAKEDA()
{
    if (SELECT_PLAYER.lastLord[Game.mode] != LORD_SHINGEN || !Game.lordEscapes)
        return 0;

    int own = SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag;
    int takeda = SELECT_PLAYER.general[LORD_SHINGEN].countryFlag;

    if (own & COUNTRY_PART_1) {
        restCountry = takeda & COUNTRY_PART_2;
        takenCountry = takeda & COUNTRY_PART_1;
        return 1;
    } else if (own & COUNTRY_PART_2) {
        restCountry = takeda & COUNTRY_PART_1;
        takenCountry = takeda & COUNTRY_PART_2;
        return 1;
    }
    return 0;
}

void cRoomResult::main()
{
    commonMove();
    move();
}

void cRoomResult::score_main()
{
    commonMove();
    score_move();
}

/* The boxes open, then the player can look at their contents. */
void cRoomResult::move()
{
    VEC rgba;
    SSLetterData *data;
    s16 i;
    u8 no;
    int pos;
    int x;
    int y;

    switch (moveStep) {
    case MOVE_APPEAR:
        switch (moveSubStep) {
        case 0: /* until all boxes have appeared */
            if (openRest <= 0) {
                moveSubStep++;
                timer = 10;
                isMsg = 1;
                msgTimer = 0;
                msgNo = MSG_OPEN_BOX;
                msgPos = MSG_POS_BOX;
            }
            break;
        case 1:
            if (pad.trg & SCE_PADstart || pad.trg & SCE_PADRdown)
                moveStep++;
            break;
        }
        break;
    case MOVE_OPEN:
        openRest = openNum;
        timer = 4;
        for (i = 0; i < openNum; i++) {
            work[WORK_BOX + i].action = SS_OFF;
            work[WORK_BOX + i].timer = timer;
            timer += 4;
            work[WORK_BOX_STATE + i].request = 1;
            work[WORK_BOX_STATE + i].action = SS_ON;
            work[WORK_BOX_STATE + i].timer = timer;
            switch (tresureState[i]) {
            case TRESURE_NEW:
                work[WORK_BOX_STATE + i].kind = MARK_NEW;
                break;
            case TRESURE_LEVEL_UP:
                work[WORK_BOX_STATE + i].kind = MARK_LEVEL_UP;
                break;
            case TRESURE_LOWER:
            case TRESURE_SAME:
                work[WORK_BOX_STATE + i].kind = MARK_DISCARDED;
                break;
            case TRESURE_IS_EXP:
                work[WORK_BOX_STATE + i].request = 0;
                work[WORK_BOX_STATE + i].action = SS_OFF;
                break;
            }
        }
        moveSubStep = 0;
        moveStep++;
        break;
    case MOVE_SHOW:
        if (openRest > 0)
            break;
        moveSubStep = 0;
        moveStep++;
        cursor[0] = 0;
        work[WORK_CURSOR].request = 1;
        work[WORK_CURSOR].action = SS_ON;
        work[WORK_CURSOR].timer = 0;
        work[WORK_HELP_OPEN].request = 1;
        work[WORK_HELP_OPEN].action = SS_OFF;
        work[WORK_HELP_OPEN].timer = 0;
        work[WORK_HELP_NEXT].request = 1;
        work[WORK_HELP_NEXT].action = SS_ON;
        work[WORK_HELP_NEXT].timer = 0;
        if (SELECT_PLAYER.difficulty[Game.mode] == DIFFICULTY_EXTRA) {
            work[WORK_OMIKUJI].timer = 30;
            work[WORK_OMIKUJI].request = 1;
            work[WORK_OMIKUJI].action = SS_ON;
        }
        goto show_tresure; /* the cursor is on the first box: show its content, as after a move of the cursor */
    case MOVE_CURSOR:
        if (pad.trg & (SCE_PADstart | SCE_PADRdown)) {
            moveStep = 0;
            step = STEP_SCORE;
            moveSubStep = 0;
            timer = 20;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            break;
        }
        if (moveSubStep != 0)
            break;
        if (move_item_cursor() == 0)
            break;
    show_tresure: /* the content under the cursor: its text, level and image */
        for (i = 0; i < WORK_LEVEL + 1 - WORK_ITEM_LEVEL; i++) {
            work[WORK_ITEM_LEVEL + i].request = 1;
            work[WORK_ITEM_LEVEL + i].action = SS_OFF;
        }
        for (i = 0; i < PL_WEAPON_MAX; i++) {
            work[WORK_WEAPON_ATTR + i].request = 1;
            work[WORK_WEAPON_ATTR + i].action = SS_OFF;
        }
        work[WORK_ITEM_LEVEL_TEXT].action = SS_OFF;
        work[WORK_ITEM_LEVEL_TEXT].timer = 0;
        work[WORK_WEAPON_LEVEL_TEXT].request = 1;
        work[WORK_WEAPON_LEVEL_TEXT].action = SS_OFF;
        work[WORK_WEAPON_LEVEL_TEXT].timer = 0;
        work[WORK_LEVEL_TEXT].request = 1;
        work[WORK_LEVEL_TEXT].action = SS_OFF;
        work[WORK_LEVEL].request = 1;
        work[WORK_LEVEL].action = SS_OFF;
        switch (tresure[cursor[0]].kind) {
        case TRESURE_ITEM:
        case TRESURE_EXP:
            msgNo = tresure[cursor[0]].no + MSG_ITEM;
            msgPos = MSG_POS_TRESURE;
            msgTimer = 0;
            no = tresure[cursor[0]].no;
            if (no < ITEM_LEVEL_MAX) {
                work[WORK_ITEM_LEVEL + tresure[cursor[0]].no].request = 1;
                work[WORK_ITEM_LEVEL + tresure[cursor[0]].no].action = SS_ON;
                work[WORK_ITEM_LEVEL + tresure[cursor[0]].no].timer = 0;
                tresureLevel = tresure[cursor[0]].level;
                work[WORK_LEVEL_TEXT].request = 1;
                work[WORK_LEVEL_TEXT].action = SS_ON;
                work[WORK_LEVEL_TEXT].timer = 0;
                work[WORK_LEVEL].request = 1;
                work[WORK_LEVEL].action = SS_ON;
                work[WORK_LEVEL].timer = 0;
                work[WORK_ITEM_LEVEL_TEXT].action = SS_ON;
                work[WORK_ITEM_LEVEL_TEXT].timer = 0;
                work[WORK_ITEM_LEVEL_TEXT].kind = tresure[cursor[0]].no + TEXT_ITEM_LEVEL;
            }
            work[WORK_ITEM].request = 1;
            work[WORK_ITEM].arg = tresure[cursor[0]].no;
            work[WORK_ITEM].action = SS_ITEM_SET;
            work[WORK_ITEM].timer = 0;
            work[WORK_WEAPON].request = 1;
            work[WORK_WEAPON].action = SS_OFF;
            break;
        case TRESURE_WEAPON:
            msgNo = tresure[cursor[0]].no + MSG_WEAPON;
            msgNo += Game.selectPlayerNo * PL_WEAPON_MAX;
            msgPos = MSG_POS_TRESURE;
            msgTimer = 0;
            work[WORK_WEAPON_LEVEL].request = 1;
            work[WORK_WEAPON_LEVEL].action = SS_ON;
            work[WORK_WEAPON_LEVEL].timer = 0;
            work[WORK_WEAPON_ATTR + tresure[cursor[0]].no].request = 1;
            work[WORK_WEAPON_ATTR + tresure[cursor[0]].no].action = SS_ON;
            work[WORK_WEAPON_ATTR + tresure[cursor[0]].no].timer = 0;
            work[WORK_WEAPON_LEVEL_TEXT].request = 1;
            work[WORK_WEAPON_LEVEL_TEXT].action = SS_ON;
            work[WORK_WEAPON_LEVEL_TEXT].timer = 0;
            tresureLevel = tresure[cursor[0]].level;
            work[WORK_LEVEL_TEXT].request = 1;
            work[WORK_LEVEL_TEXT].action = SS_ON;
            work[WORK_LEVEL_TEXT].timer = 0;
            work[WORK_LEVEL].request = 1;
            work[WORK_LEVEL].action = SS_ON;
            work[WORK_LEVEL].timer = 0;
            work[WORK_WEAPON].request = 1;
            work[WORK_WEAPON].arg = tresure[cursor[0]].no;
            work[WORK_WEAPON].action = SS_WEAPON_SET;
            work[WORK_WEAPON].timer = 0;
            work[WORK_ITEM].request = 1;
            work[WORK_ITEM].action = SS_OFF;
            break;
        }
        for (i = 0; i < 4; i++)
            work[WORK_STATE + i].action = SS_OFF;
        switch (tresureState[cursor[0]]) {
        case TRESURE_NEW:
            work[WORK_STATE_NEW].request = 1;
            work[WORK_STATE_NEW].action = SS_ON;
            work[WORK_STATE_NEW].timer = 0;
            break;
        case TRESURE_LEVEL_UP:
            work[WORK_STATE_LEVEL_UP].request = 1;
            work[WORK_STATE_LEVEL_UP].action = SS_ON;
            work[WORK_STATE_LEVEL_UP].timer = 0;
            break;
        case TRESURE_LOWER:
        case TRESURE_SAME:
            work[WORK_STATE_DISCARDED].request = 1;
            work[WORK_STATE_DISCARDED].action = SS_ON;
            work[WORK_STATE_DISCARDED].timer = 0;
            break;
        case TRESURE_IS_EXP:
            work[WORK_STATE_EXP].request = 1;
            work[WORK_STATE_EXP].action = SS_ON;
            work[WORK_STATE_EXP].timer = 0;
            break;
        }
        pos = cursor[0];
        pos %= TRESURE_LINE;
        x = pos * 46 + 21;
        pos = cursor[0];
        pos /= TRESURE_LINE;
        y = pos * 42 + 124;
        work[WORK_CURSOR].timer = 0;
        work[WORK_CURSOR].pos.x = x;
        work[WORK_CURSOR].pos.y = y;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
        break;
    case MOVE_NO_BOX:
        switch (moveSubStep) {
        case 0:
            moveSubStep++;
            timer = 10;
            isMsg = 1;
            msgTimer = 0;
            msgNo = MSG_NO_BOX;
            msgPos = MSG_POS_BOX;
            break;
        case 1:
            if (pad.trg & SCE_PADstart || pad.trg & SCE_PADRdown) {
                moveStep = 0;
                step = STEP_SCORE;
                moveSubStep = 0;
                timer = 20;
            }
            break;
        }
        break;
    }
    move_ss_work();
    if (isMsg == 1) {
        if (--msgTimer <= 0) {
            msgTimer = 0;
            data = &rr_msg_pos_data[msgPos];
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            msgManager.drawMsgID(msgNo, data->x, data->y, data->scaleX, data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
        }
    }
}

/* The boxes are replaced by the list with the experience, then the experience bar fills up. */
void cRoomResult::score_move()
{
    VEC rgba;
    SSLetterData *data;
    SSWk *bar;
    s16 i;

    switch (moveStep) {
    case SCORE_CLEAR:
        switch (moveSubStep) {
        case 0: /* after a short time the boards move, and the images and texts start to fade */
            if (--timer <= 0) {
                moveSubStep++;
                timer = 0;
                for (i = 0; i < 1; i++) {
                    work[WORK_SCORE_BACK + i].request = 1;
                    work[WORK_SCORE_BACK + i].action = SS_FADE_IN;
                    work[WORK_SCORE_BACK + i].timer = 0;
                    work[WORK_SCORE_BACK + i].alpha = 0.0f;
                    work[WORK_SCORE_BACK + i].alphaSpeed = 6.4f;
                    work[WORK_SCORE_BACK + i].alphaMax = 128.0f;
                }
                for (i = 0; i < 4; i++) {
                    work[WORK_BOARD + i].request = 1;
                    work[WORK_BOARD + i].timer = 0;
                }
                for (i = 0; i < 2; i++) {
                    work[WORK_MSG_BACK + i].request = 1;
                    work[WORK_MSG_BACK + i].action = SS_FADE_OUT;
                    work[WORK_MSG_BACK + i].timer = 0;
                    work[WORK_MSG_BACK + i].alphaSpeed = 12.8f;
                }
                work[WORK_LEGEND_BACK].request = 1;
                work[WORK_LEGEND_BACK].action = SS_FADE_OUT;
                work[WORK_LEGEND_BACK].timer = 0;
                work[WORK_LEGEND_BACK].alphaSpeed = 12.8f;
                work[WORK_STAGE_NAME].request = 1;
                work[WORK_STAGE_NAME].action = SS_FADE_OUT;
                work[WORK_STAGE_NAME].timer = 0;
                work[WORK_STAGE_NAME].alphaSpeed = 12.8f;
                work[WORK_SPOILS_HEADING].request = 1;
                work[WORK_SPOILS_HEADING].action = SS_FADE_OUT;
                work[WORK_SPOILS_HEADING].timer = 0;
                work[WORK_SPOILS_HEADING].alphaSpeed = 12.8f;
                letterFade.action = SSLetterFade::FADE_OUT;
                letterFade.isOn = 1;
                letterFade.alpha = 128.0f;
                letterFade.isAlpha = 0;
                for (i = 0; i < PL_WEAPON_MAX; i++) {
                    work[WORK_WEAPON_ATTR + i].request = 1;
                    work[WORK_WEAPON_ATTR + i].action = SS_OFF;
                }
                work[WORK_OMIKUJI].request = 1;
                work[WORK_OMIKUJI].action = SS_OFF;
                work[WORK_OMIKUJI].timer = 5;
            } else {
                break;
            }
            /* fall through */
        case 1: /* until the texts have disappeared */
            if (letterFade.action == SSLetterFade::FADE_NONE) {
                moveSubStep++;
                effect_sys.eff_del(EFFECT_BOX_OPEN, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
                effect_sys.eff_del(EFFECT_NEW, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
                effect_sys.eff_del(EFFECT_LEVEL_UP, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            }
            break;
        case 2: /* releases the boxes and their contents */
            isMsg = 0;
            for (i = 0; i < WORK_WEAPON_LEVEL + 1 - WORK_ITEM_LEVEL; i++) {
                work[WORK_ITEM_LEVEL + i].request = 1;
                work[WORK_ITEM_LEVEL + i].action = SS_RELEASE;
            }
            work[WORK_ITEM_LEVEL_TEXT].action = SS_OFF;
            work[WORK_ITEM_LEVEL_TEXT].timer = 0;
            work[WORK_WEAPON_LEVEL_TEXT].action = SS_OFF;
            work[WORK_WEAPON_LEVEL_TEXT].timer = 0;
            for (i = 0; i < TRESURE_MAX; i++) {
                work[WORK_BOX_WEAPON + i].request = 1;
                work[WORK_BOX_WEAPON + i].action = SS_RELEASE;
                work[WORK_BOX_ITEM + i].request = 1;
                work[WORK_BOX_ITEM + i].action = SS_RELEASE;
                work[WORK_BOX_STATE + i].request = 1;
                work[WORK_BOX_STATE + i].action = SS_RELEASE;
            }
            work[WORK_LEVEL].request = 1;
            work[WORK_LEVEL].action = SS_RELEASE;
            moveStep++;
            moveSubStep = 0;
            timer = 15;
            break;
        }
        break;
    case SCORE_APPEAR:
        switch (moveSubStep) {
        case 0: /* after a short time the heading, the face, the level and the bar start to appear */
            if (--timer < 0) {
                moveSubStep++;
                timer = 30;
                letterFade.action = SSLetterFade::FADE_IN;
                letterFade.alpha = 0.0f;
                letterFade.isAlpha = 0;
                letterFade.isOn = 1;
                isMsg = 0;
                for (i = 0; i < 7; i++) {
                    work[WORK_SCORE + i].request = 1;
                    work[WORK_SCORE + i].action = SS_FADE_IN;
                    work[WORK_SCORE + i].alpha = 0.0f;
                    work[WORK_SCORE + i].alphaSpeed = 6.4f;
                    work[WORK_SCORE + i].alphaMax = 128.0f;
                }
                countLevel = SELECT_PLAYER.level;
                work[WORK_COUNT_LEVEL].request = 1;
                work[WORK_COUNT_LEVEL].action = SS_FADE_IN;
                work[WORK_COUNT_LEVEL].alpha = 0.0f;
                work[WORK_COUNT_LEVEL].alphaSpeed = 6.4f;
                work[WORK_COUNT_LEVEL].alphaMax = 128.0f;
                countExp = SELECT_PLAYER.exp;
                barW = Setup1stExpBar(SELECT_PLAYER.exp, SELECT_PLAYER.level);
                targetLevel = SearchTargetLevel();
                targetBarW = Setup1stExpBar(SELECT_PLAYER.exp + addExp, targetLevel);
                bar = &work[WORK_EXP_BAR];
                bar->w = barW;
                work[WORK_EXP_BAR].request = 1;
                work[WORK_EXP_BAR].action = SS_FADE_IN;
                work[WORK_EXP_BAR].alpha = 0.0f;
                work[WORK_EXP_BAR].alphaSpeed = 6.4f;
                work[WORK_EXP_BAR].alphaMax = 128.0f;
            }
            break;
        case 1: /* the texts and numbers of the list; each appears after its own time */
            moveStep = SCORE_COUNT;
            moveSubStep = 0;
            timer = 30;
            openRest = 0;
            for (i = 0; i < WORK_EQUIP - WORK_SCORE_TEXT; i++) {
                work[WORK_SCORE_TEXT + i].request = 1;
                work[WORK_SCORE_TEXT + i].action = SS_ON;
            }
            for (i = 0; i < PLUS_ITEM_MAX; i++) {
                if (SELECT_PLAYER.item[i] != ITEM_NONE) {
                    work[WORK_EQUIP + i].request = 1;
                    work[WORK_EQUIP + i].action = SS_ON;
                    Setup_ItemUV(WORK_EQUIP + i, SELECT_PLAYER.item[i]);
                }
            }
            Correct_TotalScorePos();
            for (i = 0; i <= WORK_LAST_NUMBER - WORK_SCORE_NUMBER; i++) {
                work[WORK_SCORE_NUMBER + i].request = 1;
                work[WORK_SCORE_NUMBER + i].action = SS_ON;
            }
            for (i = 0; i < PLUS_ITEM_MAX; i++) {
                switch (equipExp[i].flag) {
                case 1:
                    work[WORK_EQUIP_BONUS + i].request = 1;
                    work[WORK_EQUIP_BONUS + i].action = SS_ON;
                    break;
                case 0:
                    work[WORK_EQUIP_FAILED + i].request = 1;
                    work[WORK_EQUIP_FAILED + i].action = SS_ON;
                    break;
                }
            }
            work[WORK_SPECIAL].request = 1;
            work[WORK_SPECIAL].action = SS_ON;
            if (isSpecial)
                work[WORK_SPECIAL].dataNo = Game.selectRoom + MSG_SPECIAL_DONE;
            else
                work[WORK_SPECIAL].dataNo = Game.selectRoom + MSG_SPECIAL_FAILED;
            work[WORK_DIFFICULTY].request = 1;
            work[WORK_DIFFICULTY].action = SS_ON;
            work[WORK_DIFFICULTY].dataNo = Game.GetRealDifficulty() + MSG_DIFFICULTY;
            if (isItemSet) {
                work[WORK_EQUIP_NAME + 1].request = 1;
                work[WORK_EQUIP_NAME + 1].action = SS_ON;
                work[WORK_EQUIP_NAME + 1].dataNo = MSG_ITEM_SET;
            } else {
                for (i = 0; i < PLUS_ITEM_MAX; i++) {
                    if (SELECT_PLAYER.item[i] != ITEM_NONE) {
                        work[WORK_EQUIP_NAME + i].request = 1;
                        work[WORK_EQUIP_NAME + i].action = SS_ON;
                        work[WORK_EQUIP_NAME + i].dataNo = SELECT_PLAYER.item[i] + MSG_ITEM_NAME;
                    }
                }
            }
            break;
        }
        break;
    case SCORE_COUNT:
        switch (moveSubStep) {
        case COUNT_WAIT:
            if (openRest != 0) { /* all numbers are shown */
                if (--timer < 0) {
                    moveSubStep++;
                    timer = 30;
                    countSpeed = 40;
                    seTimer = 0;
                    countAddExp = 0.0f;
                    countLevel = SELECT_PLAYER.level;
                    SELECT_PLAYER.exp += addExp;
                    if (SELECT_PLAYER.exp >= cPlCtrl::EXP_MAX)
                        SELECT_PLAYER.exp = cPlCtrl::EXP_MAX;
                    SELECT_PLAYER.level = targetLevel;
                }
            }
            break;
        case COUNT_DELAY:
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                timer = 0;
            if (--timer <= 0) {
                moveSubStep++;
                timer = 0;
            }
            break;
        case COUNT_RUN:
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                countSpeed = 120;
            if (countRest <= 0 && countExp >= SELECT_PLAYER.exp) {
                bar = &work[WORK_EXP_BAR];
                bar->w = barW;
                goto count_end; /* everything is counted already: to the end of the counting below */
            }
            if (barW >= EXP_BAR_W)
                barW = EXP_BAR_W;
            bar = &work[WORK_EXP_BAR];
            bar->w = barW;
            countExp += countSpeed;
            countRest -= countSpeed;
            if (countExp >= SELECT_PLAYER.exp)
                countExp = SELECT_PLAYER.exp;
            barW = Setup1stExpBar(countExp, countLevel);
            countAddExp += countSpeed;
            timer = 1;
            if (countExp >= Game.levelData[Game.selectPlayerNo][countLevel].exp) {
                countLevel++;
                SetupEffect(bar, EFFECT_LEVEL, 1, EFFECT_POS_BAR);
                SndSE.seReq2D(Game.get_core0BankNo(), SE_LEVEL, 0);
                if (countLevel >= PL_LEVEL_MAX - 1) {
                    moveSubStep = COUNT_LEVEL_MAX;
                    barW = EXP_BAR_W;
                    bar = &work[WORK_EXP_BAR];
                    bar->w = barW;
                } else {
                    barW = Setup1stExpBar(countExp, countLevel);
                    bar = &work[WORK_EXP_BAR];
                    bar->w = barW;
                }
                if (countExp >= SELECT_PLAYER.exp) {
                    moveStep = 0;
                    step = STEP_EXIT;
                    moveSubStep = 0;
                    countExp = addExp + 0.1f;
                    countAddExp = addExp;
                    barW = targetBarW;
                    bar->w = barW;
                    break;
                }
            }
            if (countRest <= 0 && countExp >= SELECT_PLAYER.exp) {
            count_end: /* all experience is counted: the final values, then the next step */
                moveStep = 0;
                step = STEP_EXIT;
                moveSubStep = 0;
                countExp = addExp + 0.1f;
                countAddExp = addExp;
                barW = targetBarW;
                bar->w = barW;
                break;
            }
            if (--seTimer <= 0) {
                seTimer = 8;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_COUNT, 0);
            }
            break;
        case COUNT_LEVEL_MAX:
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                countSpeed = 300;
            barW += countSpeed * expBarScale;
            if (--timer <= 0) {
                countExp += countSpeed;
                countAddExp += countSpeed;
                timer = 1;
                if (countExp >= SELECT_PLAYER.exp) {
                    moveStep = 0;
                    step = STEP_EXIT;
                    moveSubStep = 0;
                    countExp = addExp + 0.1f;
                    countAddExp = addExp;
                    break;
                }
            }
            if (--seTimer <= 0) {
                seTimer = 8;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_COUNT, 0);
            }
            break;
        }
        break;
    }
    move_ss_work();
    if (isMsg == 1) {
        if (--msgTimer <= 0) {
            msgTimer = 0;
            data = &rr_msg_pos_data[msgPos];
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            msgManager.drawMsgID(msgNo, data->x, data->y, data->scaleX, data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
        }
    }
}

/* The texts and numbers fade in or out together. */
void cRoomResult::LetterAlphaTransaction()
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

/* In the line of the total, the subtotal, the factor and the signs move to the left, by the number of digits of the result. */
void cRoomResult::Correct_TotalScorePos()
{
    s16 figures = 0;
    u32 value = addExp;
    f32 w;

    for (s16 i = 0; i < 9; i++) {
        if (value >= FigureSearchData[i].value) {
            figures = FigureSearchData[i].figures;
            break;
        }
    }
    w = figures * (24.0f * 0.6f);
    work[WORK_TOTAL_SIGNS].pos.x -= w;
    work[WORK_TOTAL].speed.x = -w;
    work[WORK_TOTAL + 1].speed.x = -(w + 10.0f);
}

/* The level that the player reaches with the experience of this battle. */
int cRoomResult::SearchTargetLevel()
{
    for (u8 level = SELECT_PLAYER.level; level < PL_LEVEL_MAX; level++) {
        if (Game.levelData[Game.selectPlayerNo][level].exp > SELECT_PLAYER.exp + addExp)
            return level;
    }
    return PL_LEVEL_MAX - 1;
}

/* The length of the experience bar for exp: how far it is from the previous level to the next one. */
f32 cRoomResult::Setup1stExpBar(u32 exp, u8 level)
{
    f32 value[2]; /* [1]: the experience since the previous level; [0]: at level 0 all that is needed, later the length */

    if (level >= PL_LEVEL_MAX - 1)
        return EXP_BAR_W;
    if (exp == Game.levelData[Game.selectPlayerNo][level].exp)
        return 0.0f;
    if (level == 0) {
        value[1] = exp;
        value[0] = Game.levelData[Game.selectPlayerNo][level].exp;
        expBarScale = EXP_BAR_W / value[0];
        return expBarScale * value[1];
    }
    value[1] = exp - Game.levelData[Game.selectPlayerNo][level - 1].exp;
    expBarScale = EXP_BAR_W / (Game.levelData[Game.selectPlayerNo][level].exp - Game.levelData[Game.selectPlayerNo][level - 1].exp);
    value[0] = expBarScale * value[1];
    if (value[0] >= EXP_BAR_W)
        value[0] = EXP_BAR_W;
    return value[0];
}

/* Never called. */
void cRoomResult::Setup_Cursor_Pos(u8 no, f32 x, f32 y)
{
    VEC xywh;
    SSWk *wk = &work[no];

    ss_w_get_XYWH(wk, xywh);
    xywh[0] = x;
    xywh[1] = y;
    ss_w_set_XYWH(wk, xywh);
}

/* A window with what the new level brings, one text after the other; then the screen ends. */
void cRoomResult::exit()
{
    s16 i;
    s16 j;
    s16 num;

    commonMove();
    switch (moveStep) {
    case WINDOW_WAIT:
        if (pad.trg & SCE_PADRdown) {
            CheckWeaponLV();
            if (Game.levelData[Game.selectPlayerNo][oldLevel].param.life
                < Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].param.life)
                levelMsg[LEVEL_MSG_LIFE][0] = MSG_LIFE_UP;
            if (Game.levelData[Game.selectPlayerNo][oldLevel].comboStockMax
                < Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].comboStockMax)
                levelMsg[LEVEL_MSG_COMBO][0] = MSG_COMBO_UP;
            if (Game.levelData[Game.selectPlayerNo][oldLevel].ryuhaNum
                < Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].ryuhaNum) {
                j = Game.levelData[Game.selectPlayerNo][SELECT_PLAYER.level].ryuhaNum
                    - Game.levelData[Game.selectPlayerNo][oldLevel].ryuhaNum;
                for (i = 0; i < j; i++) {
                    u16 no = Game.levelData[Game.selectPlayerNo][oldLevel].ryuhaNum + i;

                    levelMsg[LEVEL_MSG_SKILL][i] = WS_type07_TechUVConvertData[Game.selectPlayerNo][no] + (Game.selectPlayerNo * 8 + MSG_SKILL);
                }
            }
            work[WORK_WINDOW].request = 1;
            work[WORK_WINDOW].action = SS_ON;
            work[WORK_WINDOW].timer = 0;
            work[WORK_WINDOW_TEXT].request = 1;
            work[WORK_WINDOW_TEXT].action = SS_ON;
            work[WORK_WINDOW_TEXT].timer = 0;
            work[WORK_WINDOW_HELP].request = 1;
            work[WORK_WINDOW_HELP].action = SS_ON;
            work[WORK_WINDOW_HELP].timer = 0;
            work[WORK_WINDOW_HELP].dataNo = MSG_WINDOW_HELP;
            work[WORK_WINDOW_DARK].request = 1;
            work[WORK_WINDOW_DARK].action = SS_FADE_IN;
            work[WORK_WINDOW_DARK].timer = 0;
            work[WORK_WINDOW_DARK].alpha = 0.0f;
            work[WORK_WINDOW_DARK].alphaSpeed = 12.8f;
            work[WORK_WINDOW_DARK].alphaMax = 64.0f;
            work[WORK_BUTTON].request = 1;
            work[WORK_BUTTON].action = SS_FADE_IN;
            work[WORK_BUTTON].timer = 0;
            for (i = 0; i < WORK_DIFFICULTY + 1 - WORK_SPECIAL; i++) { /* the texts of the list */
                work[WORK_SPECIAL + i].request = 1;
                work[WORK_SPECIAL + i].action = SS_OFF;
            }
            SndSE.seReq2D(Game.get_core0BankNo(), SE_WINDOW, 0);
            Game.expBarW = work[WORK_EXP_BAR].w;
            if (levelMsg[LEVEL_MSG_LIFE][0] == MSG_NONE && levelMsg[LEVEL_MSG_COMBO][0] == MSG_NONE && levelMsg[LEVEL_MSG_SKILL][0] == MSG_NONE) {
                moveStep = WINDOW_EXIT;
                work[WORK_WINDOW_TEXT].dataNo = MSG_EXIT;
                break;
            }
            moveStep = WINDOW_LEVEL;
            moveSubStep = 0;
        } else {
            break;
        }
        /* fall through */
    case WINDOW_LEVEL:
        switch (moveSubStep) {
        case 0: /* puts the texts into one list and shows the first */
            moveSubStep++;
            for (i = 0, num = 0; i < LEVEL_MSG_KIND_MAX; i++) {
                for (j = 0; j < PL_WEAPON_MAX; j++) {
                    if (levelMsg[i][j] != MSG_NONE) {
                        levelMsgList[num] = levelMsg[i][j];
                        num++;
                    }
                }
            }
            levelMsgNo = 0;
            work[WORK_WINDOW_TEXT].dataNo = levelMsgList[0];
            break;
        case 1: /* each press of the button shows the next one */
            if (pad.trg & SCE_PADRdown) {
                levelMsgNo++;
                if (levelMsgList[levelMsgNo] == MSG_NONE) {
                    moveSubStep = 0;
                    moveStep++;
                    work[WORK_WINDOW_TEXT].dataNo = MSG_EXIT;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
                } else {
                    work[WORK_WINDOW_TEXT].dataNo = levelMsgList[levelMsgNo];
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_PAGE, 0);
                }
            }
            break;
        }
        break;
    case WINDOW_EXIT:
        if (pad.trg & SCE_PADRdown) {
            moveSubStep = 0;
            moveStep = WINDOW_LEAVE;
            timer = 20;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            Adx.changeStream(cADX::PURPOSE_EVENT, cADX::STREAM_EVENT, 0, 0, 0, 100, 100.0f, 0.0f);
        }
        break;
    default: /* WINDOW_LEAVE */
        switch (moveSubStep) {
        case 0:
            if (--timer < 0) {
                step = STEP_RELEASE;
                exitStep = 0;
                if (Game.gameMode == cGame::GAME_MODE_FREE) {
                    exitStep = 0;
                    Game.set_routine_1_next(cGame::R1_MEMORY_CARD);
                    Game.memoryCardMode = cMemoryCard::MODE_RESULT;
                } else if (CheckMissionAccomplishment() == 1) {
                    Game.set_routine_1_next(cGame::R1_MISSION_ACCOMPLISHMENT);
                } else {
                    step = STEP_RELEASE;
                    exitStep = 0;
                    Game.set_routine_1_next(cGame::R1_MEMORY_CARD);
                    Game.memoryCardMode = cMemoryCard::MODE_RESULT;
                }
            }
            break;
        }
        break;
    }
    move_ss_work();
}

/* 1 = the player has all territories and there is no extra battle. */
int cRoomResult::CheckMissionAccomplishment()
{
    int bit = 1;
    s16 num = 0;

    for (s16 i = 0; i < COUNTRY_MAX; i++) {
        if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & bit)
            num++;
        bit <<= 1;
    }
    if (num >= COUNTRY_MAX) {
        if (CheckExtraStage(Game.selectPlayerNo))
            return 0;
        return 1;
    }
    return 0;
}

/* When all territories are won, Nobunaga, Nouhime and Ranmaru still have to defeat Mitsuhide, and Mitsuhide has to defeat Nobunaga;
   but only in the courses of the war that leave room for one more battle, see CPU_battle_judge_data. */
int cRoomResult::CheckExtraStage(u16)
{
    if (extraStage != STAGE_NONE)
        return 0;
    if (SELECT_PLAYER.progressNo != 4 && SELECT_PLAYER.progressNo != 5 &&
        SELECT_PLAYER.progressNo != 9)
        return 0;
    switch (Game.selectPlayerNo) {
    case LORD_MITSUHIDE:
        SELECT_PLAYER.extraStage = STAGE_HONNOUJI_A;
        SELECT_PLAYER.general[LORD_NOBUNAGA].countryFlag = EXTRA_COUNTRY;
        return 1;
    case LORD_NOBUNAGA:
    case LORD_NOUHIME:
    case LORD_RANMARU:
        SELECT_PLAYER.extraStage = STAGE_HONNOUJI_B;
        SELECT_PLAYER.general[LORD_MITSUHIDE].countryFlag = EXTRA_COUNTRY;
        return 1;
    }
    return 0;
}

/* Fades the screen to black, then releases everything. */
void cRoomResult::release()
{
    s16 i;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (exitStep) {
    case 0:
        exitStep = 1;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        SELECT_PLAYER.battleCounter[Game.mode]++;
        /* fall through */
    case 1: /* until the screen is black */
        if (blackOut.state == SSBlackOut::STATE_END) {
            exitStep = RELEASE_END;
            if (isAborted)
                Game.ResetIDWork();
            effect_sys.eff_del(EFFECT_BOX_OPEN, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            effect_sys.eff_del(EFFECT_405, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            effect_sys.eff_del(EFFECT_NEW, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            effect_sys.eff_del(EFFECT_LEVEL_UP, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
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
            for (i = 0; i < 25; i++) { /* the numbers, and one part more than there are */
                work[WORK_ITEM_LEVEL + i].request = 1;
                work[WORK_ITEM_LEVEL + i].action = SS_RELEASE;
            }
            msgManager.release();
            commonRelease();
        }
        break;
    case RELEASE_END:
        break;
    default:
        move_ss_work();
        break;
    }
}

/* Updates the parts of the list and makes a new list of those that continue. */
void cRoomResult::move_ss_work()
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

void cRoomResult::ss_w_setup_init_data()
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
        if (room_result_poly_data[no].polyKind == SS_POLY_END)
            return;
        work[no].use = 1;
        work[no].no = no;
        work[no].polyKind = room_result_poly_data[no].polyKind;
        work[no].type = room_result_poly_data[no].type;
        work[no].kind = room_result_poly_data[no].kind;
        work[no].timer = room_result_poly_data[no].timer;
        work[no].polyNo = polyNum[room_result_poly_data[no].polyKind];
        work[no].dataNo = room_result_poly_data[no].dataNo;
        work[no].bgNo = room_result_poly_data[no].bgNo;
        work[no].flag = room_result_poly_data[no].flag;
        *orderNextPos = no;
        orderNextPos++;
        workNum++;
        polyNum[room_result_poly_data[no].polyKind]++;
        no++;
    }
}

/* Updates a part of the screen, once per frame: its type decides which function does it. */
void cRoomResult::ss_w_transcation(SSWk *wk)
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

void cRoomResult::ss_w_SetCenter(SSWk *wk)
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

void cRoomResult::ss_w_get_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->GetUV(uv);
        break;
    }
}

void cRoomResult::ss_w_set_UV(SSWk *wk, VEC &uv)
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

void cRoomResult::ss_w_get_XYWH(SSWk *wk, VEC &xywh)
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

void cRoomResult::ss_w_set_XYWH(SSWk *wk, VEC &xywh)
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

void cRoomResult::ss_w_DrawOff(u8 polyKind, u16 no)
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

void cRoomResult::ss_w_DrawOn(u8 polyKind, u16 no)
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

void cRoomResult::ss_w_update(u8 polyKind, u16 no)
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

/* A slip: the callers pass SSWk::polyNo, not the index in work[]. The two are the same only before the first text; the marks of the boxes
   release the image of another part. */
void cRoomResult::ss_w_Release(u8 polyKind, u16 no)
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

void cRoomResult::ss_w_Poly(cLoadID &file, SSWk *wk)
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

void cRoomResult::ss_w_SetTex(SSWk *wk)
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

/* An image that is there from the start. */
void cRoomResult::ss_w_prog_type00(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (--wk->timer < 0) {
            wk->action = SS_OFF;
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

/* An image that appears on request. */
void cRoomResult::ss_w_prog_type01(SSWk *wk)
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

void cRoomResult::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* An image that gets darker and brighter in turn: the red mark behind "Next" in the window. */
void cRoomResult::ss_w_prog_type02(SSWk *wk)
{
    if (wk->request == 1) {
        if (wk->action == SS_OFF)
            wk->step = SS_STEP_ON;
    }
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
            wk->alpha = 31.75f;
            wk->alphaSpeed = 1.5875f;
            wk->alphaMax = 127.0f;
            FadeOut_Alpha(wk, 128.0f);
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
    case SS_STEP_FADE_OUT:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= wk->alphaMax) {
                wk->step = SS_STEP_FADE_IN;
                wk->alpha = wk->alphaMax;
                FadeOut_Alpha(wk, wk->alpha);
                wk->alphaMax = 127.0f;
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
                wk->alphaMax = 31.75f;
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    }
}

/* An image that moves to its target: the boards move to the edges before the list appears. */
void cRoomResult::ss_w_prog_type03(SSWk *wk)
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
                wk->targetX = rr_type03_speed_data[wk->kind].targetX;
                wk->targetY = rr_type03_speed_data[wk->kind].targetY;
                wk->speed.x = rr_type03_speed_data[wk->kind].speedX;
                wk->speed.y = rr_type03_speed_data[wk->kind].speedY;
                wk->add.x = rr_type03_speed_data[wk->kind].addX;
                wk->add.y = rr_type03_speed_data[wk->kind].addY;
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

/* A box; when it opens, its content appears in its position. If the button is held, the boxes appear at once; if it is pressed
   while they open, the remaining time is halved. */
void cRoomResult::ss_w_prog_type04(SSWk *wk)
{
    VEC uv;
    f32 w, h;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_ON) {
            if (pad.on & (SCE_PADstart | SCE_PADRdown))
                wk->timer = 0;
            if (--wk->timer < 0) {
                wk->step++;
                wk->subStep = 0;
                openRest--;
                ss_w_get_UV(wk, uv);
                h = uv[3] - uv[1];
                w = uv[2] - uv[0];
                uv[0] = tresure[wk->kind].isRare * w;
                uv[1] = h;
                uv[2] = uv[0] + w;
                uv[3] = uv[1] + h;
                ss_w_set_UV(wk, uv);
                poly4FT[wk->polyNo]->SetVramInfo(4);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                FadeOut_Alpha(wk, 128.0f);
            }
        }
        break;
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->step = SS_STEP_FADE_OUT;
            wk->alpha = 128.0f;
            break;
        case SS_ON:
            if (wk->disp == 0) {
                wk->disp = 1;
                FadeOut_Alpha(wk, 128.0f);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
            break;
        case SS_OFF:
        case SS_RELEASE:
            if (wk->disp == 1) {
                if (wk->subStep == 0 && (pad.trg & (SCE_PADstart | SCE_PADRdown))) {
                    wk->subStep = 1;
                    wk->timer /= 2;
                }
                if (--wk->timer < 0) {
                    openRest--;
                    SetupEffect(wk, EFFECT_BOX_OPEN, 2, EFFECT_POS_BOX);
                    if (wk->kind % TRESURE_LINE == 0)
                        SndSE.seReq2D(Game.get_core0BankNo(), SE_BOX_OPEN, 0);
                    switch (tresure[wk->kind].kind) {
                    case TRESURE_ITEM:
                        work[WORK_BOX_ITEM + wk->kind].request = 1;
                        work[WORK_BOX_ITEM + wk->kind].arg = tresure[wk->kind].no;
                        work[WORK_BOX_ITEM + wk->kind].action = SS_ITEM_SET;
                        work[WORK_BOX_ITEM + wk->kind].timer = 0;
                        if (tresureState[wk->kind] == TRESURE_LOWER || tresureState[wk->kind] == TRESURE_SAME)
                            SetupDark(&work[WORK_BOX_ITEM + wk->kind], 0.5f);
                        break;
                    case TRESURE_WEAPON:
                        work[WORK_BOX_WEAPON + wk->kind].request = 1;
                        work[WORK_BOX_WEAPON + wk->kind].arg = tresure[wk->kind].no;
                        work[WORK_BOX_WEAPON + wk->kind].action = SS_WEAPON_SET;
                        work[WORK_BOX_WEAPON + wk->kind].timer = 0;
                        if (tresureState[wk->kind] == TRESURE_LOWER || tresureState[wk->kind] == TRESURE_SAME)
                            SetupDark(&work[WORK_BOX_WEAPON + wk->kind], 0.5f);
                        break;
                    case TRESURE_EXP:
                        work[WORK_BOX_ITEM + wk->kind].request = 1;
                        work[WORK_BOX_ITEM + wk->kind].arg = tresure[wk->kind].no;
                        work[WORK_BOX_ITEM + wk->kind].action = SS_ITEM_SET;
                        work[WORK_BOX_ITEM + wk->kind].timer = 0;
                        break;
                    }
                    wk->use = 0;
                    ss_w_Release(wk->polyKind, wk->polyNo);
                    wk->disp = 0;
                    ss_w_DrawOff(wk->polyKind, wk->polyNo);
                }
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
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
        }
        break;
    }
}

/* The lot: it shrinks to its size, then it shakes. */
void cRoomResult::ss_w_prog_type05(SSWk *wk)
{
    VEC move;
    f32 *data;
    f32 rate;

    switch (wk->step) {
    case LOT_OFF:
        if (wk->action == SS_OFF)
            return;
        wk->step++;
        wk->subStep = LOT_SIZE_STAY;
        wk->animeNo = 0;
        wk->animeCount = 0;
        wk->speed = wk->pos; /* the position around which it shakes */
        shakeParam = RR_ShakeData[wk->kind];
        shake[wk->kind].init(&shakeParam, 2);
        break;
    case LOT_WAIT:
        if (--wk->timer <= 0) {
            wk->step++;
            wk->request = 0;
            wk->add.x = wk->w;
            wk->add.y = wk->h;
            data = RR_type05_data[0];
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
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    case LOT_FALL:
        if (move_widthXY(wk) == 0) {
            wk->step++;
            wk->subStep = LOT_SIZE_CHANGE;
            wk->timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_DOWN, 0);
        }
        break;
    case LOT_DOWN:
        if (--wk->timer <= 0) {
            wk->timer = 60;
            wk->step++;
        }
        break;
    case LOT_SHAKE:
        shake[wk->kind].shake(move, false);
        wk->pos.x = wk->speed.x + move[0];
        wk->pos.y = wk->speed.y + move[1];
        if (--wk->timer <= 0)
            wk->step++;
        break;
    case LOT_STAY:
        if (wk->action == SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step = SS_STEP_END;
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
        }
        break;
    }
    switch (wk->subStep) {
    case LOT_SIZE_STAY:
        break;
    case LOT_SIZE_CHANGE:
        if (move_widthXY(wk) == 0) {
            if (++wk->animeNo >= 4) { /* a slip, the test is the wrong way round: the rows after the first one are never used */
                data = RR_type05_data[wk->animeNo];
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
                wk->subStep = LOT_SIZE_END;
            }
        }
        break;
    }
}

/* A weapon of the character, dark if the player does not have it. No part has this type. */
void cRoomResult::ss_w_prog_type06(SSWk *wk)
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

/* The face of the character; with the kinds 0 to 5, which no part has, his special attacks. */
void cRoomResult::ss_w_prog_type07(SSWk *wk)
{
    VEC uv;
    f32 w, h;
    u8 u, v;
    s8 no;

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
        ss_w_get_UV(wk, uv);
        h = uv[3] - uv[1];
        w = uv[2] - uv[0];
        switch (wk->kind) {
        case KIND_FACE:
            wk->step = SS_STEP_END;
            no = Game.selectPlayerNo;
            u = RR_type07_FaceUVData[no][0];
            v = RR_type07_FaceUVData[no][1];
            break;
        case 0: /* the six special attacks */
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
            u = RR_type07_TechUVData[no][0];
            v = RR_type07_TechUVData[no][1];
            break;
        }
        uv[0] = u * w;
        uv[1] = v * h;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        ss_w_set_UV(wk, uv);
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    }
}

/* The mark on a box: an animation of four frames, MARK_KIND. */
void cRoomResult::ss_w_prog_type08(SSWk *wk)
{
    VEC uv;
    f32 w, h;
    u8 u, v;
    SSUVData *data;

    if (wk->action == SS_RELEASE) {
        wk->use = 0;
        ss_w_Release(wk->polyKind, wk->polyNo);
        wk->disp = 0;
        ss_w_DrawOff(wk->polyKind, wk->polyNo);
        return;
    }
    switch (wk->step) {
    case UV_START:
        wk->step = UV_WAIT;
        wk->subStep = 0;
        /* fall through */
    case UV_WAIT:
        if (wk->action == SS_OFF)
            return;
        if (wk->subStep == 0 && (pad.trg & (SCE_PADstart | SCE_PADRdown))) {
            wk->subStep = 1;
            wk->timer /= 2; /* a button makes the mark come sooner */
        }
        if (--wk->timer <= 0) {
            wk->step++;
            wk->disp = 1;
            wk->request = 0;
            wk->uvNo = 0;
            wk->timer = 0;
            switch (wk->kind) {
            case MARK_LEVEL_UP:
                SetupEffect(wk, EFFECT_LEVEL_UP, 14, EFFECT_POS_LEVEL_UP);
                break;
            case MARK_NEW:
                SetupEffect(wk, EFFECT_NEW, 14, EFFECT_POS_NEW);
                break;
            case MARK_DISCARDED:
                break;
            }
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        return;
    case UV_RUN:
        if (wk->request) {
            switch (wk->action) {
            case SS_FADE_OUT:
                wk->step = UV_FADE_OUT;
                wk->action = SS_OFF;
                wk->alpha = 128.0f;
                wk->alphaSpeed = 6.4f;
                FadeOut_Alpha(wk, wk->alpha);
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
    case UV_FADE_OUT:
        FadeOut_Alpha(wk, wk->alpha);
        wk->alpha -= wk->alphaSpeed;
        if (wk->alpha <= 0.0f) {
            wk->step = UV_START;
            wk->use = 0;
            ss_w_Release(wk->polyKind, wk->polyNo);
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    }
    if (--wk->timer <= 0) {
        data = &rr_uv_anime_data[wk->kind][wk->uvNo];
        if (++wk->uvNo > RR_UVanimeMaxData[wk->kind])
            wk->uvNo = 0;
        wk->timer = rr_uv_anime_data[wk->kind][wk->uvNo].timer;
        ss_w_get_UV(wk, uv);
        h = uv[3] - uv[1];
        w = uv[2] - uv[0];
        switch (wk->kind) {
        case MARK_LEVEL_UP:
        case MARK_NEW:
        case MARK_DISCARDED:
            u = data->u;
            v = data->v;
            break;
        }
        uv[0] = u * w;
        uv[1] = v * h;
        uv[2] = uv[0] + w;
        uv[3] = uv[1] + h;
        ss_w_set_UV(wk, uv);
        ss_w_update(wk->polyKind, wk->polyNo);
    }
}

/* An item, shown with the whole texture. No part has this type. */
void cRoomResult::ss_w_prog_type09(SSWk *wk)
{
    static u32 texNo;
    int no;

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
                no = wk->arg;
                texNo = rr_ItemTexData[no / 4];
                poly4FT[wk->polyNo]->SetVramInfo(texNo);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            }
        }
        break;
    }
}

/* An item or a weapon: in the boxes, and large for the selected one. */
void cRoomResult::ss_w_prog_type10(SSWk *wk)
{
    static u32 texNo;
    VEC uv;
    f32 w, h;
    u8 tmp0, tmp1; /* the number and the column of the image; for an item the other way round */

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
                texNo = rr_ItemTexData[tmp1 / 4];
                col = tmp1 % 4;
                ss_w_get_UV(wk, uv);
                h = uv[3] - uv[1];
                w = uv[2] - uv[0];
                tmp0 = RR_type10_ItemUVData[col][0];
                uv[0] = tmp0 * w;
                uv[1] = RR_type10_ItemUVData[col][1] * h;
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
                tmp1 = RR_type10_WeaponUVData[tmp0][0];
                uv[0] = tmp1 * w;
                uv[1] = RR_type10_WeaponUVData[tmp0][1] * h;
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

/* Gives a part the image of an item. */
void cRoomResult::Setup_ItemUV(u16 no, u8 item)
{
    static u32 texNo;
    VEC uv;
    f32 w, h;
    SSWk *wk = &work[no];

    texNo = rr_ItemTexData[item / 4];
    item %= 4;
    ss_w_get_UV(wk, uv);
    h = uv[3] - uv[1];
    w = uv[2] - uv[0];
    uv[0] = RR_type10_ItemUVData[item][0] * w;
    uv[1] = RR_type10_ItemUVData[item][1] * h;
    uv[2] = uv[0] + w;
    uv[3] = uv[1] + h;
    ss_w_set_UV(wk, uv);
    poly4FT[wk->polyNo]->SetVramInfo(texNo);
}

/* The mark on the bar beside a list. No part has this type. */
void cRoomResult::ss_w_prog_type11(SSWk *wk)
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

/* A bar of one colour. No part has this type. */
void cRoomResult::ss_w_prog_type49(SSWk *wk)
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
            Draw_Poly_2d(pos, RR_BarData[wk->kind].color);
        }
        break;
    }
}

/* A text that can fade. */
void cRoomResult::ss_w_prog_type50(SSWk *wk)
{
    VEC rgba;
    SSLetterData *data = &rr_letter_pos_data[wk->kind];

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
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0,
                                 cMsgManager::LINE_ALL);
        }
        break;
    }
}

/* A number: NUMBER_KIND. */
void cRoomResult::ss_w_prog_type51(SSWk *wk)
{
    VEC rgba;
    int value;
    f32 addX = 0.0f;
    SSNumberData *data = &rr_numerical_pos_data[wk->kind];

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        switch (wk->kind) {
        case NUMBER_ITEM_LEVEL:
        case NUMBER_ITEM_LEVEL + 1:
        case NUMBER_ITEM_LEVEL + 2:
        case NUMBER_ITEM_LEVEL + 3:
        case NUMBER_WEAPON_LEVEL:
            break;
        case NUMBER_RATE:
        case NUMBER_TOTAL_RATE:
            wk->number.init(&texManager, TEX_NUMBER, data->polyNum, 12, 16, 2, NULL, NUM_TEX_10);
            break;
        default:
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
        switch (wk->kind) {
        case NUMBER_ITEM_LEVEL:
        case NUMBER_ITEM_LEVEL + 1:
        case NUMBER_ITEM_LEVEL + 2:
        case NUMBER_ITEM_LEVEL + 3:
            value = tresureLevel;
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            msgManager.drawInt(value, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba,
                               data->isRight, data->digits, data->center);
            return;
        case NUMBER_WEAPON_LEVEL:
            value = tresureLevel;
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            msgManager.drawInt(value, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba,
                               data->isRight, data->digits, data->center);
            return;
        case NUMBER_KO:
        case NUMBER_KO_2:
            value = KONum;
            break;
        case NUMBER_FRIEND:
            value = friendNum;
            break;
        case NUMBER_SMALL:
            value = expSmallNum;
            break;
        case NUMBER_LARGE:
            value = expLargeNum;
            break;
        case NUMBER_KO_EXP:
            value = KOExp;
            break;
        case NUMBER_EVENT_EXP:
            value = eventExp;
            break;
        case NUMBER_FRIEND_EXP:
            value = friendExp;
            break;
        case NUMBER_SPECIAL_EXP:
            value = specialExp;
            break;
        case NUMBER_TRESURE_EXP:
            value = tresureExp;
            break;
        case NUMBER_EQUIP_EXP_0:
        case NUMBER_EQUIP_EXP_1:
        case NUMBER_EQUIP_EXP_2:
            value = equipExp[wk->dataNo].exp;
            break;
        case NUMBER_SUBTOTAL:
        case NUMBER_TOTAL_SCORE:
            addX = wk->speed.x;
            value = score;
            break;
        case NUMBER_TOTAL:
            openRest = 1; /* the last number is shown: score_move() starts to count */
            value = countAddExp + 0.1f;
            addX = wk->speed.x;
            break;
        case NUMBER_TOTAL_RATE:
            addX = wk->speed.x;
            /* fall through */
        case NUMBER_RATE:
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            wk->number.drawFloat(scoreRate + 0.01f, data->x + addX + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX,
                                 data->scaleY, rgba, 1, data->pri, data->center, 0x20, 0);
            return;
        case NUMBER_LEVEL:
            value = countLevel + 1;
            break;
        case NUMBER_TRESURE_LEVEL:
            value = tresureLevel;
            break;
        default:
            return;
        }
        rgba = rr_letter_color_data[data->color];
        if (letterFade.isOn)
            rgba[3] = letterFade.alpha;
        wk->number.drawInt(value, data->x + addX + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, data->pri,
                           data->isRight, data->digits, data->center, NULL, 0);
        break;
    }
}

/* A text that does not fade: the one in the window, and the element of a weapon if it has one. */
void cRoomResult::ss_w_prog_type52(SSWk *wk)
{
    VEC rgba;
    u8 no;
    SSLetterData *data = &rr_letter_pos_data[wk->kind];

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
            switch (wk->kind) {
            case TEXT_WEAPON_ATTR:
            case TEXT_WEAPON_ATTR + 1:
            case TEXT_WEAPON_ATTR + 2:
            case TEXT_WEAPON_ATTR + 3:
            case TEXT_WEAPON_ATTR + 4:
            case TEXT_WEAPON_ATTR + 5:
                no = wk->kind - TEXT_WEAPON_ATTR;
                wk->dataNo = WeaponAttrData[Game.selectPlayerNo][no];
                if (wk->dataNo == 0)
                    return;
                break;
            }
            rgba = rr_letter_color_data[0];
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, cIdObject::CENTER_BOTTOM, 0,
                                 cMsgManager::LINE_ALL);
        }
        break;
    }
}

/* Moves a part by one step. Returns 0 when it has reached its target. */
int cRoomResult::move_XY(SSWk *wk)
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

/* The left stick counts as the arrow buttons; the arrow buttons repeat while they are held. */
void cRoomResult::ss_auto_repeat()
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

/* Loads a texture in place of another one and builds the part again. Never called. */
int cRoomResult::Substitution_Tex(u8 no, u32 fileNo, u32 newFileNo)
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
void cRoomResult::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* The arrow button of this frame; only one counts. */
int cRoomResult::PickupPadData()
{
    if (padRepeat & SCE_PADLup)
        return SCE_PADLup;
    if (padRepeat & SCE_PADLdown)
        return SCE_PADLdown;
    if (padRepeat & SCE_PADLleft)
        return SCE_PADLleft;
    if (padRepeat & SCE_PADLright)
        return SCE_PADLright;
    /* no value is returned if none of them is pressed */
}

/* Handles the pause, then the layers. */
void cRoomResult::BG_Control()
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
                return; /* the layers after this one wait too */
            wk->request = 0;
            if (wk->action == BG_ACTION_MOVE) {
                wk->step = BG_STEP_MOVE;
                wk->targetX = rr_BG_speed_data[wk->kind].targetX;
                wk->targetY = rr_BG_speed_data[wk->kind].targetY;
                wk->speedX = rr_BG_speed_data[wk->kind].speedX;
                wk->speedY = rr_BG_speed_data[wk->kind].speedY;
                wk->addX = rr_BG_speed_data[wk->kind].addX;
                wk->addY = rr_BG_speed_data[wk->kind].addY;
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
int cRoomResult::BGmove_XY(BGWk *wk)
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

/* Moves the layers 5 to 9 out or back in: MOVE_BG. Never called. */
void cRoomResult::SetupMoveBG(u8 kind)
{
    s16 i;

    switch (kind) {
    case MOVE_BG_OUT:
        for (i = 5; i < 10; i++) {
            bg[i].request = 1;
            bg[i].action = BG_ACTION_MOVE;
            bg[i].kind = BG_SLIDE_TAB_OUT;
            bg[i].timer = RR_MoveBGTimeData[0][i];
        }
        bg[9].kind = BG_SLIDE_WIDE_TAB_OUT;
        break;
    case MOVE_BG_IN:
        for (i = 5; i < 10; i++) {
            bg[i].request = 1;
            bg[i].action = BG_ACTION_MOVE;
            bg[i].kind = BG_SLIDE_TAB_IN;
            bg[i].timer = RR_MoveBGTimeData[1][i];
        }
        bg[9].kind = BG_SLIDE_WIDE_TAB_IN;
        break;
    }
}

/* Takes the results of the battle, draws the contents of the boxes and calculates the experience. */
void cRoomResult::Setup_ScoreContents()
{
    s16 i;

    PlCtrl.calcEqExp();
    boxNum = PlCtrl.get_allGetItemNum();
    rareBoxNum = PlCtrl.get_allGetItemRareNum();
    allBoxNum = boxNum + rareBoxNum;
    for (i = 0; i < boxNum; i++)
        tresure[i].isRare = 0;
    for (; i < allBoxNum; i++)
        tresure[i].isRare = 1;
    for (i = 0; i < allBoxNum; i++)
        tresureUse[i] = 1;
    KONum = PlCtrl.get_KONum();
    KOExp = PlCtrl.get_ExpEnemy();
    isSpecial = PlCtrl.get_SpecialFlag();
    if (isSpecial)
        specialExp = rr_SpcialBonusData[Game.selectRoom];
    else
        specialExp = 0;
    eventExp = PlCtrl.get_ExpEvent();
    friendNum = EmCtrl.friendNaviNum;
    friendExp = friendNum * EXP_FRIEND;
    expSmallNum = 0;
    expLargeNum = 0;
    SetupTresure();
    tresureExp = expSmallNum * EXP_SMALL + expLargeNum * EXP_LARGE;
    score = KOExp + eventExp + specialExp + friendExp + tresureExp;
    for (i = 0; i < PLUS_ITEM_MAX; i++)
        equipExp[i].flag = PlCtrl.equip[i].priceFlag;
    isItemSet = CheckSPIetmCombination();
    if (isItemSet) {
        for (i = 0; i < PLUS_ITEM_MAX; i++)
            equipExp[i].exp = 0;
        equipExp[1].exp = EXP_ITEM_SET; /* only shown: a slip, it is not added to score */
    } else {
        for (i = 0; i < PLUS_ITEM_MAX; i++) {
            if (equipExp[i].flag && SELECT_PLAYER.item[i] != ITEM_NONE) {
                equipExp[i].exp = PlCtrl.equip[i].price;
                score += equipExp[i].exp;
            } else {
                equipExp[i].exp = 0;
            }
        }
    }
    scoreRate = ScoreMultiData[Game.GetRealDifficulty()];
    addExp = score * scoreRate;
    countRest = addExp;
}

/* Whether the player has equipped the three pieces of the lottery ticket. A slip: these are their numbers in a battle (convert_item_no),
   but SELECT_PLAYER.item has the numbers of the menus. There the pieces are 53 to 55, and 67 to 69 are three unrelated items. */
int cRoomResult::CheckSPIetmCombination()
{
    u8 item[PLUS_ITEM_MAX] = { 67, 68, 69 };
    s16 i;
    s16 j;

    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        for (j = 0; j < PLUS_ITEM_MAX; j++) {
            if (item[i] == SELECT_PLAYER.item[j]) {
                item[i] = 0;
                break;
            }
        }
    }
    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        if (item[i] != 0)
            return 0;
    }
    return 1;
}

/* Draws the contents of the boxes: the tables depend on the difficulty and the earlier battles of the war, or on the lot. */
void cRoomResult::SetupTresure()
{
    u8 row;
    s16 i;
    u8 difficulty;
    u8 battles = SELECT_PLAYER.battleCounter[Game.mode];

    if (battles > 5)
        battles = 5;
    difficulty = SELECT_PLAYER.difficulty[Game.mode];
    if (difficulty == DIFFICULTY_EXTRA)
        row = TresureType02Data[0][Game.omikujiType][battles];
    else
        row = TresureType01Data[0][difficulty][battles];
    for (i = 0; i < boxNum; i++)
        SetupTresureDetail(0, i, row);
    difficulty = SELECT_PLAYER.difficulty[Game.mode];
    if (difficulty == DIFFICULTY_EXTRA)
        row = TresureType02Data[1][Game.omikujiType][battles];
    else
        row = TresureType01Data[1][difficulty][battles];
    for (; i < boxNum + rareBoxNum; i++)
        SetupTresureDetail(1, i, row);
}

/* Draws the content of the box no; row: of the tables with the chances */
void cRoomResult::SetupTresureDetail(u8 isRare, u8 no, u8 row)
{
    int rnd;
    u8 level;
    int range;
    int add;
    s16 i;
    u16 num;

    switch (DecideTresureType00(TresureDataTypeData[Game.selectRoom], isRare)) {
    case FIND_WEAPON:
        for (i = 0; i < 5; i++) {
            rnd = Rnd(); /* a new number for each row: the last weapons come less often than the table says */
            if ((u16)rnd < TresureWEAPONData[row][i][TRESURE_RATE]) {
                u8 min = TresureWEAPONData[row][i][TRESURE_LEVEL_MIN];
                u8 max = TresureWEAPONData[row][i][TRESURE_LEVEL_MAX];

                range = (u8)(max - min);
                add = rnd % (range + 1);
                level = min + add;
                if (level >= WEAPON_LEVEL_HIGH && TresureWEAPONData[row][i][TRESURE_IS_HIGH_RARE] == 1) {
                    rnd = Rnd();
                    if (rnd & 1) {
                        min = TresureWEAPONData[row][i][TRESURE_LEVEL_MIN];
                        max = WEAPON_LEVEL_HIGH - 1;

                        range = (u8)(max - min);
                        add = rnd % (range + 1);
                        level = min + add;
                    }
                }
                tresure[no].kind = TRESURE_WEAPON;
                tresure[no].no = TresureWEAPONData[row][i][TRESURE_NO];
                tresure[no].level = level;
                return;
            }
        }
        break;
    case FIND_ITEM:
        rnd = Rnd();
        for (i = 0; i < 7; i++) {
            if ((u16)rnd < TresureITEMData[row][i][TRESURE_RATE]) {
                rnd = Rnd();
                if (TresureITEMData[row][i][TRESURE_NO] < VALUABLE_ITEM) {
                    u8 max = TresureITEMData[row][i][TRESURE_LEVEL_MAX];
                    u8 min = TresureITEMData[row][i][TRESURE_LEVEL_MIN];

                    range = (u8)(max - min);
                    add = rnd % (range + 1);
                    level = min + add;
                    tresure[no].kind = TRESURE_ITEM;
                    tresure[no].no = TresureITEMData[row][i][TRESURE_NO];
                    tresure[no].level = level;
                    return;
                }

                /* from VALUABLE_ITEM on it is a row of items: the first of three picks that is unlocked, else the start of the row */
                u16 kind = TresureITEMData[row][i][TRESURE_NO];

                kind -= VALUABLE_ITEM;
                for (i = 0; i < 80; i++) { /* a row has only 30, its end comes earlier */
                    if (ValuableTresureITEMData[kind][i][VALUABLE_NO] == ITEM_NONE) {
                        num = i;
                        break;
                    }
                }

                s16 j = 0;

                while (1) {
                    u16 pick = (int)Rnd() % num;

                    tresure[no].kind = TRESURE_ITEM;
                    tresure[no].no = ValuableTresureITEMData[kind][pick][VALUABLE_NO];
                    tresure[no].level = 1;
                    if (CheckITEMUnlock(ValuableTresureITEMData[kind][pick][VALUABLE_UNLOCK]))
                        return;
                    j++;
                    if (j >= 3) {
                        tresure[no].no = ValuableTresureITEMData[kind][0][VALUABLE_NO];
                        return;
                    }
                }
            }
        }
        break;
    case FIND_EXP_SMALL:
        tresure[no].kind = TRESURE_EXP;
        tresure[no].no = ITEM_EXP_SMALL;
        tresure[no].level = 1;
        expSmallNum++;
        tresureState[no] = TRESURE_IS_EXP;
        break;
    case FIND_EXP_LARGE:
        tresure[no].kind = TRESURE_EXP;
        tresure[no].no = ITEM_EXP_LARGE;
        tresure[no].level = 1;
        expLargeNum++;
        tresureState[no] = TRESURE_IS_EXP;
        break;
    }
}

/* Whether this item can be found already. kind: which stories must have been finished for it */
int cRoomResult::CheckITEMUnlock(u8 kind)
{
    s16 num;
    s16 i;

    switch (kind) {
    case 1:
    case 2:
    case 3: /* with five characters */
        num = 0;
        for (i = 0; i < PLAYER_MAX; i++) {
            if (Game.CheckEndingData(i, ENDING_ANY) == 1)
                num++;
        }
        if (num > 4)
            return 1;
        return 0;
    case 4:
    case 5:
    case 6: /* with eight */
        num = 0;
        for (i = 0; i < PLAYER_MAX; i++) {
            if (Game.CheckEndingData(i, ENDING_ANY) == 1)
                num++;
        }
        if (num > 7)
            return 1;
        return 0;
    case 7:
    case 8:
    case 9: /* with twelve */
        num = 0;
        for (i = 0; i < PLAYER_MAX; i++) {
            if (Game.CheckEndingData(i, ENDING_ANY) == 1)
                num++;
        }
        if (num > 11)
            return 1;
        return 0;
    case 10: /* with Nobunaga; the next ones each with one other character */
        return Game.CheckEndingData(LORD_NOBUNAGA, ENDING_ANY) == 1;
    case 11:
        return Game.CheckEndingData(LORD_YUKIMURA, ENDING_ANY) == 1;
    case 12:
        return Game.CheckEndingData(LORD_ITSUKI, ENDING_ANY) == 1;
    case 13:
    case 14:
        return Game.CheckEndingData(LORD_MITSUHIDE, ENDING_ANY) == 1;
    case 15:
        return Game.CheckEndingData(LORD_TADAKATSU, ENDING_ANY) == 1;
    case 0:
    default:
        return 1;
    }
}

/* What kind of content a box has: FIND; kind: of the stage */
int cRoomResult::DecideTresureType00(u16 kind, u8 isRare)
{
    u16 rnd = Rnd();

    for (s16 i = 0; i < 4; i++) { /* a row has only three values; what is read after them changes nothing */
        if (rnd < TresureType00Data[kind][isRare][i])
            return (u8)i;
    }
    return FIND_EXP_LARGE;
}

/* Gives the player the contents of the boxes and sets how each one compares with what he had. */
void cRoomResult::SetupItemStatus()
{
    u8 itemBox[ITEM_MAX];         /* the box with the best one of this battle, for each item */
    u8 weaponBox[PL_WEAPON_MAX];
    s16 i;
    u8 no;

    memset(itemBox, 0xFF, sizeof(itemBox));
    memset(weaponBox, 0xFF, sizeof(weaponBox));
    for (i = 0; i < ITEM_MAX; i++)
        oldItemLevel[i] = Game.data.itemLevel[i];
    for (i = 0; i < PL_WEAPON_MAX; i++)
        oldWeaponLevel[i] = SELECT_PLAYER.weaponLevel[i];
    for (i = 0; i < allBoxNum; i++) {
        no = tresure[i].no;
        switch (tresure[i].kind) {
        case TRESURE_ITEM:
            if (Game.data.itemLevel[no] != 0) {
                if (Game.data.itemLevel[no] < tresure[i].level) {
                    if (oldItemLevel[no] != 0)
                        tresureState[i] = TRESURE_LEVEL_UP;
                    else
                        tresureState[i] = TRESURE_NEW;
                    if (itemBox[no] != 0xFF)
                        tresureState[itemBox[no]] = TRESURE_LOWER;
                    itemBox[no] = i;
                    Game.data.itemLevel[no] = tresure[i].level;
                } else if (Game.data.itemLevel[no] > tresure[i].level) {
                    tresureState[i] = TRESURE_LOWER;
                } else if (Game.data.itemLevel[no] == tresure[i].level) {
                    tresureState[i] = TRESURE_SAME;
                }
            } else {
                Game.data.itemLevel[no] = tresure[i].level;
                tresureState[i] = TRESURE_NEW;
                Game.itemNew[no] = 1;
                if (itemBox[no] != 0xFF)
                    tresureState[itemBox[no]] = TRESURE_LOWER;
                itemBox[no] = i;
                Game.data.itemLevel[no] = tresure[i].level;
            }
            break;
        case TRESURE_WEAPON:
            if (SELECT_PLAYER.weaponLevel[no] != 0) {
                if (SELECT_PLAYER.weaponLevel[no] < tresure[i].level) {
                    if (oldWeaponLevel[no] != 0)
                        tresureState[i] = TRESURE_LEVEL_UP;
                    else
                        tresureState[i] = TRESURE_NEW;
                    if (weaponBox[no] != 0xFF)
                        tresureState[weaponBox[no]] = TRESURE_LOWER;
                    weaponBox[no] = i;
                    SELECT_PLAYER.weaponLevel[no] = tresure[i].level;
                } else if (SELECT_PLAYER.weaponLevel[no] > tresure[i].level) {
                    tresureState[i] = TRESURE_LOWER;
                } else if (SELECT_PLAYER.weaponLevel[no] == tresure[i].level) {
                    tresureState[i] = TRESURE_SAME;
                }
            } else {
                SELECT_PLAYER.weaponLevel[no] = tresure[i].level;
                tresureState[i] = TRESURE_NEW;
                Game.itemNew[no] = 1; /* a slip: weaponNew */
                if (weaponBox[no] != 0xFF)
                    tresureState[weaponBox[no]] = TRESURE_LOWER;
                weaponBox[no] = i;
                SELECT_PLAYER.weaponLevel[no] = tresure[i].level;
            }
            break;
        case TRESURE_EXP:
            break;
        }
    }
}

/* Moves the cursor to the next box that exists; 1 = it has moved */
int cRoomResult::move_item_cursor()
{
    int button = PickupPadData();
    int old;
    s16 line;
    s16 i;

    if (button == 0)
        return 0;
    old = cursor[0];
    line = old / TRESURE_LINE;
    switch (button) {
    case SCE_PADLup:
        for (i = 0; i < 5; i++) {
            cursor[0] -= TRESURE_LINE;
            if (cursor[0] < 0)
                cursor[0] += TRESURE_MAX;
            if (tresureUse[cursor[0]])
                break;
        }
        break;
    case SCE_PADLdown:
        for (i = 0; i < 5; i++) {
            cursor[0] += TRESURE_LINE;
            if (cursor[0] >= TRESURE_MAX)
                cursor[0] -= TRESURE_MAX;
            if (tresureUse[cursor[0]])
                break;
        }
        break;
    case SCE_PADLleft:
        for (i = 0; i < 6; i++) {
            cursor[0]--;
            if (cursor[0] < TC_side_L_data[line])
                cursor[0] += TRESURE_LINE;
            if (tresureUse[cursor[0]])
                break;
        }
        break;
    case SCE_PADLright:
        for (i = 0; i < 6; i++) {
            cursor[0]++;
            if (cursor[0] > TC_side_R_data[line])
                cursor[0] -= TRESURE_LINE;
            if (tresureUse[cursor[0]])
                break;
        }
        break;
    default:
        return 0;
    }
    return old != cursor[0];
}

/* Fades the whole screen in at the start; at the end fades it to black, together with the music. */
void cRoomResult::BlackOut()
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
            blackOut.step = SSBlackOut::STEP_END;
            blackOut.state = SSBlackOut::STATE_END;
        }
        break;
    case SSBlackOut::STEP_END:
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

/* correct: EFFECT_POS_... */
void cRoomResult::SetupEffect(SSWk *wk, u32 no, s8 priority, u8 correct)
{
    VEC pos;

    if (correct == EFFECT_POS_BAR) {
        pos[0] = 246.0f;
        pos[1] = 400.0f;
        pos[2] = 0.0f;
        pos[3] = 0.0f;
    } else {
        pos[0] = wk->pos.x + rr_eff_correct_data[correct][0];
        pos[1] = wk->pos.y + rr_eff_correct_data[correct][1];
        pos[2] = 0.0f;
        pos[3] = 0.0f;
    }
    playEffectID(no, pos, priority, 0);
}

/* Changes the size by one step. Returns 0 when both sides have reached their target. */
int cRoomResult::move_widthXY(SSWk *wk)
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

/* The equipped weapon gets the level of the best one found. */
void cRoomResult::CheckWeaponLV()
{
    SELECT_PLAYER.wepLevel = SELECT_PLAYER.weaponLevel[SELECT_PLAYER.wepNo];
}

/* Never called: it would replace the numbers of the equipped items by their levels. */
void cRoomResult::CheckItemLV()
{
    for (s16 i = 0; i < PLUS_ITEM_MAX; i++) {
        if (SELECT_PLAYER.item[i] != ITEM_NONE)
            SELECT_PLAYER.item[i] = Game.data.itemLevel[SELECT_PLAYER.item[i]];
    }
}

/* In a war: the territories of the defeated lord go to the player, unless Game.countryStays is set, and the battle is recorded.
   In the free mode: keeps the level and the experience of the character. */
void cRoomResult::UpdateClearData()
{
    s16 i;
    int bit;

    switch (Game.gameMode) {
    case cGame::GAME_MODE_STORY:
        SELECT_PLAYER.countryFlag = SELECT_PLAYER.general[SELECT_PLAYER.lastLord[Game.mode]].countryFlag;
        if (Game.countryStays == 0) {
            if (CheckTAKEDA() == 1) {
                SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag |= takenCountry;
                SELECT_PLAYER.general[SELECT_PLAYER.lastLord[Game.mode]].countryFlag = restCountry;
            } else {
                SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag |= SELECT_PLAYER.general[SELECT_PLAYER.lastLord[Game.mode]].countryFlag;
                SELECT_PLAYER.general[SELECT_PLAYER.lastLord[Game.mode]].isAlive = 0;
                SELECT_PLAYER.general[SELECT_PLAYER.lastLord[Game.mode]].countryFlag = 0;
            }
        }
        SELECT_PLAYER.countryNum = 0;
        bit = 1;
        for (i = 0; i < COUNTRY_MAX; i++) {
            if (SELECT_PLAYER.general[Game.selectPlayerNo].countryFlag & bit) {
                SELECT_PLAYER.country[i].owner = Game.selectPlayerNo;
                SELECT_PLAYER.country[i].field_0x02 = 0xFF;
                SELECT_PLAYER.countryNum++;
            }
            bit <<= 1;
        }
        SELECT_PLAYER.defeatedLordFlag |= 1 << SELECT_PLAYER.lastLord[Game.mode];
        SELECT_PLAYER.battle[SELECT_PLAYER.battleNum[Game.mode]].KONum = KONum;
        SELECT_PLAYER.battle[SELECT_PLAYER.battleNum[Game.mode]].no = Game.selectRoom;
        SELECT_PLAYER.battle[SELECT_PLAYER.battleNum[Game.mode]].frame = Game.battleFrame;
        SELECT_PLAYER.battleNum[Game.mode]++;
        break;
    case cGame::GAME_MODE_FREE:
        Game.freeLevel[Game.selectPlayerNo] = SELECT_PLAYER.level;
        Game.freeExp[Game.selectPlayerNo] = SELECT_PLAYER.exp + addExp;
        break;
    }
}

/* not used */
VEC RR_stock_cursor_col;
int keep_index;
