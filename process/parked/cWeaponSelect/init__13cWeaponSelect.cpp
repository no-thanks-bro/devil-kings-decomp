/* 97.7%: flow, calls and counts are right. Stuck: 25 places of order and registers.
   - The loop over field_0x10 keeps all its constants inside and is entered in its middle; for, while (1), for (;;), do while (1), continue, a bool or a
     local for the test all take them out (73%), a plain goto loop is not aligned (82%). Only the jump into the do loop below has the game's blocks: FAKE until the real form is found.
   - set_wepBaseData_ID(): 0x78 needs $a3, gets $v1; top and msgManager come behind i = 0 in the game, in ours in front of it
     (five orders of the three statements: the same code).
   - work[12], [63], [77]: the first byte that is stored must be work[12].action, then 63, 77, 12. 72 orders tried; next: 12.action first or last with 77.timer in other places. */
void cWeaponSelect::init()
{
    VEC xywh;
    cMsgManager *msgManager;
    SSWk *top;
    SSWk *wk;
    s16 i;

    blackOut.step = SSBlackOut::STEP_INIT;
    blackOut.kind = SSBlackOut::KIND_BRIGHT;
    blackOut.state = SSBlackOut::STATE_WAIT;
    blackOut.isMovie = 1;
    for (i = 0; i < PL_WEAPON_MAX; i++) {
        int level = Game.data.player[Game.selectPlayerNo].weaponLevel[i];
        Game.weaponData[Game.selectPlayerNo][i].level = level;
    }
    PlCtrl.set_wepBaseData_ID(Game.selectPlayerNo, Game.weaponData[Game.selectPlayerNo]);
    top = work;
    msgManager = &this->msgManager;
i = 0;
goto check;
do {
Game.data.player[Game.selectPlayerNo].field_0x015[i] = 1;
i++;
check:;
} while (i < Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].field_0x10);

    commonInit();
    Sys.work = Sys.workNow;
    Set_bg_mode(1, 0, 0, 0);
    ss_w_setup_init_data();
    cVram_work.initIDMap();
    texManager.clear();
    for (i = 0; i < WORK_MAX; i++) {
        if (work[i].use == 1) {
            switch (work[i].polyKind) {
            case SS_POLY_4F:
                poly4F[work[i].polyNo] = grIdDrawManager->ReqIdPoly4F();
                break;
            case SS_POLY_4FT:
                poly4FT[work[i].polyNo] = grIdDrawManager->ReqIdPoly4FT();
                break;
            case SS_POLY_4G:
                poly4G[work[i].polyNo] = grIdDrawManager->ReqIdPoly4G();
                break;
            case SS_POLY_4GT:
                poly4GT[work[i].polyNo] = grIdDrawManager->ReqIdPoly4GT();
                break;
            }
        } else {
            break;
        }
    }
    if (loadId.load(FILE_WEAPON_SELECT_ID)) {
        texManager.init(loadId.getTexHeader()->num);
        loadId.setNoLoadTexture(TEX_STAGE);
        loadId.setNoLoadTexture(TEX_LORD);
        loadId.setNoLoadTexture(TEX_PL_NAME);
        loadId.setNoLoadTexture(TEX_PL);
        loadId.loadReplaceTexture(TEX_STAGE, Game.selectRoom + TEX_STAGE, &texManager);
        if (Game.selectRoom == 17)
            loadId.loadReplaceTexture(TEX_LORD, TEX_LORD_17, &texManager);
        else
            loadId.loadReplaceTexture(TEX_LORD, Game.selectRoom + TEX_LORD, &texManager);
        loadId.loadReplaceTexture(TEX_PL_NAME, Game.selectPlayerNo + TEX_PL_NAME - 1, &texManager);
        loadId.loadReplaceTexture(TEX_PL, Game.selectPlayerNo + TEX_PL - 1, &texManager);
    }
    loadId.setNoLoadTexture(TEX_STAGE);
    loadId.settingTexManager(&texManager, true);
    wk = top;
    for (i = 0; i < WORK_MAX; i++) {
        if (wk->use == 1) {
            switch (wk->polyKind) {
            case SS_POLY_MSG:
            case SS_POLY_MSG_2:
            case SS_POLY_MSG_3:
                break;
            default:
                ss_w_SetTex(wk);
                ss_w_Poly(loadId, wk);
                ss_w_update(wk->polyKind, wk->polyNo);
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                ss_w_get_XYWH(wk, xywh);
                wk->pos.x = xywh[0];
                wk->pos.y = xywh[1];
                wk->w = xywh[2];
                wk->h = xywh[3];
                poly4FT[wk->polyNo]->GetRgba(wk->rgba);
                break;
            }
        } else {
            break;
        }
        wk++;
    }
    msgManager->init(0);
    msgManager->priority = 4;
    msgManager->loadTex(FILE_MSG_TEX, FILE_MSG_TEX + 1, FILE_MSG_TEX + 2, FILE_MSG_TEX + 3, FILE_MSG_TEX + 4, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msgManager->loadExternalFont(LANGUAGE_ENGLISH);
    msgManager->loadMsgData(FILE_MSG, FILE_MSG + 1, FILE_MSG + 2, FILE_MSG + 3);
    texManager.registTexure(2, texManager.getRegistNum(), 9);
    for (i = 1; i < 8; i++)
        cursors[i] = 0;
    cursors[0] = MENU_START;
    for (i = 0; i < MENU_MAX; i++)
        work[WORK_MENU_ON + i].action = SS_OFF;
    for (i = 0; i < MENU_MAX; i++)
        work[WORK_MENU_TEXT + i].action = SS_OFF;
    work[63].action = SS_ON;
    work[63].timer = 0;
    work[12].action = SS_ON;
    work[12].request = 1;
    work[12].timer = 0;
    work[77].action = SS_ON;
    work[77].timer = 1;
    for (i = 0; i < RYUHA_USE_MAX; i++) {
        if (Game.data.player[Game.selectPlayerNo].ryuha[i] != RYUHA_NONE) {
            work[WORK_TECH + i].action = SS_ON;
            work[WORK_TECH + i].timer = 0;
            work[WORK_TECH_NAME + i].action = SS_ON;
            work[WORK_TECH_NAME + i].timer = 0;
        } else {
            work[WORK_TECH + i].action = SS_OFF;
            work[WORK_TECH_NAME + i].request = 1;
            work[WORK_TECH_NAME + i].action = SS_OFF;
        }
    }
    work[62].action = SS_ON;
    work[62].timer = 0;
    work[161].action = SS_ON;
    work[161].timer = 0;
    work[162].action = SS_ON;
    work[162].timer = 0;
    work[163].action = SS_ON;
    work[163].timer = 0;
    work[WORK_MENU_ON + menuCursor].action = SS_ON;
    work[WORK_MENU_ON + menuCursor].timer = 0;
    work[WORK_MENU_TEXT + menuCursor].action = SS_ON;
    work[WORK_MENU_TEXT + menuCursor].timer = 0;
    work[91].action = SS_ON;
    work[91].timer = 0;
    for (i = 0; i < 3; i++) {
        work[104 + i].action = SS_ON;
        work[104 + i].timer = 0;
    }
    work[94].action = SS_ON;
    work[94].timer = 0;
    for (i = 0; i < Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].field_0x10; i++) {
        work[67 + i].action = SS_ON;
        work[67 + i].timer = 0;
    }
    for (i = 0; i < 2; i++) {
        work[27 + i].action = SS_ON;
        work[27 + i].timer = 0;
    }
    for (i = 0; i < PL_WEAPON_MAX; i++) {
        if (Game.data.player[Game.selectPlayerNo].weaponLevel[i]) {
            work[29 + i].action = SS_ON;
            work[29 + i].timer = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        work[156 + i].action = SS_ON;
        work[156 + i].timer = 1;
    }
    for (i = 0; i < 2; i++) {
        work[145 + i].action = SS_ON;
        work[145 + i].timer = 1;
    }
    for (i = 0; i < PLUS_ITEM_MAX; i++) {
        work[59 + i].action = SS_ON;
        work[59 + i].timer = 0;
    }
    for (i = 0; i < LIST_ROW_MAX; i++) {
        work[15 + i].action = SS_ON;
        work[15 + i].timer = 0;
    }
    for (i = 0; i < PL_WEAPON_MAX; i++) {
        if (Game.data.player[Game.selectPlayerNo].weaponLevel[i]) {
            work[WORK_WEAPON + i].action = SS_ON;
            work[WORK_WEAPON + i].timer = 0;
            work[176 + i].action = SS_ON;
            work[176 + i].timer = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        work[136 + i].action = SS_ON;
        work[136 + i].timer = 0;
    }
    if (Game.countryStays == 0 && Game.selectRoom != ROOM_NO_LORD)
        work[1].action = SS_ON;
    for (i = 0; i < 5; i++)
        SetupEffect(wk, EFFECT_CURSOR, 9, i);
    SetupEffectAllOff();
    resumeEffectID(EFFECT_CURSOR, 1);
    cursorEffectNo = 1;
    xywh[0] = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.life / 80000.0f * 130.0f;
    xywh[1] = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.attack / 3000.0f * 130.0f;
    xywh[2] = Game.levelData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].level].param.defence / 3000.0f * 130.0f;
    for (i = 0; i < 6; i++) {
        work[WORK_LEVEL_GAUGE + i].action = SS_ON;
        work[WORK_LEVEL_GAUGE + i].w = xywh[i];
    }
    for (i = 0; i < 1; i++) {
        msg[i].use = 1;
        msg[i].timer = 0;
        msg[i].msgNo = 0;
        msg[i].posNo = 0;
        msg[i].fade.isOn = 0;
    }
    isMovieShown = 0;
    msg[1].use = 0;
    blackOut.state = SSBlackOut::STATE_START;
}
