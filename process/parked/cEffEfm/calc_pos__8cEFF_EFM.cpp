/* cEFF_EFM::calc_pos(), 203 instructions: MATCHES as it stands with addScalarXYZ() of vu0.h (adds one number to x, y, z of a
   vector: lqc2; mfc1; qmtc2; vaddx.x, .y, .z; vmove.w; sqc2), the helper that calc_pos() of cEFF_ESP needs too. Put it in, with
   #include "vu0.h", as soon as that header is on main. */
/* Moves the model and turns it; while it goes with its parent, startPos and size are its place and direction there. */
void cEFF_EFM::calc_pos()
{
    VEC angle;

    sceVu0MulVector(spd, spd, data->spdMul);
    if (fallWait == 0)
        fallSpd += data->gravity;
    else
        fallWait--;
    pos[1] += fallSpd;

    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT))
        copyVec(angle, size);
    else
        copyVec(angle, ang);
    switch (turnAxis) {
        case 4:
            addScalarXYZ(angle, angle, rotSpd);
            angle[0] = Adjust_theta(angle[0]);
            angle[1] = Adjust_theta(angle[1]);
            angle[2] = Adjust_theta(angle[2]);
            break;
        case 1:
            angle[0] += rotSpd;
            angle[0] = Adjust_theta(angle[0]);
            break;
        case 2:
            angle[1] += rotSpd;
            angle[1] = Adjust_theta(angle[1]);
            break;
        case 3:
            angle[2] += rotSpd;
            angle[2] = Adjust_theta(angle[2]);
            break;
    }
    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT))
        copyVec(size, angle);
    else
        copyVec(ang, angle);

    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        capVu0AddVectorXYZ(startPos, startPos, spd);
        startPos[3] = 1.0f;
        if (followTime != FOLLOW_ALWAYS)
            followTime--;
        if (followTime == 0) {
            capVu0ApplyMatrixXYZ(spd, parentMat[Sys.bufferNo], spd);
            spd[3] = 1.0f;
            size[0] = Adjust_theta(ang[0] + ang[0]);
            size[1] = Adjust_theta(ang[1] + ang[1]);
            size[2] = Adjust_theta(ang[2] + ang[2]);
            copyVec(ang, size);
            model->detachParent();
        }
        sceVu0ApplyMatrix(pos, parentMat[Sys.bufferNo][0], startPos);
    } else {
        capVu0AddVectorXYZ(pos, pos, spd);
        pos[3] = 1.0f;
    }

    if (followTime != 0 && (coreFlg & EFF_CORE_PARENT)) {
        copyVec(model->pos, startPos);
        copyVec(model->ang, size);
    } else {
        copyVec(model->pos, pos);
        copyVec(model->ang, ang);
    }
    model->PartsWorldCalc();
}
