/* What a battle has brought: the score, the treasures and the experience. */
#include "cRoomResult.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdStrManager.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cPlCtrl.h"
#include "cVram.h"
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
#include "sub_draw.h"
#include "include_asm.h"

/* Numbers of files, sounds, effects and texts */
enum
{
    FILE_RESULT_ID = 0x12B,
    TEX_NUMBER = 0x21,
    TEX_OMIKUJI = 0x162,
    TEX_PLAYER = 0x1EA, /* one for each character */
    TEX_NO_LOAD = 0x24D,
    TEX_STAGE = 0x26C,  /* and for each stage */
    FILE_MSG = 0x4BE,
    FILE_MSG_REPLACE = 0x4BF,
    FILE_MSG_FONT = 0x4C0,
    FILE_MSG_ASCII = 0x4C1,
    FILE_MSG_TEX = 0x4C2,
    STREAM_RESULT = 2,
    STREAM_VOICE = 0x35,
    SE_CURSOR = 0,
    SE_NEXT = 4,
    SE_LETTER = 12,
    SE_COUNT = 14,
    SE_WINDOW = 16,
    SE_PAGE = 18,
    SE_SCORE = 28,
    SE_BOX_OPEN = 42,
    SE_LEVEL = 46,
    EFFECT_BOX_OPEN = 0x107,
    EFFECT_405 = 0x405,
    EFFECT_NEW = 0x494,
    EFFECT_LEVEL_UP = 0x495,
    EFFECT_LEVEL = 0x4A5,
    MSG_DIFFICULTY = 20,
    MSG_ITEM_SET = 30,
    MSG_WINDOW_HELP = 40,
    MSG_ITEM = 100,
    MSG_WEAPON = 200, /* six for each character */
    MSG_STAGE = 300,
    MSG_ITEM_NAME = 400,
    MSG_STAGE_SPECIAL = 500,
    MSG_SKILL = 600,  /* eight for each character */
    MSG_LIFE_UP = 750,
    MSG_COMBO_UP = 751,
    MSG_SAVE = 760,
    MSG_NONE = 0xFFFF
};

enum
{
    EXIT_END = 99,            /* exitStep */
    LORD_TAKEDA = 5,          /* a place in PLAYER_STATUS::general */
    LORD_NONE = 0xFF,
    COUNTRY_PART_1 = 0x5F,    /* the two parts of his countries */
    COUNTRY_PART_2 = 0x7FA0,
    EXTRA_COUNTRY = 1 << 9,
    OMIKUJI_NONE = 6,         /* cGame::omikujiType */
    ITEM_NONE = 0xFF,
    ITEM_EXP_SMALL = 80,      /* no items: experience */
    ITEM_EXP_LARGE = 81,
    VALUABLE_ITEM = 80        /* from here on: a row of ValuableTresureITEMData */
};

/* The arrow buttons */
enum
{
    PAD_ARROWS = SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft
};

/* A figure more from value on. */
struct FIGURE_DATA
{
    u32 value;
    int figures;
};

/* What can be in a box, for one of the chances. */
struct TRESURE_WEAPON_DATA
{
    u16 rate;       /* 0x0: up to this number of 0 to 0xFFFF */
    u16 no;         /* 0x2 */
    u16 levelMin;   /* 0x4 */
    u16 levelMax;   /* 0x6 */
    u16 isHighRare; /* 0x8: a level of 80 and more comes only half as often */
};
struct TRESURE_ITEM_DATA
{
    u16 rate;     /* 0x0 */
    u16 no;       /* 0x2 */
    u16 levelMin; /* 0x4 */
    u16 levelMax; /* 0x6 */
};
struct VALUABLE_ITEM_DATA
{
    u16 no;     /* 0x0 */
    u16 unlock; /* 0x2: see CheckITEMUnlock() */
};

extern SSPolyData room_result_poly_data[];
extern u32 OmikujiTexData[6];
extern SSLetterData rr_msg_pos_data[];
extern FIGURE_DATA FigureSearchData[9];
extern u8 WS_type07_TechUVConvertData[PLAYER_MAX][6];
extern SSUVData rr_uv_anime_data[][4];
extern u8 RR_UVanimeMaxData[];
extern int rr_SpcialBonusData[];
extern f32 ScoreMultiData[];
extern u8 TresureType01Data[2][3][6];
extern u8 TresureType02Data[2][7][6];
extern u16 TresureType00Data[][2][3];
extern u16 TresureDataTypeData[];
extern TRESURE_WEAPON_DATA TresureWEAPONData[][6];
extern TRESURE_ITEM_DATA TresureITEMData[][7];
extern VALUABLE_ITEM_DATA ValuableTresureITEMData[][30];
extern s16 TC_side_L_data[5];
extern s16 TC_side_R_data[5];
extern SSMoveData rr_type03_speed_data[];
extern SSMoveData rr_BG_speed_data[];
extern SSLetterData rr_letter_pos_data[];
extern SSNumberData rr_numerical_pos_data[];
extern f32 rr_letter_color_data[][4];
extern SSBarData RR_BarData[];
extern u32 rr_ItemTexData[];
extern u8 RR_type07_FaceUVData[PLAYER_MAX][2];
extern u8 RR_type07_TechUVData[7][2];
extern u8 RR_type10_ItemUVData[4][2];
extern u8 RR_type10_WeaponUVData[][2];
extern s16 RR_MoveBGTimeData[2][9];
extern f32 rr_eff_correct_data[][2];
extern f32 RR_type05_data[4][8];
extern ShakeParam RR_ShakeData[2];
extern u32 WeaponAttrData[PLAYER_MAX][PL_WEAPON_MAX];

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
    pad = pad;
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

INCLUDE_ASM(init__11cRoomResult);

INCLUDE_ASM(CheckTAKEDA__11cRoomResult);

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

INCLUDE_ASM(move__11cRoomResult);

INCLUDE_ASM(score_move__11cRoomResult);

void cRoomResult::LetterAlphaTransaction()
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

INCLUDE_ASM(Correct_TotalScorePos__11cRoomResult);

int cRoomResult::SearchTargetLevel()
{
    for (u8 level = Game.data.player[Game.selectPlayerNo].level; level < PL_LEVEL_MAX; level++) {
        if (Game.levelData[Game.selectPlayerNo][level].exp > Game.data.player[Game.selectPlayerNo].exp + addExp)
            return level;
    }
    return PL_LEVEL_MAX - 1;
}

/* The length of the bar for exp, from the last level to the next one. */
f32 cRoomResult::Setup1stExpBar(u32 exp, u8 level)
{
    f32 value[2]; /* the whole bar, its part */

    if (level >= PL_LEVEL_MAX - 1)
        return 280.0f;
    if (exp == Game.levelData[Game.selectPlayerNo][level].exp)
        return 0.0f;
    if (level == 0) {
        value[1] = exp;
        value[0] = Game.levelData[Game.selectPlayerNo][level].exp;
        expBarScale = 280.0f / value[0];
        return expBarScale * value[1];
    }
    value[1] = exp - Game.levelData[Game.selectPlayerNo][level - 1].exp;
    expBarScale = 280.0f / (Game.levelData[Game.selectPlayerNo][level].exp - Game.levelData[Game.selectPlayerNo][level - 1].exp);
    value[0] = expBarScale * value[1];
    if (value[0] >= 280.0f)
        value[0] = 280.0f;
    return value[0];
}

void cRoomResult::Setup_Cursor_Pos(u8 no, f32 x, f32 y)
{
    VEC xywh;
    SSWk *wk = &work[no];

    ss_w_get_XYWH(wk, xywh);
    xywh[0] = x;
    xywh[1] = y;
    ss_w_set_XYWH(wk, xywh);
}

INCLUDE_ASM(exit__11cRoomResult);

INCLUDE_ASM(CheckMissionAccomplishment__11cRoomResult);

INCLUDE_ASM(CheckExtraStage__11cRoomResultUs);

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
        Game.data.player[Game.selectPlayerNo].warNum[Game.mode]++;
        /* fall through */
    case 1:
        if (blackOut.state == SSBlackOut::STATE_END) {
            exitStep = EXIT_END;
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
            for (i = 0; i < 25; i++) {
                work[WORK_ITEM_LEVEL + i].request = 1;
                work[WORK_ITEM_LEVEL + i].action = SS_RELEASE;
            }
            msgManager.release();
            commonRelease();
        }
        break;
    case EXIT_END:
        break;
    default:
        move_ss_work();
        break;
    }
}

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

/* A picture that is there from the start. */
void cRoomResult::ss_w_prog_type00(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        if (--wk->timer < 0) {
            wk->action = SS_OFF;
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
void cRoomResult::ss_w_prog_type01(SSWk *wk)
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

void cRoomResult::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

INCLUDE_ASM(ss_w_prog_type02__11cRoomResultP4SSWk);

/* A picture that moves to its place. */
void cRoomResult::ss_w_prog_type03(SSWk *wk)
{
    VEC xywh[2]; /* not used */

    switch (wk->step) {
    case 0:
        if (wk->action != SS_OFF) {
            wk->step = 1;
            wk->disp = 1;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    case 1:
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
    case 2:
        if (move_XY(wk) == 0)
            wk->step++;
        break;
    default:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            wk->action = SS_OFF;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

INCLUDE_ASM(ss_w_prog_type04__11cRoomResultP4SSWk);

/* A picture that gets small and large and shakes. */
void cRoomResult::ss_w_prog_type05(SSWk *wk)
{
    VEC move;
    f32 *data;
    f32 rate;

    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            return;
        wk->step++;
        wk->subStep = 0;
        wk->animeNo = 0;
        wk->animeCount = 0;
        wk->speed = wk->pos; /* the place that it shakes around */
        shakeParam = RR_ShakeData[wk->kind];
        shake[wk->kind].init(&shakeParam, 2);
        break;
    case 1:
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
    case 2:
        if (move_widthXY(wk) == 0) {
            wk->step++;
            wk->subStep = 1;
            wk->timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_SCORE, 0);
        }
        break;
    case 3:
        if (--wk->timer <= 0) {
            wk->timer = 60;
            wk->step++;
        }
        break;
    case 4:
        shake[wk->kind].shake(move, false);
        wk->pos.x = wk->speed.x + move[0];
        wk->pos.y = wk->speed.y + move[1];
        if (--wk->timer <= 0)
            wk->step++;
        break;
    case 5:
        if (wk->action == SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step = 99;
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
        }
        break;
    }
    switch (wk->subStep) {
    case 0:
        break;
    case 1:
        if (move_widthXY(wk) == 0) {
            if (++wk->animeNo >= 4) {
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
                wk->subStep = 99;
            }
        }
        break;
    }
}

/* A weapon of the character; it is dark when he does not have it. */
void cRoomResult::ss_w_prog_type06(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        if (wk->action == SS_ON) {
            if (--wk->timer <= 0) {
                wk->step++;
                if (Game.data.player[Game.selectPlayerNo].weaponLevel[wk->kind] == 0)
                    SetupDark(wk, 0.2f);
            }
        }
        break;
    case 1:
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

/* The face of the character and his skills. */
void cRoomResult::ss_w_prog_type07(SSWk *wk)
{
    VEC uv;
    f32 w, h;
    u8 u, v;
    s8 no;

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
        ss_w_get_UV(wk, uv);
        h = uv[3] - uv[1];
        w = uv[2] - uv[0];
        switch (wk->kind) {
        case 8:
            wk->step = 99;
            no = Game.selectPlayerNo;
            u = RR_type07_FaceUVData[no][0];
            v = RR_type07_FaceUVData[no][1];
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            wk->step = 99;
            if (Game.data.player[Game.selectPlayerNo].field_0x015[wk->kind])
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

INCLUDE_ASM(ss_w_prog_type08__11cRoomResultP4SSWk);

/* The picture of an item that was found. */
void cRoomResult::ss_w_prog_type09(SSWk *wk)
{
    static u32 texNo;
    int no;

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

INCLUDE_ASM(ss_w_prog_type10__11cRoomResultP4SSWk);

/* Gives a part the picture of an item. */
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

/* The mark on the bar beside a list. */
void cRoomResult::ss_w_prog_type11(SSWk *wk)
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
            wk->pos.y = field_0xf3f0 * 2.9264705f + 123.0f;
            wk->pos.x = 546.0f;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* A bar. */
void cRoomResult::ss_w_prog_type49(SSWk *wk)
{
    VEC pos[4];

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
        } else {
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, 0x20, 0,
                                 cMsgManager::LINE_ALL);
        }
        break;
    }
}

INCLUDE_ASM(ss_w_prog_type51__11cRoomResultP4SSWk);

/* A text; 30 to 35 are the elements of the weapons. */
void cRoomResult::ss_w_prog_type52(SSWk *wk)
{
    VEC rgba;
    u8 no;
    SSLetterData *data = &rr_letter_pos_data[wk->kind];

    switch (wk->step) {
    case 0:
        if (wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step++;
                wk->disp = 1;
            }
        }
        break;
    case 1:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
        } else {
            switch (wk->kind) {
            case 30:
            case 31:
            case 32:
            case 33:
            case 34:
            case 35:
                no = wk->kind - 30;
                wk->dataNo = WeaponAttrData[Game.selectPlayerNo][no];
                if (wk->dataNo == 0)
                    return;
                break;
            }
            rgba = rr_letter_color_data[0];
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, 0x20, 0,
                                 cMsgManager::LINE_ALL);
        }
        break;
    }
}

/* Returns 0 when the part is at its place. */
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

/* The buttons of this frame; the arrows, also those of the stick, come again and again while they are held. */
void cRoomResult::ss_auto_repeat()
{
    u16 hold = 0;
    u16 stick = 0;

    pad = Sys.pad[0];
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
        if (Sys.pad[0].leftY > 100) {
            stick = SCE_PADLup;
            hold = SCE_PADLup;
        } else if (Sys.pad[0].leftY < -100) {
            stick = SCE_PADLdown;
            hold = SCE_PADLdown;
        }
        if (Sys.pad[0].leftX > 100) {
            stick = SCE_PADLright;
            hold = SCE_PADLright;
        } else if (Sys.pad[0].leftX < -100) {
            stick = SCE_PADLleft;
            hold = SCE_PADLleft;
        }
        hold |= pad.on & PAD_ARROWS;
        if ((hold & PAD_ARROWS) == 0) {
            padRepeat = pad.trg;
            padRepeatTimer = 0;
            padRepeatStep = 0;
        } else {
            switch (padRepeatStep) {
            case 0:
                padRepeatStep++;
                padRepeatTimer = 40;
                padRepeat = hold;
                break;
            case 1:
                if (--padRepeatTimer <= 0) {
                    padRepeatTimer = 8;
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

/* Loads another texture for a part. */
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

/* rate: 1 = as bright as it is */
void cRoomResult::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* The arrow button that counts. */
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
}

/* The dark of a pause and the moving of the sheets. */
void cRoomResult::BG_Control()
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
                wk->targetX = rr_BG_speed_data[wk->kind].targetX;
                wk->targetY = rr_BG_speed_data[wk->kind].targetY;
                wk->speedX = rr_BG_speed_data[wk->kind].speedX;
                wk->speedY = rr_BG_speed_data[wk->kind].speedY;
                wk->addX = rr_BG_speed_data[wk->kind].addX;
                wk->addY = rr_BG_speed_data[wk->kind].addY;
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

/* Returns 0 when the sheet is at its place. */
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

/* Sheets 5 to 9 move in (0) or out (1). GUESS: which is which */
void cRoomResult::SetupMoveBG(u8 kind)
{
    s16 i;

    switch (kind) {
    case 0:
        for (i = 5; i < 10; i++) {
            bg[i].request = 1;
            bg[i].action = 1;
            bg[i].kind = 2;
            bg[i].timer = RR_MoveBGTimeData[0][i];
        }
        bg[9].kind = 4;
        break;
    case 1:
        for (i = 5; i < 10; i++) {
            bg[i].request = 1;
            bg[i].action = 1;
            bg[i].kind = 3;
            bg[i].timer = RR_MoveBGTimeData[1][i];
        }
        bg[9].kind = 5;
        break;
    }
}

INCLUDE_ASM(Setup_ScoreContents__11cRoomResult);

/* Does he wear the three items that belong together? */
int cRoomResult::CheckSPIetmCombination()
{
    u8 item[PLUS_ITEM_MAX] = { 67, 68, 69 };
    s16 i;
    s16 j;

    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        for (j = 0; j < PLUS_ITEM_MAX; j++) {
            if (item[i] == Game.data.player[Game.selectPlayerNo].item[j]) {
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

INCLUDE_ASM(SetupTresure__11cRoomResult);

INCLUDE_ASM(SetupTresureDetail__11cRoomResultUcUcUc);

INCLUDE_ASM(CheckITEMUnlock__11cRoomResultUc);

int cRoomResult::DecideTresureType00(u16 kind, u8 isRare)
{
    u16 rnd = Rnd();

    for (s16 i = 0; i < 4; i++) {
        if (rnd < TresureType00Data[kind][isRare][i])
            return (u8)i;
    }
    return 3;
}

INCLUDE_ASM(SetupItemStatus__11cRoomResult);

INCLUDE_ASM(move_item_cursor__11cRoomResult);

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
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, 40, -1.0f);
                blackOut.musicTimer = 45;
            }
            if (isAborted) {
                if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) != cADX::CHANNEL_NONE) {
                    Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_EVENT), cADX::FADE_OUT, 40, -1.0f);
                    blackOut.musicTimer = 45;
                }
            }
        } else {
            blackOut.timer = 0;
            blackOut.alpha = 127;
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
                if (blackOut.alpha >= 127) {
                    blackOut.step++;
                    blackOut.timer = 15;
                    blackOut.alpha = 127;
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

/* correct: a row of the table with the distances from the part, 3 = at a place of the screen */
void cRoomResult::SetupEffect(SSWk *wk, u32 no, s8 priority, u8 correct)
{
    VEC pos;

    if (correct == 3) {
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

/* Returns 0 when both sides have their length. */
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

void cRoomResult::CheckWeaponLV()
{
    Game.data.player[Game.selectPlayerNo].wepLevel = Game.data.player[Game.selectPlayerNo].weaponLevel[Game.data.player[Game.selectPlayerNo].wepNo];
}

/* GUESS: the items that he has with him get their new level. */
void cRoomResult::CheckItemLV()
{
    for (s16 i = 0; i < PLUS_ITEM_MAX; i++) {
        if (Game.data.player[Game.selectPlayerNo].item[i] != 0xFF)
            Game.data.player[Game.selectPlayerNo].item[i] = Game.data.itemLevel[Game.data.player[Game.selectPlayerNo].item[i]];
    }
}

INCLUDE_ASM(UpdateClearData__11cRoomResult);
