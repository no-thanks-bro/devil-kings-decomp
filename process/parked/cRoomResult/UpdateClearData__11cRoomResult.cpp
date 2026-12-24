/* UpdateClearData__11cRoomResult, first draft, 86.06%: ours 250, original 251  [flow] +bnel -b -beql; 17 blocks, the original 19.
   Next: case GAME_MODE_STORY stands first in the game (beql to the free mode): swap the two cases. */
/* The country is won: what the memory card keeps of it. */
void cRoomResult::UpdateClearData()
{
    s16 i;
    int bit;

    switch (Game.gameMode) {
    case cGame::GAME_MODE_FREE:
        Game.freeLevel[Game.selectPlayerNo] = Game.data.player[Game.selectPlayerNo].level;
        Game.freeExp[Game.selectPlayerNo] = Game.data.player[Game.selectPlayerNo].exp + addExp;
        break;
    case cGame::GAME_MODE_STORY:
        Game.data.player[Game.selectPlayerNo].countryFlag = Game.data.player[Game.selectPlayerNo].general[Game.data.player[Game.selectPlayerNo].lastLord[Game.mode]].countryFlag;
        if (Game.countryStays == 0) {
            if (CheckTAKEDA() == 1) {
                Game.data.player[Game.selectPlayerNo].general[Game.selectPlayerNo].countryFlag |= takenCountry;
                Game.data.player[Game.selectPlayerNo].general[Game.data.player[Game.selectPlayerNo].lastLord[Game.mode]].countryFlag = restCountry;
            } else {
                Game.data.player[Game.selectPlayerNo].general[Game.selectPlayerNo].countryFlag |= Game.data.player[Game.selectPlayerNo].general[Game.data.player[Game.selectPlayerNo].lastLord[Game.mode]].countryFlag;
                Game.data.player[Game.selectPlayerNo].general[Game.data.player[Game.selectPlayerNo].lastLord[Game.mode]].isAlive = 0;
                Game.data.player[Game.selectPlayerNo].general[Game.data.player[Game.selectPlayerNo].lastLord[Game.mode]].countryFlag = 0;
            }
        }
        Game.data.player[Game.selectPlayerNo].countryNum = 0;
        bit = 1;
        for (i = 0; i < COUNTRY_MAX; i++) {
            if (Game.data.player[Game.selectPlayerNo].general[Game.selectPlayerNo].countryFlag & bit) {
                Game.data.player[Game.selectPlayerNo].country[i].owner = Game.selectPlayerNo;
                Game.data.player[Game.selectPlayerNo].country[i].field_0x02 = 0xFF;
                Game.data.player[Game.selectPlayerNo].countryNum++;
            }
            bit <<= 1;
        }
        Game.data.player[Game.selectPlayerNo].beatenLordFlag |= 1 << Game.data.player[Game.selectPlayerNo].lastLord[Game.mode];
        Game.data.player[Game.selectPlayerNo].battle[Game.data.player[Game.selectPlayerNo].battleNum[Game.mode]].KONum = KONum;
        Game.data.player[Game.selectPlayerNo].battle[Game.data.player[Game.selectPlayerNo].battleNum[Game.mode]].no = Game.selectRoom;
        Game.data.player[Game.selectPlayerNo].battle[Game.data.player[Game.selectPlayerNo].battleNum[Game.mode]].frame = Game.battleFrame;
        Game.data.player[Game.selectPlayerNo].battleNum[Game.mode]++;
        break;
    }
}
