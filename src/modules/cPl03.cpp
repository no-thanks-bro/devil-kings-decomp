/* Nobunaga ("Devil King" in the English texts): sword in the right hand, gun in the left, and a cloak that attacks too. */
#include "cObj.h"
#include "cPl03.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cPlWep0307.h"
#include "cPlWep0312.h"
#include "cVoice.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"
#include "main.h"
#include "sub_draw.h"

/* The effects */
enum
{
    EFF_L2_ATTACK = 0x71,
    EFF_RYUHA1_WEP = 0x72,
    EFF_L_ATTACK = 0x73,
    EFF_BLADE = 0x74,
    EFF_RYUHA2_ATTACK = 0x76,
    EFF_RYUHA2 = 0x77,
    EFF_RYUHA3 = 0x78,
    EFF_RYUHA3_2 = 0x79,
    EFF_RYUHA1 = 0x7A,
    EFF_RYUHA4 = 0x7B,
    EFF_RYUHA4_2 = 0x7C,
    EFF_LAND = 0x82,
    EFF_CHAOS_END = 0x1E5,
    EFF_CHAOS_FULL = 0x1E7,
    EFF_CHAOS = 0x1E9,
    EFF_LAND_WATER = 0x210,
    EFF_L_ATTACK_WATER = 0x211,
    EFF_WEP2 = 0x24D,
    EFF_WEP4 = 0x24E,
    EFF_WEP4_2 = 0x24F,
    EFF_SP_WEP = 0x262,
    EFF_SP_16 = 0x265, /* this and the next three: named after the frame of the super combo */
    EFF_SP_16_2 = 0x266,
    EFF_SP_50 = 0x26E,
    EFF_SP_560 = 0x26F,
    EFF_RYUHA5 = 0x4C1,
    EFF_RYUHA5_JUMP = 0x4C2,
    EFF_H_ATTACK_WEP = 0x4C3,
    EFF_H_ATTACK = 0x4C4,
    EFF_H_ATTACK_LAND = 0x4C5,
    EFF_L2_DOUBLE = 0x4E0
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_L2_ATTACK = 0
};

enum
{
    EVENT_FILE_END = 0x770, /* the cutscene after a cleared stage; at EVENT_EFF_TIME his weapons lose their effects */
    EVENT_EFF_TIME = 780,
    DREIN_TIME = 1000
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 60, 0},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_BLOCK_TIME | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f,
     0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 2},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 6},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE, 1.3f, 0.3f * 0.1f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.13f,
     0.4f * 0.1f, 0.0f, 0.0f, 0, 10},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.13f,
     0.4f * 0.1f, 0.0f, 0.0f, 0, 10}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0},
    {6, 7}, /* CPL_ATK_TYPE_JUMP_L */
    {0},
    {0},
    {0},
    {1},                      /* CPL_ATK_TYPE_RYUHA2 */
    {3, 3, 3, 3, 3, 3, 3, 3}, /* CPL_ATK_TYPE_RYUHA3 */
    {2},                      /* CPL_ATK_TYPE_RYUHA4 */
    {4, 5}                    /* CPL_ATK_TYPE_RYUHA5 */
};

cPl03::cPl03()
{
}

cPl03::~cPl03()
{
}

void cPl03::CreateWeapon()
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
    get_pPlWep()[WEP_CLOAK] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL03_10, isEmPl));
    get_pPlWep()[WEP_CLOAK_GUARD] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL03_11, isEmPl));
    get_pPlWep()[WEP_CLOAK_STYLE] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL03_12, isEmPl));
    if (ryuhaNo[0] == 3) {
        for (u32 i = 0; i < CHAOS_MAX; i++) {
            plWep[i + WEP_CHAOS] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL03_CHAOS, isEmPl));
            plWep[i + WEP_CHAOS]->subKind = i;
            plWep[i + WEP_CHAOS]->Hide();
        }
    }
    if (ryuhaNo[1] == 3) {
        for (u32 i = 0; i < CHAOS_MAX; i++) {
            plWep[i + WEP_CHAOS] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL03_CHAOS, isEmPl));
            plWep[i + WEP_CHAOS]->subKind = i;
            plWep[i + WEP_CHAOS]->Hide();
        }
    }
}

/* Where his attacks differ from what commonInitialize() has set. Special attack 1 hits allies too, but without damage.
   For special attack 3 it is the other way round: it passes through enemies and hits the player and his allies
   (chaos_end_check). */
void cPl03::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 5;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_PL;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |=
            ATK_CK_WORK::ATK_FLAG_PASS_ENEMY | ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (!(emflg & EMFLG_ENEMY))
            attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        else
            attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
    }
    attackKind[CPL_ATK_TYPE_L][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][3] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][4] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][5] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][6] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_L2][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][3] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][4] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][5] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][6] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_L][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_JUMP_L][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_JUMP_L][2] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][3] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][4] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][5] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][6] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_KUSI;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][2] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][3] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][4] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][5] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][6] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA5][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA5][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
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
    ryuhaHitSe[2][0].no = 52;
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
    if ((emflg & EMFLG_ENEMY) && (plFlag & PLFLG_EVENT))
        plCk();
}

void cPl03::Release()
{
    commonRelease();
}

void cPl03::r0_init()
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

/* One light attack of a combo of eight; the first and the sixth also have an effect, another one in water. */
void cPl03::r1_lAttack()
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
            if (attackStep == 1 && motFramePassCheck(22.0f) == 1) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_L_ATTACK_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                                       0);
                else
                    effect_sys.emi_set(EFF_L_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
            if (attackStep == 6 && motFramePassCheck(25.0f) == 1) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_L_ATTACK_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                                       0);
                else
                    effect_sys.emi_set(EFF_L_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
        }
        break;
    }
}

void cPl03::r1_lAttackBack()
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

/* The frame in which each step of the second attack has its effect */
struct L2_EFF
{
    u32 motionNo; /* 0x0 */
    f32 frame; /* 0x4 */
};

/* The second attack: the gun in the left hand. PL_EQUIPFLG_L2_STRONG makes it stronger. */
void cPl03::r1_l2Attack()
{
    plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L2);
        setlAtkStep();
        motion.setMotion(motionPtr, MOT_L2_ATTACK + attackStep * 2, NULL, 0, sequencePtr,
                         MOT_L2_ATTACK + attackStep * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        attackStep++;
        rno2 = 1;
        plPadInputClear();
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (equipFlag & PL_EQUIPFLG_L2_STRONG)
            set_SpStatData_1(SP_STAT_ATK, 1000.0f);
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
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L2);
            L2_EFF l2Eff[8] = {
                {MOT_L2_ATTACK, 12.0f},
                {MOT_L2_ATTACK + 2, 4.0f},
                {MOT_L2_ATTACK + 4, 6.0f},
                {MOT_L2_ATTACK + 6, 4.0f},
                {MOT_L2_ATTACK + 8, 4.0f},
                {MOT_L2_ATTACK + 10, 3.0f},
                {MOT_L2_ATTACK + 12, 6.0f},
                {MOT_L2_ATTACK_8, 35.0f}
            };
            u32 motionNo = motion.motion[MOTION_HALF_0].motionNo;
            for (u16 i = 0; i < 8; i++) {
                if (motionNo == l2Eff[i].motionNo && motFramePassCheck(l2Eff[i].frame)) {
                    effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    plSeReq3D(PL_SE_BANK_PL, SE_L2_ATTACK, pos);
                }
            }
        }
        break;
    }
}

void cPl03::r1_l2AttackBack()
{
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, MOT_L2_ATTACK_BACK + (attackStep - 1) * 2, NULL, 0, sequencePtr,
                         MOT_L2_ATTACK_BACK + (attackStep - 1) * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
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

/* Three attacks in the air. One that hits lifts him up again. */
void cPl03::r1_lAttackJump()
{
    int motionNo[3] = {MOT_L_ATTACK_JUMP, MOT_L_ATTACK_JUMP_2, MOT_L_ATTACK_JUMP_3};

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, motionNo[attackStep], NULL, 0, sequencePtr, motionNo[attackStep], 0.0f, 0.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_L);
        attackStep++;
        rno2 = 1;
        if (attackStep > 2) {
            speedY = jumpSpeed / 1.5f;
            gravity = gravityDef / 1.2f;
            plStatus |= PL_STATUS_JUMP_U;
        } else {
            if (plStatusOld & PL_STATUS_JUMP_D) {
                speedY = 60.0f * 0.01f;
                plStatus |= PL_STATUS_JUMP_U;
            }
            gravity = gravityDef;
        }
        plSeReq3D(PL_SE_BANK_PL, PL_SE_L_ATTACK_JUMP, pos);
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (plStatusOld & PL_STATUS_ATK_HIT) {
            kakkuNum = 1;
            speedY = 40.0f * 0.01f;
            gravity = 15.0f * 0.01f;
            plStatus &= ~PL_STATUS_JUMP_D;
            plStatus |= PL_STATUS_JUMP_U;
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
            if (attackStep < 3) {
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
void cPl03::r1_hAttackJump()
{
    switch (rno2) {
    case 0: /* preparing: a little up once more */
        motion.setMotion(motionPtr, MOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, MOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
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
        effect_sys.emi_set(EFF_H_ATTACK_WEP, NULL, NULL, plWep[WEP_CLOAK]->getPartsPtr(5)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_H_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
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
        motion.setMotion(motionPtr, MOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, MOT_H_ATTACK_JUMP_LOOP, 0.0f, 0.0f,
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
        plWep[0]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_JUMP_H);
        break;
    case 4: /* landing */
        rno2++;
        motion.setMotion(motionPtr, MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, MOT_H_ATTACK_JUMP_LAND, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        timer = 0;
        effect_sys.emi_set(EFF_H_ATTACK_LAND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (floorFlag & FLOOR_WATER)
            effect_sys.emi_set(EFF_LAND_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        else
            effect_sys.emi_set(EFF_LAND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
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

/* A combo of up to eight attacks, fewer if light or second attacks came before it. The first one is with the gun;
   then the attack button adds one with the sword, the second attack button one with the gun. The AI always does all of
   them with the gun. */
void cPl03::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0: /* the combo goes on where the light or second attacks stopped */
        rowStep = attackStep;
        if (attackStep == 0)
            attackStep = 1;
        rowL2 = 1;
        rno2++;
        /* fall through */
    case 1: { /* the next attack */
        u8 motionNo;
        if (!rowL2) {
            motionNo = PL_MOT_L_ATTACK + rowStep * 2;
        } else {
            motionNo = MOT_L2_ATTACK + rowStep * 2;
            if (motionNo == MOT_L2_ATTACK_8 + 2) {
                motionNo = MOT_L2_ATTACK_8;
                rowStep = 7;
            }
        }
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        rno2++;
        nextAttack = 0;
    }
        /* fall through */
    case 2: /* the attack; a button asks for the next one */
        if (check_EmPl()) {
            nextAttack = 1;
            rowL2 = 1;
        } else {
            if (cPl03_Keyck_ryuha0_0() == 1) {
                nextAttack = 1;
                rowL2 = 0;
            }
            if (cPl03_Keyck_ryuha0_1() == 1) {
                nextAttack = 1;
                rowL2 = 1;
            }
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (rowStep == 7)
                    pl_to_normal();
                else
                    rno2++;
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        break;
    case 3: { /* the way back */
        u8 motionNo;
        if (!rowL2)
            motionNo = PL_MOT_L_ATTACK_BACK + rowStep * 2;
        else
            motionNo = MOT_L2_ATTACK_BACK + rowStep * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        rno2++;
    }
        /* fall through */
    case 4: /* the next attack was asked for = back to 1 */
        if (nextAttack == 1) {
            rowStep++;
            attackStep++;
            rno2 = 1;
            break;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
    /* the shot in each of the eight motions with the gun */
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_L2_ATTACK && motFramePassCheck(12.0f) == 1) {
        effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_RYUHA0, 0, pos);
    }
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_L2_ATTACK + 2 && motFramePassCheck(4.0f) == 1) {
        effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_RYUHA0, 0, pos);
    }
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_L2_ATTACK + 4 && motFramePassCheck(6.0f) == 1) {
        effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_RYUHA0, 0, pos);
    }
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_L2_ATTACK + 6 && motFramePassCheck(4.0f) == 1) {
        effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_RYUHA0, 0, pos);
    }
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_L2_ATTACK + 8 && motFramePassCheck(4.0f) == 1) {
        effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_RYUHA0, 0, pos);
    }
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_L2_ATTACK + 10 && motFramePassCheck(3.0f) == 1) {
        effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_RYUHA0, 0, pos);
    }
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_L2_ATTACK + 12 && motFramePassCheck(6.0f) == 1) {
        effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_RYUHA0, 0, pos);
    }
    if (motion.motion[MOTION_HALF_0].motionNo == MOT_L2_ATTACK_8 && motFramePassCheck(35.0f) == 1) {
        effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_RYUHA0, 0, pos);
    }
}

/* One wide attack with the long cloak (WEP_CLOAK_STYLE) that knocks the enemies away. */
void cPl03::r1_Attack_ryuha1()
{
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    cPlWep0312 *wep = dynamic_cast<cPlWep0312 *>(plWep[WEP_CLOAK_STYLE]);
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        plWep[WEP_CLOAK_STYLE]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_RYUHA1);
        if (motFramePassCheck(9.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(15.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA1_WEP, NULL, NULL, wep->getPartsPtr(5)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

/* Something comes out of the ground in front of him and impales all enemies in a wide range (ATK_KIND_KUSI, frames 75 to 77). */
void cPl03::r1_Attack_ryuha2()
{
    VEC ofs = {0.0f, 0.0f, 40.0f, 1.0f};

    setAttackType(CPL_ATK_TYPE_RYUHA2);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(75.0f) == 1) {
            VEC target;
            VEC effAng;
            MTX mat;

            sceVu0RotMatrixY(mat, unitMat, ang[1]);
            sceVu0ApplyMatrix(target, mat[0], ofs);
            target[0] = pos[0] + target[0];
            target[2] = pos[2] + target[2];
            target[1] = GetPosY(target, ATARI_GROUND);
            if (target[1] != POS_Y_NONE) {
                effAng[0] = 0.0f;
                effAng[1] = Muki_plus_y(target, pos, 0.0f, PI);
                effAng[2] = 0.0f;
                effect_sys.emi_set(EFF_RYUHA2_ATTACK, target, effAng, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq3D(PL_SE_BANK_RYUHA1, 1, pos);
            }
            plSeReq3D(PL_SE_BANK_RYUHA1, 20, pos);
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

/* Four objects start to fly around him (chaos_end_check). */
void cPl03::r1_Attack_ryuha3()
{
    u32 i = 0;

    dreinOn = DREIN_NONE;
    dreinTime = 0;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    plFlag |= PLFLG_ATK_UP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        ckPlFlagBits |= PL_CK_RYUHA3;
        chaosDieCounter = emDieCounter;
        plPadInputClear();
        atkUpLevel = 0;
        chaosOn = 0;
        chaosNum = 0;
        chaosState = CHAOS_GATHER;
        chaosWait = 1;
        chaosBit = 0;
        for (i = 0; i < CHAOS_MAX; i++) {
            plWep[WEP_CHAOS + i]->ownMotion = 0;
            plWep[WEP_CHAOS + i]->ownMotionTime = 0;
        }
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(10.0f) == 1)
            chaosOn = 1;
        if (motFramePassCheck(42.0f) == 1) {
            effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                               0);
            effect_sys.emi_set(EFF_RYUHA3_2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
        }
        break;
    }
}

/* Special attack 3, every frame. Each enemy he defeats fills one of the four objects and makes his attacks stronger.
   The first hit he takes ends it: each full one then hits the player and his allies near him, never the enemies; as the
   player he hits himself. Its button with R1, the super combo or a horse end it too, without these hits. */
void cPl03::chaos_end_check()
{
    u32 i;

    plFlag |= PLFLG_NO_RYUHA;
    plStatus |= PL_STATUS_NO_GUARD;
    if (chaosOn) {
        if (chaosEffTimer == 0)
            effect_sys.emi_set(EFF_CHAOS, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        chaosEffTimer++;
        chaosEffTimer %= 2;
    }
    if (chaosState == CHAOS_GATHER) {
        if (chaosBit != 0xF) {
            chaosNum = get_nowEmDieCounter() - chaosDieCounter;
            if (chaosNum >= CHAOS_MAX)
                chaosNum = CHAOS_MAX;
            atkUpLevel = chaosNum;
        }
        switch (chaosNum) {
        case 4:
            if (!(chaosBit & 0x8)) {
                plWep[WEP_CHAOS + 3]->ownMotion |= cPlWep0307::CHAOS_FULL;
                chaosBit |= 0x8;
                effect_sys.emi_set(EFF_CHAOS_FULL, NULL, NULL, plWep[WEP_CHAOS + 3]->getPartsPtr(0)->worldMat,
                                   plWep[WEP_CHAOS + 3], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_USERYUHA, 1, 0, plWep[WEP_CHAOS + 3]->pos);
            }
            /* fall through */
        case 3:
            if (!(chaosBit & 0x4)) {
                plWep[WEP_CHAOS + 2]->ownMotion |= cPlWep0307::CHAOS_FULL;
                chaosBit |= 0x4;
                effect_sys.emi_set(EFF_CHAOS_FULL, NULL, NULL, plWep[WEP_CHAOS + 2]->getPartsPtr(0)->worldMat,
                                   plWep[WEP_CHAOS + 2], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_USERYUHA, 1, 0, plWep[WEP_CHAOS + 3]->pos); /* a slip: the position of the fourth object */
            }
            /* fall through */
        case 2:
            if (!(chaosBit & 0x2)) {
                plWep[WEP_CHAOS + 1]->ownMotion |= cPlWep0307::CHAOS_FULL;
                chaosBit |= 0x2;
                effect_sys.emi_set(EFF_CHAOS_FULL, NULL, NULL, plWep[WEP_CHAOS + 1]->getPartsPtr(0)->worldMat,
                                   plWep[WEP_CHAOS + 1], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_USERYUHA, 1, 0, plWep[WEP_CHAOS + 1]->pos);
            }
            /* fall through */
        case 1:
            if (!(chaosBit & 0x1)) {
                plWep[WEP_CHAOS]->ownMotion |= cPlWep0307::CHAOS_FULL;
                chaosBit |= 0x1;
                effect_sys.emi_set(EFF_CHAOS_FULL, NULL, NULL, plWep[WEP_CHAOS]->getPartsPtr(0)->worldMat,
                                   plWep[WEP_CHAOS], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq2D(PL_SE_BANK_USERYUHA, 1, 0, plWep[WEP_CHAOS]->pos);
            }
            /* fall through */
        case 0:
            break;
        }
    }
    /* he was hit: the objects burst */
    if (nowDamage) {
        chaosWait = 0;
        chaosState = CHAOS_BURST;
        for (i = 0; i < CHAOS_MAX; i++)
            plWep[WEP_CHAOS + i]->ownMotion |= cPlWep0307::CHAOS_END;
        if (rno1 == PL_RNO1_WAIT) {
            chaosOn = 0;
            setRno12(PL_RNO1_WAIT, 0);
        }
    }
    for (i = 0; i < CHAOS_MAX; i++) {
        if (plWep[WEP_CHAOS + i]->ownMotion & cPlWep0307::CHAOS_HIT) {
            if (plWep[WEP_CHAOS + i]->ownMotion & cPlWep0307::CHAOS_FULL) {
                ATK_CK_WORK work;
                VEC center = {0.0f, 0.0f, 0.0f, 1.0f};
                VEC oldCenter;

                sceVu0ApplyMatrix(oldCenter, getPartsPtr(PL_PARTS_NECK)->get_oldLMat()[0], center);
                sceVu0ApplyMatrix(center, getPartsPtr(PL_PARTS_NECK)->getWMat2()[0], center);
                set_plAtkWork(&work, 20.0f, CPL_ATK_TYPE_RYUHA3, 1, 9);
                Attack_ck_no_enemy(center, work);
            }
            plWep[WEP_CHAOS + i]->ownMotion = cPlWep0307::CHAOS_DONE;
        }
    }
    /* all four have burst */
    if (plWep[WEP_CHAOS]->ownMotion == cPlWep0307::CHAOS_DONE
        && plWep[WEP_CHAOS + 1]->ownMotion == cPlWep0307::CHAOS_DONE
        && plWep[WEP_CHAOS + 2]->ownMotion == cPlWep0307::CHAOS_DONE
        && plWep[WEP_CHAOS + 3]->ownMotion == cPlWep0307::CHAOS_DONE) {
        plFlag &= ~PLFLG_ATK_UP;
        plFlag &= ~PLFLG_NO_RYUHA;
        plStatus &= ~PL_STATUS_NO_GUARD;
        ckPlFlagBits &= ~PL_CK_RYUHA3;
        chaosOn = 0;
        chaosNum = 0;
        chaosState = CHAOS_NONE;
        chaosWait = 0;
        for (i = 0; i < CHAOS_MAX; i++) {
            plWep[WEP_CHAOS + i]->ownMotion = 0;
            plWep[WEP_CHAOS + i]->ownMotionTime = 0;
        }
    }
    /* ended early by its button or the super combo, then by a horse */
    if ((motion.motion[MOTION_HALF_0].motionNo != MOT_RYUHA3 && cPl03_Keyck_ryuha3_0()) || ck_PlFlag(PL_CK_SP_COMBO) == 1) {
        plFlag &= ~PLFLG_ATK_UP;
        plFlag &= ~PLFLG_NO_RYUHA;
        plStatus &= ~PL_STATUS_NO_GUARD;
        ckPlFlagBits &= ~PL_CK_RYUHA3;
        chaosOn = 0;
        chaosNum = 0;
        chaosState = CHAOS_NONE;
        chaosWait = 0;
        for (i = 0; i < CHAOS_MAX; i++) {
            plWep[WEP_CHAOS + i]->ownMotion = 0;
            effect_sys.eff_del(EFF_CHAOS_FULL, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               plWep[WEP_CHAOS + i]->getPartsPtr(0)->worldMat, plWep[WEP_CHAOS + i], 0);
            effect_sys.eff_del(EFF_CHAOS_END, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               plWep[WEP_CHAOS + i]->getPartsPtr(0)->worldMat, plWep[WEP_CHAOS + i], 0);
            plWep[WEP_CHAOS + i]->ownMotion = 0;
        }
        if (rno1 == PL_RNO1_WAIT)
            setRno12(PL_RNO1_WAIT, 0);
    }
    if (plFlag & PLFLG_UMA) {
        plFlag &= ~PLFLG_ATK_UP;
        plFlag &= ~PLFLG_NO_RYUHA;
        plStatus &= ~PL_STATUS_NO_GUARD;
        ckPlFlagBits &= ~PL_CK_RYUHA3;
        chaosOn = 0;
        chaosNum = 0;
        chaosState = CHAOS_NONE;
        chaosWait = 0;
        for (i = 0; i < CHAOS_MAX; i++) {
            plWep[WEP_CHAOS + i]->ownMotion = 0;
            effect_sys.eff_del(EFF_CHAOS_FULL, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               plWep[WEP_CHAOS + i]->getPartsPtr(0)->worldMat, plWep[WEP_CHAOS + i], 0);
            effect_sys.eff_del(EFF_CHAOS_END, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               plWep[WEP_CHAOS + i]->getPartsPtr(0)->worldMat, plWep[WEP_CHAOS + i], 0);
            plWep[WEP_CHAOS + i]->ownMotion = 0;
        }
    }
}

/* The darkness around him starts; when its time is up this runs once more and ends it. What it does: drein_end_check.
   Its motions (170 to 172) are in none of his motion files: motion 0 is played instead. */
void cPl03::r1_Attack_ryuha4()
{
    u8 motionNo = 0;

    setAttackType(CPL_ATK_TYPE_RYUHA4);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA4;
    plFlag |= PLFLG_NO_REEL;
    switch (rno2) {
    case 0: /* it starts (1), or its time is up (2) */
        if (dreinStep >= 2) {
            plFlag &= ~PLFLG_NO_RYUHA;
            plStatus &= ~PL_STATUS_NO_GUARD;
            ckPlFlagBits &= ~PL_CK_RYUHA4;
            plFlag &= ~PLFLG_NO_REEL;
            motionNo = MOT_RYUHA4_END;
            rno2 = 2;
            dreinOn = DREIN_NONE;
            dreinStep = 0;
            dreinTime = 0;
        } else if (dreinStep == 0) {
            dreinTime = DREIN_TIME;
            motionNo = MOT_RYUHA4;
            dreinOn = DREIN_START;
            dreinStep = 1;
            rno2 = 1;
        }
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        /* fall through */
    case 1: /* the darkness is there from frame 78 on */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(78.0f) == 1) {
            dreinOn = DREIN_ON;
            effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_RYUHA4_2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
        }
        break;
    case 2: /* the end */
        plFlag &= ~PLFLG_NO_RYUHA;
        plStatus &= ~PL_STATUS_NO_GUARD;
        ckPlFlagBits &= ~PL_CK_RYUHA4;
        plFlag &= ~PLFLG_NO_REEL;
        attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
        attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
}

/* Special attack 4, every frame, for DREIN_TIME frames: his cloak hits the enemies near him again and again and no
   hit interrupts him, but it drains his health, and he cannot guard, jump, dodge, mount a horse or use special attacks.
   The super combo ends it too, as being on a horse would. */
void cPl03::drein_end_check()
{
    plFlag |= PLFLG_NO_RYUHA | PLFLG_NO_UMA;
    plStatus |= PL_STATUS_NO_GUARD;
    set_SpStatData_1(SP_STAT_NO_JUMP, 0.0f);
    set_SpStatData_1(SP_STAT_NO_KAIHI, 0.0f);
    set_SpStatData_1(SP_STAT_HP_SUB, 5.0f);
    set_SpStatData_1(SP_STAT_NO_GAUGE_ADD, 0.0f);
    if (dreinOn == DREIN_ON) {
        if (dreinEffTimer == 0)
            effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        dreinEffTimer++;
        dreinEffTimer %= 9;
    }
    /* his light attacks stay what they are; otherwise the cloak attacks */
    if (motion.motion[MOTION_HALF_0].seqFlag & PL_SEQ_ATK_R) {
        if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK
            || motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK + 2
            || motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK + 4
            || motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK + 6
            || motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK + 8
            || motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK + 10
            || motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK + 12
            || motion.motion[MOTION_HALF_0].motionNo == PL_MOT_L_ATTACK + 14) {
            setAttackType(CPL_ATK_TYPE_L);
            attackKind[CPL_ATK_TYPE_L][0] = ATK_CK_WORK::ATK_KIND_WEAK;
            attackKind[CPL_ATK_TYPE_L][1] = ATK_CK_WORK::ATK_KIND_WEAK;
            attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
            attackKind[CPL_ATK_TYPE_L][3] = ATK_CK_WORK::ATK_KIND_WEAK;
            attackKind[CPL_ATK_TYPE_L][4] = ATK_CK_WORK::ATK_KIND_WEAK;
            attackKind[CPL_ATK_TYPE_L][5] = ATK_CK_WORK::ATK_KIND_WEAK;
            attackKind[CPL_ATK_TYPE_L][6] = ATK_CK_WORK::ATK_KIND_WEAK;
            attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
        }
    } else if (motion.motion[MOTION_HALF_0].motionNo != MOT_RYUHA4 && rno1 != PL_RNO1_EVENT && rno1 != PL_RNO1_DIE
               && rno1 != PL_RNO1_FLY_DIE) {
        if (attackStep == 0)
            attackStep = 1;
        setAttackType(CPL_ATK_TYPE_RYUHA4);
        plWep[WEP_CLOAK_STYLE]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        plWep[WEP_CLOAK_STYLE]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_RYUHA4);
        attackFlag[CPL_ATK_TYPE_RYUHA4][0] |=
            ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_WEAK | ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][1] |=
            ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_WEAK | ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][2] |=
            ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_WEAK | ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][3] |=
            ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_WEAK | ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][4] |=
            ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_WEAK | ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][5] |=
            ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_WEAK | ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][6] |=
            ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_WEAK | ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][7] |=
            ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_WEAK | ATK_CK_WORK::ATK_FLAG_NO_COMBO;
    }
    if (ck_PlFlag(PL_CK_SP_COMBO) == 1 || (plFlag & PLFLG_UMA)) {
        plFlag &= ~PLFLG_NO_RYUHA;
        plFlag &= ~PLFLG_NO_UMA;
        plStatus &= ~PL_STATUS_NO_GUARD;
        ckPlFlagBits &= ~PL_CK_RYUHA4;
        plFlag &= ~PLFLG_NO_REEL;
        attackFlag[CPL_ATK_TYPE_RYUHA4][0] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][1] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][2] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][3] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][4] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][5] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][6] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][7] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
        dreinOn = DREIN_NONE;
        dreinTime = 0;
        dreinStep = 0;
    }
    /* the time is over: the end motion, as soon as what he does can be interrupted */
    if (--dreinTime == 0) {
        dreinTime = 1;
        if (ck_PlFlag(PL_CK_SP_COMBO) != 1
            && (rno1 <= PL_RNO1_GUARD_HAJIKI || rno1 == PL_RNO1_KAIHI || rno1 == PL_RNO1_L_ATTACK
                || rno1 == PL_RNO1_L_ATTACK_BACK)) {
            plFlag &= ~PLFLG_NO_RYUHA;
            plFlag &= ~PLFLG_NO_UMA;
            plStatus &= ~PL_STATUS_NO_GUARD;
            ckPlFlagBits &= ~PL_CK_RYUHA4;
            plFlag &= ~PLFLG_NO_REEL;
            attackFlag[CPL_ATK_TYPE_RYUHA4][0] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
            attackFlag[CPL_ATK_TYPE_RYUHA4][1] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
            attackFlag[CPL_ATK_TYPE_RYUHA4][2] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
            attackFlag[CPL_ATK_TYPE_RYUHA4][3] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
            attackFlag[CPL_ATK_TYPE_RYUHA4][4] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
            attackFlag[CPL_ATK_TYPE_RYUHA4][5] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
            attackFlag[CPL_ATK_TYPE_RYUHA4][6] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
            attackFlag[CPL_ATK_TYPE_RYUHA4][7] &= ~ATK_CK_WORK::ATK_FLAG_WEAK;
            dreinStep = 2;
            dreinOn = DREIN_NONE;
            dreinTime = 0;
            setRno12(PL_RNO1_RYUHA4, 0);
        }
    }
}

/* Two attacks; the second one knocks the enemies up into the air, then he jumps after them. */
void cPl03::r1_Attack_ryuha5()
{
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA5);
    switch (rno2) {
    case 0: /* the two attacks: frames 10 to 39, then 46 to 48 */
        motion.setMotion(motionPtr, MOT_RYUHA5, NULL, 0, sequencePtr, MOT_RYUHA5, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        effect_sys.emi_set(EFF_RYUHA5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        if (motFramePassCheck(44.0f) == 1)
            attackStep = 2;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA5);
        break;
    case 2: /* up after the enemies; it does not hit */
        plFlag |= PLFLG_AIR;
        plStatus |= PL_STATUS_JUMP_U;
        motion.setMotion(motionPtr, MOT_RYUHA5_JUMP, NULL, 0, sequencePtr, MOT_RYUHA5_JUMP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        copyVec(airMove, unitVec);
        timer = 1;
        speedY = 120.0f * 0.01f;
        gravity = 0.3f * 0.1f;
        effect_sys.emi_set(EFF_RYUHA5_JUMP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2++;
        /* fall through */
    case 3: /* at its end he falls */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plPadInputClear();
                gravity = gravityDef;
                setRno12(PL_RNO1_JUMP_D, 0);
            }
        }
        break;
    }
}

/* The super combo; it ends the special attacks 3 and 4. The enemies stand still at its start (to frame 110) and again
   after the last hit (460 to 563). */
void cPl03::r1_spCombo()
{
    VEC color = {0.2f, 0.2f, 0.2f, 0.0f}; /* not used */
    MTX mat;                              /* not used */
    MTX mat2;                             /* not used */

    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_SP_COMBO;
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_SP);
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        plPadInputClear();
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        plCameraReq(PL_CAMERA_SP_COMBO, 0);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        effect_sys.emi_set(EFF_COM_SP_COMBO_BODY_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_WEP, NULL, NULL, plWep[WEP_CLOAK_STYLE]->getPartsPtr(5)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        ckPlFlagBits &= ~PL_CK_RYUHA0;
        ckPlFlagBits &= ~PL_CK_RYUHA1;
        ckPlFlagBits &= ~PL_CK_RYUHA2;
        chaosOn = 0;
        chaosNum = 0;
        chaosState = CHAOS_NONE;
        chaosWait = 0;
        dreinOn = DREIN_NONE;
        dreinTime = 0;
        dreinStep = 0;
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        rno2++;
        break;
    case 1:
        ckPlFlagBits &= ~PL_CK_RYUHA3;
        ckPlFlagBits &= ~PL_CK_RYUHA4;
        setAttackType(CPL_ATK_TYPE_SP);
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_SP_COMBO;
                effect_sys.eff_del(EFF_COM_SP_COMBO_BODY_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
                effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
                effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
                resetEvtCam();
                plSpComboEndProc();
                pl_to_normal();
            }
        }
        if (motFramePassCheck(430.0f) == 1)
            plFlag |= PLFLG_COMBO_TIMER_STOP;
        if (motFramePassCheck(465.0f) == 1 || motFramePassCheck(120.0f) == 1)
            plFlag &= ~PLFLG_COMBO_TIMER_STOP;
        if (motFramePassCheck(16.0f) == 1) {
            effect_sys.emi_set(EFF_SP_16, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_SP_16_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (motFramePassCheck(50.0f) == 1)
            effect_sys.emi_set(EFF_SP_50, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                               0);
        if (motFramePassCheck(110.0f) == 1) {
            effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        }
        if (motFramePassCheck(560.0f) == 1)
            effect_sys.emi_set(EFF_SP_560, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                               0);
        if (motFramePassCheck(400.0f) == 1)
            attackStep = 2;
        if (motFramePassCheck(459.0f) == 1)
            Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
        if (motFramePassCheck(460.0f) == 1)
            Flg_on(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(563.0f) == 1)
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        plWep[WEP_CLOAK_STYLE]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        break;
    }
}

/* Chooses which weapon hits, by the attack. no: 0 = the right hand, 1 = the left one. */
void cPl03::setDefaultWepAttack(u8 no)
{
    switch (nowAttackType) {
    case CPL_ATK_TYPE_RYUHA1:
        plWep[WEP_CLOAK_STYLE]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_RYUHA2:
        plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_RYUHA3:
        plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_RYUHA4:
        plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_SP:
        plWep[WEP_CLOAK_STYLE]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_RYUHA0:
    default:
        if (no == 0)
            plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        if (no == 1)
            plWep[1]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    }
}

/* The effects of the weapons 2 and 4 and of the cloak; which of the three cloaks is shown; the special attacks that last. */
void cPl03::plCk()
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (!check_EmPl()) {
        if (rno1 == PL_RNO1_EVENT) {
            if (plEventFileCode == EVENT_FILE_END)
                eventTime++;
        } else {
            eventTime = 0;
        }
    }
    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (eventTime < EVENT_EFF_TIME) {
        if (wepEffTimer % 7 == 0 && wepKind == 2)
            effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
        if (wepEffTimer % 10 == 0 && wepKind == 4) {
            effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
            effect_sys.emi_set(EFF_WEP4_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
        }
    }
    wepEffTimer++;
    wepEffTimer %= 10;
    plWep[WEP_CLOAK]->Show();
    plWep[WEP_CLOAK_GUARD]->Hide();
    plWep[WEP_CLOAK_STYLE]->Hide();
    int motionNo = motion.motion[MOTION_HALF_0].motionNo;
    if (motionNo == PL_MOT_GUARD || motionNo == PL_MOT_KAIHI_M || motionNo == PL_MOT_KAIHI_B || motionNo == PL_MOT_KAIHI_R
        || motionNo == PL_MOT_KAIHI_L || motionNo == PL_MOT_GUARDING || motionNo == 9 || motionNo == PL_MOT_GUARD_HAJIKI) {
        plWep[WEP_CLOAK]->Hide();
        plWep[WEP_CLOAK_GUARD]->Show();
        plWep[WEP_CLOAK_STYLE]->Hide();
    }
    if (nowAttackType == CPL_ATK_TYPE_RYUHA1) {
        plWep[WEP_CLOAK]->Hide();
        plWep[WEP_CLOAK_GUARD]->Hide();
        plWep[WEP_CLOAK_STYLE]->Show();
    }
    if (nowAttackType == CPL_ATK_TYPE_SP) {
        plWep[WEP_CLOAK]->Hide();
        plWep[WEP_CLOAK_GUARD]->Hide();
        plWep[WEP_CLOAK_STYLE]->Show();
    }
    if (!check_EmPl()) {
        if (bladeEffTimer == 0) {
            int bladeGroup;
            if (rno1 == PL_RNO1_EVENT) {
                bladeGroup = 2;
                if (eventTime == EVENT_EFF_TIME) {
                    for (int i = 0; i < WEP_MAX; i++) {
                        if (plWep[i])
                            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, plWep[i], 0);
                    }
                }
            } else {
                bladeGroup = 0;
            }
            if (eventTime < EVENT_EFF_TIME) {
                if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_GUARD)
                    effect_sys.emi_set(EFF_BLADE, NULL, NULL, plWep[WEP_CLOAK_GUARD]->getPartsPtr(4)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, bladeGroup);
                else if (nowAttackType == CPL_ATK_TYPE_RYUHA1)
                    effect_sys.emi_set(EFF_BLADE, NULL, NULL, plWep[WEP_CLOAK_STYLE]->getPartsPtr(4)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, bladeGroup);
                else if (nowAttackType == CPL_ATK_TYPE_SP)
                    effect_sys.emi_set(EFF_BLADE, NULL, NULL, plWep[WEP_CLOAK_STYLE]->getPartsPtr(4)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, bladeGroup);
                else
                    effect_sys.emi_set(EFF_BLADE, NULL, NULL, plWep[WEP_CLOAK]->getPartsPtr(4)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, bladeGroup);
            }
        }
        bladeEffTimer++;
        bladeEffTimer %= 4;
    }
    if (ck_PlFlag(PL_CK_RYUHA3) == 1)
        chaos_end_check();
    if (ck_PlFlag(PL_CK_RYUHA4) == 1)
        drein_end_check();
    if (rno1 == PL_RNO1_EVENT && (ryuhaNo[0] == 3 || ryuhaNo[1] == 3)) {
        plWep[WEP_CHAOS]->Hide();
        plWep[WEP_CHAOS + 1]->Hide();
        plWep[WEP_CHAOS + 2]->Hide();
        plWep[WEP_CHAOS + 3]->Hide();
    }
}

/* The second attack with PL_EQUIPFLG_L2_STRONG: its effect in front of the weapon. */
void cPl03::seqFreeChk(u32 seq)
{
    if ((equipFlag & PL_EQUIPFLG_L2_STRONG) && rno1 == PL_RNO1_L2_ATTACK && (seq & PL_SEQ_ATK_L)) {
        VEC effPos;
        VEC ofs = {0.0f, 0.0f, 48.0f, 1.0f};

        sceVu0ApplyMatrix(effPos, plWep[1]->getPartsPtr(0)->getWMat2()[0], ofs);
        effPos[1] -= 5.0f;
        effect_sys.emi_set(EFF_L2_DOUBLE, effPos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
}

int cPl03::cPl03_Keyck_ryuha0_0()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK)
        return 1;
    return 0;
}

int cPl03::cPl03_Keyck_ryuha0_1()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

int cPl03::cPl03_Keyck_ryuha3_0()
{
    if ((padBitTrg & get_RyuhaBatton(3)) && (padBit & PL_PAD_BIT_R1))
        return 1;
    return 0;
}
