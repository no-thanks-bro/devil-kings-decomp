/* r1_spCombo__5cPl09, 696 instructions, 99.57%: only 3 registers, the rest and the data are equal.
   Stuck: `timer += 2;` behind pl_AttackCk, the last thing in the block of case 5: the game loads timer into $v1, here into $v0.
   Excluded: timer = timer + 2, twice timer++, (f32)timer, another local in the block; a search with permute.py was
   broken off before its end, without a better form until then.
   Next idea: something that keeps $v0 busy there (the result of pl_AttackCk), then permute.py for 10 minutes. */
void cPl09::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_08;
    setAttackType(CPL_ATK_TYPE_SP);
    zanzouKindSub = 0;
    zanzouKind = 0;
    switch (rno2) {
    case 0:
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        plWep[2]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        plWep[3]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        plWep[4]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_SP_COMBO, NULL, 0, sequencePtr, MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plCameraReq(14, 0);
        Show();
        effect_sys.emi_set(EFF_SP_COMBO, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_BODY, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99,
                           0, 0);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Voice.playVoice(get_PlId(), 3, 1, 100);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else {
                if (motFramePassCheck(30.0f) == 1)
                    effect_sys.emi_set(EFF_SP_COMBO_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                if (motFramePassCheck(45.0f) == 1) {
                    effect_sys.emi_set(EFF_SP_COMBO_3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                    plCameraReq(15, 0);
                }
                if (motFramePassCheck(41.0f))
                    chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_BOTH);
                if (motFramePassCheck(45.0f))
                    plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                if (motFramePassCheck(30.0f))
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
            }
        }
        break;
    case 2:
        rno2++;
        timer = SP_COMBO_TIME;
        timer2 = 0;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_SP_COMBO_LOOP, NULL, 0, sequencePtr, MOT_SP_COMBO_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        effect_sys.emi_set(EFF_SP_COMBO_LOOP, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99,
                           0, 0);
        effect_sys.eff_del(EFF_SP_COMBO, cEFF_SYSTEM::EFF_KIND_99, getPartsPtr(0)->worldMat, this, 0);
        effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(8)->worldMat, NULL, plWep[0]->getPartsPtr(1)->worldMat,
                               this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(13)->worldMat, NULL, plWep[1]->getPartsPtr(1)->worldMat,
                               this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP, NULL, NULL, plWep[1]->getPartsPtr(1)->worldMat, plWep[1], 0,
                           cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                           cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        chain_eff_del();
        chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_BOTH);
    case 3:
        if (!motStopTimer) {
            motion.moveMotion();
            if (--timer2 <= 0) {
                timer2 = 20;
                plSeReq2D(PL_SE_BANK_PL, 12, 0, pos);
            }
        }
        if (padBit & PL_PAD_BIT_MOVE) {
            VEC move;
            MTX mat;
            move[0] = 0.0f;
            move[1] = 0.0f;
            move[2] = 1.0f;
            move[3] = 1.0f;
            f32 dir = Ang_mult_late(Sys.pad[0].worldAngle, ang[1], 1.0f);
            sceVu0RotMatrixY(mat, unitMat, dir);
            sceVu0ApplyMatrix(move, mat[0], move);
            pushMove[0] += move[0];
            pushMove[2] += move[2];
        }
        if (--timer <= 0)
            rno2++;
        break;
    case 4:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_SP_COMBO_END, NULL, 0, sequencePtr, MOT_SP_COMBO_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.eff_del(EFF_SP_COMBO_WEP, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(1)->worldMat, plWep[0], 0);
        effect_sys.eff_del(EFF_SP_COMBO_WEP, cEFF_SYSTEM::EFF_KIND_99, plWep[1]->getPartsPtr(1)->worldMat, plWep[1], 0);
        effect_sys.eff_del(EFF_SP_COMBO_WEP_2, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(0)->worldMat, plWep[0],
                           0);
        effect_sys.eff_del(EFF_SP_COMBO_WEP_2, cEFF_SYSTEM::EFF_KIND_99, plWep[1]->getPartsPtr(0)->worldMat, plWep[1],
                           0);
        chain_eff_del();
        attackStep++;
        timer = 10;
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                sp_end();
                pl_to_normal();
            } else {
                if (motFramePassCheck(10.0f) == 1)
                    Voice.playVoice(get_PlId(), 4, 1, 100);
                if (motFramePassCheck(0.0f) == 1)
                    effect_sys.emi_set(EFF_SP_COMBO_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                if (motFramePassCheck(28.0f) == 1)
                    effect_sys.eff_del(EFF_SP_COMBO_HAND, cEFF_SYSTEM::EFF_KIND_99, getPartsPtr(8)->worldMat, this, 0);
                if (motFramePassCheck(35.0f) == 1)
                    effect_sys.eff_del(EFF_SP_COMBO_3, cEFF_SYSTEM::EFF_KIND_99, worldMat, this, 0);
                if (motFramePassCheck(102.0f))
                    effect_sys.emi_set(EFF_SP_COMBO_END_2, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            if (frame >= 0.0f && frame <= 12.0f) {
                ATK_CK_WORK work;
                VEC center;
                VEC to;
                center[0] = 0.0f;
                center[1] = 10.0f;
                center[2] = 0.0f;
                center[3] = 1.0f;
                sceVu0ApplyMatrix(center, getWMat2()[0], center);
                pl_AttackCk(&work, timer / 10.0f * 10.0f, center, center, CPL_ATK_TYPE_SP, 2, 10);
                timer += 2;
            }
        }
        if (motFramePassCheck(10.0f) == 1)
            Flg_on(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(103.0f) == 1)
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        break;
    }
    eff_track_ck();
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}
