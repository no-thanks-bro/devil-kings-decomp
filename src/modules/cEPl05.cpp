/* Shingen (cPl05), played by the AI. */
#include "cObj.h"
#include "cEPl05.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cScroll.h"
#include "main.h"
#include "sub_draw.h"

cEPl05::cEPl05()
{
}

cEPl05::~cEPl05()
{
}

void cEPl05::sub_move()
{
    eplSubMove();
}

void cEPl05::EmPl_Only_Initialize()
{
}

int cEPl05::cPl05_Keyck_ryuha0_0()
{
    return 1;
}

int cEPl05::cPl05_Keyck_ryuha0_1()
{
    return 0;
}

int cEPl05::cPl05_Keyck_ryuha0_2()
{
    VEC move = {0.0f, 0.0f, 0.4f, 1.0f};
    MTX mat;
    f32 dir = Muki_plus_y(pos, movePos, ang[1], 15.0f * (PI / 180.0f));

    sceVu0RotMatrixY(mat, unitMat, dir);
    sceVu0ApplyMatrix(move, mat[0], move);
    pushMove[0] += move[0];
    pushMove[2] += move[2];
    return 1;
}

int cEPl05::cPl05_Keyck_ryuha1_0()
{
    return 0;
}

int cEPl05::cPl05_Keyck_ryuha3_0()
{
    return 0;
}

void cEPl05::pl_kaihi_move()
{
}

void cEPl05::r1_guarding_end_ck()
{
}
