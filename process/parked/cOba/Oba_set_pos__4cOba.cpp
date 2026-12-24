/* 96.92%, 130 instructions against 129. The first arm (em is not the player) must share its last sq with the second one
   (b; lq in the slot), ours has its own sq and jumps to the end at once; and a lui $a1 comes one place later in the game.
   Excluded: the number of the picture in or out of the arms, copyMtx or four rows, the zero through SPR_MAT. Next: something
   between the end of the inner if and the jump over the outer else. */
/* A row of the matrix of the last frame. */
inline f32 *lastRow(MTX *mat, int row, u32 bufferNo)
{
    if (bufferNo == 0)
        return mat[1][row];
    return mat[0][row];
}

/* The joints of the player are already in their new place, those of the others still in the old one. */
void cOba::Oba_set_pos()
{
    f32 (*mat)[4] = SPR_MAT;

    for (OBA_SUB *p = sub; p; p = p->next) {
        copyVec(p->oldPos, p->pos);
        if (p->mat) {
            if (em != PlCtrl.get_pPl()) {
                copyVec(p->pos, p->mat[Sys.bufferNo][3]);
                u32 no = Sys.bufferNo;
                copyMtx(mat, p->mat[no]);
            } else {
                copyVec(p->pos, lastRow(p->mat, 3, Sys.bufferNo));
                u32 no = Sys.bufferNo;
                copyVec(mat[0], lastRow(p->mat, 0, no));
                copyVec(mat[1], lastRow(p->mat, 1, no));
                copyVec(mat[2], lastRow(p->mat, 2, no));
                copyVec(mat[3], lastRow(p->mat, 3, no));
            }
        } else {
            sceVu0UnitMatrix(SPR_MAT);
            copyVec(p->pos, emPos);
            sceVu0RotMatrixX(SPR_MAT, SPR_MAT, emAng[0]);
            sceVu0RotMatrixY(SPR_MAT, SPR_MAT, emAng[1]);
            sceVu0RotMatrixZ(SPR_MAT, SPR_MAT, emAng[2]);
        }
        *(u128 *)mat[3] = 0;
        capVu0ApplyMatrixXYZ(SPR_VEC, SPR_MAT, p->ofs);
        capVu0AddVectorXYZ(p->pos, SPR_VEC, p->pos);
        p->pos[3] = 1.0f;
    }
}
