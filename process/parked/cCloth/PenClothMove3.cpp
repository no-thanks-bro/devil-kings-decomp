/* PenClothMove3__FP6cEnemyP10CLOTH_INFOUi, 3,756 bytes, 94.9%: the same 939 instructions, 48 of them with another place on the stack.
   Stuck: in the last loop the address parts->modelMat gets the last stack slot (0xF0) in the game, here the sixth before it
   (0xD4); the ones between move by 4. The slots are given in the order of the numbers of the pseudo registers, so the game
   makes that address later, probably in a pass (gcse or loop) and not from a variable.
   Excluded: modelMat as a variable of the loop or the function, written out at each of its 3 uses, shared with the first loop.
   Next idea: the search (permute.py, 95.9%) moves `u32 i` and `toCloth` behind the matrices in the list of variables and
   gives `no` its value where it is declared; the leaving test of the wind as an early `continue`. */
void PenClothMove3(cEnemy *em, CLOTH_INFO *info, u32 noWind)
{
    static u32 counter = 0;
    static f32 windUp = 0.01f;
    static f32 windDown = 0.01f;
    static f32 windMax = 0.4f;
    static f32 windMin = 0.0f;
    VEC *base = (VEC *)SCRATCHPAD; /* where each joint is now */
    MTX rot;
    VEC d;
    VEC dir;
    VEC dir2;
    u32 i;
    u8 *no;
    cParts *parts;
    cParts *to;
    PEN_CLOTH *cloth;
    PEN_CLOTH *toCloth;
    u32 parentNo;
    f32 (*mat)[4];
    f32 (*oldMat)[4];
    f32 (*emMat)[4];
    f32 (*bindMat)[4];
    f32 (*skinMat)[4];
    f32 length;
    f32 ang;
    f32 limit;

    counter = (counter + 1) & 7;
    do { /* FAKE: an empty loop, such as a switched off macro for the developers leaves it */
    } while (0);
    cObj *parentObj = cObj::get_pParentObj(em);
    if (parentObj) {
        mat = parentObj->getWMat2();
        oldMat = parentObj->get_oldWMat();
    } else {
        mat = em->getWMat2();
        oldMat = em->get_oldWMat();
    }
    capVu0SubVectorXYZ(dir, oldMat[3], mat[3]);
    sceVu0ScaleVectorXYZ(dir, dir, info->moveRate);
    capVu0Sqrt(dir[0] * dir[0] + dir[2] * dir[2]);

    no = info->partsNo;
    for (i = 0; i < info->num; i++, no++) {
        parts = em->getPartsPtr(*no);
        f32 (*modelMat)[4] = parts->getGMat2();
        f32 (*localMat)[4] = parts->getLMat2();
        sceVu0UnitMatrix(localMat);
        sceVu0RotMatrixX(localMat, localMat, parts->ang[0]);
        sceVu0RotMatrixY(localMat, localMat, parts->ang[1]);
        sceVu0RotMatrixZ(localMat, localMat, parts->ang[2]);
        capVu0AddVectorXYZ(localMat[3], localMat[3], parts->pos);
        capVu0MulMatrix2(modelMat, parts->getParent()->getGMat2(), parts->getLMat2());
        capVu0MulMatrix2(parts->getWMat2(), em->getWMat2(), modelMat);
        cloth = parts->cloth;
        capVu0AddVectorXYZ(cloth->pos, dir, cloth->pos);
        copyVec(cloth->oldPos, cloth->pos);
        cloth->speed[1] -= info->gravity;
        sceVu0ScaleVector(cloth->speed, cloth->speed, 0.5f);
        capVu0AddVectorXYZ(cloth->pos, cloth->speed, cloth->pos);
        parentNo = info->parentNo[i];
        if (parentNo < CLOTH_INFO::CLOTH_NONE) {
            to = em->getPartsPtr(parentNo);
            toCloth = to->cloth;
            capVu0AddVectorXYZ(cloth->pos, toCloth->speed, cloth->pos);
        }
        if (info->flag & CLOTH_INFO::CLOTH_WIND) {
            if (i == 0) {
                switch (info->windState) {
                case CLOTH_INFO::WIND_START:
                    if (noWind == 0) {
                        info->windPower = windMax;
                        info->windState = CLOTH_INFO::WIND_UP;
                    } else {
                        info->windPower = windMin;
                        info->windState = CLOTH_INFO::WIND_DOWN;
                    }
                    break;
                case CLOTH_INFO::WIND_UP:
                    info->windPower += windUp;
                    if (info->windPower >= windMax)
                        info->windState = CLOTH_INFO::WIND_DOWN;
                    if (info->windPower == 0.0f)
                        info->windPower = 0.1f;
                    break;
                case CLOTH_INFO::WIND_DOWN:
                    info->windPower -= windDown;
                    if (info->windPower <= windMin)
                        info->windState = CLOTH_INFO::WIND_UP;
                    if (info->windPower == 0.0f)
                        info->windPower = 0.1f;
                    break;
                default:
                    info->windState = CLOTH_INFO::WIND_START;
                    break;
                }
            }
            cloth->pos[1] += info->windPower;
        }
    }
    if (info->flag & CLOTH_INFO::CLOTH_STOP) {
        info->flag &= ~CLOTH_INFO::CLOTH_STOP;
        return;
    }

    /* none turns further than it may */
    if (info->limitAng) {
        no = info->partsNo;
        for (i = 0; i < info->num; i++, no++) {
            parts = em->getPartsPtr(*no);
            mat = parts->getWMat2();
            cloth = parts->cloth;
            copyVec(base[i], mat[3]);
            parentNo = info->parentNo[i];
            if (parentNo < CLOTH_INFO::CLOTH_NONE) {
                to = em->getPartsPtr(parentNo);
                toCloth = to->cloth;
                copyVec(base[i], toCloth->pos);
                f32 (*toMat)[4] = to->getWMat2();
                capVu0SubVectorXYZ(dir, toCloth->pos, toMat[3]);
                if (dir[0] == 0.0f && dir[1] == 0.0f && dir[2] == 0.0f)
                    copyVec(dir, cloth->axis);
                else
                    sceVu0Normalize(dir, dir);
            } else {
                sceVu0ApplyMatrix(dir, mat[0], cloth->axis);
                sceVu0Normalize(dir, dir);
            }
            capVu0SubVectorXYZ(dir2, cloth->pos, base[i]);
            dir2[3] = 1.0f;
            length = capVu0Length(dir2);
            if (dir2[0] == 0.0f && dir2[1] == 0.0f && dir2[2] == 0.0f)
                copyVec(dir2, cloth->axis);
            else
                sceVu0Normalize(dir2, dir2);
            ang = acosf(sceVu0InnerProduct(dir, dir2));
            limit = info->limitAng[i];
            if (fabsf(ang) > limit) {
                limit = ang * 0.2f + limit * 0.8f;
                sceVu0OuterProduct(d, dir2, dir);
                dir[3] = 1.0f;
                Make_RotMat(rot, d, unitVec, -limit);
                sceVu0ApplyMatrix(cloth->pos, rot[0], dir);
                sceVu0ScaleVectorXYZ(cloth->pos, cloth->pos, length);
                capVu0AddVectorXYZ(cloth->pos, base[i], cloth->pos);
            }
        }
    }

    /* out of the body, and back to the right length */
    no = info->partsNo;
    for (i = 0; i < info->num; i++, no++) {
        parts = em->getPartsPtr(*no);
        mat = parts->getWMat2();
        cloth = parts->cloth;
        parentNo = info->parentNo[i];
        if (parentNo < CLOTH_INFO::CLOTH_NONE) {
            to = em->getPartsPtr(parentNo);
            toCloth = to->cloth;
            penClothAtCkParallel(cloth->pos, toCloth->pos, em, info);
            capVu0SubVectorXYZ(d, toCloth->pos, cloth->pos);
            d[3] = 1.0f;
            length = capVu0Length(d);
            sceVu0ScaleVectorXYZ(d, d, (length - cloth->length) * 0.5f * info->spring / length);
            capVu0AddVectorXYZ(cloth->pos, d, cloth->pos);
            capVu0SubVectorXYZ(toCloth->pos, toCloth->pos, d);
        } else {
            capVu0SubVectorXYZ(d, mat[3], cloth->pos);
            d[3] = 1.0f;
            length = capVu0Length(d);
            sceVu0ScaleVectorXYZ(d, d, (length - cloth->length) * 0.5f * info->spring / length);
            capVu0AddVectorXYZ(cloth->pos, d, cloth->pos);
        }
    }

    /* the matrices of the joints */
    no = info->partsNo;
    for (i = 0; i < info->num; i++, no++) {
        parts = em->getPartsPtr(*no);
        f32 (*modelMat)[4] = parts->getGMat2();
        mat = parts->getWMat2();
        skinMat = parts->skinMat;
        emMat = em->getWMat2();
        bindMat = parts->bindMat;
        cloth = parts->cloth;
        parentNo = info->parentNo[i];
        if (parentNo < CLOTH_INFO::CLOTH_NONE) {
            to = em->getPartsPtr(parentNo);
            toCloth = to->cloth;
            copyVec(base[i], toCloth->pos);
        }
        capVu0SubVectorXYZ(d, cloth->pos, base[i]);
        if (d[0] == 0.0f && d[1] == 0.0f && d[2] == 0.0f)
            copyVec(d, cloth->axis);
        else
            sceVu0Normalize(d, d);
        sceVu0ScaleVectorXYZ(d, d, cloth->length);
        capVu0AddVectorXYZ(cloth->pos, base[i], d);
        limit = info->resist;
        capVu0SubVectorXYZ(cloth->speed, cloth->oldPos, cloth->pos);
        sceVu0ScaleVector(cloth->speed, cloth->speed, limit);
        cloth->speed[3] = 1.0f;
        sceVu0ApplyMatrix(dir, mat[0], cloth->axis);
        dir[3] = 1.0f;
        capVu0SubVectorXYZ(dir2, cloth->pos, base[i]);
        if (dir2[0] == 0.0f && dir2[1] == 0.0f && dir2[2] == 0.0f)
            copyVec(dir2, cloth->axis);
        else
            sceVu0Normalize(dir2, dir2);
        dir2[3] = 1.0f;
        ang = acosf(sceVu0InnerProduct(dir, dir2));
        if (ang > 0.01f && ang < PI - 0.01f) {
            sceVu0OuterProduct(dir, dir2, dir);
            dir[3] = 1.0f;
            Make_RotMat(rot, dir, unitVec, -ang);
            capVu0MulMatrix2(mat, rot, mat);
        }
        copyVec(mat[3], base[i]);

        MTX inverse;
        cParts *parent = parts->getParent();
        VEC scale = { 0.0f, 0.0f, 0.0f, 1.0f };
        if (cObj::get_pParentObj(em)) {
            if (!(((cEnemy *)cObj::get_pParentObj(em))->emflg & EMFLG_UMA)) {
                copyVec(scale, cObj::get_pParentObj(em)->scale);
            } else {
                scale[0] = cObj::get_pParentObj(em)->scale[0] * 0.8f;
                scale[1] = cObj::get_pParentObj(em)->scale[1] * 0.8f;
                scale[2] = cObj::get_pParentObj(em)->scale[2] * 0.8f;
            }
        }
        mat = parent->getWMat2();
        copyMtx(inverse, mat);
        sceVu0ScaleVector(inverse[0], inverse[0], 1.0f / em->cParts::scale[0]);
        sceVu0ScaleVector(inverse[1], inverse[1], 1.0f / em->cParts::scale[1]);
        sceVu0ScaleVector(inverse[2], inverse[2], 1.0f / em->cParts::scale[2]);
        if (cObj::get_pParentObj(em)) {
            sceVu0ScaleVector(inverse[0], inverse[0], 1.0f / scale[0]);
            sceVu0ScaleVector(inverse[1], inverse[1], 1.0f / scale[1]);
            sceVu0ScaleVector(inverse[2], inverse[2], 1.0f / scale[2]);
        }
        sceVu0InversMatrix(inverse, inverse);
        mat = parts->getWMat2();
        sceVu0ScaleVector(mat[0], mat[0], 1.0f / em->cParts::scale[0]);
        sceVu0ScaleVector(mat[1], mat[1], 1.0f / em->cParts::scale[1]);
        sceVu0ScaleVector(mat[2], mat[2], 1.0f / em->cParts::scale[2]);
        if (cObj::get_pParentObj(em)) {
            sceVu0ScaleVector(mat[0], mat[0], 1.0f / scale[0]);
            sceVu0ScaleVector(mat[1], mat[1], 1.0f / scale[1]);
            sceVu0ScaleVector(mat[2], mat[2], 1.0f / scale[2]);
        }
        capVu0MulMatrix2(parts->getLMat2(), inverse, mat);
        if (parts->getParent())
            capVu0MulMatrix2(modelMat, parts->getParent()->getGMat2(), parts->getLMat2());
        else
            copyMtx(mat, emMat);
        capVu0MulMatrix2(mat, emMat, modelMat);
        capVu0MulMatrix2(skinMat, modelMat, bindMat);
    }
}
