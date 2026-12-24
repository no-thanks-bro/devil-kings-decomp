/* First drafts of the 30 functions of cPlayerSelect.cpp that still have an INCLUDE_ASM line. Each was read
   from the code and compiled, none is stuck: only two or three tries each. The macros and tables they need are in the file. To go on: put one
   back in place of its line. What the comparison said last:
   move_XY 97%, type08 97%, move 95%, type05 94%, type09 94% (one `li` more in the game: `disp` has its own 1),
   select_DIFFICULTY 93% (the game joins its two EraseDiffObject blocks), select_DIFFICULTY_F 91%, move_free_STAGE 88%, SetupDiffParts_F 88%,
   release 86% (registers), type07 85%; init: the game keeps both changeStream calls apart, ours joins them;
   move_ss_work, ss_w_setup_init_data, SetupOmikujiType: a loop that is not turned round (`b` to its top);
   select_PL, select_PLF: `bit` is shifted in front of the loop, found = `bnel`, then ConvertPLID. */
/* execute__13cPlayerSelect */
int cPlayerSelect::execute()
{
    int end = 0;

    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    ss_auto_repeat();
    if (step != STEP_INIT) {
        msgManager.startMsg();
        grIdStrManager->InitFrame();
        msgManager.isProportional = 1;
    }
    BG_Control();
    ControlAsyncLoad();
    plNoOld = plNo;
    switch (step) {
    case STEP_INIT:
        init();
        break;
    case STEP_STORY:
        main();
        break;
    case STEP_FREE:
        main_free();
        break;
    case STEP_RELEASE:
        release();
        if (blackOut.state == SSBlackOut::STATE_END) {
            end = 1;
            if (moveStep != MOVE_OVER)
                end = 0;
        }
        break;
    }
    BlackOut();
    return end;
}

/* init__13cPlayerSelect */
void cPlayerSelect::init()
{
    VEC xywh;
    s16 i;
    s16 j;
    SSWk *wk;

    if (moveStep == MOVE_WAIT) {
        if (loadNum < 3)
            return;
        disp_whole = 1;
        blackOut.state = SSBlackOut::STATE_START;
        if (Game.gameMode == cGame::GAME_MODE_STORY) {
            step = STEP_STORY;
            Game.mode = 0;
            Adx.changeStream(cADX::PURPOSE_BGM, STREAM_STORY, 0, 0, 0, 100, 100.0f, 0.0f);
            diffStep = DIFF_CONTINUE;
        } else {
            step = STEP_FREE;
            Game.mode = 1;
            Adx.changeStream(cADX::PURPOSE_BGM, STREAM_FREE, 0, 0, 0, 100, 100.0f, 0.0f);
            diffStep = DIFF_CONTINUE;
        }
        moveStep = MOVE_START;
    } else {
        moveStep = MOVE_WAIT;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.state = SSBlackOut::STATE_WAIT;
        blackOut.kind = SSBlackOut::KIND_BRIGHT;
        wk = ssWk;
        for (i = 0; i < PLAYER_MAX; i++) {
            for (j = 0; j < PL_WEAPON_MAX; j++)
                Game.weaponData[i][j].level = Game.data.player[i].weaponLevel[j];
            PlCtrl.set_wepBaseData_ID(i, Game.weaponData[i]);
        }
        for (i = 0; i < PLAYER_MAX; i++) {
            Game.field_0x7168[i] = Game.data.player[i].warNum[Game.mode];
            Game.field_0x7178[i] = Game.data.player[i].field_0x028;
            Game.countryNum[i] = Game.data.player[i].countryNum;
        }
        commonInit();
        Sys.work = Sys.workNow;
        difficulty = 1;
        field_0xee9a = 3;
        Set_bg_mode(1, 0, 0, 0);
        if (Game.gameMode == cGame::GAME_MODE_STORY) {
            ss_w_setup_init_data(player_select_poly_data);
            cVram_work.initIDMap();
            texManager.clear();
            plNo = Game.playerId[0];
            Game.selectPlayerNo = plNo;
            cursor = 0;
            POLY_REQUEST();
            if (loadId.load(FILE_PLAYER_SELECT_ID)) {
                texManager.init(loadId.getTexHeader()->num);
                loadId.setNoLoadTexture(FILE_PL_PICTURE);
            }
            loadId.settingTexManager(&texManager, true);
            for (i = 0; i < PART_MAX; i++, wk++) {
                if (wk->use != 1)
                    break;
                switch (wk->polyKind) {
                default:
                    ss_w_SetTex(wk);
                    ss_w_Poly(loadId, wk);
                    ss_w_update(wk->polyKind, wk->polyNo);
                    ss_w_DrawOff(wk->polyKind, wk->polyNo);
                    ss_w_get_XYWH(wk, xywh);
                    wk->x = xywh[0];
                    wk->y = xywh[1];
                    wk->w = xywh[2];
                    wk->h = xywh[3];
                    wk->bgNo = 0;
                    break;
                case SS_POLY_MSG:
                case SS_POLY_MSG_2:
                case SS_POLY_MSG_3:
                    break;
                }
            }
            msgManager.priority = 6;
            msgManager.loadTex(FILE_MSG_FONT, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
            msgManager.loadExternalFont(LANGUAGE_ENGLISH);
            msgManager.loadMsgData(FILE_MSG_TOP, FILE_MSG_TOP + 1, FILE_MSG_TOP + 2, FILE_MSG_TOP + 3);
            ssWk[PART_PL + plNo].action = SS_ON;
            ssWk[73].action = SS_ON;
            ssWk[72].action = SS_ON;
            GAUGE_SET(xywh);
            for (int k = 0; k < 8; k++)
                ssWk[74 + k].action = SS_ON;
        } else {
            stageMask = clearStage = ConvertMapID(Game.data.clearStage);
            clearStageNum = Reserch_ClearStageNum();
            Setup1stStageCursor(clearStage);
            ss_w_setup_init_data(free_mode_select_poly_data);
            cVram_work.initIDMap();
            texManager.clear();
            plNo = Game.playerId[1];
            Game.selectPlayerNo = plNo;
            if (CheckSamePL() == 1)
                isAllStage = 1;
            else
                isAllStage = 0;
            POLY_REQUEST();
            if (loadId.load(FILE_FREE_SELECT_ID)) {
                texManager.init(loadId.getTexHeader()->num);
                loadId.setNoLoadTexture(FILE_PL_PICTURE);
            }
            loadId.settingTexManager(&texManager, true);
            for (i = 0; i < PART_MAX; i++, wk++) {
                if (wk->use != 1)
                    break;
                switch (wk->polyKind) {
                default:
                    ss_w_SetTex(wk);
                    ss_w_Poly(loadId, wk);
                    ss_w_update(wk->polyKind, wk->polyNo);
                    ss_w_DrawOff(wk->polyKind, wk->polyNo);
                    ss_w_get_XYWH(wk, xywh);
                    wk->x = xywh[0];
                    wk->y = xywh[1];
                    wk->w = xywh[2];
                    wk->h = xywh[3];
                    poly4FT[wk->polyNo]->GetRgba(wk->rgba);
                    break;
                case SS_POLY_MSG:
                case SS_POLY_MSG_2:
                case SS_POLY_MSG_3:
                    break;
                }
            }
            ssWk[PART_FREE_PL_ON].action = SS_OFF;
            ssWk[PART_FREE_STAGE_ON].action = SS_ON;
            ssWk[PART_FREE_HELP].action = SS_ON;
            ssWk[PART_FREE_PL + Game.selectPlayerNo].action = SS_ON;
            ssWk[95].action = SS_ON;
            ssWk[96].action = SS_ON;
            ssWk[96].timer = 0;
            ssWk[95].timer = 0;
            cursor = Game.freeCursor;
            for (i = 7; i < 14; i++)
                ssWk[i].action = SS_CHANGE;
        }
    }
}

/* release__13cPlayerSelect */
void cPlayerSelect::release()
{
    s16 i;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (moveStep) {
    case MOVE_START:
        moveStep = MOVE_WAIT;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        Game.selectPlayerNo = Game.playerNo;
        SetupCPURanking();
        if (Game.gameMode == cGame::GAME_MODE_FREE) {
            Game.playerId[1] = plNo;
            Game.freeCursor = cursor;
        } else {
            Game.playerId[0] = plNo;
        }
        Game.lordDies = 0;
    case MOVE_WAIT:
        if (blackOut.state == SSBlackOut::STATE_END) {
            moveStep++;
            commonRelease();
            for (i = 0; i < PART_MAX; i++) {
                if (ssWk[i].use == 1) {
                    switch (ssWk[i].polyKind) {
                    case SS_POLY_4F:
                        grIdDrawManager->ReturnIdObject(poly4F[ssWk[i].polyNo]);
                        break;
                    case SS_POLY_4FT:
                        grIdDrawManager->ReturnIdObject(poly4FT[ssWk[i].polyNo]);
                        break;
                    case SS_POLY_4G:
                        grIdDrawManager->ReturnIdObject(poly4G[ssWk[i].polyNo]);
                        break;
                    case SS_POLY_4GT:
                        grIdDrawManager->ReturnIdObject(poly4GT[ssWk[i].polyNo]);
                        break;
                    }
                }
            }
            asyncLoad.releaseTexture(4);
            if (Game.gameMode == cGame::GAME_MODE_STORY) {
                for (i = 0; i < 7; i++) {
                    ssWk[74 + i].request = 1;
                    ssWk[74 + i].action = SS_OFF;
                }
            } else {
                ssWk[96 + i].request = 1;
                ssWk[96 + i].action = SS_OFF;
            }
        }
        move_ss_work();
        break;
    case MOVE_LOAD_WAIT:
        if (asyncLoad.release() == 1)
            moveStep = MOVE_OVER;
        effect_sys.eff_del(EFFECT_PL, 0xFFF, NULL, NULL, 0);
        if (isReturnTitle == 1) {
            for (int k = 0; k < PLAYER_MAX; k++)
                Game.freeLevel[k] = 0xFF;
        }
        break;
    }
}

/* SetupCPURanking__13cPlayerSelect */
/* The order of strength of the lords, for the war that begins. */
void cPlayerSelect::SetupCPURanking()
{
    s8 i;
    u8 no;

    if (SELECT_PLAYER.endingNum == 0) {
        for (i = 0; i < GENERAL_MAX; i++) {
            no = CPU_power_rank_data[Game.selectPlayerNo][i];
            SELECT_PLAYER.general[i].field_0x03 = no;
            if (no < GENERAL_MAX)
                Game.generalState[no] = i;
        }
    } else if (SELECT_PLAYER.battleNum[Game.mode] != 0) {
        for (i = 0; i < GENERAL_MAX; i++) {
            no = SELECT_PLAYER.general[i].field_0x03;
            if (no < GENERAL_MAX)
                Game.generalState[no] = i;
        }
    } else {
        u8 rankNo = Rnd() & 0x1F;
        SELECT_PLAYER.rankNo = rankNo;
        for (i = 0; i < GENERAL_MAX; i++)
            generalRank[i] = CPU_power_rank_data2[rankNo][i];
        int max = SetupMAXCPU(Game.selectPlayerNo);
        if (max != 0xFF)
            generalRank[max] = 0;
        for (i = 0; i < GENERAL_MAX; i++) {
            no = generalRank[i];
            SELECT_PLAYER.general[i].field_0x03 = no;
            if (no < GENERAL_MAX)
                Game.generalState[no] = i;
        }
    }
    SELECT_PLAYER.general[Game.selectPlayerNo].field_0x00 = 1;
    SELECT_PLAYER.general[Game.selectPlayerNo].field_0x01 = 1;
}

/* move__13cPlayerSelect */
void cPlayerSelect::move()
{
    static s8 no = 1;
    int isOk = 0;

    select_PL();
    Game.selectPlayerNo = plNo;
    if (pad.trg & SCE_PADRdown) {
        no = plNo;
        Game.selectPlayerNo = no;
        yesNo = 0;
        isOk = 1;
        Voice.playVoiceID(no, 0, 0, 100);
        SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
    }
    move_ss_work();
    if (isOk == 1) {
        no = plNo;
        Game.playerNo = Game.selectPlayerNo = no;
        moveStep = MOVE_DIFFICULTY;
        diffStep = DIFF_CONTINUE;
        yesNo = 0;
        disp_whole = 0;
        if (Game.data.player[plNo].difficulty[Game.mode] != DIFFICULTY_NONE) {
            SetupDiffParts(DIFF_PARTS_CONTINUE);
        } else {
            diffStep = DIFF_SELECT;
            SetupDiffParts(Game.data.difficultyNum);
        }
    }
    if (pad.trg & SCE_PADRup) {
        moveStep = MOVE_START;
        step = STEP_RELEASE;
        Game.setTitleR1(cTitle::MOVE_MENU_INIT);
        Game.set_routine_1_next(cGame::R1_TITLE);
        isReturnTitle = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    }
}

/* move_free_PL__13cPlayerSelect */
void cPlayerSelect::move_free_PL()
{
    static s8 no = 1;
    int isOk = 0;
    int mask;
    int k;

    select_PLF();
    Game.selectPlayerNo = plNo;
    mask = FreeModeMaskStageData[plNo];
    if (isAllStage == 1)
        mask = 0xFFFFFFFF;
    stageMask = clearStage & mask;
    for (k = 0; k < 13; k++)
        ssWk[PART_STAGE + k].action = SS_OFF;
    if (!isAllStage) {
        for (s16 i = 0; i < 13; i++) {
            int bit = 1 << ssWk[PART_STAGE + i].kind;
            if (clearStage & ~mask & bit)
                ssWk[PART_STAGE + i].action = SS_ON;
        }
    }
    if (pad.trg & SCE_PADRdown) {
        no = plNo;
        Game.selectPlayerNo = no;
        isOk = 1;
        Voice.playVoiceID(no, 0, 0, 100);
        SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
    }
    move_ss_work();
    if (isOk == 1) {
        no = plNo;
        Game.playerNo = Game.selectPlayerNo = no;
        ssWk[PART_FREE_PL_ON].action = SS_ON;
        ssWk[PART_FREE_HELP].action = SS_OFF;
        moveStep = MOVE_FREE_STAGE;
        ssWk[PART_STAGE_CURSOR].action = SS_ON;
        ssWk[PART_STAGE_NO].action = SS_ON;
        ssWk[PART_STAGE_NAME].action = SS_ON;
        ssWk[PART_STAGE_BOSS].action = SS_ON;
        ssWk[95].action = SS_OFF;
        ssWk[PART_FREE_STAGE_ON].action = SS_OFF;
    } else if (pad.trg & SCE_PADRup) {
        moveStep = MOVE_START;
        step = STEP_RELEASE;
        disp_whole = 0;
        Game.set_routine_1_next(cGame::R1_TITLE);
        Game.setTitleR1(cTitle::MOVE_MENU_INIT);
        isReturnTitle = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    }
}

/* move_free_STAGE__13cPlayerSelect */
void cPlayerSelect::move_free_STAGE()
{
    int isOk = 0;

    select_STAGE();
    if (pad.trg & SCE_PADRdown) {
        if (stageMask & (1 << stageNo)) {
            isOk = 1;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
        } else {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
        }
    }
    move_ss_work();
    if (isOk == 1) {
        moveStep++;
        SetupDiffParts_F(Game.data.difficultyNum);
        ssWk[PART_FREE_STAGE_ON].action = SS_ON;
        ssWk[PART_STAGE_NO].action = SS_OFF;
        ssWk[PART_FREE_PL_ON].action = SS_OFF;
        ssWk[PART_STAGE_CURSOR].action = SS_OFF;
    } else if (pad.trg & SCE_PADRup) {
        moveStep = MOVE_FREE_PL;
        ssWk[PART_STAGE_NAME].action = SS_OFF;
        ssWk[PART_STAGE_CURSOR].action = SS_OFF;
        ssWk[PART_STAGE_NO].action = SS_OFF;
        ssWk[PART_STAGE_BOSS].action = SS_OFF;
        ssWk[95].action = SS_ON;
        ssWk[95].timer = 0;
        ssWk[PART_FREE_PL_ON].action = SS_OFF;
        ssWk[PART_FREE_STAGE_ON].action = SS_ON;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
        ssWk[PART_FREE_HELP].action = SS_ON;
        stageMask = Game.data.clearStage;
    }
}

/* select_DIFFICULTY__13cPlayerSelect */
void cPlayerSelect::select_DIFFICULTY()
{
    int isOk = 0;
    int isCancel = 0;

    if (pad.trg & SCE_PADRdown) {
        isOk = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
    } else if (pad.trg & SCE_PADRup) {
        isCancel = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    }
    switch (diffStep) {
    case DIFF_CONTINUE:
        select_DIFFICULTY_sub(DIFF_PARTS_CONTINUE, 0);
        if (isOk == 1) {
            if (yesNo == 0) {
                diffStep = DIFF_CONTINUE_END;
                switch (SELECT_PLAYER.field_0x028) {
                case 8:
                    Game.field_0x7198 = 4;
                    break;
                case 10:
                    Game.field_0x7198 = 5;
                    break;
                default:
                    if (CPU_battle_defence_data[SELECT_PLAYER.progressNo] == SELECT_PLAYER.battleNum[Game.mode] - 1)
                        Game.field_0x7198 = 3;
                    else if (SELECT_PLAYER.battleNum[Game.mode] == 0)
                        Game.field_0x7198 = 0;
                    else
                        Game.field_0x7198 = 1;
                    break;
                }
            } else {
                diffStep = DIFF_SELECT;
                difficulty = 1;
                ssWk[55].request = 1;
                ssWk[55].action = SS_OFF;
                ssWk[58].request = 1;
                ssWk[58].action = SS_OFF;
                ssWk[59].request = 1;
                ssWk[59].action = SS_OFF;
                SetupDiffParts(Game.data.difficultyNum);
                Game.field_0x7198 = 0;
            }
        } else if (isCancel == 1) {
            EraseDiffObject();
            moveStep = MOVE_PL;
            diffStep = DIFF_CONTINUE;
            disp_whole = 1;
        }
        break;
    case DIFF_SELECT:
        select_DIFFICULTY_sub(Game.data.difficultyNum, Game.data.difficultyNum);
        if (isOk == 1) {
            diffStep = DIFF_NEW_END;
            SELECT_PLAYER.difficulty[Game.mode] = difficulty;
        } else if (isCancel == 1) {
            if (Game.field_0x711e[Game.selectPlayerNo] != 1 && Game.save.player[plNo].difficulty[Game.mode] != DIFFICULTY_NONE) {
                diffStep = DIFF_CONTINUE;
                difficulty = 1;
                EraseDiffObject();
                SetupDiffParts(DIFF_PARTS_CONTINUE);
            } else {
                EraseDiffObject();
                moveStep = MOVE_PL;
                diffStep = DIFF_CONTINUE;
                disp_whole = 1;
            }
        }
        break;
    case DIFF_CONTINUE_END:
        step = STEP_RELEASE;
        moveStep = MOVE_START;
        isReturnTitle = 0;
        if (Game.gameMode == cGame::GAME_MODE_STORY)
            Game.set_routine_1_next(cGame::R1_STAGE_SELECT);
        break;
    case DIFF_NEW_END:
        step = STEP_RELEASE;
        moveStep = MOVE_START;
        isReturnTitle = 0;
        if (Game.gameMode == cGame::GAME_MODE_STORY)
            Game.set_routine_1_next(cGame::R1_STAGE_SELECT);
        RenewalPLDataPS();
        SELECT_PLAYER.difficulty[Game.mode] = difficulty;
        Game.field_0x7198 = 0;
        break;
    }
    move_ss_work();
}

/* select_DIFFICULTY_F__13cPlayerSelect */
void cPlayerSelect::select_DIFFICULTY_F()
{
    int isOk = 0;

    select_DIFFICULTY_F_sub();
    if (pad.trg & SCE_PADRdown) {
        isOk = 1;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
    }
    move_ss_work();
    if (isOk == 1) {
        SELECT_PLAYER.difficulty[Game.mode] = difficulty;
        step = STEP_RELEASE;
        moveStep = MOVE_START;
        isReturnTitle = 0;
        Game.set_routine_1_next(cGame::R1_WEAPON_SELECT);
        Game.selectStage = stageNo;
        Game.roomNo = convert_stage_to_stage_data[stageNo];
        Game.selectRoom = convert_stage_to_stage_data[stageNo];
        RenewalPLDataPSF();
        SELECT_PLAYER.difficulty[Game.mode] = difficulty;
        SetupOmikujiType();
        SELECT_PLAYER.field_0x00c[Game.mode] = convert_stage_to_EMID_data[stageNo];
        SELECT_PLAYER.warNum[Game.mode] = Setup_BattleCounter(SELECT_PLAYER.difficulty[Game.mode]);
    } else if (pad.trg & SCE_PADRup) {
        for (s16 i = 0; i < 12; i++) {
            ssWk[PART_DIFF_F_BACK + i].request = 1;
            ssWk[PART_DIFF_F_BACK + i].action = SS_OFF;
            ssWk[PART_DIFF_F_BACK + i].timer = 0;
        }
        ssWk[PART_DIFF_F_CURSOR].request = 1;
        ssWk[PART_DIFF_F_CURSOR].action = SS_OFF;
        ssWk[PART_DIFF_F_CURSOR].timer = 0;
        disp_whole = 1;
        ssWk[PART_FREE_STAGE_ON].request = 1;
        ssWk[PART_FREE_STAGE_ON].action = SS_OFF;
        ssWk[PART_STAGE_CURSOR].action = SS_ON;
        ssWk[PART_STAGE_NO].action = SS_ON;
        moveStep = MOVE_FREE_STAGE;
        ssWk[PART_FREE_PL_ON].request = 1;
        ssWk[PART_FREE_PL_ON].action = SS_ON;
        ssWk[PART_FREE_PL_ON].timer = 0;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    }
}

/* select_PL__13cPlayerSelect */
void cPlayerSelect::select_PL()
{
    VEC gauge;
    int bit;
    s16 i;

    if (repeatPad & (SCE_PADLright | SCE_PADLleft)) {
        if (repeatPad & SCE_PADLright) {
            CURSOR_NEXT(SCE_PADLright, PART_RIGHT)
        } else if (repeatPad & SCE_PADLleft) {
            CURSOR_BACK(SCE_PADLleft, PART_LEFT)
        }
        for (i = 5; i < 13; i++)
            ssWk[i].action = SS_CHANGE;
        for (int k = 0; k < PLAYER_MAX; k++)
            ssWk[PART_PL + k].action = SS_OFF;
        ssWk[PART_PL + plNo].action = SS_ON;
        GAUGE_SET(gauge);
        ssWk[PART_PL + plNo].action = SS_ON;
        SetupEffect(&ssWk[PART_PICTURE], EFFECT_PL, 11, plNo);
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
}

/* select_PLF__13cPlayerSelect */
void cPlayerSelect::select_PLF()
{
    int bit;
    s16 i;

    if (repeatPad & (SCE_PADLdown | SCE_PADLup)) {
        if (repeatPad & SCE_PADLdown) {
            CURSOR_NEXT(SCE_PADLdown, PART_FREE_DOWN)
        } else if (repeatPad & SCE_PADLup) {
            CURSOR_BACK(SCE_PADLup, PART_FREE_UP)
        }
        for (i = 7; i < 14; i++)
            ssWk[i].action = SS_CHANGE;
        for (i = 22; i < 38; i++)
            ssWk[i].action = SS_OFF;
        ssWk[PART_FREE_PL + plNo].action = SS_ON;
        SetupEffect(&ssWk[PART_FREE_PICTURE], EFFECT_PL, 11, plNo);
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
}

/* PickupPadData__13cPlayerSelect */
/* The arrow button of this frame; only one counts. */
int cPlayerSelect::PickupPadData()
{
    if (repeatPad & SCE_PADLup)
        return SCE_PADLup;
    if (repeatPad & SCE_PADLdown)
        return SCE_PADLdown;
    if (repeatPad & SCE_PADLleft)
        return SCE_PADLleft;
    if (repeatPad & SCE_PADLright)
        return SCE_PADLright;
    return 0;
}

/* move_ss_work__13cPlayerSelect */
/* Moves the parts of the list and makes a new one of those that go on. */
void cPlayerSelect::move_ss_work()
{
    VEC xywh;
    u8 no;

    SetupPlusParameter();
    moveListPtr = moveList;
    for (no = 0; no < PART_MAX; no++) {
        moveListOld[no] = moveList[no];
        moveList[no] = 0xFF;
    }
    moveListOldPtr = moveListOld;
    do {
        no = *moveListOldPtr;
        if (no == 0xFF)
            break;
        SSWk *wk = &ssWk[no];
        ss_w_transcation(wk);
        switch (wk->polyKind) {
        default:
            ss_w_get_XYWH(wk, xywh);
            xywh[0] = wk->x + bgWk[wk->bgNo].x;
            xywh[1] = wk->y + bgWk[wk->bgNo].y;
            xywh[2] = wk->w;
            xywh[3] = wk->h;
            ss_w_set_XYWH(wk, xywh);
            break;
        case SS_POLY_MSG:
        case SS_POLY_MSG_2:
        case SS_POLY_MSG_3:
            break;
        }
        if (wk->use == 1) {
            *moveListPtr = no;
            moveListPtr++;
        }
        moveListOldPtr++;
    } while (1);
}

/* ss_w_setup_init_data__13cPlayerSelectP9SS_W_DATA */
void cPlayerSelect::ss_w_setup_init_data(SS_W_DATA *data)
{
    u16 num[100];
    int k;
    s16 i;

    for (k = 0; k < 100; k++)
        num[k] = 0;
    for (k = 0; k < PART_MAX; k++)
        moveList[k] = 0xFF;
    moveListPtr = moveList;
    i = 0;
    do {
        if (data->polyKind == SS_POLY_END)
            break;
        ssWk[i].no = i;
        ssWk[i].use = 1;
        ssWk[i].polyKind = data->polyKind;
        ssWk[i].type = data->type;
        ssWk[i].kind = data->kind;
        ssWk[i].timer = data->timer;
        ssWk[i].polyNo = num[data->polyKind];
        ssWk[i].dataNo = data->dataNo;
        *moveListPtr = i;
        moveListPtr++;
        partNum++;
        num[data->polyKind]++;
        i++;
        data++;
    } while (1);
}

/* move_XY__13cPlayerSelectP4SSWk */
/* Returns 0 when the part is where it should go. */
int cPlayerSelect::move_XY(SSWk *wk)
{
    u8 rest = 2;

    wk->x += wk->speedX;
    wk->y += wk->speedY;
    wk->speedX += wk->addX;
    wk->speedY += wk->addY;
    if (wk->speedX > 0.0f) {
        if (wk->x >= wk->targetX) {
            wk->x = wk->targetX;
            rest--;
        }
    } else {
        if (wk->x <= wk->targetX) {
            wk->x = wk->targetX;
            rest--;
        }
    }
    if (wk->speedY > 0.0f) {
        if (wk->y >= wk->targetY) {
            wk->y = wk->targetY;
            rest--;
        }
    } else {
        if (wk->y <= wk->targetY) {
            wk->y = wk->targetY;
            rest--;
        }
    }
    ss_w_update(wk->polyKind, wk->polyNo);
    return rest;
}

/* ss_w_prog_type02__13cPlayerSelectP4SSWk */
/* The small pictures of the characters around the cursor; kind: how far to the right of it, 0xFF = to the left. */
void cPlayerSelect::ss_w_prog_type02(SSWk *wk)
{
    static int texNo;
    static int texTop;

    switch (wk->step) {
    case 1:
        if (wk->action != SS_CHANGE)
            break;
    case 0:
        wk->action = SS_ON;
        wk->step = 1;
        texNo = wk->kind;
        if (wk->kind == 0xFF) {
            if (cursor == 0)
                texNo = Game.ConvertPLID(CURSOR_MAX - 1);
            else
                texNo = Game.ConvertPLID(cursor - 1);
        } else {
            s16 no = cursor + wk->kind;
            if (no >= CURSOR_MAX)
                no -= CURSOR_MAX;
            texNo = Game.ConvertPLID(no);
        }
        if (wk->kind != 0) {
            int bit = 1 << Game.ConvertPLID2(texNo);
            if (Game.data.usablePlayer & bit)
                SetupDark(wk, 0.6f);
            else
                FadeOut_Alpha(wk, 0.0f);
        } else {
            SetupDark(wk, 1.0f);
        }
        if (Game.gameMode == cGame::GAME_MODE_STORY)
            texTop = 6;
        else
            texTop = 2;
        texNo += texTop;
        poly4FT[wk->polyNo]->SetVramInfo(texNo);
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    }
}

/* ss_w_prog_type03__13cPlayerSelectP4SSWk */
/* A copy of the cursor that grows out of it and gets brighter, again and again. */
void cPlayerSelect::ss_w_prog_type03(SSWk *wk)
{
    VEC rgba;
    f32 *data;
    s16 i;

    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            return;
        wk->step = 1;
        CURSOR_EFFECT_START(wk);
        break;
    case 1:
        wk->disp = 1;
        wk->step = 2;
        wk->pos = ssWk[PART_STAGE_CURSOR].pos;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
        break;
    case 2:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
            return;
        }
        wk->pos = ssWk[PART_STAGE_CURSOR].pos;
        poly4FT[wk->polyNo]->GetRgba(rgba);
        for (i = 0; i < 3; i++)
            rgba[i] += cursor_effect_data2[0];
        for (i = 0; i < 3; i++) {
            if (rgba[i] > 128.0f)
                rgba[i] = 0.0f;
        }
        poly4FT[wk->polyNo]->SetRgba(rgba);
        break;
    }
    if (move_widthXY(wk) == 0) {
        CURSOR_EFFECT_START(wk);
        poly4FT[wk->polyNo]->GetRgba(rgba);
        for (int k = 0; k < 3; k++)
            rgba[k] = 0.0f;
        poly4FT[wk->polyNo]->SetRgba(rgba);
    }
}

/* ss_w_prog_type05__13cPlayerSelectP4SSWk */
/* Gets darker and brighter by turns. */
void cPlayerSelect::ss_w_prog_type05(SSWk *wk)
{
    if (wk->request == 1 && wk->action == SS_OFF)
        wk->step = 1;
    switch (wk->step) {
    case 0:
        if (wk->request != 0 && wk->action != SS_OFF) {
            wk->timer--;
            if (wk->timer <= 0) {
                wk->step++;
                if (wk->action != SS_FADE_IN)
                    FadeOut_Alpha(wk, 128.0f);
            }
        }
        break;
    case 1:
        switch (wk->action) {
        case SS_CHANGE:
            wk->action = SS_OFF;
            wk->timer = 0;
            wk->step = 2;
            wk->alphaSpeed = 1.6f;
            wk->alphaMax = 32.0f;
            wk->alpha = 128.0f;
            FadeOut_Alpha(wk, 128.0f);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->timer = 0;
            wk->action = SS_ON;
            wk->disp = 1;
            wk->step = 3;
            wk->alpha = 32.0f;
            wk->alphaSpeed = 1.6f;
            wk->alphaMax = 128.0f;
            FadeOut_Alpha(wk, 128.0f);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_ON:
            if (wk->disp == 0) {
                wk->disp = 1;
                FadeOut_Alpha(wk, 128.0f);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                if (wk->kind == 99)
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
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
        wk->timer--;
        if (wk->timer <= 0) {
            wk->alpha -= wk->alphaSpeed;
            wk->timer = 1;
            if (wk->alpha <= wk->alphaMax) {
                wk->step = 3;
                wk->alpha = wk->alphaMax;
                FadeOut_Alpha(wk, wk->alpha);
                wk->alphaMax = 128.0f;
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    case 3:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->alpha += wk->alphaSpeed;
            wk->timer = 1;
            if (wk->alpha >= wk->alphaMax) {
                wk->step = 2;
                wk->alpha = wk->alphaMax;
                FadeOut_Alpha(wk, wk->alpha);
                wk->alphaMax = 32.0f;
            } else {
                FadeOut_Alpha(wk, wk->alpha);
            }
        }
        break;
    }
}

/* ss_w_prog_type06__13cPlayerSelectP4SSWk */
/* A stage on the map: dark when the cursor is not on it, black when it was not won. */
void cPlayerSelect::ss_w_prog_type06(SSWk *wk)
{
    VEC rgba;
    s16 i;
    int k;
    int bit;

    switch (wk->step) {
    case 0:
        wk->step = 1;
        wk->disp = 1;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
    case 1:
        bit = 1 << wk->kind;
        if (wk->kind != stageNo) {
            if (!(clearStage & bit)) {
                for (k = 0; k < 3; k++)
                    rgba[k] = kari_type06_data[1] * 127.0f;
                rgba[3] = 0.0f;
            } else {
                for (i = 0; i < 3; i++)
                    rgba[i] = kari_type06_data[0] * 127.0f;
                rgba[3] = 127.0f;
            }
        } else {
            if (!(clearStage & bit)) {
                for (k = 0; k < 3; k++)
                    rgba[k] = kari_type06_data[1] * 127.0f;
                rgba[3] = 0.0f;
            } else {
                for (k = 0; k < 4; k++)
                    rgba[k] = 127.0f;
            }
        }
        break;
    }
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* ss_w_prog_type07__13cPlayerSelectP4SSWk */
/* The lord of the stage under the cursor. */
void cPlayerSelect::ss_w_prog_type07(SSWk *wk)
{
    VEC uv;
    f32 w;
    f32 h;
    s8 no;

    switch (wk->step) {
    case 0:
        if (wk->action != SS_OFF) {
            wk->disp = 1;
            if (wk->kind == 1) {
                wk->step = 2;
                STAGE_BOSS_UV(wk, 19);
            } else {
                wk->step = 1;
            }
        }
        break;
    case 1:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->subStep = 0;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        } else {
            int bit = 1 << stageNo;
            if (isAllStage == 0 && (clearStage & ~FreeModeMaskStageData[plNo] & bit))
                no = 18;
            else if (!(clearStage & bit))
                no = 20;
            else if (stageNo == 17)
                no = 17;
            else
                no = stageNo;
            STAGE_BOSS_UV(wk, no);
        }
        break;
    case 2:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* ss_w_prog_type08__13cPlayerSelectP4SSWk */
/* Moves away on demand and is back at its place at once. */
void cPlayerSelect::ss_w_prog_type08(SSWk *wk)
{
    switch (wk->step) {
    case 0:
        if (wk->action != SS_OFF) {
            wk->timer--;
            if (wk->timer < 0) {
                wk->disp = 1;
                wk->step++;
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
            }
        }
        break;
    case 1:
        switch (wk->action) {
        case SS_ON:
            break;
        case SS_OFF:
            wk->timer--;
            if (wk->timer < 0) {
                wk->step = 0;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        case SS_CHANGE:
            wk->timer--;
            if (wk->timer < 0) {
                wk->step++;
                wk->targetX = ps_type08_speed_data[wk->kind].targetX;
                wk->targetY = ps_type08_speed_data[wk->kind].targetY;
                wk->speedX = ps_type08_speed_data[wk->kind].speedX;
                wk->speedY = ps_type08_speed_data[wk->kind].speedY;
                wk->addX = ps_type08_speed_data[wk->kind].addX;
                wk->addY = ps_type08_speed_data[wk->kind].addY;
                /* the old place */
                wk->speedW = wk->x;
                wk->speedH = wk->y;
            }
            break;
        }
        break;
    case 2:
        if (move_XY(wk) == 0) {
            wk->x = wk->speedW;
            wk->y = wk->speedH;
            wk->step = 1;
            wk->action = SS_ON;
        }
        break;
    }
}

/* ss_w_prog_type09__13cPlayerSelectP4SSWk */
/* The cursor on the map. */
void cPlayerSelect::ss_w_prog_type09(SSWk *wk)
{
    VEC xywh;

    switch (wk->step) {
    case 0:
        if (wk->action != SS_OFF) {
            wk->step = 1;
            wk->disp = 1;
            wk->x = PS_CursorPosData[stageNo][0];
            wk->y = PS_CursorPosData[stageNo][1];
        }
        break;
    case 1:
        if (wk->action == SS_OFF) {
            wk->step = 0;
            wk->disp = 0;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        } else {
            wk->x = PS_CursorPosData[stageNo][0];
            wk->y = PS_CursorPosData[stageNo][1];
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    }
}

/* ss_w_prog_type51__13cPlayerSelectP4SSWk */
/* A number of the character: level, experience, life, attack, defence, countries. */
void cPlayerSelect::ss_w_prog_type51(SSWk *wk)
{
    cDrawNumber *number;
    PS_NUMERICAL_DATA *data;
    int value;
    u8 level = Game.data.player[plNo].level;

    if (plNo != plNoOld)
        countryNum = Game.data.player[plNo].countryNum;
    if (Game.gameMode == cGame::GAME_MODE_FREE) {
        if (Game.freeLevel[plNo] != 0xFF)
            level = Game.freeLevel[plNo];
    }
    number = &wk->number;
    number->initFrame();
    data = &ps_numerical_pos_data[wk->kind];
    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        wk->timer--;
        if (wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        if (wk->kind == 5)
            countryNum = Game.data.player[plNo].countryNum;
        if (Game.gameMode == cGame::GAME_MODE_FREE)
            number->init(&texManager, 47, data->polyNum, 12, 16, 0, NULL, NUM_TEX_10);
        else
            number->init(&texManager, 24, data->polyNum, 12, 16, 0, NULL, NUM_TEX_10);
    case 1:
        if (wk->action == SS_OFF) {
            wk->disp = 0;
            wk->step = 0;
            number->drawOff();
            number->release();
        } else {
            switch (wk->kind) {
            case 0:
            case 8:
                value = level + 1;
                break;
            case 1:
                value = Game.levelData[plNo][level].comboStockMax + 1;
                break;
            case 2:
                value = Game.levelData[plNo][level].param.life + Game.plusTotal.life;
                break;
            case 3:
                value = Game.levelData[plNo][level].param.attack + Game.plusTotal.attack;
                break;
            case 4:
                value = Game.levelData[plNo][level].param.defence + Game.plusTotal.defence;
                break;
            case 5:
                value = countryNum;
                break;
            case 7:
                value = COUNTRY_MAX;
                break;
            }
            VEC rgba;
            rgba = ps_letter_color_data[data->color];
            number->drawInt(value, data->x + bgWk[wk->bgNo].oldXY[0][0], data->y + bgWk[wk->bgNo].oldXY[0][1], data->scaleX, data->scaleY, rgba, data->pri, data->right, data->digits, data->center, NULL, 0);
        }
        break;
    }
}

/* ss_auto_repeat__13cPlayerSelect */
/* The left stick counts as the arrow buttons; a button that is held repeats. */
void cPlayerSelect::ss_auto_repeat()
{
    enum
    {
        STICK_MIN = 100,
        TIME_FIRST = 40,
        TIME_NEXT = 8,
        ARROWS = SCE_PADLup | SCE_PADLdown | SCE_PADLleft | SCE_PADLright
    };
    u32 on = 0;
    u32 stick = 0;

    pad = Sys.pad[PAD_1];
    if (Sys.pad[PAD_1].leftY > STICK_MIN) {
        stick = SCE_PADLup;
        on = SCE_PADLup;
    } else if (Sys.pad[PAD_1].leftY < -STICK_MIN) {
        stick = SCE_PADLdown;
        on = SCE_PADLdown;
    }
    if (Sys.pad[PAD_1].leftX > STICK_MIN) {
        stick = SCE_PADLright;
        on = SCE_PADLright;
    } else if (Sys.pad[PAD_1].leftX < -STICK_MIN) {
        stick = SCE_PADLleft;
        on = SCE_PADLleft;
    }
    on |= pad.on & ARROWS;
    if (!(on & ARROWS)) {
        repeatStep = 0;
        repeatPad = pad.trg;
        repeatTimer = 0;
    } else {
        switch (repeatStep) {
        case 0:
            repeatStep++;
            repeatPad = on;
            repeatTimer = TIME_FIRST;
            break;
        case 1:
            repeatTimer--;
            if (repeatTimer <= 0) {
                repeatPad = stick | pad.on;
                repeatTimer = TIME_NEXT;
            } else {
                repeatPad = pad.trg;
            }
            break;
        }
    }
}

/* SetupDiffParts_F__13cPlayerSelectUc */
/* The same in the free mode. */
void cPlayerSelect::SetupDiffParts_F(u8 kind)
{
    ssWk[PART_DIFF_F_CURSOR].request = 1;
    ssWk[PART_DIFF_F_CURSOR].action = SS_FADE_IN;
    ssWk[PART_DIFF_F_CURSOR].timer = 0;
    PART_ON(PART_DIFF_F_BACK);
    disp_whole = 0;
    switch (kind) {
    case 2:
        for (kind = 0; kind < 4; kind++) {
            PART_ON(64 + kind);
        }
        break;
    case 3:
        for (kind = 0; kind < 5; kind++) {
            PART_ON(68 + kind);
            PART_POS(68 + kind, DiffPartsFPosData[kind]);
        }
        break;
    case 4:
        for (kind = 0; kind < 6; kind++) {
            PART_ON(68 + kind);
        }
        break;
    }
    SetupDiffCursor1stPos(difficulty);
}

/* SetupDiffCursor1stPos__13cPlayerSelectUc */
void cPlayerSelect::SetupDiffCursor1stPos(u8 no)
{
    u8 kind = Game.data.difficultyNum - 2;

    if (Game.gameMode == cGame::GAME_MODE_STORY) {
        PART_POS(PART_DIFF_CURSOR, PS_Dcursor_PosData[kind][no]);
    } else {
        PART_POS(PART_DIFF_F_CURSOR, PSF_Dcursor_PosData[kind][no]);
    }
}

/* ControlAsyncLoad__13cPlayerSelect */
/* Loads the big pictures of all characters, one after the other, from the chosen one on, and draws the one that is there. */
void cPlayerSelect::ControlAsyncLoad()
{
    enum
    {
        STEP_START = 0,
        STEP_REQUEST = 1,
        STEP_LOAD = 2,
        STEP_ALL = 3,
        TEX_TOP = 4,
        PRIORITY = 9
    };
    SSWk *wk;

    grIdStrManager->InitFrame();
    wk = &ssWk[PART_PICTURE];
    if (Game.gameMode == cGame::GAME_MODE_FREE)
        wk = &ssWk[PART_FREE_PICTURE];
    dispPlNo = plNo;
    switch (loadWk.step) {
    case STEP_START:
        loadWk.subStep = 0;
        loadWk.request = 0;
        loadNum = 0;
        if (Game.gameMode == cGame::GAME_MODE_FREE)
            loadNo = Game.playerId[1];
        else
            loadNo = Game.playerId[0];
        loadNo--;
        if (loadNo < 0)
            loadNo = 0;
        loadCount = 0;
        for (int i = 0; i < 23; i++)
            complete_whole[i] = 0;
        asyncLoad.init();
    case STEP_REQUEST:
        loadWk.step = STEP_LOAD;
        asyncLoad.registTexture(PS_load_tex_data[loadNo].fileNo, PS_load_tex_data[loadNo].texNo, PRIORITY);
        break;
    case STEP_LOAD:
        asyncLoad.loading();
        if (asyncLoad.isLoadEnd(PS_load_tex_data[loadNo].texNo) == 1) {
            complete_whole[PS_load_tex_data[loadNo].plNo] = 1;
            loadNo++;
            loadNum++;
            if (loadNo >= LOAD_MAX)
                loadNo = 0;
            loadCount++;
            if (loadCount >= LOAD_MAX)
                loadWk.step = STEP_ALL;
            else
                loadWk.step = STEP_REQUEST;
        }
        break;
    }
    if (loadWk.subStep == 0 && disp_whole && complete_whole[dispPlNo]) {
        PolyData poly = loadId.getPolyDataID(wk->dataNo)->poly;
        asyncLoad.RegistPoly(dispPlNo + TEX_TOP, &poly);
    }
    if (loadWk.step != STEP_ALL)
        Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
}

/* BlackOut__13cPlayerSelect */
void cPlayerSelect::BlackOut()
{
    enum
    {
        ALPHA_MAX = 127,
        MUSIC_FADE_TIME = 40,
        MUSIC_TIME = 45
    };
    f32 pos[4][4];

    switch (blackOut.step) {
    case SSBlackOut::STEP_NONE:
        return;
    case SSBlackOut::STEP_INIT:
        blackOut.step = SSBlackOut::STEP_FADE;
        if (blackOut.kind == SSBlackOut::KIND_DARK) {
            blackOut.timer = 0;
            blackOut.alpha = 0;
            blackOut.speed = 16;
            if (Adx.getChannelByPurpose(cADX::PURPOSE_BGM) != cADX::CHANNEL_NONE) {
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, MUSIC_FADE_TIME, -1.0f);
                blackOut.musicTimer = MUSIC_TIME;
            }
            if (isStopEvent) {
                if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) != cADX::CHANNEL_NONE) {
                    Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_EVENT), cADX::FADE_OUT, MUSIC_FADE_TIME, -1.0f);
                    blackOut.musicTimer = MUSIC_TIME;
                }
            }
        } else {
            blackOut.timer = 0;
            blackOut.alpha = ALPHA_MAX;
            blackOut.speed = -4;
        }
        break;
    case SSBlackOut::STEP_FADE:
        blackOut.musicTimer--;
        switch (blackOut.kind) {
        case SSBlackOut::KIND_DARK:
            blackOut.timer--;
            if (blackOut.timer <= 0) {
                blackOut.timer = 1;
                blackOut.alpha += blackOut.speed;
                if (blackOut.alpha >= ALPHA_MAX) {
                    blackOut.alpha = ALPHA_MAX;
                    blackOut.timer = 15;
                    blackOut.step++;
                }
            }
            break;
        case SSBlackOut::KIND_BRIGHT:
            if (blackOut.state == SSBlackOut::STATE_START) {
                blackOut.timer--;
                if (blackOut.timer <= 0) {
                    blackOut.timer = 1;
                    blackOut.alpha += blackOut.speed;
                    if (blackOut.alpha <= 0) {
                        blackOut.alpha = 0;
                        blackOut.timer = 0;
                        blackOut.state = SSBlackOut::STATE_WAIT;
                        blackOut.step++;
                    }
                }
            }
            break;
        }
        break;
    case SSBlackOut::STEP_WAIT:
        blackOut.timer--;
        blackOut.musicTimer--;
        if (blackOut.timer <= 0 && blackOut.musicTimer <= 0) {
            blackOut.state = SSBlackOut::STATE_END;
            blackOut.step = BLACK_OUT_END;
        }
        break;
    }
    pos[0][0] = -10.0f;
    pos[0][1] = -10.0f;
    pos[0][2] = 65535.0f;
    pos[0][3] = 1.0f;
    pos[1][0] = 522.0f;
    pos[1][1] = -10.0f;
    pos[1][2] = 65535.0f;
    pos[1][3] = 1.0f;
    pos[2][0] = -10.0f;
    pos[2][1] = 234.0f;
    pos[2][2] = 65535.0f;
    pos[2][3] = 1.0f;
    pos[3][0] = 522.0f;
    pos[3][1] = 234.0f;
    pos[3][2] = 65535.0f;
    pos[3][3] = 1.0f;
    Draw_Poly_2d(pos, blackOut.alpha << 24);
}

/* SetupOmikujiType__13cPlayerSelect */
/* Draws the lot that decides about the real difficulty when the extra one is chosen. */
void cPlayerSelect::SetupOmikujiType()
{
    if (SELECT_PLAYER.difficulty[Game.mode] == DIFFICULTY_EXTRA) {
        int rnd = Rnd();
        for (s16 i = 0;; i++) {
            if (i >= 7)
                break;
            if ((u16)rnd < TresureITEMOmikujiData[i].rate) {
                Game.omikujiType = TresureITEMOmikujiData[i].type;
                break;
            }
        }
    } else {
        Game.omikujiType = 6;
    }
    SELECT_PLAYER.difficultyExtra[Game.mode] = OmikujiDiffData[Game.omikujiType];
}

/* Setup1stStageCursor__13cPlayerSelectUi */
/* The cursor begins on the first stage that was won. */
void cPlayerSelect::Setup1stStageCursor(u32 mask)
{
    u32 bit = 1;

    if (clearStageNum != 0) {
        for (s16 i = 0; i < CURSOR_STAGE_MAX; i++) {
            if (mask & bit) {
                stageNo = i;
                stageCursor = InsideCursorNo[i];
                return;
            }
            bit <<= 1;
        }
    } else {
        stageNo = 0;
        stageCursor = 3;
    }
}
