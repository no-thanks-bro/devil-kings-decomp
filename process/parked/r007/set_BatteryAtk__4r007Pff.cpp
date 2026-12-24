/* 97.37%: only `addiu $v0, $zero, 2` (field_0x10) stands first of the constants, in the game last. Registers and stores are equal.
 * Stuck: sched.c, the place of this constant, though its store comes second.
 * Excluded: about 350 orders of the assignments, `|=` for the flags, the values of the constructor written again, a local for the 2.
 * r004 fills the same work in the order range, height, 0a, flag, 10, 09, 08, 34, 35: here that gives 89%.
 * Next: another form of the constructor of ATK_CK_WORK or an inline function that sets field_0x10. */
void r007::set_BatteryAtk(f32 *pos, f32 height)
{
    ATK_CK_WORK atk;

    atk.height = height;
    atk.field_0x10 = 2;
    atk.flag = ATK_CK_WORK::ATK_FLAG_80 | ATK_CK_WORK::ATK_FLAG_08;
    atk.range = 30.0f;
    atk.field_0x09 = 19;
    atk.field_0x08 = 0;
    atk.field_0x34 = 5;
    atk.field_0x35 = 29;
    Attack_ck_no_enemy(pos, atk);
}
