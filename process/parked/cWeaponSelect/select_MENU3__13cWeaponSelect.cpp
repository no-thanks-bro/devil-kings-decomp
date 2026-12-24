/* 83.8%, 105 instructions, the game has 103. Stuck: this + 0x8000 stays in $s0 over the place where the two ways (down, up) meet, ours makes it again behind
   SetupEffectAllOff(). Excluded: return / goto / flag / switch / do while (0) / the body written twice (14 forms); permute.py finds nothing better than do while (0) around a statement (88%).
   Next: a form where the way "up" alone falls into the body. The rest of the misses follows from this one. */
void cWeaponSelect::select_MENU3()
{
    s16 i;

    if (padRepeat & SCE_PADLdown) {
        equipCursor++;
        if (equipCursor >= EQUIP_MAX)
            equipCursor = 0;
    } else if (padRepeat & SCE_PADLup) {
        equipCursor--;
        if (equipCursor < 0)
            equipCursor = EQUIP_MAX - 1;
    } else {
        return;
    }
    SetupEffectAllOff();
    resumeEffectID(EFFECT_CURSOR, equipCursor + 2);
    cursorEffectNo = equipCursor + 2;
    for (i = 0; i < EQUIP_MAX; i++)
        work[WORK_EQUIP_TEXT + i].action = SS_OFF;
    work[WORK_EQUIP_TEXT + equipCursor].action = SS_ON;
    work[WORK_EQUIP_TEXT + equipCursor].timer = 0;
    for (i = 0; i < EQUIP_MAX; i++)
        work[WORK_EQUIP_ON + i].action = SS_OFF;
    work[WORK_EQUIP_ON + equipCursor].action = SS_ON;
    work[WORK_EQUIP_ON + equipCursor].timer = 0;
    msg[0].msgNo = WS_MenuLetterData01[equipCursor];
    msg[0].posNo = 0;
    msg[0].timer = 0;
    msg[1].use = 0;
    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
}
