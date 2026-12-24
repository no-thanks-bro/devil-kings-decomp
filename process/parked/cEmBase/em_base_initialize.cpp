/* 24 %, 245 of 241 instructions, first round. Stuck: the game keeps &atk in $s0 and clears it like the constructor of ATK_CK_WORK (one inline helper through a pointer), motStopTimer and yarareNum after the call. The table of heights has 28 floats at 0x35C2B0. Next idea: the helper; then the order of the zeros. */
void cEmBase::em_base_initialize()
{
    PartsWorldCalc();
    motStopTimer = 0;
    yarareNum = 0;
    emBaseFlg = 0;
    emBaseFlg2 = 0;
    demonType = 0;
    memset(&dm, 0, sizeof(dm));
    atk.field_0x11 = 1;
    atk.clearHit();
    atk.flag = 0;
    atk.range = 1.0f;
    atk.power = 0.0f;
    atk.kind = 0;
    atk.hitNum = 0;
    atk.gauge = 0;
    nextAlpha = alpha;
    gravityDef = 0.18f;
    gravity = 0.0f;
    jumpSpeed = 3.0f;
    speedY = -3.0f;
    dieTime = 0;
    rootBlockNo = 0;
    field_0x6e1 = 0;
    field_0x6e2 = 0;
    targetOn = 0;
    targetTime = 0;
    field_0x846 = 0;
    vsyncCount = 0;
    gamanAng = 0.0f;
    gamanPartsNo = 0;
    drawTime = 0;
    attrEffTime = 0;
    kyoukou = 0;
    kyoukouTime = 0;
    atkType = 0;
    atkUpTime = 0;
    emBaseFlgDm = 0;
    tobiNo = -1;
    wallHitTime = 0;
    if (emType < 29) {
        scale = em_scale_tbl[emType];
        if (nameId != -1)
            scale = em_scale_tbl[emType] + 0.03f;
    }
    cObj::scale[2] = cObj::scale[1] = cObj::scale[0] = scale;
    /* in centimetres */
    f32 heightTbl[28] = {180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f,
                         180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 190.0f, 190.0f,
                         180.0f, 180.0f, 210.0f, 210.0f, 180.0f, 120.0f, 220.0f};
    height = heightTbl[emType] * 0.1f * cObj::scale[1];
    emExt = &EmCtrl.emExt[emType];
    defMotFlg = 0;
    switch (emType) {
    case 2:
    case 3:
    case 4:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 35:
    case 36:
        break;
    default:
        if ((workId & 1) && emType != EM_TYPE_24)
            defMotFlg = _Motion::FLAG_MIRROR;
        break;
    }
    act_flag = 0;
    searchDist = emExt->searchDist;
    PartsInit();
    atkUpTime = 0;
    field_0x840 = 1.0f;
    switch (emType) {
    case 6:
    case 7:
    case 12:
    case 13:
        field_0x840 = 1.3f;
        break;
    case 10:
    case 11:
        field_0x840 = 1.1f;
        break;
    }
    hitPoly[0] = NULL;
    hitPoly[1] = NULL;
    setScrSetTimeMax(7);
    moveArea = 2;
    copyVec(oldPos, pos);
    dmCnt = 3;
    wallKind = 0;
    getting = 0;
    basaraUpTime = 0;
    basaraUpKeizokuTime = 0;
    fireKill = 0;
    devilTimer = 0;
    shinobi_type = 0;
    setRno0123(R0_INIT, 0, 0, 0);
    PartsInit();
}
