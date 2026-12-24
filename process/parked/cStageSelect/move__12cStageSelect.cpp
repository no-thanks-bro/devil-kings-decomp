/* 92.9%: the registers are right with set_roomNo() in both branches, but then the two branches stay apart.
   Stuck: behind `if (special != 0xFF)` the game keeps the address of Game a second time ($a2, a copy of $s1), uses it for
   roomNo, extraLord and case 8, uses $s1 in case 10 and makes it anew in default; so the ends of case 8 and case 10 are not joined.
   With one set_roomNo() behind the `if` (77%) there is only $s1, and this gets $s2 instead of $s0.
   Excluded: roomNo set directly, extraLord in a local, a pointer to the player, if chains for the switch, types of stage and special.
   Next: another statement in the branch, or a helper of cGame that sets selectRoom / roomNo together. */
void cStageSelect::move()
{
    /* not used */
    u8 convert[19][2] = {
        { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 4, 4 }, { 5, 5 }, { 6, 6 }, { 7, 7 }, { 8, 8 }, { 9, 9 },
        { 10, 10 }, { 11, 11 }, { 12, 12 }, { 13, 13 }, { 14, 14 }, { 15, 15 }, { 16, 16 }, { 0, 17 }, { 18, 18 }
    };
    static u32 stage = Sys.startRoomNo;
    u32 no;
    int special;

    if (repeatPad & SCE_PADRdown) {
        no = Rnd() % 3 + 1;
        if (Game.selectPlayerNo == 4 && no == 3)
            no = 2;
        Voice.playVoiceID(Game.selectPlayerNo, no, 0, 100);
        playSE(4, 0);
        stage = convert_stage_number_data[selectLord];
        if (selectLord == LORD_SHINGEN && selectCountryFlag == 1 << 5)
            stage = 11;
        Game.selectRoom = stage;
        Game.selectStage = convert_stage_name_data[selectLord];
        special = Setup_SpecialCombination();
        if (special != 0xFF) {
            Game.selectRoom = special;
            stage = special;
            Game.set_roomNo(stage);
        } else {
            Game.set_roomNo(stage);
        }
        switch (SELECT_PLAYER.extraLord) {
        case 8:
            SELECT_PLAYER.lastLord[Game.mode] = LORD_NOBUNAGA;
            break;
        case LORD_MITSUHIDE:
            SELECT_PLAYER.lastLord[Game.mode] = LORD_MITSUHIDE;
            break;
        default:
            SELECT_PLAYER.lastLord[Game.mode] = selectLord;
            break;
        }
        step = STEP_EXIT;
        moveStep = 0;
        move_ss_work();
        loadWk.request = 1;
        Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, 150, -1.0f);
        blackOut.musicTimer = 45;
    } else {
        select_EM();
        move_ss_work();
    }
}
