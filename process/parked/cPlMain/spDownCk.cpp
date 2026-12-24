/* cPl::spDownCk(u32), 32 instructions, 93.75%: order of two instructions.
   Stuck: have += hp stands before the comparison hp < rest in the game, and the result of the comparison is in $v0;
   ours compares first, with the result in $v1.
   Excluded: ?: and if/else in both directions, the sum, hp or the comparison in a local, rest <= hp, permute.py for 5 minutes.
   Also the inline getters of cPl.h, inline functions that add and limit, the sum in a variable of its own, both arms written out (27 forms in all).
   The part above needs rest computed before the test of the flag.
   Next: tools/lreg.py; the result of the comparison has to get $v0. */
int cPl::spDownCk(u32 percent)
{
    int max;
    int need;
    int have;

    if (percent >= 100)
        need = maxSuperComboGauge;
    else
        need = maxSuperComboGauge / 100 * percent;
    max = maxSuperComboGauge;
    have = max;
    if (superComboGaugeStock == 0) {
        have = superComboGauge;
        if (have >= max) {
            have = max;
        } else {
            int rest = max - have;
            if (equipFlag & PL_EQUIPFLG_HP_GAUGE) {
                have += hp;
                if (hp >= rest)
                    have = max;
            }
        }
    }
    return have >= need;
}
