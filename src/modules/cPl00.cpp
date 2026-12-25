/* Toshiie ("Lark" in the English texts): fights with a long spear and sends out eagles in two of his special attacks. */
#include "cObj.h"
#include "cPl00.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "caplib.h"
#include "global.h"
#include "main.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_RYUHA0 = 130,
    MOT_RYUHA1 = 140,
    MOT_RYUHA2 = 150,
    MOT_RYUHA3 = 160,
    MOT_RYUHA4 = 170
};

/* The effects */
enum
{
    EFF_RYUHA2_SNOW = 0xFF,
    EFF_RYUHA0 = 0x2A7,
    EFF_RYUHA1 = 0x2F9,
    EFF_RYUHA1_2 = 0x2FA,
    EFF_RYUHA2 = 0x2FB,
    EFF_RYUHA2_WATER = 0x2FC,
    EFF_RYUHA2_2 = 0x2FD,
    EFF_RYUHA3_WEP = 0x2FE,
    EFF_RYUHA3_ATTACK = 0x2FF,
    EFF_GROUND_HIT = 0x300,
    EFF_GROUND_HIT_WATER = 0x301,
    EFF_SP_COMBO_2 = 0x302,
    EFF_SP_COMBO_3 = 0x303,
    EFF_RYUHA3 = 0x304,
    EFF_RYUHA_WEP = 0x371,
    EFF_RYUHA4 = 0x375,
    EFF_L_ATTACK_8 = 0x427,
    EFF_WEP2 = 0x469,
    EFF_WEP4 = 0x46A
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_FLY, 3.0f, 0.14f, 3.0f, 0.14f, 0.0f, 0.0f, 0, 0}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {0};

cPl00::cPl00()
{
}

cPl00::~cPl00()
{
}

void cPl00::CreateWeapon()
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

/* Where his attacks differ from what commonInitialize() has set. Special attack 4 and the super combo hit allies too, but
   without damage; special attack 1 and the super combo cannot be guarded. */
void cPl00::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 1;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (!(emflg & EMFLG_ENEMY)) {
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        } else {
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        }
        attackFlag[CPL_ATK_TYPE_RYUHA3][1] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
    }
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    for (u32 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackKind[CPL_ATK_TYPE_JUMP_H][i] = ATK_CK_WORK::ATK_KIND_WEAK;
        attackKind[CPL_ATK_TYPE_JUMP_L][i] = ATK_CK_WORK::ATK_KIND_WEAK;
    }
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    zanzouKindSub = 0;
    zanzouKind = 0;
    jntNo[CPL_JNT_TBL_HAND_R] = PL_PARTS_HAND_R;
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
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
}

void cPl00::Release()
{
    commonRelease();
    wepEffOn = 1;
    wepEffReq = 1;
}

void cPl00::r0_init()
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

void cPl00::r1_lAttack()
{
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK + attackStep * 2, NULL, 0, sequencePtr,
                         PL_MOT_L_ATTACK + attackStep * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        attackStep++;
        rno2 = 1;
        plPadInputClear();
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_ATTACK;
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
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
            if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_3 && motFramePassCheck(25.0f) == 1) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                else
                    effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_8 && motFramePassCheck(45.0f) == 1)
                effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    }
}

void cPl00::r1_lAttackBack()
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
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* An attack in the air; started on the way down, it lifts him a little. */
void cPl00::r1_lAttackJump()
{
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
void cPl00::r1_hAttackJump()
{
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
        if (floorFlag & FLOOR_WATER)
            effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        else
            effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_LAND, pos);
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
        timer++;
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & (PL_SEQ_CANCEL_NORM | PL_SEQ_CANCEL_ATK))
            resetAttackStep();
        checkPadChangeAction(&seq);
        break;
    }
    }
    if (plStatus & PL_STATUS_SP_COMBO)
        setAttackType(CPL_ATK_TYPE_SP);
}

/* Sends out an eagle, which flies straight ahead close to the ground (cTobiBase::Pl14_hawk_move). */
void cPl00::r1_Attack_ryuha0()
{
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA0;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA0;
                pl_to_normal();
            }
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (motFramePassCheck(20.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, getPartsPtr(PL_PARTS_PELVIS)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        }
        if (motFramePassCheck(47.0f) == 1) {
            TOBI_ATTACK_DATA data;
            MTX mat;
            VEC ofs;
            VEC target;

            ofs[0] = 0.0f;
            ofs[1] = 0.0f;
            ofs[2] = 20.0f;
            ofs[3] = 1.0f;
            sceVu0RotMatrixY(mat, unitMat, ang[1]);
            sceVu0ApplyMatrix(target, mat[0], ofs);
            target[0] = pos[0] + target[0];
            target[1] = pos[1] + target[1];
            target[2] = pos[2] + target[2];
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL00, this, PL_PARTS_NECK);
            if (tobiNo >= 0) {
                mat = worldMat[0];
                mat[3][1] += 40.0f;
                data.mat = mat;
                set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                TobiCtrl.Tobi_Control(tobiNo, mat);
                TobiCtrl.Tobi_Shot(tobiNo, data, &target);
            }
            tobiNo = TOBI_NONE;
        }
        checkPadChangeAction(&seq);
        break;
    }
}

void cPl00::r1_Attack_ryuha1()
{
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA1;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA1_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA1;
                pl_to_normal();
            }
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

void cPl00::r1_Attack_ryuha2()
{
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA2;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        if (floorFlag & FLOOR_WATER)
            effect_sys.emi_set(EFF_RYUHA2_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        else if (floorFlag & FLOOR_SNOW)
            effect_sys.emi_set(EFF_RYUHA2_SNOW, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        else
            effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA2_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA2;
                pl_to_normal();
            }
        }
        if (motFramePassCheck(15.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

/* Two attacks; the second one knocks the enemies up into the air. */
void cPl00::r1_Attack_ryuha3()
{
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA3;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        effect_sys.emi_set(EFF_RYUHA3_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA3;
                pl_to_normal();
            }
        }
        if (motFramePassCheck(61.0f) == 1) {
            padVibReq(PL_VIB_1, 20, 0, 0x80, 0, 0, NULL);
            attackStep = 2;
        }
        if (motFramePassCheck(36.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA3_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

/* Like special attack 0, but with one eagle after the other: every 5 frames from 47 to 83, each up to 30 degrees to the side. */
void cPl00::r1_Attack_ryuha4()
{
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA1 | PL_CK_RYUHA2 | PL_CK_RYUHA4;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        shotTime = 0;
        shotFlag &= ~SHOT_ON;
        attackStep = 1;
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA3; /* a slip: the bits of 1, 2 and 4 stay */
                pl_to_normal();
            }
        }
        if (motFramePassCheck(20.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, getPartsPtr(PL_PARTS_PELVIS)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        }
        if (motFramePassCheck(47.0f) == 1)
            shotFlag |= SHOT_ON;
        if (motFramePassCheck(83.0f) == 1)
            shotFlag &= ~SHOT_ON;
        if (shotFlag & SHOT_ON) {
            if (shotTime % 5 == 0) {
                TOBI_ATTACK_DATA data;
                MTX mat;
                VEC ofs = {0.0f, 0.0f, 20.0f, 1.0f};
                VEC target;
                f32 dir = ang[1];
                dir = Adjust_theta(dir + ((int)(GameRnd() % 60) - 30) * (PI / 180.0f));
                sceVu0RotMatrixY(mat, unitMat, dir);
                sceVu0ApplyMatrix(target, mat[0], ofs);
                target[0] = pos[0] + target[0];
                target[1] = pos[1] + target[1];
                target[2] = pos[2] + target[2];
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL00, this, PL_PARTS_NECK);
                if (tobiNo >= 0) {
                    mat = *(MTX *)getWMat2();
                    mat[3][1] += 40.0f;
                    data.mat = mat;
                    set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                    TobiCtrl.Tobi_Control(tobiNo, mat);
                    TobiCtrl.Tobi_Shot(tobiNo, data, &target);
                }
                tobiNo = TOBI_NONE;
            }
            shotTime++;
            shotTime %= 100;
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

void cPl00::r1_spCombo()
{
    setAttackType(CPL_ATK_TYPE_SP);
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        setSpComboLight(1, 30);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                retSpComboLight(30);
                effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
                plSpComboEndProc();
                pl_to_normal();
            }
        }
        if (motFramePassCheck(170.0f) == 1)
            plFlag &= ~PLFLG_COMBO_TIMER_STOP;
        if (motFramePassCheck(140.0f) == 1) {
            effect_sys.emi_set(EFF_SP_COMBO_2, NULL, NULL, getPartsPtr(PL_PARTS_HEAD)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO_3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        }
        if (motFramePassCheck(270.0f) == 1)
            attackStep = 2;
        if (motFramePassCheck(140.0f) == 1)
            Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        break;
    }
}

/* The effect of the weapons 2 and 4, started again when a cutscene begins or ends; the weapon 5 has a sound. */
void cPl00::plCk()
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
        if (wepEffOn) {
            wepEffOn = 0;
            wepEffReq = 1;
        }
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
        if (!wepEffOn) {
            wepEffOn = 1;
            wepEffReq = 1;
        }
    }
    if (wepEffReq) {
        wepEffReq = 0;
        if (wepKind == 2)
            effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
        if (wepKind == 4)
            effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
    }
    if (wepKind == 5 && plWep[0]->seReq == 1) {
        plSeReq3D(PL_SE_BANK_PLCOM, 181, getWMat2()[3]);
        plWep[0]->seReq = 0;
    }
}
