/* CheckTAKEDA__11cRoomResult, first draft, 67.44%: ours 39, original 43  [flow] +b x2 -bnez -return; 8 blocks, the original 7.
   Next: the second part is tested the other way round in the game: `if (!(own & PART_2)) return 0;` in front of the last block (jr ra; v0 = 0 stands before it), and takenCountry is written first in both blocks (ours has the two stores the other way round). */
/* The countries of this lord fall in two parts: only the one where the winner has a country goes to him. */
int cRoomResult::CheckTAKEDA()
{
    if (Game.data.player[Game.selectPlayerNo].lastLord[Game.mode] == LORD_TAKEDA && Game.lordDies) {
        int own = Game.data.player[Game.selectPlayerNo].general[Game.selectPlayerNo].countryFlag;
        int takeda = Game.data.player[Game.selectPlayerNo].general[LORD_TAKEDA].countryFlag;

        if (own & COUNTRY_PART_1) {
            takenCountry = takeda & COUNTRY_PART_1;
            restCountry = takeda & COUNTRY_PART_2;
            return 1;
        }
        if (own & COUNTRY_PART_2) {
            takenCountry = takeda & COUNTRY_PART_2;
            restCountry = takeda & COUNTRY_PART_1;
            return 1;
        }
    }
    return 0;
}
