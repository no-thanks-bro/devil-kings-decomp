/* cPl::set_plAtkWork(ATK_CK_WORK *, f32, CPL_ATK_TYPE, int, u8), 83 instructions, all the same operations, 94%: registers.
   Stuck: in plSkill[type].gauge[step - 1] the game has step - 1 in $v1 and plSkill in $a3; ours has them the other way round.
   Excluded: with and without a pointer to the row, plSkill or the index in a local, inline functions, casts of type,
   permute.py for 5 minutes.
   Next: tools/lreg.py for the priorities of the two. */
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
