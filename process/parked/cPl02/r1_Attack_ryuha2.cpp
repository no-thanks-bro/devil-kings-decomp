/* 95.59%. Stuck: four instructions short, a beql less. The two attackFlag[RYUHA2] are loaded into other registers. The rest of ryuhaEffStep by 11 is worked out and never stored:
 * the original has the test of the divisor for zero (li 0xB; beql; break) and no division. Next idea: another form of that statement. */
void cPl02::r1_Attack_ryuha2()
{
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_08;
    ckPlFlagBits |= CK_RYUHA2;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackFlag[CPL_ATK_TYPE_RYUHA2][0] &= ~ATK_CK_WORK::ATK_FLAG_80;
        attackFlag[CPL_ATK_TYPE_RYUHA2][1] &= ~ATK_CK_WORK::ATK_FLAG_80;
        plPadInputClear();
        attackStep = 1;
        timer = 0;
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2:
        motion.setMotion(motionPtr, MOT_RYUHA2_LOOP, NULL, 0, sequencePtr, MOT_RYUHA2_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        timer = 1;
        timer2 = 0;
        plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
        rno2++;
    case 3:
        if (cPl02_Keyck_ryuha2_0() != 1) {
            rno2++;
            break;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                attackFlag[CPL_ATK_TYPE_RYUHA2][0] |= ATK_CK_WORK::ATK_FLAG_80;
                attackFlag[CPL_ATK_TYPE_RYUHA2][1] |= ATK_CK_WORK::ATK_FLAG_80;
                attackStep = 2;
                rno2++;
            }
        }
        if (ryuhaEffStep % 3 == 0) {
            effect_sys.emi_set(EFF_RYUHA2_WEP_LOOP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_RYUHA2_WEP_LOOP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        if (motFramePassCheck(1.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(20.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(40.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(60.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(80.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(100.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(120.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        break;
    case 4:
        motion.setMotion(motionPtr, MOT_RYUHA2_END, NULL, 0, sequencePtr, MOT_RYUHA2_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plSeReq3D(PL_SE_BANK_USERYUHA, 4, pos);
        rno2++;
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~CK_RYUHA2;
                pl_to_normal();
            }
        }
        if (motFramePassCheck(64.0f) == 1)
            attackStep = 3;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        if (motFramePassCheck(26.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA2_WEP0, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motFramePassCheck(33.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA2_WEP1, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motFramePassCheck(66.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA2_GROUND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motFramePassCheck(100.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA2_WEP0_3, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_RYUHA2_WEP1_3, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            timer = 0;
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
    ryuhaEffStep++;
    ryuhaEffStep % 11; /* the game's own slip: the rest is not used */
    if (timer != 0) {
        timer2 %= 10;
        if (timer2 == 0) {
            effect_sys.emi_set(EFF_WEP_LOOP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_WEP_LOOP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        timer2++;
    }
}
