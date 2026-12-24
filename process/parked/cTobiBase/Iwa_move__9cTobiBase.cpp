/* 68.8%. Stuck: one emi_set and one seReq3D too many: in the game the calls for EFF_IWA_WATER / _GROUND are one with another number,
   and the last two seReq3D share their end. `up` takes the stack place of `point` (0x30, stores through $f and one sw $zero).
   Next: up as assignments to a VEC in the block of the hit, `this` must get $s1. */
int cTobiBase::Iwa_move()
{
    VEC old;
    VEC normal = {0.0f, 0.0f, 0.0f, 1.0f};
    u32 hit;
    u32 flag = 0;
    int isEnd = 0;

    copyVec(old, pos);
    switch (moveStep) {
    case 0:
        copyVec(oldPos, pos);
        moveStep++;
        /* fall through */
    case 1: {
        if (check_damage()) {
            effect_sys.emi_set(EFF_IWA_BROKEN, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_IWA, pos, 0, 0, 0, 0);
            timer = 60;
            moveStep++;
            break;
        }
        capVu0AddVectorXYZ(pos, pos, move);
        pos[1] += speedY;
        speedY -= gravity;
        ang[0] -= 0.2f;
        ang[0] = Adjust_theta(ang[0]);
        PartsWorldCalc();
        if (effTimer == 0) {
            effect_sys.emi_set(EFF_IWA_SMOKE, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            effTimer = 3;
        } else {
            effTimer--;
        }
        if (Tobi_AtkCk() == 1) {
            for (u16 i = 0; i < atkHitEmNum; i++) {
                cEnemyHuman *em = getAtkHitEmPtr(i);
                if (em->getId() == 13 || em->getId() == EM_ID_PL_TOP + 13)
                    isEnd = 1;
            }
        }
        u32 *poly = cAD.HitCheck(hit, old, pos, 0x202000, 0, 0, NULL, NULL);
        if (hit) {
            VEC point;

            cAD.getKoten(poly, 0, point);
            isEnd = 1;
            copyVec(pos, point);
            cAD.getHosen(poly, 0, normal);
            cAD.getFlag(poly, 0, flag);
        } else if (!CheckDistance(pos, startPos, 600.0f)) {
            isEnd = 1;
        }
        if (isEnd == 1) {
            timer = 60;
            moveStep++;
            VEC up = {0.0f, 1.0f, 0.0f, 1.0f};
            if (sceVu0InnerProduct(up, normal) > 0.7f) {
                if (flag & 0x10)
                    effect_sys.emi_set(EFF_IWA_WATER, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                else
                    effect_sys.emi_set(EFF_IWA_GROUND, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_IWA, pos, 0, 0, 0, 0);
            } else {
                effect_sys.emi_set(EFF_IWA_BROKEN, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_IWA, pos, 0, 0, 0, 0);
            }
            atk.flag = ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            atk.range = 10.0f;
            atkRange = 10.0f;
            Tobi_AtkCk();
        }
        break;
    }
    case 2:
        Hide();
        PartsWorldCalc();
        if (--timer <= 0) {
            TB_del_eff();
            return 1;
        }
        break;
    }
    return 0;
}
