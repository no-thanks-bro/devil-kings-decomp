/* 76.5%, 499 instructions, the game has 506; 64 blocks in both: the meaning is complete and the text behind the switch stands once, as in the game.
   Stuck: the part that goes back to routine 1 (from "action = SS_OFF; routine[1]--") stands once in the game too, behind the way with SE_EQUIP and the one with SE_CANCEL
   (this + 0x8000 is made again there); here it is written twice, so wk and routine[1] live over a call and take one register too many ($s5). Tried 2 forms only: write it once first. */
void cWeaponSelect::select_TECH()
{
    SSWk *wk;
    VEC xywh; /* not used */
    VEC rgba;
    int next;

    switch (routine[1]) {
    case 0:
        if (bg[1].isMoving == 0) {
            wk = &work[WORK_TECH_SLOT_CURSOR];
            work[WORK_TECH_SLOT_CURSOR].action = SS_ON;
            work[WORK_TECH_SLOT_CURSOR].timer = 0;
            routine[1] = 1;
            wk->rgba[3] = 128.0f;
            SetupDark(wk, 1.0f);
        }
        return;
    case 1:
        if (pad.trg & SCE_PADRup) {
            result = RESULT_CANCEL;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            return;
        } else if (pad.trg & SCE_PADRleft) {
            result = RESULT_TECH_OFF;
            Game.data.player[Game.selectPlayerNo].ryuha[techCursor] = RYUHA_NONE;
            work[WORK_TECH_NAME + techCursor].request = 1;
            work[WORK_TECH_NAME + techCursor].action = SS_OFF;
            movieWk.action = MOVIE_STOP;
            movieWk.request = 1;
            return;
        } else if (pad.trg & SCE_PADRright) {
            if (Game.data.player[Game.selectPlayerNo].ryuha[techCursor] != RYUHA_NONE) {
                movieWk.request = 1;
                movieWk.action = MOVIE_PLAY;
                movieWk.subStep = 0;
                movieWk.dataNo = FILE_TECH_MOVIE + (Game.selectPlayerNo * 6 + WS_type07_TechUVConvertData[Game.selectPlayerNo][Game.data.player[Game.selectPlayerNo].ryuha[techCursor]]);
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            return;
        } else if (pad.trg & SCE_PADRdown) {
            routine[1] = 2;
            wk = &work[WORK_TECH_SLOT_CURSOR];
            wk->disp = 2;
            rgba = wk->rgba;
            rgba[0] = 18.0f;
            rgba[1] = 158.0f;
            rgba[2] = 157.0f;
            poly4FT[wk->polyNo]->SetRgba(rgba);
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            work[WORK_TECH_CURSOR].request = 1;
            work[WORK_TECH_CURSOR].action = SS_ON;
            work[WORK_TECH_CURSOR].timer = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
        } else if (padRepeat & (SCE_PADLup | SCE_PADLdown)) {
            techCursor ^= 1;
            work[WORK_TECH_SLOT_CURSOR].pos.x = WS_Menu2CursorData[techCursor].x;
            work[WORK_TECH_SLOT_CURSOR].pos.y = WS_Menu2CursorData[techCursor].y;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            return;
        } else {
            return;
        }
        break;
    case 2:
        if (pad.trg & SCE_PADRright) {
            if (Game.data.player[Game.selectPlayerNo].field_0x015[techNo]) {
                movieWk.request = 1;
                movieWk.action = MOVIE_PLAY;
                movieWk.subStep = 0;
                movieWk.dataNo = FILE_TECH_MOVIE + (Game.selectPlayerNo * 6 + WS_type07_TechUVConvertData[Game.selectPlayerNo][techNo]);
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            return;
        } else if (pad.trg & SCE_PADRdown) {
            if (Game.data.player[Game.selectPlayerNo].field_0x015[techNo] && Game.data.player[Game.selectPlayerNo].ryuha[0] != techNo && Game.data.player[Game.selectPlayerNo].ryuha[1] != techNo) {
                result = RESULT_OK;
                Game.data.player[Game.selectPlayerNo].ryuha[techCursor] = techNo;
                work[WORK_TECH + techCursor].request = 1;
                work[WORK_TECH + techCursor].action = 2;
                work[WORK_TECH_NAME + techCursor].action = SS_ON;
                work[WORK_TECH_NAME + techCursor].timer = 0;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_EQUIP, 0);
                wk = &work[WORK_TECH_SLOT_CURSOR];
                work[WORK_TECH_CURSOR].action = SS_OFF;
                routine[1]--;
                poly4FT[wk->polyNo]->SetRgba(wk->rgba);
                wk->disp = 1;
                movieWk.request = 1;
                movieWk.action = MOVIE_STOP;
                msg[0].msgNo = 1;
                msg[0].posNo = 0;
                msg[0].timer = 0;
                msg[1].use = 0;
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            return;
        } else if (pad.trg & SCE_PADRup) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            wk = &work[WORK_TECH_SLOT_CURSOR];
            work[WORK_TECH_CURSOR].action = SS_OFF;
            routine[1]--;
            poly4FT[wk->polyNo]->SetRgba(wk->rgba);
            wk->disp = 1;
            movieWk.request = 1;
            movieWk.action = MOVIE_STOP;
            msg[0].msgNo = 1;
            msg[0].posNo = 0;
            msg[0].timer = 0;
            msg[1].use = 0;
            return;
        } else {
            switch (PickupPadData()) {
            case SCE_PADLup:
                techNo -= 2;
                if (techNo < 0) {
                    next = Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].field_0x10 - 1;
                    if (techNo & 1) {
                        if (next & 1)
                            techNo = next;
                        else
                            techNo = next - 1;
                    } else {
                        if (next & 1)
                            techNo = next - 1;
                        else
                            techNo = next;
                    }
                }
                movieWk.request = 1;
                movieWk.action = MOVIE_STOP;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                break;
            case SCE_PADLdown:
                techNo += 2;
                if (techNo > Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].field_0x10 - 1) {
                    if (techNo & 1)
                        techNo = 1;
                    else
                        techNo = 0;
                }
                movieWk.request = 1;
                movieWk.action = MOVIE_STOP;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                break;
            case SCE_PADLleft:
            case SCE_PADLright:
                next = WS_SelectTechCursorData[techNo];
                if (next < Game.levelData[Game.selectPlayerNo][PL_LEVEL_MAX - 1].field_0x10) {
                    techNo = next;
                    movieWk.request = 1;
                    movieWk.action = MOVIE_STOP;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                }
                break;
            default:
                return;
            }
        }
        break;
    default:
        return;
    }
    work[WORK_TECH_CURSOR].pos.x = ws_type04_speed_data[techNo + 18].targetX;
    work[WORK_TECH_CURSOR].pos.y = ws_type04_speed_data[techNo + 18].targetY;
    if (Game.data.player[Game.selectPlayerNo].field_0x015[techNo]) {
        msg[1].use = 1;
        msg[1].msgNo = MSG_TECH_EXPLAIN + WS_type07_TechUVConvertData[Game.selectPlayerNo][techNo] + Game.selectPlayerNo * 8;
        msg[1].posNo = 7;
        msg[1].timer = 0;
        msg[0].msgNo = MSG_TECH_NAME + WS_type07_TechUVConvertData[Game.selectPlayerNo][techNo] + Game.selectPlayerNo * 8;
        msg[0].posNo = 2;
        msg[0].timer = 0;
    } else {
        msg[0].msgNo = MSG_NO_TECH;
        msg[0].posNo = 0;
        msg[0].timer = 0;
        msg[1].use = 0;
    }
}
