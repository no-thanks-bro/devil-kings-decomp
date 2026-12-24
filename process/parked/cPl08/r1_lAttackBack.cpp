/* 93.15% (73 of 72 instructions). Stuck: the same place as in r1_lAttack: the tests of attackStep 5, 6, 7, ours makes a movz for the last one.
   Excluded: an || of the three (81.9%); no as u8 (83.8%).
   Next: solve it here, it is the smaller one, then take it over to r1_lAttack. */
void cPl08::r1_lAttackBack()
{
    switch (rno2) {
    case 0: {
        int no;
        resetWepMove();
        if (bareHand) {
            no = MOT_BARE_L_ATTACK + 1 + (attackStep - 1) * 2;
            if (attackStep == 5)
                no = MOT_BARE_L_ATTACK_5_BACK;
            else if (attackStep == 6)
                no = MOT_BARE_L_ATTACK_5_BACK;
            else if (attackStep == 7)
                no = MOT_BARE_L_ATTACK_5_BACK;
        } else {
            no = PL_MOT_L_ATTACK_BACK + (attackStep - 1) * 2;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        rno2 = 1;
    }
    case 1:
        plStatus |= PL_STATUS_L_ATTACK_BACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}
