/* ss_w_prog_type04__11cRoomResultP4SSWk, first draft, 82.87%: ours 327, original 325  [calls] +SetupDark__11cRoomResultP4SSWkf.
   Next: one call of SetupDark too many: the items and the weapons share it in the game. Diff not looked at yet. */
/* A box; when it opens, what is in it takes its place. */
void cRoomResult::ss_w_prog_type04(SSWk *wk)
{
    VEC uv;
    f32 w, h;

    switch (wk->step) {
    case 0:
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
    case 1:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->step = 2;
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
                    SetupEffect(wk, EFFECT_BOX_OPEN, 2, 0);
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
                    case TRESURE_EXP:
                        work[WORK_BOX_ITEM + wk->kind].request = 1;
                        work[WORK_BOX_ITEM + wk->kind].arg = tresure[wk->kind].no;
                        work[WORK_BOX_ITEM + wk->kind].action = SS_ITEM_SET;
                        work[WORK_BOX_ITEM + wk->kind].timer = 0;
                        break;
                    case TRESURE_WEAPON:
                        work[WORK_BOX_WEAPON + wk->kind].request = 1;
                        work[WORK_BOX_WEAPON + wk->kind].arg = tresure[wk->kind].no;
                        work[WORK_BOX_WEAPON + wk->kind].action = SS_WEAPON_SET;
                        work[WORK_BOX_WEAPON + wk->kind].timer = 0;
                        if (tresureState[wk->kind] == TRESURE_LOWER || tresureState[wk->kind] == TRESURE_SAME)
                            SetupDark(&work[WORK_BOX_WEAPON + wk->kind], 0.5f);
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
    case 2:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            FadeOut_Alpha(wk, wk->alpha);
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= 0.0f) {
                wk->step = 0;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
        }
        break;
    }
}
