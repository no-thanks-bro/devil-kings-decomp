/* 70.1%. Stuck: this gets $s1, needs $s0; pl the other way round. All else is equal.
   Next: the setters in the block (moveStep++ stands in front of timer), pl declared at the top of the function. */
int cTobiBase::Pl07_lightning_move()
{
    VEC old;

    copyVec(old, pos);
    switch (moveStep) {
    case 0:
        Tobi_move();
        PartsWorldCalc();
        Tobi_AtkCk();
        if (Tobi_ScrCk(old) == 1 || --timer <= 0) {
            VEC point;
            VEC from;
            VEC to;
            u32 hit;
            cPl *pl = dynamic_cast<cPl *>(owner);

            TB_del_eff();
            moveStep++;
            timer = 120;
            pl->set_plAtkWork(&atk, 25.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitNum);
            atkRange = atk.range;
            ang[0] = 0.0f;
            copyVec(pos, old);
            copyVec(from, pos);
            copyVec(to, pos);
            from[1] += 2.0f;
            to[1] -= 10000.0f;
            u32 *poly = cAD.HitCheck(hit, from, to, ATARI_TAMA_2, 0, 0, NULL, NULL);
            if (hit) {
                cAD.getKoten(poly, 0, point);
                copyVec(pos, point);
            } else {
                pos[1] = pl->pos[1];
            }
            effect_sys.emi_set(0x151, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(pl->get_plSeBankNo(1), 1, pos, 0, 0, 0, 0);
        }
        break;
    case 1:
        Hide();
        PartsWorldCalc();
        Tobi_Pl07Lightning_AtkCk();
        if (--timer <= 0) {
            TB_del_eff();
            return 1;
        }
        break;
    }
    return 0;
}
