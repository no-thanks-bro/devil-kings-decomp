/* PrepareTrans__14cInstancePartsPA3_A3_fP6G_MATS, 612 bytes, 87.6%: the same instructions, other registers at 19 places, all in the loop.
   Stuck in the last block of the loop: its values get $v0 $v0 $v1 $v0 for the four rows, $a0 for the address boneMat[i] and $a1 for the test of the loop;
   the game has $v1 $v0 $v1 $v0, $a1 and $a2, and $a0 for the part. The part and the number of the joint live over several blocks and get what is left,
   so it is the order inside of this block that is wrong: as if one more value lived in it that leaves no code.
   Excluded: 30 forms of the loop; 300 forms of the copy (macro, inline functions with every kind of parameter, getters of the matrix, structs, memcpy, volatile),
   260 with pointers that are counted up, 1,900 with locals in every order: only three results. boneMat[i] worked out before getPartsPtr() gives $v1 $v0 $v1 $v0,
   but then the addition stands at the top of the loop. permute.py --odd (18,800 forms) finds nothing.
   The game has $v1 $v0 $v1 $v0 and the part in $a0, given out in front of the address: as if the part were a value of the last block only, a copy that vanished late.
   `f32 (*mat)[4] = getPartsPtr(..)->skinMat;` comes to 91.6%, with one addiu too many (skinMat is added to the pointer). lreg.py says nothing here: no saved register is wrong.
   Next idea: a branch behind getPartsPtr() that vanished, as in PenClothMove3 of cCloth. */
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
