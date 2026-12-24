/* release__8cGallery: 94.12% (153 of 153 instructions). RELEASE_TEXTURE and RELEASE_FILE: the game shares one `timer--` (the branch of the
   first goes to the store of the second), and `li v1,5` (timer) comes in front of `li 2` (routine_2).
   Next idea: swap `timer = 5;` and `routine_2 = ...;` in RELEASE_TEXTURE, then `if (timer) timer--; else ...` in one of the two.
   In the branch of R1_STAGE `msg` must be set inside of the condition (addiu s0 in the slot of the branch); an inline
   function of cMsgManager that tests its msgDat would explain it. Excluded: msg in front of the `if`, switch for routine_1_old. */
void cGallery::release()
{
    int isStopped;

    grIdStrManager->InitFrame();
    switch (routine_2) {
    case RELEASE_INIT:
        if (routine_1_old == R1_MOVIE) {
            if (Movie.isAlive())
                Movie.stopMovie();
        }
        MPoly.end_Poly();
        routine_2 = RELEASE_FADE_OUT;
    case RELEASE_FADE_OUT:
        isStopped = 1;
        if (routine_1_old == R1_PROFILE) {
            if (isMsgLoaded == 1 && &msgManager.msgDat)
                Draw_Infomation();
        } else if (routine_1_old == R1_MOVIE) {
            if (Movie.isAlive())
                isStopped = 0;
        } else if (routine_1_old == R1_STAGE) {
            cMsgManager *msg;
            if (isMsgLoaded == 1 && &(msg = &msgManager)->msgDat) {
                loadManager.RegistPoly(TEXTURE_STAGE, &stagePoly);
                msg->drawMsgID(0, 40.0f, 150.0f, 0.9f, 0.9f, NULL, 0, page * PAGE_LINES, page * PAGE_LINES + PAGE_LINES - 1);
            }
        }
        if (move_BlackOut() == 1 && isStopped) {
            timer = 5;
            routine_2 = RELEASE_TEXTURE;
        }
        break;
    case RELEASE_TEXTURE:
        if (timer == 0) {
            if (loadManager.release()) {
                routine_2 = RELEASE_FILE;
                timer = 5;
            }
        } else {
            timer--;
        }
        break;
    case RELEASE_FILE:
        if (timer == 0) {
            Adx.stopAllStream();
            msgManager.release();
            loadId.unload();
            routine_2 = RELEASE_END;
        } else {
            timer--;
        }
        break;
    case RELEASE_END:
        commonRelease();
        for (u32 i = 0; i < POLY_MAX; i++) {
            if (poly[i]) {
                grIdDrawManager->ReturnIdObject(poly[i]);
                poly[i] = NULL;
            }
        }
        if (fadePoly) {
            grIdDrawManager->ReturnIdObject(fadePoly);
            fadePoly = NULL;
        }
        isEnd = 1;
        break;
    }
}
