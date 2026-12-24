/* 72.27%. Stuck: two instructions too many, this in $s1 and a second saved register. Next idea: one return for each test at the top, `== 1` of check_EmPl(), the test of shingenOn. */
void cPl02::plEquip_Shingen()
{
    if (rno1 == PL_RNO1_EVENT || rno1 == PL_RNO1_DIE || rno1 == PL_RNO1_FLY_DIE)
        return;
    if (check_EmPl() == 1)
        return;
    if (equipFlag & PL_EQUIPFLG_SHINGEN) {
        if (hp < HP_SHINGEN) {
            if (!shingenOn)
                shingenOn = 1;
        } else {
            shingenOn = 0;
            shingenTimer = 0;
        }
        if (shingenOn) {
            if (shingenTimer == 0) {
                VEC effPos;
                VEC effAng;

                copyVec(effPos, getWMat2()[3]);
                effPos[1] += 60.0f;
                copyVec(effAng, ang);
                effAng[0] = Adjust_theta(Rand_set_sp0_1() * (30.0f * PI / 180.0f) + 50.0f * PI / 180.0f);
                effAng[1] = Adjust_theta(effAng[1] + Rand_set_sp1_1() * (45.0f * PI / 180.0f));
                effect_sys.emi_set(EFF_SHINGEN, effPos, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                plSeReq3D(PL_SE_BANK_PL, 10, effPos);
                Voice.playVoice(5, GameRnd() % 2 + 0x86, 1, 100);
            }
            shingenTimer++;
            shingenTimer %= 120;
        }
    }
}
