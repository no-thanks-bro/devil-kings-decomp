/* Imagawa ("Muri" in the English texts): fights with a folding fan. */
#include "cObj.h"
#include "cPl20.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"

/* The effects */
enum
{
    EFF_ZANZOU_PL20 = 0x378,
    EFF_RYUHA0_WEP = 0x42C,
    EFF_L_ATTACK_8 = 0x42D,
    EFF_RYUHA0_ATTACK_8 = 0x42E,
    EFF_L_ATTACK_7 = 0x430,
    EFF_RYUHA0_ATTACK_7 = 0x431,
    EFF_ZANZOU_PL20_2 = 0x432,
    EFF_GROUND_HIT = 0x433,
    EFF_RYUHA0_WEP_2 = 0x434
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_RYUHA0 = 66
};

/* Nothing uses the second one. */
static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_FLY, 3.0f, 0.14f, 3.0f, 0.14f, 0.0f, 0.0f, 0, 0}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {0};

cPl20::cPl20()
{
}

cPl20::~cPl20()
{
}

void cPl20::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;

    get_CreateWepData(id0, id1, isEmPl);
    if (id0 != WEP_NONE) {
        get_pPlWep()[0] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, isEmPl));
        plWep[0]->zanzouOn = 1;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
        plWep[1]->zanzouOn = 1;
    }
}

void cPl20::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    oba.Oba_init_mat(this, 3.0f, 6.0f, plWep[0]->getPartsPtr(0)->worldMat, 0.0f, -0.5f, 5.0f, 0);
    airSpeed = PL_AIR_SPEED;
    defaultWepNum = 1;
    zanzouKindSub = 0;
    zanzouKind = 0;
    jntNo[CPL_JNT_TBL_HAND_R] = PL_PARTS_WRIST_R;
    jntNo[CPL_JNT_TBL_HAND_L] = PL_PARTS_HAND_L;
    jntNo[CPL_JNT_TBL_FOOT_L] = PL_PARTS_FOOT_L;
    jntNo[CPL_JNT_TBL_FOOT_R] = PL_PARTS_FOOT_R;
    jntNo[CPL_JNT_TBL_ROOT] = PL_PARTS_ROOT;
    jntNo[CPL_JNT_TBL_KNEE_L] = PL_PARTS_KNEE_L;
    jntNo[CPL_JNT_TBL_KNEE_R] = PL_PARTS_KNEE_R;
    jntNo[CPL_JNT_TBL_ELBOW_L] = PL_PARTS_ELBOW_L;
    jntNo[CPL_JNT_TBL_ELBOW_R] = PL_PARTS_ELBOW_R;
    jntNo[CPL_JNT_TBL_WRIST_L] = PL_PARTS_WRIST_L;
    jntNo[CPL_JNT_TBL_WRIST_R] = PL_PARTS_WRIST_R;
    jntNo[CPL_JNT_TBL_HEAD] = PL_PARTS_HEAD;
    jntNo[CPL_JNT_TBL_TORSO] = PL_PARTS_TORSO;
    ryuhaHitSe[0][0].no = 50;
    ryuhaHitSe[3][0].no = 51;
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
}

void cPl20::Release()
{
    commonRelease();
}

void cPl20::plCk()
{
    zanzouKind = 0;
    zanzouKindSub = 0;
}

/* The trail of the weapon; the seventh attack has another one. */
void cPl20::seqFreeChk(u32 seq)
{
    if (seq & PL_SEQ_ATK_R_EFF) {
        u32 effNo[2] = {EFF_ZANZOU_PL20, EFF_ZANZOU_PL20_2};
        effect_sys.emi_set(effNo[zanzouKind], NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
}

void cPl20::r0_init()
{
    motion.setMotion(motionPtr, PL_MOT_WAIT, NULL, 0, sequencePtr, PL_MOT_WAIT, 0.0f, 0.0f, _Motion::FLAG_LOOP);
    rno0 = PL_RNO0_MOVE;
    effect_sys.emi_set(PL_EFF_KAGE_BODY, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ROOT])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_KAGE_BODY_2, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ROOT])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ELBOW_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_WRIST_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_R])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_FOOT_R])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    /* a slip: the left knee a second time; the left foot and the right arm get none */
    effect_sys.emi_set(PL_EFF_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    VEC effPos = {0.0f, -2.4f, 0.0f, 1.0f};
    effect_sys.emi_set(PL_EFF_KAGE_LIMB, effPos, NULL, getPartsPtr(PL_PARTS_KNEE_L)->worldMat, this, EFF_CORE_10, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_KAGE_LIMB, effPos, NULL, getPartsPtr(PL_PARTS_KNEE_R)->worldMat, this, EFF_CORE_10, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
}

/* A combo of eight attacks. */
void cPl20::r1_lAttack()
{
    u32 motionNo;

    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        motionNo = PL_MOT_L_ATTACK + attackStep * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        attackStep++;
        rno2 = 1;
        plPadInputClear();
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_ATTACK;
        if (attackStep == 7) {
            zanzouKind = 1;
            zanzouKindSub = 1;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8) {
                    setRno12(PL_RNO1_L_ATTACK_BACK, 0);
                } else {
                    plStatus |= PL_STATUS_ATTACK_END;
                    pl_to_normal();
                }
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            motionNo = motion.motion[MOTION_HALF_0].motionNo;
            if (motionNo == PL_MOT_L_ATTACK_7 && motFramePassCheck(0.0f))
                effect_sys.emi_set(EFF_L_ATTACK_7, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motionNo == PL_MOT_L_ATTACK_8 && motFramePassCheck(0.0f))
                effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        }
        break;
    }
    if (plStatus & PL_STATUS_SP_COMBO)
        setAttackType(CPL_ATK_TYPE_SP);
}

void cPl20::r1_lAttackBack()
{
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK_BACK + (attackStep - 1) * 2, NULL, 0, sequencePtr,
                         PL_MOT_L_ATTACK_BACK + (attackStep - 1) * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        rno2 = 1;
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_L_ATTACK_BACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* An attack in the air; started on the way down, it lifts the player a little. */
void cPl20::r1_lAttackJump()
{
    plStatus |= PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_L_ATTACK_JUMP, 0.0f, 0.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_L);
        attackStep++;
        rno2 = 1;
        if (plStatusOld & PL_STATUS_JUMP_D) {
            gravity = gravityDef;
            speedY = jumpSpeed * 0.5f;
            plStatus |= PL_STATUS_JUMP_U;
        }
        plSeReq3D(PL_SE_BANK_PL, PL_SE_L_ATTACK_JUMP, pos);
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                int stat;
                if ((stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                    setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                else if (plStatusOld & PL_STATUS_JUMP_U)
                    setRno12(PL_RNO1_JUMP_U, 0);
                else
                    setRno12(PL_RNO1_JUMP_D, 0);
            }
            if (attackStep > 8)
                attackStep = 8;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
            if (plFlag & PLFLG_GROUND)
                setRno12(PL_RNO1_JUMP_LAND, 0);
        }
        break;
    }
    if (plStatus & PL_STATUS_SP_COMBO)
        setAttackType(CPL_ATK_TYPE_SP);
}

/* The heavy attack in the air. */
void cPl20::r1_hAttackJump()
{
    plStatus |= PL_STATUS_ATTACK;
    switch (rno2) {
    case 0: /* preparing: a little up once more */
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        attackStep++;
        rno2 = 1;
        speedY = jumpSpeed / 5.0f;
        gravity = gravityDef / 5.4f;
        plStatus |= PL_STATUS_JUMP_U;
        plStatus &= ~PL_STATUS_JUMP_D;
        plStatusOld &= ~PL_STATUS_JUMP_D;
        plPadInputClear();
        /* fall through */
    case 1:
        setDmCnt(1);
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* the attack: down to the ground */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP_2, pos);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP, pos);
        /* fall through */
    case 3: /* until the ground is reached */
        plStatus |= PL_STATUS_ATTACK;
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        break;
    case 4: /* landing */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        timer = 0;
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_LAND, pos);
        effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        copyVec(airMove, unitVec);
        /* fall through */
    case 5: {
        plStatus |= PL_STATUS_H_ATK_LAND | PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                pl_to_normal();
            }
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & PL_SEQ_EFF) {
            u32 attr = 0;
            VEC start = {0.0f, 0.0f, 20.0f, 1.0f};
            VEC end;

            sceVu0ApplyMatrix(start, getWMat2()[0], start);
            copyVec(end, start);
            start[1] += 20.0f;
            end[1] -= 20.0f;
            if (GetPosYStEdAttr(start, end, ATARI_GROUND_PL, attr) == POS_Y_NONE || !(attr & FLOOR_WATER))
                effect_sys.emi_set(EFF_COM_LAND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            else
                effect_sys.emi_set(EFF_COM_LAND_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (seq & (PL_SEQ_CANCEL_NORM | PL_SEQ_CANCEL_ATK))
            resetAttackStep();
        checkPadChangeAction(&seq);
        break;
    }
    }
    if (plStatus & PL_STATUS_SP_COMBO)
        setAttackType(CPL_ATK_TYPE_SP);
}

/* The eight attacks of the light combo one after the other, without a way back between them. */
void cPl20::r1_Attack_ryuha0()
{
    u32 motionNo;

    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0: /* start of the combo */
        attackStep = 0;
        plPadInputClear();
        rno2 = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        /* fall through */
    case 1: /* the next attack */
        motionNo = PL_MOT_L_ATTACK + attackStep * 2;
        rno2++;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep++;
        timer = 0;
        /* fall through */
    case 2: /* at its end back to 1; the eighth is the last */
        plStatus |= PL_STATUS_ATTACK;
        if (attackStep == 7) {
            zanzouKind = 1;
            zanzouKindSub = 1;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8)
                    rno2 = 1;
                else
                    pl_to_normal();
            }
            motionNo = motion.motion[MOTION_HALF_0].motionNo;
            if (motionNo != PL_MOT_L_ATTACK_8) {
                effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                timer %= 3;
                if (timer == 0)
                    effect_sys.emi_set(EFF_RYUHA0_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                timer++;
            }
            if (motionNo == PL_MOT_L_ATTACK_7 && motFramePassCheck(0.0f))
                effect_sys.emi_set(EFF_RYUHA0_ATTACK_7, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motionNo == PL_MOT_L_ATTACK_8 && motFramePassCheck(0.0f))
                effect_sys.emi_set(EFF_RYUHA0_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            f32 seFrameTbl[8] = {12.0f, 6.0f, 4.0f, 24.0f, 13.0f, 16.0f, 10.0f, 3.0f};
            f32 seFrame = seFrameTbl[(motionNo - PL_MOT_L_ATTACK) / 2];
            if (seFrame >= 0.0f && motFramePassCheck(seFrame))
                plSeReq3D(PL_SE_BANK_PLCOM, 182, pos);
            if (motionNo == PL_MOT_L_ATTACK_2 && motFramePassCheck(2.0f))
                plSeReq3D(PL_SE_BANK_PL, SE_RYUHA0, pos);
        }
        break;
    }
}
