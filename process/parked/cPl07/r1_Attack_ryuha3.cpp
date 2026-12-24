/* 98.5%, 472 of 472 instructions. Stuck: the constructor of data.atk: ours stores through $s0 behind the memset, the original straight to
 * the stack ($sp). The same as bomb_atk_set__5cEm24. In this file it matches wherever `data` is the first thing on the stack
 * (r1_lAttack, r1_Attack_ryuha1, 2, 4, r1_spCombo) and not where something stands in front of it.
 * Next idea: the constructor of TOBI_ATTACK_DATA (part D7).
 * Excluded: data in front of the call of setHomingData() (93.7%).
 */
void cPl07::r1_Attack_ryuha3()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    switch (rno2) {
    case 0:
        plPadInputClear();
        rno2 = 1;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        timer2 = 0;
        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_RYUHA3, this, 8);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else {
                if (motion.motion[MOTION_HALF_0].frame >= 6.0f && motion.motion[MOTION_HALF_0].frame < 45.0f) {
                    timer2 += 10;
                    if (timer2 > 100)
                        timer2 = 100;
                    ATK_CK_WORK work;
                    f32 rate = timer2 / 100.0f;
                    VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldPos;

                    sceVu0ApplyMatrix(oldPos, getPartsPtr(PARTS_HAND_R)->get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getPartsPtr(PARTS_HAND_R)->getWMat2()[0], atkPos);
                    pl_AttackCk(&work, rate * 10.0f, atkPos, oldPos, CPL_ATK_TYPE_RYUHA3, 1, 9);
                }
                if (motFramePassCheck(138.0f)) {
                    cEnemy *target[4];
                    VEC targetPos;
                    int num = setHomingData(target, &targetPos, 4);
                    TOBI_ATTACK_DATA data;

                    data.mat = getPartsPtr(PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 2, 8);
                    if (tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Shot2(tobiNo, data, target[0], 0, &targetPos);
                        tobiNo = TOBI_NONE;
                    }
                    for (u16 i = 0; i < 3; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_RYUHA3, this, 8);
                        if (tobiNo >= 0) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, i + 1 < num ? target[i + 1] : NULL, i + 1, &targetPos);
                        }
                        tobiNo = TOBI_NONE;
                    }
                    effect_sys.emi_set(EFF_RYUHA3_SHOT, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                    plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
                }
                if (motFramePassCheck(142.0f))
                    effect_sys.emi_set(EFF_RYUHA3_GROUND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                if (motion.motion[MOTION_HALF_0].frame >= 142.0f && motion.motion[MOTION_HALF_0].frame <= 146.0f) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldPos;

                    sceVu0ApplyMatrix(oldPos, get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                    pl_AttackCk(&work, 20.0f, atkPos, oldPos, CPL_ATK_TYPE_RYUHA3, 1, 9);
                }
            }
            motFramePassCheck(50.0f);
        }
        break;
    case 2:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA3_END, NULL, 0, sequencePtr, MOT_RYUHA3_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}
