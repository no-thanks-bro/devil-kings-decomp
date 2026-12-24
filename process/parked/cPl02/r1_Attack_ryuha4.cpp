/* 92.94%. Next idea: look at the test of the speed (setHalfSpeed as in cEmBase.h) in cases 2, 3 and 4, and at ryuhaEffStep = 1 (the original stores the result of motFramePassCheck). */
void cPl02::r1_Attack_ryuha4()
{
    u32 seq;

    setAttackType(CPL_ATK_TYPE_RYUHA4);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_08;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        ryuhaNext = 0;
        ryuhaEffStep = 0;
        ryuhaLoopNum = 0;
        rno2++;
    case 1: {
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (ryuhaLoopNum == 0 && cPl02_Keyck_ryuha4_0() == 1) {
            if (seqCallfreeChk(seq, SEQ_KEY_OK)) {
                ryuhaNext = 1;
                ryuhaLoopNum = 1;
            } else {
                ryuhaNext = 0;
            }
        }
        if (motFramePassCheck(60.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_1;
        if (motFramePassCheck(130.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_2;
        if (motFramePassCheck(180.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_4;
        if (ryuhaEffTimer % 22 == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        if ((ryuhaEffStep & RYUHA4_EFF_1) && (ryuhaEffTimer & 1) == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_START, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_START, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        if ((ryuhaEffStep & RYUHA4_EFF_2) && (ryuhaEffTimer & 1) == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_START_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_START_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        if ((ryuhaEffStep & RYUHA4_EFF_4) && (ryuhaEffTimer & 3) == 0)
            effect_sys.emi_set(EFF_RYUHA4_BODY_START, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        break;
    }
    case 2:
        if (ryuhaNext == 1) {
            motion.setMotion(motionPtr, MOT_RYUHA4_LOOP, NULL, 0, sequencePtr, MOT_RYUHA4_LOOP, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
            plPadInputClear();
            ryuhaNext = 0;
            ryuhaLoopNum = 0;
            ryuhaEffStep = 0;
            ryuhaLoopMax = 1;
            motSpeed = 1.0f;
            rno2++;
        } else {
            motion.setMotion(motionPtr, MOT_RYUHA4_END, NULL, 0, sequencePtr, MOT_RYUHA4_END, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE);
            plPadInputClear();
            setHalfSpeed(&motion, MOTION_HALF_0, 1.0f);
            attackStep = 2;
            rno2 = 5;
            ryuhaEffStep = 0;
            break;
        }
    case 3: {
        if ((ryuhaEffTimer & 1) == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_BODY, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (ryuhaLoopNum == 0 && cPl02_Keyck_ryuha4_0() == 1) {
            ryuhaLoopNum = 1;
            if (seqCallfreeChk(seq, SEQ_KEY_OK))
                ryuhaNext = 1;
            else
                ryuhaNext = 0;
        }
        if (motFramePassCheck(40.0f) == 1)
            ryuhaEffStep = 1;
        if (ryuhaEffStep == 0)
            motSpeed += ryuhaLoopMax * 0.001f;
        else
            motSpeed -= ryuhaLoopMax * 0.002f;
        setHalfSpeed(&motion, MOTION_HALF_0, motSpeed);
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                if (ryuhaNext == 1) {
                    if (ryuhaLoopMax < RYUHA4_LEVEL_MAX)
                        ryuhaLoopMax++;
                    else
                        ryuhaLoopMax = RYUHA4_LEVEL_MAX;
                } else {
                    rno2++;
                }
                ryuhaEffStep = 0;
                motSpeed = 1.0f;
                ryuhaLoopNum = 0;
                ryuhaNext = 0;
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA4);
        break;
    }
    case 4:
        motion.setMotion(motionPtr, MOT_RYUHA4_END, NULL, 0, sequencePtr, MOT_RYUHA4_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        setHalfSpeed(&motion, MOTION_HALF_0, 1.0f);
        attackStep = 2;
        ryuhaEffStep = 0;
        rno2++;
    case 5: {
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(90.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_1;
        if (motFramePassCheck(25.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_2;
        if (motFramePassCheck(16.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_4;
        if (motFramePassCheck(30.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_8;
        if (motFramePassCheck(46.0f) == 1) {
            ryuhaEffStep &= ~RYUHA4_EFF_8;
            ryuhaEffStep |= RYUHA4_EFF_10;
        }
        if (motFramePassCheck(126.0f) == 1)
            ryuhaEffStep &= ~RYUHA4_EFF_10;
        if (!(ryuhaEffStep & RYUHA4_EFF_1) && ryuhaEffTimer % 22 == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_3, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_3, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        if (!(ryuhaEffStep & RYUHA4_EFF_2) && (ryuhaEffTimer & 1) == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        if (!(ryuhaEffStep & RYUHA4_EFF_4) && (ryuhaEffTimer & 1) == 0)
            effect_sys.emi_set(EFF_RYUHA4_BODY, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (ryuhaEffStep & RYUHA4_EFF_8)
            effect_sys.emi_set(EFF_RYUHA4_END, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if ((ryuhaEffStep & RYUHA4_EFF_10) && (ryuhaEffTimer & 1) == 0) {
            if (check_EmPl() != 1) {
                effect_sys.emi_set(EFF_RYUHA4_END_2, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                effect_sys.emi_set(EFF_RYUHA4_END_3, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            } else {
                effect_sys.emi_set(EFF_RYUHA4_END_2, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
    }
    ryuhaEffTimer++;
    ryuhaEffTimer %= 100;
}
