/* 95 %, 428 of 428. Stuck: the tests of seqFlag lie in another order on the stack (game: 0x400 0x4 0x8 0x10 0x100 0x20 0x200 0x1800 from 0x20 on) and one nop. Next idea: own variables for the tests, the order of the last blocks. */
void cEmBase::em_base_seq_move(u32 half)
{
    if (motStopTimer)
        return;
    u32 seqFlag = motion.motion[MOTION_HALF_0].seqFlag;
    u32 group = half == 1 ? 2 : 0;
    u32 seNo = 0;
    int seOn = 0;
    if ((floorFlag & 1) || (floorFlag & 2)) {
        seNo = 60;
        seOn = 1;
    }
    if (floorFlag & 4) {
        seNo = 80;
        seOn = 1;
    }
    if (floorFlag & 8) {
        seNo = 60;
        seOn = 1;
    }
    if ((floorFlag & 0x200) || (floorFlag & 0x10)) {
        seNo = 100;
        seOn = 1;
    }
    if (floorFlag & 0x40) {
        seNo = 140;
        seOn = 1;
    }
    if ((floorFlag & 0x100) || (floorFlag & 0x20)) {
        seNo = 120;
        seOn = 1;
    }
    if (seqFlag & SEQ_STEP_L) {
        f32 (*mat)[4] = getPartsPtr(PARTS_FOOT_L)->getWMat2();
        if (floorFlag & GROUND_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else if (effect_sys.emLefEffCall(0, floorFlag) != EFF_ALL) {
            effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), mat[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
        if (EmCtrl.footSeNum < 3 && seOn) {
            SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_STEP_L, pos, 0, 0, 0, 0);
            EmCtrl.footSeNum++;
        }
    }
    if (seqFlag & SEQ_STEP_R) {
        f32 (*mat)[4] = getPartsPtr(PARTS_FOOT_R)->getWMat2();
        if (floorFlag & GROUND_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else if (effect_sys.emLefEffCall(0, floorFlag) != EFF_ALL) {
            effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), mat[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
        if (EmCtrl.footSeNum < 3 && seOn) {
            SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_STEP_R, pos, 0, 0, 0, 0);
            EmCtrl.footSeNum++;
        }
    }
    if (seqFlag & SEQ_FALL_EFF) {
        f32 (*mat)[4] = child->getWMat2();
        if (floorFlag & GROUND_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_FALL_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else if (effect_sys.emLefEffCall(1, floorFlag) != EFF_ALL) {
            effect_sys.emi_set(effect_sys.emLefEffCall(1, floorFlag), mat[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
    }
    if (seqFlag & SEQ_FALL_SE)
        SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_FALL, pos, 0, 0, 0, 0);
    if (seqFlag & SEQ_FALL_SE_2)
        SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_FALL_2, pos, 0, 0, 0, 0);
    if (seqFlag & SEQ_ATK_SE) {
        if (wep00Ptr)
            EmCtrl.call_Attack_SE(pos, (eEmId)wep00Ptr->getId());
    }
    if ((seqFlag & SEQ_ATK) && (emBaseFlg2 & EMBASEFLG2_ATTACK)) {
        if (wep00Ptr) {
            f32 power = atkPower;
            if (emBaseFlg & EMBASEFLG_FEVER)
                power *= EmCtrl.getFeverDamageRate();
            if (atkUpTime > 0)
                power *= EmCtrl.getFeverDamageRate();
            wep00Ptr->atk_req(atk, power, atkPowerAdd);
        }
    }
    if (seqFlag & SEQ_ATK_EFF)
        em_atk_eff_call();
    if ((seqFlag & SEQ_TOBI_HOLD) && tobiNo != -1)
        TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND)->getWMat2());
    if ((seqFlag & SEQ_TOBI_SHOT) && tobiNo != -1)
        em_Tobi_Shot();
    check_Seq_Original(seqFlag, group);
}
