/* The heavy weapons of the large soldiers: poles, clubs and hammers, and the fire weapon of an EM_TYPE_FIRE. Their owner drops
   them while he is stunned. */
#include "cEmWep015.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmBase.h"

/* rno1 */
enum
{
    R1_MOVE = 0,
    R1_PIYO = 1
};

void cEmWep015::ofs_pos_set()
{
    atkPos[0][0] = 0.0f;
    atkPos[0][1] = 0.0f;
    atkPos[0][2] = 26.0f;
    atkPos[0][3] = 1.0f;
    atkRange = 3.0f;
    atkPosNum = 1;
    if (oyaPtr) {
        if (oyaPtr->emType == EM_TYPE_HAMMER) {
            atkPos[0][0] = 0.0f;
            atkPos[0][1] = 0.0f;
            atkPos[0][2] = 35.0f;
            atkRange = 25.0f;
        }
        if (oyaPtr->emType == EM_TYPE_TOSSHIN) {
            atkPos[0][0] = 0.0f;
            atkPos[0][1] = 0.0f;
            atkPos[0][2] = 4.0f;
            atkPos[0][3] = 1.0f;
            atkPosNum = 1;
            atkRange = 16.0f;
        }
    }
}

void cEmWep015::move()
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

void cEmWep015::emWepR0_move()
{
    switch (rno1) {
    case R1_MOVE:
        emWepR1_move();
        break;
    case R1_PIYO:
        emWepR1_piyo();
        break;
    }
}

/* Plays the motion with the same number as that of its owner. */
void cEmWep015::emWepR1_move()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* starts the motion of its owner, or the motion 0 if it has none with that number */
        if (oyaPtr)
            motNo = oyaPtr->motion.motion[MOTION_HALF_0].motionNo;
        else
            motNo = 0;
        if (!motion.isExistMotion(motionPtr, motNo))
            motNo = 0;
        motion.setMotion(motionPtr, motNo, NULL, 0, NULL, 0, 0.0f, 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: /* moves with its owner; when he starts another motion = 0, when he is dead = R0_DIE */
        if (oyaPtr) {
            if (oyaPtr->get_motStopTimer() == 0) {
                motion.moveMotion();
                motion.getNullMove(move, turn, false);
                motion.addNullMove(move, turn);
            }
        } else {
            motion.moveMotion();
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
        }
        if (oyaPtr) {
            if (oyaPtr->isEmDie())
                setRno01(R0_DIE, 0);
            else if (motNo != oyaPtr->motion.motion[MOTION_HALF_0].motionNo)
                rno2--;
        }
        break;
    case 2: /* never reached */
        if (oyaPtr) {
            if (oyaPtr->get_motStopTimer() == 0) {
                motion.moveMotion();
                motion.getNullMove(move, turn, false);
                motion.addNullMove(move, turn);
            }
        } else {
            motion.moveMotion();
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
        }
        break;
    }
}

/* The owner is stunned and has dropped the weapon; as soon as he recovers, it is in his hand again. */
void cEmWep015::emWepR1_piyo()
{
    VEC move;
    VEC turn;
    f32 y;

    f32 (*mat)[4] = getWMat2();

    switch (rno2) {
    case 0: /* leaves the hand */
        copyVec(pos, mat[3]);
        if (oyaPtr)
            copyVec(ang, oyaPtr->ang);
        fallSpeed = -0.1f;
        detachParent();
        motion.setMotion(motionPtr, MOT_NO_DIE, NULL, 0, NULL, 0, 0.0f, 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: /* falls until it hits the ground */
        if (oyaPtr) {
            if (oyaPtr->get_motStopTimer() == 0) {
                motion.moveMotion();
                motion.getNullMove(move, turn, false);
                motion.addNullMove(move, turn);
            }
        } else {
            motion.moveMotion();
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
        }
        pos[1] -= fallSpeed;
        fallSpeed += 4.9f / 60.0f;
        y = GetPosY(pos, ATARI_GROUND);
        if (pos[1] < y) {
            pos[1] = y;
            move[0] = 0.0f;
            move[1] = 0.0f;
            move[2] = 26.0f;
            move[3] = 1.0f;
            sceVu0ApplyMatrix(move, getPartsPtr(PARTS_ROOT)->getWMat2()[0], move);
            effect_sys.emi_set(EFF_COM_BOUND, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            rno2++;
        }
        break;
    case 2: /* lies on the ground */
        break;
    }
    if (oyaPtr && !(oyaPtr->emBaseFlgDm & cEmBase::DMFLG_PIYO)) {
        setRno01(R0_MOVE, R1_MOVE);
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        if (oyaPtr->defMotFlg & _Motion::FLAG_MIRROR) {
            attachParent(oyaPtr, PARTS_HAND_L);
            defMotFlg |= _Motion::FLAG_MIRROR;
        } else {
            attachParent(oyaPtr, PARTS_HAND_R);
        }
    }
}

/* The owner is dead: the weapon falls down. */
void cEmWep015::emWepR0_die()
{
    VEC move;
    VEC turn;
    VEC effPos;
    VEC effEnd;
    u32 attr;
    f32 y;

    f32 (*mat)[4] = getWMat2();

    switch (rno2) {
    case 0: /* leaves the hand */
        copyVec(pos, mat[3]);
        if (oyaPtr)
            copyVec(ang, oyaPtr->ang);
        fallSpeed = -0.1f;
        detachParent();
        motion.setMotion(motionPtr, MOT_NO_DIE, NULL, 0, NULL, 0, 0.0f, 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: /* falls until it hits the ground */
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        pos[1] -= fallSpeed;
        fallSpeed += 4.9f / 60.0f;
        y = GetPosY(pos, ATARI_GROUND);
        if (pos[1] < y) {
            pos[1] = y;
            effPos[0] = 0.0f;
            effPos[1] = 0.0f;
            effPos[2] = 26.0f;
            effPos[3] = 1.0f;
            sceVu0ApplyMatrix(effPos, getPartsPtr(PARTS_ROOT)->getWMat2()[0], effPos);
            copyVec(effEnd, effPos);
            effPos[1] += 20.0f;
            effEnd[1] -= 20.0f;
            effPos[1] = GetPosYStEdAttr(effPos, effEnd, ATARI_GROUND, attr);
            effect_sys.emi_set(EFF_COM_BOUND, effPos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            CamWork.Start_Shake_Camera();
            rno2++;
        }
        break;
    case 2: /* lies on the ground */
        break;
    }
}
