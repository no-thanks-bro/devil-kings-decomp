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
#include "include_asm.h"

/* The motions of this player (the common ones: PL_MOT); BARE: without the weapon */
enum
{
    MOT_L_ATTACK_4 = 41,
    MOT_L_ATTACK_8 = 49,
    MOT_H_ATTACK_JUMP = 71,
    MOT_H_ATTACK_JUMP_LOOP = 72,
    MOT_L_ATTACK_JUMP = 73,
    MOT_H_ATTACK_JUMP_LAND = 74,
    MOT_SP_COMBO = 110,
    MOT_RYUHA0 = 130,
    MOT_RYUHA0_END = 131,
    MOT_RYUHA1 = 140,
    MOT_BARE_L_ATTACK = 147, /* two for each step, as in PL_MOT_L_ATTACK */
    MOT_BARE_L_ATTACK_2 = 149,
    MOT_BARE_L_ATTACK_3 = 151,
    MOT_BARE_L_ATTACK_4 = 153,
    MOT_BARE_L_ATTACK_5 = 155, /* the steps 5, 6 and 7 */
    MOT_BARE_L_ATTACK_5_BACK = 156,
    MOT_BARE_L_ATTACK_8 = 161,
    MOT_BARE_L_ATTACK_JUMP = 162,
    MOT_BARE_H_ATTACK_JUMP = 163,
    MOT_BARE_H_ATTACK_JUMP_LOOP = 164,
    MOT_BARE_H_ATTACK_JUMP_LAND = 165,
    MOT_RYUHA1_END = 166, /* it takes the weapon out again */
    MOT_FORGET = 167,     /* it looks for the weapon that it does not have */
    MOT_168 = 168,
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
    EFF_SP_COMBO_3 = 0x190,
    EFF_SP_COMBO_2 = 0x1F7,
    EFF_BARE_L_ATTACK_5 = 0x217,
    EFF_RYUHA0_WEP = 0x21A,
    EFF_RYUHA0 = 0x21B,
    EFF_BARE_L_ATTACK = 0x21C,
    EFF_BARE_L_ATTACK_8 = 0x21E,
    EFF_BARE_RUN = 0x21F,
    EFF_RYUHA3_WEP5 = 0x242,
    EFF_H_ATTACK_JUMP_WEP = 0x28F,
    EFF_RYUHA0_HIT = 0x2B0,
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
    EFF_SP_COMBO_HAND = 0x3AE,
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

/* What it throws (eEmId) */
enum
{
    EM_ID_SNOW = 0x3BE,     /* GUESS: the many small ones of style 5 */
    EM_ID_SNOWMAN = 0x3D1,  /* GUESS */
    EM_ID_SNOWBALL = 0x3D5  /* GUESS: from the air, without the weapon */
};

/* What its motions start (_Motion::seqFlag) */
enum
{
    SEQ_NO_WEP_EFF = 0x1000000, /* no effect on the weapon in this frame */
    SEQ_WEP_SHOW = 0x10000000,
    SEQ_BARE_STEP_L = 0x20000000, /* GUESS: which side is which */
    SEQ_BARE_STEP_R = 0x40000000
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
    u8 level;

    get_CreateWepData(id0, id1, level);
    if (id0 != WEP_NONE) {
        get_pPlWep()[0] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, level));
        plWep[0]->zanzouOn = 1;
        plWep[0]->wepNo = 0;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, level));
        plWep[1]->zanzouOn = 1;
        plWep[1]->wepNo = 1;
    }
}

void cPl08::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 2;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < 8; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] &= ~ATK_CK_WORK::ATK_FLAG_04;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_20000;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_80;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_20000;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] &= ~ATK_CK_WORK::ATK_FLAG_04;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_80;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] &= ~ATK_CK_WORK::ATK_FLAG_04;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_80;
        attackFlag[CPL_ATK_TYPE_RYUHA5][i] &= ~ATK_CK_WORK::ATK_FLAG_04;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_80;
        attackFlag[CPL_ATK_TYPE_17][i] |= ATK_CK_WORK::ATK_FLAG_80;
        attackFlag[CPL_ATK_TYPE_17][i] |= ATK_CK_WORK::ATK_FLAG_20000;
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
        attackFlag[CPL_ATK_TYPE_RYUHA0][0] |= ATK_CK_WORK::ATK_FLAG_20000;
    }
    attackKind[CPL_ATK_TYPE_L][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_L][1] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_L][3] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_L][4] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_L][5] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_L][6] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_JUMP_L][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_JUMP_L][1] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_SIRI_MOTI;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA4][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA4][2] = ATK_CK_WORK::ATK_KIND_SIRI_MOTI;
    attackKind[CPL_ATK_TYPE_RYUHA5][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_17][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    zanzouKindSub = 0;
    zanzouKind = 0;
    jntNo[CPL_JNT_TBL_HAND_R] = 8;
    jntNo[CPL_JNT_TBL_HAND_L] = 13;
    jntNo[CPL_JNT_TBL_FOOT_L] = 20;
    jntNo[CPL_JNT_TBL_FOOT_R] = 17;
    jntNo[CPL_JNT_TBL_ROOT] = 0;
    jntNo[CPL_JNT_TBL_SHIN_L] = 19;
    jntNo[CPL_JNT_TBL_SHIN_R] = 16;
    jntNo[CPL_JNT_TBL_ARM_L] = 11;
    jntNo[CPL_JNT_TBL_ARM_R] = 6;
    jntNo[CPL_JNT_TBL_FOREARM_L] = 12;
    jntNo[CPL_JNT_TBL_FOREARM_R] = 7;
    jntNo[CPL_JNT_TBL_CHEST] = 3;
    jntNo[CPL_JNT_TBL_WAIST] = 1;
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
    createYarareAtWork(1, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = 0;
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
    motion.setMotion(motionPtr, 0, NULL, 0, sequencePtr, 0, 0.0f, 0.0f, _Motion::FLAG_LOOP);
    rno0 = 1;
    effect_sys.emi_set(10, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ROOT])->worldMat, this, 0x10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(12, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ROOT])->worldMat, this, 0x10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(11, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_SHIN_L])->worldMat, this, 0x10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(11, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ARM_L])->worldMat, this, 0x10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(11, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_FOREARM_L])->worldMat, this, 0x10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(11, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_SHIN_R])->worldMat, this, 0x10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(11, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_FOOT_R])->worldMat, this, 0x10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(11, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_SHIN_L])->worldMat, this, 0x10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    VEC effPos = {0.0f, -2.4f, 0.0f, 1.0f};
    effect_sys.emi_set(11, effPos, NULL, getPartsPtr(19)->worldMat, this, 0x10, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(11, effPos, NULL, getPartsPtr(16)->worldMat, this, 0x10, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
}

INCLUDE_ASM(r1_lAttack__5cPl08);

INCLUDE_ASM(r1_lAttackBack__5cPl08);

/* It throws a snowman. */
INCLUDE_ASM(r1_l2Attack__5cPl08);

void cPl08::r1_l2AttackBack()
{
    pl_to_normal();
}

INCLUDE_ASM(r1_lAttackJump__5cPl08);

INCLUDE_ASM(r1_hAttackJump__5cPl08);

void cPl08::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_08;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    if (bareHand) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (motFramePassCheck(8.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motFramePassCheck(16.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motFramePassCheck(26.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motFramePassCheck(36.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motFramePassCheck(50.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (motFramePassCheck(43.0f) == 1)
            attackStep = 2;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        break;
    case 2:
        motion.setMotion(motionPtr, MOT_RYUHA0_END, NULL, 0, sequencePtr, MOT_RYUHA0_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    case 4:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* It puts the weapon away and fights with its hands, or takes it out again. */
INCLUDE_ASM(r1_Attack_ryuha1__5cPl08);

/* The weapon stays away until the time is over. */
void cPl08::sude_end_check()
{
    plWep[0]->hide = 1;
    if (bareHand && --bareHandCount == 0) {
        bareHandCount = 1;
        if (rno1 < PL_RNO1_ATK_HAJIKARE || rno1 == PL_RNO1_KAIHI || rno1 == PL_RNO1_L_ATTACK
            || rno1 == PL_RNO1_L_ATTACK_BACK) {
            bareHandCount = 0;
            setRno12(PL_RNO1_RYUHA1, 0);
        }
    }
}

INCLUDE_ASM(r1_Attack_ryuha2__5cPl08);

void cPl08::r1_Attack_ryuha3()
{
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_08;
    if (bareHand) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (wepKind == 5 && motFramePassCheck(20.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA3_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        break;
    case 2:
        motion.setMotion(motionPtr, MOT_RYUHA3_2, NULL, 0, sequencePtr, MOT_RYUHA3_2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        rno2++;
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (motFramePassCheck(50.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            padVibReq(1, 20, 0, 0x80, 0, 0, NULL);
        }
        if (motFramePassCheck(53.0f) == 1)
            attackStep = 2;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        break;
    case 4:
        motion.setMotion(motionPtr, MOT_RYUHA3_3, NULL, 0, sequencePtr, MOT_RYUHA3_3, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        if (wepKind == 5)
            effect_sys.emi_set(EFF_RYUHA3_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        rno2++;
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

void cPl08::r1_Attack_ryuha4()
{
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_08;
    if (bareHand) {
        r1_Attack_forget();
        return;
    }
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2:
        motion.setMotion(motionPtr, MOT_RYUHA4_2, NULL, 0, sequencePtr, MOT_RYUHA4_2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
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
            effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            padVibReq(1, 20, 0, 0x80, 0, 0, NULL);
        }
        break;
    case 4:
        motion.setMotion(motionPtr, MOT_RYUHA4_3, NULL, 0, sequencePtr, MOT_RYUHA4_3, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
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

/* It throws one snowball after the other in all directions in front of it. */
INCLUDE_ASM(r1_Attack_ryuha5__5cPl08);

void cPl08::r1_spCombo()
{
    setAttackType(CPL_ATK_TYPE_SP);
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_08;
    ckPlFlagBits |= 0x40;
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
        case 1:
            if (!motStopTimer) {
                if (motion.moveMotion() == _Motion::STATE_END) {
                    ckPlFlagBits &= ~0x40;
                    plSpComboEndProc();
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
                    pl_to_normal();
                }
            }
            if (motFramePassCheck(14.0f) == 1)
                effect_sys.emi_set(EFF_FORGET, NULL, NULL, getPartsPtr(3)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            break;
        }
    } else {
        bareHand = BARE_HAND_OFF;
        bareHandCount = 0;
        plWep[0]->hide = 0;
        switch (rno2) {
        case 0:
            motion.setMotion(motionPtr, MOT_SP_COMBO, NULL, 0, sequencePtr, MOT_SP_COMBO, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE);
            plPadInputClear();
            attackStep = 1;
            plFlag |= PLFLG_COMBO_TIMER_STOP;
            effect_sys.emi_set(EFF_SP_COMBO_BODY, NULL, NULL, getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO_HAND, NULL, NULL, getPartsPtr(12)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO_4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            wep1On = 0;
            Flg_on(Sys.stopFlag, STOP_ENEMY);
            Voice.playVoice(get_PlId(), 3, 1, 100);
            rno2++;
        case 1:
            if (!motStopTimer) {
                if (motion.moveMotion() == _Motion::STATE_END) {
                    ckPlFlagBits &= ~0x40;
                    effect_sys.eff_del(EFF_SP_COMBO_3, cEFF_SYSTEM::EFF_KIND_99, worldMat, this, 0);
                    effect_sys.eff_del(EFF_SP_COMBO_BODY, cEFF_SYSTEM::EFF_KIND_99, getPartsPtr(0)->worldMat, this, 0);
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
                effect_sys.emi_set(EFF_SP_COMBO_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            if (motFramePassCheck(100.0f) == 1)
                effect_sys.eff_del(EFF_SP_COMBO_2, cEFF_SYSTEM::EFF_KIND_99, worldMat, this, 0);
            if (motFramePassCheck(100.0f) == 1)
                effect_sys.emi_set(EFF_SP_COMBO_3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            if (motFramePassCheck(737.0f) == 1)
                effect_sys.emi_set(EFF_SP_COMBO_BODY, NULL, NULL, getPartsPtr(0)->worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
            if (motFramePassCheck(690.0f) == 1)
                Voice.playVoice(get_PlId(), 4, 1, 100);
            if (motFramePassCheck(680.0f) == 1)
                Flg_on(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(768.0f) == 1)
                Flg_off(Sys.stopFlag, STOP_ENEMY);
            break;
        }
    }
}

/* A style that needs the weapon, without it. */
void cPl08::r1_Attack_forget()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_FORGET, NULL, 0, sequencePtr, MOT_FORGET, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        motion.moveMotion();
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(14.0f) == 1)
            effect_sys.emi_set(EFF_FORGET, NULL, NULL, getPartsPtr(3)->worldMat, this,
                               0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        break;
    }
}

INCLUDE_ASM(plCk__5cPl08);

int cPl08::cPl08_Keyck_ryuha1_0()
{
    int ret = 0;
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        ret = 1;
    return ret;
}
