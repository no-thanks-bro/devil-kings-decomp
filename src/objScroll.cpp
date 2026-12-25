/* A cell of the ground. */
#include "objScroll.h"
#include "global.h"

cObjScroll::cObjScroll() : initialized(0), substance(1)
{
    scrollParts.clear();
    numScrollPartsTag = 0;
    for (int i = 0; i < SCROLL_PARTS_TAG_MAX; i++)
        scrollPartsTag[i] = NULL;
}

cObjScroll::~cObjScroll()
{
}

void cObjScroll::Initialize()
{
    f32 (*mat)[4];

    initialized = 1;
    mat = get_oldWMat();
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, ang[0]);
    sceVu0RotMatrixY(mat, mat, ang[1]);
    sceVu0RotMatrixZ(mat, mat, ang[2]);
    copyVec(mat[3], pos);
    mat = getWMat2();
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, ang[0]);
    sceVu0RotMatrixY(mat, mat, ang[1]);
    sceVu0RotMatrixZ(mat, mat, ang[2]);
    copyVec(mat[3], pos);
    setObjId(OBJ_ID_SCROLL);
    state = OBJ_ACTIVE | OBJ_SIGNAL | OBJ_SHOW;
}

void cObjScroll::Main()
{
}

void cObjScroll::Release()
{
    state &= ~OBJ_ACTIVE;
    numScrollPartsTag = 0;
    scrollParts.clear();
    for (int i = 0; i < SCROLL_PARTS_TAG_MAX; i++)
        scrollPartsTag[i] = NULL;
}

int cObjScroll::isClip() const
{
    if (!(state & OBJ_SHOW))
        return 1;
    return Flg_ck(Sys.debugFlag, DBG_SCROLL_OFF);
}
