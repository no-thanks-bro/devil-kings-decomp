/* move__11cRoomResult, first draft, 64.82%: ours 523, original 517  [referent] +0x1C: unnamed data +0x4: table entry move__11cRoomResult+0xA4, the original has +0xA8.
   Next: the block `show:` is shared by the cases 2 and 3 in the game; the goto is only a first form. Look at what precedes it (6 instructions too many) and at the order of the stores. */
/* The boxes open, then he can look at what was in them. */
void cRoomResult::move()
{
    VEC rgba;
    SSLetterData *data;
    s16 i;

    switch (moveStep) {
    case 0:
        switch (moveSubStep) {
        case 0:
            if (openRest <= 0) {
                moveSubStep = 1;
                timer = 10;
                isMsg = 1;
                msgPos = 0;
                msgTimer = 0;
                msgNo = 0;
            }
            break;
        case 1:
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                moveStep++;
            break;
        }
        break;
    case 1:
        timer = 4;
        openRest = openNum;
        for (i = 0; i < openNum; i++) {
            work[WORK_BOX + i].action = SS_OFF;
            work[WORK_BOX + i].timer = timer;
            timer += 4;
            work[WORK_BOX_STATE + i].action = SS_ON;
            work[WORK_BOX_STATE + i].request = 1;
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
                work[WORK_BOX_STATE + i].action = SS_OFF;
                work[WORK_BOX_STATE + i].request = 0;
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
            work[WORK_OMIKUJI].action = SS_ON;
            work[WORK_OMIKUJI].timer = 30;
            work[WORK_OMIKUJI].request = 1;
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
        case TRESURE_WEAPON:
            msgNo = tresure[cursor[0]].no + MSG_WEAPON;
            msgPos = 2;
            msgTimer = 0;
            work[WORK_WEAPON_HELP].request = 1;
            work[WORK_WEAPON_HELP].action = SS_ON;
            work[WORK_WEAPON_HELP].timer = 0;
            msgNo += Game.selectPlayerNo * PL_WEAPON_MAX;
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
        case TRESURE_ITEM:
        case TRESURE_EXP:
            msgNo = tresure[cursor[0]].no + MSG_ITEM;
            msgPos = 2;
            msgTimer = 0;
            if (tresure[cursor[0]].no < 4) {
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
        work[WORK_CURSOR].timer = 0;
        work[WORK_CURSOR].pos.x = cursor[0] % TRESURE_LINE * 46 + 21;
        work[WORK_CURSOR].pos.y = cursor[0] / TRESURE_LINE * 42 + 124;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
        break;
    case 4:
        switch (moveSubStep) {
        case 0:
            moveSubStep = 1;
            timer = 10;
            isMsg = 1;
            msgNo = 1;
            msgPos = 0;
            msgTimer = 0;
            break;
        case 1:
            if (pad.trg & (SCE_PADstart | SCE_PADRdown)) {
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
