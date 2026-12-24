#include "cStageSelect.h"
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
#include "cPlCtrl.h"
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
#include "include_asm.h"

INCLUDE_ASM(__12cStageSelect);

INCLUDE_ASM(_$_12cStageSelect);

INCLUDE_ASM(execute__12cStageSelect);

INCLUDE_ASM(FireProcessing__12cStageSelect);

INCLUDE_ASM(AuraProcessing__12cStageSelect);

INCLUDE_ASM(SetupAuraEffect__12cStageSelectUiUsSc);

INCLUDE_ASM(ConquestProcessing__12cStageSelect);

INCLUDE_ASM(SelectProcessing__12cStageSelect);

INCLUDE_ASM(DecideProcessing__12cStageSelect);

INCLUDE_ASM(init__12cStageSelect);

void cStageSelect::main()
{
    commonMove();
    move();
}

INCLUDE_ASM(after_result_main__12cStageSelect);

INCLUDE_ASM(after_defence_main__12cStageSelect);

INCLUDE_ASM(defence_main__12cStageSelect);

INCLUDE_ASM(SetupFireEffect__12cStageSelectUiUsSc);

INCLUDE_ASM(honnouji_main__12cStageSelect);

INCLUDE_ASM(cpu_battle_main__12cStageSelect);

INCLUDE_ASM(before_main__12cStageSelect);

INCLUDE_ASM(move__12cStageSelect);

void cStageSelect::LetterAlphaTransaction()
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

INCLUDE_ASM(exit__12cStageSelect);

INCLUDE_ASM(CheckEscapeMODE__12cStageSelect);

INCLUDE_ASM(release__12cStageSelect);

INCLUDE_ASM(SetupOmikujiType__12cStageSelect);

INCLUDE_ASM(setup_Muhon__12cStageSelectUc);

INCLUDE_ASM(research_force_number__12cStageSelect);

INCLUDE_ASM(CheckODATroops__12cStageSelectUs);

INCLUDE_ASM(CheckODATroops2__12cStageSelectUcUc);

INCLUDE_ASM(CheckODATroops3__12cStageSelectUs);

INCLUDE_ASM(research_next_country__12cStageSelectUcUc);

INCLUDE_ASM(research_battle_country__12cStageSelectUcUiUc);

INCLUDE_ASM(setup_CPU_battle__12cStageSelect);

INCLUDE_ASM(setup_WinLose_country_list__12cStageSelect);

INCLUDE_ASM(check_worthy_CPU__12cStageSelectUcs);

INCLUDE_ASM(move_ss_work__12cStageSelect);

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

INCLUDE_ASM(ss_w_SetTex__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type00__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type01__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type02__12cStageSelectP4SSWk);

INCLUDE_ASM(FlashColorProcessing__12cStageSelect);

INCLUDE_ASM(setup_MAP_flash_color__12cStageSelectP4SSWkUc);

INCLUDE_ASM(setup_MAP_color__12cStageSelectP4SSWkUcUsRA3_f);

INCLUDE_ASM(ss_w_prog_type03__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type04__12cStageSelectP4SSWk);

void cStageSelect::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

INCLUDE_ASM(ss_w_prog_type05__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type06__12cStageSelectP4SSWk);

INCLUDE_ASM(SelectSHINGENStage__12cStageSelect);

INCLUDE_ASM(SetupStagePanelNextPos__12cStageSelectP4SSWk);

void cStageSelect::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

INCLUDE_ASM(setup_DISP_OFF_type_06__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type07__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type08__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type09__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type10__12cStageSelectP4SSWk);

void cStageSelect::ss_w_prog_type11(SSWk *)
{
    VEC xywh; /* not used */
}

INCLUDE_ASM(ss_w_prog_type50__12cStageSelectP4SSWk);

INCLUDE_ASM(ss_w_prog_type51__12cStageSelectP4SSWk);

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

INCLUDE_ASM(ss_auto_repeat__12cStageSelect);

INCLUDE_ASM(select_EM__12cStageSelect);

INCLUDE_ASM(SetupStageName__12cStageSelect);

INCLUDE_ASM(Setup_SpecialCombination__12cStageSelect);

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

INCLUDE_ASM(judge_CPU_battle__12cStageSelect);

INCLUDE_ASM(ControlAsyncLoad__12cStageSelect);

INCLUDE_ASM(BG_Control__12cStageSelect);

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

void cStageSelect::SetupMoveBG(u8)
{
}

void cStageSelect::BlackOut()
{
    enum
    {
        ALPHA_MAX = 127,
        MUSIC_FADE_TIME = 40,
        MUSIC_TIME = 45
    };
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
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, MUSIC_FADE_TIME, -1.0f);
                blackOut.musicTimer = MUSIC_TIME;
            }
            if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) != cADX::CHANNEL_NONE) {
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_EVENT), cADX::FADE_OUT, MUSIC_FADE_TIME, -1.0f);
                blackOut.musicTimer = MUSIC_TIME;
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

INCLUDE_ASM(SetupNextBattleCountry__12cStageSelect);

INCLUDE_ASM(CheckSameLord__12cStageSelectss);

INCLUDE_ASM(SetupNextEMList__12cStageSelect);

INCLUDE_ASM(Warning_SE__12cStageSelect);

INCLUDE_ASM(BackupCPUbattleControlStatus__12cStageSelect);

INCLUDE_ASM(BackLastControlStatus__12cStageSelect);

INCLUDE_ASM(PushBackControlStatus__12cStageSelect);
