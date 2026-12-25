/* Itsuki ("Puff" in the English texts): fights with a large hammer, for a while also with bare hands, and with snowballs and snowmen. */
#include "cObj.h"
#include "cPl08.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "caplib.h"
#include "global.h"
#include "main.h"

/* The motions of this player (the common ones: PL_MOT); BARE: without the weapon */
enum
{
    MOT_RYUHA0 = 130,
    MOT_RYUHA0_END = 131,
    MOT_RYUHA1 = 140,
    MOT_BARE_L_ATTACK = 147, /* two for each step, as in PL_MOT_L_ATTACK */
    MOT_BARE_L_ATTACK_2 = 149,
    MOT_BARE_L_ATTACK_3 = 151,
    MOT_BARE_L_ATTACK_4 = 153,
    MOT_BARE_L_ATTACK_5 = 155, /* steps 5, 6 and 7 */
    MOT_BARE_L_ATTACK_5_BACK = 156,
    MOT_BARE_L_ATTACK_8 = 161,
    MOT_BARE_L_ATTACK_JUMP = 162,
    MOT_BARE_H_ATTACK_JUMP = 163,
    MOT_BARE_H_ATTACK_JUMP_LOOP = 164,
    MOT_BARE_H_ATTACK_JUMP_LAND = 165,
    MOT_RYUHA1_END = 166, /* she takes the weapon out again */
    MOT_FORGET = 167,     /* she looks for the weapon that she does not have */
    MOT_168 = 168,        /* r1_Attack_ryuha1() has an effect for it, but nothing starts it; it is in her motion file */
    MOT_RYUHA2 = 170,
    MOT_RYUHA4 = 180,
    MOT_RYUHA4_2 = 181,
    MOT_RYUHA4_3 = 182,
    MOT_RYUHA3 = 190,
    MOT_RYUHA3_2 = 191,
    MOT_RYUHA3_3 = 192,
    MOT_RYUHA5 = 200,
    MOT_RYUHA5_LOOP = 201,
    MOT_RYUHA5_END = 202
};

/* The effects */
enum
{
    EFF_WEP3_R = 0x65,
    EFF_WEP_OFF = 0xE3,
    EFF_BARE_L_ATTACK_5 = 0x217,
    EFF_RYUHA0_WEP = 0x21A,
    EFF_RYUHA0 = 0x21B,
    EFF_BARE_L_ATTACK = 0x21C,
    EFF_BARE_L_ATTACK_8 = 0x21E,
    EFF_BARE_RUN = 0x21F,
    EFF_RYUHA3_WEP5 = 0x242,
    EFF_H_ATTACK_JUMP_WEP = 0x28F,
    EFF_RYUHA0_ATTACK = 0x2B0,
    EFF_RYUHA1 = 0x2B1,
    EFF_RYUHA1_WEP = 0x2B2,
    EFF_WEP_L = 0x2B3,
    EFF_WEP_R = 0x2B4,
    EFF_GROUND_HIT = 0x2B5,
    EFF_RYUHA4 = 0x2B6,
    EFF_RYUHA3 = 0x2B7,
    EFF_L_ATTACK_8_WATER = 0x32C,
    EFF_L_ATTACK_8 = 0x32D,
    EFF_L_ATTACK_4_WATER = 0x32E,
    EFF_L_ATTACK_4 = 0x32F,
    EFF_RYUHA2 = 0x347,
    EFF_BARE_GROUND_HIT = 0x349,
    EFF_BARE_GROUND_HIT_WATER = 0x34A,
    EFF_GROUND_HIT_WATER = 0x34B,
    EFF_BARE_H_ATTACK_JUMP = 0x352,
    EFF_FORGET = 0x355,
    EFF_168 = 0x3A9,
    EFF_SP_COMBO_BODY = 0x3AB,
    EFF_SP_COMBO = 0x3AC,
    EFF_SP_COMBO_WEP = 0x3AD,
    EFF_SP_COMBO_WRIST = 0x3AE,
    EFF_SP_COMBO_4 = 0x3AF,
    EFF_RYUHA5 = 0x3B5,
    EFF_RYUHA5_START = 0x410,
    EFF_WEP2 = 0x49A,
    EFF_WEP4 = 0x49B,
    EFF_WEP5 = 0x49C,
    EFF_WEP2_R = 0x4B1,
    EFF_WEP2_L = 0x4B2,
    EFF_WEP3_L = 0x4CC
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_BARE_RUN = 5,
    SE_BARE_STEP_L = 8,
    SE_BARE_STEP_R = 9,
    SE_BARE_L_ATTACK = 22,
    SE_BARE_L_ATTACK_5 = 23,
    SE_BARE_L_ATTACK_8 = 24,
    SE_BARE_H_ATTACK_JUMP = 25
};

/* The player's own bits of the sequences (the common ones: PL_SEQ) */
enum
{
    SEQ_NO_WEP_EFF = 0x1000000, /* no effect on the weapon in this frame */
    SEQ_WEP_SHOW = 0x10000000,
    SEQ_BARE_STEP_R = 0x20000000, /* MOT_BARE_RUN: the foot touches the ground */
    SEQ_BARE_STEP_L = 0x40000000
};

enum
{
    BARE_HAND_TIME = 1000,
    THROW_MAX = 6
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_DM_CNT, 3.0f, 0.14f, 3.0f, 0.14f, 0.0f, 0.0f, 0, 20}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0, 1}
};

cPl08::cPl08()
{
}

cPl08::~cPl08()
{
}

void cPl08::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;

    get_CreateWepData(id0, id1, isEmPl);
    if (id0 != WEP_NONE) {
        get_pPlWep()[0] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, isEmPl));
        plWep[0]->zanzouOn = 1;
        plWep[0]->wepNo = 0;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
        plWep[1]->zanzouOn = 1;
        plWep[1]->wepNo = 1;
    }
}

/* Where her attacks differ from what commonInitialize() has set. The special attacks 1, 3, 4 and 5 hit allies too, but
   without damage. Weapon 1 is hidden at first. */
void cPl08::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 2;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA5][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_L2][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_L2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        if (!(emflg & EMFLG_ENEMY)) {
            attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_RYUHA5][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        } else {
            attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_RYUHA5][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        }
        attackFlag[CPL_ATK_TYPE_RYUHA0][0] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
    }
    attackKind[CPL_ATK_TYPE_L][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][3] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][4] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][5] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][6] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_L][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_JUMP_L][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_SIRI_MOTI;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA4][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA4][2] = ATK_CK_WORK::ATK_KIND_SIRI_MOTI;
    attackKind[CPL_ATK_TYPE_RYUHA5][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_L2][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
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
    ryuhaHitSe[0][0].bank = PL_SE_BANK_WEP;
    ryuhaHitSe[0][0].no = 8;
    ryuhaHitSe[0][1].bank = PL_SE_BANK_WEP;
    ryuhaHitSe[0][1].no = 8;
    ryuhaHitSe[1][0].bank = PL_SE_BANK_WEP;
    ryuhaHitSe[1][0].no = 8;
    ryuhaHitSe[3][0].bank = PL_SE_BANK_WEP;
    ryuhaHitSe[3][0].no = 8;
    ryuhaHitSe[3][1].bank = PL_SE_BANK_WEP;
    ryuhaHitSe[3][1].no = 8;
    ryuhaHitSe[4][0].bank = PL_SE_BANK_WEP;
    ryuhaHitSe[4][0].no = 8;
    ryuhaHitSe[4][1].bank = PL_SE_BANK_WEP;
    ryuhaHitSe[4][1].no = 8;
    ryuhaHitSe[4][2].bank = PL_SE_BANK_WEP;
    ryuhaHitSe[4][2].no = 8;
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
    plWep[1]->Hide();
    wepEffStep = WEP_EFF_NONE;
    runSeOn = 0;
}

void cPl08::Release()
{
    commonRelease();
    bareHand = BARE_HAND_OFF;
}

void cPl08::r0_init()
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

/* Eight attacks, with the hammer or with bare hands (bareHand); with bare hands the steps 5 to 7 have the same
   motion. The last one hits allies too, with bare hands without damage. */
void cPl08::r1_lAttack()
{
    ATK_CK_WORK work;

    plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_L);
    switch (rno2) {
    case 0: {
        int motionNo;
        setlAtkStep();
        if (bareHand) {
            motionNo = MOT_BARE_L_ATTACK + attackStep * 2;
            if (get_attackStep() == 4 || get_attackStep() == 5 || get_attackStep() == 6)
                motionNo = MOT_BARE_L_ATTACK_5;
        } else {
            motionNo = PL_MOT_L_ATTACK + attackStep * 2;
        }
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        attackStep++;
        rno2 = 1;
        plPadInputClear();
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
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
            if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_4 && motFramePassCheck(26.0f) == 1) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_L_ATTACK_4_WATER, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                else
                    effect_sys.emi_set(EFF_L_ATTACK_4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_8 && motFramePassCheck(36.0f) == 1) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_L_ATTACK_8_WATER, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                else
                    effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK) {
                if (frameCnt % 5 == 0)
                    plSeReq3D(PL_SE_BANK_PL, SE_BARE_L_ATTACK, pos);
                if (frameCnt % 2 == 0)
                    effect_sys.emi_set(EFF_BARE_L_ATTACK, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_2) {
                if (frameCnt % 5 == 0)
                    plSeReq3D(PL_SE_BANK_PL, SE_BARE_L_ATTACK, pos);
                if (frameCnt % 2 == 0)
                    effect_sys.emi_set(EFF_BARE_L_ATTACK, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_3) {
                if (frameCnt % 5 == 0)
                    plSeReq3D(PL_SE_BANK_PL, SE_BARE_L_ATTACK, pos);
                if (frameCnt % 2 == 0)
                    effect_sys.emi_set(EFF_BARE_L_ATTACK, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_4 && frameCnt % 2 == 0)
                effect_sys.emi_set(EFF_BARE_L_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (attackStep == 5 && motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_5 && frameCnt % 2 == 0) {
                effect_sys.emi_set(EFF_BARE_L_ATTACK_5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq3D(PL_SE_BANK_PL, SE_BARE_L_ATTACK_5, pos);
            }
            if (attackStep == 6 && motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_5 && frameCnt % 2 == 0) {
                effect_sys.emi_set(EFF_BARE_L_ATTACK_5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq3D(PL_SE_BANK_PL, SE_BARE_L_ATTACK_5, pos);
            }
            if (attackStep == 7 && motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_5 && frameCnt % 2 == 0) {
                plSeReq3D(PL_SE_BANK_PL, SE_BARE_L_ATTACK_5, pos);
                effect_sys.emi_set(EFF_BARE_L_ATTACK_5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_L_ATTACK_8) {
                if (motFramePassCheck(1.0f) == 1)
                    plSeReq3D(PL_SE_BANK_PL, SE_BARE_L_ATTACK_8, pos);
                if (motFramePassCheck(32.0f) == 1) {
                    attackFlag[CPL_ATK_TYPE_L][7] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
                    if (check_EmPl() != 1)
                        attackFlag[CPL_ATK_TYPE_L][7] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
                    else
                        attackFlag[CPL_ATK_TYPE_L][7] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
                    effect_sys.emi_set(EFF_BARE_L_ATTACK_8, NULL, NULL, worldMat, this,
                                       0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
            } else {
                attackFlag[CPL_ATK_TYPE_L][7] = 0;
            }
        }
        break;
    }
}

void cPl08::r1_lAttackBack()
{
    switch (rno2) {
    case 0: {
        int motionNo;
        resetWepMove();
        if (bareHand) {
            motionNo = MOT_BARE_L_ATTACK + 1 + (attackStep - 1) * 2;
            if (get_attackStep() == 5 || get_attackStep() == 6 || get_attackStep() == 7)
                motionNo = MOT_BARE_L_ATTACK_5_BACK;
        } else {
            motionNo = PL_MOT_L_ATTACK_BACK + (attackStep - 1) * 2;
        }
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        rno2 = 1;
    }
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

/* She throws a snowball that rolls over the ground (cTobiBase::Pl08_snowball_move). */
void cPl08::r1_l2Attack()
{
    setAttackType(CPL_ATK_TYPE_L2);
    plStatus |= PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        motion.setMotion(getMotionPtr(), MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.getSeqFlag(MOTION_HALF_0);
            checkPadChangeAction(&seq);
        }
        if (motFramePassCheck(29.0f) == 1) {
            TOBI_ATTACK_DATA data;
            MTX mat;

            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL08_SNOWBALL, this, PL_PARTS_HAND_R);
            if (tobiNo >= 0) {
                mat = getPartsPtr(PL_PARTS_HAND_L)->worldMat[0];
                data.mat = mat;
                set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                TobiCtrl.Tobi_Control(tobiNo, mat);
                TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
            }
            tobiNo = TOBI_NONE;
        }
        break;
    }
}

void cPl08::r1_l2AttackBack()
{
    pl_to_normal();
}

/* An attack in the air; without the hammer she throws a small snowball with each hand, first the left one. */
void cPl08::r1_lAttackJump()
{
    ATK_CK_WORK work;

    if (bareHand) {
        switch (rno2) {
        case 0:
            motion.setMotion(motionPtr, MOT_BARE_L_ATTACK_JUMP, NULL, 0, sequencePtr, MOT_BARE_L_ATTACK_JUMP, 0.0f, 0.0f,
                             0);
            resetWepMove();
            plPadInputClear();
            setAttackType(CPL_ATK_TYPE_JUMP_L);
            attackStep++;
            rno2 = 1;
            if (plStatusOld & PL_STATUS_JUMP_D) {
                gravity = gravityDef;
                speedY = jumpSpeed * 0.25f;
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
                TOBI_ATTACK_DATA data;
                MTX mat;
                VEC ofs = {0.0f, 0.0f, 8.0f, 1.0f};
                /* each snowball flies steeply down in front of her */
                VEC target;
                if (motFramePassCheck(10.0f) == 1) {
                    sceVu0RotMatrixY(mat, unitMat, ang[1]);
                    sceVu0ApplyMatrix(target, mat[0], ofs);
                    target[0] = pos[0] + target[0];
                    target[1] = pos[1] + target[1] - 20.0f;
                    target[2] = pos[2] + target[2];
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL08_JSB, this, PL_PARTS_HAND_L);
                    mat = getPartsPtr(PL_PARTS_HAND_L)->worldMat[0];
                    data.mat = mat;
                    set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                    TobiCtrl.Tobi_Control(tobiNo, mat);
                    TobiCtrl.Tobi_Shot(tobiNo, data, &target);
                    tobiNo = TOBI_NONE;
                }
                if (motFramePassCheck(23.0f) == 1) {
                    sceVu0RotMatrixY(mat, unitMat, ang[1]);
                    sceVu0ApplyMatrix(target, mat[0], ofs);
                    target[0] = pos[0] + target[0];
                    target[1] = pos[1] + target[1] - 20.0f;
                    target[2] = pos[2] + target[2];
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL08_JSB, this, PL_PARTS_HAND_R);
                    mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                    data.mat = mat;
                    set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                    TobiCtrl.Tobi_Control(tobiNo, mat);
                    TobiCtrl.Tobi_Shot(tobiNo, data, &target);
                    tobiNo = TOBI_NONE;
                }
                if (attackStep > 8)
                    attackStep = 8;
                set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
                if (plFlag & PLFLG_GROUND)
                    setRno12(PL_RNO1_JUMP_LAND, 0);
            }
            break;
        }
    } else {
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
}

/* She jumps up a little more and comes down with a heavy attack; without the hammer she hits with the snowman on her left hand (wep1On). */
void cPl08::r1_hAttackJump()
{
    ATK_CK_WORK work;
    int motionNo;

    switch (rno2) {
    case 0: /* preparing: a little up once more */
        if (bareHand) {
            motionNo = MOT_BARE_H_ATTACK_JUMP;
            effect_sys.emi_set(EFF_BARE_H_ATTACK_JUMP, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        } else {
            motionNo = PL_MOT_H_ATTACK_JUMP;
        }
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, 0);
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        attackStep++;
        speedY = jumpSpeed / 5.0f;
        gravity = gravityDef / 5.4f;
        plStatus |= PL_STATUS_JUMP_U;
        plStatus &= ~PL_STATUS_JUMP_D;
        plStatusOld &= ~PL_STATUS_JUMP_D;
        plPadInputClear();
        if (bareHand)
            plSeReq3D(PL_SE_BANK_PL, SE_BARE_H_ATTACK_JUMP, pos);
        rno2 = 1;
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
        if (bareHand) {
            motionNo = MOT_BARE_H_ATTACK_JUMP_LOOP;
            wep1On = 1;
        } else {
            motionNo = PL_MOT_H_ATTACK_JUMP_LOOP;
        }
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_LOOP);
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
        if (bareHand)
            motionNo = MOT_BARE_H_ATTACK_JUMP_LAND;
        else
            motionNo = PL_MOT_H_ATTACK_JUMP_LAND;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        timer = 0;
        if (!bareHand) {
            if (floorFlag & FLOOR_WATER)
                effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            else
                effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        } else {
            if (floorFlag & FLOOR_WATER)
                effect_sys.emi_set(EFF_BARE_GROUND_HIT_WATER, NULL, NULL, worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            else
                effect_sys.emi_set(EFF_BARE_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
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
        if (motFramePassCheck(20.0f) == 1) {
            if (bareHand) {
                wep1On = 0;
                effect_sys.emi_set(EFF_H_ATTACK_JUMP_WEP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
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

/* Two attacks with the hammer (frames 15 to 28 and 45 to 54); the second one, attackStep 2, knocks the enemies away. */
void cPl08::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    if (bareHand) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0: /* the attacks */
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (motFramePassCheck(8.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(16.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(26.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(36.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(50.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(43.0f) == 1)
            attackStep = 2;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        break;
    case 2: /* the way back */
        motion.setMotion(motionPtr, MOT_RYUHA0_END, NULL, 0, sequencePtr, MOT_RYUHA0_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    case 4: /* never reached */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* She puts the hammer away, which also hits (frames 45 to 109), and fights with bare hands, or she takes it out again. */
void cPl08::r1_Attack_ryuha1()
{
    u8 no = 0;
    f32 blend = 0.0f;

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    if (bareHand > BARE_HAND_ON) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0:
        if (bareHand == BARE_HAND_ON) {
            no = MOT_RYUHA1_END;
            bareHand = BARE_HAND_OFF;
            bareHandCount = 0;
            wep0Off = 0;
        } else if (bareHand == BARE_HAND_OFF) {
            no = MOT_RYUHA1;
            bareHand = BARE_HAND_ON;
            bareHandCount = BARE_HAND_TIME;
            wep0Off = 1;
            blend = 10.0f;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, blend, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        throwNum = 0;
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_168 && motFramePassCheck(22.0f) == 1)
            effect_sys.emi_set(EFF_168, NULL, NULL, getPartsPtr(PL_PARTS_NECK)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA1) {
            if (motFramePassCheck(70.0f) == 1)
                effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(75.0f) == 1)
                effect_sys.emi_set(EFF_RYUHA1_WEP, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(110.0f) == 1) {
                wep0Off = 0;
                /* a slip: plCk() starts these three with EFF_KIND_0, so they are not found */
                effect_sys.eff_del(EFF_WEP2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                effect_sys.eff_del(EFF_WEP4, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                effect_sys.eff_del(EFF_WEP5, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                effect_sys.eff_del(EFF_RYUHA1_WEP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, this,
                                   0);
                effect_sys.emi_set(EFF_WEP_OFF, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        break;
    }
}

/* The hammer stays away until the time is over; then she takes it out as soon as her action allows it. */
void cPl08::sude_end_check()
{
    plWep[0]->subKind = 1;
    if (bareHand && --bareHandCount == 0) {
        bareHandCount = 1;
        if (rno1 < PL_RNO1_ATK_HAJIKARE || rno1 == PL_RNO1_KAIHI || rno1 == PL_RNO1_L_ATTACK
            || rno1 == PL_RNO1_L_ATTACK_BACK) {
            bareHandCount = 0;
            setRno12(PL_RNO1_RYUHA1, 0);
        }
    }
}

/* The snowball of r1_l2Attack(). */
void cPl08::r1_Attack_ryuha2()
{
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        motion.setMotion(getMotionPtr(), MOT_RYUHA2, NULL, 0, getSequencePtr(), MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL08_SNOWBALL, this, PL_PARTS_HAND_R);
        effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(29.0f) == 1) {
            TOBI_ATTACK_DATA data;
            MTX mat;

            mat = getPartsPtr(PL_PARTS_HAND_L)->worldMat[0];
            data.mat = mat;
            set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
            TobiCtrl.Tobi_Control(tobiNo, mat);
            TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
            tobiNo = TOBI_NONE;
        }
        break;
    }
}

/* A heavy attack: first it knocks the enemies away, then those who are near fall on their bottoms (attackStep 2). */
void cPl08::r1_Attack_ryuha3()
{
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    if (bareHand) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (wepKind == 5 && motFramePassCheck(20.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA3_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case 2: /* the attack */
        motion.setMotion(motionPtr, MOT_RYUHA3_2, NULL, 0, sequencePtr, MOT_RYUHA3_2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        rno2++;
        /* fall through */
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (motFramePassCheck(50.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            padVibReq(PL_VIB_1, 20, 0, 0x80, 0, 0, NULL);
        }
        if (motFramePassCheck(53.0f) == 1)
            attackStep = 2;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        break;
    case 4: /* the way back */
        motion.setMotion(motionPtr, MOT_RYUHA3_3, NULL, 0, sequencePtr, MOT_RYUHA3_3, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        if (wepKind == 5)
            effect_sys.emi_set(EFF_RYUHA3_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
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

/* The first attacks throw the enemies up; then the ground shakes, and the enemies in a wide area fall on their bottoms (attackStep 3). */
void cPl08::r1_Attack_ryuha4()
{
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    if (bareHand) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* the attacks; the ground shakes at frame 25 */
        motion.setMotion(motionPtr, MOT_RYUHA4_2, NULL, 0, sequencePtr, MOT_RYUHA4_2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA4);
        if (motFramePassCheck(20.0f) == 1)
            attackStep = 2;
        if (motFramePassCheck(25.0f) == 1) {
            attackStep = 3;
            CamWork.ReqExpl(15);
        }
        if (motFramePassCheck(23.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            padVibReq(PL_VIB_1, 20, 0, 0x80, 0, 0, NULL);
        }
        break;
    case 4: /* the way back */
        motion.setMotion(motionPtr, MOT_RYUHA4_3, NULL, 0, sequencePtr, MOT_RYUHA4_3, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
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

/* She throws one snowman after the other to random positions in front of her, up to 320 away and 30 degrees to the side. */
void cPl08::r1_Attack_ryuha5()
{
    setAttackType(CPL_ATK_TYPE_RYUHA5);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    if (bareHand) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA5, NULL, 0, sequencePtr, MOT_RYUHA5, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        throwNum = 0;
        throwSeCnt = 0;
        plPadInputClear();
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (motFramePassCheck(35.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA5_START, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case 2: /* the next round of throws */
        motion.setMotion(motionPtr, MOT_RYUHA5_LOOP, NULL, 0, sequencePtr, MOT_RYUHA5_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA5_START, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 3: /* a throw every 6 frames; seven rounds */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (throwNum == THROW_MAX) {
                    rno2++;
                } else {
                    if (throwNum == 0)
                        plSeReq3D(PL_SE_BANK_USERYUHA, 11, pos);
                    if (throwNum == 4)
                        plSeReq3D(PL_SE_BANK_USERYUHA, 11, pos);
                    throwNum++;
                    rno2 = 2;
                }
            }
        }
        if (frameCnt % 6 == 0) {
            TOBI_ATTACK_DATA data;
            MTX mat;
            VEC ofs = {0.0f, 0.0f, 0.0f, 1.0f};
            VEC target;

            ofs[2] = (int)GameRnd() % 300 + 20;
            f32 dir = ang[1];
            dir = Adjust_theta(dir + ((int)(GameRnd() % 60) - 30) * (PI / 180.0f));
            sceVu0RotMatrixY(mat, unitMat, dir);
            sceVu0ApplyMatrix(target, mat[0], ofs);
            target[0] = pos[0] + target[0];
            target[1] = pos[1] + target[1];
            target[2] = pos[2] + target[2];
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL08_SNOWMAN, this, PL_PARTS_NECK);
            mat = worldMat[0];
            mat[3][1] += 40.0f;
            data.mat = mat;
            set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
            TobiCtrl.Tobi_Control(tobiNo, mat);
            TobiCtrl.Tobi_Shot(tobiNo, data, &target);
            tobiNo = TOBI_NONE;
            throwSeCnt++;
            if (throwSeCnt == 3) {
                throwSeCnt = 0;
                plSeReq3D(PL_SE_BANK_USERYUHA, 2, target);
            }
            u8 cnt = throwSeCnt; /* FAKE: not used. Something without an effect stood behind the if, a value that was read or a test; which one is not known */
        }
        if (frameCnt % 4 == 0)
            effect_sys.emi_set(EFF_RYUHA5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case 4: /* the way back */
        motion.setMotion(motionPtr, MOT_RYUHA5_END, NULL, 0, sequencePtr, MOT_RYUHA5_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
}

/* She takes the hammer out again and attacks; the last attack, attackStep 2, knocks the enemies away. When she always
   fights with bare hands, she only looks for the hammer. */
void cPl08::r1_spCombo()
{
    setAttackType(CPL_ATK_TYPE_SP);
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    ckPlFlagBits |= CK_SP_COMBO;
    if (bareHand == BARE_HAND_ALWAYS) {
        switch (rno2) {
        case 0:
            motion.setMotion(motionPtr, MOT_FORGET, NULL, 0, sequencePtr, MOT_FORGET, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE);
            plPadInputClear();
            attackStep = 1;
            wep1On = 0;
            Flg_on(Sys.stopFlag, STOP_ENEMY);
            rno2++;
            /* fall through */
        case 1:
            if (!motStopTimer) {
                if (motion.moveMotion() == _Motion::STATE_END) {
                    ckPlFlagBits &= ~CK_SP_COMBO;
                    plSpComboEndProc();
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
                    pl_to_normal();
                }
            }
            if (motFramePassCheck(14.0f) == 1)
                effect_sys.emi_set(EFF_FORGET, NULL, NULL, getPartsPtr(PL_PARTS_HEAD)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            break;
        }
    } else {
        bareHand = BARE_HAND_OFF;
        bareHandCount = 0;
        plWep[0]->subKind = 0;
        switch (rno2) {
        case 0:
            motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE);
            plPadInputClear();
            attackStep = 1;
            plFlag |= PLFLG_COMBO_TIMER_STOP;
            effect_sys.emi_set(EFF_SP_COMBO_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO_WRIST, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_L)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO_4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            wep1On = 0;
            Flg_on(Sys.stopFlag, STOP_ENEMY);
            Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
            rno2++;
            /* fall through */
        case 1:
            if (!motStopTimer) {
                if (motion.moveMotion() == _Motion::STATE_END) {
                    ckPlFlagBits &= ~CK_SP_COMBO;
                    effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
                    effect_sys.eff_del(EFF_SP_COMBO_BODY, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
                    plSpComboEndProc();
                    pl_to_normal();
                }
            }
            if (motFramePassCheck(42.0f) == 1)
                Flg_off(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(107.0f) == 1)
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
            if (motFramePassCheck(623.0f) == 1)
                attackStep = 2;
            if (motFramePassCheck(14.0f) == 1)
                effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(100.0f) == 1)
                effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
            if (motFramePassCheck(100.0f) == 1)
                effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(737.0f) == 1)
                effect_sys.emi_set(EFF_SP_COMBO_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
            if (motFramePassCheck(690.0f) == 1)
                Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
            if (motFramePassCheck(680.0f) == 1)
                Flg_on(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(768.0f) == 1)
                Flg_off(Sys.stopFlag, STOP_ENEMY);
            break;
        }
    }
}

/* A special attack that needs the hammer, without it. */
void cPl08::r1_Attack_forget()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_FORGET, NULL, 0, sequencePtr, MOT_FORGET, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        motion.moveMotion();
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(14.0f) == 1)
            effect_sys.emi_set(EFF_FORGET, NULL, NULL, getPartsPtr(PL_PARTS_HEAD)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    }
}

/* What each frame needs: running without the hammer, what changes without it, which weapon is shown, and the effects on it. */
void cPl08::plCk()
{
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    plWep[0]->subKind = 0;
    if (equipFlag & PL_EQUIPFLG_BARE_HAND)
        bareHand = BARE_HAND_ALWAYS;
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_BARE_RUN) {
        if (frameCnt % 7 == 0)
            effect_sys.emi_set(EFF_BARE_RUN, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (seqCallfreeChk(seq, SEQ_BARE_STEP_R))
            plSeReq3D(PL_SE_BANK_PL, SE_BARE_STEP_R, pos);
        if (seqCallfreeChk(seq, SEQ_BARE_STEP_L))
            plSeReq3D(PL_SE_BANK_PL, SE_BARE_STEP_L, pos);
        if (!runSeOn) {
            runSeOn = 1;
            plSeReq3D(PL_SE_BANK_PL, SE_BARE_RUN, pos);
        }
    } else {
        runSeOn = 0;
    }
    if (bareHand == BARE_HAND_ALWAYS) {
        set_SpStatData_1(SP_STAT_NO_DEFENCE, 0.0f);
        plWep[0]->subKind = 1;
        plFlag |= PLFLG_NO_WEP_ATTR;
        plStatus |= PL_STATUS_NO_GUARD;
        plFlag |= PLFLG_NO_UMA;
        ckPlFlagBits |= PL_CK_RYUHA1;
        attackFlag[CPL_ATK_TYPE_L][0] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][1] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][2] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][3] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][4] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][5] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][6] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][7] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
    } else if (bareHand == BARE_HAND_ON) {
        sude_end_check();
        set_SpStatData_1(SP_STAT_NO_DEFENCE, 0.0f);
        plFlag |= PLFLG_NO_WEP_ATTR;
        plStatus |= PL_STATUS_NO_GUARD;
        plFlag |= PLFLG_NO_UMA | PLFLG_NO_RYUHA;
        ckPlFlagBits |= PL_CK_RYUHA1;
        attackFlag[CPL_ATK_TYPE_L][0] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][1] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][2] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][3] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][4] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][5] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][6] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][7] |= ATK_CK_WORK::ATK_FLAG_NO_MARK;
    } else {
        plFlag &= ~PLFLG_NO_WEP_ATTR;
        plStatus &= ~PL_STATUS_NO_GUARD;
        plFlag &= ~PLFLG_NO_UMA;
        plFlag &= ~PLFLG_NO_RYUHA;
        ckPlFlagBits &= ~PL_CK_RYUHA1;
        attackFlag[CPL_ATK_TYPE_L][0] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][1] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][2] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][3] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][4] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][5] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][6] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        attackFlag[CPL_ATK_TYPE_L][7] &= ~ATK_CK_WORK::ATK_FLAG_NO_MARK;
        if (wepKind != 5) {
            if (seq & PL_SEQ_ATK_R_EFF) {
                if (wepEffStep == WEP_EFF_NONE) {
                    wepEffStep = WEP_EFF_R;
                    if (get_WepKind() == 2 || get_WepKind() == 4)
                        effect_sys.emi_set(EFF_WEP2_R, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    else if (get_WepKind() == 3)
                        effect_sys.emi_set(EFF_WEP3_R, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    else
                        effect_sys.emi_set(EFF_WEP_R, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
            } else if (wepEffStep == WEP_EFF_R) {
                wepEffStep = WEP_EFF_NONE;
                if (get_WepKind() == 2 || get_WepKind() == 4)
                    effect_sys.eff_del(EFF_WEP2_R, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
                else if (get_WepKind() == 3)
                    effect_sys.eff_del(EFF_WEP3_R, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
                else
                    effect_sys.eff_del(EFF_WEP_R, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
            }
            if (seq & PL_SEQ_ATK_L_EFF) {
                if (wepEffStep == WEP_EFF_NONE) {
                    wepEffStep = WEP_EFF_L;
                    if (get_WepKind() == 2 || get_WepKind() == 4)
                        effect_sys.emi_set(EFF_WEP2_L, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    else if (get_WepKind() == 3)
                        effect_sys.emi_set(EFF_WEP3_L, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    else
                        effect_sys.emi_set(EFF_WEP_L, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, this,
                                           0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
            } else if (wepEffStep == WEP_EFF_L) {
                wepEffStep = WEP_EFF_NONE;
                if (get_WepKind() == 2 || get_WepKind() == 4)
                    effect_sys.eff_del(EFF_WEP2_L, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
                else if (get_WepKind() == 3)
                    effect_sys.eff_del(EFF_WEP3_L, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
                else
                    effect_sys.eff_del(EFF_WEP_L, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, this, 0);
            }
        }
    }
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA1) {
        if (!wep0Off) {
            if (!bareHand)
                plWep[0]->Show();
            else
                plWep[0]->Hide();
        }
    } else {
        if (bareHand)
            plWep[0]->Hide();
        else
            plWep[0]->Show();
    }
    if (nowDamage)
        wep1On = 0;
    if (wep1On) {
        if (motion.getMotionNo(MOTION_HALF_0) != MOT_BARE_H_ATTACK_JUMP_LOOP
            && motion.getMotionNo(MOTION_HALF_0) != MOT_BARE_H_ATTACK_JUMP_LAND)
            wep1On = 0;
    }
    if (wep1On)
        plWep[1]->Show();
    else
        plWep[1]->Hide();
    if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_TAME) {
        plWep[0]->Hide();
        plWep[1]->Show();
    }
    if (rno1 == PL_RNO1_EVENT)
        plWep[1]->Hide();
    if (seqCallfreeChk(seq, SEQ_WEP_SHOW))
        plWep[0]->Show();
    if (motion.motion[MOTION_HALF_0].motionNo != MOT_RYUHA1)
        wep0Off = 0;
    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (!seqCallfreeChk(seq, SEQ_NO_WEP_EFF)) {
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA1) {
            if (!wep0Off && !bareHand) {
                if (wepKind == 2 && frameCnt % 3 == 0)
                    effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                                       EFF_CORE_PRIORITY, kind, 0, group);
                if (wepKind == 4 && frameCnt % 4 == 0)
                    effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                                       EFF_CORE_PRIORITY, kind, 0, group);
                if (wepKind == 5 && frameCnt % 4 == 0)
                    effect_sys.emi_set(EFF_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                                       EFF_CORE_PRIORITY, kind, 0, group);
            }
        } else if (motion.motion[MOTION_HALF_0].motionNo != PL_MOT_TAME && !bareHand) {
            if (wepKind == 2 && frameCnt % 3 == 0)
                effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
            if (wepKind == 4 && frameCnt % 4 == 0)
                effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
            if (wepKind == 5 && frameCnt % 4 == 0)
                effect_sys.emi_set(EFF_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
        }
    }
    frameCnt++;
    frameCnt %= 100;
}

/* Nothing calls it. */
int cPl08::cPl08_Keyck_ryuha1_0()
{
    int ret = 0;
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        ret = 1;
    return ret;
}
