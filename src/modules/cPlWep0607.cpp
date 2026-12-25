/* An object at the position of cPl06 that starts to move with one of his damage motions (PL_MOT_DM_13). Nothing creates it. */
#include "cObj.h"
#include "cPlWep0607.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cPlCtrl.h"

enum
{
    EFF_ZANZOU = 0xC5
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
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 0.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_ZANZOU;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 34;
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
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_DM_13 && seqCallfreeChk(seq, PL_SEQ_EFF))
        motion.setMotion(motionPtr, 0, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
}
