/* 99.00%. Stuck: one bnez in place of a bnel at the test of the fifth weapon (+0x15C): the original loads wepEffTimer in the slot already.
 * Next idea: the test (timer & 3) as == 0 or with !, for each of the three weapons by itself. */
void cPl02::plCk()
{
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_5;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if ((guardEffTimer & 3) == 0 && wepKind == 2) {
        effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
        effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
    }
    if (wepKind == 4 && (wepEffTimer & 3) == 0) {
        effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
        effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
    }
    if (wepKind == 5 && (wepEffTimer & 3) == 0) {
        effect_sys.emi_set(EFF_WEP5_R, NULL, NULL, plWep[2]->getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
        effect_sys.emi_set(EFF_WEP5_L, NULL, NULL, plWep[3]->getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
    }
    wepEffTimer++;
    wepEffTimer %= 100;
    if ((guardEffTimer & 3) == 0) {
        if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_GUARD)
            effect_sys.emi_set(EFF_GUARD, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_GUARDING)
            effect_sys.emi_set(EFF_GUARD, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
    }
    guardEffTimer++;
    guardEffTimer %= 10;
    if (nowAttackType != CPL_ATK_TYPE_RYUHA2 && ck_PlFlag(CK_RYUHA2) == 1) {
        ckPlFlagBits &= ~CK_RYUHA2;
        plSeReq3D(PL_SE_BANK_USERYUHA, 4, pos);
    }
    if (nowAttackType != CPL_ATK_TYPE_RYUHA3 && ck_PlFlag(CK_RYUHA3) == 1) {
        plSeReq3D(PL_SE_BANK_USERYUHA, 4, pos);
        effect_sys.eff_del(EFF_RYUHA3_FOOT, cEFF_SYSTEM::EFF_KIND_99, getPartsPtr(PARTS_FOOT_R)->worldMat, this, 0);
    }
    if (nowAttackType != CPL_ATK_TYPE_SP) {
        if (nowAttackType != CPL_ATK_TYPE_RYUHA1 && ck_PlFlag(CK_RYUHA1) == 1) {
            ckPlFlagBits &= ~CK_RYUHA1;
            resetEvtCam();
        }
        if (nowAttackType != CPL_ATK_TYPE_RYUHA3 && ck_PlFlag(CK_RYUHA3) == 1) {
            ckPlFlagBits &= ~CK_RYUHA3;
            resetEvtCam();
        }
    }
    if (seqCallfreeChk(seq, SEQ_WEP_HIDE)) {
        plWep[0]->Hide();
        plWep[1]->Hide();
    }
    if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_WAIT) {
        clothInfoTbl[0].flag |= CLOTH_INFO::CLOTH_WIND;
        clothInfoTbl[1].flag |= CLOTH_INFO::CLOTH_WIND;
        clothInfoTbl[2].flag |= CLOTH_INFO::CLOTH_WIND;
    }
}
