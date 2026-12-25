/* 418 instructions as in the game, 97.85%; only case 0 differs. Needs #include "cMemoryCard.h"; 30 is the movie of the staff roll.
   With memoryCardMode = 1 behind endingNum++ (as here) the 1 for blackOut ($a0) and &Game ($a1) are right, but the store to memoryCardMode comes too late;
   in front of it the order is right and 1, &Game, selectPlayerNo get $a1, $a0, $v1 (96.9%). In the game selectPlayerNo and the address of the player are in $a0 though
   $v1 (this + 0x8000) is not used any more: $v1 was still taken when the registers were dealt out, up to the end of the case.
   Excluded: about 170 orders of the eight statements, pointers to Game, blackOut or the player, a local for selectPlayerNo or the 1 at each place, inline functions for
   blackOut, memoryCardMode and endingNum, +=, chains; permute.py twice. Next: something behind endingNum++ that uses blackOut and leaves no code;
   not tried: variables of the whole function (`status`, `i`, a player number also used in case 2) for the values of case 0, the means that solved ss_w_prog_type10.
   25 December. With memoryCardMode in front of endingNum++ all operations and their order are right (96.89%); one cause explains all registers left: $v1 is not free for selectPlayerNo
   and the address of the player, so they take $a0, &Game takes $a1 and the 1 takes $a0. this + 0x8000 is over by then: something without code holds $v1 there.
   A test with equal arms, `if (player.endingNum == 0) endingNum++; else endingNum++;`, leaves no trace at all (418 instructions, 96.2%, other registers): perhaps two texts for two countries.
   Excluded: do { } while (0) around blackOut, around the two members of Game, around all (an edge that the game has not); blackOut.state or field_0x04 set again at the end or behind a local
   for selectPlayerNo (the second store stays: stores to Game lie between); a test of selectPlayerNo (its arms become different); permute.py --odd, 6 minutes.
   25 December, second round (30 forms, 12 more for the getters), with the tables of the scheduler (-fsched-verbose-5) and of the allocator. With memoryCardMode in front of endingNum++ (A) every operation is there.
   Why ours is wrong: in one block priority = floor(log2(refs)) * refs / (2 * instructions of its life in the FIRST scheduling). Ours: player number .5, address of the player .5, &Game 10/22 = .455, the 1 8/18 = .444,
   this + 0x8000 10/24 = .417. So the number gets $v1 first and &Game goes before the 1. The game's registers need this + 0x8000 dealt out before the player number, and &Game behind the 1: &Game lives
   one instruction longer (10/24), or the 1 has more uses; this + 0x8000 has 3 more uses, or lives on behind the load of selectPlayerNo with more uses. So: instructions that are there in the first
   scheduling and gone at the end, with $v1 in them (repeated stores or loads of blackOut). A value taken twice into one variable (as in move of cRoomResult) is the best known source of such.
   Done, all worse than A: status, i or a new int / u16 / u32 for the player number, the same variable in case 2 too; status for endingNum, for the 1 of field_0x04, for the mode;
   equal arms on endingNum == 0, selectPlayerNo == 0, exitStep == 0 around endingNum++, mode, both, the members of Game or all (selectPlayerNo is then loaded twice, or the branch stays);
   memoryCardMode or routine_1_next set again between the load and the store of endingNum (directly the player is worked out twice; through a pointer to the player, or to endingNum, the 1 stays in $a1 and
   the offset moves into an addiu); += with the assignment inside; memoryCardMode = blackOut.field_0x04 (its load stays, for a store to Game lies between).
   exitStep == 0 with equal arms around the four members of blackOut gives lhu $a0 and addu $a0 as in the game, because &Game sits in $v1 there.
   Inline getters (12 forms): Game through a function that returns &Game (for the mode, the routine, the player, his number, all of them), or one that returns the number: exactly the code of A, the address leaves
   nothing behind. The player through one (pointer, reference): his offset becomes an addiu. blackOut through one: 0xFAF0 is loaded in place of 0x8000.
   permute.py --odd from five other starts (the best ends: 96.89%, 97.13%), 9 to 12 minutes each, about 4,000 versions per run (stores of Game or blackOut repeated, a test of endingNum around the mode, selectPlayerNo or blackOut.kind twice in one
   variable): none better than this version. Next: a calculation that is there twice and uses $v1, not one that uses Game. */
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
        blackOut.field_0x04 = 1;
        Game.set_routine_1_next(cGame::R1_MEMORY_CARD);
        SELECT_PLAYER.endingNum++;
        Game.memoryCardMode = cMemoryCard::MODE_UNLOCK;
        break;
    case 1:
        if (blackOut.state != SSBlackOut::STATE_WAIT) {
            exitStep++;
            work[WORK_LEVEL].request = 1;
            work[WORK_LEVEL].action = SS_RELEASE;
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, NULL, 0);
        }
        break;
    case 2:
        exitStep++;
        endingMovie = EndingMovieData[Game.selectPlayerNo];
        staffRollMovie = 30;
        for (i = 0; i < 42; i++) {
            work[WORK_STATUS + i].request = 1;
            work[WORK_STATUS + i].action = SS_RELEASE;
        }
        for (i = 0; i < 18; i++) {
            work[WORK_BATTLE_TEXT + i].request = 1;
            work[WORK_BATTLE_TEXT + i].action = SS_OFF;
        }
        for (i = 0; i < 8; i++) {
            work[WORK_STAGE_NAME + i].request = 1;
            work[WORK_STAGE_NAME + i].action = SS_OFF;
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
            blackOut.field_0x04 = 0;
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
                blackOut.field_0x04 = 0;
            } else {
                status = Movie.getStatus();
                if (status == cMovie::STATUS_NONE || status == cMovie::STATUS_STOP) {
                    if (!blackOut.isBusy) {
                        exitSubStep = 2;
                        blackOut.step = SSBlackOut::STEP_INIT;
                        blackOut.kind = SSBlackOut::KIND_DARK;
                        blackOut.state = SSBlackOut::STATE_START;
                        blackOut.field_0x04 = 0;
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
                blackOut.field_0x04 = 0;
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
            blackOut.field_0x04 = 0;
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
                blackOut.field_0x04 = 0;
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

