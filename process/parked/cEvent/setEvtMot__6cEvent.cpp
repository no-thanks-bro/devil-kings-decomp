/* 88.5%, flow: the constant 1 stays in $s0 for all compares and useCockpit is loaded again in $v0 each time;
   ours keeps useCockpit in $s0. The same text matches in setEvtMotDebug, where a test of the debug flags stands between.
   Next: how the two tests of useCockpit are written (switch, an inline). */
void cEvent::setEvtMot()
{
    PlCtrl.pPl->Hide();
    pEmGroupInfo->allGameWaitDel();
    modelNum = 0;
    for (EVT_WORK *w = work; w->cmd != EVT_CMD_END; w++) {
        switch (w->cmd) {
        case EVT_CMD_MDL:
            evtObjMdlInit(w);
            break;
        case EVT_CMD_SCR_MDL:
            evtScrMdlInit(w);
            break;
        case EVT_CMD_2:
        case EVT_CMD_MSG:
        case EVT_CMD_FLAG_ON:
        case EVT_CMD_FLAG_OFF:
        case EVT_CMD_SCR_SHOW:
        case EVT_CMD_SCR_HIDE:
        case EVT_CMD_COCKPIT:
        case EVT_CMD_DOOR:
        case EVT_CMD_END:
            break;
        }
    }
    if (useCockpit == 1)
        grPartsManager->PrepareBGEvent();
    if (useCockpit == 1) {
        if (evtCockpitCinemaScope(cockpitType) == 1)
            Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEvON();
    } else if (useCinemaScope == 1) {
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeEvON();
    } else {
        Game.get_pRoom()->get_pCockpit()->get_CinemaScope()->CinemaScopeON();
    }
    effect_sys.eff_del(0xFFF, 6, NULL, NULL, 0);
    Flg_on(Sys.sysFlag, SYS_MOT_EVENT);
    if (plEventCk()) {
        effect_sys.eff_disp(0, 0xFFF, 180, NULL, NULL);
        for (int i = 150; i < 180; i++)
            effect_sys.eff_disp(0, 0xFFF, i, NULL, NULL);
    }
    g_rScr->SetClipDistEvent();
}
