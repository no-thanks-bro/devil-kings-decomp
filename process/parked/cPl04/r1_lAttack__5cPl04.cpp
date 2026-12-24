/* r1_lAttack__5cPl04 (1,916 bytes): 98.33%, same operations, 8 registers differ.
   motionNo gets $v1, needs $v0: in the block of MOT_L_ATTACK_ARM `side` must be in $v1 and the number in $v0; in the block of
   MOT_L_ATTACK_ARM_BACK the number is worked out in $v1 and cut to 8 bits into $v0.
   Excluded: a variable for each block or no variable (two `daddu` fewer), `int`, one variable for the legs too.
   `mot` is needed for `0x130($s2)`. Next: tools/lreg.py; a 5-minute tools/permute.py was cut off without a result. */
void cPl04::r1_lAttack()
{
    u8 motionNo;

    plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_08;
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        if (plStatusOld & PL_STATUS_L_ATTACK) {
            if (attackStep > 8)
                attackStep = 0;
            isCombo = 1;
        } else {
            isCombo = 0;
            legMotNo = 0;
            attackStep = 0;
        }
        attackStep++;
        if (padBit & PL_PAD_BIT_MOVE) {
            Direction_ck();
            if (isCombo == 0)
                shotAng = stickAng;
            if (turn == TURN_NONE) {
                if (shotAng > 0xA000 && shotAng < 0xE000) {
                    if ((stickAng > 0 && stickAng < ((shotAng + 0x6000) & 0xFFFF)) ||
                        (stickAng < 0xFFFF && stickAng > ((shotAng + 0x2000) & 0xFFFF)))
                        turn = TURN_L;
                } else {
                    if (stickAng > ((shotAng + 0x2000) & 0xFFFF) && stickAng < ((shotAng + 0x6000) & 0xFFFF))
                        turn = TURN_L;
                }
                if (shotAng > 0x2000 && shotAng < 0x6000) {
                    if ((stickAng > 0 && stickAng < ((shotAng - 0x2000) & 0xFFFF)) ||
                        (stickAng < 0xFFFF && stickAng > ((shotAng - 0x6000) & 0xFFFF)))
                        turn = TURN_R;
                } else {
                    if (stickAng > ((shotAng - 0x6000) & 0xFFFF) && stickAng < ((shotAng - 0x2000) & 0xFFFF))
                        turn = TURN_R;
                }
            } else if (turn == TURN_L) {
                turn = TURN_NONE;
                if (shotAng > 0x2000 && shotAng < 0x6000) {
                    if ((stickAng > 0 && stickAng < ((shotAng - 0x2000) & 0xFFFF)) ||
                        (stickAng < 0xFFFF && stickAng > ((shotAng - 0x6000) & 0xFFFF)))
                        turn = TURN_R;
                } else {
                    if (stickAng > ((shotAng - 0x6000) & 0xFFFF) && stickAng < ((shotAng - 0x2000) & 0xFFFF))
                        turn = TURN_R;
                }
            } else {
                turn = TURN_NONE;
                if (shotAng > 0xA000 && shotAng < 0xE000) {
                    if ((stickAng > 0 && stickAng < ((shotAng + 0x6000) & 0xFFFF)) ||
                        (stickAng < 0xFFFF && stickAng > ((shotAng + 0x2000) & 0xFFFF)))
                        turn = TURN_L;
                } else {
                    if (stickAng > ((shotAng + 0x2000) & 0xFFFF) && stickAng < ((shotAng + 0x6000) & 0xFFFF))
                        turn = TURN_L;
                }
            }
            wholeBody = 0;
            if (turn == TURN_L) {
                wholeBody = 1;
                side = 1;
                legMotNo = MOT_L_ATTACK_TURN_L;
                motion.setMotion(motionPtr, MOT_L_ATTACK_TURN_L, motionPtr, MOT_L_ATTACK_TURN_L, sequencePtr,
                                 MOT_L_ATTACK_TURN_L, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
            } else if (turn == TURN_R) {
                wholeBody = 1;
                side = 0;
                legMotNo = MOT_L_ATTACK_TURN_R;
                motion.setMotion(motionPtr, MOT_L_ATTACK_TURN_R, motionPtr, MOT_L_ATTACK_TURN_R, sequencePtr,
                                 MOT_L_ATTACK_TURN_R, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
            } else {
                shotAng = stickAng;
                wholeBody = 0;
                u8 legNo = MOT_L_ATTACK_LEG + side * MOT_L_ATTACK_SIDE_NUM;
                if (legNo != legMotNo)
                    motion.setMotionHalf(motionPtr, legNo, sequencePtr, legNo, 0.0f, 0.0f,
                                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP, MOTION_HALF_0);
                legMotNo = legNo;
                armStep = ARM_STEP_SHOT;
                motionNo = MOT_L_ATTACK_ARM + side * MOT_L_ATTACK_SIDE_NUM;
                motion.setMotionHalf(motionPtr, motionNo, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE,
                                     MOTION_HALF_1);
            }
        } else {
            side = 0;
            turn = TURN_NONE;
            legMotNo = 0;
            wholeBody = 1;
            shotAng = stickAng;
            motion.setMotion(motionPtr, MOT_L_ATTACK_STAND, NULL, 0, sequencePtr, MOT_L_ATTACK_STAND, 0.0f, 0.0f,
                             _Motion::FLAG_ROOT_MOVE);
        }
        resetWepMove();
        rno2 = 1;
        plPadInputClear();
    case 1:
        if (!motStopTimer) {
            u32 seq;
            if (wholeBody) {
                if (motion.moveMotion() == _Motion::STATE_END)
                    pl_to_normal();
                seq = motion.motion[MOTION_HALF_0].seqFlag;
            } else {
                if (armStep == ARM_STEP_BACK_START) {
                    armStep = ARM_STEP_BACK;
                    motionNo = MOT_L_ATTACK_ARM_BACK + side * MOT_L_ATTACK_SIDE_NUM;
                    motion.setMotionHalf(motionPtr, motionNo, sequencePtr, motionNo,
                                         motion.motion[MOTION_HALF_0].frame, 0.0f, _Motion::FLAG_ROOT_MOVE,
                                         MOTION_HALF_1);
                }
                cMotion2 *mot = &motion;
                mot->moveMotion();
                if (mot->motion[MOTION_HALF_1].state == _Motion::STATE_END) {
                    if (armStep == ARM_STEP_BACK) {
                        armStep = ARM_STEP_SHOT;
                        pl_to_normal();
                    } else {
                        armStep = ARM_STEP_BACK_START;
                    }
                }
                seq = motion.motion[MOTION_HALF_0].seqFlag | motion.motion[MOTION_HALF_1].seqFlag;
            }
            if (seqCallfreeChk(seq, SEQ_SHOT_R)) {
                plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
                plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
                setShotEff(this, WEP_GUN_R);
                plSeReq3D(PL_SE_BANK_WEP, attackStep - 1, pos);
            }
            if (seqCallfreeChk(seq, SEQ_SHOT_L)) {
                plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
                plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
                setShotEff(this, WEP_GUN_L);
                plSeReq3D(PL_SE_BANK_WEP, attackStep - 1, pos);
            }
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_NO_CANCEL;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        }
        break;
    }
}
