/* 98.32% (297 of 297 instructions). The same text as r1_l2Attack (which matches) but for the call behind the switch.
   Stuck: the address of seq (sp+0xA0, $s2) is put once more into the block of the last `rno2++` of case 3 (0x1AC); ours has it
   only in the slots of the branches, and a nop in its place. So the jumps at 0xF4, 0x178, 0x1B4 and 0x1CC differ by one.
   Excluded: four forms of the timer test; if (motStopTimer) break; in each case; seq at the top, in a block of its own, as an array;
   getSeqFlag(); partsNo in front of the test; permute.py (4,463 versions).
   Next: what makes the compiler keep &seq in a register across that block: tools/gcse.py. */
void cPl11::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0:
        rno2++;
        attackStep = 1;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_SHOT, NULL, 0, sequencePtr, MOT_SHOT, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2:
        rno2++;
        motion.setMotion(motionPtr, MOT_SHOT_LOOP, NULL, 0, sequencePtr, MOT_SHOT_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP);
        timer = SHOT_NUM;
        timer2 = 0;
    case 3:
        if (cPl11_Keyck_ryuha0_0() == 1)
            timer2 = 1;
        if (!motStopTimer) {
            if (motion.moveMotion() == 1) {
                if (--timer > 0) {
                    if (timer2 == 0)
                        rno2++;
                    else
                        timer2 = 0;
                } else {
                    rno2++;
                }
            } else {
                if (motFramePassCheck(1.0f)) {
                    effect_sys.emi_set(EFF_SHOT, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                    effect_sys.emi_set(EFF_SHOT, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                                       cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                }
                if (motFramePassCheck(6.0f)) {
                    int partsNo[2] = {8, 13};
                    for (u16 i = 0; i < 2; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL11, this, partsNo[i]);
                        if (tobiNo >= 0) {
                            TOBI_ATTACK_DATA data;
                            data.mat = getPartsPtr(partsNo[i])->worldMat[0];
                            set_plAtkWork(&data.atk, 2.0f, (CPL_ATK_TYPE)nowAttackType, 1, 6);
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(8)->worldMat[0]);
                            TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
                            tobiNo = TOBI_NONE;
                        }
                    }
                }
            }
        }
        break;
    case 4:
        rno2++;
        motion.setMotion(motionPtr, MOT_SHOT_END, NULL, 0, sequencePtr, MOT_SHOT_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}
