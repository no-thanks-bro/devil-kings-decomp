/* Matsu ("Bramble" in the English texts): fights with a long blade (a naginata in the texts) that she draws from its
   sheath, and with hawks. */
#include "cObj.h"
#include "cPl14.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep1400.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "caplib.h"
#include "global.h"
#include "main.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_SP_COMBO_START = 111,
    MOT_SP_COMBO_HOLD = 112,
    MOT_SP_COMBO_END = 113,
    MOT_RYUHA2 = 130,
    MOT_RYUHA1 = 140,
    MOT_RYUHA1_END = 141,
    MOT_RYUHA1_ATTACK = 142, /* three of them */
    MOT_RYUHA3 = 150,
    MOT_RYUHA0 = 160,
    MOT_RYUHA4 = 160
};

/* The effects */
enum
{
    EFF_RYUHA0_SHOT = 0x1C7,
    EFF_WEP = 0x2F4, /* a flash of the weapon */
    EFF_RYUHA3_ATTACK = 0x2F1,
    EFF_RYUHA3 = 0x2F2,
    EFF_RYUHA3_2 = 0x2F3,
    EFF_GROUND_HIT = 0x2F5,
    EFF_RYUHA2 = 0x2F6,
    EFF_L_ATTACK_8 = 0x2F7,
    EFF_GROUND_HIT_WATER = 0x2F8,
    EFF_RYUHA1_WEP = 0x310,
    EFF_RYUHA1 = 0x311,
    EFF_RYUHA2_2 = 0x312,
    EFF_RYUHA1_END = 0x313,
    EFF_RYUHA1_END_WEP = 0x314,
    EFF_RYUHA1_END_WEP_2 = 0x315,
    EFF_RYUHA2_BODY = 0x316,
    EFF_RYUHA4_WRIST = 0x3BA,
    EFF_RYUHA4 = 0x3BB,
    EFF_WEP4 = 0x3BD,
    EFF_WEP2 = 0x3BE,
    EFF_RYUHA0_WRIST = 0x3BF,
    EFF_RYUHA0 = 0x3C0,
    EFF_SP_COMBO_END = 0x3C2,
    EFF_SP_COMBO_GROUND = 0x3CC,
    EFF_SP_COMBO_BODY = 0x3CD,
    EFF_SP_COMBO_3 = 0x3CE,
    EFF_RYUHA4_SHOT = 0x444,
    EFF_SP_COMBO_PL = 0x47B, /* only for the player, not for the AI */
    EFF_WEP5 = 0x47D,
    EFF_L_ATTACK_8_2 = 0x4C7,
    EFF_L_ATTACK_8_HAND = 0x4C8
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_SP_COMBO = 10,
    SE_SP_COMBO_END = 12
};

/* The player's own bits of the sequences (the common ones: PL_SEQ) */
enum
{
    SEQ_VANISH = PL_SEQ_EFF,   /* the weapon is invisible, in special attack 2 the player too */
    SEQ_WEP_EFF = 0x10000000,
    SEQ_WEP_OUT = 0x40000000   /* the weapon is in the player's hand */
};

/* plWep[] */
enum
{
    WEP_SWORD,
    WEP_SAYA,  /* the sheath */
    WEP_SAYA_2 /* the sheath with the sword in it; with weapon 5 it is always shown and WEP_SAYA never */
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 5},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 70},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 30},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 8},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 3},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 57, 57},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 55, 55},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 53, 53},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 51, 51},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 49, 49},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 47, 47},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 45, 45},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 43, 43},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 5},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 120, 20}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {1, 1, 1, 1, 1, 1, 1, 2},     /* CPL_ATK_TYPE_L */
    {0},
    {0},
    {0},
    {14},                         /* CPL_ATK_TYPE_RYUHA1 */
    {6, 7, 8, 9, 10, 11, 12, 13}, /* CPL_ATK_TYPE_RYUHA2 */
    {15},                         /* CPL_ATK_TYPE_RYUHA3 */
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {3, 4, 5, 5} /* CPL_ATK_TYPE_SP */
};

cPl14::cPl14()
{
}

cPl14::~cPl14()
{
}

void cPl14::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;

    get_CreateWepData(id0, id1, isEmPl);
    if (id0 != WEP_NONE) {
        get_pPlWep()[WEP_SWORD] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, isEmPl));
        plWep[WEP_SWORD]->zanzouOn = 1;
        plWep[WEP_SWORD]->wepNo = 0;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[WEP_SAYA_2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
        plWep[WEP_SAYA_2]->zanzouOn = 1;
        plWep[WEP_SAYA_2]->wepNo = 0;
    }
    get_pPlWep()[WEP_SAYA] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL14_SAYA, isEmPl));
}

/* Where her attacks differ from what commonInitialize() has set. Special attack 4, the hawks, and the super combo hit
   allies too, but without damage. */
void cPl14::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 3;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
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
    }
    attackKind[CPL_ATK_TYPE_L][0] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_L][1] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_L][3] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_L][4] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_L][5] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_L][6] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_DOWN;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_DOWN;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_DOWN;
    attackKind[CPL_ATK_TYPE_SP][2] = ATK_CK_WORK::ATK_KIND_DOWN;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_RENDA;
    attackKind[CPL_ATK_TYPE_RYUHA1][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA2][1] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA2][2] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA2][3] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA2][4] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA2][5] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA2][6] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA2][7] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_DOWN;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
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

void cPl14::Release()
{
    commonRelease();
}

void cPl14::r0_init()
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

/* A combo of eight attacks; the last one knocks the enemies down. */
void cPl14::r1_lAttack()
{
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK + attackStep * 2, NULL, 0, sequencePtr,
                         PL_MOT_L_ATTACK + attackStep * 2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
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
            if (motion.getMotionNo(MOTION_HALF_0) == PL_MOT_L_ATTACK_8) {
                if (motFramePassCheck(20.0f) == 1)
                    effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(30.0f) == 1)
                    effect_sys.emi_set(EFF_WEP, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motion.getMotionNo(MOTION_HALF_0) == PL_MOT_L_ATTACK_8) {
                if (motFramePassCheck(18.0f) == 1)
                    effect_sys.emi_set(EFF_L_ATTACK_8_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(20.0f) == 1)
                    effect_sys.emi_set(EFF_L_ATTACK_8_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    }
}

void cPl14::r1_lAttackBack()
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
void cPl14::r1_lAttackJump()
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
void cPl14::r1_hAttackJump()
{
    plStatus |= PL_STATUS_ATTACK;
    switch (rno2) {
    case 0: /* preparing: a little up once more */
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        plPadInputClear();
        attackStep = 1;
        rno2 = 1;
        speedY = jumpSpeed / 5.0f;
        gravity = gravityDef / 5.4f;
        plStatus |= PL_STATUS_JUMP_U;
        plStatus &= ~PL_STATUS_JUMP_D;
        plStatusOld &= ~PL_STATUS_JUMP_D;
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
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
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

/* Sends out a hawk at frame 47: it comes down from above the player, flies on close to the ground and rises again. */
void cPl14::r1_Attack_ryuha0()
{
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA0;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        effTimer = 0;
        effFlag |= EFF_FLAG_BODY;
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
        if (motFramePassCheck(30.0f) == 1) {
            effFlag &= ~EFF_FLAG_BODY;
            plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        }
        if (motFramePassCheck(8.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 11, pos);
        if (motFramePassCheck(10.0f) == 1)
            effFlag |= EFF_FLAG_WRIST;
        if (motFramePassCheck(50.0f) == 1)
            effFlag &= ~EFF_FLAG_WRIST;
        if ((effFlag & EFF_FLAG_BODY) && effTimer % 2 == 0)
            effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if ((effFlag & EFF_FLAG_WRIST) && effTimer % 4 == 0)
            effect_sys.emi_set(EFF_RYUHA0_WRIST, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(50.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_SHOT, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effTimer++;
        effTimer %= 100;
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
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL14_HAWK, this, PL_PARTS_NECK);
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
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

/* Quick attacks of two hits each, as long as the button is pressed often enough, and a last one that knocks the enemies away. */
void cPl14::r1_Attack_ryuha1()
{
    u8 motionNo;
    u32 seq;

    setAttackType(CPL_ATK_TYPE_RYUHA1);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA1;
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        plPadInputClear();
        attackStep = 1;
        keyNum = 0;
        keyNeed = 1;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                renzokuOn = 1;
                rno2++;
            }
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (check_EmPl() != 1) {
            if (seqCallfreeChk(seq, SEQ_VANISH))
                plWep[WEP_SWORD]->alpha = 0;
            else
                plWep[WEP_SWORD]->alpha = ALPHA_OPAQUE;
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        break;
    case 2: /* the next quick attacks, one of three motions */
        motionNo = GameRnd() % 3 + MOT_RYUHA1_ATTACK;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        rno2++;
        plPadInputClear();
        attackStep = 1;
        renzokuOn = 0;
        /* fall through */
    case 3: /* the attacks; button pressed once, twice, 4, 8 ... times in all = back to 2 */
        if (cPl14_Keyck_ryuha1_0() == 1) {
            keyNum++;
            if (keyNum >= keyNeed)
                renzokuOn = 1;
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (check_EmPl() != 1) {
            if (seqCallfreeChk(seq, SEQ_VANISH))
                plWep[WEP_SWORD]->alpha = 0;
            else
                plWep[WEP_SWORD]->alpha = ALPHA_OPAQUE;
        }
        effect_sys.emi_set(EFF_RYUHA1_WEP, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, plWep[WEP_SWORD], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (renzokuOn == 1) {
                    rno2 = 2;
                    keyNeed *= 2;
                } else {
                    rno2++;
                }
            }
        }
        break;
    case 4: /* the last attack */
        motion.setMotion(motionPtr, MOT_RYUHA1_END, NULL, 0, sequencePtr, MOT_RYUHA1_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        plPadInputClear();
        attackStep = 2;
        effTimer = 0;
        effFlag = 0;
        keyNum = 0;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA1;
                pl_to_normal();
            }
        }
        if (motFramePassCheck(5.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA1_END_WEP, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat,
                               plWep[WEP_SWORD], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(80.0f) == 1)
            effect_sys.emi_set(EFF_WEP, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, plWep[WEP_SWORD], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(15.0f) == 1) {
            effTimer = 1; /* 1 = the effects are started; not a timer here */
            effFlag = 1;  /* this attack does not read it */
        }
        if (motFramePassCheck(29.0f) == 1)
            effTimer = 0;
        if (effTimer) {
            if (keyNum == 0)
                effect_sys.emi_set(EFF_RYUHA1_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            keyNum++;
            keyNum %= 2;
        }
        if (motFramePassCheck(36.0f) == 1)
            effFlag = 0;
        if (effTimer)
            effect_sys.emi_set(EFF_RYUHA1_END_WEP_2, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat,
                               plWep[WEP_SWORD], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        break;
    }
}

/* The player vanishes for a moment and attacks; from frame 6 to 18 attackStep goes up by one every second frame, up to 8. */
void cPl14::r1_Attack_ryuha2()
{
    u32 seq;

    setAttackType(CPL_ATK_TYPE_RYUHA2);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA2;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        effTimer = 0;
        effFlag = 0;
        attackStep = 1;
        effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 1:
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (check_EmPl() != 1) {
            if (seqCallfreeChk(seq, SEQ_VANISH)) {
                alpha = 0;
                plWep[WEP_SWORD]->alpha = 0;
                plWep[WEP_SAYA]->alpha = 0;
                plWep[WEP_SAYA_2]->alpha = 0;
            } else {
                alpha = ALPHA_OPAQUE;
                plWep[WEP_SWORD]->alpha = ALPHA_OPAQUE;
                plWep[WEP_SAYA]->alpha = ALPHA_OPAQUE;
                plWep[WEP_SAYA_2]->alpha = ALPHA_OPAQUE;
            }
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA2;
                pl_to_normal();
            }
        }
        if (motFramePassCheck(5.0f) == 1)
            effFlag |= EFF_FLAG_AURA | EFF_FLAG_BODY;
        if (motFramePassCheck(25.0f) == 1)
            effFlag &= ~EFF_FLAG_BODY;
        if ((effFlag & EFF_FLAG_AURA) && effTimer % 4 == 0)
            effect_sys.emi_set(EFF_RYUHA2_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (effFlag & EFF_FLAG_BODY)
            effect_sys.emi_set(EFF_RYUHA2_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(60.0f) == 1)
            effect_sys.emi_set(EFF_WEP, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(6.0f) == 1)
            attackStep = 2;
        if (motFramePassCheck(8.0f) == 1)
            attackStep = 3;
        if (motFramePassCheck(10.0f) == 1)
            attackStep = 4;
        if (motFramePassCheck(12.0f) == 1)
            attackStep = 5;
        if (motFramePassCheck(14.0f) == 1)
            attackStep = 6;
        if (motFramePassCheck(16.0f) == 1)
            attackStep = 7;
        if (motFramePassCheck(18.0f) == 1)
            attackStep = 8;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        break;
    }
    effTimer++;
    effTimer %= 100;
}

/* A heavy attack that reaches far to both sides and cannot be guarded. */
void cPl14::r1_Attack_ryuha3()
{
    VEC effPos = {0.0f, 0.0f, 30.0f, 1.0f}; /* not used */
    MTX mat;                                /* not used */
    VEC effAng;                             /* not used */
    VEC target;                             /* not used */

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA3;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        plPadInputClear();
        attackStep = 1;
        effTimer = 0;
        /* fall through */
    case 1:
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        if (effTimer < 10)
            effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effTimer++;
        if (motFramePassCheck(40.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA3_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            plFlag |= PLFLG_COMBO_TIMER_STOP;
        }
        if (motFramePassCheck(0.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA3_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(10.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA3_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(90.0f) == 1)
            effect_sys.emi_set(EFF_WEP, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, plWep[WEP_SWORD], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA3;
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                pl_to_normal();
            }
        }
        break;
    }
}

/* Like special attack 0, but with a hawk every 5 frames (frames 47 to 83), each up to 30 degrees to the side. */
void cPl14::r1_Attack_ryuha4()
{
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA0;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        effTimer = 0;
        effFlag &= ~EFF_FLAG_SHOT;
        effFlag |= EFF_FLAG_BODY;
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
        if (motFramePassCheck(30.0f) == 1) {
            effFlag &= ~EFF_FLAG_BODY;
            plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        }
        if (motFramePassCheck(8.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 11, pos);
        if (motFramePassCheck(10.0f) == 1)
            effFlag |= EFF_FLAG_WRIST;
        if (motFramePassCheck(50.0f) == 1)
            effFlag &= ~EFF_FLAG_WRIST;
        if ((effFlag & EFF_FLAG_BODY) && effTimer % 2 == 0)
            effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if ((effFlag & EFF_FLAG_WRIST) && effTimer % 8 == 0)
            effect_sys.emi_set(EFF_RYUHA4_WRIST, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(47.0f) == 1)
            effFlag |= EFF_FLAG_SHOT;
        if (motFramePassCheck(83.0f) == 1)
            effFlag &= ~EFF_FLAG_SHOT;
        if ((effFlag & EFF_FLAG_SHOT) && effTimer % 5 == 0) {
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
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL14_HAWK, this, PL_PARTS_NECK);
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
        if (motFramePassCheck(50.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA4_SHOT, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effTimer++;
        effTimer %= 100;
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

/* Attacks everybody around the player. */
void cPl14::r1_spCombo()
{
    u32 seq;
    VEC lightColor = {0.2f, 0.2f, 0.2f, 0.0f}; /* not used */
    VEC effPos;                               /* not used */

    setAttackType(CPL_ATK_TYPE_SP);
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    attackFlag[CPL_ATK_TYPE_SP][0] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
    attackFlag[CPL_ATK_TYPE_SP][1] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
    attackFlag[CPL_ATK_TYPE_SP][2] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
    attackFlag[CPL_ATK_TYPE_SP][3] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        plCameraReq(PL_CAMERA_SP_COMBO_START, 0);
        setSpComboLight(1, 30);
        effTimer = 0;
        effFlag = 0;
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (!check_EmPl())
            effect_sys.emi_set(EFF_SP_COMBO_PL, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_PL, SE_SP_COMBO, pos);
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plWep[WEP_SWORD]->subKind = cPlWep1400::SP_REACH_40;
                rno2++;
            }
        }
        if (motFramePassCheck(15.0f) == 1)
            effFlag |= EFF_FLAG_AURA;
        if (motFramePassCheck(105.0f) == 1)
            effFlag &= ~EFF_FLAG_AURA;
        if (motFramePassCheck(15.0f) == 1)
            effFlag |= EFF_FLAG_BODY;
        if (motFramePassCheck(90.0f) == 1)
            effFlag &= ~EFF_FLAG_BODY;
        if ((effFlag & EFF_FLAG_AURA) && effTimer % 2 == 0)
            effect_sys.emi_set(EFF_SP_COMBO_BODY, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if ((effFlag & EFF_FLAG_BODY) && effTimer % 25 == 0)
            effect_sys.emi_set(EFF_SP_COMBO_GROUND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case 2: /* the last moment before the attack */
        motion.setMotion(motionPtr, MOT_SP_COMBO_START, NULL, 0, sequencePtr, MOT_SP_COMBO_START, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        plPadInputClear();
        attackStep = 1;
        /* fall through */
    case 3: /* at its end: 6 */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plWep[WEP_SWORD]->subKind = cPlWep1400::SP_REACH_80;
                attackStep = 3;
                rno2 = 6;
            }
        }
        break;
    case 4: /* never reached: charging up */
        motion.setMotion(motionPtr, MOT_SP_COMBO_HOLD, NULL, 0, sequencePtr, MOT_SP_COMBO_HOLD, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 5: /* until the button is let go or the motion ends; that decides the range of the attack */
        if (motFramePassCheck(20.0f) == 1) {
            attackStep = 3;
            plWep[WEP_SWORD]->subKind = cPlWep1400::SP_REACH_80;
        }
        if (cPl14_Keyck_sp_0() != 1)
            rno2++;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                attackStep = 2;
                plWep[WEP_SWORD]->subKind = cPlWep1400::SP_REACH_60;
                rno2++;
            }
        }
        break;
    case 6: /* the attacks: one at frame 2, the others from frame 173 on */
        motion.setMotion(motionPtr, MOT_SP_COMBO_END, NULL, 0, sequencePtr, MOT_SP_COMBO_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plCameraReq(PL_CAMERA_SP_COMBO, 0);
        effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_END, pos, ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 7:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
                resetEvtCam();
                plSpComboEndProc();
                pl_to_normal();
            }
        }
        if (motFramePassCheck(170.0f) == 1)
            effect_sys.emi_set(EFF_WEP, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, plWep[WEP_SWORD], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(174.0f) == 1)
            plFlag &= ~PLFLG_COMBO_TIMER_STOP;
        if (motFramePassCheck(1.0f) == 1)
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(7.0f) == 1)
            Flg_on(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(172.0f) == 1) {
            padVibReq(PL_VIB_1, 10, 0, 0x80, 0, 0, NULL);
            retSpComboLight(30);
            Flg_off(Sys.stopFlag, STOP_ENEMY);
            plSeReq3D(PL_SE_BANK_PL, SE_SP_COMBO_END, pos);
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (check_EmPl() != 1) {
            if (seqCallfreeChk(seq, SEQ_VANISH))
                plWep[WEP_SWORD]->alpha = 0;
            else
                plWep[WEP_SWORD]->alpha = ALPHA_OPAQUE;
        }
        if (motFramePassCheck(189.0f) == 1)
            attackStep = 4;
        if (motFramePassCheck(210.0f) == 1)
            Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        break;
    }
    effTimer++;
    effTimer %= 100;
}

/* Every frame: the effects of the weapons 2, 4 and 5, the sword in the hand or in its sheath, and the end of a
   special attack that was interrupted. */
void cPl14::plCk()
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;

    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (wepKind == 2) {
        if (seqCallfreeChk(seq, SEQ_WEP_EFF)) {
            if (!wepEffOn) {
                wepEffOn = 1;
                effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0,
                                   group);
            }
        } else if (wepEffOn) {
            wepEffOn = 0;
            effect_sys.eff_del(EFF_WEP2, kind, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, this, group);
        }
    }
    if (wepKind == 4) {
        if (seqCallfreeChk(seq, SEQ_WEP_EFF)) {
            if (!wepEffOn) {
                wepEffOn = 1;
                effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0,
                                   group);
            }
        } else if (wepEffOn) {
            wepEffOn = 0;
            effect_sys.eff_del(EFF_WEP4, kind, plWep[WEP_SWORD]->getPartsPtr(0)->worldMat, this, group);
        }
    }
    if (wepEffTimer % 8 == 0 && wepKind == 5)
        effect_sys.emi_set(EFF_WEP5, NULL, NULL, plWep[WEP_SAYA]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
    wepEffTimer++;
    wepEffTimer %= 100;
    if (wepKind == 5) {
        if (seqCallfreeChk(seq, SEQ_WEP_OUT)) {
            plWep[WEP_SWORD]->Show();
            plWep[WEP_SAYA]->Hide();
            plWep[WEP_SAYA_2]->Show();
        } else {
            plWep[WEP_SWORD]->Hide();
            plWep[WEP_SAYA]->Hide();
            plWep[WEP_SAYA_2]->Show();
        }
    } else {
        if (seqCallfreeChk(seq, SEQ_WEP_OUT)) {
            plWep[WEP_SWORD]->Show();
            plWep[WEP_SAYA]->Show();
            plWep[WEP_SAYA_2]->Hide();
        } else {
            plWep[WEP_SWORD]->Hide();
            plWep[WEP_SAYA]->Hide();
            plWep[WEP_SAYA_2]->Show();
        }
    }
    if (nowAttackType != CPL_ATK_TYPE_RYUHA2 && ck_PlFlag(PL_CK_RYUHA2) == 1) {
        if (check_EmPl() != 1) {
            alpha = ALPHA_OPAQUE;
            plWep[WEP_SWORD]->alpha = ALPHA_OPAQUE;
            plWep[WEP_SAYA]->alpha = ALPHA_OPAQUE;
            plWep[WEP_SAYA_2]->alpha = ALPHA_OPAQUE;
        }
    }
    if (nowAttackType != CPL_ATK_TYPE_RYUHA1 && ck_PlFlag(PL_CK_RYUHA1) == 1) {
        ckPlFlagBits &= ~PL_CK_RYUHA0; /* a slip: PL_CK_RYUHA1 stays set */
        if (check_EmPl() != 1)
            plWep[WEP_SWORD]->alpha = ALPHA_OPAQUE;
    }
    if (nowAttackType != CPL_ATK_TYPE_SP) {
        if (nowAttackType != CPL_ATK_TYPE_RYUHA2 && ck_PlFlag(PL_CK_RYUHA2) == 1) {
            ckPlFlagBits &= ~PL_CK_RYUHA2;
            resetEvtCam();
        }
    }
    if (nowAttackType != CPL_ATK_TYPE_SP && nowAttackType != CPL_ATK_TYPE_RYUHA3 && ck_PlFlag(PL_CK_RYUHA3) == 1) {
        plFlag &= ~PLFLG_COMBO_TIMER_STOP;
        ckPlFlagBits &= ~PL_CK_RYUHA3;
    }
}

/* Whether the button of the special attack is pressed again. */
int cPl14::cPl14_Keyck_ryuha1_0()
{
    return (padBitTrg & get_RyuhaBatton(1)) != 0;
}

/* Whether the button is still held. */
int cPl14::cPl14_Keyck_sp_0()
{
    if (padBit & PL_PAD_BIT_SPECIAL)
        return 1;
    return 0;
}
