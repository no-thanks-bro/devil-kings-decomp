/* r1_Attack_ryuha2__5cPl04 (1,196 bytes): 96.66%, all right but for the test in case 1. The game has
       lw v1,plWep[2]; li v0,1; beqz v0,ELSE; lbu a0,alpha(v1); b; li v0,0x80; ELSE: addiu v0,a0,8; sb v0,alpha(v1)
   so a comparison that is always true and became a constant only after the branch was written.
   Excluded: (s8)0x80, > -8, >= -8, <= 0xFFFFFFFF on alpha + 8 (gives `move v1,0; bnez`), all that the front end folds (no branch).
   Nearest: `s8 a = -8; if (wep->alpha > a)`, 99.0% (`li -8; slt; bnez` stays).
   Next: the result of the comparison in an `int` or from an inline function, tested behind it. The test below is only a stand-in. */
void cPl04::r1_Attack_ryuha2()
{
    u8 motionNo;

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_08;
    ckPlFlagBits |= 0x4;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        nextOn = 1;
        gatlingAng = ang[1];
        gatlingTurn = 0.0f;
        field_0x16f4 = 0;
        gatlingNum = 0;
        plWep[WEP_GATLING]->alpha = 0;
        if (check_EmPl() != 1)
            CamWork.SetGatlingMode();
        rno2++;
    case 1:
        if (plWep[WEP_GATLING]->alpha + 8 >= (s8)0x80)
            plWep[WEP_GATLING]->alpha = 0x80;
        else
            plWep[WEP_GATLING]->alpha += 8;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2:
        if (nextOn == 0) {
            rno2 = 4;
            break;
        }
        motionNo = gatlingNum == 10 ? MOT_RYUHA2_LAST_SHOT : MOT_RYUHA2_SHOT;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        nextOn = 0;
        rno2++;
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2 = 2;
                gatlingNum++;
            }
        }
        if (padBit & PL_PAD_BIT_MOVE) {
            f32 angY = Adjust_theta(ang[1]);
            f32 dir = Adjust_theta(Adjust_theta(Sys.pad[PAD_1].worldAngle) - angY);
            if (dir >= PI / 4 && dir <= PI * 3 / 4) {
                gatlingTurn += 1.0f;
                if (gatlingTurn > 30.0f)
                    gatlingTurn = 30.0f;
            } else if (dir >= -PI * 3 / 4 && dir <= -PI / 4) {
                gatlingTurn -= 1.0f;
                if (gatlingTurn < -30.0f)
                    gatlingTurn = -30.0f;
            }
            ang[1] = gatlingAng;
            ang[1] = Adjust_theta(ang[1] + gatlingTurn * (PI / 180.0f));
        }
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA2_SHOT)
            padVibReq(1, 1, 0, 0x80, 0, 0, NULL);
        if (gatlingNum < 10) {
            if (check_EmPl())
                nextOn = 1;
            else if (cPl04_Keyck_ryuha2_0() == 1)
                nextOn = 1;
        }
        break;
    case 4:
        motion.setMotion(motionPtr, MOT_RYUHA2_END, NULL, 0, sequencePtr, MOT_RYUHA2_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
    case 5:
        if (plWep[WEP_GATLING]->alpha < 8)
            plWep[WEP_GATLING]->alpha = 0;
        else
            plWep[WEP_GATLING]->alpha -= 8;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~0x4;
                if (check_EmPl() != 1)
                    CamWork.SetNormalMode();
                pl_to_normal();
            }
        }
        break;
    }
}
