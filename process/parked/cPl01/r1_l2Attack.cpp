/* r1_l2Attack__5cPl01: 95.61% [order], 774 instructions as in the original. Everything else of the file matches.
   Open: 1. after the memset in the constructor of data.atk (both blocks with TOBI_ATTACK_DATA) the original stores
   through sp (sw zero,0xDC(sp)), ours through the register with the address of data.atk (0xC(s0));
   2. saved registers of the first loop: ours frames s4, i s5, TOBI_NONE s3, &atk s2, the original s3, s4, s2, fp.
   2 follows most likely from 1: &atk then has fewer uses and comes last.
   Excluded: data in front of the loop (83.7%), a reference to data.atk, == 1 behind motFramePassCheck, own blocks for
   the second and third part. The arrays frame1 to frame8 and the second part have to stand in one common block.
   Next: compare with a function that matches and stores through sp there (cEm02 at 0x001557F8, cEm06), then permute.py. */
void cPl01::r1_l2Attack()
{
    int no;

    if (rno2 == 0 && ck_PlFlag(CK_PLFLG_ROKU) == 1)
        rno2 = ROKU_RENDA_START;
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_17);
        setlAtkStep();
        {
        int no = MOT_L2_ATTACK + attackStep * 2;
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        }
        resetWepMove();
        attackStep++;
        rno2 = 1;
        plPadInputClear();
        timer = 0;
        timer2 = 0;
    case 1:
        plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8) {
                    setRno12(PL_RNO1_L2_ATTACK_BACK, 0);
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
            int motNo = motion.motion[MOTION_HALF_0].motionNo;
            {
                /* The frames of each step in which something flies off */
                f32 frame1[] = {10.0f, -1.0f};
                f32 frame2[] = {14.0f, -1.0f};
                f32 frame3[] = {8.0f, -1.0f};
                f32 frame4[] = {-1.0f};
                f32 frame5[] = {6.0f, 6.0f, -1.0f};
                f32 frame6[] = {4.0f, 17.0f, -1.0f};
                f32 frame7[] = {-1.0f};
                f32 frame8[] = {10.0f, 10.0f, -1.0f};
                f32 *frameTbl[8] = {frame1, frame2, frame3, frame4, frame5, frame6, frame7, frame8};
                f32 *frames = frameTbl[attackStep - 1];
                for (u16 i = 0; frames[i] >= 0.0f; i++) {
                    if (motFramePassCheck(frames[i])) {
                        TOBI_ATTACK_DATA data;

                        data.mat = getPartsPtr(0)->worldMat[0];
                        set_plAtkWork(&data.atk, 3.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 9);
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL01_L2ATK, this, 0);
                        if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(0)->worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                        }
                        tobiNo = TOBI_NONE;
                    }
                }
                f32 frame = -1.0f;
                int kind = 0xFF;
                if (attackStep == 4) {
                    frame = 16.0f;
                    kind = 0;
                } else if (attackStep == 7) {
                    frame = 0.0f;
                    kind = 2;
                } else if (attackStep == 8) {
                    frame = 10.0f;
                    kind = 1;
                }
                if (frame >= 0.0f) {
                    if (motFramePassCheck(frame)) {
                        TOBI_ATTACK_DATA data;

                        data.mat = getPartsPtr(0)->worldMat[0];
                        set_plAtkWork(&data.atk, 8.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 9);
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_TAIKI_2, this, 0);
                        if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(0)->worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, kind, NULL);
                        }
                        tobiNo = TOBI_NONE;
                    }
                }
            }
            f32 frame = -1.0f;
            u32 effNo;
            switch (motNo) {
            case MOT_L2_ATTACK_4:
                effNo = EFF_L2_ATTACK_4;
                frame = 15.0f;
                break;
            case MOT_L2_ATTACK_8:
                effNo = EFF_L2_ATTACK_8;
                frame = 0.0f;
                break;
            }
            if (frame >= 0.0f) {
                if (motFramePassCheck(frame))
                    effect_sys.emi_set(effNo, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
            timer = (timer + 1) % 2;
            if (timer == 0) {
                s8 partsNo[8][2] = {{7, 12}, {7, 12}, {7, 12}, {7, 12}, {7, 12}, {7, 12}, {7, 12}, {7, 12}};
                for (u16 i = 0; i < 2; i++) {
                    if (partsNo[attackStep - 1][i] >= 0)
                        effect_sys.emi_set(EFF_L2_ATTACK_PARTS, NULL, NULL, getPartsPtr(partsNo[attackStep - 1][i])->worldMat, this, 0,
                                           cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                }
            }
            if (motNo == MOT_L2_ATTACK_7 && motion.motion[MOTION_HALF_0].frame <= 31.0f) {
                if (timer2 == 0)
                    effect_sys.emi_set(EFF_L2_ATTACK_7, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                timer2 = (timer2 + 1) % 3;
            }
        }
        break;
    case ROKU_RENDA_START:
        rno2++;
        setAttackType(CPL_ATK_TYPE_18);
        motion.setMotion(motionPtr, MOT_ROKU_RENDA, NULL, 0, sequencePtr, MOT_ROKU_RENDA, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        plCameraReq(0, 0);
        zanzouKindSub = 0;
        zanzouKind = 0;
    case 11:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rendaCount = 0;
                rno2++;
            }
        }
        break;
    case 12: {
        int effNo;

        rno2++;
        if (rendaCount & 1) {
            no = MOT_ROKU_RENDA_L;
            effNo = EFF_ROKU_RENDA_L;
            attackStep = 2;
        } else {
            no = MOT_ROKU_RENDA_R;
            effNo = EFF_ROKU_RENDA_R;
            attackStep = 1;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(effNo, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        f32 speed = rendaCount / 3 * 0.2f + 1.0f;
        if (speed >= 3.0f)
            speed = 3.0f;
        setPlMotionSpeed(this, speed);
        rendaNum = 0;
    }
    case ROKU_RENDA_BLOW:
        plStatus |= PL_STATUS_08;
        setWepEffFlagSet(0);
        if (rendaCount & 1) {
            plWep[1]->zanzouOn = 1;
            plWep[3]->zanzouOn = 1;
            plWep[5]->zanzouOn = 1;
        } else {
            plWep[0]->zanzouOn = 1;
            plWep[2]->zanzouOn = 1;
            plWep[4]->zanzouOn = 1;
        }
        if (cPl01_Keyck_ryuha3_0() == 1) {
            if (rendaNum < 100)
                rendaNum++;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                int need = (s16)(rendaCount / 5 + 1);
                if (need >= 2)
                    need = 2;
                if (rendaNum >= need && rendaCount < 30 && ck_PlFlag(CK_PLFLG_ROKU)) {
                    rno2--;
                    rendaCount++;
                } else {
                    rno2++;
                    resetAttackStep();
                }
                rendaNum = 0;
            }
        }
        break;
    case 14:
        rno2++;
        no = (rendaCount & 1) ? MOT_ROKU_RENDA_L_END : MOT_ROKU_RENDA_R_END;
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    case 15:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    if (rno2 < ROKU_RENDA_START || rno2 > ROKU_RENDA_BLOW) {
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
    }
}
