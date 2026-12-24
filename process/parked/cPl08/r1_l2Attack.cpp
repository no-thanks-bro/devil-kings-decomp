/* 96.83% (189 of 189 instructions). Stuck: six registers in the loop of the second copy of the matrix (data.mat = mat): game t0 a2 a3, ours a2 a3 t0.
   Excluded: order of setAttackType and plStatus (settled as it is).
   Next: data.mat = getPartsPtr(13)->worldMat[0] directly, or getWMat2(); tools/lreg.py. The same copies stand in r1_Attack_ryuha2. */
void cPl08::r1_l2Attack()
{
    setAttackType(CPL_ATK_TYPE_17);
    plStatus |= PL_STATUS_08;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(12)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        if (motFramePassCheck(29.0f) == 1) {
            TOBI_ATTACK_DATA data;
            MTX mat;

            tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_SNOWMAN, this, 8);
            if (tobiNo >= 0) {
                mat = getPartsPtr(13)->worldMat[0];
                data.mat = mat;
                set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                TobiCtrl.Tobi_Control(tobiNo, mat);
                TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
            }
            tobiNo = TOBI_NONE;
        }
        break;
    }
}
