/* 91 %, 100 of 100. Stuck: the game loads hitNum for the first test through $v1 and copies it to $s4, ours has the pointer in $s3 at once. Next idea: an inline getter of oba called for each test, i before myOba. */
void cEmBase::em_oba_hit_ck()
{
    emBaseFlg &= ~EMBASEFLG_OBA_HIT;
    if (emBaseFlg & EMBASEFLG_CLIP)
        return;
    if (!(emBaseFlg2 & EMBASEFLG2_NO_OBA) && oba.Oba_ck_hit(0))
        emBaseFlg |= EMBASEFLG_OBA_HIT;
    if (!(emBaseFlg & EMBASEFLG_10) && (emBaseFlgDm & 0x1800000) && !(emBaseFlg & EMBASEFLG_NO_PUSH)) {
        cOba *myOba = &oba;
        for (u8 i = 0; i < myOba->hitNum; i++) {
            cEmBase *em = (cEmBase *)myOba->hitEm[i];
            if (((em->emBaseFlgDm & 0x80000000) || em->emBaseFlgDm == 0) && !(em->emBaseFlg & EMBASEFLG_ON_MAT_100)
                && !busyouCk(1) && !(em->emBaseFlg2 & EMBASEFLG2_NO_PUSHED) && !(em->emBaseFlg & EMBASEFLG_10)) {
                em->emBaseFlg |= EMBASEFLG_DM_PUSHED;
                memset(&em->dm.atk, 0, sizeof(em->dm.atk));
                em->dm.emflg = 0;
                copyVec(em->dm.pos, dm.pos);
                em->dm.effAng = 0.0f;
                em->dm.ang = dm.ang;
                break;
            }
        }
    }
}
