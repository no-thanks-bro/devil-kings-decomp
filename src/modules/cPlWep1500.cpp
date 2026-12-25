/* The two throwing blades of cPl15 (weapon 5: tambourines), and a throwing star, a piece of the armour of her special attack 5
   (subKind 1). */
#include "cObj.h"
#include "cPlWep1500.h"
#include "cPl15.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cEffSys.h"
#include "cPlMain.h"
#include "global.h"

enum
{
    EVENT_7D0 = 0x7D0,     /* cPl::plEventFileCode: the only cutscene in which the weapons follow the motions of the player: she is an enemy */
    SEQ_HIDE = 0x40000000, /* a bit of _Motion::seqFlag */
    EFF_ZANZOU = 0x2D8,
    EFF_ARMOR = 0x3A2
};

/* The motions of the armour: two for each of its pieces */
enum
{
    MOT_ARMOR_START = 180,
    MOT_ARMOR_LOOP = 181
};

/* rno1 of a piece of armour */
enum
{
    R1_ARMOR_HIDE,
    R1_ARMOR_START_INIT,
    R1_ARMOR_START,
    R1_ARMOR_LOOP_INIT,
    R1_ARMOR_LOOP
};

cPlWep1500::cPlWep1500()
{
}

cPlWep1500::~cPlWep1500()
{
}

void cPlWep1500::Initialize()
{
    commonInitialize();
    if (subKind == 1) {
        cParts::scale[0] = parentPl->cParts::scale[0];
        cParts::scale[1] = parentPl->cParts::scale[1];
        cParts::scale[2] = parentPl->cParts::scale[2];
    } else {
        cParts::scale[0] = 1.0f;
        cParts::scale[1] = 1.0f;
        cParts::scale[2] = 1.0f;
    }
    if (subKind == 0) {
        if (wepNo != 0)
            attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
        else
            attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
    }
    if (subKind == 1) {
        attackNum = 1;
        keep_AttackTbl(1);
        attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
        setAttackTbl(this, 0, 1, 1.0f, 0.0f, 0.0f, 0.0f);
    } else {
        attackNum = 1;
        keep_AttackTbl(1);
        attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
        setAttackTbl(this, 0, 1, 7.0f, 0.0f, 0.0f, 5.0f);
    }
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_ZANZOU;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 3;
}

void cPlWep1500::Release()
{
    commonRelease();
}

void cPlWep1500::r0_init()
{
    rno0 = PL_RNO0_MOVE;
}

void cPlWep1500::r0_move()
{
    switch (subKind) {
    case 0:
        r0_move0();
        break;
    case 1:
        r0_move1();
        break;
    }
}

/* Plays the motion with the number of the player's motion, in most cutscenes and in special attack 3 the motion 0 (right) or 1 (left).
   The left weapon is hidden while the player glides. */
void cPlWep1500::r0_move0()
{
    alpha = parentPl->alpha;
    if (wepFlag & WEP_FLAG_RESET_MOVE)
        rno1 = 0;
    if (parentPl->state & OBJ_SHOW)
        Show();
    else
        Hide();
    if (wepNo != 0 && (parentPl->plStatus & PL_STATUS_KAKKU))
        Hide();
    switch (rno1) {
    case 0: {
        int motionNo;
        if (parentPl->rno1 == PL_RNO1_EVENT && parentPl->plEventFileCode != EVENT_7D0)
            motionNo = wepNo != 0;
        else if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA3)
            motionNo = wepNo != 0;
        else if (wepNo != 0)
            motionNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
        else
            motionNo = getSetMotNo();
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f,
                         parentPl->motion.motion[MOTION_HALF_0].flag);
        rno1 = 1;
    }
        /* fall through */
    case 1:
        motion.moveMotion();
        if (seqCallfreeChk(parentPl->motion.motion[MOTION_HALF_0].seqFlag, SEQ_HIDE))
            Hide();
        break;
    }
}

/* A piece of armour: moves with the player and hits the enemies it touches. */
void cPlWep1500::r0_move1()
{
    int motionNo;

    if (parentPl->rno1 == PL_RNO1_EVENT) {
        Hide();
        return;
    }
    switch (rno1) {
    case R1_ARMOR_HIDE: {
        Hide();
        if (!(parentPl->ckPlFlagBits & cPl15::CK_ARMOR))
            break;
        cPl15 *pl = dynamic_cast<cPl15 *>(parentPl);
        if (pl->get_ArmorOnNum() >= pl->get_ArmorNum())
            break;
        rno1++;
        pl->addArmorOnNum();
    }
        /* fall through */
    case R1_ARMOR_START_INIT:
        rno1++;
        motionNo = MOT_ARMOR_START + armorNo * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo,
                         parentPl->motion.motion[MOTION_HALF_0].frame, 0.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case R1_ARMOR_START:
        Show();
        if (armor_end_ck() == 1)
            return;
        if (motion.moveMotion() == _Motion::STATE_END)
            rno1++;
        if (isStepOverFw(motion.motion[MOTION_HALF_0].oldFrame, motion.motion[MOTION_HALF_0].frame, 110.0f))
            effect_sys.emi_set(EFF_ARMOR, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0,
                               0);
        copyVec(ang, parentPl->ang);
        break;
    case R1_ARMOR_LOOP_INIT:
        rno1++;
        motionNo = MOT_ARMOR_LOOP + armorNo * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        /* fall through */
    case R1_ARMOR_LOOP: {
        Show();
        motion.moveMotion();
        if (armor_end_ck() == 1)
            return;
        ATK_CK_WORK work;
        VEC center = {0.0f, 0.0f, 0.0f, 1.0f};
        sceVu0ApplyMatrix(center, getPartsPtr(0)->getWMat2()[0], center);
        parentPl->set_plAtkWork(&work, attackRange[0], cPl::CPL_ATK_TYPE_RYUHA5, 1, 3);
        if (Attack_ck(*this, center, center, work))
            parentPl->setAttackHitEm(getAtkHitEmPtr(getAtkHitEmNum() - 1));
        break;
    }
    }
    copyVec(pos, parentPl->getWMat2()[3]);
}

/* For the right weapon the motions of standing and running are swapped. */
int cPlWep1500::getSetMotNo()
{
    int motionNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;

    switch (motionNo) {
    case PL_MOT_WAIT:
        return PL_MOT_RUN;
    case PL_MOT_RUN:
        return PL_MOT_WAIT;
    }
    return motionNo;
}

/* Hides this piece and returns 1 when the time of the armour is over, too many pieces are shown or the player is defeated. */
int cPlWep1500::armor_end_ck()
{
    cPl15 *pl = dynamic_cast<cPl15 *>(parentPl);
    int onNum = pl->get_ArmorOnNum();
    int num = pl->get_ArmorNum();

    if (!(parentPl->ckPlFlagBits & cPl15::CK_ARMOR) || (parentPl->emflg & EMFLG_DIE_EVENT) || num < onNum) {
        rno1 = R1_ARMOR_HIDE;
        Hide();
        pl->subArmorOnNum();
        effect_sys.eff_del(EFF_ARMOR, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(0)->worldMat, this, 0);
        return 1;
    }
    return 0;
}

void cPlWep1500::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        if (no == 0) {
            pos[2] = 12.0f;
            work.range = 9.0f;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        if (no == 0)
            work.range = 8.0f;
        break;
    }
}
