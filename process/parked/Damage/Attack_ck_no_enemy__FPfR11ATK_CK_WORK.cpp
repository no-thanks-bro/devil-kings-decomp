/* 94.4%: `a0 = &DmCtrl` stands in front of `a3 = a2` and `a1 = 0`, needs to stand behind them.
   Excluded: a local for em, end, parent or &DmCtrl. Next idea: another return type or a helper in between.
   Also excluded: a reference or an inline function around both calls, `NULL` with a cast, `return`, 1,700 versions of permute.py. */
void Attack_ck_no_enemy(f32 *pos, ATK_CK_WORK &work)
{
    f32 *end = pos;

    DmCtrl.init_atk(NULL, pos, end, &work, NULL);
    DmCtrl.attack_ck();
}
