/* One piece of a model as it is drawn: fills in the matrices of the model that uses it. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cInstanceParts.h"
#include "cOriginParts.h"

s8 clutOffset[16] = { 0, 2, 4, 6, 1, 3, 5, 7, 8, 10, 12, 14, 9, 11, 13, 15 };

cInstanceParts::cInstanceParts()
{
    Init();
}

void cInstanceParts::Init()
{
    obj = NULL;
    originParts = NULL;
}

int cInstanceParts::GetClutNo()
{
    return clutOffset[obj->GetClutNo()];
}

/* Fills the matrices of the packet: those of the joints that the piece is attached to, and those of the model; then
   the registers for the blending and the palette. */
void cInstanceParts::PrepareTrans(MTX *boneMat, G_MATS *mats)
{
    int num = originParts->getNumRefBone();
    cParts *parts = NULL;
    for (int i = 0; i < num; i++) {
        parts = obj->getPartsPtr(originParts->refBoneNo[i]);
        copyMtx(boneMat[i], parts->skinMat);
    }
    copyMtx(mats->worldScreen, *obj->worldScreenMat);
    copyMtx(mats->lightDir, *obj->lightDirMat);
    copyMtx(mats->lightColor, *obj->lightColorMat);
    copyMtx(mats->worldClip, *obj->worldClipMat);

    QWORD *p = mats->reg;
    p->d[0] = SCE_GIF_SET_TAG(3, 0, 0, 0, 0, 1);
    p->w[2] = SCE_GIF_REG_AD;
    p->w[3] = 0;
    p++;
    p->d[0] = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 128);
    p->d[1] = SCE_GS_ALPHA_1;
    p++;
    if (obj->IsClutChange())
        p = originParts->SetClutTag(p, GetClutNo());
    else
        p = originParts->SetClutTag(p, -1);
    p->w[3] = obj->GetAlpha();
}
