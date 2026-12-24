/* 90 %, 535 of 538 instructions, first round. Stuck: one virtual call fewer than the game: the two setScrSetTimeMax(7) are joined, the game keeps both arms; and atkPowerAdd is stored one place later. Next idea: the arms differ in the source (a local for motion.flag), the test for the clip flag once more. */
void cEmBase::Main()
{
    Dm_ck();
    field_0x5d8 = ang[1];
    if (devilTimer > 0) {
        devilTimer--;
        if (devilTimer == 0) {
            EmCtrl.subDevilModeNum();
            atkPowerAdd = 0.0f;
        }
    }
    if (Game.GetRealDifficulty() == 2 && (emflg & EMFLG_ENEMY) && !(emflg & EMFLG_NO_DEVIL) && busyouCk(1)
        && devilTimer == 0 && EmCtrl.devilModeWait == 0 && !(emBaseFlg & EMBASEFLG_CLIP)
        && EmCtrl.devilModeNum < DEVIL_MODE_MAX && (u32)Game.get_pRoom()->gameNonStopCnt % 20 == 0
        && GameRnd() < 10 && (emBaseFlg & EMBASEFLG_TARGET_PL) && !(emBaseFlg2 & EMBASEFLG2_ATTACK)) {
        devilTimer = DEVIL_MODE_TIME;
        battleWait = 120;
        EmCtrl.addDevilModeNum();
        atkPowerAdd = 5000.0f;
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_DEVIL_START, pos, 0, 0, 0, 0);
        effect_sys.emi_set(EFF_DEVIL_START, NULL, NULL, partsMat(child), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
    if (EmCtrl.field_0x106a != 0) {
        if ((emflg & EMFLG_ENEMY) && !(emflg & EMFLG_NO_DEVIL))
            emBaseFlg |= EMBASEFLG_1000000;
    } else {
        emBaseFlg &= ~EMBASEFLG_1000000;
    }
    if (EmCtrl.field_0x106b)
        emBaseFlg |= EMBASEFLG_FEVER;
    if (!(emBaseFlg & EMBASEFLG_CLIP) && ((emBaseFlg2 & EMBASEFLG2_DEVIL_EFF) || devilTimer > 0)) {
        if ((u32)Game.get_pRoom()->gameNonStopCnt % 3 == 0)
            effect_sys.emi_set(EFF_DEVIL_MODE, NULL, NULL, partsMat(child), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
    if (!(emBaseFlg & EMBASEFLG_CLIP)) {
        setScrSetTimeMax(7);
        motion.motion[MOTION_HALF_0].flag &= ~_Motion::FLAG_NO_UPDATE;
    } else {
        setScrSetTimeMax(7);
        motion.motion[MOTION_HALF_0].flag |= _Motion::FLAG_NO_UPDATE;
    }
    moveKyoukou();
    if (emflg & EMFLG_EVENT_WAIT)
        setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
    emBaseFlg &= ~EMBASEFLG_GUARD;
    emBaseFlg2Old = emBaseFlg2;
    emBaseFlg2 = 0;
    switch (rno0) {
    case R0_INIT:
        r0_init();
        return;
    case R0_MOVE:
        r0_move();
        break;
    case R0_DAMAGE:
        R0_damage_base();
        break;
    }
    sub_main();
    motStopTimerMove();
    if ((emBaseFlg & EMBASEFLG_HIT_SE) && motStopTimer == 0) {
        emBaseFlg &= ~EMBASEFLG_HIT_SE;
        hit_se_call();
        hit_mark_eff_call();
    }
    if (emBaseFlg & EMBASEFLG_ATTR_EFF)
        zokusei_mark_eff_move();
    if (emBaseFlg & EMBASEFLG_CLIP) {
        Search_Target();
        NullWorldCalc();
    } else {
        Search_Target();
        motStopMotMove();
        PartsWorldCalc();
        gamanDm();
        em_base_seq_move(0);
    }
    if (!(emBaseFlg & EMBASEFLG_ON_MAT)) {
        if (emBaseFlg & EMBASEFLG_NO_FALL) {
            em_oba_hit_ck();
            em_hit_ck();
        } else if (!(emBaseFlg2 & EMBASEFLG2_JUMP)) {
            em_oba_hit_ck();
            em_hit_ck();
            em_pos_setY();
            if (jumpDown == 1)
                jumpDown = 0;
        } else {
            moveXZ_jumping();
            em_oba_hit_ck();
            em_hit_ck();
            if (jumpDown)
                moveY_jumpD();
            else
                moveY_jumpU();
        }
    }
    if (!(emBaseFlg & EMBASEFLG_CLIP) || emType == EM_TYPE_18) {
        if (wep00Ptr)
            wep00Ptr->Main();
        if (wep01Ptr)
            wep01Ptr->Main();
    } else {
        em_Hide_On();
    }
    if (!(emBaseFlg2 & EMBASEFLG2_ATTACK))
        emBaseFlg &= ~EMBASEFLG_FEVER;
    if (emflg & EMFLG_DIE_EVENT) {
        if (itemTblNo) {
            ComboRewardCtrl.set_NewItem(itemTblNo, getWorldPos(), 1);
            itemTblNo = 0;
            emflg &= ~EMFLG_DROP_ITEM;
        } else if (emflg & EMFLG_DROP_ITEM) {
            emflg &= ~EMFLG_DROP_ITEM;
            ComboRewardCtrl.set_NewItem(11, getWorldPos(), 1);
        }
    }
    nextAlpha = alpha;
    if (emflg & EMFLG_DIE) {
        if (emBaseFlg & EMBASEFLG_DIE_SOON)
            nextAlpha = 0;
        else if (nextAlpha > 16)
            nextAlpha -= 16;
        if (nextAlpha <= 16) {
            nextAlpha = 0;
            Release();
        }
    } else if (camDist < EmCtrl.camFadeDist) {
        if (!(emBaseFlg & EMBASEFLG_NO_FADE) && !(nextAlpha & ALPHA_OPAQUE)) {
            nextAlpha += 16;
            if (nextAlpha > ALPHA_OPAQUE)
                nextAlpha = ALPHA_OPAQUE;
        }
    } else if (nextAlpha > 8) {
        nextAlpha -= 8;
    } else {
        nextAlpha = 0;
    }
    SetAlpha(nextAlpha);
}
