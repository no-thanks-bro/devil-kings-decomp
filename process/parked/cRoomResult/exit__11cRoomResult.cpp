/* exit__11cRoomResult, first draft, 86.25%: ours 371, original 371  [flow] +b +beql -bnel; 47 blocks, the original 47.
   Next: one beql/bnel the other way round in the first switch; same length. Diff not looked at yet. */
/* What the new level brings, then the end. */
void cRoomResult::exit()
{
    s16 i;
    s16 j;
    s16 num;

    commonMove();
    switch (moveStep) {
    case 0:
        if (pad.trg & SCE_PADRdown) {
            CheckWeaponLV();
            if (Game.levelData[Game.selectPlayerNo][oldLevel].param.life
                < Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.life)
                levelMsg[0][0] = MSG_LIFE_UP;
            if (Game.levelData[Game.selectPlayerNo][oldLevel].comboStockMax
                < Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].comboStockMax)
                levelMsg[1][0] = MSG_COMBO_UP;
            if (Game.levelData[Game.selectPlayerNo][oldLevel].field_0x10
                < Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].field_0x10) {
                num = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].field_0x10
                    - Game.levelData[Game.selectPlayerNo][oldLevel].field_0x10;
                for (i = 0; i < num; i++) {
                    u16 no = Game.levelData[Game.selectPlayerNo][oldLevel].field_0x10 + i;

                    levelMsg[2][i] = WS_type07_TechUVConvertData[Game.selectPlayerNo][no] + (Game.selectPlayerNo * 8 + MSG_SKILL);
                }
            }
            work[WORK_WINDOW].request = 1;
            work[WORK_WINDOW].action = SS_ON;
            work[WORK_WINDOW].timer = 0;
            work[WORK_WINDOW_TEXT].request = 1;
            work[WORK_WINDOW_TEXT].action = SS_ON;
            work[WORK_WINDOW_TEXT].timer = 0;
            work[WORK_WINDOW_HELP].request = 1;
            work[WORK_WINDOW_HELP].action = SS_ON;
            work[WORK_WINDOW_HELP].timer = 0;
            work[WORK_WINDOW_HELP].dataNo = MSG_WINDOW_HELP;
            work[WORK_WINDOW_DARK].request = 1;
            work[WORK_WINDOW_DARK].action = SS_FADE_IN;
            work[WORK_WINDOW_DARK].timer = 0;
            work[WORK_WINDOW_DARK].alpha = 0.0f;
            work[WORK_WINDOW_DARK].alphaSpeed = 12.8f;
            work[WORK_WINDOW_DARK].alphaMax = 64.0f;
            work[WORK_BUTTON].request = 1;
            work[WORK_BUTTON].action = SS_FADE_IN;
            work[WORK_BUTTON].timer = 0;
            for (i = 0; i < 5; i++) {
                work[WORK_STAGE + i].request = 1;
                work[WORK_STAGE + i].action = SS_OFF;
            }
            SndSE.seReq2D(Game.get_core0BankNo(), SE_WINDOW, 0);
            Game.expBarW = work[WORK_EXP_BAR].w;
            if (levelMsg[0][0] == MSG_NONE && levelMsg[1][0] == MSG_NONE && levelMsg[2][0] == MSG_NONE) {
                moveStep = 2;
                work[WORK_WINDOW_TEXT].dataNo = MSG_SAVE;
            } else {
                moveStep = 1;
                moveSubStep = 0;
            }
        }
        break;
    case 1:
        switch (moveSubStep) {
        case 0:
            moveSubStep = 1;
            num = 0;
            for (i = 0; i < LEVEL_MSG_KIND_MAX; i++) {
                for (j = 0; j < PL_WEAPON_MAX; j++) {
                    if (levelMsg[i][j] != MSG_NONE) {
                        levelMsgList[num] = levelMsg[i][j];
                        num++;
                    }
                }
            }
            levelMsgNo = 0;
            work[WORK_WINDOW_TEXT].dataNo = levelMsgList[0];
            break;
        case 1:
            if (pad.trg & SCE_PADRdown) {
                levelMsgNo++;
                if (levelMsgList[levelMsgNo] != MSG_NONE) {
                    work[WORK_WINDOW_TEXT].dataNo = levelMsgList[levelMsgNo];
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_PAGE, 0);
                } else {
                    moveSubStep = 0;
                    moveStep++;
                    work[WORK_WINDOW_TEXT].dataNo = MSG_SAVE;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_NEXT, 0);
                }
            }
            break;
        }
        break;
    case 2:
        if (pad.trg & SCE_PADRdown) {
            moveSubStep = 0;
            moveStep = 3;
            timer = 20;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_NEXT, 0);
            Adx.changeStream(cADX::PURPOSE_EVENT, STREAM_VOICE, 0, 0, 0, 100, 100.0f, 0.0f);
        }
        break;
    default:
        switch (moveSubStep) {
        case 0:
            if (--timer < 0) {
                step = STEP_RELEASE;
                exitStep = 0;
                if (Game.gameMode == cGame::GAME_MODE_FREE) {
                    exitStep = 0;
                    Game.set_routine_1_next(cGame::R1_MEMORY_CARD);
                    Game.memoryCardMode = 0;
                } else if (CheckMissionAccomplishment() == 1) {
                    Game.set_routine_1_next(cGame::R1_MISSION_ACCOMPLISHMENT);
                } else {
                    step = STEP_RELEASE;
                    exitStep = 0;
                    Game.set_routine_1_next(cGame::R1_MEMORY_CARD);
                    Game.memoryCardMode = 0;
                }
            }
            break;
        }
        break;
    }
    move_ss_work();
}
