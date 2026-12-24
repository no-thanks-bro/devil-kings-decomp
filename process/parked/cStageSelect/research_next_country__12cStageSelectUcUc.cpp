/* All 85 instructions, only registers differ (50.6%). Stuck: `next & COUNTRY_ALL` gets $a3, needs $v0; with it the address of Game at the
   end gets $a1, and the high half of Game takes the same $a1 (it gets $t5). Everything else follows from that.
   Sure: the countryFlag of the start and `next` are one variable (copied to flag before the second loop); the pointer to the country is
   made in the loop before the test. Excluded: 45 forms of the last lines (own countries first, u32, one return, a result variable),
   pointers in front of the loops. The version below, `next &= ALL` and one result, is nearer than two returns (31.8%).
   permute.py finds only narrower types ((s8)next, bool bit: 71%), not usable.
   Next: a loop note, as in move() (a block in `do { } while (0)`), around the loops or the last lines. */
int cStageSelect::research_next_country(u8 no, u8 isAnywhere)
{
    s16 i;
    int flag;
    int next;
    int result;
    u32 bit;

    if (SELECT_PLAYER.general[no].isAlive != 1)
        return 0;
    next = SELECT_PLAYER.general[no].countryFlag;
    if (!(next & COUNTRY_ALL))
        return 0;
    if (isAnywhere == 1) {
        for (next = 0, i = 0; i < GENERAL_MAX; i++) {
            if (SELECT_PLAYER.general[i].isAlive == 1)
                next |= SELECT_PLAYER.general[i].countryFlag;
        }
        next &= COUNTRY_ALL;
        result = next & ~SELECT_PLAYER.general[no].countryFlag;
    } else {
        flag = next;
        for (next = 0, bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
            COUNTRY_STATUS *country = &SELECT_PLAYER.country[i];

            if (flag & bit)
                next |= country->neighbourFlag;
        }
        next &= COUNTRY_ALL;
        result = next & ~SELECT_PLAYER.general[no].countryFlag;
    }
    return result;
}
