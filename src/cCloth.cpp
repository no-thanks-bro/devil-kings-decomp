#include "cEnemy.h"
#include "cCloth.h"
#include "caplib.h"
#include "eeregs.h"
#include "libc.h"
#include "sub.h"
#include "include_asm.h"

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

INCLUDE_ASM(PenClothMove3__FP6cEnemyP10CLOTH_INFOUi);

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
