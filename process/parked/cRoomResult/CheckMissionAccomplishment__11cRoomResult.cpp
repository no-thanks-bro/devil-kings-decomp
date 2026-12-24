/* CheckMissionAccomplishment__11cRoomResult, first draft, 94.29%: ours 35, original 35  [order] same operations, other order at 4 places.
   Next: only the order: `bit = 1` stands in front of `num = 0`: swap the two definitions. */
/* 1 = all countries are his and no battle comes on top. */
int cRoomResult::CheckMissionAccomplishment()
{
    s16 num = 0;
    int bit = 1;

    for (s16 i = 0; i < COUNTRY_MAX; i++) {
        if (Game.data.player[Game.selectPlayerNo].general[Game.selectPlayerNo].countryFlag & bit)
            num++;
        bit <<= 1;
    }
    if (num >= COUNTRY_MAX) {
        if (CheckExtraStage(Game.selectPlayerNo))
            return 0;
        return 1;
    }
    return 0;
}
