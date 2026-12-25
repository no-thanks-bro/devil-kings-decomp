#include "cEmWep000.h"
#include "cEmCtrl.h"
#include "cEmBase.h"

void cEmWep000::move()
{
    switch (rno0) {
    case R0_INIT:
        r0_init();
        break;
    case R0_MOVE:
        emWepR0_move();
        break;
    case R0_DIE:
        emWepR0_die();
        break;
    }
}

/* It plays the same motion as its enemy. */
void cEmWep000::emWepR0_move()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* begins the motion of its enemy, or the motion 0 where it has none for it */
        if (oyaPtr)
            motNo = oyaPtr->motion.motion[MOTION_HALF_0].motionNo;
        else
            motNo = 0;
        if (oyaPtr->emType == EM_TYPE_KIBA)
            motNo = 0;
        if (!motion.isExistMotion(motionPtr, motNo))
            motNo = 0;
        motion.setMotion(motionPtr, motNo, NULL, 0, NULL, 0, 0.0f, 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: /* moves with him; he begins another motion = 0, he is dead = R0_DIE or 2 */
        if (oyaPtr) {
            if (oyaPtr->get_motStopTimer() == 0) {
                if (motion.moveMotion()) {
                    if (getId() == EM_ID_WEP005)
                        copyVec(pos, startMat[3]);
                }
                motion.getNullMove(move, turn, false);
                motion.addNullMove(move, turn);
            }
        } else {
            if (motion.moveMotion()) {
                if (getId() == EM_ID_WEP005)
                    copyVec(pos, startMat[3]);
            }
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
        }
        if (oyaPtr) {
            if (oyaPtr->isEmDie()) {
                if (oyaPtr->getEmType() != EM_TYPE_YUMI && oyaPtr->getEmType() != EM_TYPE_YUMI_RENSYA &&
                    oyaPtr->getEmType() != EM_TYPE_HORN && (GameRnd() & 4))
                    setRno01(R0_DIE, 0);
                else
                    rno2++;
            } else if (motNo != oyaPtr->motion.motion[MOTION_HALF_0].motionNo) {
                rno2--;
            }
        }
        break;
    case 2: /* he is dead: stays in his hand */
        if (oyaPtr) {
            if (oyaPtr->get_motStopTimer() == 0) {
                motion.moveMotion();
                motion.getNullMove(move, turn, false);
                motion.addNullMove(move, turn);
            }
        } else {
            motion.moveMotion();
        }
        break;
    }
}

/* Its enemy is dead: it flies up out of his hand and falls down. */
void cEmWep000::emWepR0_die()
{
    VEC move;
    VEC turn;

    f32 (*mat)[4] = getWMat2();

    switch (rno2) {
    case 0:
        copyVec(pos, mat[3]);
        if (oyaPtr)
            copyVec(ang, oyaPtr->ang);
        fallSpeed = -2.0f;
        detachParent();
        motion.setMotion(motionPtr, MOT_NO_DIE, NULL, 0, NULL, 0, 0.0f, 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        pos[1] -= fallSpeed;
        fallSpeed += 4.9f / 60.0f;
        break;
    }
}
