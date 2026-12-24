/* All 85 instructions, only registers differ. Stuck: the high half of Game gets $t4, needs $a1 (the register of `no`, which moves
   to $t4); isAnywhere should stay in $a2, `next` get $a3 (gets $a2). The game keeps `next & COUNTRY_ALL` in $v0, a value of its own in each branch.
   The countryFlag of the start and `next` are one variable (copied to flag before the second loop); the pointer to the
   country is made in the loop before the test. Both are sure. Excluded: pointers in front of the loops, one return behind them, other forms of the last line.
   Next: tools/lreg.py on the order of `no` and isAnywhere. */
int cStageSelect::research_next_country(u8 no, u8 isAnywhere)
{
    s16 i;
    int flag;
    int next;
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
        int rest = next & COUNTRY_ALL;

        rest &= ~SELECT_PLAYER.general[no].countryFlag;
        return rest;
    } else {
        flag = next;
        for (next = 0, bit = 1, i = 0; i < COUNTRY_MAX; i++, bit <<= 1) {
            COUNTRY_STATUS *country = &SELECT_PLAYER.country[i];

            if (flag & bit)
                next |= country->neighbourFlag;
        }
        int rest = next & COUNTRY_ALL;

        rest &= ~SELECT_PLAYER.general[no].countryFlag;
        return rest;
    }
}

