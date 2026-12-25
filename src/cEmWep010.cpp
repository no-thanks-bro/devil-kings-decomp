/* The bomb of an EM_TYPE_BOMB (cEm17), with a burning fuse. */
#include "cEmWep010.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "cEm17.h"
#include "global.h"
#include "sub.h"

/* The colours */
enum
{
    CLUT_NORMAL = 0,
    CLUT_BLINK = 1
};

void cEmWep010::move()
{
    switch (rno0) {
    case R0_INIT:
        r0_init();
        initialize_wep10();
        break;
    case R0_MOVE:
        emWepR0_move();
        break;
    case R0_DIE:
        emWepR0_die();
        break;
    }
}

void cEmWep010::initialize_wep10()
{
    owner = (cEm17 *)oyaPtr;
    fallSpeed = 0.0f;
}

/* Burning: the fuse becomes shorter and the bomb flashes. It falls after its owner has vanished. */
void cEmWep010::emWepR0_move()
{
    if (owner->bombState) {
        set_Blink();
        EmWep_moveLine();
        if ((*owner->getEmflg() & EMFLG_DIE_EVENT) || (*owner->getEmflg() & EMFLG_DIE)) {
            setRno01(R0_DIE, 0);
            owner->bombState = cEm17::BOMB_OFF;
            SetClutNo(CLUT_NORMAL);
        }
    }
    if (owner->bombFall) {
        pos[1] -= fallSpeed;
        fallSpeed += 0.02f;
    }
}

void cEmWep010::EmWep_moveLine()
{
    f32 speed;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, 0, NULL, 0, NULL, 0, 0.0f, 0.0f, defMotFlg | _Motion::FLAG_ROOT_MOVE);
        speed = 0.02f;
        if (motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE)
            speed = -speed;
        motion.motion[MOTION_HALF_0].speed = speed;
        rno2++;
        /* fall through */
    case 1:
        if (oyaPtr) {
            if (oyaPtr->get_motStopTimer() == 0)
                motion.moveMotion();
        } else {
            motion.moveMotion();
        }
        break;
    }
}

void cEmWep010::EmWep_MoveAng()
{
    MTX rot;
    VEC axis;
    VEC partsPos;
    MTX inv;
    cParts *parts = getPartsPtr(1);

    copyVec(axis, getWMat2()[0]);
    Make_RotMat(rot, axis, unitVec, PI / 180.0f);
    f32 (*mat)[4] = parts->getWMat2();
    copyVec(partsPos, mat[3]);
    capVu0MulMatrix2(mat, rot, mat);
    copyVec(mat[3], partsPos);
    sceVu0InversMatrix(inv, mat);
    capVu0MulMatrix2(parts->getLMat2(), inv, mat);
    PartsWorldCalc();
}

void cEmWep010::emWepR0_die()
{
}

void cEmWep010::set_Blink()
{
    if (owner->blink == 1)
        SetClutNo(CLUT_BLINK);
    else
        SetClutNo(CLUT_NORMAL);
}
