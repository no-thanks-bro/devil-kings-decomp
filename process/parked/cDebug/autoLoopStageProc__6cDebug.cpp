/* 40%, only the shape of the start and the end. The address of `rnd` is kept in $s0 over Rnd(), ours makes it after the call.
   Next idea: a second use of `rnd` further down whose code vanished. */
int cDebug::autoLoopStageProc()
{
    static int time = 0; /* frames of the battle */
    static u32 rnd = 0;

    if (time == 0)
        rnd = Rnd();
    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY) && !Scenario.room->isMissionPanelMode())
        time++;
    return 0;
}
