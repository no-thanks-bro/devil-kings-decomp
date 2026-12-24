/* PrepareTrans__14cInstancePartsPA3_A3_fP6G_MATS, 612 bytes, 87.6%: the same instructions, other registers at 19 places, all in the loop.
   Stuck: the game has the index of boneMat in $a1, the number of the joint in $a2, the part in $a0; here $a0, $a1, $a2.
   The part comes first in the game, as if it had more uses.
   Excluded: 30 forms of the loop (variables at the top or inside, the walk along child written out, obj in a local, pointer
   to boneMat); permute.py (5 minutes) finds nothing. A local for parts->skinMat gives 91.6% with one addiu too many.
   Next idea: an inline function that copies the matrix of a part (cParts), in place of copyMtx(). */
/* Fills the matrices of the packet: those of the joints that the piece hangs on, and those of the model. */
void cInstanceParts::PrepareTrans(MTX *boneMat, G_MATS *mats)
{
    int num = originParts->getNumRefBone();
    for (int i = 0; i < num; i++) {
        cParts *parts = obj->getPartsPtr(originParts->refBoneNo[i]);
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
    p->d[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 128);
    p->d[1] = SCE_GS_ALPHA_1;
    p++;
    if (obj->IsClutChange())
        p = originParts->SetClutTag(p, GetClutNo());
    else
        p = originParts->SetClutTag(p, -1);
    p->w[3] = obj->GetAlpha();
}
