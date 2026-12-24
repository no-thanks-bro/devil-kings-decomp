/* 77 %, 39 of 39, order only in the first block: the game loads child, then emflg, before the addresses. Excluded: a local for the matrix. Next idea: getEmflg(), a getter for child. */
void cEmBase::em_kage_del()
{
    f32 (*mat)[4][4] = partsMat(child);

    emflg &= ~EMFLG_KAGE;
    effect_sys.eff_del(EFF_KAGE, cEFF_SYSTEM::EFF_KIND_2, mat, this, 0);
    effect_sys.eff_del(EFF_ALL, EFF_KIND_ALL, NULL, this, 0);
    attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
    emBaseFlg &= ~EMBASEFLG_ATTR_EFF;
    attrEffTime = 0;
}
