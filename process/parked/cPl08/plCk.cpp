/* 95.59% (746 of 748 instructions). Stuck: 1. the block that takes the flags away (0x2B0 to 0x33C): order of plFlag, ckPlFlagBits, plStatus, attackFlag;
   2. at 0x378 one more way to a joined block in the effects on the weapon (kind 2, 4, 3).
   Excluded: "plFlag &= ~PLFLG_NO_RYUHA" behind the eight attackFlag (94.4%).
   Next: plStatus first or last in that block; the game loads plFlag (0x7B0) and plStatus (0x7CC) in the other order; for 2. a switch (wepKind). */
void cPl08::plCk()
{
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    plWep[0]->hide = 0;
    if (equipFlag & PL_EQUIPFLG_1000)
        bareHand = BARE_HAND_ALWAYS;
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_RUN) {
        if (frameCnt % 7 == 0)
            effect_sys.emi_set(EFF_BARE_RUN, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (seqCallfreeChk(seq, SEQ_BARE_STEP_L))
            plSeReq3D(PL_SE_BANK_PL, 9, pos);
        if (seqCallfreeChk(seq, SEQ_BARE_STEP_R))
            plSeReq3D(PL_SE_BANK_PL, 8, pos);
        if (!runSeOn) {
            runSeOn = 1;
            plSeReq3D(PL_SE_BANK_PL, 5, pos);
        }
    } else {
        runSeOn = 0;
    }
    if (bareHand == BARE_HAND_ALWAYS) {
        set_SpStatData_1(SP_STAT_NO_DEFENCE, 0.0f);
        plWep[0]->hide = 1;
        plFlag |= PLFLG_NO_WEP_ATTR;
        plStatus |= PL_STATUS_DAMAGE;
        plFlag |= PLFLG_NO_UMA;
        ckPlFlagBits |= 0x2;
        attackFlag[CPL_ATK_TYPE_L][0] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][1] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][2] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][3] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][4] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][5] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][6] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][7] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
    } else if (bareHand == BARE_HAND_ON) {
        sude_end_check();
        set_SpStatData_1(SP_STAT_NO_DEFENCE, 0.0f);
        plFlag |= PLFLG_NO_WEP_ATTR;
        plStatus |= PL_STATUS_DAMAGE;
        plFlag |= PLFLG_NO_UMA | PLFLG_NO_RYUHA;
        ckPlFlagBits |= 0x2;
        attackFlag[CPL_ATK_TYPE_L][0] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][1] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][2] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][3] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][4] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][5] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][6] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][7] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
    } else {
        plFlag &= ~PLFLG_NO_WEP_ATTR;
        plFlag &= ~PLFLG_NO_UMA;
        ckPlFlagBits &= ~0x2;
        plStatus &= ~PL_STATUS_DAMAGE;
        plFlag &= ~PLFLG_NO_RYUHA;
        attackFlag[CPL_ATK_TYPE_L][0] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][1] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][2] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][3] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][4] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][5] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][6] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][7] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        if (wepKind != 5) {
            if (seq & PL_SEQ_ATK_R_EFF) {
                if (wepEffStep == WEP_EFF_NONE) {
                    wepEffStep = WEP_EFF_R;
                    if (wepKind == 2 || wepKind == 4)
                        effect_sys.emi_set(EFF_WEP2_R, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                    else if (wepKind == 3)
                        effect_sys.emi_set(EFF_WEP3_R, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                    else
                        effect_sys.emi_set(EFF_WEP_R, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                }
            } else if (wepEffStep == WEP_EFF_R) {
                wepEffStep = WEP_EFF_NONE;
                if (wepKind == 2 || wepKind == 4)
                    effect_sys.eff_del(EFF_WEP2_R, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
                else if (wepKind == 3)
                    effect_sys.eff_del(EFF_WEP3_R, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
                else
                    effect_sys.eff_del(EFF_WEP_R, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
            }
            if (seq & PL_SEQ_ATK_L_EFF) {
                if (wepEffStep == WEP_EFF_NONE) {
                    wepEffStep = WEP_EFF_L;
                    if (wepKind == 2 || wepKind == 4)
                        effect_sys.emi_set(EFF_WEP2_L, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                    else if (wepKind == 3)
                        effect_sys.emi_set(EFF_WEP3_L, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                    else
                        effect_sys.emi_set(EFF_WEP_L, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                }
            } else if (wepEffStep == WEP_EFF_L) {
                wepEffStep = WEP_EFF_NONE;
                if (wepKind == 2 || wepKind == 4)
                    effect_sys.eff_del(EFF_WEP2_L, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
                else if (wepKind == 3)
                    effect_sys.eff_del(EFF_WEP3_L, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
                else
                    effect_sys.eff_del(EFF_WEP_L, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
            }
        }
    }
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA1) {
        if (!wep0Off) {
            if (!bareHand)
                plWep[0]->Show();
            else
                plWep[0]->Hide();
        }
    } else {
        if (bareHand)
            plWep[0]->Hide();
        else
            plWep[0]->Show();
    }
    if (nowDamage)
        wep1On = 0;
    if (wep1On) {
        if (motion.motion[MOTION_HALF_0].motionNo != MOT_BARE_H_ATTACK_JUMP_LOOP
            && motion.motion[MOTION_HALF_0].motionNo != MOT_BARE_H_ATTACK_JUMP_LAND)
            wep1On = 0;
    }
    if (wep1On)
        plWep[1]->Show();
    else
        plWep[1]->Hide();
    if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_TAME) {
        plWep[0]->Hide();
        plWep[1]->Show();
    }
    if (rno1 == PL_RNO1_EVENT)
        plWep[1]->Hide();
    if (seqCallfreeChk(seq, SEQ_WEP_SHOW))
        plWep[0]->Show();
    if (motion.motion[MOTION_HALF_0].motionNo != MOT_RYUHA1)
        wep0Off = 0;
    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_5;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (!seqCallfreeChk(seq, SEQ_NO_WEP_EFF)) {
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA1) {
            if (!wep0Off && !bareHand) {
                if (wepKind == 2 && frameCnt % 3 == 0)
                    effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                                       8, kind, 0, group);
                if (wepKind == 4 && frameCnt % 4 == 0)
                    effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                                       8, kind, 0, group);
                if (wepKind == 5 && frameCnt % 4 == 0)
                    effect_sys.emi_set(EFF_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                                       8, kind, 0, group);
            }
        } else if (motion.motion[MOTION_HALF_0].motionNo != PL_MOT_TAME && !bareHand) {
            if (wepKind == 2 && frameCnt % 3 == 0)
                effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
            if (wepKind == 4 && frameCnt % 4 == 0)
                effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
            if (wepKind == 5 && frameCnt % 4 == 0)
                effect_sys.emi_set(EFF_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
        }
    }
    frameCnt++;
    frameCnt %= 100;
}
