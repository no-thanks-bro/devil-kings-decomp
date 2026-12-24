/* SetupTresureDetail__11cRoomResultUcUcUc, first draft, 45.21%: ours 303, original 288  [referent] +0x37C: ValuableTresureITEMData, the original has a plain number.
   Next: 15 instructions too many; the four rows are probably plain arrays `u16 [][6][5]`, read as `u8` (`lbu` at +4 and +6), and the search for the end of a row leaves by itself. */
/* Draws what is in the box no; row: of the tables with the chances */
void cRoomResult::SetupTresureDetail(u8 isRare, u8 no, u8 row)
{
    u32 rnd;
    u8 level;
    u8 min;
    s16 i;
    s16 j;
    int num;

    switch (DecideTresureType00(TresureDataTypeData[Game.selectRoom], isRare)) {
    case 0:
        for (i = 0; i < 6; i++) {
            rnd = Rnd();
            if ((u16)rnd < TresureWEAPONData[row][i].rate) {
                min = TresureWEAPONData[row][i].levelMin;
                level = min + rnd % ((u8)(TresureWEAPONData[row][i].levelMax - min) + 1);
                if (level >= 80 && TresureWEAPONData[row][i].isHighRare == 1) {
                    rnd = Rnd();
                    if (rnd & 1) {
                        min = TresureWEAPONData[row][i].levelMin;
                        level = min + rnd % ((u8)(79 - min) + 1);
                    }
                }
                tresure[no].kind = TRESURE_WEAPON;
                tresure[no].no = TresureWEAPONData[row][i].no;
                tresure[no].level = level;
                return;
            }
        }
        break;
    case 1:
        rnd = Rnd();
        for (i = 0; i < 7; i++) {
            if ((u16)rnd < TresureITEMData[row][i].rate) {
                rnd = Rnd();
                if (TresureITEMData[row][i].no >= VALUABLE_ITEM) {
                    u16 kind = TresureITEMData[row][i].no - VALUABLE_ITEM;

                    for (j = 0; j < 80; j++) {
                        if (ValuableTresureITEMData[kind][j].no == ITEM_NONE) {
                            num = (u16)j;
                            break;
                        }
                    }
                    for (j = 0; j < 3; j++) {
                        u16 pick = Rnd() % num;

                        tresure[no].kind = TRESURE_ITEM;
                        tresure[no].no = ValuableTresureITEMData[kind][pick].no;
                        tresure[no].level = 1;
                        if (CheckITEMUnlock(ValuableTresureITEMData[kind][pick].unlock))
                            return;
                    }
                    tresure[no].no = ValuableTresureITEMData[kind][0].no;
                } else {
                    min = TresureITEMData[row][i].levelMin;
                    tresure[no].kind = TRESURE_ITEM;
                    tresure[no].no = TresureITEMData[row][i].no;
                    tresure[no].level = min + rnd % ((u8)(TresureITEMData[row][i].levelMax - min) + 1);
                }
                return;
            }
        }
        break;
    case 2:
        tresure[no].kind = TRESURE_EXP;
        tresure[no].no = ITEM_EXP_SMALL;
        tresure[no].level = 1;
        expSmallNum++;
        tresureState[no] = TRESURE_IS_EXP;
        break;
    case 3:
        tresure[no].kind = TRESURE_EXP;
        tresure[no].no = ITEM_EXP_LARGE;
        tresure[no].level = 1;
        expLargeNum++;
        tresureState[no] = TRESURE_IS_EXP;
        break;
    }
}
