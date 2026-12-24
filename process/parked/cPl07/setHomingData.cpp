/* 97.8%, 230 of 230 instructions. Stuck: the addresses of `hit` and `bottom` are kept at 0xDC and 0xD8 of the stack, the original has
 * them the other way round. Nothing else differs. Next idea: tools/gcse.py, one more or less address in front of them.
 */
int cPl07::setHomingData(cEnemy **list, MTX target, u16 num)
{
    u16 count = 0;
    f32 dist[HOMING_MAX];
    VEC start;
    VEC emPos;
    MTX mat;
    VEC top;
    VEC bottom;
    VEC hitPos;
    u32 hit;

    if (num > HOMING_MAX)
        num = HOMING_MAX;
    for (u16 i = 0; i < num; i++)
        list[i] = NULL;
    for (cEnemyHuman *em = EmCtrl.emArrayMoveBegin(); em; em = em->next) {
        if (em->emflg & EMFLG_DIE_EVENT)
            continue;
        if (em->emflg & EMFLG_FRIEND)
            continue;
        if (em->emflg & EMFLG_NO_DEVIL)
            continue;
        if (em->emflg & (EMFLG_EVENT | EMFLG_DIE_EVENT))
            continue;
        if (!Dest_ck(pos, ang[1], em->pos, PI / 4.0f))
            continue;
        if (!(em->emflgOld & EMFLG_ON_MAT_KEEP))
            continue;
        copyVec(start, pos);
        copyVec(emPos, em->pos);
        f32 length = capVu0LengthAB(start, emPos);
        if (length > 250.0f)
            continue;
        for (u16 i = 0; i < num; i++) {
            if (list[i] == NULL || length <= dist[i]) {
                for (u16 j = num - 1; j > i; j--) {
                    list[j] = list[j - 1];
                    dist[j] = dist[j - 1];
                }
                if (count < num)
                    count++;
                list[i] = em;
                dist[i] = length;
                break;
            }
        }
    }
    start[0] = 0.0f;
    start[1] = 0.0f;
    start[2] = 100.0f;
    start[3] = 1.0f;
    sceVu0RotMatrixY(mat, unitMat, ang[1]);
    sceVu0ApplyMatrix(start, mat[0], start);
    capVu0AddVectorXYZ(start, pos, start);
    top = start;
    bottom = start;
    top[1] += 200.0f;
    bottom[1] -= 10000.0f;
    u32 *poly = cAD.HitCheck(hit, top, bottom, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        start[1] = hitPos[1];
    } else {
        start[1] = start[1] - 20.0f;
    }
    copyVec(target[0], start);
    return count;
}
