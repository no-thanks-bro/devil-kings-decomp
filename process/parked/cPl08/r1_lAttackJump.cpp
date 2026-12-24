/* 97.45% (470 of 470 instructions). Stuck: the constructor of TOBI_ATTACK_DATA / its ATK_CK_WORK at 0x158: the game has its address in $v0 and stores through $sp,
   ours keeps it in $s0.
   Excluded: nothing yet; everything else matches.
   Next: data declared in the block of each frame, or its place among mat, move, target; the vector set by four assignments. */
void cPl08::r1_lAttackJump()
{
    ATK_CK_WORK work;

    if (bareHand) {
        switch (rno2) {
        case 0:
            motion.setMotion(motionPtr, MOT_BARE_L_ATTACK_JUMP, NULL, 0, sequencePtr, MOT_BARE_L_ATTACK_JUMP, 0.0f, 0.0f,
                             0);
            resetWepMove();
            plPadInputClear();
            setAttackType(CPL_ATK_TYPE_JUMP_L);
            attackStep++;
            rno2 = 1;
            if (plStatusOld & PL_STATUS_JUMP_D) {
                gravity = gravityDef;
                speedY = jumpSpeed * 0.25f;
                plStatus |= PL_STATUS_JUMP_U;
            }
            plSeReq3D(PL_SE_BANK_PL, 44, pos);
        case 1:
            plStatus |= PL_STATUS_08;
            if (!motStopTimer) {
                if (motion.moveMotion() == _Motion::STATE_END) {
                    plStatus |= PL_STATUS_NO_CANCEL;
                    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                    int stat;
                    if ((stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                        setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                    else if (plStatusOld & PL_STATUS_JUMP_U)
                        setRno12(PL_RNO1_JUMP_U, 0);
                    else
                        setRno12(PL_RNO1_JUMP_D, 0);
                }
                TOBI_ATTACK_DATA data;
                MTX mat;
                VEC move = {0.0f, 0.0f, 8.0f, 1.0f};
                VEC target;
                if (motFramePassCheck(10.0f) == 1) {
                    sceVu0RotMatrixY(mat, unitMat, ang[1]);
                    sceVu0ApplyMatrix(target, mat[0], move);
                    target[0] = pos[0] + target[0];
                    target[1] = pos[1] + target[1] - 20.0f;
                    target[2] = pos[2] + target[2];
                    tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_SNOWBALL, this, 13);
                    mat = getPartsPtr(13)->worldMat[0];
                    data.mat = mat;
                    set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                    TobiCtrl.Tobi_Control(tobiNo, mat);
                    TobiCtrl.Tobi_Shot(tobiNo, data, &target);
                    tobiNo = TOBI_NONE;
                }
                if (motFramePassCheck(23.0f) == 1) {
                    sceVu0RotMatrixY(mat, unitMat, ang[1]);
                    sceVu0ApplyMatrix(target, mat[0], move);
                    target[0] = pos[0] + target[0];
                    target[1] = pos[1] + target[1] - 20.0f;
                    target[2] = pos[2] + target[2];
                    tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_SNOWBALL, this, 8);
                    mat = getPartsPtr(8)->worldMat[0];
                    data.mat = mat;
                    set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                    TobiCtrl.Tobi_Control(tobiNo, mat);
                    TobiCtrl.Tobi_Shot(tobiNo, data, &target);
                    tobiNo = TOBI_NONE;
                }
                if (attackStep > 8)
                    attackStep = 8;
                set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
                if (plFlag & PLFLG_GROUND)
                    setRno12(PL_RNO1_JUMP_LAND, 0);
            }
            break;
        }
    } else {
        switch (rno2) {
        case 0:
            motion.setMotion(motionPtr, MOT_L_ATTACK_JUMP, NULL, 0, sequencePtr, MOT_L_ATTACK_JUMP, 0.0f, 0.0f, 0);
            resetWepMove();
            plPadInputClear();
            setAttackType(CPL_ATK_TYPE_JUMP_L);
            attackStep++;
            rno2 = 1;
            if (plStatusOld & PL_STATUS_JUMP_D) {
                gravity = gravityDef;
                speedY = jumpSpeed * 0.5f;
                plStatus |= PL_STATUS_JUMP_U;
            }
            plSeReq3D(PL_SE_BANK_PL, 44, pos);
        case 1:
            plStatus |= PL_STATUS_08;
            if (!motStopTimer) {
                if (motion.moveMotion() == _Motion::STATE_END) {
                    plStatus |= PL_STATUS_NO_CANCEL;
                    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                    int stat;
                    if ((stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                        setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                    else if (plStatusOld & PL_STATUS_JUMP_U)
                        setRno12(PL_RNO1_JUMP_U, 0);
                    else
                        setRno12(PL_RNO1_JUMP_D, 0);
                }
                if (attackStep > 8)
                    attackStep = 8;
                set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
                if (plFlag & PLFLG_GROUND)
                    setRno12(PL_RNO1_JUMP_LAND, 0);
            }
            break;
        }
    }
}
