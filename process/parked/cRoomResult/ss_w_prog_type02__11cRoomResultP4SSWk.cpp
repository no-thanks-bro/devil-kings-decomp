/* ss_w_prog_type02__11cRoomResultP4SSWk, first draft, 94.12%: ours 187, original 184  [flow] +bnel +b -beql x2 -bnez; 39 blocks, the original 39.
   Next: the head is two tests that are nested, `if (wk->request == 1) { if (wk->action == SS_OFF) wk->step = 1; }`, or another order: ours joins them to one test of 8 bytes (`ld`). */
/* A picture that gets bright and dark again and again. */
void cRoomResult::ss_w_prog_type02(SSWk *wk)
{
    if (wk->request == 1 && wk->action == SS_OFF)
        wk->step = 1;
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
            wk->alpha = 127.0f;
            wk->alphaSpeed = 1.5875f;
            wk->alphaMax = 31.75f;
            FadeOut_Alpha(wk, 127.0f);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->step = 3;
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
    case 2:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            if (wk->alpha <= wk->alphaMax) {
                wk->step = 3;
                wk->alpha = wk->alphaMax;
                FadeOut_Alpha(wk, wk->alpha);
                wk->alphaMax = 127.0f;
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
                wk->alphaMax = 31.75f;
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    }
}
