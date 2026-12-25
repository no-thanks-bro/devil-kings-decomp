/* Shingen ("Red Minotaur" in the English texts): fights with a large axe and with fire; during his super combo he can
   go on fighting. */
#include "cObj.h"
#include "cPl05.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffEfm.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cSndSE.h"
#include "cVoice.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"
#include "main.h"
#include "pad.h"
#include "sub.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_SP_PREPARE = 110,
    MOT_RYUHA0 = 130,
    MOT_RYUHA0_TAME = 131,
    MOT_RYUHA0_READY = 132,
    MOT_RYUHA0_ATTACK = 133,
    MOT_RYUHA0_END = 134,
    MOT_RYUHA1 = 140,
    MOT_RYUHA1_LOOP = 141,
    MOT_RYUHA1_END = 142,
    MOT_RYUHA2 = 150,
    MOT_RYUHA3 = 160,
    MOT_RYUHA3_TAME = 161,
    MOT_RYUHA3_READY = 162,
    MOT_RYUHA3_ATTACK = 163,
    MOT_RYUHA3_END = 164,
    MOT_L2_ATTACK = 200
};

/* The effects */
enum
{
    EFF_RYUHA0_TAME = 0x8A,
    EFF_RYUHA0_START = 0x8B,
    EFF_RYUHA0_LOOP = 0x8C,
    EFF_RYUHA1 = 0x8F,
    EFF_RYUHA2_2 = 0x92,
    EFF_RYUHA3_1 = 0x96,
    EFF_RYUHA3_3 = 0x97,
    EFF_RYUHA3_2 = 0x98,
    EFF_RYUHA3_5 = 0x99,
    EFF_SP_BODY = 0xBD,
    EFF_SP_PREPARE = 0xBF,
    EFF_RYUHA3_TAME = 0xC3,
    EFF_SP_END = 0xC4,
    EFF_RYUHA2 = 0x18F,
    EFF_L2_ATTACK_2 = 0x1F9,
    EFF_L_ATTACK = 0x2E3,
    EFF_L_ATTACK_WATER = 0x2E4,
    EFF_L2_ATTACK = 0x3F0
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_HINOTAMA = 10
};

/* cPl05::holdState: the button that charges up a special attack */
enum
{
    HOLD_ON,
    HOLD_RELEASED,
    HOLD_FULL
};

enum
{
    WEP_KIND_SOUND = 3, /* the one that hums */
    SHOT_MAX = 3,
    SP_TIME = 540
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_FLY, 3.0f, 0.14f, 3.0f, 0.14f, 0.0f, 0.0f, 0, 0}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {0};

cPl05::cPl05()
{
}

cPl05::~cPl05()
{
}

void cPl05::CreateWeapon()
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

/* Where his attacks differ from what commonInitialize() has set. The special attacks 0 and 3 and the super combo hit
   allies too, but without damage; special attack 2 sets the enemies on fire (ATK_FLAG_HINOTAMA). */
void cPl05::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    airSpeed = PL_AIR_SPEED;
    defaultWepNum = 1;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA0][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK | ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (emflg & EMFLG_ENEMY) {
            attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        } else {
            attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        }
    }
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    for (int i = 0; i < ATTACK_STEP_MAX; i++) {
        attackKind[CPL_ATK_TYPE_JUMP_L][i] = ATK_CK_WORK::ATK_KIND_WEAK;
        attackKind[CPL_ATK_TYPE_RYUHA0][i] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
        attackKind[CPL_ATK_TYPE_RYUHA2][i] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
        attackKind[CPL_ATK_TYPE_RYUHA3][i] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK | ATK_CK_WORK::ATK_FLAG_NO_GUARD;
    }
    for (int i = 0; i < ATTACK_STEP_MAX; i++)
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_HINOTAMA;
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
    ryuhaHitSe[0][0].no = 50;
    ryuhaHitSe[3][0].no = 51;
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
}

void cPl05::Release()
{
    commonRelease();
}

void cPl05::r0_init()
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

/* One light attack of a combo of eight, with an effect at the frame that PL_SEQ_EFF marks: which one depends on whether
   there is water in front of him. */
void cPl05::r1_lAttack()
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
            if (seq & PL_SEQ_EFF) {
                u32 attr = 0;
                VEC start = {0.0f, 0.0f, 20.0f, 1.0f};
                VEC end;

                sceVu0ApplyMatrix(start, getWMat2()[0], start);
                copyVec(end, start);
                start[1] += 20.0f;
                end[1] -= 20.0f;
                if (GetPosYStEdAttr(start, end, ATARI_GROUND_PL, attr) == POS_Y_NONE || !(attr & FLOOR_WATER))
                    effect_sys.emi_set(EFF_L_ATTACK, NULL, NULL, worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                else
                    effect_sys.emi_set(EFF_L_ATTACK_WATER, NULL, NULL, worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        }
        break;
    }
}

void cPl05::r1_lAttackBack()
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

/* Throws a ball of fire (cEFF_EFM) at frame 21 of the motion, the only PL_SEQ_EFF in it. */
void cPl05::r1_l2Attack()
{
    plStatus |= PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        rno2++;
        attackStep = 1;
        setAttackType(CPL_ATK_TYPE_L2);
        motion.setMotion(motionPtr, MOT_L2_ATTACK, NULL, 0, sequencePtr, MOT_L2_ATTACK, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        shotNum = 1;
        shotAng = Adjust_theta(70.0f * (PI / 180.0f));
        timer = 0;
        timer2 = 0;
        /* fall through */
    case 1:
        if (timer == 0 && (padBit & PL_PAD_BIT_ATTACK_2)) {
            shotNum++;
            if (shotNum > SHOT_MAX)
                shotNum = SHOT_MAX;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                pl_to_normal();
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
            if (seq & PL_SEQ_EFF) {
                VEC unused; /* not used */
                VEC effPos;
                VEC effAng;

                copyVec(effPos, getPartsPtr(PL_PARTS_WRIST_R)->getWMat2()[3]);
                copyVec(effAng, ang);
                effAng[0] = 0.0f;
                effect_sys.emi_set(EFF_L2_ATTACK, effPos, effAng, NULL, this, cEFF_EFM::EFM_ATK_L2, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                effect_sys.emi_set(EFF_L2_ATTACK_2, effPos, effAng, NULL, this, cEFF_EFM::EFM_ATK_L2, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                plSeReq3D(PL_SE_BANK_PL, SE_HINOTAMA, effPos);
                shotNum--;
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                timer = shotNum;
            }
        }
        break;
    }
}

void cPl05::r1_l2AttackBack()
{
    pl_to_normal();
}

/* An attack in the air; started on the way down, it lifts him a little. */
void cPl05::r1_lAttackJump()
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
}

/* The heavy attack in the air. */
void cPl05::r1_hAttackJump()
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
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
        break;
    case 4: /* landing */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        timer = 0;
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
}

/* Charges up while the button is held and then turns round and round, faster and faster: 2 to 20 turns, one for every
   15 frames of charging. The stick pushes him along (cPl05_Keyck_ryuha0_2). */
void cPl05::r1_Attack_ryuha0()
{
    VEC effAng = {0.0f, 0.0f, 0.0f, 1.0f};

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_NO_FLINCH;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0: /* preparing */
        plFlag |= PLFLG_CAMERA;
        plCameraReq(0, 0);
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        holdState = HOLD_ON;
        holdTime = 20;
        rno2++;
        /* fall through */
    case 1: /* at its end = 2; more than 20 frames without the button would be 4, but the motion ends after 1 */
        plStatus |= PL_STATUS_ATTACK;
        if (cPl05_Keyck_ryuha0_0())
            holdTime--;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (holdTime >= 0)
                    rno2++;
                else
                    rno2 = 4;
            }
        }
        break;
    case 2: /* charging up */
        motion.setMotion(motionPtr, MOT_RYUHA0_TAME, NULL, 0, sequencePtr, MOT_RYUHA0_TAME, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        plPadInputClear();
        effect_sys.emi_set(EFF_RYUHA0_TAME, NULL, effAng, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        holdState = HOLD_ON;
        holdTime = 0;
        timer3 = 0;
        plSeReq2D(PL_SE_BANK_USERYUHA, 0, 0, pos);
        timer4 = 76;
        rno2++;
        /* fall through */
    case 3: /* until the button is let go or the motion ends */
        if (cPl05_Keyck_ryuha0_1())
            holdTime++;
        else
            holdState = HOLD_RELEASED;
        timer3++;
        if (timer3 % 40 == 0)
            effect_sys.emi_set(EFF_RYUHA0_TAME, NULL, effAng, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (--timer4 <= 0) {
            timer4 = 9;
            plSeReq2D(PL_SE_BANK_USERYUHA, 2, 0, pos);
        }
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion())
                holdState = HOLD_FULL;
        }
        if (holdState > HOLD_ON)
            rno2++;
        break;
    case 4: /* the last moment before the turns */
        motion.setMotion(motionPtr, MOT_RYUHA0_READY, NULL, 0, sequencePtr, MOT_RYUHA0_READY, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        effect_sys.emi_set(EFF_RYUHA0_TAME, NULL, effAng, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq2D(PL_SE_BANK_USERYUHA, 4, 0, pos);
        rno2++;
        /* fall through */
    case 5:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 6: /* the turns, their number from the time the button was held */
        motion.setMotion(motionPtr, MOT_RYUHA0_ATTACK, NULL, 0, sequencePtr, MOT_RYUHA0_ATTACK, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        plPadInputClear();
        timer = 0;
        timer = holdTime / 15; /* the number of turns */
        timer = timer < 2 ? 2 : (timer > 20 ? 20 : timer);
        ryuhaSpeed = 1.0f;
        timer3 = 0;
        timer4 = 0;
        effect_sys.emi_set(EFF_RYUHA0_START, NULL, effAng, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plCameraReq(1, 0);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        rno2++;
        /* fall through */
    case 7: /* until all turns are done; the stick pushes him along */
        ryuhaSpeed *= 1.005f;
        plStatus |= PL_STATUS_NO_FLINCH | PL_STATUS_ATTACK;
        if (ryuhaSpeed > 4.0f)
            ryuhaSpeed = 4.0f;
        setPlMotionSpeed(this, ryuhaSpeed);
        timer3++;
        if (timer3 % 19 == 0)
            effect_sys.emi_set(EFF_RYUHA0_LOOP, NULL, effAng, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        cPl05_Keyck_ryuha0_2();
        if (!motStopTimer) {
            if (motion.moveMotion()) {
                timer--;
                timer4++;
                if (timer <= 0) {
                    rno2++;
                } else {
                    int no = timer4 / 5;
                    if (no > 2)
                        no = 2;
                    plSeReq3D(PL_SE_BANK_USERYUHA, no + 6, pos);
                }
            }
        }
        break;
    case 8: /* the way back; still hits up to frame 21 */
        motion.setMotion(motionPtr, MOT_RYUHA0_END, NULL, 0, sequencePtr, MOT_RYUHA0_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        plFlag &= ~PLFLG_CAMERA;
        resetEvtCam();
        plPadInputClear();
        plSeReq3D(PL_SE_BANK_USERYUHA, 9, pos);
        rno2++;
        /* fall through */
    case 9:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* 1 = the button is not held. */
int cPl05::cPl05_Keyck_ryuha0_0()
{
    return (padBit & get_RyuhaBatton(0)) == 0;
}

int cPl05::cPl05_Keyck_ryuha0_1()
{
    return (padBit & get_RyuhaBatton(0)) != 0;
}

/* The stick pushes him along. Returns nothing; the one of cEPl05 does. */
int cPl05::cPl05_Keyck_ryuha0_2()
{
    if (padBit & PL_PAD_BIT_MOVE) {
        VEC move = {0.0f, 0.0f, 0.8f, 1.0f};
        MTX mat;
        f32 dir = Ang_mult_late(Sys.pad[PAD_1].worldAngle, ang[1], 1.0f);

        sceVu0RotMatrixY(mat, unitMat, dir);
        sceVu0ApplyMatrix(move, mat[0], move);
        pushMove[0] += move[0];
        pushMove[2] += move[2];
    }
}

/* Gives up health for the super combo gauge, 50 in every second frame, as long as the button is held, health is left
   and the gauge and its stocks are not full. */
void cPl05::r1_Attack_ryuha1()
{
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_NO_FLINCH;
    switch (rno2) {
    case 0: /* preparing */
        plFlag |= PLFLG_CAMERA;
        plCameraReq(3, 0);
        setAttackType(CPL_ATK_TYPE_RYUHA1);
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        timer4 = 12;
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
            else if (timer4 > 0 && --timer4 <= 0)
                plSeReq2D(PL_SE_BANK_USERYUHA, 0, 0, pos);
        }
        break;
    case 2: /* health for the gauge */
        motion.setMotion(motionPtr, MOT_RYUHA1_LOOP, NULL, 0, sequencePtr, MOT_RYUHA1_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        plPadInputClear();
        timer = 0;
        effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer4 = 52;
        rno2++;
        /* fall through */
    case 3: /* until the button is let go, no health is left or the gauge is full */
        if (!motStopTimer) {
            if (motion.moveMotion())
                effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (cPl05_Keyck_ryuha1_0()) {
            rno2++;
        } else if ((Game.get_pRoom()->gameNonStopCnt & 1) == 0) {
            if (hp >= 2 && !spAdd(50))
                hpSub(50);
            else
                rno2++;
        }
        if (--timer4 <= 0) {
            timer4 = 9;
            plSeReq2D(PL_SE_BANK_USERYUHA, 2, 0, pos);
        }
        break;
    case 4: /* the way back */
        motion.setMotion(motionPtr, MOT_RYUHA1_END, NULL, 0, sequencePtr, MOT_RYUHA1_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        plFlag &= ~PLFLG_CAMERA;
        resetEvtCam();
        resetAttackStep();
        plPadInputClear();
        plSeReq2D(PL_SE_BANK_USERYUHA, 4, 0, pos);
        rno2++;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* 1 = the button is not held. */
int cPl05::cPl05_Keyck_ryuha1_0()
{
    return (padBit & get_RyuhaBatton(1)) == 0;
}

/* An attack with the body (PL_SEQ_EFF_3, frames 84 to 95) that knocks the enemies away; the axe does not hit. */
void cPl05::r1_Attack_ryuha2()
{
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_NO_FLINCH;
    switch (rno2) {
    case 0:
        plFlag |= PLFLG_CAMERA;
        setAttackType(CPL_ATK_TYPE_RYUHA2);
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        rno2++;
        /* fall through */
    case 1: {
        plStatus |= PL_STATUS_ATTACK;
        u32 effSeq = motion.motion[MOTION_HALF_0].seqFlag;
        if (effSeq & PL_SEQ_EFF)
            effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (effSeq & PL_SEQ_EFF_2)
            effect_sys.emi_set(EFF_RYUHA2_2, NULL, NULL, worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (effSeq & PL_SEQ_EFF_3) {
            ATK_CK_WORK work;

            work.param.flag |= ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_ANG_Y;
            work.param.angY = ang[1];
            work.param.zMove = 9.0f;
            pl_AttackCk(&work, 15.0f, getPartsPtr(PL_PARTS_TORSO)->getWMat2()[3], getPartsPtr(PL_PARTS_TORSO)->getWMat2()[3],
                        (CPL_ATK_TYPE)nowAttackType, attackStep, 2);
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
    }
}

/* Charges up while the button is held, 90 frames at most, then attacks with the axe: what comes out of the ground
   goes forward in 2, 3 or 5 steps. */
void cPl05::r1_Attack_ryuha3()
{
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_NO_FLINCH;
    switch (rno2) {
    case 0: /* preparing */
        plFlag |= PLFLG_CAMERA;
        plCameraReq(5, 0);
        setAttackType(CPL_ATK_TYPE_RYUHA3);
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        timer4 = 30;
        rno2++;
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
            else if (timer4 > 0 && --timer4 <= 0)
                plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
        }
        break;
    case 2: /* charging up */
        motion.setMotion(motionPtr, MOT_RYUHA3_TAME, NULL, 0, sequencePtr, MOT_RYUHA3_TAME, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        plPadInputClear();
        timer = 0;
        timer2 = 0;
        timer3 = 0;
        timer4 = 0;
        holdState = HOLD_ON;
        holdTime = 0;
        rno2++;
        /* fall through */
    case 3: /* until the button is let go or the motion ends */
        plStatus |= PL_STATUS_ATTACK;
        if (holdTime % 30 == 0) {
            timer3++;
            for (int i = 0; i < timer3; i++)
                effect_sys.emi_set(EFF_RYUHA3_TAME, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (cPl05_Keyck_ryuha3_0())
            holdTime++;
        else
            holdState = HOLD_RELEASED;
        if (!motStopTimer) {
            if (motion.moveMotion()) {
                holdState = HOLD_FULL;
                holdTime = 90;
            }
            if (--timer4 <= 0) {
                timer4 = GameRnd() % 11 + 20;
                plSeReq3D(PL_SE_BANK_USERYUHA, 6, pos);
            }
        }
        if (holdState > HOLD_ON)
            rno2++;
        break;
    case 4: /* the attack with the axe; hits from frame 14 to 20 */
        motion.setMotion(motionPtr, MOT_RYUHA3_READY, NULL, 0, sequencePtr, MOT_RYUHA3_READY, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plCameraReq(6, 0);
        rno2++;
        /* fall through */
    case 5:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 6: /* it comes out of the ground; how far, from the time the button was held */
        motion.setMotion(motionPtr, MOT_RYUHA3_ATTACK, NULL, 0, sequencePtr, MOT_RYUHA3_ATTACK, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        timer = 0;
        timer = holdTime / 45 + 1; /* the level of the charge: 1 to 3 */
        if (holdState == HOLD_FULL)
            timer = 3;
        switch (timer) { /* the number of steps is one higher; of six the last does nothing */
        case 1:
            timer = 1;
            break;
        case 2:
            timer = 2;
            break;
        case 3:
            timer = 5;
            break;
        default:
            timer = 5;
            break;
        }
        timer3 = 0;
        timer2 = 0;
        timer4 = 7;
        ryuhaSpeed = 1.0f;
        padVibReq(PL_VIB_1, 30, 0, 0x80, 0, 0, NULL);
        plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        rno2++;
        /* fall through */
    case 7: /* every 10 frames one step further */
        plStatus |= PL_STATUS_NO_FLINCH | PL_STATUS_ATTACK;
        if (timer3 % 10 == 0) {
            timer2++;
            if (timer2 <= 5) {
                int effNo[5] = {EFF_RYUHA3_1, EFF_RYUHA3_2, EFF_RYUHA3_3, EFF_RYUHA3_3, EFF_RYUHA3_5};
                VEC hitPos;
                VEC effAng = {0.0f, 0.0f, 0.0f, 1.0f};
                MTX mat;

                hitPos[0] = 0.0f;
                hitPos[1] = 0.0f;
                hitPos[2] = timer2 * 20.0f + 20.0f;
                hitPos[3] = 1.0f;
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixY(mat, mat, ang[1]);
                capVu0ApplyMatrixXYZ(hitPos, mat, hitPos);
                sceVu0AddVector(hitPos, pos, hitPos);
                hitPos[1] = GetPosY(hitPos, ATARI_GROUND_PL);
                if (hitPos[1] == POS_Y_NONE)
                    hitPos[1] = pos[1];
                effAng[1] = GameRand_set_sp1_1() * PI;
                effect_sys.emi_set(effNo[timer2 - 1], hitPos, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                /* it hits at every place it has reached so far, not only at the newest */
                for (int i = 0; i < timer2; i++) {
                    hitPos[0] = 0.0f;
                    hitPos[1] = 0.0f;
                    hitPos[2] = i * 20.0f + 20.0f;
                    hitPos[3] = 1.0f;
                    sceVu0UnitMatrix(mat);
                    sceVu0RotMatrixY(mat, mat, ang[1]);
                    capVu0ApplyMatrixXYZ(hitPos, mat, hitPos);
                    sceVu0AddVector(hitPos, pos, hitPos);
                    ATK_CK_WORK work;
                    work.range = timer2 * 10.0f + 20.0f;
                    if (work.range > 40.0f)
                        work.range = 40.0f;
                    work.no = attackStep;
                    work.type = get_nowAttackType();
                    work.flag = getAtkFlag();
                    work.attr = getAtkAttr();
                    work.se = ATK_CK_WORK::ATK_SE_NONE;
                    work.kind = getAtkKind();
                    work.power = calcAttackPower(&work.attr);
                    work.powerType = getPlPowerType();
                    work.basaraUpTime = 0;
                    Attack_ck(*this, hitPos, hitPos, work);
                    if (timer2 == 1)
                        Attack_ck(*this, pos, pos, work);
                }
            }
        }
        timer3++;
        if (!motStopTimer)
            motion.moveMotion();
        if (timer2 == timer + 1)
            rno2++;
        if (--timer4 <= 0) {
            timer4 = 14;
            plSeReq3D(PL_SE_BANK_USERYUHA, 4, pos);
        }
        break;
    case 8: /* the way back */
        motion.setMotion(motionPtr, MOT_RYUHA3_END, NULL, 0, sequencePtr, MOT_RYUHA3_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        plFlag &= ~PLFLG_CAMERA;
        resetEvtCam();
        resetAttackStep();
        rno2++;
        /* fall through */
    case 9:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

int cPl05::cPl05_Keyck_ryuha3_0()
{
    return (padBit & get_RyuhaBatton(3)) != 0;
}

/* This player has no special attacks 4 to 9. */
void cPl05::r1_Attack_ryuha4()
{
    plStatus |= PL_STATUS_RYUHA;
}

void cPl05::r1_Attack_ryuha5()
{
    plStatus |= PL_STATUS_RYUHA;
}

void cPl05::r1_Attack_ryuha6()
{
    plStatus |= PL_STATUS_RYUHA;
}

void cPl05::r1_Attack_ryuha7()
{
    plStatus |= PL_STATUS_RYUHA;
}

void cPl05::r1_Attack_ryuha8()
{
    plStatus |= PL_STATUS_RYUHA;
}

void cPl05::r1_Attack_ryuha9()
{
    plStatus |= PL_STATUS_RYUHA;
}

/* The start of the super combo; what it does afterwards is in plCk. */
void cPl05::r1_spPrepare()
{
    setAttackType(CPL_ATK_TYPE_SP);
    switch (rno2) {
    case 0:
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        spDown(100);
        plFlag |= PLFLG_CAMERA;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_SP_PREPARE, NULL, 0, sequencePtr, MOT_SP_PREPARE, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_SP_PREPARE, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        effect_sys.emi_set(EFF_SP_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        setSuperComboEnv();
        setSpComboLight(0, 30);
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        timer++;
        plStatus |= PL_STATUS_NO_TURN;
        plFlag |= PLFLG_SP_COMBO;
        if (timer == 112)
            effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (motion.moveMotion() == _Motion::STATE_END) {
            Flg_off(Sys.stopFlag, STOP_ENEMY);
            plFlag &= ~PLFLG_CAMERA;
            resetEvtCam();
            resetAttackStep();
            pl_to_normal();
            plFlag &= ~PLFLG_SP_COMBO;
            spTime = SP_TIME;
            plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
            spLightPower = 1.0f;
            effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
            effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            plSpComboEndProc();
        }
        break;
    }
}

void cPl05::r1_spCombo()
{
}

/* The super combo, for SP_TIME frames: he is free to fight, his attacks are stronger, a light goes with him, and
   every 30 frames a burning rock falls from above. Then the sound of the weapon 3, and whether the weapon is shown. */
void cPl05::plCk()
{
    VEC effPos = {0.0f, 0.0f, 10.0f, 1.0f};
    VEC color = {0.5f, 0.4f, 0.3f, 0.5f};

    if (rno1 != PL_RNO1_EVENT) {
        spTime--;
        spTime = spTime < -1 ? -1 : (spTime > 10000 ? 10000 : spTime);
        if (spTime > 0) {
            spLightPower *= 1.2f;
            plStatus |= PL_STATUS_SP_COMBO;
            if (spLightPower > 6.0f)
                spLightPower = 6.0f;
            f32 *lightPos = getPartsPtr(PL_PARTS_ROOT)->getWMat2()[3];
            WorldLight.SetPointLight(1, lightPos, 200.0f, color, spLightPower);
            if ((u32)Game.get_pRoom()->gameNonStopCnt % 30 == 0) {
                VEC effAng;

                copyVec(effPos, getWMat2()[3]);
                effPos[1] += 100.0f;
                copyVec(effAng, ang);
                effAng[0] = Adjust_theta(Rand_set_sp0_1() * (PI / 6.0f) + 50.0f * (PI / 180.0f));
                effAng[1] = Adjust_theta(effAng[1] + Rand_set_sp1_1() * (PI / 4.0f));
                effect_sys.emi_set(EFF_COM_HINOTAMA, effPos, effAng, NULL, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                plSeReq3D(PL_SE_BANK_PL, SE_HINOTAMA, effPos);
            }
            set_SpStatData_1(SP_STAT_ATK, 1000.0f);
        } else {
            spLightPower *= 0.8f;
            if (spLightPower != 0.0f) {
                if (spLightPower < 1.0f) {
                    WorldLight.KillPointLight(1);
                    retSpComboLight(1);
                    spLightPower = 0.0f;
                } else {
                    f32 *lightPos = getPartsPtr(PL_PARTS_ROOT)->getWMat2()[3];
                    WorldLight.SetPointLight(1, lightPos, 200.0f, color, spLightPower);
                }
            }
            if (spTime == 0) {
                effect_sys.eff_del(EFF_SP_BODY, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PL_PARTS_ROOT)->worldMat, NULL, 0);
                if (!(plFlag & PLFLG_UMA_RYUHA) && !(plFlag & PLFLG_UMA_SP))
                    effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
                effect_sys.emi_set(EFF_SP_END, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
            }
        }
    }
    if (nowDamage > 0 && (plStatusOld & PL_STATUS_RYUHA) && preAttackType == CPL_ATK_TYPE_RYUHA0)
        plSeReq3D(PL_SE_BANK_USERYUHA, 10, pos);
    if (wepKind == WEP_KIND_SOUND && (u32)Game.get_pRoom()->gameNonStopCnt % 33 == 0)
        SndSE.seReq3D(get_plSeBankNo(PL_SE_BANK_WEP), 17, pos, 0, 0, 0, 0);
    if (motion.motion[MOTION_HALF_0].seqFlag & PL_SEQ_WEP_HIDE) {
        if (plWep[0]->state & cObj::OBJ_SHOW)
            effect_sys.eff_disp(0, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, plWep[0]);
        plWep[0]->Hide();
    } else {
        if (!(plWep[0]->state & cObj::OBJ_SHOW))
            effect_sys.eff_disp(1, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, plWep[0]);
        plWep[0]->Show();
    }
}
