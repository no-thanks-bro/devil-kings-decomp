/* cPl::set_plAtkWork(ATK_CK_WORK *, f32, CPL_ATK_TYPE, int, u8), 94%: order.
   Stuck: the same as in calcAttackPowerSub: the game computes (step - 1) * 2 + type * 52 and adds the address of
   plSkill last; ours adds the table first.
   Next: see calcAttackPowerSub. */
void cPl::set_plAtkWork(ATK_CK_WORK *work, f32 range, CPL_ATK_TYPE type, int step, u8 hitNum)
{
    work->type = type;
    work->no = step;
    work->range = range;
    work->flag = getAtkFlagSub(type, step);
    calcAttackAttrSub(&work->attr, type);
    work->power = calcAttackPowerSub(&work->attr, type, step);
    _PLAYER_SKILL *skill = &plSkill[type];
    work->gauge = skill->gauge[step - 1];
    work->kind = getAtkKindSub(type, step);
    work->field_0x11 = plPowerType;
    work->hitNum = hitNum;
    int no = atkParamNoTbl[type * 8 + step - 1];
    if (no != 0)
        work->param = atkParamTbl[no];
}
