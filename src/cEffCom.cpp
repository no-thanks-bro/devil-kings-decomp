/* What all kinds of effects have in common: the settings from their data, the matrices, the lifetime. */
#include "cObj.h"
#include "cEffCom.h"
#include "cEffSys.h"
#include "caplib.h"
#include "global.h"
#include "main.h"
#include "vu0.h"

#define LIFE_MAX 999

/* If dieTime is set (not -1), counts it down; at 0 the effect ends, even if its life is not over. */
void cEFF_COM::dieCk()
{
    if (dieTime >= 0) {
        if (dieTime == 0)
            beFlg |= EFF_BE_DIE;
        dieTime--;
    }
}

void cEFF_COM::eff_def_init()
{
    rno0 = 0;
    rno1 = 0;
    rno2 = 0;
    rno3 = 0;
    count = 0;
    beFlg = 0;
    fallSpd = 0.0f;
    tagReady = 0;
}

/* The settings that all kinds of effects take from their data. */
void cEFF_COM::eff_param_set(EMI_DATA *data)
{
    copyVec(spd, data->spd);
    copyVec(size, data->size);
    copyVec(pos, data->pos);
    pos[0] += data->posRandX * Rand_set_sp1_1();
    pos[1] += data->posRandY * Rand_set_sp1_1();
    pos[2] += data->posRandZ * Rand_set_sp1_1();
    copyVec(colorMul, data->colorMul);
    colorMul[3] -= Rand_set_sp0_1() * data->alphaMulRand;
    colorMul[3] = colorMul[3] < 0.001f ? 0.001f : (colorMul[3] > 1.0f ? 1.0f : colorMul[3]);
    color[0] = data->r;
    color[1] = data->g;
    color[2] = data->b;
    color[3] = data->a;
    life = data->life;
    if (data->lifeRand != 0) {
        life += (int)GameRnd() % data->lifeRand;
        life = life < 0 ? 0 : (life > LIFE_MAX ? LIFE_MAX : life);
    }
    if (data->fallWait > 0xFF)
        fallWait = 0xFF;
    else
        fallWait = data->fallWait;
}

void cEFF_COM::eff_common_member_set(u32 anmNo, u8 subGroup, cObj *obj, u16 coreFlg, u16 kind, f32 *effPos, MTX *mat, f32 *effAng, u8 group)
{
    MTX m;

    this->group = group;
    this->anmNo = anmNo;
    this->subGroup = subGroup;
    this->obj = obj;
    beFlg = EFF_BE_USE | EFF_BE_DISP | EFF_BE_ANM;
    this->kind = kind;
    this->coreFlg = coreFlg;
    if ((coreFlg & EFF_CORE_NO_ANG) || effAng == NULL) {
        setUnitVector(ang);
    } else {
        copyVec(ang, effAng);
        this->coreFlg |= EFF_CORE_ANG;
    }
    if (effPos == NULL)
        setUnitVector(pos);
    else
        copyVec(pos, effPos);
    copyVec(startPos, pos);
    parentMat = mat;
    sceVu0UnitMatrix(m);
    sceVu0TransMatrix(*getMyMat(), m, pos);
    sceVu0TransMatrix(*getMyMatOld(), m, pos);
    if (mat)
        this->coreFlg |= EFF_CORE_PARENT;
    else
        this->coreFlg &= ~EFF_CORE_PARENT;
    dieTime = -1;
}

void cEFF_COM::eff_rotMatrix(MTX &out, MTX &m, VEC &angle)
{
    sceVu0RotMatrixX(out, m, angle[0]);
    sceVu0RotMatrixY(out, m, angle[1]);
    sceVu0RotMatrixZ(out, m, angle[2]);
}

/* The matrix for the current frame. */
MTX *cEFF_COM::getMyMat()
{
    return &mat[Sys.bufferNo];
}

/* The first matrix, for an effect that has only one. */
MTX *cEFF_COM::getMyMatUniq()
{
    return &mat[0];
}

/* The matrix of the previous frame. */
MTX *cEFF_COM::getMyMatOld()
{
    return &mat[Sys.bufferNo ^ 1];
}

f32 *cEFF_COM::getMyMatOldPos()
{
    return mat[Sys.bufferNo ^ 1][3];
}
