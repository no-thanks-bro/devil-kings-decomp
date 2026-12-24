/* 97 %, 88 of 88, 6 registers or places: the game sets out, num, in in this order, ours in before num. Next idea: the two loops written in place, for (num = 4; num--;). */
static inline void copyFloats(f32 *out, f32 *from)
{
    int num = 4;
    f32 *in = from;

    while (num--)
        *out++ = *in++;
}

int cEmBase::moveY_jumpD_sub()
{
    VEC start;
    VEC end;
    VEC hitPos;
    u32 hit;

    copyFloats(start, pos);
    copyFloats(end, pos);
    start[1] = oldPos[1] + 5.0f;
    end[1] -= 10000.0f;
    u32 *poly = cAD.HitCheck(hit, start, end, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        groundY = hitPos[1];
        if (pos[1] - hitPos[1] < 5.0f) {
            pos[1] = hitPos[1];
            cAD.getFlag(poly, 0, floorFlag);
            if (floorFlag & GROUND_SLOPE) {
                em_moveY_noride_proc(poly);
                return 0;
            }
            return 1;
        }
        return 0;
    }
    return 1;
}
