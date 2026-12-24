/* 99.70% (334 of 334 instructions). Stuck: "lui a0,effect_sys" at 0x488 stands earlier in the game (case 4, the effects on the ground).
   Excluded: nothing yet.
   Next: the arms the other way round (if (bareHand) first), or the number of the effect in a local and one call. */
void cPl08::r1_hAttackJump()
{
    ATK_CK_WORK work;
    int no;

    switch (rno2) {
    case 0:
        if (bareHand) {
            no = MOT_BARE_H_ATTACK_JUMP;
            effect_sys.emi_set(EFF_BARE_H_ATTACK_JUMP, NULL, NULL, getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        } else {
            no = MOT_H_ATTACK_JUMP;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, 0);
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        attackStep++;
        speedY = jumpSpeed / 5.0f;
        gravity = gravityDef / 5.4f;
        plStatus |= PL_STATUS_JUMP_U;
        plStatus &= ~PL_STATUS_JUMP_D;
        plStatusOld &= ~PL_STATUS_JUMP_D;
        plPadInputClear();
        if (bareHand)
            plSeReq3D(PL_SE_BANK_PL, 25, pos);
        rno2 = 1;
    case 1:
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2:
        rno2++;
        if (bareHand) {
            no = MOT_BARE_H_ATTACK_JUMP_LOOP;
            wep1On = 1;
        } else {
            no = MOT_H_ATTACK_JUMP_LOOP;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_LOOP);
        plSeReq3D(PL_SE_BANK_PL, 45, pos);
        plSeReq3D(PL_SE_BANK_PL, 2, pos);
    case 3:
        plStatus |= PL_STATUS_08;
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
        break;
    case 4:
        rno2++;
        if (bareHand)
            no = MOT_BARE_H_ATTACK_JUMP_LAND;
        else
            no = MOT_H_ATTACK_JUMP_LAND;
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        timer = 0;
        if (!bareHand) {
            if (floorFlag & FLOOR_WATER)
                effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            else
                effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        } else {
            if (floorFlag & FLOOR_WATER)
                effect_sys.emi_set(EFF_BARE_GROUND_HIT_WATER, NULL, NULL, worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            else
                effect_sys.emi_set(EFF_BARE_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        plSeReq3D(PL_SE_BANK_PL, 4, pos);
        copyVec(airMove, unitVec);
    case 5: {
        plStatus |= PL_STATUS_H_ATK_LAND | PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_NO_CANCEL;
                pl_to_normal();
            }
        }
        if (motFramePassCheck(20.0f) == 1) {
            wep1On = 0;
            if (bareHand)
                effect_sys.emi_set(EFF_H_ATTACK_JUMP_WEP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        }
        timer++;
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & (PL_SEQ_CANCEL_NORM | PL_SEQ_CANCEL_ATK))
            resetAttackStep();
        checkPadChangeAction(&seq);
        break;
    }
    }
    if (plStatus & PL_STATUS_SP_COMBO)
        setAttackType(CPL_ATK_TYPE_SP);
}
