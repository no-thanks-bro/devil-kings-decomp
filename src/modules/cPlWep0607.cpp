#include "cObj.h"
#include "cPlWep0607.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cPlCtrl.h"

/* The bit of a sequence of the player at which it begins to move by itself */
enum
{
    SEQ_WEP_START = 0x1000000
};

cPlWep0607::cPlWep0607()
{
}

cPlWep0607::~cPlWep0607()
{
}

void cPlWep0607::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = 0;
    setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 0.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = 0xC5;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = 0xC5;
    wepAtkSeNo[0][0] = 33;
    wepAtkSeNo[0][1] = 33;
    wepAtkSeNo[0][2] = 33;
    wepAtkSeNo[0][3] = 34;
    wepAtkSeNo[0][4] = 34;
    wepAtkSeNo[0][5] = 34;
    wepAtkSeNo[0][6] = 34;
    wepAtkSeNo[0][7] = 34;
}

void cPlWep0607::Release()
{
    commonRelease();
}

void cPlWep0607::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0607::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

void cPlWep0607::plWepCk()
{
    parentPl = PlCtrl.get_pPl();
    u32 seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;
    copyVec(pos, parentPl->pos);
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_DM_13 && seqCallfreeChk(seq, SEQ_WEP_START))
        motion.setMotion(motionPtr, 0, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
}
