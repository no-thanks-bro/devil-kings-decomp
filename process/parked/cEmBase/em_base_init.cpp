/* 91 %, 116 of 116, order only: the game stores attrEff before the division of workId, ours after it. Next idea: scrSetTime through getWorkId(), or the statement in another place. */
void cEmBase::em_base_init()
{
    atkPower = emExt->atkPower;
    atkPowerAdd = 0.0f;
    field_0x7ec = emExt->field_0x14;
    if (nameId != -1)
        atkPower *= 1.2f;
    motion.init(this, motionPtr);
    u8 no = mot_no_ret_wait00();
    if (getEmType() == 6 || getEmType() == 7) {
        if (shinobi_type == 1)
            no = MOT_SHINOBI_WAIT;
    }
    motion.setMotion(motionPtr, no, NULL, 0, NULL, 0, 0.0f, 0.0f, defMotFlg);
    motion.moveMotion();
    em_Yarare_set();
    dm.field_0x58 = 0;
    dm.isHit = 0;
    field_0x7d4 = 0;
    field_0x7d6 = 0;
    field_0x794 = 0;
    field_0x796 = 0;
    guardCnt = 0;
    guardTime = 0;
    field_0x23c = 0;
    targetOn = 0;
    target = NULL;
    field_0x860 = -1;
    dmCnt = 3;
    kageY = pos[1] = GetPosY(pos, ATARI_GROUND);
    PartsInit();
    attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
    emBaseFlg |= EMBASEFLG_YARARE;
    scrSetTime = workId % scrSetTimeMax;
    battleDist = emExt->battleDist + GameRand_set_sp0_1() * 10.0f;
    turnStep = PI / 18.0f;
    wallTurnWait = 0;
    em2_flag = 0;
    noGroundTime = 0;
    setRno0123(R0_INIT, 0, 0, 0);
}
