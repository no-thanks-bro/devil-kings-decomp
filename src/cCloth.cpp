/* Cloth and hair of a model: a net of joints that swings, is moved by the wind and is pushed out of the body. */
#include "cObj.h"
#include "cEnemy.h"
#include "cCloth.h"
#include "caplib.h"
#include "eeregs.h"
#include "libc.h"
#include "sub.h"

/* Puts the cloth into the current pose of the model, at rest. A joint points to its child; the last one of a chain
   points in the same direction as its parent, and one without parent and child points down, by length. */
void PenClothSet(cEnemy *em, CLOTH_INFO *info, f32 length)
{
    u32 i;
    cParts *parts;
    cParts *to;
    PEN_CLOTH *cloth;
    PEN_CLOTH *toCloth;
    f32 (*mat)[4];
    f32 (*emMat)[4];

    if (info->num == 0)
        return;
    for (i = 0; i < info->num; i++) {
        u32 no = info->partsNo[i];
        if (no == CLOTH_INFO::CLOTH_NONE)
            continue;
        parts = em->getPartsPtr(no);
        emMat = em->getWMat2();
        mat = parts->getWMat2();
        cloth = parts->cloth;
        no = info->childNo[i];
        u32 childNo = no;
        if (childNo == CLOTH_INFO::CLOTH_NONE) {
            no = info->parentNo[i];
            if (no == CLOTH_INFO::CLOTH_NONE) {
                cloth->length = length;
                cloth->dir[0] = 0.0f;
                cloth->dir[1] = -length;
                cloth->dir[2] = 0.0f;
                cloth->dir[3] = 1.0f;
                cloth->axis[0] = 0.0f;
                cloth->axis[1] = -1.0f;
                cloth->axis[2] = 0.0f;
                cloth->axis[3] = 1.0f;
                sceVu0ApplyMatrix(cloth->pos, mat[0], cloth->dir);
            } else {
                VEC d;
                to = em->getPartsPtr(no);
                toCloth = to->cloth;
                cloth->length = toCloth->length;
                copyVec(cloth->dir, toCloth->dir);
                copyVec(cloth->axis, toCloth->axis);
                copyVec(cloth->pos, mat[3]);
                sceVu0ApplyMatrix(d, emMat[0], cloth->dir);
                capVu0AddVectorXYZ(cloth->pos, d, cloth->pos);
            }
        } else {
            to = em->getPartsPtr(no);
            f32 (*toMat)[4] = to->getWMat2();
            copyVec(cloth->pos, toMat[3]);
            cloth->length = capVu0LengthAB(mat[3], toMat[3]);
            capVu0SubVectorXYZ(cloth->dir, toMat[3], mat[3]);
            sceVu0Normalize(cloth->axis, cloth->dir);
        }
        cloth->speed[0] = 0.0f;
        cloth->speed[1] = 0.0f;
        cloth->speed[2] = 0.0f;
        cloth->speed[3] = 1.0f;
    }
    /* Half the distance to each neighbour; nothing uses it. */
    for (i = 0; i < info->num; i++) {
        u32 no = info->partsNo[i];
        if (no == CLOTH_INFO::CLOTH_NONE)
            continue;
        parts = em->getPartsPtr(no);
        cloth = parts->cloth;
        if (info->left) {
            no = info->left[i];
            if (no < CLOTH_INFO::CLOTH_NONE) {
                to = em->getPartsPtr(no);
                toCloth = to->cloth;
                cloth->nearLength[0] = capVu0LengthAB(cloth->pos, toCloth->pos) * 0.5f;
            }
        }
        if (info->right) {
            no = info->right[i];
            if (no < CLOTH_INFO::CLOTH_NONE) {
                to = em->getPartsPtr(no);
                toCloth = to->cloth;
                cloth->nearLength[1] = capVu0LengthAB(cloth->pos, toCloth->pos) * 0.5f;
            }
        }
        if (info->left2) {
            no = info->left2[i];
            if (no < CLOTH_INFO::CLOTH_NONE) {
                to = em->getPartsPtr(no);
                toCloth = to->cloth;
                cloth->nearLength[2] = capVu0LengthAB(cloth->pos, toCloth->pos) * 0.5f;
            }
        }
        if (info->right2) {
            no = info->right2[i];
            if (no < CLOTH_INFO::CLOTH_NONE) {
                to = em->getPartsPtr(no);
                toCloth = to->cloth;
                cloth->nearLength[3] = capVu0LengthAB(cloth->pos, toCloth->pos) * 0.5f;
            }
        }
    }
    info->windPower = 0.0f;
    info->windState = CLOTH_INFO::WIND_START;
}

void PenClothReset(cEnemy *em, CLOTH_INFO *info)
{
    u8 *no = info->partsNo;

    for (u32 i = 0; i < info->num; i++, no++) {
        cParts *parts = em->getPartsPtr(*no);
        PEN_CLOTH *cloth = parts->cloth;
        copyVec(cloth->oldPos, cloth->pos);
        copyVec(cloth->pos, parts->getWMat2()[3]);
        cloth->speed[1] -= info->gravity;
        capVu0AddVectorXYZ(cloth->pos, cloth->speed, cloth->pos);
        capVu0SubVectorXYZ(cloth->speed, cloth->oldPos, cloth->pos);
        sceVu0ScaleVector(cloth->speed, cloth->speed, info->resist);
    }
}

/* One frame of a piece of cloth: moves the ends of the joints, limits their angles, pushes them out of the body, and
   turns the joints towards their ends. noWind: 0 = the wind starts at full strength, otherwise at none; the callers pass
   the index of the piece, so that the first one moves differently from the others. */
void PenClothMove3(cEnemy *em, CLOTH_INFO *info, u32 noWind)
{
    static u32 counter = 0;
    static f32 windUp = 0.01f;
    static f32 windDown = 0.01f;
    static f32 windMax = 0.4f;
    static f32 windMin = 0.0f;
    VEC *base = (VEC *)SCRATCHPAD; /* the current position of each joint */
    MTX rot;
    VEC d;
    VEC dir;
    VEC dir2;
    u32 i;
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
    u8 *no;
    f32 length;
    f32 ang;
    f32 limit;

    counter = (counter + 1) & 7;
    parts = em->getPartsPtr(0); /* GUESS: not used; the game does not show what this call was for */
    cObj *parentObj = cObj::get_pParentObj(em);
    if (parentObj) {
        mat = parentObj->getWMat2();
        oldMat = parentObj->get_oldWMat();
    } else {
        mat = em->getWMat2();
        oldMat = em->get_oldWMat();
    }
    /* The movement of the model since the last frame, backwards: the cloth stays behind. */
    capVu0SubVectorXYZ(dir, oldMat[3], mat[3]);
    sceVu0ScaleVectorXYZ(dir, dir, info->moveRate);
    capVu0Sqrt(dir[0] * dir[0] + dir[2] * dir[2]); /* nothing uses the length */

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
        /* speed: the pull back against the movement of the last frame, see below, then gravity. */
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

    /* a joint that turns further than its limit goes back by four fifths of what is too much */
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

    /* pushes the joints out of the body, and pulls them back to the right distance */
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

    /* The matrices of the joints. A slip: without limitAng nothing has set base for a joint without a parent. */
    bool reset = false; /* GUESS: a switch that is always off; what it did is not in the game */
    no = info->partsNo;
    for (i = 0; i < info->num; i++, no++) {
        parts = em->getPartsPtr(*no);
        if (reset)
            sceVu0UnitMatrix(parts->getGMat2());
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

        /* from here on: the local matrix of the joint, without the scale of the model and of what it is attached to */
        MTX inverse;
        cParts *parent = parts->getParent();
        VEC scale = { 0.0f, 0.0f, 0.0f, 1.0f };
        if (cObj::get_pParentObj(em)) {
            if (!(((cEnemy *)cObj::get_pParentObj(em))->emflg & EMFLG_UMA)) {
                copyVec(scale, cObj::get_pParentObj(em)->scale);
            } else { /* a rider: the seat has 0.8 times the size of the horse (cEm35::PartsWorldCalcCore) */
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
            capVu0MulMatrix2(parts->getGMat2(), parts->getParent()->getGMat2(), parts->getLMat2());
        else
            copyMtx(mat, emMat);
        capVu0MulMatrix2(mat, emMat, parts->getGMat2());
        capVu0MulMatrix2(skinMat, parts->getGMat2(), bindMat);
    }
}

/* Pushes both ends of a joint out of the spheres in info->atari, by the same amount. A sphere is tested at the point of
   the line that is nearest to its centre. Returns 0 if it stopped early, 1 otherwise; the caller does not use it. */
int penClothAtCkParallel(f32 *pos, f32 *parentPos, cEnemy *em, CLOTH_INFO *info)
{
    VEC from;
    VEC to;
    VEC line;
    VEC dir;
    VEC push;
    VEC center;

    if (info->atari == NULL)
        return 0;
    copyVec(from, parentPos);
    copyVec(to, pos);
    capVu0SubVectorXYZ(line, to, from);
    line[0] = to[0] - from[0];
    line[1] = to[1] - from[1];
    line[2] = to[2] - from[2];
    if (line[0] == 0.0f && line[1] == 0.0f && line[2] == 0.0f)
        line[1] = 1.0f;
    sceVu0Normalize(dir, line);
    f32 lengthSq = line[0] * line[0] + line[1] * line[1] + line[2] * line[2];
    if (capVu0Sqrt(lengthSq) == 0.0f)
        return 0;
    u32 num = info->numAtari;
    CLOTH_ATARI *atari = info->atari;
    f32 inverse = 1.0f / lengthSq;
    while (num--) {
        f32 radiusSq = atari->radius * atari->radius;
        center[0] = atari->pos[0];
        center[1] = atari->pos[1];
        center[2] = atari->pos[2];
        center[3] = 1.0f;
        cParts *parts;
        if (atari->partsNo >= CLOTH_INFO::CLOTH_ATARI_PARENT) {
            cObj *parent = cObj::get_pParentObj(em);
            if (parent == NULL)
                return 0;
            parts = parent->getPartsPtr(atari->partsNo - CLOTH_INFO::CLOTH_ATARI_PARENT);
        } else {
            parts = em->getPartsPtr(atari->partsNo);
        }
        sceVu0ApplyMatrix(center, parts->getWMat2()[0], center);
        f32 x = center[0] - from[0];
        f32 dot = x * line[0];
        f32 y = center[1] - from[1];
        dot += y * line[1];
        f32 z = center[2] - from[2];
        dot += z * line[2];
        /* A slip: rate is a part of line, but it goes along dir, which has the length 1. */
        f32 rate = dot * inverse;
        push[0] = dir[0] * rate + from[0] - center[0];
        push[1] = dir[1] * rate + from[1] - center[1];
        push[2] = dir[2] * rate + from[2] - center[2];
        f32 dist = push[0] * push[0] + push[1] * push[1] + push[2] * push[2];
        if (dist >= radiusSq) {
            atari++;
            continue;
        }
        f32 x2 = center[0] - to[0];
        f32 y2 = center[1] - to[1];
        f32 z2 = center[2] - to[2];
        f32 fromSq = x * x;
        fromSq += y * y;
        fromSq += z * z;
        f32 toSq = x2 * x2;
        toSq += y2 * y2;
        toSq += z2 * z2;
        if (radiusSq < fromSq && radiusSq < toSq) {
            if (dot < 0.0f || dot >= lengthSq) {
                atari++;
                continue;
            }
        }
        dist = atari->radius - capVu0Sqrt(dist);
        if (push[0] == 0.0f && push[1] == 0.0f && push[2] == 0.0f)
            push[1] = 1.0f;
        atari++;
        sceVu0Normalize(push, push);
        push[0] *= dist;
        push[1] *= dist;
        push[2] *= dist;
        from[0] += push[0];
        from[1] += push[1];
        from[2] += push[2];
        to[0] += push[0];
        to[1] += push[1];
        to[2] += push[2];
    }
    copyVec(parentPos, from);
    copyVec(pos, to);
    return 1;
}
