/* cEFF_EFM::init_spd(), 103 instructions, the same operations, 99.03%: the order at the very end.
   The game: sq $v0, 0x20($s0); lq $s0; lq $s1. Ours takes lq $s1 between the lq and the sq of the last copy.
   Excluded: worldPos at the top, the else as a block, pointers to ang and size, a return at the end.
   cEFF_LIGHT::init_spd(), its shorter sister, matches. */
void cEFF_EFM::init_spd()
{
    sceVu0UnitMatrix(*getMyMat());
    spd[0] += data->spdRand[0] * Rand_set_sp1_1();
    spd[1] += data->spdRand[1] * Rand_set_sp1_1();
    spd[2] += data->spdRand[2] * Rand_set_sp1_1();
    if (coreFlg & EFF_CORE_PARENT) {
        VEC worldPos;

        sceVu0ApplyMatrix(worldPos, parentMat[Sys.bufferNo][0], startPos);
        if (coreFlg & EFF_CORE_ANG) {
            My_rot_dir(ang, spd, spd);
        } else if (followTime == 0) {
            capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
            spd[3] = 1.0f;
        }
        copyVec(pos, worldPos);
        pos[3] = 1.0f;
    } else if (coreFlg & EFF_CORE_ANG) {
        My_rot_dir(ang, spd, spd);
    }
    if (coreFlg & EFF_CORE_ANG) {
        size[0] = Adjust_theta(ang[0] + size[0]);
        size[1] = Adjust_theta(ang[1] + size[1]);
        size[2] = Adjust_theta(ang[2] + size[2]);
    }
    copyVec(ang, size);
}
