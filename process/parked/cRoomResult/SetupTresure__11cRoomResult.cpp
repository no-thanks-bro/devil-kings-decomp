/* SetupTresure__11cRoomResult, first draft, 40.00%: ours 125, original 125  [flow] +bnel x2 +beql -bnez x2; 14 blocks, the original 13.
   Next: same length; bnez/bnel: `battle` is worked out behind the test in the game (branch, no movn/movz of ours). Diff not looked at yet. */
void cRoomResult::SetupTresure()
{
    u8 row;
    s16 i;
    u8 battle = Game.data.player[Game.selectPlayerNo].battleNum[Game.mode];

    battle = battle > 5 ? 5 : battle;
    if (Game.data.player[Game.selectPlayerNo].difficulty[Game.mode] == DIFFICULTY_EXTRA)
        row = TresureType02Data[0][Game.omikujiType][battle];
    else
        row = TresureType01Data[0][Game.data.player[Game.selectPlayerNo].difficulty[Game.mode]][battle];
    for (i = 0; i < boxNum; i++)
        SetupTresureDetail(0, i, row);
    if (Game.data.player[Game.selectPlayerNo].difficulty[Game.mode] == DIFFICULTY_EXTRA)
        row = TresureType02Data[1][Game.omikujiType][battle];
    else
        row = TresureType01Data[1][Game.data.player[Game.selectPlayerNo].difficulty[Game.mode]][battle];
    for (; i < boxNum + rareBoxNum; i++)
        SetupTresureDetail(1, i, row);
}
