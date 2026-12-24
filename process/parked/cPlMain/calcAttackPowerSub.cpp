/* cPl::calcAttackPowerSub(u8 *, CPL_ATK_TYPE, int), 139 instructions, all the same operations, 94%: order.
   Stuck: the address of plSkill[type].power[step - 1]. The game adds (step - 1) * 4 to type * 52 first and the
   address of the table last; ours adds the table first.
   Excluded: a pointer to the row, to power or to the element, the index in a local, offsets by hand, power before atkWepPower.
   Next: the same sum is in set_plAtkWork; what settles one settles both. */
f32 cPl::calcAttackPowerSub(u8 *attr, CPL_ATK_TYPE type, int step)
{
    if (type == CPL_ATK_TYPE_17)
        return *(plSkill[CPL_ATK_TYPE_17].power + step - 1);
    f32 power = atkBasePower * atkBasePowerRate;
    if (check_EmPl()) {
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_EMPL_POWER) == 1) {
            if (nameId != -1)
                power *= 0.95f;
            else
                power *= 1.1f;
        }
    }
    power += atkWepPower;
    _PLAYER_SKILL *skill = &plSkill[type];
    power += skill->power[step - 1];
    power += atkEquipPower;
    if (spStatFlag & SP_STAT_ATK)
        power += spStatAtk;
    if (spStatFlag & SP_STAT_ATK_HALF)
        power *= 0.5f;
    if (plFlag & PLFLG_100) {
        f32 rate[6] = { 1.0f, 1.1f, 1.2f, 1.4f, 1.6f, 2.0f };
        if (field_0xc55 >= 0)
            power *= rate[field_0xc55 % 6];
    }
    power *= atkRate;
    if (type == CPL_ATK_TYPE_L2 && (equipFlag & PL_EQUIPFLG_L2_DOUBLE))
        power *= 2.0f;
    if (plFlag & PLFLG_DEVIL)
        power *= 2.0f;
    if (plFlag & PLFLG_FEVER)
        power *= EmCtrl.getFeverDamageRate();
    if (plFlag & PLFLG_FEVER_2)
        power *= EmCtrl.getFeverDamageRate();
    return power;
}
