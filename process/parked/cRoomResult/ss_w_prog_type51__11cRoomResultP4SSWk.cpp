/* ss_w_prog_type51__11cRoomResultP4SSWk, first draft, 69.48%: ours 334, original 344  [referent] +0x164: unnamed data +0x0: table entry ss_w_prog_type51__11cRoomResultP4SSWk+0x180, the original has +0x1A0.
   Next: 10 instructions too few: the order of the cases in front of the common end (cases 0 to 3 and 4 share the end, 4 loads the colour itself). */
/* A number: 0 to 4 and 24 = level of the treasure, 5 to 17 = the parts of the score, 18 to 22 = the sum, 23 = level of the character. */
void cRoomResult::ss_w_prog_type51(SSWk *wk)
{
    VEC rgba;
    int value;
    f32 addX = 0.0f;
    SSNumberData *data = &rr_numerical_pos_data[wk->kind];

    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        switch (wk->kind) {
        case 19:
        case 21:
            wk->number.init(&texManager, TEX_NUMBER, data->polyNum, 12, 16, 2, NULL, NUM_TEX_10);
            break;
        default:
            wk->number.init(&texManager, TEX_NUMBER, data->polyNum, 12, 16, 0, NULL, NUM_TEX_10);
            break;
        }
        /* fall through */
    case 1:
        if (wk->request) {
            switch (wk->action) {
            case SS_OFF:
                wk->step = 0;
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
        case 0:
        case 1:
        case 2:
        case 3:
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            msgManager.drawInt(tresureLevel, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba,
                               data->isRight, data->digits, data->center);
            return;
        case 4:
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            msgManager.drawInt(tresureLevel, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba,
                               data->isRight, data->digits, data->center);
            return;
        case 5:
        case 7:
            value = KONum;
            break;
        case 6:
            value = KOExp;
            break;
        case 8:
            value = eventExp;
            break;
        case 9:
            value = friendNum;
            break;
        case 10:
            value = friendExp;
            break;
        case 11:
            value = specialExp;
            break;
        case 12:
            value = expSmallNum;
            break;
        case 13:
            value = expLargeNum;
            break;
        case 14:
            value = tresureExp;
            break;
        case 15:
        case 16:
        case 17:
            value = equipExp[wk->dataNo].exp;
            break;
        case 18:
        case 20:
            addX = wk->speed.x;
            value = score;
            break;
        case 21:
            addX = wk->speed.x;
            /* fall through */
        case 19:
            rgba = rr_letter_color_data[data->color];
            if (letterFade.isOn)
                rgba[3] = letterFade.alpha;
            wk->number.drawFloat(scoreRate + 0.01f, data->x + addX + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX,
                                 data->scaleY, rgba, 1, data->pri, data->center, 0x20, 0);
            return;
        case 22:
            addX = wk->speed.x;
            openRest = 1;
            value = countAddExp + 0.1f;
            break;
        case 23:
            value = countLevel + 1;
            break;
        case 24:
            value = tresureLevel;
            break;
        }
        rgba = rr_letter_color_data[data->color];
        if (letterFade.isOn)
            rgba[3] = letterFade.alpha;
        wk->number.drawInt(value, data->x + addX + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, data->pri,
                           data->isRight, data->digits, data->center, NULL, 0);
        break;
    }
}
