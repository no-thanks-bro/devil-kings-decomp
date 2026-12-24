#include "cEffCom.h"
#include "cEffSys.h"
#include "caplib.h"
#include "global.h"
#include "main.h"
#include "include_asm.h"

#define LIFE_MAX 999

/* Counts dieTime down; at its end the effect ends too. */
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

/* What all kinds of effects take from their data. */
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

INCLUDE_ASM(eff_common_member_set__8cEFF_COMUiUcP4cObjUsUsPfPA3_A3_fT6Uc);

void cEFF_COM::eff_rotMatrix(MTX &out, MTX &m, VEC &angle)
{
    sceVu0RotMatrixX(out, m, angle[0]);
    sceVu0RotMatrixY(out, m, angle[1]);
    sceVu0RotMatrixZ(out, m, angle[2]);
}

/* The matrix for the picture that is made now. */
MTX *cEFF_COM::getMyMat()
{
    return &mat[Sys.bufferNo];
}

/* The first one, for an effect that has only one. */
MTX *cEFF_COM::getMyMatUniq()
{
    return &mat[0];
}

/* The matrix of the last picture. */
MTX *cEFF_COM::getMyMatOld()
{
    return &mat[Sys.bufferNo ^ 1];
}

f32 *cEFF_COM::getMyMatOldPos()
{
    return mat[Sys.bufferNo ^ 1][3];
}
