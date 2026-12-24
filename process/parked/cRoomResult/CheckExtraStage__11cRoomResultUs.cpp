/* CheckExtraStage__11cRoomResultUs, first draft, 20.97%: ours 62, original 59  [flow] +b +return +beql; 15 blocks, the original 12.
   Next: three instructions too many; the cases 7 and 3/4 share their code in the game, 10 and the default return on their own. */
/* Some characters have to beat one more lord when all is won. */
int cRoomResult::CheckExtraStage(u16)
{
    if (extraLord != LORD_NONE)
        return 0;
    switch (Game.data.player[Game.selectPlayerNo].progressNo) {
    case 4:
    case 5:
    case 9:
        switch (Game.selectPlayerNo) {
        case 3:
        case 4:
            Game.data.player[Game.selectPlayerNo].extraLord = 10;
            Game.data.player[Game.selectPlayerNo].general[10].countryFlag = EXTRA_COUNTRY;
            return 1;
        case 7:
            Game.data.player[Game.selectPlayerNo].extraLord = 10;
            Game.data.player[Game.selectPlayerNo].general[10].countryFlag = EXTRA_COUNTRY;
            return 1;
        case 10:
            Game.data.player[Game.selectPlayerNo].extraLord = 3;
            Game.data.player[Game.selectPlayerNo].general[3].countryFlag = EXTRA_COUNTRY;
            return 1;
        }
        return 0;
    }
    return 0;
}
