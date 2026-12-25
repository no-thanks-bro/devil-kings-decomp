/* Mitsuhide ("Reaper" in the English texts): fights with two scythes; one of his special attacks drains the health of the enemy. */
#include "cObj.h"
#include "cPl10.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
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
    MOT_RYUHA1_LOOP = 141,
    MOT_RYUHA1_END = 142,
    MOT_RYUHA2 = 150,
    MOT_RYUHA2_END = 151,
    MOT_RYUHA2_2 = 152,
    MOT_RYUHA3 = 160,
    MOT_RYUHA3_2 = 161,
    MOT_RYUHA3_3 = 162,
    MOT_RYUHA3_4 = 163,
    MOT_RYUHA3_END = 164,
    MOT_RYUHA3_END_2 = 165,
    MOT_RYUHA3_END_3 = 166,
    MOT_RYUHA4 = 170,
    MOT_RYUHA5 = 180,
    MOT_RYUHA6 = 180
};

/* The effects */
enum
{
    EFF_RYUHA3 = 0x33B,
    EFF_RYUHA3_END = 0x33D,
    EFF_RYUHA5 = 0x3D8,
    EFF_RYUHA0 = 0x403,
    EFF_GROUND_HIT = 0x404,
    EFF_GROUND_HIT_WATER = 0x405,
    EFF_RYUHA1_BODY = 0x406,
    EFF_RYUHA1 = 0x407,
    EFF_RYUHA1_WEP = 0x408,
    EFF_RYUHA4 = 0x415,
    EFF_SP_BODY = 0x418,
    EFF_SP_BODY_START = 0x419,
    EFF_SP_WEP = 0x41A,
    EFF_SP_LIGHT = 0x41B,  /* a green light on him */
    EFF_SP_END = 0x41D,
    EFF_WEP2 = 0x488,
    EFF_WEP4 = 0x490,
    EFF_RYUHA1_WEP_2 = 0x491,
    EFF_RYUHA5_2 = 0x49E,
    EFF_RYUHA1_WEP_3 = 0x49F
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_RYUHA1_END = 66,
    SE_RYUHA1_END_2 = 67
};

enum
{
    WEP_ARMOR = 2,   /* plWep: the first piece of armour */
    RYUHA_ARMOR = 4, /* the special attack with the pieces of armour */
    SEQ_NO_WEP_EFF = 0x40000000
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 10},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 30},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 10}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0},
    {0},
    {0},
    {1},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {2, 3}
};

cPl10::cPl10()
{
}

cPl10::~cPl10()
{
}

void cPl10::CreateWeapon()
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
    for (u16 i = 0; i < RYUHA_USE_MAX; i++) {
        if (ryuhaNo[i] == RYUHA_ARMOR) {
            for (u16 j = 0; j < ARMOR_MAX; j++) {
                get_pPlWep()[j + WEP_ARMOR] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL10_ARMOR, isEmPl));
                plWep[j + WEP_ARMOR]->zanzouOn = 0;
                plWep[j + WEP_ARMOR]->wepNo = 0;
                plWep[j + WEP_ARMOR]->subKind = j;
            }
            break;
        }
    }
}

/* Where his attacks differ from what commonInitialize() has set. He is the only one whose attacks all hit his own side,
   though without damage. His size is fixed at 1.06, even where enemies are larger than the player. */
void cPl10::Initialize()
{
    cParts::scale[0] = 1.06f;
    cParts::scale[1] = 1.06f;
    cParts::scale[2] = 1.06f;
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    airSpeed = PL_AIR_SPEED;
    defaultWepNum = 2;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK | ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
        attackFlag[CPL_ATK_TYPE_RYUHA5][i] |= ATK_CK_WORK::ATK_FLAG_PIYO;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
    }
    attackFlag[CPL_ATK_TYPE_RYUHA1][1] |= ATK_CK_WORK::ATK_FLAG_NO_COMBO;
    for (u16 i = 0; i < CPL_ATK_TYPE_MAX; i++) {
        for (u16 j = 0; j < ATTACK_STEP_MAX; j++) {
            attackFlag[i][j] &= ~(ATK_CK_WORK::ATK_FLAG_PASS_ENEMY | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND);
            if (emflg & EMFLG_ENEMY)
                attackFlag[i][j] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            else
                attackFlag[i][j] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        }
    }
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_HIZA_TUKI;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_HIZA_TUKI;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_SUITORI;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP;
    attackKind[CPL_ATK_TYPE_RYUHA2][1] = ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_PUSH;
    attackKind[CPL_ATK_TYPE_RYUHA5][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_SIRI_MOTI;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_SP][2] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    u32 i;
    for (i = 0; i < ATTACK_STEP_MAX; i++)
        attackKind[CPL_ATK_TYPE_JUMP_L][i] = ATK_CK_WORK::ATK_KIND_WEAK;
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
    for (i = 0; i < ATTACK_STEP_MAX; i++) {
        ryuhaHitSe[0][i].no = 30;
        ryuhaHitSe[2][i].no = 30;
        ryuhaHitSe[3][i].no = 30;
    }
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
}

void cPl10::Release()
{
    commonRelease();
}

/* Outside of special attack 1 no health is drained any more. */
void cPl10::plCk()
{
    if (!(plStatusOld & PL_STATUS_RYUHA) || nowAttackType != CPL_ATK_TYPE_RYUHA1)
        sui_end_flag = 0;
}

/* The effect of the weapon is active as long as the player is shown; a cutscene has its own. */
void cPl10::seqFreeChk(u32 seq)
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (seq & PL_SEQ_EFF_2)
        plFootEffSet(CPL_JNT_TBL_FOOT_R, kind, group);
    if (seq & PL_SEQ_EFF_3)
        plFootEffSet(CPL_JNT_TBL_FOOT_L, kind, group);
    if (check_EmPl() && (emflg & EMFLG_DIE_EVENT)) {
        if (ckPlFlagBits & CK_WEP_EFF)
            AttrWepEffDel(CK_WEP_EFF);
    }
    if (!(emflg & EMFLG_DIE_EVENT)) {
        if (!(state & OBJ_SHOW)) {
            if (ckPlFlagBits & CK_WEP_EFF)
                AttrWepEffDel(CK_WEP_EFF);
        } else {
            if (!(ckPlFlagBits & CK_WEP_EFF))
                AttrWepEffSet(CK_WEP_EFF);
        }
    }
    if (rno1 == PL_RNO1_EVENT) {
        if (!(seq & SEQ_NO_WEP_EFF) && (state & OBJ_SHOW)) {
            if (!(ckPlFlagBits & CK_WEP_EFF_EVENT))
                AttrWepEffSet(CK_WEP_EFF_EVENT);
        } else {
            if (ckPlFlagBits & CK_WEP_EFF_EVENT)
                AttrWepEffDel(CK_WEP_EFF_EVENT);
        }
    } else {
        if (ckPlFlagBits & CK_WEP_EFF_EVENT)
            AttrWepEffDel(CK_WEP_EFF_EVENT);
    }
}

/* The effect of the weapons 2 and 4. flag: CK_WEP_EFF, or CK_WEP_EFF_EVENT in a cutscene. */
void cPl10::AttrWepEffSet(u32 flag)
{
    u32 effNo;
    cEFF_SYSTEM::EFF_KIND kind;
    u8 group;
    int on;

    if (flag & CK_WEP_EFF_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    on = 0;
    switch (wepKind) {
    case 2:
        effNo = EFF_WEP2;
        on = 1;
        break;
    case 4:
        effNo = EFF_WEP4;
        on = 1;
        break;
    }
    if (on) {
        effect_sys.emi_set(effNo, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], EFF_CORE_PRIORITY, kind, 0, group);
        effect_sys.emi_set(effNo, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], EFF_CORE_PRIORITY, kind, 0, group);
        ckPlFlagBits |= flag;
    }
}

void cPl10::AttrWepEffDel(u32 flag)
{
    u32 effNo;
    int kind;

    ckPlFlagBits &= ~flag;
    if (flag & CK_WEP_EFF_EVENT)
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    else
        kind = cEFF_SYSTEM::EFF_KIND_0;
    if (wepKind == 2)
        effNo = EFF_WEP2;
    else
        effNo = EFF_WEP4;
    effect_sys.eff_del(effNo, kind, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0);
    effect_sys.eff_del(effNo, kind, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0);
}

void cPl10::r0_init()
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

/* Eight attacks; the last one hits the ground. */
void cPl10::r1_lAttack()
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
            if (attackStep >= 8 && motFramePassCheck(23.0f) == 1) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                else
                    effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        }
        break;
    }
}

void cPl10::r1_lAttackBack()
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

/* An attack in the air; started on the way down, it lifts him a little. */
void cPl10::r1_lAttackJump()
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

/* The heavy attack in the air; it hits only when he lands. */
void cPl10::r1_hAttackJump()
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
    case 2: /* down to the ground */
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
    case 4: /* the attack: landing */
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

/* Two attacks that bring the enemies to their knees, first with the right scythe, then with the left one. */
void cPl10::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            if (motFramePassCheck(15.0f))
                effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(26.0f))
                attackStep = 2;
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* An attack with the left scythe; if it hits, he drains the health of the enemy and gets some every frame. */
void cPl10::r1_Attack_ryuha1()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    set_SpStatData_1(SP_STAT_NO_DEFENCE, 0.0f);
    switch (rno2) {
    case 0: /* the attack */
        rno2++;
        attackStep = 1;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        sui_end_flag = 1;
        ckPlFlagBits &= ~CK_DRAIN_HIT;
        timer = 0;
        timer2 = 0;
        timer3 = 0;
        /* fall through */
    case 1: /* it has hit = 2; at its end = 4 */
        plStatus |= PL_STATUS_ATTACK;
        if ((plStatusOld & PL_STATUS_ATK_HIT) && (ckPlFlagBits & CK_DRAIN_HIT)) {
            timer3 = 1;
            rno2++;
        } else if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2 = 4;
            if (motFramePassCheck(38.0f))
                effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    case 2: /* draining the health */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA1_LOOP, NULL, 0, sequencePtr, MOT_RYUHA1_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        timer = 3;
        /* fall through */
    case 3: /* for three rounds of the motion */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                timer--;
                if (timer <= 0) {
                    sui_end_flag = 0;
                    rno2++;
                }
            } else {
                hpAdd(50);
            }
            if (motFramePassCheck(10.0f) || motFramePassCheck(70.0f)) {
                effect_sys.emi_set(EFF_RYUHA1_BODY, NULL, NULL, getPartsPtr(PL_PARTS_TORSO)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
            }
            if (motFramePassCheck(40.0f) || motFramePassCheck(100.0f))
                effect_sys.emi_set(EFF_RYUHA1_WEP_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(50.0f) || motFramePassCheck(110.0f))
                effect_sys.emi_set(EFF_RYUHA1_WEP_3, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            drain_eff_set();
        }
        break;
    case 4: /* the way back */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA1_END, NULL, 0, sequencePtr, MOT_RYUHA1_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            if (motFramePassCheck(9.0f) && timer3) {
                int se[] = {PL_SE_BANK_PL, SE_RYUHA1_END, PL_SE_BANK_PL, SE_RYUHA1_END_2, PL_SE_BANK_USERYUHA, 11}; /* bank, number */
                u16 no = GameRnd() % 3 * 2;

                plSeReq3D(se[no], se[no + 1], pos);
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* While he drains health: an effect every fourth frame. */
void cPl10::drain_eff_set()
{
    timer2 %= 4;
    if (!timer2)
        effect_sys.emi_set(EFF_RYUHA1_WEP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    timer2++;
}

/* He attacks with the right scythe and sends five shots out of it, one per frame; if the second attack button is pressed
   again, the same follows with the left one. */
void cPl10::r1_Attack_ryuha2()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0: /* the attack with the right scythe; its shots in the frames 33 to 37 */
        rno2++;
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        timer = 0;
        /* fall through */
    case 1: /* at its end: button pressed = 2, else 4 */
        plStatus |= PL_STATUS_ATTACK;
        if (!timer) {
            if (cPl10_Keyck_ryuha2_0() == 1)
                timer = 1;
        }
        if (!get_motStopTimer()) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (timer)
                    rno2++;
                else
                    rno2 = 4;
            }
            f32 frame = motion.getFrame(MOTION_HALF_0);
            if (frame >= 33.0f && frame <= 37.0f) {
                TOBI_ATTACK_DATA data;

                data.mat = plWep[0]->getPartsPtr(0)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)get_nowAttackType(), 2, 7);
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_SENBON, this, PL_PARTS_ROOT);
                if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                    TobiCtrl.Tobi_Control(tobiNo, plWep[0]->getPartsPtr(0)->worldMat[0]);
                    TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0, NULL);
                }
                tobiNo = TOBI_NONE;
            }
        }
        break;
    case 2: /* the attack with the left scythe, its shots in the frames 27 to 31, and the way back */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA2_2, NULL, 0, sequencePtr, MOT_RYUHA2_2, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 3:
        plStatus |= PL_STATUS_ATTACK;
        if (!get_motStopTimer()) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            f32 frame = motion.getFrame(MOTION_HALF_0);
            if (frame >= 27.0f && frame <= 31.0f) {
                TOBI_ATTACK_DATA data;

                data.mat = plWep[1]->getPartsPtr(0)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)get_nowAttackType(), 2, 7);
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_SENBON, this, PL_PARTS_ROOT);
                if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                    TobiCtrl.Tobi_Control(tobiNo, plWep[1]->getPartsPtr(0)->worldMat[0]);
                    TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 1, NULL);
                }
                tobiNo = TOBI_NONE;
            }
        }
        break;
    case 4: /* the way back after the right scythe alone */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA2_END, NULL, 0, sequencePtr, MOT_RYUHA2_END, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (!get_motStopTimer()) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* The attack with the left scythe follows. It asks for the button of the second attack, not for that of the special attack. */
int cPl10::cPl10_Keyck_ryuha2_0()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

/* Many quick attacks: the next motion follows as long as the button is pressed at least twice in each; the last two repeat. */
void cPl10::r1_Attack_ryuha3()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    switch (rno2) {
    case 0:
        rno2++;
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        timer3 = 0;
        /* fall through */
    case 1: { /* the next attacks */
        rno2++;
        timer2 = 0;
        u32 motionNo = MOT_RYUHA3 + timer3;
        f32 blend = 10.0f;
        if (timer3)
            blend = 0.0f;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, blend,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
    }
        /* fall through */
    case 2: /* the attacks; button pressed twice = back to 1 */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (cPl10_Keyck_ryuha3_0() == 1)
                timer2++;
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                if (timer2 >= 2) {
                    rno2 = 1;
                    timer3++;
                    if (timer3 >= 4)
                        timer3 -= 2;
                } else {
                    rno2++;
                }
            }
            hyaku_eff_set();
        }
        break;
    case 3: { /* the way back, a motion for each part of the combo */
        u32 motionNo;

        rno2++;
        switch (timer3) {
        case 0:
            motionNo = MOT_RYUHA3_END;
            break;
        case 2:
            motionNo = MOT_RYUHA3_END_3;
            break;
        case 1:
        case 3:
            motionNo = MOT_RYUHA3_END_2;
            break;
        }
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 4:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            hyaku_eff_set();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

int cPl10::cPl10_Keyck_ryuha3_0()
{
    return (padBitTrg & get_RyuhaBatton(3)) != 0;
}

/* The effects of special attack 3: which one at which frame of which motion. */
void cPl10::hyaku_eff_set()
{
    struct HYAKU_EFF
    {
        int motionNo; /* -1 = the end */
        f32 frame;
        u32 effNo;
        s16 partsNo;  /* -1 = at the player's position */
    };
    HYAKU_EFF tbl[] = {
        {MOT_RYUHA3, 62.0f, EFF_RYUHA3, PL_PARTS_HAND_L},
        {MOT_RYUHA3, 127.0f, EFF_RYUHA3, PL_PARTS_HAND_R},
        {MOT_RYUHA3_2, 47.0f, EFF_RYUHA3, PL_PARTS_HAND_R},
        {MOT_RYUHA3_3, 37.0f, EFF_RYUHA3, PL_PARTS_HAND_R},
        {MOT_RYUHA3_4, 17.0f, EFF_RYUHA3, PL_PARTS_HAND_L},
        {MOT_RYUHA3_4, 42.0f, EFF_RYUHA3, PL_PARTS_HAND_R},
        {MOT_RYUHA3_END, 43.0f, EFF_RYUHA3_END, PL_PARTS_HAND_R},
        {MOT_RYUHA3_END_2, 47.0f, EFF_RYUHA3_END, PL_PARTS_HAND_R},
        {MOT_RYUHA3_END_3, 42.0f, EFF_RYUHA3_END, PL_PARTS_HAND_R},
        {-1, 0.0f, 0, 0}
    };
    int motionNo = motion.motion[MOTION_HALF_0].motionNo;

    for (u16 i = 0; tbl[i].motionNo >= 0; i++) {
        if (motionNo == tbl[i].motionNo && motFramePassCheck(tbl[i].frame)) {
            u32 effNo = tbl[i].effNo;
            int partsNo = tbl[i].partsNo;

            if (partsNo >= 0)
                effect_sys.emi_set(effNo, NULL, NULL, getPartsPtr(partsNo)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            else
                effect_sys.emi_set(effNo, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            break;
        }
    }
}

/* Five pieces of armour protect him until hits have broken them (cPlWep1005). */
void cPl10::r1_Attack_ryuha4()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    setDmCnt(2);
    switch (rno2) {
    case 0:
        rno2 = 1;
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        plFlag &= ~PLFLG_ARMOR;
        armorNum = 0;
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 1:
        rno2++;
        /* fall through */
    case 2:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else if (motFramePassCheck(2.0f)) {
                armorNum = ARMOR_MAX;
                plFlag |= PLFLG_ARMOR;
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* For a while the units of both sides panic (cEmGroupInfo::setKyoukouMituhide). */
void cPl10::r1_Attack_ryuha5()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA5);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_RYUHA5, NULL, 0, sequencePtr, MOT_RYUHA5, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        ckPlFlagBits |= CK_RYUHA5;
        effect_sys.emi_set(EFF_RYUHA5, NULL, NULL, getPartsPtr(PL_PARTS_TORSO)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            if (motFramePassCheck(26.0f))
                pEmGroupInfo->setKyoukouMituhide();
            if (motFramePassCheck(25.0f))
                effect_sys.emi_set(EFF_RYUHA5_2, NULL, NULL, getPartsPtr(PL_PARTS_HEAD)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Not finished: rno2 stays 1, and there is no case for it. */
void cPl10::r1_Attack_ryuha6()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA6);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_RYUHA6, NULL, 0, sequencePtr, MOT_RYUHA6, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 2: /* only reached from case 0 */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
}

/* An attack all around (frames 85 to 90), then a long combo (attackStep 2); its last attacks, from frame 660 on,
   knock the enemies away (attackStep 3). */
void cPl10::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_SP);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        retSpComboLight(1);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        timer = 0;
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
                effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
                retSpComboLight(30);
                pl_to_normal();
                plSpComboEndProc();
            }
            if (motFramePassCheck(85.0f) == 1)
                Flg_off(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(260.0f))
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            if (frame >= 85.0f && frame <= 90.0f) {
                ATK_CK_WORK work;
                VEC atkPos = {0.0f, 20.0f, 0.0f, 1.0f};

                sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                pl_AttackCk(&work, 50.0f, atkPos, atkPos, CPL_ATK_TYPE_SP, 1, 10);
            }
            if (motFramePassCheck(171.0f))
                attackStep = 2;
            if (motFramePassCheck(660.0f))
                attackStep = 3;
            if (motFramePassCheck(280.0f)) {
                effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
            }
            if (motFramePassCheck(90.0f))
                effect_sys.emi_set(EFF_SP_LIGHT, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(700.0f))
                effect_sys.eff_del(EFF_SP_LIGHT, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
            if (motFramePassCheck(89.0f))
                effect_sys.emi_set(EFF_SP_BODY_START, NULL, NULL, getPartsPtr(PL_PARTS_HEAD)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (frame >= 90.0f && frame <= 700.0f) {
                timer %= 6;
                if (!timer)
                    effect_sys.emi_set(EFF_SP_BODY, NULL, NULL, getPartsPtr(PL_PARTS_TORSO)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                timer++;
            }
            if (motFramePassCheck(0.0f)) {
                effect_sys.emi_set(EFF_SP_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_SP_WEP, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motFramePassCheck(936.0f))
                effect_sys.emi_set(EFF_SP_END, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(90.0f))
                setSpComboLight(1, 30);
            if (motFramePassCheck(696.0f) == 1)
                Flg_on(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(936.0f) == 1)
                Flg_off(Sys.stopFlag, STOP_ENEMY);
        }
        break;
    }
}

/* No new armour as long as a piece of the old one is left. */
int cPl10::plRyuhaOkCk(u8 no)
{
    if (no == RYUHA_ARMOR) {
        if (armorNum)
            return 0;
    }
    return 1;
}
