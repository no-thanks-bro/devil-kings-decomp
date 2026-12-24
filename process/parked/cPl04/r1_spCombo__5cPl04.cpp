/* r1_spCombo__5cPl04 (940 bytes): MATCHES, but cannot stand in the file yet. It calls Game.get_pRoom()->getWaterY() and needs cGame.h, which
   brings cRoom.h, cCockpit.h and with it `fill` of BlurWork; cPl04 and cEPl04 do not have that function, so the build refuses the file.
   To do: cRoom.h only declares `class cCockpit;` (it has a pointer, nothing more) and the files that use the display include cCockpit.h
   themselves (about 90 files get cRoom.h). Then put this back, with #include "cGame.h" and "cVib.h".
   Not proven: what the 128 bytes of `mat[2]` are, and what `color` was for (nothing reads either). */
void cPl04::r1_spCombo()
{
    VEC color = {0.2f, 0.2f, 0.2f, 0.0f};
    MTX mat[2];
    VEC effPos;

    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_08;
    attackFlag[CPL_ATK_TYPE_SP][0] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
    attackFlag[CPL_ATK_TYPE_SP][1] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
    switch (rno2) {
    case 0: {
        f32 y = 0.0f;
        setAttackType(CPL_ATK_TYPE_SP);
        motion.setMotion(motionPtr, MOT_SP_COMBO, NULL, 0, sequencePtr, MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        CamWork.SetNormalMode();
        plCameraReq(15, 0);
        setSpComboLight(1, 30);
        effPos[0] = 0.0f;
        effPos[1] = 1.5f;
        effPos[2] = 0.0f;
        if (floorFlag & FLOOR_WATER)
            y = Game.get_pRoom()->getWaterY();
        if (floorFlag & 0x8)
            effPos[1] = y + 2.0f;
        Voice.playVoice(get_PlId(), 3, 1, 100);
        effect_sys.emi_set(EFF_SP_COMBO, effPos, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        plSeReq3D(PL_SE_BANK_PL, 10, pos);
        rno2++;
        break;
    }
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                effect_sys.eff_del(EFF_SP_COMBO_SCREEN, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
                retSpComboLight(30);
                resetEvtCam();
                plSpComboEndProc();
                pl_to_normal();
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        break;
    }
    if (motFramePassCheck(203.0f) == 1)
        plFlag &= ~PLFLG_COMBO_TIMER_STOP;
    if (motFramePassCheck(288.0f) == 1) {
        attackStep = 2;
        Vib.setVibStop();
    }
    if (motFramePassCheck(300.0f) == 1)
        Voice.playVoice(get_PlId(), 4, 1, 100);
    if (motFramePassCheck(201.0f) == 1) {
        effect_sys.emi_set(EFF_SP_COMBO_SCREEN, NULL, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        Flg_off(Sys.stopFlag, STOP_ENEMY);
        padVibReq(1, 87, 0, 0x80, 0, 0, NULL);
        plSeReq3D(PL_SE_BANK_PL, 11, pos);
    }
}
