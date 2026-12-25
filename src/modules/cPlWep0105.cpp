/* The sheaths of cPl01: empty ones and ones with the swords in them; the sequence of the player decides which are shown. */
#include "cObj.h"
#include "cPlWep0105.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cPl01.h"

cPlWep0105::cPlWep0105()
{
}

cPlWep0105::~cPlWep0105()
{
}

void cPlWep0105::Initialize()
{
    /* The joints of the player that the sheaths are attached to */
    int partsNo[2] = {cPl01::PARTS_SAYA, cPl01::PARTS_SAYA_2};

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, partsNo[wepNo]);
    attackNum = 0;
    zanzouEffCallPartsNum = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 34;
}

void cPlWep0105::Release()
{
    commonRelease();
}

void cPlWep0105::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0105::r0_move()
{
    if (wepFlag & WEP_FLAG_RESET_MOVE)
        rno1 = 0;
    switch (rno1) {
    case 0:
        motion.setMotion(motionPtr, parentPl->motion.motion[MOTION_HALF_0].motionNo, NULL, 0, sequencePtr,
                         parentPl->motion.motion[MOTION_HALF_0].motionNo, 0.0f, 0.0f, parentPl->motion.motion[MOTION_HALF_0].flag);
        rno1 = 1;
        /* fall through */
    case 1:
        if (seqCallfreeChk(parentPl->motion.motion[MOTION_HALF_0].seqFlag, SEQ_WEP_CHANGE)) {
            if (!subKind)
                Hide();
            else
                Show();
        } else {
            if (!subKind)
                Show();
            else
                Hide();
        }
        motion.moveMotion();
        break;
    }
}

/* Has no effect: the sheaths have no attack points (attackNum = 0). */
void cPlWep0105::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        switch (no) {
        case 0:
            pos[2] = 17.0f;
            work.range = 4.0f;
            break;
        case 1:
            pos[2] = 27.0f;
            work.range = 2.0f;
            break;
        }
        break;
    }
}
