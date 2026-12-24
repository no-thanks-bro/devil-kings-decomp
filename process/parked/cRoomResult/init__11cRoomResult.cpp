/* init__11cRoomResult, 99.10%: 443 instructions as in the game; two registers and one place.
   The address of Game (lui v0; addiu s1) stands in front of the first loadId.setNoLoadTexture() in the game, ours behind it, and
   Game.omikujiType is read into $v1, ours $v0. Excluded: 5 minutes of permute.py. Next: how the two tests of omikujiType are written (a local, a switch). */
void cRoomResult::init()
{
    VEC xywh;
    SSWk *wk;
    cMsgManager *msg;
    s16 i;
    s16 num;
    s16 delay;

    memset(Game.itemNew, 0, sizeof(Game.itemNew));
    memset(Game.weaponNew, 0, sizeof(Game.weaponNew));
    memset(tresureUse, 0, sizeof(tresureUse));
    memset(tresureState, 0, sizeof(tresureState));
    blackOut.step = SSBlackOut::STEP_INIT;
    blackOut.kind = SSBlackOut::KIND_BRIGHT;
    blackOut.state = SSBlackOut::STATE_WAIT;
    if (Game.gameMode == cGame::GAME_MODE_STORY) {
        extraLord = Game.data.player[Game.selectPlayerNo].extraLord;
        Game.data.player[Game.selectPlayerNo].extraLord = LORD_NONE;
    }
    Game.data.musicGallery[0] |= Game.musicGalleryNew[0];
    Game.data.musicGallery[1] |= Game.musicGalleryNew[1];
    Setup_ScoreContents();
    UpdateClearData();
    oldLevel = Game.data.player[Game.selectPlayerNo].level;
    memset(levelMsg[0], 0xFFFF, sizeof(levelMsg[0]));
    memset(levelMsg[1], 0xFFFF, sizeof(levelMsg[1]));
    memset(levelMsg[2], 0xFFFF, sizeof(levelMsg[2]));
    memset(levelMsgList, 0xFFFF, sizeof(levelMsgList));
    Game.data.player[Game.selectPlayerNo].field_0x00e[Game.mode] = Game.data.player[Game.selectPlayerNo].lastLord[Game.mode];
    commonInit();
    Sys.work = Sys.workNow;
    Set_bg_mode(1, 0, 0, 0);
    ss_w_setup_init_data();
    step = STEP_MAIN;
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
    if (loadId.load(FILE_RESULT_ID)) {
        texManager.init(loadId.getTexHeader()->num);
        loadId.setNoLoadTexture(TEX_STAGE);
        loadId.setNoLoadTexture(TEX_PLAYER);
        if (Game.omikujiType != OMIKUJI_NONE)
            loadId.setNoLoadTexture(TEX_OMIKUJI);
        loadId.loadReplaceTexture(TEX_STAGE, Game.selectRoom + TEX_STAGE, &texManager);
        loadId.loadReplaceTexture(TEX_PLAYER, Game.selectPlayerNo + TEX_PLAYER - 1, &texManager);
        if (Game.omikujiType != OMIKUJI_NONE)
            loadId.loadReplaceTexture(TEX_OMIKUJI, OmikujiTexData[Game.omikujiType], &texManager);
    }
    loadId.setNoLoadTexture(TEX_NO_LOAD);
    loadId.settingTexManager(&texManager, true);
    wk = work;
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
    msg = &msgManager;
    msg->init(0);
    msg->priority = 1;
    msg->loadTex(FILE_MSG_TEX, FILE_MSG_TEX + 1, FILE_MSG_TEX + 2, FILE_MSG_TEX + 3, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                       cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msg->loadExternalFont(LANGUAGE_ENGLISH);
    msg->loadMsgData(FILE_MSG, FILE_MSG_REPLACE, FILE_MSG_FONT, FILE_MSG_ASCII);
    for (int j = 0; j < 8; j++)
        cursor[j] = 0;
    openRest = 0;
    num = allBoxNum;
    if (num > TRESURE_MAX)
        num = TRESURE_MAX;
    for (i = 0, delay = 20; i < num; i++, delay += 2) {
        work[WORK_BOX + i].action = SS_ON;
        work[WORK_BOX + i].timer = delay;
        openRest++;
    }
    openNum = openRest;
    SetupItemStatus();
    for (i = 0; i < 4; i++) {
        work[WORK_BACK + i].action = SS_ON;
        work[WORK_BACK + i].timer = 0;
    }
    if (allBoxNum != 0) {
        moveStep = 0;
        moveSubStep = 0;
        work[WORK_HELP_OPEN].request = 1;
        work[WORK_HELP_OPEN].action = SS_ON;
        work[WORK_HELP_OPEN].timer = 0;
    } else {
        moveStep = 4;
        moveSubStep = 0;
        work[WORK_HELP_NEXT].request = 1;
        work[WORK_HELP_NEXT].action = SS_ON;
        work[WORK_HELP_NEXT].timer = 0;
    }
    work[WORK_TITLE].request = 1;
    work[WORK_TITLE].action = SS_ON;
    work[WORK_TITLE].timer = 0;
    isMsg = 0;
    msgPos = 0;
    letterFade.isOn = 0;
    blackOut.state = SSBlackOut::STATE_START;
    Adx.changeStream(cADX::PURPOSE_BGM, STREAM_RESULT, 0, 0, 0, 100, 100.0f, 0.0f);
}
