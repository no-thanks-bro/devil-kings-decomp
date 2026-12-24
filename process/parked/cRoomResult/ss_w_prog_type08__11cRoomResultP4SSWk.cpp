/* ss_w_prog_type08__11cRoomResultP4SSWk, first draft, 85.14%: ours 249, original 242  [flow] +b x3 +bgtz -beql x2 -bnez; 43 blocks, the original 40.
   Next: not like the one of cMissionAccomplishment: a picture that is moved in its texture. The case 1 without action and the end of the cases differ in the jumps. */
/* The mark on a treasure: it is new or has a higher level. It moves, one picture after the other. */
void cRoomResult::ss_w_prog_type08(SSWk *wk)
{
    VEC uv;
    f32 w, h;
    int u, v;
    SSUVData *data;

    if (wk->action == SS_RELEASE) {
        wk->use = 0;
        ss_w_Release(wk->polyKind, wk->polyNo);
        wk->disp = 0;
        ss_w_DrawOff(wk->polyKind, wk->polyNo);
        return;
    }
    switch (wk->step) {
    case 0:
        wk->step = 1;
        wk->subStep = 0;
        /* fall through */
    case 1:
        if (wk->action == SS_OFF)
            return;
        if (wk->subStep == 0 && (pad.trg & (SCE_PADstart | SCE_PADRdown))) {
            wk->subStep = 1;
            wk->timer /= 2;
        }
        if (--wk->timer <= 0) {
            wk->step++;
            wk->disp = 1;
            wk->request = 0;
            wk->uvNo = 0;
            wk->timer = 0;
            switch (wk->kind) {
            case 0:
                SetupEffect(wk, EFFECT_LEVEL_UP, 14, 2);
                break;
            case 1:
                SetupEffect(wk, EFFECT_NEW, 14, 1);
                break;
            }
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        return;
    case 2:
        if (wk->request) {
            switch (wk->action) {
            case SS_FADE_OUT:
                wk->step = 3;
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
    case 3:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->alpha -= wk->alphaSpeed;
            FadeOut_Alpha(wk, wk->alpha);
            if (wk->alpha <= 0.0f) {
                wk->step = 0;
                wk->use = 0;
                ss_w_Release(wk->polyKind, wk->polyNo);
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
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
        case 0:
        case 1:
        case 2:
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
