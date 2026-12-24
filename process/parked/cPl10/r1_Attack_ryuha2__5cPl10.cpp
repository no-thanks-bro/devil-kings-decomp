/* 98.10%, 6 places, registers only. The copy of plWep[1]'s matrix into data.mat (case 3): the counter of the outer
 * loop gets $a2, needs $t0; the two pointers get $a3, $t0, need $a2, $a3. The same copy in case 1 (plWep[0]) is right.
 * Excluded: *worldMat, a cast to MTX, getWMat2(), a local for the weapon, the part, the matrix or the frame; seq at the
 * top; permute.py for 5 minutes found nothing.
 * Also excluded: data at the top of the function (76%: the two throws are joined), the number of the weapon in a local,
 * get_pPlWep()[1], child in place of getPartsPtr(0), the copy behind set_plAtkWork.
 * Next: what makes the second copy differ from the first (tools/lreg.py on both loops), a helper for the throw.
 */
void cPl10::r1_Attack_ryuha2()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0:
        rno2++;
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        timer = 0;
    case 1:
        plStatus |= PL_STATUS_08;
        if (!timer) {
            if (cPl10_Keyck_ryuha2_0() == 1)
                timer = 1;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (timer)
                    rno2++;
                else
                    rno2 = 4;
            }
            if (motion.motion[MOTION_HALF_0].frame >= 33.0f && motion.motion[MOTION_HALF_0].frame <= 37.0f) {
                TOBI_ATTACK_DATA data;

                data.mat = plWep[0]->getPartsPtr(0)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 2, 7);
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_SENBON, this, 0);
                if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                    TobiCtrl.Tobi_Control(tobiNo, plWep[0]->getPartsPtr(0)->worldMat[0]);
                    TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0, NULL);
                }
                tobiNo = TOBI_NONE;
            }
        }
        break;
    case 2:
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA2_2, NULL, 0, sequencePtr, MOT_RYUHA2_2, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
    case 3:
        plStatus |= PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            if (motion.motion[MOTION_HALF_0].frame >= 27.0f && motion.motion[MOTION_HALF_0].frame <= 31.0f) {
                TOBI_ATTACK_DATA data;

                data.mat = plWep[1]->getPartsPtr(0)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 2, 7);
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_SENBON, this, 0);
                if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                    TobiCtrl.Tobi_Control(tobiNo, plWep[1]->getPartsPtr(0)->worldMat[0]);
                    TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 1, NULL);
                }
                tobiNo = TOBI_NONE;
            }
        }
        break;
    case 4:
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA2_END, NULL, 0, sequencePtr, MOT_RYUHA2_END, 0.0f, 0.0f,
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
