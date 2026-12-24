/* 97.49% (359 of 359 instructions). Stuck: the test frameCnt % 6 at 0x258: the game has bnez with "andi v0,v1,3" in the slot (frameCnt is read once for both % tests),
   ours reads it again.
   Excluded: nothing yet.
   Next: u8 cnt = frameCnt in front of the two tests, read before them only on the way without a throw. */
void cPl08::r1_Attack_ryuha5()
{
    setAttackType(CPL_ATK_TYPE_RYUHA5);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_08;
    if (bareHand) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA5, NULL, 0, sequencePtr, MOT_RYUHA5, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        throwNum = 0;
        throwSeCnt = 0;
        plPadInputClear();
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (motFramePassCheck(35.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA5_START, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        break;
    case 2:
        motion.setMotion(motionPtr, MOT_RYUHA5_LOOP, NULL, 0, sequencePtr, MOT_RYUHA5_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA5_START, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        rno2++;
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (throwNum == THROW_MAX) {
                    rno2++;
                } else {
                    if (throwNum == 0)
                        plSeReq3D(PL_SE_BANK_USERYUHA, 11, pos);
                    if (throwNum == 4)
                        plSeReq3D(PL_SE_BANK_USERYUHA, 11, pos);
                    throwNum++;
                    rno2 = 2;
                }
            }
        }
        if (frameCnt % 6 == 0) {
            TOBI_ATTACK_DATA data;
            MTX mat;
            VEC move = {0.0f, 0.0f, 0.0f, 1.0f};
            VEC target;

            move[2] = (int)GameRnd() % 300 + 20;
            f32 dir = ang[1];
            dir = Adjust_theta(dir + ((int)(GameRnd() % 60) - 30) * (PI / 180.0f));
            sceVu0RotMatrixY(mat, unitMat, dir);
            sceVu0ApplyMatrix(target, mat[0], move);
            target[0] = pos[0] + target[0];
            target[1] = pos[1] + target[1];
            target[2] = pos[2] + target[2];
            tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_SNOW, this, 2);
            mat = worldMat[0];
            mat[3][1] += 40.0f;
            data.mat = mat;
            set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
            TobiCtrl.Tobi_Control(tobiNo, mat);
            TobiCtrl.Tobi_Shot(tobiNo, data, &target);
            tobiNo = TOBI_NONE;
            throwSeCnt++;
            if (throwSeCnt == 3) {
                throwSeCnt = 0;
                plSeReq3D(PL_SE_BANK_USERYUHA, 2, target);
            }
        }
        if (frameCnt % 4 == 0)
            effect_sys.emi_set(EFF_RYUHA5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        break;
    case 4:
        motion.setMotion(motionPtr, MOT_RYUHA5_END, NULL, 0, sequencePtr, MOT_RYUHA5_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
}
