/* 97.1%. Two places: (1) the number of the music is loaded into $a1 and + 0x35 goes to $a2, ours has both in $a2;
   (2) the address of lightPos ($s4) is made in front of the loop like that of lightCol ($s5), ours makes it at the call.
   Next: how lightPos is filled (an inline that takes both vectors, a pointer). */
/* One frame of the scene; nothing moves when move is 0. */
int cEvent::evtMove(u32 move)
{
    u32 num;
    u32 *sound;

    if (Flg_ck(Sys.stopFlag, STOP_EVENT))
        move = 0;
    if (playing != 1)
        return 0;
    switch (moveState) {
    case MOVE_INIT: {
        evtStartLight(PlCtrl.pPl->getId());
        streamWait = 0;
        if (file[0].sound) {
            sound = file[0].sound + 1;
            for (u32 i = 0; i < 3; i++) {
                num = *sound++;
                for (u32 j = 0; j < num; j++)
                    sound++;
            }
            num = *sound;
            u32 streamNo = sound[1];
            if (num) {
                channel = cADX::CHANNEL_NUM;
                channel = Adx.changeStream(cADX::PURPOSE_EVENT, streamNo + STREAM_EVENT, 30, 0, cADX::FLAG_PAUSE, 100, 100.0f, 0.0f);
            } else {
                channel = cADX::CHANNEL_NONE;
            }
            moveState++;
        } else {
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutOUT(40.0f);
            if (!Flg_ck(Sys.debugFlag, DBG_EVCAM_TOOL) && !Flg_ck(Sys.debugFlag, DBG_TXT_EMSET))
                setEvtMot();
            if (cameraNo != CAMERA_NONE)
                evtCamCallAtPos(cameraNo, pos);
            moveState = MOVE_PLAY;
        }
        break;
    }
    case MOVE_WAIT_STREAM: {
        if (channel != cADX::CHANNEL_NONE) {
            streamWait++;
            if (streamWait <= STREAM_WAIT_MAX) {
                if (Adx.getStreamStatus(channel) != cADX::STATUS_PAUSE)
                    return 0;
                Adx.pauseStream(channel, 0);
            }
        }
        if (Flg_ck(Sys.debugFlag, DBG_EVCAM_TOOL) || Flg_ck(Sys.debugFlag, DBG_TXT_EMSET))
            setEvtMotDebug();
        else
            setEvtMot();
        if (file[0].vib)
            Vib.setVibData(file[0].vib);
        sound = file[0].sound;
        sound++;
        for (u32 i = 0; i < 3; i++) {
            num = *sound++;
            for (u32 j = 0; j < num; j++, sound++) {
                u32 no = *sound;
                switch (i) {
                case 0:
                    effect_sys.emi_set(no, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_5, 0x20, 2);
                    break;
                case 1:
                    if (Game.roomNo != 1)
                        effect_sys.emi_set(no, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_5, 0x20, 2);
                    break;
                case 2:
                    if (Game.roomNo == 1)
                        effect_sys.emi_set(no, pos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_5, 0x20, 2);
                    break;
                }
            }
        }
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutOUT(40.0f);
        if (cameraNo != CAMERA_NONE)
            evtCamCallAtPos(cameraNo, pos);
        moveState++;
    }
    case MOVE_PLAY:
        if (!ending) {
            u32 no = 0;
            VEC lightPos;
            VEC lightCol;
            for (EVT_WORK *w = work; w->cmd != EVT_CMD_END; w++) {
                if (move == 1 && w->startFrame == frame) {
                    switch (w->cmd) {
                    case EVT_CMD_MDL:
                    case EVT_CMD_SCR_MDL:
                    case EVT_CMD_2:
                        break;
                    case EVT_CMD_MSG:
                        Game.get_pRoom()->get_pCockpit()->sendMsg(w->msgNo, 0xFFFF, 0xFFFF);
                        break;
                    case EVT_CMD_FLAG_ON:
                        Flg_on(Sys.roomFlag, w->partnerNo);
                        break;
                    case EVT_CMD_FLAG_OFF:
                        Flg_off(Sys.roomFlag, w->partnerNo);
                        break;
                    case EVT_CMD_SCR_SHOW:
                        pScrSetWork->mdl[w->no]->forcedHide = 0;
                        break;
                    case EVT_CMD_SCR_HIDE:
                        pScrSetWork->mdl[w->no]->forcedHide = 1;
                        break;
                    case EVT_CMD_COCKPIT:
                        if (!Flg_ck(Sys.sysFlag, SYS_E3_MODE)) {
                            Game.get_pRoom()->get_pCockpit()->get_Event()->setEvent();
                            cockpitOn = 1;
                        }
                        break;
                    case EVT_CMD_DOOR:
                        if (w->kind < 24)
                            SndSE.seReq2D(EmCtrl.seBankNo, 207, 0);
                        if (!Flg_ck(Sys.sysFlag, SYS_E3_MODE))
                            Game.get_pRoom()->get_pCockpit()->get_DoorEvent()->DoorEventON();
                        break;
                    case EVT_CMD_END:
                        break;
                    }
                }
                if (w->startFrame <= frame) {
                    switch (w->cmd) {
                    case EVT_CMD_MDL:
                        evtMdlMove(w, no, move);
                        no++;
                        break;
                    case EVT_CMD_SCR_MDL:
                        evtScrMdlMove(w, no, move);
                        no++;
                        break;
                    }
                } else {
                    switch (w->cmd) {
                    case EVT_CMD_MDL:
                        no++;
                        break;
                    case EVT_CMD_SCR_MDL:
                        model[no].scrMdl->PartsWorldCalc();
                        no++;
                        break;
                    }
                }
            }
            if (!Flg_ck(Sys.debugFlag, DBG_SHIMAMORI_MACHINE) && move == 1)
                frame++;
            copyVec(lightPos, CamWork.get_pos());
            lightCol[0] = 0.1f;
            lightCol[1] = 0.1f;
            lightCol[2] = 0.1f;
            lightCol[3] = 0.1f;
            WorldLight.SetPointLight(1, lightPos, 80.0f, lightCol, 8.0f);
        }
        if (cameraNo == CAMERA_91D && frame == 190)
            effect_sys.eff_del(646, 0xFFF, NULL, NULL, 0);
        if (cameraNo == CAMERA_744 && frame == 780) {
            if (Game.roomNo == 8)
                effect_sys.eff_del(321, 0xFFF, NULL, NULL, 0);
            if (Game.roomNo == 1) {
                effect_sys.eff_del(630, 0xFFF, NULL, NULL, 0);
                effect_sys.eff_del(629, 0xFFF, NULL, NULL, 0);
                effect_sys.eff_del(510, 0xFFF, NULL, NULL, 0);
                effect_sys.eff_del(506, 0xFFF, NULL, NULL, 0);
                effect_sys.eff_del(509, 0xFFF, NULL, NULL, 0);
            }
        }
        switch (endState) {
        case 0:
            if (endFrame == frame + 20 ||
                (!Flg_ck(Sys.debugFlag, DBG_TXT_EMSET) && PadCheck.checkPad(cPadCheck::BUTTON_SKIP, cPadCheck::TIMING_PUSH))) {
                Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->BlackOutIN(20.0f);
                endState++;
            }
            endCnt = 0;
            break;
        case 1:
            endCnt++;
            if (endCnt >= 25)
                endState++;
            break;
        case 2:
            ending = 1;
            endState++;
            break;
        case 3:
            evtExit();
            endState++;
            if (cameraNo == CAMERA_91D)
                effect_sys.eff_del(646, 0xFFF, NULL, NULL, 0);
        case 4:
            if (Game.get_pRoom()->get_pCockpit()->isALLEventInitOK() != 1)
                return 0;
            if (cinemaTex) {
                Memory.freeHeap(cinemaTex, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 2665);
                cinemaTex = NULL;
            }
            Flg_off(Sys.sysFlag, SYS_MOT_EVENT);
            endState = 0;
            playing = 0;
            break;
        }
        break;
    }
    return 0;
}
