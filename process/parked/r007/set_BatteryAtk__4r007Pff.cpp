/* 97.37%: only `addiu $v0, $zero, 2` (kind) stands first of the constants, in the game last. Registers and stores are equal.
 * Stuck: sched.c, the place of this constant, though its store comes second. With `kind` as the last statement the constant is last, but the stores and registers differ (73.7%).
 * Excluded: about 720 orders of the assignments (`kind` also set twice, first 0 or 2), a setter by reference or pointer, `|=`, `+=`, the value through another member or a local, 5 minutes of permute.py.
 * r004 fills the same work in the order range, power, gauge, flag, kind, type, no, attr, se: here that gives 89%.
 * Next: another form of init() of ATK_CK_WORK (all its users have to stay equal). */
void r007::set_BatteryAtk(f32 *pos, f32 height)
{
    ATK_CK_WORK atk;

    atk.power = height;
    atk.kind = ATK_CK_WORK::ATK_KIND_2;
    atk.flag = ATK_CK_WORK::ATK_FLAG_80 | ATK_CK_WORK::ATK_FLAG_08;
    atk.range = 30.0f;
    atk.type = ATK_CK_WORK::ATK_TYPE_ROOM;
    atk.no = 0;
    atk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    atk.se = ATK_CK_WORK::ATK_SE_NONE;
    Attack_ck_no_enemy(pos, atk);
}
