/* A single model of the scenery. */
#include "cScrSetMdl.h"
#include "AtariCtrl.h"
#include "cCamera.h"
#include "cScrSet.h"
#include "cScroll.h"
#include "cWorldLight.h"
#include "caplib.h"

/* The matrices of the model and its joints, first for this frame, then from the joint matrices of the previous one (old). A joint without a
   parent is the model itself. skinMat comes from the second pass. */
void cScrSetMdl::PartsWorldCalcCore()
{
    MTX scaleMat;
    f32 (*mat)[4];
    cParts *parts;
    int i;

    parts = child;
    mat = getWMat2();
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, ang[0]);
    sceVu0RotMatrixY(mat, mat, ang[1]);
    sceVu0RotMatrixZ(mat, mat, ang[2]);
    capVu0AddVectorXYZ(mat[3], mat[3], pos);
    sceVu0UnitMatrix(scaleMat);
    scaleMat[0][0] = scale[0];
    scaleMat[1][1] = scale[1];
    scaleMat[2][2] = scale[2];
    capVu0MulMatrix2(mat, mat, scaleMat);
    if (parentFlag & PARENT_ATTACHED)
        capVu0MulMatrix2(mat, parentObj->getPartsPtr(parentPartsNo)->getWMat2(), mat);
    for (i = 0; i < numParts; i++) {
        if (parts->parent) {
            capVu0MulMatrix2(parts->modelMat, parts->parent->modelMat, parts->getLMat2());
        } else {
            copyMtx(parts->getWMat2(), mat);
        }
        capVu0MulMatrix2(parts->getWMat2(), mat, parts->modelMat);
        parts = parts->child;
    }

    parts = child;
    mat = get_oldWMat();
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, ang[0]);
    sceVu0RotMatrixY(mat, mat, ang[1]);
    sceVu0RotMatrixZ(mat, mat, ang[2]);
    capVu0AddVectorXYZ(mat[3], mat[3], pos);
    sceVu0UnitMatrix(scaleMat);
    scaleMat[0][0] = scale[0];
    scaleMat[1][1] = scale[1];
    scaleMat[2][2] = scale[2];
    capVu0MulMatrix2(mat, mat, scaleMat);
    if (parentFlag & PARENT_ATTACHED)
        capVu0MulMatrix2(mat, parentObj->getPartsPtr(parentPartsNo)->get_oldWMat(), mat);
    for (i = 0; i < numParts; i++) {
        if (parts->parent) {
            capVu0MulMatrix2(parts->modelMat, parts->parent->modelMat, parts->get_oldLMat());
        } else {
            copyMtx(parts->get_oldWMat(), mat);
        }
        capVu0MulMatrix2(parts->get_oldWMat(), mat, parts->modelMat);
        capVu0MulMatrix2(parts->skinMat, parts->modelMat, parts->bindMat);
        parts = parts->child;
    }
}

int cScrSetMdl::CheckClipViewVolume(f32 *center, f32 radius)
{
    return CamWork.CheckViewVolumeXZ(center, radius, g_rScr->clipDist, 10.0f);
}

int cScrSetMdlST::CheckClipViewVolume(f32 *center, f32 radius)
{
    return CamWork.CheckViewVolumeXZ(center, radius, g_rScr->clipDistST, 30.0f);
}

void cScrSetMdlST::CalcOtZ()
{
    otZ = OTZ_ST;
}

void cScrSetMdlST::CalcUvScroll()
{
    scrollU += speedU;
    scrollV += speedV;
    if (speedU >= 0.0f) {
        if (scrollU >= 1.0f)
            scrollU = 0.0f;
    } else {
        if (scrollU <= -1.0f)
            scrollU = 0.0f;
    }
    if (speedV >= 0.0f) {
        if (scrollV >= 1.0f)
            scrollV = 0.0f;
    } else {
        if (scrollV <= -1.0f)
            scrollV = 0.0f;
    }
}

void cScrSetMdlST::scrMdlTagSetMdl(cScrSet *set, cScrSetMdl *mdl, int no, f32 u, f32 v)
{
    set->scrMdlTagSetMdlST(mdl, 0, attr, scrollU, scrollV);
}

void cScrSetMdlST::scrMdlTagSetMdlTest(cScrSet *set, cScrSetMdl *mdl, int no, f32 u, f32 v)
{
    set->scrMdlTagSetMdlSTTest(mdl, 0, attr, scrollU, scrollV);
}

void cScrSetMdlWait::CalcWorldLight()
{
    VEC ambient = { 1.0f, 1.0f, 1.0f, 1.0f };
    f32 (*mat)[4] = getWMat2();

    WorldLight.LightMatSetPL(*lightDirMat, *lightColorMat, mat, pos, ambient, cWorldLight::CHR_MODEL);
}
