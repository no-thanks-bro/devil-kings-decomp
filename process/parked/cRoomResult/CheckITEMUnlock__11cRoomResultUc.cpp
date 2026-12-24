/* CheckITEMUnlock__11cRoomResultUc, first draft, 69.42%: ours 121, original 121  [referent] +0x30: unnamed data +0x0: table entry CheckITEMUnlock__11cRoomResultUc+0x4C, the original has +0x1BC.
   Next: same length; only the order of the blocks behind the switch (the table goes to other places). */
/* Can this item be found already? kind: what has to be done for it */
int cRoomResult::CheckITEMUnlock(u8 kind)
{
    s16 num;
    s16 i;

    switch (kind) {
    case 1:
    case 2:
    case 3:
        num = 0;
        for (i = 0; i < PLAYER_MAX; i++) {
            if (Game.CheckEndingData(i, ENDING_ANY) == 1)
                num++;
        }
        return num >= 5;
    case 4:
    case 5:
    case 6:
        num = 0;
        for (i = 0; i < PLAYER_MAX; i++) {
            if (Game.CheckEndingData(i, ENDING_ANY) == 1)
                num++;
        }
        return num >= 8;
    case 7:
    case 8:
    case 9:
        num = 0;
        for (i = 0; i < PLAYER_MAX; i++) {
            if (Game.CheckEndingData(i, ENDING_ANY) == 1)
                num++;
        }
        return num >= 12;
    case 10:
        return Game.CheckEndingData(3, ENDING_ANY) == 1;
    case 11:
        return Game.CheckEndingData(2, ENDING_ANY) == 1;
    case 12:
        return Game.CheckEndingData(8, ENDING_ANY) == 1;
    case 13:
    case 14:
        return Game.CheckEndingData(10, ENDING_ANY) == 1;
    case 15:
        return Game.CheckEndingData(13, ENDING_ANY) == 1;
    default:
        return 1;
    }
}
