/* Initialize__10cPlWep0100: 83.93% [regs], 112 instructions as in the original, 23 places.
   Open: the order of the assignments behind setAttackTbl. The original loads the constants in the order
   1, D7, DA, DB, DC, 4, E9, EF, 3, 5, 6, 7: the 4 stands in front of E9.
   Excluded: the sounds in front of the effects, a loop for the sounds, hitNum first or in the middle, partsNo and effNo
   in separate groups, zanzouEffCallPartsNum behind the effects.
   Next: permute.py --steps move for longer (stopped after 82 s of 7 minutes at 84.82%, cost 12.15, still falling: it
   moves single wepAtkSeNo lines, 3 and 5, and the effNo of zanzouEff[3]). */
void cPlWep0100::Initialize()
{
    /* The part of the player that each of the six hangs on */
    int partsNo[ROKU_WEP_NUM] = {8, 13, 21, 23, 22, 24};

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, partsNo[rokuNo]);
    attackNum = 2;
    keep_AttackTbl(2);
    attackPosScaleType = 0;
    setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 5.0f);
    setAttackTbl(this, 1, 0, 6.0f, 0.0f, 0.0f, 10.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[1][0].effNo = 0xD7;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[2][0].effNo = 0xDA;
    zanzouEff[2][0].partsNo = 0;
    zanzouEff[3][0].effNo = 0xDB;
    zanzouEff[3][0].partsNo = 0;
    zanzouEff[4][0].effNo = 0xDC;
    zanzouEff[4][0].partsNo = 0;
    zanzouEff[5][0].effNo = 0xE9;
    zanzouEff[5][0].partsNo = 0;
    zanzouEff[6][0].effNo = 0xEF;
    zanzouEff[6][0].partsNo = 0;
    wepAtkSeNo[0][0] = 0;
    wepAtkSeNo[0][1] = 1;
    wepAtkSeNo[0][2] = 2;
    wepAtkSeNo[0][3] = 3;
    wepAtkSeNo[0][4] = 4;
    wepAtkSeNo[0][5] = 5;
    wepAtkSeNo[0][6] = 6;
    wepAtkSeNo[0][7] = 7;
    hitNum = 0;
}
