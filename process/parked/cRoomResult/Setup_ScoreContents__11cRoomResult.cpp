/* Setup_ScoreContents__11cRoomResult, first draft, 93.88%: ours 245, original 244  [flow] +b +bnel -beql; 29 blocks, the original 28.
   Next: order: eventExp, then expSmallNum = 0 behind friendNum is read; EQUIP_EXP::flag is u8, not s8; `equipExp[1].exp = 20000` is fine; the last if/else chain has one jump less. */
/* Takes the results of the battle and works out the score. */
void cRoomResult::Setup_ScoreContents()
{
    s16 i;

    PlCtrl.calcEqExp();
    boxNum = PlCtrl.get_allGetItemNum();
    rareBoxNum = PlCtrl.get_allGetItemRareNum();
    allBoxNum = boxNum + rareBoxNum;
    for (i = 0; i < boxNum; i++)
        tresure[i].isRare = 0;
    for (; i < allBoxNum; i++)
        tresure[i].isRare = 1;
    for (i = 0; i < allBoxNum; i++)
        tresureUse[i] = 1;
    KONum = PlCtrl.get_KONum();
    KOExp = PlCtrl.get_ExpEnemy();
    isSpecial = PlCtrl.get_SpecialFlag();
    if (isSpecial)
        specialExp = rr_SpcialBonusData[Game.selectRoom];
    else
        specialExp = 0;
    eventExp = PlCtrl.get_ExpEvent();
    expSmallNum = 0;
    expLargeNum = 0;
    friendNum = EmCtrl.friendNaviNum;
    friendExp = friendNum * 100;
    SetupTresure();
    tresureExp = expSmallNum * 30 + expLargeNum * 100;
    score = KOExp + eventExp + specialExp + friendExp + tresureExp;
    for (i = 0; i < PLUS_ITEM_MAX; i++)
        equipExp[i].flag = PlCtrl.equip[i].priceFlag;
    isItemSet = CheckSPIetmCombination();
    if (isItemSet) {
        for (i = 0; i < PLUS_ITEM_MAX; i++)
            equipExp[i].exp = 0;
        equipExp[1].exp = 20000;
    } else {
        for (i = 0; i < PLUS_ITEM_MAX; i++) {
            if (equipExp[i].flag == 0) {
                equipExp[i].exp = 0;
            } else if (Game.data.player[Game.selectPlayerNo].item[i] == ITEM_NONE) {
                equipExp[i].exp = 0;
            } else {
                equipExp[i].exp = PlCtrl.equip[i].price;
                score += equipExp[i].exp;
            }
        }
    }
    scoreRate = ScoreMultiData[Game.GetRealDifficulty()];
    addExp = score * scoreRate;
    countRest = addExp;
}
