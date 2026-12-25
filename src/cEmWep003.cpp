#include "cEmWep003.h"
#include "cEmCtrl.h"
#include "cEffSys.h"
#include "cEmBase.h"

/* The motions: one for each thing that its enemy does */
enum
{
    MOT_WAIT = 0,
    MOT_B_ATK01 = 1,
    MOT_S_ATK01 = 2,
    MOT_MOVE = 3
};

void cEmWep003::move()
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

/* The rock in the hand of an EM_TYPE_IWA: it moves with his motions. */
void cEmWep003::emWepR0_move()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* he stands */
        motion.setMotion(motionPtr, MOT_WAIT, NULL, 0, NULL, MOT_WAIT, 0.0f, 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer() == 0)
            motion.moveMotion();
        if (oyaPtr->rno1 == cEmBase::R1_MOVE)
            rno2 = 6;
        if (oyaPtr->rno1 == cEmBase::R1_B_ATK01)
            rno2++;
        break;
    case 2: /* he throws */
        motion.setMotion(motionPtr, MOT_B_ATK01, NULL, 0, NULL, MOT_B_ATK01, 0.0f, 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        setMotionSpeed(this, 1.5f);
        rno2++;
        /* fall through */
    case 3:
        if (get_motStopTimer() == 0)
            motion.moveMotion();
        if (oyaPtr->rno1 == cEmBase::R1_S_ATK01)
            rno2++;
        break;
    case 4: /* he takes the next rock */
        motion.setMotion(motionPtr, MOT_S_ATK01, NULL, 0, NULL, MOT_S_ATK01, 0.0f, 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        setMotionSpeed(this, 1.5f);
        rno2++;
        /* fall through */
    case 5:
        if (get_motStopTimer() == 0)
            motion.moveMotion();
        if (oyaPtr->rno1 == cEmBase::R1_WAIT00)
            rno2 = 0;
        break;
    case 6: /* he turns */
        motion.setMotion(motionPtr, MOT_MOVE, NULL, 0, NULL, MOT_MOVE, 0.0f, 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 7:
        if (get_motStopTimer() == 0)
            motion.moveMotion();
        if (oyaPtr->rno1 == cEmBase::R1_WAIT00)
            rno2 = 0;
        break;
    }
    motion.getNullMove(move, turn, false);
    motion.addNullMove(move, turn);
    if (oyaPtr && oyaPtr->isEmDie())
        setRno01(R0_DIE, 0);
}

void cEmWep003::emWepR0_die()
{
    MTX mat;
    VEC effPos;

    if (rno2 == 0) {
        if (isShow() == 1) {
            Hide();
            copyMtx(mat, oyaPtr->getPartsPtr(PARTS_HAND_R)->getWMat2());
            copyVec(effPos, mat[3]);
            effect_sys.emi_set(EFF_COM_IWA_BROKEN, effPos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        rno2++;
    }
}
