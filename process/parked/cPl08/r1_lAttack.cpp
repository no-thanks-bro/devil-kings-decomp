/* 98.93% (467 of 466 instructions). Stuck: the number of the motion without the weapon at 0xB0: the game tests attackStep 4, 5, 6 one after the other
   (beq, beq, bne) and all three jump to one "li a2,0x9B"; ours makes a movz for the last test.
   Excluded: an || of the three (becomes a range test, 96.6%); no as u8 (97.4%).
   Next: a switch, or the arms with a statement more that the compiler joins; r1_lAttackBack has the same place. */
void cPl08::r1_lAttack()
{
    ATK_CK_WORK work;

    plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_08;
    setAttackType(CPL_ATK_TYPE_L);
    switch (rno2) {
    case 0: {
        int no;
        setlAtkStep();
        if (bareHand) {
            no = MOT_BARE_L_ATTACK + attackStep * 2;
            if (attackStep == 4)
                no = MOT_BARE_L_ATTACK_5;
            else if (attackStep == 5)
                no = MOT_BARE_L_ATTACK_5;
            else if (attackStep == 6)
                no = MOT_BARE_L_ATTACK_5;
        } else {
            no = PL_MOT_L_ATTACK + attackStep * 2;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        attackStep++;
        rno2 = 1;
        plPadInputClear();
    }
    case 1:
        plStatus |= PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8) {
                    setRno12(PL_RNO1_L_ATTACK_BACK, 0);
                } else {
                    plStatus |= PL_STATUS_NO_CANCEL;
                    pl_to_normal();
                }
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_NO_CANCEL;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_L_ATTACK_4 && motFramePassCheck(26.0f) == 1) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_L_ATTACK_4_WATER, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                else
                    effect_sys.emi_set(EFF_L_ATTACK_4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_L_ATTACK_8 && motFramePassCheck(36.0f) == 1) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_L_ATTACK_8_WATER, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                else
                    effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK) {
                if (frameCnt % 5 == 0)
                    plSeReq3D(PL_SE_BANK_PL, 22, pos);
                if (frameCnt % 2 == 0)
                    effect_sys.emi_set(EFF_BARE_L_ATTACK, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_2) {
                if (frameCnt % 5 == 0)
                    plSeReq3D(PL_SE_BANK_PL, 22, pos);
                if (frameCnt % 2 == 0)
                    effect_sys.emi_set(EFF_BARE_L_ATTACK, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_3) {
                if (frameCnt % 5 == 0)
                    plSeReq3D(PL_SE_BANK_PL, 22, pos);
                if (frameCnt % 2 == 0)
                    effect_sys.emi_set(EFF_BARE_L_ATTACK, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_4 && frameCnt % 2 == 0)
                effect_sys.emi_set(EFF_BARE_L_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            if (attackStep == 5 && motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_5 && frameCnt % 2 == 0) {
                effect_sys.emi_set(EFF_BARE_L_ATTACK_5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                plSeReq3D(PL_SE_BANK_PL, 23, pos);
            }
            if (attackStep == 6 && motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_5 && frameCnt % 2 == 0) {
                effect_sys.emi_set(EFF_BARE_L_ATTACK_5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                plSeReq3D(PL_SE_BANK_PL, 23, pos);
            }
            if (attackStep == 7 && motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_5 && frameCnt % 2 == 0) {
                plSeReq3D(PL_SE_BANK_PL, 23, pos);
                effect_sys.emi_set(EFF_BARE_L_ATTACK_5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_8) {
                if (motFramePassCheck(1.0f) == 1)
                    plSeReq3D(PL_SE_BANK_PL, 24, pos);
                if (motFramePassCheck(32.0f) == 1) {
                    attackFlag[CPL_ATK_TYPE_L][7] &= ~ATK_CK_WORK::ATK_FLAG_04;
                    if (check_EmPl() != 1)
                        attackFlag[CPL_ATK_TYPE_L][7] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
                    else
                        attackFlag[CPL_ATK_TYPE_L][7] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
                    effect_sys.emi_set(EFF_BARE_L_ATTACK_8, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                }
            } else {
                attackFlag[CPL_ATK_TYPE_L][7] = 0;
            }
        }
        break;
    }
}
