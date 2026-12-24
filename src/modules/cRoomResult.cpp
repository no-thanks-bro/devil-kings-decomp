/* What a battle has brought: the score, the treasures and the experience. */
#include "cRoomResult.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cSndSE.h"
#include "global.h"
#include "include_asm.h"

/* Numbers of sounds */
enum
{
    SE_LETTER = 12
};

extern SSPolyData room_result_poly_data[];

cRoomResult::cRoomResult() : step(STEP_INIT)
{
}

cRoomResult::~cRoomResult()
{
}

INCLUDE_ASM(execute__11cRoomResult);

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

INCLUDE_ASM(release__11cRoomResult);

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

INCLUDE_ASM(ss_w_prog_type03__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type04__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type05__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type06__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type07__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type08__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type09__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type10__11cRoomResultP4SSWk);

INCLUDE_ASM(Setup_ItemUV__11cRoomResultUsUc);

INCLUDE_ASM(ss_w_prog_type11__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type49__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type50__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type51__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_w_prog_type52__11cRoomResultP4SSWk);

INCLUDE_ASM(move_XY__11cRoomResultP4SSWk);

INCLUDE_ASM(ss_auto_repeat__11cRoomResult);

INCLUDE_ASM(Substitution_Tex__11cRoomResultUcUiUi);

INCLUDE_ASM(SetupDark__11cRoomResultP4SSWkf);

INCLUDE_ASM(PickupPadData__11cRoomResult);

INCLUDE_ASM(BG_Control__11cRoomResult);

INCLUDE_ASM(BGmove_XY__11cRoomResultP4BGWk);

INCLUDE_ASM(SetupMoveBG__11cRoomResultUc);

INCLUDE_ASM(Setup_ScoreContents__11cRoomResult);

INCLUDE_ASM(CheckSPIetmCombination__11cRoomResult);

INCLUDE_ASM(SetupTresure__11cRoomResult);

INCLUDE_ASM(SetupTresureDetail__11cRoomResultUcUcUc);

INCLUDE_ASM(CheckITEMUnlock__11cRoomResultUc);

INCLUDE_ASM(DecideTresureType00__11cRoomResultUsUc);

INCLUDE_ASM(SetupItemStatus__11cRoomResult);

INCLUDE_ASM(move_item_cursor__11cRoomResult);

INCLUDE_ASM(BlackOut__11cRoomResult);

INCLUDE_ASM(SetupEffect__11cRoomResultP4SSWkUiScUc);

INCLUDE_ASM(move_widthXY__11cRoomResultP4SSWk);

INCLUDE_ASM(CheckWeaponLV__11cRoomResult);

INCLUDE_ASM(CheckItemLV__11cRoomResult);

INCLUDE_ASM(UpdateClearData__11cRoomResult);
