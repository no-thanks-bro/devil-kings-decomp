/* The large shield of an EM_TYPE_SHIELD (cEm16). */
#include "cEmWep011.h"
#include "cEmCtrl.h"
#include "cEmBase.h"

void cEmWep011::move()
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

/* Moves with the soldier until the shield breaks, which makes him an EM_TYPE_SPEAR. */
void cEmWep011::emWepR0_move()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, 0, NULL, 0, NULL, 0, 0.0f, 30.0f, defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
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
        if (oyaPtr && (oyaPtr->emType & 1))
            setRno01(R0_DIE, 0);
        break;
    }
}

void cEmWep011::emWepR0_die()
{
    detachParent();
    Hide();
}
