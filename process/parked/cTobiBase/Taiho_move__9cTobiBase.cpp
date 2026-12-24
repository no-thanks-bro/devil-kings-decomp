/* 83.3%. Stuck: the compiler joins the two emi_set (EFF_BAKUHATU_GROUND, EFF_BAKUHATU); the game keeps both and joins only the seReq3D.
   Next: what makes the two calls differ (another type of an argument, the sound behind the if). */
int cTobiBase::Taiho_move()
{
    VEC old;

    copyVec(old, pos);
    switch (moveStep) {
    case 0:
        ang[0] = Adjust_theta(ang[0] + targetPos[0] * (PI / 180.0f));
        if (ang[0] < -PI / 2 || ang[0] > PI / 2)
            ang[0] = PI / 2;
        Tobi_move();
        PartsWorldCalc();
        if (Tobi_EndCk(old) == 1) {
            timer = 30;
            moveStep++;
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 30.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitNum);
            atkRange = atk.range;
            if (hitWall && !(hitFlag & 0x1080)) {
                effect_sys.emi_set(EFF_BAKUHATU_GROUND, getPartsPtr(PARTS_ROOT)->getWMat2()[3], NULL, NULL, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_BAKUHATU, pos, 0, 0, 0, 0);
            } else {
                effect_sys.emi_set(EFF_BAKUHATU, getPartsPtr(PARTS_ROOT)->getWMat2()[3], NULL, NULL, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_BAKUHATU, pos, 0, 0, 0, 0);
            }
        }
        break;
    case 1:
        Hide();
        Tobi_AtkCk();
        PartsWorldCalc();
        if (--timer <= 0) {
            TB_del_eff();
            return 1;
        }
        break;
    }
    return 0;
}
