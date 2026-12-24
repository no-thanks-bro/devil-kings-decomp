/* cPl::setDamageEff(), 96%: the same instructions, two registers swapped.
   Stuck: dm.effAng and 1.0f. The game has effAng in $f0 and 1.0f in $f1; ours has them the other way round,
   and with them the order of the stores to dir[1] and dir[3].
   Excluded: other orders of the four statements, permute.py for 4 minutes.
   Next: another way to fill the vector (an inline function that sets it). */
void cPl::setDamageEff()
{
    if (check_EmPl()) {
        hit_mark_eff_call();
    } else {
        VEC ang;
        VEC dir;
        u32 effNo;

        dir[0] = 0.0f;
        dir[1] = dm.effAng;
        dir[2] = 0.0f;
        dir[3] = 1.0f;
        copyVec(ang, dir);
        ang[0] = GameRand_set_sp1_1() * 1.5707964f;
        switch (dm.atk.type) {
        case 24:
            effNo = EFF_DAMAGE_24;
            break;
        case 19:
        case 21:
            effNo = EFF_DAMAGE;
            break;
        case 20:
        default:
            effNo = EFF_DAMAGE;
            break;
        }
        if (dm.atk.attr == ATK_CK_WORK::ATK_ATTR_NONE)
            effect_sys.emi_set(effNo, NULL, NULL, getPartsPtr(1)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
    u32 guard = 0;
    switch (dm.atk.attr) {
    case ATK_CK_WORK::ATK_ATTR_FIRE:
        guard = PL_EQUIPFLG_NO_FIRE;
        break;
    case ATK_CK_WORK::ATK_ATTR_DARK:
        guard = PL_EQUIPFLG_NO_DARK;
        break;
    case ATK_CK_WORK::ATK_ATTR_THUNDER:
        guard = PL_EQUIPFLG_NO_THUNDER;
        break;
    case ATK_CK_WORK::ATK_ATTR_ICE:
        guard = PL_EQUIPFLG_NO_ICE;
        break;
    }
    if (!(equipFlag & guard))
        zokusei_mark_eff_call();
}
