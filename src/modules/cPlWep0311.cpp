/* The cloak of cPl03 while he guards or dodges. */
#include "cObj.h"
#include "cPlWep0311.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "main.h"

enum
{
    EFF_ZANZOU = 0xC5
};

cPlWep0311::cPlWep0311()
{
}

cPlWep0311::~cPlWep0311()
{
}

void cPlWep0311::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, PL_PARTS_NECK);
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 0, 5.0f, 0.0f, 0.0f, 5.0f);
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

void cPlWep0311::Release()
{
    commonRelease();
}

void cPlWep0311::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0311::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

/* When the sequence of the player asks for it, starts the motion that belongs to the player's. */
void cPlWep0311::plWepCk()
{
    u8 motionNo = 0;
    u32 seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;

    if (parentPl->rno1 != PL_RNO1_EVENT) {
        if (seqCallfreeChk(seq, PL_SEQ_EFF)) {
            u32 plMotNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
            if (plMotNo == PL_MOT_KAIHI_M)
                motionNo = PL_MOT_KAIHI_M;
            if (plMotNo == PL_MOT_KAIHI_B)
                motionNo = PL_MOT_KAIHI_B;
            if (plMotNo == PL_MOT_KAIHI_R)
                motionNo = PL_MOT_KAIHI_R;
            if (plMotNo == PL_MOT_KAIHI_L)
                motionNo = PL_MOT_KAIHI_L;
            if (plMotNo == PL_MOT_GUARDING)
                motionNo = PL_MOT_GUARDING;
            if (plMotNo == 9)
                motionNo = 9;
            if (plMotNo == PL_MOT_GUARD_HAJIKI)
                motionNo = PL_MOT_GUARD_HAJIKI;
            motion.setMotion(motionPtr, motionNo, NULL, 0, NULL, 0, 0.0f, 20.0f, _Motion::FLAG_ROOT_MOVE);
        }
        if (subKind == 0) {
            subKind = 1;
            motion.setMotion(motionPtr, motionNo, NULL, 0, NULL, 0, 0.0f, 20.0f, _Motion::FLAG_ROOT_MOVE);
        }
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_KAIHI_M)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_KAIHI_B)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_KAIHI_R)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_KAIHI_L)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_GUARDING)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == 9)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_GUARD_HAJIKI)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
    } else {
        wepFlag &= ~WEP_FLAG_CLOTH_RESET;
    }
    if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_GUARD && seqCallfreeChk(seq, PL_SEQ_EFF))
        motion.setMotion(motionPtr, PL_MOT_GUARD, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
}
