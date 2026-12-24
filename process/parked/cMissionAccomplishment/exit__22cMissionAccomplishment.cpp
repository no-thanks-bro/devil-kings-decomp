/* 418 instructions as in the game, 96.9%; only the registers of case 0 differ (13 places).
   Stuck: the constant 1 for blackOut gets $a1 and &Game $a0, the game has 1 in $a0, &Game in $a1 and loads selectPlayerNo
   into $a0 (here $v1). $v1 (this + 0x8000) was still in use there when the registers were dealt out, so one store to
   blackOut probably stood behind the access to selectPlayerNo.
   Excluded: about 170 orders of the eight statements of case 0, routine_1_next without its setter, pointers to Game or the
   player, += and chained assignments; permute.py 5 minutes. With endingNum++ in front of field_0x713c = 1 the registers of
   1 and &Game are right, but not the order. Next idea: a helper that starts blackOut (an inline function with arguments). */
void cMissionAccomplishment::exit()
{
    int status;
    s16 i;

    switch (exitStep) {
    case 0:
        exitStep++;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        blackOut.isMovie = 1;
        Game.set_routine_1_next(cGame::R1_MEMORY_CARD);
        Game.field_0x713c = 1;
        Game.data.player[Game.selectPlayerNo].endingNum++;
        break;
    case 1:
        if (blackOut.state != SSBlackOut::STATE_WAIT) {
            exitStep++;
            work[WORK_TITLE].request = 1;
            work[WORK_TITLE].action = 4;
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
        }
        break;
    case 2:
        exitStep++;
        endingMovie = EndingMovieData[Game.selectPlayerNo];
        staffRollMovie = MOVIE_STAFF_ROLL;
        for (i = 0; i < 42; i++) {
            work[WORK_80 + i].request = 1;
            work[WORK_80 + i].action = 4;
        }
        for (i = 0; i < 18; i++) {
            work[WORK_BATTLE_SCORE + i].request = 1;
            work[WORK_BATTLE_SCORE + i].action = SS_OFF;
        }
        for (i = 0; i < 8; i++) {
            work[WORK_BATTLE + i].request = 1;
            work[WORK_BATTLE + i].action = SS_OFF;
        }
        for (i = 0; i < WORK_MAX; i++) {
            if (work[i].use == 1) {
                switch (work[i].polyKind) {
                case SS_POLY_4F:
                    grIdDrawManager->ReturnIdObject(poly4F[work[i].polyNo]);
                    break;
                case SS_POLY_4FT:
                    grIdDrawManager->ReturnIdObject(poly4FT[work[i].polyNo]);
                    break;
                case SS_POLY_4G:
                    grIdDrawManager->ReturnIdObject(poly4G[work[i].polyNo]);
                    break;
                case SS_POLY_4GT:
                    grIdDrawManager->ReturnIdObject(poly4GT[work[i].polyNo]);
                    break;
                }
            }
        }
        msgManager.release();
        commonRelease();
        effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
        isReleased = 1;
        return;
    case 3:
        exitStep++;
        Movie.reqFullScreenTextureMovie(endingMovie, 0);
        return;
    case 4:
        if (Movie.getStatus() == cMovie::STATUS_PLAYING) {
            exitStep++;
            exitSubStep = 0;
            blackOut.step = SSBlackOut::STEP_INIT;
            blackOut.kind = SSBlackOut::KIND_BRIGHT;
            blackOut.state = SSBlackOut::STATE_START;
            blackOut.isMovie = 0;
        }
        return;
    case 5:
        switch (exitSubStep) {
        case 0:
            if ((pad.trg & SCE_PADstart) && !blackOut.isBusy) {
                exitSubStep = 10;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.isMovie = 0;
            } else {
                status = Movie.getStatus();
                if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                    if (!blackOut.isBusy) {
                        exitSubStep = 2;
                        blackOut.step = SSBlackOut::STEP_INIT;
                        blackOut.kind = SSBlackOut::KIND_DARK;
                        blackOut.state = SSBlackOut::STATE_START;
                        blackOut.isMovie = 0;
                    } else {
                        exitSubStep = 1;
                    }
                }
            }
            break;
        case 1:
            if (!blackOut.isBusy) {
                exitSubStep++;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.isMovie = 0;
            }
            break;
        case 2:
            if (blackOut.state == SSBlackOut::STATE_END) {
                exitSubStep++;
                if (!staffRollMovie) {
                    step = STEP_RELEASE;
                    exitStep = EXIT_END;
                } else {
                    exitStep++;
                    exitSubStep = 0;
                }
            }
            break;
        case 10:
            if (blackOut.state == SSBlackOut::STATE_END) {
                exitSubStep++;
                Movie.stopMovie();
            }
            break;
        case 11:
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                if (staffRollMovie) {
                    exitStep++;
                    exitSubStep = 0;
                } else {
                    step = STEP_RELEASE;
                    exitStep = EXIT_END;
                }
            }
            break;
        }
        return;
    case 6:
        exitStep++;
        Movie.reqFullScreenTextureMovie(staffRollMovie, 0);
        return;
    case 7:
        if (Movie.getStatus() == cMovie::STATUS_PLAYING) {
            exitStep++;
            exitSubStep = 0;
            blackOut.step = SSBlackOut::STEP_INIT;
            blackOut.kind = SSBlackOut::KIND_BRIGHT;
            blackOut.state = SSBlackOut::STATE_START;
            blackOut.isMovie = 0;
        }
        return;
    case 8:
        switch (exitSubStep) {
        case 0:
            if ((pad.trg & SCE_PADstart) && !blackOut.isBusy) {
                exitSubStep = 1;
                blackOut.step = SSBlackOut::STEP_INIT;
                blackOut.kind = SSBlackOut::KIND_DARK;
                blackOut.state = SSBlackOut::STATE_START;
                blackOut.isMovie = 0;
            } else {
                status = Movie.getStatus();
                if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                    step = STEP_RELEASE;
                    exitStep = EXIT_END;
                }
            }
            break;
        case 1:
            if (blackOut.state == SSBlackOut::STATE_END) {
                exitSubStep = 2;
                Movie.stopMovie();
            }
            break;
        case 2:
            status = Movie.getStatus();
            if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                step = STEP_RELEASE;
                exitStep = EXIT_END;
            }
            break;
        }
        return;
    case EXIT_END:
        return;
    case 70:
        switch (Movie.getStatus()) {
        case cMovie::STATUS_NONE:
        case cMovie::STATUS_STOP:
            step = STEP_RELEASE;
            exitStep = EXIT_END;
            break;
        }
        break;
    }
    move_ss_work();
}
