/* 91.06% (179 of 179 instructions). Stuck: registers of the two copies of the matrix (mat, data.mat) at 0x17C to 0x25C.
   Excluded: nothing yet.
   Next: what solves r1_l2Attack; here Tobi_Standby stands in case 0 and there is no test of tobiNo. */
void cPl08::r1_Attack_ryuha2()
{
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_08;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_SNOWMAN, this, 8);
        effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(12)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(29.0f) == 1) {
            TOBI_ATTACK_DATA data;
            MTX mat;

            mat = getPartsPtr(13)->worldMat[0];
            data.mat = mat;
            set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
            TobiCtrl.Tobi_Control(tobiNo, mat);
            TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
            tobiNo = TOBI_NONE;
        }
        break;
    }
}
