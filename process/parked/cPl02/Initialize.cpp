/* 42.94%. Stuck: this is in $s1 and one $s register less in the original (frame 0x40), ours $s3 and 0x50. The table atkParamNo is reported different at row 1: compare its bytes with
 * .data 0xA5A0 of cEPl02 again. Next idea: the order of the groups of attackKind (the original writes JUMP_L[2], SP, 17 in between), jntNo as in cPl00. */
void cPl02::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 2;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < 8; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] &= ~ATK_CK_WORK::ATK_FLAG_04;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_80;
        if (!(emflg & EMFLG_ENEMY))
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        else
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        attackFlag[CPL_ATK_TYPE_RYUHA2][0] |= ATK_CK_WORK::ATK_FLAG_20000;
        attackFlag[CPL_ATK_TYPE_RYUHA2][1] |= ATK_CK_WORK::ATK_FLAG_20000;
    }
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_2;
    for (u32 i = 0; i < 8; i++) {
        attackKind[CPL_ATK_TYPE_JUMP_H][i] = ATK_CK_WORK::ATK_KIND_0;
        attackKind[CPL_ATK_TYPE_JUMP_L][i] = ATK_CK_WORK::ATK_KIND_0;
    }
    attackKind[CPL_ATK_TYPE_JUMP_L][2] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_9;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA2][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA2][2] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA3][2] = ATK_CK_WORK::ATK_KIND_9;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_RYUHA4][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_17][0] = ATK_CK_WORK::ATK_KIND_HIZA_TUKI;
    attackKind[CPL_ATK_TYPE_17][1] = ATK_CK_WORK::ATK_KIND_HIZA_TUKI;
    attackKind[CPL_ATK_TYPE_17][4] = ATK_CK_WORK::ATK_KIND_9;
    attackKind[CPL_ATK_TYPE_17][7] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    zanzouKindSub = 0;
    zanzouKind = 0;
    jntNo[CPL_JNT_TBL_HAND_R] = 8;
    jntNo[CPL_JNT_TBL_HAND_L] = 13;
    jntNo[CPL_JNT_TBL_FOOT_L] = 20;
    jntNo[CPL_JNT_TBL_FOOT_R] = 17;
    jntNo[CPL_JNT_TBL_ROOT] = 0;
    jntNo[CPL_JNT_TBL_SHIN_L] = 19;
    jntNo[CPL_JNT_TBL_SHIN_R] = 16;
    jntNo[CPL_JNT_TBL_ARM_L] = 11;
    jntNo[CPL_JNT_TBL_ARM_R] = 6;
    jntNo[CPL_JNT_TBL_FOREARM_L] = 12;
    jntNo[CPL_JNT_TBL_FOREARM_R] = 7;
    jntNo[CPL_JNT_TBL_CHEST] = 3;
    jntNo[CPL_JNT_TBL_WAIST] = 1;
    createYarareAtWork(1, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = 0;
    if (wepKind == 3 || wepKind == 4 || wepKind == 4) {
        plWep[2]->Show();
        plWep[3]->Show();
    }
}
