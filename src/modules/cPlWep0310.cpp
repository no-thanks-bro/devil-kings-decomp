/* The cloak of cPl03 as it hangs most of the time, moved as cloth or by its motions. */
#include "cObj.h"
#include "cPlWep0310.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "main.h"

enum
{
    CLOTH_WEP0310 = 0xF92, /* the file of its cloth */
    MOT_RUN = 50, /* replaced by MOT_RUN_2 before it is played */
    MOT_RUN_2 = 51,
    MOT_H_ATTACK_JUMP = 200, /* the same numbers as those of the player */
    MOT_H_ATTACK_JUMP_LOOP = 201,
    MOT_H_ATTACK_JUMP_LAND = 202
};

cPlWep0310::cPlWep0310()
{
}

cPlWep0310::~cPlWep0310()
{
}

void cPlWep0310::Initialize()
{
    loadClothData(CLOTH_WEP0310);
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
    zanzouEff[0][0].effNo = EFF_COM_SHOT;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_COM_SHOT;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 34;
    if (parentPl->check_EmPl() && (parentPl->plFlag & PLFLG_EVENT)) {
        parentPl->plFlag &= ~PLFLG_EVENT;
        wepFlag &= ~WEP_FLAG_RESET_MOVE;
        wepFlag |= WEP_FLAG_CLOTH_RESET;
        motion.setMotion(motionPtr, 0, NULL, 0, NULL, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        motion.moveMotion();
        PartsWorldCalc();
    }
}

void cPlWep0310::Release()
{
    commonRelease();
}

void cPlWep0310::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep0310::attackPosScale(u32, VEC &, ATK_CK_WORK &)
{
}

/* When the sequence of the player asks for it, starts the motion that belongs to the player's. While he waits and in the
   heavy attack in the air the cloak follows this motion; otherwise it moves as cloth. */
void cPlWep0310::plWepCk()
{
    u8 motionNo = 0;
    u32 seq = parentPl->motion.motion[MOTION_HALF_0].seqFlag;

    if (parentPl->rno1 != PL_RNO1_EVENT) {
        if (seqCallfreeChk(seq, PL_SEQ_EFF)) {
            wepFlag &= ~WEP_FLAG_RESET_MOVE;
            u32 plMotNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
            if (plMotNo != PL_MOT_WAIT) {
                if (plMotNo == PL_MOT_RUN)
                    motionNo = MOT_RUN;
            }
            if (plMotNo == PL_MOT_RUN)
                motionNo = MOT_RUN_2;
            if (plMotNo == MOT_H_ATTACK_JUMP)
                motionNo = MOT_H_ATTACK_JUMP;
            if (plMotNo == MOT_H_ATTACK_JUMP_LOOP)
                motionNo = MOT_H_ATTACK_JUMP_LOOP;
            if (plMotNo == MOT_H_ATTACK_JUMP_LAND)
                motionNo = MOT_H_ATTACK_JUMP_LAND;
            motion.setMotion(motionPtr, motionNo, NULL, 0, NULL, 0, 0.0f, 20.0f, _Motion::FLAG_ROOT_MOVE);
        }
        if (subKind == 0) {
            subKind = 1;
            motion.setMotion(motionPtr, motionNo, NULL, 0, NULL, 0, 0.0f, 20.0f, _Motion::FLAG_ROOT_MOVE);
        }
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == PL_MOT_WAIT)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        else
            wepFlag &= ~WEP_FLAG_CLOTH_RESET;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == MOT_H_ATTACK_JUMP)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == MOT_H_ATTACK_JUMP_LOOP)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == MOT_H_ATTACK_JUMP_LAND)
            wepFlag |= WEP_FLAG_CLOTH_RESET;
    } else {
        wepFlag &= ~WEP_FLAG_CLOTH_RESET;
    }
}
