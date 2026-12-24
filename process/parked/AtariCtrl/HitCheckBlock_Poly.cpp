/* HitCheckBlock_Poly__10cAtariDataPfT1UiPUcT1T1Ui, 900 bytes, 97.3%: only 6 registers.
   Stuck: the addresses of corner[1], [2], [3] in the big loop. The game keeps [1] in $s7 and [2] in $fp and puts [3] on the stack;
   here [2] and [3] get the registers and [1] goes to the stack. All three have the same priority, so the address that
   comes first out of the loop loses: something before the call of HitCheckPolygon must name corner[3] first.
   Excluded: MTX for VEC [4], j as int or inside, pointers to the corners before or after the turning, struct of the locals.
   Next idea: another loop that turns the corners (backwards, or corner and normal in one array). */
/* The polygons of one object. Says whether one of the kind objKind was hit; only those of the other kind are noted. */
int cAtariData::HitCheckBlock_Poly(f32 *from, f32 *to, u32 kind, u8 *data, f32 *pos, f32 *ang, u32 objKind)
{
    VEC corner[4];
    VEC out;
    VEC line[2];
    MTX rot;
    VEC normal;
    u32 i, j;

    objData = (ATARI_OBJ *)data;
    cAtmPoly *poly = objData->poly;
    f32 radius = objData->radius;
    if ((from[0] < pos[0] - radius && to[0] < pos[0] - radius)
        || (from[0] > pos[0] + radius && to[0] > pos[0] + radius))
        return 0;
    if ((from[2] < pos[2] - radius && to[2] < pos[2] - radius)
        || (from[2] > pos[2] + radius && to[2] > pos[2] + radius))
        return 0;

    capVu0SubVectorXYZ(line[0], from, pos);
    capVu0SubVectorXYZ(line[1], to, pos);
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixX(rot, rot, ang[0]);
    sceVu0RotMatrixY(rot, rot, ang[1]);
    sceVu0RotMatrixZ(rot, rot, ang[2]);
    for (i = 0; i < 2; i++)
        line[i][3] = 1.0f;

    u32 num = objData->polyNum;
    int hit = 0;
    for (i = 0; i < num; i++) {
        if ((poly[i].flag & kind) || (poly[i].flag & objKind)) {
            for (j = 0; j < 4; j++)
                capVu0ApplyMatrixXYZ(corner[j], rot, poly[i].pos[j]);
            capVu0ApplyMatrixXYZ(normal, rot, poly[i].normal);
            if (HitCheckPolygon(out, line[0], line[1], corner[0], corner[1], corner[2], corner[3], normal)) {
                if (!hit) {
                    if (poly[i].flag & objKind)
                        hit = 1;
                }
                if (poly[i].flag & kind) {
                    capVu0AddVectorXYZ(out, pos, out);
                    hitPos[hitNum] = out;
                    copyVec(hitPoly[hitNum].normal, normal);
                    hitPoly[hitNum].flag = poly[i].flag;
                    hitNum++;
                }
            }
        }
    }
    return hit;
}
