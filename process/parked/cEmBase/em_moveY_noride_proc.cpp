/* 97 %, 79 of 79. Stuck: the test of hit is `lw $v0; beqz +7` in the game, ours has $v1 and +8 (the two copies to pos are joined at another place). Next idea: the address of pos or the copied value in a local. */
void cEmBase::em_moveY_noride_proc(u32 *poly)
{
    VEC normal;
    VEC move;
    VEC end;
    VEC start;
    VEC hitPos;
    u32 hit;
    f32 speed = speedY;

    if (speed >= 0.0f)
        return;
    cAD.getHosen(poly, 0, normal);
    speed = -speed;
    capVu0NormalizeW(normal, normal);
    if (normal[1] > 0.0f)
        normal[1] += -1.0f;
    capVu0ScaleVector(move, normal, speed);
    capVu0AddVectorXYZ(end, pos, move);
    copyVec(start, end);
    start[1] = pos[1];
    poly = cAD.HitCheck(hit, start, end, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        copyVec(pos, hitPos);
    } else {
        copyVec(pos, end);
    }
}
