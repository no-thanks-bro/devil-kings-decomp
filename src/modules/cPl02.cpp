/* Yukimura ("Scorpio" in the English texts): fights with a spear in each hand and kicks in his second attack and his special attack 3. */
#include "cObj.h"
#include "cPl02.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCloth.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cVoice.h"
#include "caplib.h"
#include "global.h"
#include "main.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_L_ATTACK_JUMP = 50,
    MOT_L_ATTACK_JUMP_2 = 51,
    MOT_L_ATTACK_JUMP_3 = 52,
    MOT_RYUHA0 = 130,
    MOT_RYUHA0_LOOP = 131,
    MOT_RYUHA0_END = 132,
    MOT_RYUHA2 = 140,
    MOT_RYUHA2_LOOP = 141,
    MOT_RYUHA2_END = 142,
    MOT_RYUHA1 = 150,
    MOT_RYUHA3 = 160,
    MOT_RYUHA3_LOOP = 161,
    MOT_RYUHA3_LAST_KICK = 162,
    MOT_RYUHA3_KICK = 163,
    MOT_RYUHA3_KICK_LOOP = 164,
    MOT_RYUHA3_KICK_END = 165,
    MOT_RYUHA4 = 170,
    MOT_RYUHA4_LOOP = 171,
    MOT_RYUHA4_END = 172,
    MOT_L2_ATTACK = 200, /* two for each step: the attack and the way back */
    MOT_L2_ATTACK_BACK = 201
};

/* The effects */
enum
{
    EFF_RYUHA2_GROUND = 0x3,
    EFF_L2_ATTACK_5 = 0xE,
    EFF_L_ATTACK_8 = 0x50,
    EFF_L_ATTACK_5 = 0x51,
    EFF_RYUHA3 = 0x52,
    EFF_RYUHA3_WEP = 0x53,
    EFF_RYUHA0_END = 0x54,
    EFF_WEP_LOOP = 0x55,
    EFF_RYUHA2_WEP1_3 = 0x57,
    EFF_RYUHA2_WEP0_3 = 0x58,
    EFF_RYUHA2_WEP1 = 0x59,
    EFF_RYUHA0 = 0x5C,
    EFF_RYUHA0_2 = 0x5D,
    EFF_RYUHA3_KICK_FOOT = 0x5E,
    EFF_RYUHA3_KICK = 0x5F,
    EFF_RYUHA3_FOOT = 0x61,
    EFF_RYUHA2_WEP_LOOP = 0x63,
    EFF_RYUHA2_WEP0 = 0x64,
    EFF_L2_ATTACK_8 = 0xBA,
    EFF_RYUHA4_END_3 = 0x104,
    EFF_SP_COMBO_WEP_2 = 0x115,
    EFF_SP_COMBO_3 = 0x1EA,
    EFF_RYUHA3_LAST_KICK = 0x1EE,
    EFF_L2_ATTACK_7 = 0x1F4,
    EFF_RYUHA1 = 0x20A,
    EFF_RYUHA1_2 = 0x20B,
    EFF_GROUND_HIT = 0x20D,
    EFF_GROUND_HIT_WATER = 0x20F,
    EFF_SP_COMBO_WEP = 0x215,
    EFF_SP_COMBO_WEP_3 = 0x216,
    EFF_RYUHA3_LOOP = 0x247,
    EFF_WEP2 = 0x269,
    EFF_GUARD = 0x270,
    EFF_WEP4 = 0x2C9,
    EFF_SP_COMBO_4 = 0x2DF,
    EFF_RYUHA4_WEP_3 = 0x353,
    EFF_RYUHA4_WEP_2 = 0x354,
    EFF_RYUHA4_BODY = 0x39A,
    EFF_RYUHA4_WEP = 0x39B,
    EFF_RYUHA4_WEP_START = 0x39C,
    EFF_RYUHA4_WEP_START_2 = 0x39D,
    EFF_RYUHA4_BODY_START = 0x39E,
    EFF_RYUHA4_END = 0x39F,
    EFF_RYUHA4_END_2 = 0x3A0,
    EFF_RYUHA0_3 = 0x3B3,
    EFF_SP_COMBO_TORSO = 0x3FF,
    EFF_L2_ATTACK_2 = 0x43D,
    EFF_L2_ATTACK_3 = 0x43E,
    EFF_L2_ATTACK_4 = 0x464,
    EFF_WEP5_R = 0x4B9,
    EFF_WEP5_L = 0x4BB,
    EFF_L2_ATTACK_1 = 0x4DF
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_SHINGEN = 10
};

/* The player's own bits of the sequences (the common ones: PL_SEQ) */
enum
{
    SEQ_KICK_R = 0x1000000,  /* the second attack: the right foot hits */
    SEQ_KICK_L = 0x2000000,  /* the second attack: the left foot hits */
    SEQ_JUMP_OK = 0x2000000, /* special attack 1: a jump can follow */
    SEQ_KEY_OK = 0x1000000,  /* special attack 4: the button counts */
    SEQ_WEP_HIDE = 0x4000000
};

/* cPl02::ryuhaEffStep in special attack 4: the state of its effects */
enum
{
    /* at its start: these are on */
    RYUHA4_EFF_WEP_START = 0x1,
    RYUHA4_EFF_WEP_START_2 = 0x2,
    RYUHA4_EFF_BODY_START = 0x4,
    /* at its end: the first three are off, the last two on */
    RYUHA4_EFF_WEP_3_OFF = 0x1,
    RYUHA4_EFF_WEP_2_OFF = 0x2,
    RYUHA4_EFF_BODY_OFF = 0x4,
    RYUHA4_EFF_END = 0x8,
    RYUHA4_EFF_END_2 = 0x10
};

enum
{
    RYUHA4_LEVEL_MAX = 6,
    VOICE_SHINGEN = 0x86 /* two of them */
};

/* The effect of a step of the second attack */
struct KICK_EFF
{
    int motionNo;
    f32 frame; /* -1 = the end of the list */
    u32 effNo;
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_DM_CNT, 1.3f, 0.035f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 24},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 5.0f * 0.1f, 0.8f * 0.1f, 0.0f, 0.0f, 0, 12},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 9.0f * 0.1f, 0.4f * 0.1f, 0.0f, 0.0f, 0, 12},
    {ATK_PARAM::ATK_PARAM_ZMOVE, 0.0f, 0.0f, 0.0f, 0.0f, 8.0f, 0.0f, 0, 0}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0},
    {2, 3}, /* CPL_ATK_TYPE_JUMP_L */
    {0},
    {0},
    {1, 1}, /* CPL_ATK_TYPE_RYUHA1 */
    {4, 4}  /* CPL_ATK_TYPE_RYUHA2 */
};

cPl02::cPl02()
{
}

cPl02::~cPl02()
{
}

void cPl02::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;

    get_CreateWepData(id0, id1, isEmPl);
    if (id0 != WEP_NONE) {
        get_pPlWep()[0] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, isEmPl));
        plWep[0]->zanzouOn = 1;
        plWep[0]->wepNo = 0;
        plWep[0]->subKind = 0;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
        plWep[1]->zanzouOn = 1;
        plWep[1]->wepNo = 1;
        plWep[1]->subKind = 0;
    }
    if (wepKind == 3) {
        get_pPlWep()[2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL02_ARM, isEmPl));
        plWep[2]->wepNo = 2;
        plWep[2]->subKind = 0;
        get_pPlWep()[3] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL02_ARM + 1), isEmPl));
        plWep[3]->wepNo = 3;
        plWep[3]->subKind = 0;
    }
    if (wepKind == 4) {
        get_pPlWep()[2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL02_ARM + 2), isEmPl));
        plWep[2]->wepNo = 2;
        plWep[2]->subKind = 1;
        get_pPlWep()[3] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL02_ARM + 3), isEmPl));
        plWep[3]->wepNo = 3;
        plWep[3]->subKind = 1;
    }
    if (wepKind == 5) {
        get_pPlWep()[2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL02_ARM + 4), isEmPl));
        plWep[2]->wepNo = 2;
        plWep[2]->subKind = 1;
        get_pPlWep()[3] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL02_ARM + 5), isEmPl));
        plWep[3]->wepNo = 3;
        plWep[3]->subKind = 1;
    }
}

/* Where his attacks differ from what commonInitialize() has set. Special attack 3, the kicks, hits allies too, but
   without damage; the super combo cannot be guarded. */
void cPl02::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 2;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (!(emflg & EMFLG_ENEMY))
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        else
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        attackFlag[CPL_ATK_TYPE_RYUHA2][0] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA2][1] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
    }
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    for (u32 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackKind[CPL_ATK_TYPE_JUMP_H][i] = ATK_CK_WORK::ATK_KIND_WEAK;
        attackKind[CPL_ATK_TYPE_JUMP_L][i] = ATK_CK_WORK::ATK_KIND_WEAK;
    }
    attackKind[CPL_ATK_TYPE_L2][0] = ATK_CK_WORK::ATK_KIND_HIZA_TUKI;
    attackKind[CPL_ATK_TYPE_L2][1] = ATK_CK_WORK::ATK_KIND_HIZA_TUKI;
    attackKind[CPL_ATK_TYPE_L2][4] = ATK_CK_WORK::ATK_KIND_RENDA;
    attackKind[CPL_ATK_TYPE_L2][7] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_JUMP_L][2] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_RENDA;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][2] = ATK_CK_WORK::ATK_KIND_RENDA;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA4][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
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
    if (get_WepKind() == 3 || get_WepKind() == 4 || get_WepKind() == 4) { /* a slip: 4 twice, the kind 5 has them too */
        plWep[2]->Show();
        plWep[3]->Show();
    }
}

void cPl02::Release()
{
    commonRelease();
}

void cPl02::r0_init()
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

void cPl02::r1_lAttack()
{
    setAttackType(CPL_ATK_TYPE_L);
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
            if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_5 && motFramePassCheck(18.0f) == 1)
                effect_sys.emi_set(EFF_L_ATTACK_5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK_8 && motFramePassCheck(9.0f) == 1)
                effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    }
}

void cPl02::r1_lAttackBack()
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

/* The second attack: eight kicks (l2attack_HitSet). */
void cPl02::r1_l2Attack()
{
    u32 motionNo;

    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L2);
        setlAtkStep();
        motionNo = MOT_L2_ATTACK + attackStep * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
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
                    setRno12(PL_RNO1_L2_ATTACK_BACK, 0);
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
            KICK_EFF kickEff[] = {
                {MOT_L2_ATTACK, 18.0f, EFF_L2_ATTACK_1},
                {MOT_L2_ATTACK + 2, 18.0f, EFF_L2_ATTACK_2},
                {MOT_L2_ATTACK + 4, 18.0f, EFF_L2_ATTACK_3},
                {MOT_L2_ATTACK + 6, 12.0f, EFF_L2_ATTACK_4},
                {MOT_L2_ATTACK + 8, 18.0f, EFF_L2_ATTACK_5},
                {MOT_L2_ATTACK + 10, 12.0f, EFF_L2_ATTACK_3},
                {MOT_L2_ATTACK + 12, 20.0f, EFF_L2_ATTACK_7},
                {MOT_L2_ATTACK + 14, 16.0f, EFF_L2_ATTACK_8},
                {0, -1.0f, 0}
            };
            int nowMotionNo = motion.motion[MOTION_HALF_0].motionNo;
            for (u16 i = 0; kickEff[i].frame >= 0.0f; i++) {
                if (nowMotionNo == kickEff[i].motionNo && motFramePassCheck(kickEff[i].frame))
                    effect_sys.emi_set(kickEff[i].effNo, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    }
}

void cPl02::r1_l2AttackBack()
{
    u32 motionNo;

    switch (rno2) {
    case 0:
        resetWepMove();
        motionNo = MOT_L2_ATTACK_BACK + (attackStep - 1) * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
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

/* Three attacks in the air. If one of the first two hits, it lifts him up again. */
void cPl02::r1_lAttackJump()
{
    int motionNo[] = {MOT_L_ATTACK_JUMP, MOT_L_ATTACK_JUMP_2, MOT_L_ATTACK_JUMP_3};

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, motionNo[attackStep], NULL, 0, sequencePtr, motionNo[attackStep], 0.0f, 0.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_L);
        attackStep++;
        rno2 = 1;
        if (attackStep >= 3) {
            speedY = jumpSpeed / 1.8f;
            gravity = gravityDef / 1.2f;
        } else {
            if (plStatusOld & PL_STATUS_JUMP_D) {
                speedY = jumpSpeed * 0.25f;
                plStatus |= PL_STATUS_JUMP_U;
            }
            gravity = gravityDef;
        }
        plSeReq3D(PL_SE_BANK_PL, PL_SE_L_ATTACK_JUMP, pos);
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if ((plStatusOld & PL_STATUS_ATK_HIT) && attackStep < 3) {
            speedY = 40.0f * 0.01f;
            gravity = 18.0f * 0.01f;
            plStatus &= ~PL_STATUS_JUMP_D;
            plStatus |= PL_STATUS_JUMP_U;
            kakkuNum = 1;
            jumpHit = 1;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                int stat;
                if ((stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                    setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                else
                    setRno12(PL_RNO1_JUMP_D, 0);
            }
            if (attackStep > 3)
                attackStep = 3;
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            if (attackStep < 3 && jumpHit) {
                int stat;
                if ((stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                    setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
            }
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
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
void cPl02::r1_hAttackJump()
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
        if (motFramePassCheck(5.0f) == 1) {
            if (floorFlag & FLOOR_WATER)
                effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            else
                effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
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

/* A series of quick attacks, a second one if the button is pressed again, and a last attack that knocks the enemies away. */
void cPl02::r1_Attack_ryuha0()
{
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        ryuhaLoopNum = 0;
        ryuhaLoopMax = 1;
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* the quick attacks */
        motion.setMotion(motionPtr, MOT_RYUHA0_LOOP, NULL, 0, sequencePtr, MOT_RYUHA0_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        ryuhaNext = 0;
        rno2++;
        /* fall through */
    case 3: /* at their end: button pressed = back to 2, but only once */
        if (cPl02_Keyck_ryuha0_0() == 1 && ryuhaLoopNum < ryuhaLoopMax)
            ryuhaNext = 1;
        effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (ryuhaEffTimer % 2 == 0)
            effect_sys.emi_set(EFF_RYUHA0_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (ryuhaEffTimer % 3 == 0)
            effect_sys.emi_set(EFF_RYUHA0_3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        ryuhaEffTimer++;
        ryuhaEffTimer %= 100;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (ryuhaNext == 0) {
                    rno2 = 4;
                } else {
                    rno2 = 2;
                    ryuhaLoopNum++;
                }
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        break;
    case 4: /* the last attack */
        motion.setMotion(motionPtr, MOT_RYUHA0_END, NULL, 0, sequencePtr, MOT_RYUHA0_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 2;
        rno2++;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            else if (motFramePassCheck(15.0f) == 1)
                effect_sys.emi_set(EFF_RYUHA0_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

/* An attack that knocks the enemies up into the air. If the button is held at the right moment he jumps after them. */
void cPl02::r1_Attack_ryuha1()
{
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA1;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        plCameraReq(5, 0);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA1;
                resetEvtCam();
                pl_to_normal();
            }
        }
        if (motFramePassCheck(18.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(32.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA1_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        if (seqCallfreeChk(seq, SEQ_JUMP_OK) && cPl02_Keyck_ryuha1_0() == 1)
            setRno12(PL_RNO1_JUMP_U, 0);
        break;
    }
}

/* Charges up while the button is held, then attacks twice. When fully charged the first of the two cannot be guarded. */
void cPl02::r1_Attack_ryuha2()
{
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA2;
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        attackFlag[CPL_ATK_TYPE_RYUHA2][0] &= ~ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA2][1] &= ~ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* charging up */
        motion.setMotion(motionPtr, MOT_RYUHA2_LOOP, NULL, 0, sequencePtr, MOT_RYUHA2_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        timer = 1;
        timer2 = 0;
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
        rno2++;
        /* fall through */
    case 3: /* until the button is let go, or the motion ends: fully charged */
        if (cPl02_Keyck_ryuha2_0() != 1) {
            rno2++;
            break;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                attackFlag[CPL_ATK_TYPE_RYUHA2][0] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
                attackFlag[CPL_ATK_TYPE_RYUHA2][1] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
                attackStep = 2;
                rno2++;
            }
        }
        if (ryuhaEffStep % 3 == 0) {
            effect_sys.emi_set(EFF_RYUHA2_WEP_LOOP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA2_WEP_LOOP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (motFramePassCheck(1.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(20.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(40.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(60.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(80.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(100.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        if (motFramePassCheck(120.0f) == 1)
            plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        break;
    case 4: /* two attacks: frames 32 to 44, then 66 to 68 */
        motion.setMotion(motionPtr, MOT_RYUHA2_END, NULL, 0, sequencePtr, MOT_RYUHA2_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plSeReq3D(PL_SE_BANK_USERYUHA, 4, pos);
        rno2++;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA2;
                pl_to_normal();
            }
        }
        if (motFramePassCheck(64.0f) == 1)
            attackStep = 3;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        if (motFramePassCheck(26.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA2_WEP0, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(33.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA2_WEP1, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(66.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA2_GROUND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(100.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA2_WEP0_3, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA2_WEP1_3, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            timer = 0;
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
    ryuhaEffStep++;
    int rest = ryuhaEffStep % 11; /* not used, but the game does the division */
    if (timer != 0) {
        timer2 %= 10;
        if (timer2 == 0) {
            effect_sys.emi_set(EFF_WEP_LOOP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_WEP_LOOP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        timer2++;
    }
}

/* After the first attack he waits, without hitting, until a button is pressed: the attack button for one last kick,
   the second attack button for a kick and up to four more in a row. All kicks are with the right foot. */
void cPl02::r1_Attack_ryuha3()
{
    u32 seq;

    setAttackType(CPL_ATK_TYPE_RYUHA3);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA3;
    switch (rno2) {
    case 0: /* the first attack, with the spears */
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        ryuhaEffStep = 0;
        plPadInputClear();
        attackStep = 1;
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (motFramePassCheck(41.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA3_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA3_WEP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        break;
    case 2: /* waits; it does not hit */
        motion.setMotion(motionPtr, MOT_RYUHA3_LOOP, NULL, 0, sequencePtr, MOT_RYUHA3_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        ryuhaEffStep = 0;
        rno2++;
        /* fall through */
    case 3: /* until a button is pressed: attack = 4, second attack = 6 */
        if (cPl02_Keyck_ryuha3_1() == 1) {
            rno2 = 6;
            ryuhaNext = 1;
            ryuhaLoopNum = 0;
            break;
        }
        if (cPl02_Keyck_ryuha3_0() == 1) {
            rno2 = 4;
            break;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2 = 2;
        }
        if (ryuhaEffStep == 0) {
            effect_sys.emi_set(EFF_RYUHA3_LOOP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA3_LOOP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        ryuhaEffStep++;
        ryuhaEffStep %= 3;
        if (motFramePassCheck(1.0f) == 1)
            plSeReq2D(PL_SE_BANK_USERYUHA, 5, 0, pos);
        if (motFramePassCheck(20.0f) == 1)
            plSeReq2D(PL_SE_BANK_USERYUHA, 5, 0, pos);
        if (motFramePassCheck(40.0f) == 1)
            plSeReq2D(PL_SE_BANK_USERYUHA, 5, 0, pos);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        break;
    case 4: /* the last attack: a kick */
        motion.setMotion(motionPtr, MOT_RYUHA3_LAST_KICK, NULL, 0, sequencePtr, MOT_RYUHA3_LAST_KICK, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 2;
        plCameraReq(12, 0);
        effect_sys.emi_set(EFF_RYUHA3_LAST_KICK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA3;
                resetEvtCam();
                pl_to_normal();
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    case 6: /* the first kick */
        motion.setMotion(motionPtr, MOT_RYUHA3_KICK, NULL, 0, sequencePtr, MOT_RYUHA3_KICK, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 3;
        ryuhaEffStep = 0;
        rno2++;
        /* fall through */
    case 7:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (motFramePassCheck(30.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA3_FOOT, NULL, NULL, getPartsPtr(PL_PARTS_FOOT_R)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case 8: /* the next kick */
        motion.setMotion(motionPtr, MOT_RYUHA3_KICK_LOOP, NULL, 0, sequencePtr, MOT_RYUHA3_KICK_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        ryuhaLoopMax = 3;
        ryuhaNext = 0;
        rno2++;
        /* fall through */
    case 9: /* the kick; button pressed = back to 8, at most three times */
        if (cPl02_Keyck_ryuha3_3() == 1 && ryuhaLoopNum < ryuhaLoopMax)
            ryuhaNext = 1;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (ryuhaNext == 0) {
                    rno2 = 10;
                } else {
                    rno2 = 8;
                    ryuhaLoopNum++;
                }
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        effect_sys.emi_set(EFF_RYUHA3_KICK_FOOT, NULL, NULL, getPartsPtr(PL_PARTS_FOOT_R)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (ryuhaEffStep == 0)
            effect_sys.emi_set(EFF_RYUHA3_KICK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        ryuhaEffStep++;
        ryuhaEffStep %= 2;
        break;
    case 10: /* the way back from the kicks; still hits up to frame 7 */
        motion.setMotion(motionPtr, MOT_RYUHA3_KICK_END, NULL, 0, sequencePtr, MOT_RYUHA3_KICK_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        rno2++;
        /* fall through */
    case 11:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(24.0f) == 1)
            effect_sys.eff_del(EFF_RYUHA3_FOOT, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_FOOT_R)->worldMat, this, 0);
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

/* Turns round and round as long as the button is pressed at the right moment, once in each turn; the turns get faster
   each time. Only the motion file for the AI has its motions (170 to 172); with that of the player motion 0 is played instead. */
void cPl02::r1_Attack_ryuha4()
{
    u32 seq;

    setAttackType(CPL_ATK_TYPE_RYUHA4);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0: /* preparing; hits from frame 91 on */
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        ryuhaNext = 0;
        ryuhaEffStep = 0;
        ryuhaLoopNum = 0;
        rno2++;
        /* fall through */
    case 1: /* until the motion ends; the button must be pressed once at the right moment (SEQ_KEY_OK) */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (ryuhaLoopNum == 0 && cPl02_Keyck_ryuha4_0() == 1) {
            if (seqCallfreeChk(seq, SEQ_KEY_OK)) {
                ryuhaNext = ryuhaLoopNum = 1;
            } else {
                ryuhaNext = 0;
            }
        }
        if (motFramePassCheck(60.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_WEP_START;
        if (motFramePassCheck(130.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_WEP_START_2;
        if (motFramePassCheck(180.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_BODY_START;
        if (ryuhaEffTimer % 22 == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if ((ryuhaEffStep & RYUHA4_EFF_WEP_START) && ryuhaEffTimer % 2 == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_START, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_START, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if ((ryuhaEffStep & RYUHA4_EFF_WEP_START_2) && ryuhaEffTimer % 2 == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_START_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_START_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if ((ryuhaEffStep & RYUHA4_EFF_BODY_START) && ryuhaEffTimer % 4 == 0)
            effect_sys.emi_set(EFF_RYUHA4_BODY_START, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case 2: /* button pressed in time: the turns; if not, the way back at once (5) */
        if (ryuhaNext == 1) {
            motion.setMotion(motionPtr, MOT_RYUHA4_LOOP, NULL, 0, sequencePtr, MOT_RYUHA4_LOOP, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
            plPadInputClear();
            ryuhaNext = 0;
            ryuhaLoopNum = 0;
            ryuhaEffStep = 0;
            ryuhaLoopMax = 1;
            motSpeed = 1.0f;
            rno2++;
        } else {
            motion.setMotion(motionPtr, MOT_RYUHA4_END, NULL, 0, sequencePtr, MOT_RYUHA4_END, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE);
            plPadInputClear();
            setHalfSpeed(&motion, MOTION_HALF_0, 1.0f);
            attackStep = 2;
            rno2 = 5;
            ryuhaEffStep = 0;
            break;
        }
        /* fall through */
    case 3: /* one turn after the other; button not pressed in time = 4 */
        if (ryuhaEffTimer % 2 == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (ryuhaLoopNum == 0 && cPl02_Keyck_ryuha4_0() == 1) {
            ryuhaLoopNum = 1;
            if (seqCallfreeChk(seq, SEQ_KEY_OK))
                ryuhaNext = 1;
            else
                ryuhaNext = 0;
        }
        /* faster in the first part of the turn, slower in the second one */
        if (motFramePassCheck(40.0f) == 1)
            ryuhaEffStep = 1;
        if (ryuhaEffStep == 0)
            motSpeed += ryuhaLoopMax * 0.001f;
        else
            motSpeed -= ryuhaLoopMax * 0.002f;
        setHalfSpeed(&motion, MOTION_HALF_0, motSpeed);
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                if (ryuhaNext == 1) {
                    if (ryuhaLoopMax < RYUHA4_LEVEL_MAX)
                        ryuhaLoopMax++;
                    else
                        ryuhaLoopMax = RYUHA4_LEVEL_MAX;
                } else {
                    rno2++;
                }
                ryuhaEffStep = 0;
                motSpeed = 1.0f;
                ryuhaLoopNum = 0;
                ryuhaNext = 0;
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA4);
        break;
    case 4: /* a last attack that knocks the enemies away, and the way back */
        motion.setMotion(motionPtr, MOT_RYUHA4_END, NULL, 0, sequencePtr, MOT_RYUHA4_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        setHalfSpeed(&motion, MOTION_HALF_0, 1.0f);
        attackStep = 2;
        ryuhaEffStep = 0;
        rno2++;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(90.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_WEP_3_OFF;
        if (motFramePassCheck(25.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_WEP_2_OFF;
        if (motFramePassCheck(16.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_BODY_OFF;
        if (motFramePassCheck(30.0f) == 1)
            ryuhaEffStep |= RYUHA4_EFF_END;
        if (motFramePassCheck(46.0f) == 1) {
            ryuhaEffStep &= ~RYUHA4_EFF_END;
            ryuhaEffStep |= RYUHA4_EFF_END_2;
        }
        if (motFramePassCheck(126.0f) == 1)
            ryuhaEffStep &= ~RYUHA4_EFF_END_2;
        if (!(ryuhaEffStep & RYUHA4_EFF_WEP_3_OFF) && ryuhaEffTimer % 22 == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_3, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_3, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (!(ryuhaEffStep & RYUHA4_EFF_WEP_2_OFF) && ryuhaEffTimer % 2 == 0) {
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (!(ryuhaEffStep & RYUHA4_EFF_BODY_OFF) && ryuhaEffTimer % 2 == 0)
            effect_sys.emi_set(EFF_RYUHA4_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (ryuhaEffStep & RYUHA4_EFF_END)
            effect_sys.emi_set(EFF_RYUHA4_END, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if ((ryuhaEffStep & RYUHA4_EFF_END_2) && ryuhaEffTimer % 2 == 0) {
            if (check_EmPl() != 1) {
                effect_sys.emi_set(EFF_RYUHA4_END_2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_RYUHA4_END_3, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            } else {
                effect_sys.emi_set(EFF_RYUHA4_END_2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
    ryuhaEffTimer++;
    ryuhaEffTimer %= 100;
}

/* The super combo. The enemies stand still at its start (to frame 95) and again after the last hit (530 to 628). */
void cPl02::r1_spCombo()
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
        ryuhaEffStep = 0;
        ryuhaLoopNum = 0;
        effect_sys.emi_set(EFF_COM_SP_COMBO_BODY_2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_TORSO, NULL, NULL, getPartsPtr(PL_PARTS_TORSO)->worldMat, plWep[1], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
                effect_sys.eff_del(EFF_COM_SP_COMBO_BODY_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
                effect_sys.eff_del(EFF_SP_COMBO_WEP_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(0)->worldMat,
                                   plWep[0], 0);
                effect_sys.eff_del(EFF_SP_COMBO_WEP_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[1]->getPartsPtr(0)->worldMat,
                                   plWep[1], 0);
                plSpComboEndProc();
                pl_to_normal();
            }
        }
        if (motFramePassCheck(510.0f) == 1)
            plFlag |= PLFLG_COMBO_TIMER_STOP;
        if (motFramePassCheck(530.0f) == 1 || motFramePassCheck(120.0f) == 1)
            plFlag &= ~PLFLG_COMBO_TIMER_STOP;
        motFramePassCheck(601.0f); /* the result is not used */
        if (ryuhaLoopNum == 0) {
            if (ryuhaEffStep == 0) {
                effect_sys.emi_set(EFF_WEP_LOOP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_WEP_LOOP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            ryuhaEffStep++;
            ryuhaEffStep %= 11;
        }
        if (motFramePassCheck(570.0f) == 1) {
            effect_sys.emi_set(EFF_SP_COMBO_WEP_3, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_SP_COMBO_WEP_3, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (motFramePassCheck(95.0f) == 1) {
            Flg_off(Sys.stopFlag, STOP_ENEMY);
            effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
        }
        if (motFramePassCheck(510.0f) == 1)
            effect_sys.emi_set(EFF_SP_COMBO_3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(628.0f) == 1)
            effect_sys.emi_set(EFF_SP_COMBO_4, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(504.0f) == 1)
            attackStep = 2;
        if (motFramePassCheck(539.0f) == 1)
            Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
        if (motFramePassCheck(530.0f) == 1)
            Flg_on(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(628.0f) == 1)
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        break;
    }
}

/* The effects of the weapons 2, 4 and 5 and of the guard; the end of a special attack that was interrupted. */
void cPl02::plCk()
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
    if (guardEffTimer % 4 == 0 && wepKind == 2) {
        effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
        effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
    }
    if (wepKind == 4 && wepEffTimer % 4 == 0) {
        effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
        effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
    }
    if (wepKind == 5 && wepEffTimer % 4 == 0) {
        effect_sys.emi_set(EFF_WEP5_R, NULL, NULL, plWep[2]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
        effect_sys.emi_set(EFF_WEP5_L, NULL, NULL, plWep[3]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
    }
    wepEffTimer++;
    wepEffTimer %= 100;
    if (guardEffTimer % 4 == 0) {
        if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_GUARD)
            effect_sys.emi_set(EFF_GUARD, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_GUARDING)
            effect_sys.emi_set(EFF_GUARD, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
    guardEffTimer++;
    guardEffTimer %= 10;
    if (nowAttackType != CPL_ATK_TYPE_RYUHA2 && ck_PlFlag(PL_CK_RYUHA2) == 1) {
        ckPlFlagBits &= ~PL_CK_RYUHA2;
        plSeReq3D(PL_SE_BANK_USERYUHA, 4, pos);
    }
    if (nowAttackType != CPL_ATK_TYPE_RYUHA3 && ck_PlFlag(PL_CK_RYUHA3) == 1) {
        plSeReq3D(PL_SE_BANK_USERYUHA, 4, pos);
        effect_sys.eff_del(EFF_RYUHA3_FOOT, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_FOOT_R)->worldMat, this, 0);
    }
    if (nowAttackType != CPL_ATK_TYPE_SP) {
        if (nowAttackType != CPL_ATK_TYPE_RYUHA1 && ck_PlFlag(PL_CK_RYUHA1) == 1) {
            ckPlFlagBits &= ~PL_CK_RYUHA1;
            resetEvtCam();
        }
        if (nowAttackType != CPL_ATK_TYPE_RYUHA3 && ck_PlFlag(PL_CK_RYUHA3) == 1) {
            ckPlFlagBits &= ~PL_CK_RYUHA3;
            resetEvtCam();
        }
    }
    if (seqCallfreeChk(seq, SEQ_WEP_HIDE)) {
        plWep[0]->Hide();
        plWep[1]->Hide();
    }
    if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_WAIT) {
        clothInfoTbl[0].flag |= CLOTH_INFO::CLOTH_WIND;
        clothInfoTbl[1].flag |= CLOTH_INFO::CLOTH_WIND;
        clothInfoTbl[2].flag |= CLOTH_INFO::CLOTH_WIND;
    }
}

void cPl02::seqFreeChk(u32 seq)
{
    if (nowAttackType == CPL_ATK_TYPE_L2) {
        if (seq & SEQ_KICK_R)
            l2attack_HitSet(0);
        if (seq & SEQ_KICK_L)
            l2attack_HitSet(1);
    }
}

/* The second attack: a foot hits. 0 = the right one, 1 = the left one */
void cPl02::l2attack_HitSet(s8 side)
{
    f32 range[2][8] = {
        {7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f},
        {7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f, 7.0f}
    };
    u8 footNo[2] = {PL_PARTS_FOOT_R, PL_PARTS_FOOT_L};
    ATK_CK_WORK work;
    VEC atkPos;
    s8 no = side % 2;

    copyVec(atkPos, getPartsPtr(footNo[no])->getWMat2()[3]);
    pl_AttackCk(&work, range[no][attackStep - 1], atkPos, atkPos, CPL_ATK_TYPE_L2, attackStep, 10);
}

/* If he wears PL_EQUIPFLG_SHINGEN and has little health left, LORD_SHINGEN helps him: every 120 frames his voice is
   heard and one of the burning rocks of his super combo falls from above (cEFF_EFM). */
void cPl02::plEquip_Shingen()
{
    if (rno1 == PL_RNO1_EVENT || rno1 == PL_RNO1_DIE || rno1 == PL_RNO1_FLY_DIE)
        return;
    if (check_EmPl() == 1)
        return;
    if (equipFlag & PL_EQUIPFLG_SHINGEN) {
        if (hp < HP_MORIBUND) {
            if (!shingenOn)
                shingenOn = 1;
        } else {
            shingenOn = 0;
            shingenTimer = 0;
        }
        if (shingenOn) {
            if (shingenTimer == 0) {
                VEC effPos;
                VEC effAng;

                copyVec(effPos, getWMat2()[3]);
                effPos[1] += 60.0f;
                copyVec(effAng, ang);
                effAng[0] = Adjust_theta(Rand_set_sp0_1() * (30.0f * PI / 180.0f) + 50.0f * PI / 180.0f);
                effAng[1] = Adjust_theta(effAng[1] + Rand_set_sp1_1() * (45.0f * PI / 180.0f));
                effect_sys.emi_set(EFF_COM_HINOTAMA, effPos, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                plSeReq3D(PL_SE_BANK_PL, SE_SHINGEN, effPos);
                u32 voiceNo = GameRnd() % 2 + VOICE_SHINGEN;
                Voice.playVoice(LORD_SHINGEN, voiceNo, cVoice::FLAG_WAIT, 100);
            }
            shingenTimer++;
            shingenTimer %= 120;
        }
    }
}

int cPl02::cPl02_Keyck_ryuha0_0()
{
    return (padBitTrg & get_RyuhaBatton(0)) != 0;
}

int cPl02::cPl02_Keyck_ryuha1_0()
{
    return (padBit & get_RyuhaBatton(1)) != 0;
}

int cPl02::cPl02_Keyck_ryuha2_0()
{
    return (padBit & get_RyuhaBatton(2)) != 0;
}

int cPl02::cPl02_Keyck_ryuha3_0()
{
    if (padBit & PL_PAD_BIT_ATTACK)
        return 1;
    return 0;
}

int cPl02::cPl02_Keyck_ryuha3_1()
{
    if (padBit & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

int cPl02::cPl02_Keyck_ryuha3_2()
{
    if (padBit & PL_PAD_BIT_JUMP)
        return 1;
    return 0;
}

int cPl02::cPl02_Keyck_ryuha3_3()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

int cPl02::cPl02_Keyck_ryuha4_0()
{
    return (padBitTrg & get_RyuhaBatton(4)) != 0;
}
