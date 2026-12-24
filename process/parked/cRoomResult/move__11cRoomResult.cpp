/* move__11cRoomResult, 97.1%: only the place of WORK_CURSOR (row and column of cursor[0]) is left; the rest stands.
   The game: `li v0,6; ori v1,0x8000; beql v0 / break 7; addu; lw a2 (cursor[0]); li 46; li 42; li a0,6 (not used); div a2,v0; sh timer; mfhi; mflo`.
   So the test of the first division stands in front of the load of cursor[0], ours behind it. That comes out when a second load and division follow a
   store (x = cursor[0] % 6; timer = 0; y = cursor[0] / 6: then there are two `div`, 519 instructions) or when a first x is worked out and not used
   (x = ..%6; timer = 0; x = ..%6; y = ../6: right but for one `li 6` too many and the place of the `sh`; also Game in $t2 as in the game).
   So one more division was there when the instructions were put in order. Excluded: all pairs of types for x and y (s16/s8 for y gives the right end but a
   sll/sra), a local for cursor[0], floats, inline functions for column, line or place, `line = 6` as a variable, cGame *game; permute.py 6 minutes.
   Next: what else could divide by 6 there without a use. The goto: case 2 shares the block with case 3, a loop in it keeps two copies apart. */
/* The boxes open, then he can look at what was in them. */
void cRoomResult::move()
{
    VEC rgba;
    SSLetterData *data;
    s16 i;
    u8 no;

    switch (moveStep) {
    case 0:
        switch (moveSubStep) {
        case 0:
            if (openRest <= 0) {
                moveSubStep++;
                timer = 10;
                isMsg = 1;
                msgTimer = 0;
                msgNo = 0;
                msgPos = 0;
            }
            break;
        case 1:
            if (pad.trg & SCE_PADstart || pad.trg & SCE_PADRdown)
                moveStep++;
            break;
        }
        break;
    case 1:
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
                work[WORK_BOX_STATE + i].kind = 1;
                break;
            case TRESURE_LEVEL_UP:
                work[WORK_BOX_STATE + i].kind = 0;
                break;
            case TRESURE_LOWER:
            case TRESURE_SAME:
                work[WORK_BOX_STATE + i].kind = 2;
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
    case 2:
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
        if (Game.data.player[Game.selectPlayerNo].difficulty[Game.mode] == DIFFICULTY_EXTRA) {
            work[WORK_OMIKUJI].timer = 30;
            work[WORK_OMIKUJI].request = 1;
            work[WORK_OMIKUJI].action = SS_ON;
        }
        goto show;
    case 3:
        if (pad.trg & (SCE_PADstart | SCE_PADRdown)) {
            moveStep = 0;
            step = STEP_SCORE;
            moveSubStep = 0;
            timer = 20;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_NEXT, 0);
            break;
        }
        if (moveSubStep != 0)
            break;
        if (move_item_cursor() == 0)
            break;
    show: /* FAKE: the first treasure is shown with the code of the cursor */
        for (i = 0; i < 6; i++) {
            work[WORK_ITEM_LEVEL + i].request = 1;
            work[WORK_ITEM_LEVEL + i].action = SS_OFF;
        }
        for (i = 0; i < 6; i++) {
            work[WORK_WEAPON_ATTR + i].request = 1;
            work[WORK_WEAPON_ATTR + i].action = SS_OFF;
        }
        work[WORK_ITEM_KIND].action = SS_OFF;
        work[WORK_ITEM_KIND].timer = 0;
        work[WORK_WEAPON_KIND].request = 1;
        work[WORK_WEAPON_KIND].action = SS_OFF;
        work[WORK_WEAPON_KIND].timer = 0;
        work[WORK_LEVEL_BACK].request = 1;
        work[WORK_LEVEL_BACK].action = SS_OFF;
        work[WORK_LEVEL].request = 1;
        work[WORK_LEVEL].action = SS_OFF;
        switch (tresure[cursor[0]].kind) {
        case TRESURE_ITEM:
        case TRESURE_EXP:
            msgNo = tresure[cursor[0]].no + MSG_ITEM;
            msgPos = 2;
            msgTimer = 0;
            no = tresure[cursor[0]].no;
            if (no < 4) {
                work[WORK_ITEM_LEVEL + tresure[cursor[0]].no].request = 1;
                work[WORK_ITEM_LEVEL + tresure[cursor[0]].no].action = SS_ON;
                work[WORK_ITEM_LEVEL + tresure[cursor[0]].no].timer = 0;
                tresureLevel = tresure[cursor[0]].level;
                work[WORK_LEVEL_BACK].request = 1;
                work[WORK_LEVEL_BACK].action = SS_ON;
                work[WORK_LEVEL_BACK].timer = 0;
                work[WORK_LEVEL].request = 1;
                work[WORK_LEVEL].action = SS_ON;
                work[WORK_LEVEL].timer = 0;
                work[WORK_ITEM_KIND].action = SS_ON;
                work[WORK_ITEM_KIND].timer = 0;
                work[WORK_ITEM_KIND].kind = tresure[cursor[0]].no + 26;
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
            msgPos = 2;
            msgTimer = 0;
            work[WORK_WEAPON_HELP].request = 1;
            work[WORK_WEAPON_HELP].action = SS_ON;
            work[WORK_WEAPON_HELP].timer = 0;
            work[WORK_WEAPON_ATTR + tresure[cursor[0]].no].request = 1;
            work[WORK_WEAPON_ATTR + tresure[cursor[0]].no].action = SS_ON;
            work[WORK_WEAPON_ATTR + tresure[cursor[0]].no].timer = 0;
            work[WORK_WEAPON_KIND].request = 1;
            work[WORK_WEAPON_KIND].action = SS_ON;
            work[WORK_WEAPON_KIND].timer = 0;
            tresureLevel = tresure[cursor[0]].level;
            work[WORK_LEVEL_BACK].request = 1;
            work[WORK_LEVEL_BACK].action = SS_ON;
            work[WORK_LEVEL_BACK].timer = 0;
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
            work[WORK_STATE + 1].request = 1;
            work[WORK_STATE + 1].action = SS_ON;
            work[WORK_STATE + 1].timer = 0;
            break;
        case TRESURE_LEVEL_UP:
            work[WORK_STATE + 2].request = 1;
            work[WORK_STATE + 2].action = SS_ON;
            work[WORK_STATE + 2].timer = 0;
            break;
        case TRESURE_LOWER:
        case TRESURE_SAME:
            work[WORK_STATE].request = 1;
            work[WORK_STATE].action = SS_ON;
            work[WORK_STATE].timer = 0;
            break;
        case TRESURE_IS_EXP:
            work[WORK_STATE + 3].request = 1;
            work[WORK_STATE + 3].action = SS_ON;
            work[WORK_STATE + 3].timer = 0;
            break;
        }
        {
        s16 x = cursor[0] % TRESURE_LINE;
        s16 y = cursor[0] / TRESURE_LINE;
        work[WORK_CURSOR].timer = 0;
        work[WORK_CURSOR].pos.x = x * 46 + 21;
        work[WORK_CURSOR].pos.y = y * 42 + 124;
        }
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
        break;
    case 4:
        switch (moveSubStep) {
        case 0:
            moveSubStep++;
            timer = 10;
            isMsg = 1;
            msgTimer = 0;
            msgNo = 1;
            msgPos = 0;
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
            msgManager.drawMsgID(msgNo, data->x, data->y, data->scaleX, data->scaleY, rgba, 0x20, 0, cMsgManager::LINE_ALL);
        }
    }
}
