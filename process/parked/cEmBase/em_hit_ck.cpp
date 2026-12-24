/* 94 %, 141 of 142, all but one place: the game branches for `emType == 26 ? 3 : 2` (bne; b; li 3; li 2), ours makes movz. Excluded: ?:, if / else, switch, inline with two returns. Next idea: a switch with two bodies that both test rno1. */
/* The step of r0_move() in which this kind of enemy walks. */
static inline int getMoveRno(u8 emType)
{
    if (emType == EM_TYPE_26)
        return cEmBase::R1_MOVE2;
    return cEmBase::R1_MOVE;
}

void cEmBase::em_hit_ck()
{
    u32 flgOld = emBaseFlg;

    emBaseFlg &= ~EMBASEFLG_WALL_HIT;
    if (wallTurnWait > 0)
        wallTurnWait--;
    if (scrSetTime < 0) {
        scrSetTime++;
    } else {
        scrSetTime--;
        if (scrSetTime > 0 && !(flgOld & EMBASEFLG_WALL_HIT))
            return;
    }
    if (scrSetTime == 0)
        scrSetTime = scrSetTimeMax - 1;
    emBaseFlg |= EMBASEFLG_YARARE;
    u32 kind = 0x1000;
    if (wallKind == 0)
        kind = 0x2000;
    VEC start;
    VEC end;
    VEC ofs;
    VEC dir;
    VEC move;
    copyVec(start, oldPos);
    sceVu0SubVector(move, pos, oldPos);
    ofs[1] = 0.0f;
    f32 height = 10.0f;
    capVu0NormalizeW(dir, move);
    capVu0ScaleVector(ofs, dir, 15.0f);
    capVu0AddVectorXYZ(end, pos, ofs);
    capVu0SubVectorXYZ(start, start, dir);
    start[1] = oldPos[1] + height;
    end[1] = pos[1] + height;
    if (end[1] < start[1])
        end[1] = start[1];
    if (cAD.HitCheckPointerSaveBool(start, end, kind, 0, &hitPoly[1])) {
        if (wallTurnWait == 0 && wallHitTime > 30) {
            if (rno1 == getMoveRno(emType)) {
                ang[1] = Adjust_theta(ang[1] + PI);
                wallTurnWait = 180;
            }
        }
        emBaseFlg |= EMBASEFLG_WALL_HIT;
        if (wallHitTime < 30000)
            wallHitTime++;
        copyVec(pos, oldPos);
    } else {
        wallHitTime = 0;
    }
}
