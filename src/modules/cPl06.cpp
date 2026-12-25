/* Kenshin ("Frost" in the English texts): fights with a long sword that he keeps in its sheath; in one special attack
   he is invisible for a moment. */
#include "cObj.h"
#include "cPl06.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep0600.h"
#include "cVoice.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"
#include "main.h"
#include "sub_draw.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_SP_COMBO_TAME = 112,
    MOT_SP_COMBO_ATTACK = 113,
    MOT_RYUHA0 = 130,
    MOT_RYUHA1 = 140,
    MOT_RYUHA1_END = 141,
    MOT_RYUHA1_LOOP = 142,       /* and the two after it, chosen at random */
    MOT_RYUHA2 = 150,            /* the second attack uses it too */
    MOT_RYUHA3 = 160,
    MOT_RYUHA3_END = 161,
    MOT_RYUHA3_LEGS = 162,
    MOT_RYUHA3_ARMS = 163,
    MOT_RYUHA3_ATTACK = 164        /* and the one after it */
};

/* The effects */
enum
{
    EFF_RYUHA0 = 0x35,
    EFF_RYUHA2_FRONT = 0x36, /* on the ground: in front, to the left and to the right */
    EFF_RYUHA2_L = 0x37,
    EFF_RYUHA2_R = 0x38,
    EFF_RYUHA2 = 0x39,
    EFF_SP_COMBO_ATTACK = 0x3A,
    EFF_RYUHA1_END = 0x3B,
    EFF_RYUHA1_LOOP = 0x3D,
    EFF_FOOT_L = 0x3E,
    EFF_FOOT_R = 0x3F,
    EFF_RYUHA3 = 0x41,
    EFF_RYUHA3_START = 0x42,
    EFF_RYUHA1_END_WEP = 0x44,
    EFF_GROUND_HIT = 0x45,
    EFF_RYUHA3_END = 0x47,
    EFF_RYUHA3_END_LOOP = 0x48,
    EFF_L_ATTACK_8 = 0x49,
    EFF_L_ATTACK_8_HAND = 0x4A,
    EFF_RYUHA3_ATTACK = 0x1EC,
    EFF_SP_COMBO_HAND = 0x1ED,
    EFF_SP_COMBO = 0x20C,
    EFF_GROUND_HIT_WATER = 0x213,
    EFF_WEP3 = 0x214, /* the weapons 2 to 5 */
    EFF_WEP4 = 0x250,
    EFF_WEP2 = 0x25A,
    EFF_RYUHA0_HAND = 0x3D2,
    EFF_WEP5 = 0x485
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_SP_COMBO = 10,
    SE_SP_COMBO_2 = 12,
    SE_SP_COMBO_ATTACK = 13,
    SE_L2_ATTACK = 81
};

/* The player's own bits of the sequences (the common ones: PL_SEQ) */
enum
{
    SEQ_WEP_CHANGE = 0x40000000, /* the sword is drawn: it (plWep[0]) and its sheath ([1]) are shown, not [2], the sword in the sheath; weapon 5: [0] and [2] */
    SEQ_HIDE = 0x1000000,    /* special attack 0: he and the sword are invisible; super combo: only the sword (special
                                attack 1 asks too, but its motions never have it) */
    SEQ_HIT = 0x1000000,     /* special attack 2 and the second attack: the attack on the ground */
    SEQ_ATTACK = 0x1000000,    /* special attack 3: the attack hits */
    SEQ_FOOT_R = 0x2000000,  /* special attack 3: a foot touches the ground */
    SEQ_FOOT_L = 0x4000000,
    SEQ_WEP_EFF = 0x10000000
};

/* cPl06::wepEffOn */
enum
{
    WEP_EFF_OFF,
    WEP_EFF_ON,
    WEP_EFF_EVENT /* the one for a cutscene */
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
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 120, 38},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 6}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {1, 1, 1, 1, 1, 1, 1, 2}, /* CPL_ATK_TYPE_L */
    {0},
    {0},
    {6, 7, 8, 9, 10, 11, 12, 13}, /* CPL_ATK_TYPE_RYUHA0 */
    {14},                         /* CPL_ATK_TYPE_RYUHA1 */
    {15},                         /* CPL_ATK_TYPE_RYUHA2 */
    {16},                         /* CPL_ATK_TYPE_RYUHA3 */
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {3, 4, 5, 5} /* CPL_ATK_TYPE_SP */
};

cPl06::cPl06()
{
}

cPl06::~cPl06()
{
}

void cPl06::CreateWeapon()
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
        get_pPlWep()[2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
        plWep[2]->zanzouOn = 1;
        plWep[2]->wepNo = 0;
    }
    get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL06_SAYA, isEmPl));
}

/* Where his attacks differ from what commonInitialize() has set. The super combo hits allies too, but without damage; it,
   the second attack and special attack 2 cannot be guarded. */
void cPl06::Initialize()
{
    wepChange = 0;
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    airSpeed = PL_AIR_SPEED;
    defaultWepNum = 3;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (emflg & EMFLG_ENEMY)
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        else
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        attackFlag[CPL_ATK_TYPE_L2][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_L2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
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
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA0][2] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA0][3] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA0][4] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA0][5] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA0][6] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA0][7] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_RENDA;
    attackKind[CPL_ATK_TYPE_RYUHA1][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_DOWN;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_NOKE;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_L2][0] = ATK_CK_WORK::ATK_KIND_DOWN;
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
    ryuhaHitSe[3][0].no = 25;
    ryuhaHitSe[3][1].no = 28;
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
}

void cPl06::Release()
{
    commonRelease();
}

void cPl06::r0_init()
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

void cPl06::r1_lAttack()
{
    plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_ATTACK;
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
            if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_8) {
                if (motFramePassCheck(18.0f) == 1)
                    effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(20.0f) == 1)
                    effect_sys.emi_set(EFF_L_ATTACK_8_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    }
}

void cPl06::r1_lAttackBack()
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

/* An attack on the ground like r1_Attack_ryuha2, with the same effects, but it hits only in front of him and does not
   freeze the enemies. Near its end it can be cancelled. */
void cPl06::r1_l2Attack()
{
    VEC ofs = {0.0f, 0.0f, 30.0f, 1.0f};
    VEC target;
    VEC effAng;
    MTX mat;

    plStatus |= PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA2;
    setAttackType(CPL_ATK_TYPE_L2);
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        rno2++;
        /* fall through */
    case 1: {
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seqCallfreeChk(seq, SEQ_HIT)) {
            plFlag |= PLFLG_COMBO_TIMER_STOP;
            sceVu0RotMatrixY(mat, unitMat, ang[1]);
            sceVu0ApplyMatrix(target, mat[0], ofs);
            target[0] = pos[0] + target[0];
            target[2] = pos[2] + target[2];
            target[1] = GetPosY(target, ATARI_GROUND);
            if (target[1] != POS_Y_NONE) {
                effAng[0] = 0.0f;
                effAng[1] = Muki_plus_y(target, pos, 0.0f, PI);
                effAng[2] = 0.0f;
                effect_sys.eff_del(EFF_RYUHA2_FRONT, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, this, 0);
                effect_sys.emi_set(EFF_RYUHA2_FRONT, target, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_PL, SE_L2_ATTACK, 0, target);
            }
            sceVu0RotMatrixY(mat, unitMat, Adjust_theta(ang[1] + PI / 6));
            sceVu0ApplyMatrix(target, mat[0], ofs);
            target[0] = pos[0] + target[0];
            target[2] = pos[2] + target[2];
            target[1] = GetPosY(target, ATARI_GROUND);
            if (target[1] != POS_Y_NONE) {
                effAng[0] = 0.0f;
                effAng[1] = Muki_plus_y(target, pos, 0.0f, PI);
                effAng[2] = 0.0f;
                effect_sys.eff_del(EFF_RYUHA2_L, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, this, 0);
                effect_sys.emi_set(EFF_RYUHA2_L, target, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_PL, SE_L2_ATTACK, 0, target);
            }
            sceVu0RotMatrixY(mat, unitMat, Adjust_theta(ang[1] - PI / 6));
            sceVu0ApplyMatrix(target, mat[0], ofs);
            target[0] = pos[0] + target[0];
            target[2] = pos[2] + target[2];
            target[1] = GetPosY(target, ATARI_GROUND);
            if (target[1] != POS_Y_NONE) {
                effAng[0] = 0.0f;
                effAng[1] = Muki_plus_y(target, pos, 0.0f, PI);
                effAng[2] = 0.0f;
                effect_sys.eff_del(EFF_RYUHA2_R, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, this, 0);
                effect_sys.emi_set(EFF_RYUHA2_R, target, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_PL, SE_L2_ATTACK, 0, target);
            }
            effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA2;
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                pl_to_normal();
            }
            seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
    }
}

void cPl06::r1_l2AttackBack()
{
    pl_to_normal();
}

/* An attack in the air; started on the way down, it lifts him a little. */
void cPl06::r1_lAttackJump()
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
void cPl06::r1_hAttackJump()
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
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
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
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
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

/* Eight quick attacks (frames 3 to 20); he is invisible in frames 4 to 9. The motion of the enemies that are hit
   stops, shorter with each attack (atkParam), so that all of them move again at the same time. */
void cPl06::r1_Attack_ryuha0()
{
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA0;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        plCameraReq(12, 0);
        effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 1: {
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (check_EmPl() != 1) {
            if (seqCallfreeChk(seq, SEQ_HIDE)) {
                alpha = 0;
                plWep[0]->alpha = 0;
                plWep[1]->alpha = 0;
                plWep[2]->alpha = 0;
            } else {
                alpha = ALPHA_OPAQUE;
                plWep[0]->alpha = ALPHA_OPAQUE;
                plWep[1]->alpha = ALPHA_OPAQUE;
                plWep[2]->alpha = ALPHA_OPAQUE;
            }
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA0;
                resetEvtCam();
                pl_to_normal();
            }
        }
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
        if (motFramePassCheck(60.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        break;
    }
    }
}

/* A combo of quick attacks that goes on as long as the button has been pressed 1, 2, 4, 8 ... times in all. Then a
   last attack that knocks the enemies away. */
void cPl06::r1_Attack_ryuha1()
{
    u32 seq;

    setAttackType(CPL_ATK_TYPE_RYUHA1);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA1;
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        ryuhaKeyMax = 1;
        rno2++;
        ryuhaCount = 0;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ryuhaNext = 1;
                rno2++;
            }
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (check_EmPl() != 1) {
            if (seqCallfreeChk(seq, SEQ_HIDE))
                plWep[0]->alpha = 0;
            else
                plWep[0]->alpha = ALPHA_OPAQUE;
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        break;
    case 2: { /* the next two quick attacks, one of three motions */
        u8 motionNo = GameRnd() % 3 + MOT_RYUHA1_LOOP;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        rno2++;
        attackStep = 1;
        plPadInputClear();
        ryuhaNext = 0;
    }
        /* fall through */
    case 3: /* the attacks; button pressed often enough = back to 2 */
        if (cPl06_Keyck_ryuha1_0() == 1) {
            ryuhaCount++;
            if (ryuhaCount >= ryuhaKeyMax)
                ryuhaNext = 1;
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (check_EmPl() != 1) {
            if (seqCallfreeChk(seq, SEQ_HIDE))
                plWep[0]->alpha = 0;
            else
                plWep[0]->alpha = ALPHA_OPAQUE;
        }
        effect_sys.emi_set(EFF_RYUHA1_LOOP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (ryuhaNext == 1) {
                    rno2 = 2;
                    ryuhaKeyMax *= 2;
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
        attackStep = 2;
        plPadInputClear();
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA1;
                pl_to_normal();
            }
        }
        if (motFramePassCheck(22.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA1_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(24.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA1_END_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        break;
    }
}

/* An attack on the ground: in front of him and on both sides (frames 40 to 77) the enemies fall down and cannot move
   for 120 frames. The effects appear in front of him and 30 degrees to each side. */
void cPl06::r1_Attack_ryuha2()
{
    VEC ofs = {0.0f, 0.0f, 30.0f, 1.0f};
    VEC target;
    VEC effAng;
    MTX mat;

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA2;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        rno2++;
        /* fall through */
    case 1: {
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seqCallfreeChk(seq, SEQ_HIT)) {
            plFlag |= PLFLG_COMBO_TIMER_STOP;
            sceVu0RotMatrixY(mat, unitMat, ang[1]);
            sceVu0ApplyMatrix(target, mat[0], ofs);
            target[0] = pos[0] + target[0];
            target[2] = pos[2] + target[2];
            target[1] = GetPosY(target, ATARI_GROUND);
            if (target[1] != POS_Y_NONE) {
                effAng[0] = 0.0f;
                effAng[1] = Muki_plus_y(target, pos, 0.0f, PI);
                effAng[2] = 0.0f;
                effect_sys.eff_del(EFF_RYUHA2_FRONT, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, this, 0);
                effect_sys.emi_set(EFF_RYUHA2_FRONT, target, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_USERYUHA, 1, 0, target);
            }
            sceVu0RotMatrixY(mat, unitMat, Adjust_theta(ang[1] + PI / 6));
            sceVu0ApplyMatrix(target, mat[0], ofs);
            target[0] = pos[0] + target[0];
            target[2] = pos[2] + target[2];
            target[1] = GetPosY(target, ATARI_GROUND);
            if (target[1] != POS_Y_NONE) {
                effAng[0] = 0.0f;
                effAng[1] = Muki_plus_y(target, pos, 0.0f, PI);
                effAng[2] = 0.0f;
                effect_sys.eff_del(EFF_RYUHA2_L, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, this, 0);
                effect_sys.emi_set(EFF_RYUHA2_L, target, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_USERYUHA, 1, 0, target);
            }
            sceVu0RotMatrixY(mat, unitMat, Adjust_theta(ang[1] - PI / 6));
            sceVu0ApplyMatrix(target, mat[0], ofs);
            target[0] = pos[0] + target[0];
            target[2] = pos[2] + target[2];
            target[1] = GetPosY(target, ATARI_GROUND);
            if (target[1] != POS_Y_NONE) {
                effAng[0] = 0.0f;
                effAng[1] = Muki_plus_y(target, pos, 0.0f, PI);
                effAng[2] = 0.0f;
                effect_sys.eff_del(EFF_RYUHA2_R, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, NULL, this, 0);
                effect_sys.emi_set(EFF_RYUHA2_R, target, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_USERYUHA, 1, 0, target);
            }
            effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA2;
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                pl_to_normal();
            }
        }
        break;
    }
    }
}

/* He walks with his sword ready and attacks with the attack button, for 360 frames or until the second attack button
   is pressed; then a last attack. All that time hits do twice the damage to him. */
void cPl06::r1_Attack_ryuha3()
{
    u32 seqNow;

    setAttackType(CPL_ATK_TYPE_RYUHA3);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    set_SpStatData_1(SP_STAT_DM, 2.0f);
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        readyTime = 360;
        rno2++;
        plPadInputClear();
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                rno2++;
            }
        }
        if (motFramePassCheck(18.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA3_START, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case 2: /* the sword is ready; from here on legs and arms have their own motions */
        motion.setMotionHalf(motionPtr, MOT_RYUHA3_LEGS, sequencePtr, MOT_RYUHA3_LEGS, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP, MOTION_HALF_0);
        motion.setMotionHalf(motionPtr, MOT_RYUHA3_ARMS, sequencePtr, MOT_RYUHA3_ARMS, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP, MOTION_HALF_1);
        rno2++;
        plPadInputClear();
        /* fall through */
    case 3: { /* walking: attack button = 4, second attack button or time over = 6 */
        seqNow = motion.motion[MOTION_HALF_0].seqFlag | motion.motion[MOTION_HALF_1].seqFlag;
        cMotion2 *mot = &motion;
        if (readyTime <= 0 || cPl06_Keyck_ryuha3_0() == 1) {
            rno2 = 6;
        } else {
            if (cPl06_Keyck_ryuha3_1() == 1) {
                attackStep = 1;
                rno2 = 4;
            }
            if (!motStopTimer)
                mot->moveMotion();
            if (seqCallfreeChk(seqNow, SEQ_FOOT_R))
                effect_sys.emi_set(EFF_FOOT_R, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (seqCallfreeChk(seqNow, SEQ_FOOT_L))
                effect_sys.emi_set(EFF_FOOT_L, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    }
    case 4: /* the attack, one of two motions */
        attackMotionNo = (GameRnd() & 1) + MOT_RYUHA3_ATTACK;
        motion.setMotionHalf(motionPtr, attackMotionNo, sequencePtr, attackMotionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE,
                             MOTION_HALF_1);
        effect_sys.emi_set(EFF_RYUHA3_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
        rno2++;
        /* fall through */
    case 5: { /* at its end back to 3; attack button pressed again after 4 frames = one more hit */
        seqNow = motion.motion[MOTION_HALF_0].seqFlag | motion.motion[MOTION_HALF_1].seqFlag;
        cMotion2 *mot = &motion;
        if (seqCallfreeChk(seqNow, SEQ_ATTACK)) {
            plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        }
        if (!motStopTimer) {
            mot->moveMotion();
            if (mot->motion[MOTION_HALF_1].state == _Motion::STATE_END) {
                mot->setMotionHalf(motionPtr, MOT_RYUHA3_ARMS, sequencePtr, MOT_RYUHA3_ARMS,
                                   motion.motion[MOTION_HALF_0].frame, 10.0f, _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP,
                                   MOTION_HALF_1);
                ryuhaCount = 0;
                rno2 = 3;
            }
            if (seqCallfreeChk(seqNow, SEQ_WEP_CHANGE)) {
                if (wepKind == 5) {
                    plWep[0]->Show();
                    plWep[1]->Hide();
                    plWep[2]->Show();
                } else {
                    plWep[0]->Show();
                    plWep[1]->Show();
                    plWep[2]->Hide();
                }
            } else {
                plWep[0]->Hide();
                plWep[1]->Hide();
                plWep[2]->Show();
            }
        }
        if (seqCallfreeChk(seqNow, SEQ_FOOT_R))
            effect_sys.emi_set(EFF_FOOT_R, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (seqCallfreeChk(seqNow, SEQ_FOOT_L))
            effect_sys.emi_set(EFF_FOOT_L, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (ryuhaCount >= 4 && cPl06_Keyck_ryuha3_1() == 1)
            plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        ryuhaCount++;
        break;
    }
    case 6: /* the last attack */
        motion.setMotion(motionPtr, MOT_RYUHA3_END, NULL, 0, sequencePtr, MOT_RYUHA3_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 2;
        effect_sys.eff_del(EFF_RYUHA3, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
        rno2++;
        /* fall through */
    case 7: {
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(8.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA3_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(26.0f) == 1)
            endEffOn = 1;
        if (motFramePassCheck(51.0f) == 1)
            endEffOn = 0;
        if (endEffOn)
            effect_sys.emi_set(EFF_RYUHA3_END_LOOP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
    }
    if (readyTime-- <= 0)
        readyTime = 0;
}

/* The super combo. The states in which its button could be held are never reached. */
void cPl06::r1_spCombo()
{
    VEC color = {0.2f, 0.2f, 0.2f, 0.0f}; /* not used */
    VEC effPos;                           /* not used */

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
        if (check_EmPl() != 1) {
            alpha = ALPHA_OPAQUE;
            plWep[0]->alpha = ALPHA_OPAQUE;
            plWep[1]->alpha = ALPHA_OPAQUE;
            plWep[2]->alpha = ALPHA_OPAQUE;
        }
        effect_sys.emi_set(EFF_SP_COMBO, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_PL, SE_SP_COMBO, pos);
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        rno2++;
        /* fall through */
    case 1: /* at its end: 6 */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plWep[0]->subKind = cPlWep0600::SP_REACH_40;
                plWep[0]->subKind = cPlWep0600::SP_REACH_80;
                attackStep = 3;
                rno2 = 6;
            }
        }
        break;
    case 2: /* never reached, like all states up to 5 */
        rno2++;
        /* fall through */
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plWep[0]->subKind = cPlWep0600::SP_REACH_80;
                attackStep = 3;
                rno2 = 6;
            }
        }
        break;
    case 4: /* charging up */
        motion.setMotion(motionPtr, MOT_SP_COMBO_TAME, NULL, 0, sequencePtr, MOT_SP_COMBO_TAME, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 5: /* until the button is let go or the motion ends */
        if (motFramePassCheck(20.0f) == 1) {
            attackStep = 3;
            plWep[0]->subKind = cPlWep0600::SP_REACH_80;
        }
        if (cPl06_Keyck_sp_0() != 1)
            rno2++;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                attackStep = 2;
                plWep[0]->subKind = cPlWep0600::SP_REACH_60;
                rno2++;
            }
        }
        break;
    case 6: /* the attacks, all around him: one at frame 2, the others from frame 119 on */
        motion.setMotion(motionPtr, MOT_SP_COMBO_ATTACK, NULL, 0, sequencePtr, MOT_SP_COMBO_ATTACK, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_PL, SE_SP_COMBO_ATTACK, pos);
        rno2++;
        /* fall through */
    case 7: {
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
                resetEvtCam();
                plSpComboEndProc();
                pl_to_normal();
            }
        }
        if (motFramePassCheck(120.0f) == 1)
            plFlag &= ~PLFLG_COMBO_TIMER_STOP;
        if (motFramePassCheck(1.0f) == 1)
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(7.0f) == 1)
            Flg_on(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(118.0f) == 1) {
            padVibReq(PL_VIB_1, 20, 0, 0x80, 0, 0, NULL);
            retSpComboLight(30);
            Flg_off(Sys.stopFlag, STOP_ENEMY);
            plSeReq3D(PL_SE_BANK_PL, SE_SP_COMBO_2, pos);
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (check_EmPl() != 1) {
            if (seqCallfreeChk(seq, SEQ_HIDE))
                plWep[0]->alpha = 0;
            else
                plWep[0]->alpha = ALPHA_OPAQUE;
        }
        if (motFramePassCheck(122.0f) == 1)
            attackStep = 4;
        if (motFramePassCheck(118.0f) == 1)
            effect_sys.emi_set(EFF_SP_COMBO_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(45.0f) == 1)
            Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        break;
    }
    }
}

/* The effects of the weapons 2 to 5; which of the three weapons is shown; the end of a special attack that was interrupted. */
void cPl06::plCk()
{
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (wepKind == 2) {
        if (seqCallfreeChk(seq, SEQ_WEP_EFF) && wepEffTimer % 4 == 0)
            effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
    }
    if (wepKind == 5) {
        if (seqCallfreeChk(seq, SEQ_WEP_EFF) && wepEffTimer % 7 == 0)
            effect_sys.emi_set(EFF_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
    }
    wepEffTimer++;
    wepEffTimer %= 100;
    if (rno1 != PL_RNO1_EVENT) {
        if (wepKind == 3) {
            if (seqCallfreeChk(seq, SEQ_WEP_EFF)) {
                if (!wepEffOn) {
                    wepEffOn = WEP_EFF_ON;
                    effect_sys.emi_set(EFF_WEP3, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0,
                                       group);
                }
            } else {
                if (wepEffOn) {
                    wepEffOn = WEP_EFF_OFF;
                    effect_sys.eff_del(EFF_WEP3, kind, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                }
            }
        }
        if (wepKind == 4) {
            if (seqCallfreeChk(seq, SEQ_WEP_EFF)) {
                if (!wepEffOn) {
                    wepEffOn = WEP_EFF_ON;
                    effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0,
                                       group);
                }
            } else {
                if (wepEffOn) {
                    wepEffOn = WEP_EFF_OFF;
                    effect_sys.eff_del(EFF_WEP4, kind, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                }
            }
        }
    } else {
        /* an effect left from the battle: it is started again as one of the event */
        if (wepEffOn == WEP_EFF_ON)
            wepEffOn = WEP_EFF_OFF;
        if (wepKind == 3) {
            if (seqCallfreeChk(seq, SEQ_WEP_EFF)) {
                if (!wepEffOn) {
                    wepEffOn = WEP_EFF_EVENT;
                    effect_sys.emi_set(EFF_WEP3, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0,
                                       group);
                }
            } else {
                if (wepEffOn) {
                    wepEffOn = WEP_EFF_OFF;
                    effect_sys.eff_del(EFF_WEP3, kind, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                }
            }
        }
        if (wepKind == 4) {
            if (seqCallfreeChk(seq, SEQ_WEP_EFF)) {
                if (!wepEffOn) {
                    wepEffOn = WEP_EFF_EVENT;
                    effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0,
                                       group);
                }
            } else {
                if (wepEffOn) {
                    wepEffOn = WEP_EFF_OFF;
                    effect_sys.eff_del(EFF_WEP4, kind, plWep[0]->getPartsPtr(0)->worldMat, this, 0);
                }
            }
        }
    }
    if (wepKind == 5) {
        if (seqCallfreeChk(seq, SEQ_WEP_CHANGE)) {
            plWep[0]->Show();
            plWep[1]->Hide();
            plWep[2]->Show();
        } else {
            wepChange = 2;
            plWep[0]->Hide();
            plWep[1]->Hide();
            plWep[2]->Show();
        }
    } else {
        if (seqCallfreeChk(seq, SEQ_WEP_CHANGE)) {
            plWep[0]->Show();
            plWep[1]->Show();
            plWep[2]->Hide();
        } else {
            wepChange = 2;
            plWep[0]->Hide();
            plWep[1]->Hide();
            plWep[2]->Show();
        }
    }
    if (nowAttackType != CPL_ATK_TYPE_RYUHA0 && ck_PlFlag(PL_CK_RYUHA0) == 1) {
        if (check_EmPl() != 1) {
            alpha = ALPHA_OPAQUE;
            plWep[0]->alpha = ALPHA_OPAQUE;
            plWep[1]->alpha = ALPHA_OPAQUE;
            plWep[2]->alpha = ALPHA_OPAQUE;
        }
    }
    if (nowAttackType != CPL_ATK_TYPE_RYUHA1 && ck_PlFlag(PL_CK_RYUHA1) == 1) {
        ckPlFlagBits &= ~PL_CK_RYUHA1;
        if (check_EmPl() != 1)
            plWep[0]->alpha = ALPHA_OPAQUE;
    }
    if (nowAttackType != CPL_ATK_TYPE_SP && nowAttackType != CPL_ATK_TYPE_RYUHA0 && ck_PlFlag(PL_CK_RYUHA0) == 1) {
        ckPlFlagBits &= ~PL_CK_RYUHA0;
        resetEvtCam();
    }
    if (nowAttackType != CPL_ATK_TYPE_SP && nowAttackType != CPL_ATK_TYPE_RYUHA2 &&
        nowAttackType != CPL_ATK_TYPE_L2 && ck_PlFlag(PL_CK_RYUHA2) == 1) {
        plFlag &= ~PLFLG_COMBO_TIMER_STOP;
        ckPlFlagBits &= ~PL_CK_RYUHA2;
    }
}

int cPl06::cPl06_Keyck_ryuha1_0()
{
    return (padBitTrg & get_RyuhaBatton(1)) != 0;
}

int cPl06::cPl06_Keyck_ryuha3_0()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

int cPl06::cPl06_Keyck_ryuha3_1()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK)
        return 1;
    return 0;
}

int cPl06::cPl06_Keyck_sp_0()
{
    if (padBit & PL_PAD_BIT_SPECIAL)
        return 1;
    return 0;
}
