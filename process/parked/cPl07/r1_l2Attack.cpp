/* 95.9%, 736 instructions for 728. Stuck: (1) the two emi_set() of EFF_CHARGE_0 and EFF_CHARGE_1: the original joins the calls, ours has
 * both; and ours jumps from the first `timer >= 10` over the second, the original tests again. (2) the constructor of data.atk: ours stores through $s0 behind the memset, the original straight to
 * the stack ($sp). The same as bomb_atk_set__5cEm24. In this file it matches wherever `data` is the first thing on the stack
 * (r1_lAttack, r1_Attack_ryuha1, 2, 4, r1_spCombo) and not where something stands in front of it.
 * Next idea: the constructor of TOBI_ATTACK_DATA (part D7).
 * Excluded for (1): ++timer, == 10, switch, arms turned round, assignment in the test. Loop of levelTbl: eight forms, this one fits.
 */
void cPl07::r1_l2Attack()
{
    setAttackType(CPL_ATK_TYPE_17);
    switch (rno2) {
    case 0:
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        chargeMotNo = MOT_CHARGE;
    case 1:
        chargeTime = 60;
        chargeEnd = 0;
        rno2++;
        chargeLevel = 1;
        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_ARROW, this, 8);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        resetWepMove();
        motion.setMotion(motionPtr, chargeMotNo, NULL, 0, sequencePtr, chargeMotNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    case 2:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 3:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_CHARGE_LOOP, NULL, 0, sequencePtr, MOT_CHARGE_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        timer = 0;
        timer2 = 0;
        dmComboTimer = 0;
        tameSeTime = 0;
    case 4: {
        if (chargeEnd || cPl07_Keyck_ryuha0_0() != 1) {
            chargeEnd = 1;
            rno2++;
        } else {
            chargeTime++;
        }
        s16 levelTbl[CHARGE_LEVEL_MAX * 2] = {0, 0, 60, 1, 120, 2};
        u8 level;
        for (u16 i = 0; i < CHARGE_LEVEL_MAX; i++) {
            u16 no = i * 2;
            if (chargeTime >= levelTbl[no])
                level = levelTbl[no + 1];
            else
                break;
        }
        if (chargeLevel != level) {
            chargeLevel = level;
            if (chargeLevel != 2)
                dmComboTimer = 0;
            else
                tameSeTime = 1;
            effect_sys.emi_set(EFF_CHARGE_UP, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            plSeReq3D(PL_SE_BANK_PL, 81, pos);
        }
        if (!motStopTimer) {
            motion.moveMotion();
            if (timer < 10) {
                timer++;
                if (timer >= 10)
                    ckPlFlagBits |= CK_CHARGE_SE;
            } else if (chargeTime % 15 == 0) {
                plSeReq3D(PL_SE_BANK_PL, 84, pos);
            }
            if (timer >= 10) {
                timer2 %= 2;
                if (timer2 == 0)
                    effect_sys.emi_set(EFF_CHARGE, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                timer2++;
                if (chargeLevel == 0) {
                    dmComboTimer %= 5;
                    if (dmComboTimer == 0)
                        effect_sys.emi_set(EFF_CHARGE_0, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                } else {
                    dmComboTimer %= 4;
                    if (dmComboTimer == 0)
                        effect_sys.emi_set(EFF_CHARGE_1, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                }
                dmComboTimer++;
            }
        }
        break;
    }
    case 5:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_CHARGE_SHOT, NULL, 0, sequencePtr, MOT_CHARGE_SHOT, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plSeReq3D(PL_SE_BANK_PL, 82, pos);
        ckPlFlagBits &= ~CK_CHARGE_SE;
        plSeReq3D(PL_SE_BANK_PL, 83, pos);
        timer = 0;
    case 6:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (timer) {
                    rno2 = 1;
                    chargeMotNo = MOT_CHARGE_AGAIN;
                } else {
                    rno2++;
                }
                break;
            }
            if (cPl07_Keyck_ryuha0_1() == 1)
                timer = 1;
            if (motFramePassCheck(1.0f)) {
                TOBI_ATTACK_DATA data;

                attackStep = chargeLevel;
                if (attackStep <= 0)
                    attackStep = 1;
                if (chargeLevel >= 2) {
                    if (tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Cancel(tobiNo);
                        tobiNo = TOBI_NONE;
                    }
                    data.mat = getPartsPtr(PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 2, 7);
                    for (u16 i = 0; i < 5; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_ARROW_CHARGE, this, 8);
                        if (tobiNo >= 0) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                        }
                        tobiNo = TOBI_NONE;
                    }
                } else {
                    data.mat = getPartsPtr(PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 7);
                    if (tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0, NULL);
                        tobiNo = TOBI_NONE;
                    }
                    if (chargeLevel > 0) {
                        for (u16 i = 1; i < 3; i++) {
                            tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_ARROW, this, 8);
                            if (tobiNo >= 0) {
                                TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
                                TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                            }
                            tobiNo = TOBI_NONE;
                        }
                    }
                }
                effect_sys.emi_set(EFF_CHARGE_SHOT, NULL, NULL, getPartsPtr(PARTS_FOREARM_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                effect_sys.emi_set(EFF_CHARGE_SHOT_2, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                effect_sys.eff_del(EFF_CHARGE_0, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0);
                effect_sys.eff_del(EFF_CHARGE, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0);
            }
        }
        break;
    case 7:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_CHARGE_END, NULL, 0, sequencePtr, MOT_CHARGE_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    case 8:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}
