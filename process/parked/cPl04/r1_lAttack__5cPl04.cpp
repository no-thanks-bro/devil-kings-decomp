/* r1_lAttack__5cPl04 (1,916 bytes): 99.58%, two registers differ, both in the block of MOT_L_ATTACK_ARM: `side` gets $v0, needs $v1
   (game: lbu v1; sll v0,v1,1; addu v0,v0,v1; ours: lbu v0; sll v1,v0,1; addu v0,v1,v0). `side + side * 2` is only a stand-in that
   comes nearer than `side * MOT_L_ATTACK_SIDE_NUM` (98.33%, 8 registers); the block of MOT_L_ATTACK_ARM_BACK is right with the plain form.
   Excluded: setMotionHalf() as `int` (breaks r1_Attack_ryuha4), one `u32 seq` at the top, an inline function for the number or the call,
   a variable for each block (two `daddu` fewer), int / u32 / s16 / u8 in between, leg number + 1, the order of legMotNo / armStep /
   motionNo, `mot` in this block, 5 minutes of tools/permute.py from the plain form. It does not call pl_AttackCk().
   Also excluded: the number written out in the call or cast to u8 there, `side` in an `int` in front of the two stores, the product and the
   sum in two statements, permute.py from this version and from the plain form (7 minutes each).
   Seen in the dump of the plain form: only this block is wrong. `side` gets $v0 and the product $v1, needed the other way round; motionNo
   (one variable for both blocks) then follows the product into $v1, and that is what makes the second block differ too.
   Next: the local allocator deals out `side` before the product here; the block needs the product first. */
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
                motionNo = side + side * 2 + MOT_L_ATTACK_ARM;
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
