/* 78.3%, 166 instructions, 164 in the game. msgNo has to live in $a2 and data in $t1, wk in $t0, the kind in $t2.
   Case 0 made in two statements was the step from 53%; the order data, msgNo is right. Excluded: msgNo as int, u16; data behind msgNo.
   Next: look at the cases 1 and 2 (the game adds MSG_STAGE behind the load, the two tests are twice there), then lreg.py. */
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
            msgNo = Game.data.player[Game.selectPlayerNo].wepNo + MSG_WEAPON;
            msgNo += Game.selectPlayerNo * PL_WEAPON_MAX;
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
        case 29: {
            u8 weapon = wk->kind - 24;

            data = &ws_letter_pos_data[wk->kind];
            msgNo = WeaponAttrData[Game.selectPlayerNo][weapon];
            if (msgNo == 0)
                return;
            break;
        }
        }
        rgba = ws_letter_color_data[data->color];
        if ((wk->flag & SS_FLAG_DARK) && letterFade.isOn)
            rgba[3] = letterFade.alpha;
        msgManager.drawMsgID(msgNo, data->x + bg[wk->bgNo].oldXY[0][0], data->y + bg[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, 0x20, 0,
                             cMsgManager::LINE_ALL);
        break;
    }
}
