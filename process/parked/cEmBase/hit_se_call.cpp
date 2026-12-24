/* 47 % (89 % with `u8 kind = 0;` at the top), 217 of 217. Stuck: the game has kind in $s2 where &PlCtrl was, frame 0x50; ours 0x70. Next idea: kind at the top again, j unsigned as now, no local for the group. */
void cEmBase::hit_se_call()
{
    u32 bankNo;
    u32 no = 0;
    cPl *pl = PlCtrl.pPl;
    u32 rand = GameRnd() & 7;

    if (dm.emflg & EMFLG_PL) {
        pl = PlCtrl.pPl;
    } else if (dm.emflg & (EMFLG_EMPL | EMFLG_EMPL_2)) {
        for (u32 i = 0; i < EmCtrl.actGroupNum; i++) {
            cEmGroupInfo::EM_GROUP_INFO *actGroup = EmCtrl.actGroup[i];
            for (u32 j = 0; j < actGroup->infoNum; j++) {
                if (actGroup->info[j].emId == dm.uniqueId) {
                    if (actGroup->info[j].em)
                        pl = (cPl *)actGroup->info[j].em;
                    break;
                }
            }
        }
    }
    u8 kind = 0;
    if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL) {
        bankNo = EmCtrl.dmSeBankNo;
        no = SE_HIT_CRITICAL;
    } else if (basaraUpTime != 0 && dm.atk.type != ATK_CK_WORK::ATK_TYPE_17) {
        bankNo = EmCtrl.dmSeBankNo;
        no = SE_HIT_BASARA_UP;
        kind = 1;
    } else {
        switch (dm.atk.se) {
        case 0:
        case 1:
        case 2:
            pl->getlAttackHitCode(dm.atk.no, rand, dm.atk.hitNum, &bankNo, &no);
            break;
        case 3:
            pl->getl2AttackHitCode(dm.atk.no, &bankNo, &no);
            break;
        case 4:
            pl->getSpHitCode(dm.atk.no, &bankNo, &no);
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            pl->getRyuhaHitCode(dm.atk.se - 5, dm.atk.no, &bankNo, &no);
            break;
        case 15:
            bankNo = pl->wepBankNo;
            no = rand + 8;
            break;
        case ATK_CK_WORK::ATK_SE_SWORD:
            bankNo = EmCtrl.dmSeBankNo;
            no = (GameRnd() & 1) + 0xC9;
            break;
        case ATK_CK_WORK::ATK_SE_SPEAR:
            bankNo = EmCtrl.dmSeBankNo;
            no = (GameRnd() & 1) + 0xCC;
            break;
        case ATK_CK_WORK::ATK_SE_WEP005:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xD1;
            break;
        case ATK_CK_WORK::ATK_SE_WEP015:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xD8;
            break;
        case ATK_CK_WORK::ATK_SE_WEP009:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xDA;
            break;
        case ATK_CK_WORK::ATK_SE_WEP003:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xD5;
            break;
        case 24:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = 0x34;
            break;
        case 26:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = 0x35;
            break;
        case ATK_CK_WORK::ATK_SE_WEP010:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xD2;
            break;
        case ATK_CK_WORK::ATK_SE_SMALL_GEAR:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = 4;
            break;
        case ATK_CK_WORK::ATK_SE_GEAR:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = 7;
            if (Game.get_pRoom()->scrNo == 4)
                no = 6;
            break;
        case 25:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0x32;
            break;
        default:
            bankNo = pl->wepBankNo;
            no = 16;
            break;
        }
    }
    EmCtrl.call_DmCheck_SE(pos, bankNo, no, kind);
}
