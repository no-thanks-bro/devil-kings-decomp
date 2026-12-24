/* 91.45%. Stuck: the order at the top: the original works out side %= 2 after the constructor of work and the address of footNo ahead of it. Next idea: the order of the four locals. */
/* The second attack: a foot strikes. 0 = the right one, 1 = the left one */
void cPl02::l2attack_HitSet(s8 side)
{
    f32 range[2][8] = {
        {7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f},
        {7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f}
    };
    u8 footNo[2] = {PARTS_FOOT_R, PARTS_FOOT_L};
    ATK_CK_WORK work;
    VEC atkPos;

    side %= 2;
    copyVec(atkPos, getPartsPtr(footNo[side])->getWMat2()[3]);
    pl_AttackCk(&work, range[side][attackStep - 1], atkPos, atkPos, CPL_ATK_TYPE_17, attackStep, 10);
}
