/* 87.5%, 96 of 96 instructions; 92.7% with effNo = 0x6B set just before hitNum. Stuck: the order in which the constants 0x6B, 2, 4 .. 7
 * are loaded. Excluded: the three lines of zanzouEff at nine places. Next idea: tools/permute.py.
 */
void cPlWep0700::Initialize()
{
    commonInitialize();
    if (hide)
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    else
        attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
    attackNum = 3;
    keep_AttackTbl(3);
    attackPosScaleType = 0;
    setAttackTbl(this, 0, 0, 3.0f, -5.0f, 0.0f, 0.0f);
    setAttackTbl(this, 1, 0, 3.0f, 5.0f, 0.0f, 0.0f);
    setAttackTbl(this, 2, 0, 4.0f, 0.0f, 0.0f, 6.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = 0x6B;
    wepAtkSeNo[0][0] = 0;
    wepAtkSeNo[0][1] = 1;
    wepAtkSeNo[0][2] = 2;
    wepAtkSeNo[0][3] = 3;
    wepAtkSeNo[0][4] = 4;
    wepAtkSeNo[0][5] = 5;
    wepAtkSeNo[0][6] = 6;
    wepAtkSeNo[0][7] = 7;
    hitNum = 1;
}
