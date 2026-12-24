/* 99.57% (235 of 235 instructions). Stuck: at 0xAC the game writes bareHand earlier than ours (case 0, the way without the weapon).
   Excluded: the orders count/hand/off, hand/off/count, off/hand/count, hand/count/off of the three stores.
   Next: the other three: count/off/hand, off/count/hand, or blend set behind them. */
void cPl08::r1_Attack_ryuha1()
{
    u8 no = 0;
    f32 blend = 0.0f;

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_08;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    if (bareHand > BARE_HAND_ON) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0:
        if (bareHand == BARE_HAND_ON) {
            no = MOT_RYUHA1_END;
            bareHand = BARE_HAND_OFF;
            bareHandCount = 0;
            wep0Off = 0;
        } else if (bareHand == BARE_HAND_OFF) {
            no = MOT_RYUHA1;
            blend = 10.0f;
            bareHandCount = BARE_HAND_TIME;
            bareHand = BARE_HAND_ON;
            wep0Off = 1;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, blend, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        throwNum = 0;
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_168 && motFramePassCheck(22.0f) == 1)
            effect_sys.emi_set(EFF_168, NULL, NULL, getPartsPtr(2)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA1) {
            if (motFramePassCheck(70.0f) == 1)
                effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            if (motFramePassCheck(75.0f) == 1)
                effect_sys.emi_set(EFF_RYUHA1_WEP, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            if (motFramePassCheck(110.0f) == 1) {
                wep0Off = 0;
                effect_sys.eff_del(EFF_WEP2, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                effect_sys.eff_del(EFF_WEP4, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                effect_sys.eff_del(EFF_WEP5, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                effect_sys.eff_del(EFF_RYUHA1_WEP, cEFF_SYSTEM::EFF_KIND_99, plWep[0]->getPartsPtr(1)->worldMat, this,
                                   0);
                effect_sys.emi_set(EFF_WEP_OFF, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        break;
    }
}
