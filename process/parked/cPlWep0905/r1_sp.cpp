/* r1_sp__10cPlWep0905, 296 instructions, 99.32%: only 2 registers, the rest and the data are equal.
   Stuck: at +0x3D0 `seqFlag & SEQ_ATTACK_SP` goes into $v0 in the game, here into $v1. The compiler has joined this test of the
   cases 1, 2 and 3 into one place; the copy that stays seems to be that of another case.
   Excluded: nothing yet, no variants were tried.
   Next idea: the test written once for the three cases, or in another form in one of them; then permute.py. */
void cPlWep0905::r1_sp()
{
    if (parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_SP) {
        rno1 = R1_WAIT;
        rno2 = 0;
        Hide();
        return;
    }
    switch (rno2) {
    case 0:
        Hide();
        if (parentPl->motion.motion[MOTION_HALF_0].frame >= 45.0f) {
            rno2++;
            motion.setMotion(motionPtr, MOT_SP_COMBO_LOOP, NULL, 0, sequencePtr, MOT_SP_COMBO_LOOP, 0.0f, 0.0f,
                             _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
            ang[1] = parentPl->ang[1];
            spDist = 0.0f;
            spAng = bunshinNo * 120 - 180;
            copyVec(pos, parentPl->pos);
            effect_sys.emi_set(EFF_SP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        break;
    case 1:
        Show();
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].frame >= 14.0f)
            rno2++;
        else if (motion.motion[MOTION_HALF_0].oldFrame < 6.0f && motion.motion[MOTION_HALF_0].frame >= 6.0f)
            effect_sys.emi_set(EFF_SP_HAND, NULL, NULL, getPartsPtr(8)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0,
                               0);
        spDist += 1.0f;
        set_sp_kage_pos(spAng, spDist);
        if (motion.motion[MOTION_HALF_0].seqFlag & SEQ_ATTACK_SP)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    case 2:
        Show();
        motion.moveMotion();
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == MOT_SP_COMBO_END) {
            rno2++;
            motion.setMotion(motionPtr, MOT_SP_COMBO_END_2, NULL, 0, sequencePtr, MOT_SP_COMBO_END_2, 0.0f, 0.0f, 0);
        }
        set_sp_kage_pos(spAng, spDist);
        if (motion.motion[MOTION_HALF_0].seqFlag & SEQ_ATTACK_SP)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    case 3:
        Show();
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].oldFrame < 19.0f && motion.motion[MOTION_HALF_0].frame >= 19.0f)
            effect_sys.eff_del(EFF_SP_HAND, cEFF_SYSTEM::EFF_KIND_99, getPartsPtr(8)->worldMat, this, 0);
        if (motion.motion[MOTION_HALF_0].frame >= 28.0f) {
            rno2++;
            effect_sys.eff_del(EFF_SP, cEFF_SYSTEM::EFF_KIND_99, worldMat, this, 0);
        }
        spDist += 160.0f * 0.01f;
        spAng += 6;
        if (spAng >= 180)
            spAng -= 360;
        set_sp_kage_pos(spAng, spDist);
        if (motion.motion[MOTION_HALF_0].seqFlag & SEQ_ATTACK_SP)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    case 4:
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].frame >= 40.0f && motion.motion[MOTION_HALF_0].oldFrame < 40.0f)
            effect_sys.emi_set(EFF_SP_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motion.motion[MOTION_HALF_0].frame >= 40.0f) {
            if (alpha > 4)
                alpha -= 4;
            else
                alpha = 0;
        }
        break;
    }
}
