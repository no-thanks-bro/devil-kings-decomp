/* score_move__11cRoomResult, 90.5%: 982 of 992 instructions; case 0 of the first switch is right.
   Go through the rows from +0x524 on: targetBarW is stored in front of the reads of barW;
   one call of fptoui is missing (conversion of addExp + 0.1f); in case 2/2 the counting ends in three places that share one tail. Rules seen in this file: the last store of a row
   comes out first; `break` in the else and fall through to the next case; `moveSubStep++` where 0 is known gives a 1 of its own. */
void cRoomResult::score_move()
{
    VEC rgba;
    SSLetterData *data;
    SSWk *bar;
    s16 i;

    switch (moveStep) {
    case 0:
        switch (moveSubStep) {
        case 0:
            if (--timer <= 0) {
                moveSubStep++;
                timer = 0;
                for (i = 0; i < 1; i++) {
                    work[WORK_SCORE_BACK + i].request = 1;
                    work[WORK_SCORE_BACK + i].action = SS_FADE_IN;
                    work[WORK_SCORE_BACK + i].timer = 0;
                    work[WORK_SCORE_BACK + i].alpha = 0.0f;
                    work[WORK_SCORE_BACK + i].alphaSpeed = 6.4f;
                    work[WORK_SCORE_BACK + i].alphaMax = 128.0f;
                }
                for (i = 0; i < 4; i++) {
                    work[WORK_BACK + i].request = 1;
                    work[WORK_BACK + i].timer = 0;
                }
                for (i = 0; i < 2; i++) {
                    work[WORK_LIST_BACK + i].request = 1;
                    work[WORK_LIST_BACK + i].action = SS_FADE_OUT;
                    work[WORK_LIST_BACK + i].timer = 0;
                    work[WORK_LIST_BACK + i].alphaSpeed = 12.8f;
                }
                work[WORK_TITLE].request = 1;
                work[WORK_TITLE].action = SS_FADE_OUT;
                work[WORK_TITLE].timer = 0;
                work[WORK_TITLE].alphaSpeed = 12.8f;
                work[WORK_SCORE + 1].request = 1;
                work[WORK_SCORE + 1].action = SS_FADE_OUT;
                work[WORK_SCORE + 1].timer = 0;
                work[WORK_SCORE + 1].alphaSpeed = 12.8f;
                work[WORK_TRESURE_BACK].request = 1;
                work[WORK_TRESURE_BACK].action = SS_FADE_OUT;
                work[WORK_TRESURE_BACK].timer = 0;
                work[WORK_TRESURE_BACK].alphaSpeed = 12.8f;
                letterFade.action = 2;
                letterFade.isOn = 1;
                letterFade.alpha = 128.0f;
                letterFade.isAlpha = 0;
                for (i = 0; i < 6; i++) {
                    work[WORK_WEAPON_ATTR + i].request = 1;
                    work[WORK_WEAPON_ATTR + i].action = SS_OFF;
                }
                work[WORK_OMIKUJI].request = 1;
                work[WORK_OMIKUJI].action = SS_OFF;
                work[WORK_OMIKUJI].timer = 5;
            } else {
                break;
            }
            /* fall through */
        case 1:
            if (letterFade.action == 0) {
                moveSubStep++;
                effect_sys.eff_del(EFFECT_BOX_OPEN, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
                effect_sys.eff_del(EFFECT_NEW, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
                effect_sys.eff_del(EFFECT_LEVEL_UP, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
            }
            break;
        case 2:
            isMsg = 0;
            for (i = 0; i < 5; i++) {
                work[WORK_ITEM_LEVEL + i].request = 1;
                work[WORK_ITEM_LEVEL + i].action = SS_RELEASE;
            }
            work[WORK_ITEM_KIND].action = SS_OFF;
            work[WORK_ITEM_KIND].timer = 0;
            work[WORK_WEAPON_KIND].action = SS_OFF;
            work[WORK_WEAPON_KIND].timer = 0;
            for (i = 0; i < TRESURE_MAX; i++) {
                work[WORK_BOX_WEAPON + i].request = 1;
                work[WORK_BOX_WEAPON + i].action = SS_RELEASE;
                work[WORK_BOX_ITEM + i].request = 1;
                work[WORK_BOX_ITEM + i].action = SS_RELEASE;
                work[WORK_BOX_STATE + i].request = 1;
                work[WORK_BOX_STATE + i].action = SS_RELEASE;
            }
            work[WORK_LEVEL].request = 1;
            work[WORK_LEVEL].action = SS_RELEASE;
            moveStep++;
            moveSubStep = 0;
            timer = 15;
            break;
        }
        break;
    case 1:
        switch (moveSubStep) {
        case 0:
            if (--timer < 0) {
                moveSubStep++;
                timer = 30;
                isMsg = 0;
                letterFade.action = 1;
                letterFade.alpha = 0.0f;
                letterFade.isAlpha = 0;
                letterFade.isOn = 1;
                for (i = 0; i < 7; i++) {
                    work[WORK_SCORE + i].request = 1;
                    work[WORK_SCORE + i].action = SS_FADE_IN;
                    work[WORK_SCORE + i].alpha = 0.0f;
                    work[WORK_SCORE + i].alphaSpeed = 6.4f;
                    work[WORK_SCORE + i].alphaMax = 128.0f;
                }
                countLevel = Game.data.player[Game.selectPlayerNo].level;
                work[WORK_226].request = 1;
                work[WORK_226].action = SS_FADE_IN;
                work[WORK_226].alpha = 0.0f;
                work[WORK_226].alphaSpeed = 6.4f;
                work[WORK_226].alphaMax = 128.0f;
                countExp = Game.data.player[Game.selectPlayerNo].exp;
                barW = Setup1stExpBar(Game.data.player[Game.selectPlayerNo].exp, Game.data.player[Game.selectPlayerNo].level);
                targetLevel = SearchTargetLevel();
                targetBarW = Setup1stExpBar(Game.data.player[Game.selectPlayerNo].exp + addExp, targetLevel);
                bar = &work[WORK_EXP_BAR];
                bar->w = barW;
                bar->request = 1;
                bar->action = SS_FADE_IN;
                bar->alpha = 0.0f;
                bar->alphaSpeed = 6.4f;
                bar->alphaMax = 128.0f;
            }
            break;
        case 1:
            moveStep = 2;
            moveSubStep = 0;
            timer = 30;
            openRest = 0;
            for (i = 0; i < 38; i++) {
                work[WORK_SCORE_TEXT + i].request = 1;
                work[WORK_SCORE_TEXT + i].action = SS_ON;
            }
            for (i = 0; i < PLUS_ITEM_MAX; i++) {
                if (Game.data.player[Game.selectPlayerNo].item[i] != ITEM_NONE) {
                    work[WORK_EQUIP + i].request = 1;
                    work[WORK_EQUIP + i].action = SS_ON;
                    Setup_ItemUV(WORK_EQUIP + i, Game.data.player[Game.selectPlayerNo].item[i]);
                }
            }
            Correct_TotalScorePos();
            for (i = 0; i < 17; i++) {
                work[WORK_SCORE_NUMBER + i].request = 1;
                work[WORK_SCORE_NUMBER + i].action = SS_ON;
            }
            for (i = 0; i < PLUS_ITEM_MAX; i++) {
                switch (equipExp[i].flag) {
                case 0:
                    work[WORK_EQUIP_NONE + i].request = 1;
                    work[WORK_EQUIP_NONE + i].action = SS_ON;
                    break;
                case 1:
                    work[WORK_EQUIP_EXP + i].request = 1;
                    work[WORK_EQUIP_EXP + i].action = SS_ON;
                    break;
                }
            }
            work[WORK_STAGE].request = 1;
            work[WORK_STAGE].action = SS_ON;
            work[WORK_STAGE].dataNo = isSpecial ? Game.selectRoom + MSG_STAGE_SPECIAL : Game.selectRoom + MSG_STAGE;
            work[WORK_DIFFICULTY].request = 1;
            work[WORK_DIFFICULTY].action = SS_ON;
            work[WORK_DIFFICULTY].dataNo = Game.GetRealDifficulty() + MSG_DIFFICULTY;
            if (isItemSet) {
                work[WORK_EQUIP_NAME + 1].request = 1;
                work[WORK_EQUIP_NAME + 1].action = SS_ON;
                work[WORK_EQUIP_NAME + 1].dataNo = MSG_ITEM_SET;
            } else {
                for (i = 0; i < PLUS_ITEM_MAX; i++) {
                    if (Game.data.player[Game.selectPlayerNo].item[i] != ITEM_NONE) {
                        work[WORK_EQUIP_NAME + i].request = 1;
                        work[WORK_EQUIP_NAME + i].action = SS_ON;
                        work[WORK_EQUIP_NAME + i].dataNo = Game.data.player[Game.selectPlayerNo].item[i] + MSG_ITEM_NAME;
                    }
                }
            }
            break;
        }
        break;
    case 2:
        switch (moveSubStep) {
        case 0:
            if (openRest != 0) {
                if (--timer < 0) {
                    moveSubStep++;
                    timer = 30;
                    countSpeed = 40;
                    seTimer = 0;
                    countAddExp = 0.0f;
                    countLevel = Game.data.player[Game.selectPlayerNo].level;
                    Game.data.player[Game.selectPlayerNo].exp += addExp;
                    if (Game.data.player[Game.selectPlayerNo].exp >= cPlCtrl::EXP_MAX)
                        Game.data.player[Game.selectPlayerNo].exp = cPlCtrl::EXP_MAX;
                    Game.data.player[Game.selectPlayerNo].level = targetLevel;
                }
            }
            break;
        case 1:
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                timer = 0;
            if (--timer <= 0) {
                moveSubStep++;
                timer = 0;
            }
            break;
        case 2:
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                countSpeed = 120;
            bar = &work[WORK_EXP_BAR];
            if (countRest <= 0 && countExp >= Game.data.player[Game.selectPlayerNo].exp) {
                bar->w = barW;
                moveStep = 0;
                step = STEP_EXIT;
                moveSubStep = 0;
                countExp = addExp + 0.1f;
                countAddExp = addExp;
                barW = targetBarW;
                bar->w = barW;
                break;
            }
            if (barW >= 280.0f)
                barW = 280.0f;
            bar->w = barW;
            countExp += countSpeed;
            countRest -= countSpeed;
            if (countExp >= Game.data.player[Game.selectPlayerNo].exp)
                countExp = Game.data.player[Game.selectPlayerNo].exp;
            barW = Setup1stExpBar(countExp, countLevel);
            countAddExp += countSpeed;
            timer = 1;
            if (countExp >= Game.levelData[Game.selectPlayerNo][countLevel].exp) {
                countLevel++;
                SetupEffect(bar, EFFECT_LEVEL, 1, 3);
                SndSE.seReq2D(Game.get_core0BankNo(), SE_LEVEL, 0);
                if (countLevel < PL_LEVEL_MAX - 1) {
                    barW = Setup1stExpBar(countExp, countLevel);
                } else {
                    barW = 280.0f;
                    moveSubStep = 3;
                }
                bar->w = barW;
                if (countExp >= Game.data.player[Game.selectPlayerNo].exp) {
                    moveStep = 0;
                    step = STEP_EXIT;
                    moveSubStep = 0;
                    countExp = addExp + 0.1f;
                    countAddExp = addExp;
                    barW = targetBarW;
                    bar->w = barW;
                    break;
                }
            }
            if (countRest <= 0 && countExp >= Game.data.player[Game.selectPlayerNo].exp) {
                moveStep = 0;
                step = STEP_EXIT;
                moveSubStep = 0;
                countExp = addExp + 0.1f;
                countAddExp = addExp;
                barW = targetBarW;
                bar->w = barW;
                break;
            }
            if (--seTimer <= 0) {
                seTimer = 8;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_COUNT, 0);
            }
            break;
        case 3:
            if (pad.trg & (SCE_PADstart | SCE_PADRdown))
                countSpeed = 300;
            barW += countSpeed * expBarScale;
            if (--timer <= 0) {
                countExp += countSpeed;
                countAddExp += countSpeed;
                timer = 1;
                if (countExp >= Game.data.player[Game.selectPlayerNo].exp) {
                    moveStep = 0;
                    step = STEP_EXIT;
                    moveSubStep = 0;
                    countExp = addExp + 0.1f;
                    countAddExp = addExp;
                    break;
                }
            }
            if (--seTimer <= 0) {
                seTimer = 8;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_COUNT, 0);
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
