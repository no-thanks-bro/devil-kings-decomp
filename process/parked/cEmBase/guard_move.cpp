/* 47 %, 248 of 248 instructions. Stuck: the game has isBreak in $s3, breakRate in $s1, rate in $s2, this in $s0; ours needs one register fewer. Next idea: one lottery helper, the two rates set before GameRnd() as own variables, breakRate = 0 inside of the if. */
int cEmBase::guard_move()
{
    int isBreak = 0;

    if (!(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL) && !(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_80)) {
        if (emBaseFlg & EMBASEFLG_GUARD) {
            if (!Dest_ck(pos, ang[1], dm.pos, PI / 4.0f))
                return 0;
            piyo_stop();
            guardCnt++;
            guardTime = 0;
            emBaseFlg &= ~EMBASEFLG_GUARD;
            if (dm.atk.field_0x11 == 2) {
                if (busyouCk(1)) {
                    int breakRate;
                    int rate;

                    if (dm.emflg & EMFLG_PL)
                        isBreak = PlCtrl.ckPlEquipBit(PL_EQUIP_GUARD_BREAK) == 1;
                    breakRate = 0;
                    if (isBreak)
                        breakRate = guardCnt < 3 ? 0 : 255;
                    rate = nameId != -1 ? 6 : 16;
                    if ((int)(GameRnd() % 100) < guardCnt * rate + breakRate) {
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKARE, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    } else {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    }
                    if (devilTimer > 0) {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    }
                } else {
                    setRno0123(R0_DAMAGE, R1_DM_HAJIKARE, 0, 0);
                    setDmCnt(GUARD_DM_CNT);
                }
                return 1;
            }
            switch (dm.atk.type) {
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                if (devilTimer > 0) {
                    emBaseFlg |= EMBASEFLG_HAJIKI;
                    setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                    setDmCnt(GUARD_DM_CNT);
                    break;
                }
            case 13:
            case 14:
                setRno0123(R0_DAMAGE, R1_DM_HAJIKARE, 0, 0);
                setDmCnt(GUARD_DM_CNT);
                if (devilTimer > 0) {
                    emBaseFlg |= EMBASEFLG_HAJIKI;
                    setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                    setDmCnt(GUARD_DM_CNT);
                }
                break;
            default: {
                int breakRate;
                int rate;

                if (dm.emflg & EMFLG_PL)
                    isBreak = PlCtrl.ckPlEquipBit(PL_EQUIP_GUARD_BREAK) == 1;
                breakRate = 0;
                if (isBreak)
                    breakRate = guardCnt < 3 ? 0 : 255;
                rate = nameId != -1 ? 6 : 16;
                if ((int)(GameRnd() % 100) < guardCnt * rate + breakRate) {
                    setRno0123(R0_DAMAGE, R1_DM_HAJIKARE, 0, 0);
                    setDmCnt(GUARD_DM_CNT);
                } else {
                    emBaseFlg |= EMBASEFLG_HAJIKI;
                    setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                    setDmCnt(GUARD_DM_CNT);
                }
                if (devilTimer > 0) {
                    emBaseFlg |= EMBASEFLG_HAJIKI;
                    setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                    setDmCnt(GUARD_DM_CNT);
                }
                break;
            }
            }
            return 1;
        }
    } else {
        emBaseFlg &= ~EMBASEFLG_GUARD;
    }
    return 0;
}
