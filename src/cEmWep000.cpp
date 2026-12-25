/* The swords, spears, bows, guns, horns and ninja blades of the soldiers and generals. */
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

/* Plays the motion with the same number as that of its owner. */
void cEmWep000::emWepR0_move()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* starts the motion of its owner, or the motion 0 if it has none with that number or the owner is a horseman */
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
    case 1: /* moves with its owner; when he starts another motion = 0, when he is dead = R0_DIE or 2 */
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
    case 2: /* the owner is dead: stays in his hand */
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

/* The owner is dead: the weapon flies up out of his hand and falls down. */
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
