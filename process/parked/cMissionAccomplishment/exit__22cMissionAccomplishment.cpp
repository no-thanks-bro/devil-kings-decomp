/* 418 instructions as in the game, 97.85%; only case 0 differs. Needs #include "cMemoryCard.h"; 30 is the movie of the staff roll.
   With memoryCardMode = 1 behind endingNum++ (as here) the 1 for blackOut ($a0) and &Game ($a1) are right, but the store to memoryCardMode comes too late;
   in front of it the order is right and 1, &Game, selectPlayerNo get $a1, $a0, $v1 (96.9%). In the game selectPlayerNo and the address of the player are in $a0 though
   $v1 (this + 0x8000) is not used any more: $v1 was still taken when the registers were dealt out, up to the end of the case.
   Excluded: about 170 orders of the eight statements, pointers to Game, blackOut or the player, a local for selectPlayerNo or the 1 at each place, inline functions for
   blackOut, memoryCardMode and endingNum, +=, chains; permute.py twice. Next: something behind endingNum++ that uses blackOut and leaves no code;
   not tried: variables of the whole function (`status`, `i`, a player number also used in case 2) for the values of case 0, the means that solved ss_w_prog_type10. */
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
        Game.data.player[Game.selectPlayerNo].endingNum++;
        Game.memoryCardMode = cMemoryCard::MODE_UNLOCK;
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
        staffRollMovie = 30;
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

