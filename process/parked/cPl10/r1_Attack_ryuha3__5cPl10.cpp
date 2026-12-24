/* 98.73%, 2 places, order only. Case 1: "addiu a2, v1, 0xA0" (motNo) lands in the slot of the test of timer3, the game
 * has the store of rno2 there and motNo earlier.
 * Excluded: every order of rno2++, timer2 = 0, motNo and blend; blend by if/else, ?: or switch; motNo as u8, s16, int;
 * timer3 in a local; permute.py for 5 minutes found nothing.
 * Also excluded: the sum written in the call (92 to 95%), setMotion twice in if/else (86%), blend as a variable of the whole
 * function, "motNo = MOT_RYUHA3; motNo += timer3;", rno2++ behind the if (96%), rno2 = 2.
 * Next: a helper that takes the number of the motion and the blend.
 */
void cPl10::r1_Attack_ryuha3()
{
    u32 motNo;

    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    switch (rno2) {
    case 0:
        rno2++;
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        timer3 = 0;
    case 1: {
        rno2++;
        timer2 = 0;
        motNo = MOT_RYUHA3 + timer3;
        f32 blend = 10.0f;
        if (timer3)
            blend = 0.0f;
        motion.setMotion(motionPtr, motNo, NULL, 0, sequencePtr, motNo, 0.0f, blend,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
    }
    case 2:
        plStatus |= PL_STATUS_08;
        if (!motStopTimer) {
            if (cPl10_Keyck_ryuha3_0() == 1)
                timer2++;
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                if (timer2 >= 2) {
                    rno2 = 1;
                    timer3++;
                    if (timer3 >= 4)
                        timer3 -= 2;
                } else {
                    rno2++;
                }
            }
            hyaku_eff_set();
        }
        break;
    case 3:
        rno2++;
        switch (timer3) {
        case 0:
            motNo = MOT_RYUHA3_END;
            break;
        case 2:
            motNo = MOT_RYUHA3_END_3;
            break;
        case 1:
        case 3:
            motNo = MOT_RYUHA3_END_2;
            break;
        }
        motion.setMotion(motionPtr, motNo, NULL, 0, sequencePtr, motNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    case 4:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            hyaku_eff_set();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}
