/* 38 %. The game loads unitWork once in front of the switch ($t1) and uses it for the first store of each case; only the default loads it
   again, and so does every second store. Excluded: a local that is not used (it goes away), all orders of the cases.
   Next idea: something in front of the switch that reads unitWork and stays (a test, an inline function). */
void cEmGroupInfo::setNaviMapEffect(u8 unitNo, u8 effect)
{
    switch (effect) {
    case NAVI_EFFECT_SHORT:
        unitWork[unitNo].naviEffect = NAVI_EFFECT_OFF;
        unitWork[unitNo].naviEffectTime = 180;
        break;
    case NAVI_EFFECT_OFF:
        unitWork[unitNo].naviEffect = NAVI_EFFECT_OFF;
        unitWork[unitNo].naviEffectTime = -1;
        break;
    case NAVI_EFFECT_1:
    case NAVI_EFFECT_2:
        unitWork[unitNo].naviEffect = effect;
        unitWork[unitNo].naviEffectTime = 1;
        break;
    default:
        unitWork[unitNo].naviEffect = effect;
        unitWork[unitNo].naviEffectTime = 0;
        break;
    }
}
