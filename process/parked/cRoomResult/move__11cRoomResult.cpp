/* move__11cRoomResult, 97.88% (519 instructions, the game 517): only the place of WORK_CURSOR (row and column of cursor[0]) is left; the rest stands.
   This version has the game's registers and order up to the load of cursor[0] (6 $v0, this + 0x8000 $v1, cursor[0] $a2, the unused 6 $a0, x $a1, y $v0, 46 $t0, 42 $t1),
   but a second `lw` and `div` that the game has not, and an `andi` for y. &Game is in $v1, needs $t2.
   What that proves (local-alloc.c, sched.c): in the game something that leaves no code uses this + 0x8000 ($v1) behind the `div`: with it &Game goes to $t2 and x to $a1.
   cursor[0] is in a variable that is set twice (or lives in several blocks): it is dealt out after the others, therefore $a2. y had one more instruction in front of its `mult`
   when the block was scheduled (a copy of a register?): with it 46 / 42 and $f1 / $f0 come out right.
   No dead division is needed: `c = cursor[0]; x = c % 6; cursor[0] = c; y = c / 6;` also puts the test in front of the load, and the store is deleted at the end
   (the value is already there); so do three `li 6` where the third finds its value in the register. With that store: 95.9% (between the divisions), 94.4% (behind them).
   Excluded: the older ones (all pairs of types, floats, inline functions for column and line, a dead division of `i`, of c or of a member, 320 mixes); a store to `timer` between the
   divisions without c (96.7%), one more dead division (96.3%), pos.x written before y is read (95.0%), a helper with `int &x, int &y` (95.9%); permute.py --odd, 7 minutes from here.
   Next: a second use of cursor[0] behind the division that goes at the end: a store of the value that is already there, or a branch with equal arms. No store may stand
   between the two loads, else both stay. The goto: case 2 shares the block with case 3, a loop in it keeps two copies apart. */
/* The boxes open, then he can look at what was in them. */
void cRoomResult::move()
{
    VEC rgba;
    SSLetterData *data;
    s16 i;
    u8 no;
    int x;
    int c;
    u16 y;

    switch (moveStep) {
    case MOVE_OPEN:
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
    case MOVE_OPEN_ALL:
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
    case MOVE_SHOW:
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
        if (SELECT_PLAYER.difficulty[Game.mode] == DIFFICULTY_EXTRA) {
            work[WORK_OMIKUJI].timer = 30;
            work[WORK_OMIKUJI].request = 1;
            work[WORK_OMIKUJI].action = SS_ON;
        }
        goto show;
    case MOVE_CURSOR:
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
        c = cursor[0];
        x = c % TRESURE_LINE;
        work[WORK_CURSOR].timer = 0;
        c = cursor[0];
        y = c / TRESURE_LINE;
        work[WORK_CURSOR].pos.x = x * 46 + 21;
        work[WORK_CURSOR].pos.y = y * 42 + 124;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
        break;
    case MOVE_NO_BOX:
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
