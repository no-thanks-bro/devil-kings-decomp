/* Ranmaru ("Hornet" in the English texts): fights with a bow, which shoots one, three or five arrows depending on the charge. */
#include "cObj.h"
#include "cPl07.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_SP_COMBO_LOOP = 111,
    MOT_SP_COMBO_END = 112,
    MOT_CHARGE = 130,
    MOT_CHARGE_LOOP = 131,
    MOT_CHARGE_SHOT = 132,
    MOT_CHARGE_AGAIN = 133,
    MOT_CHARGE_END = 134,
    MOT_RYUHA1 = 140,
    MOT_RYUHA1_END = 141,
    MOT_RYUHA1_NEXT = 142,
    MOT_RYUHA1_LOOP = 143,
    MOT_RYUHA1_LOOP_END = 144,
    MOT_RYUHA2 = 150,
    MOT_RYUHA2_END = 151,
    MOT_RYUHA3 = 160,
    MOT_RYUHA3_END = 161,
    MOT_RYUHA4_LOOP = 172,
    MOT_RYUHA4 = 173
};

/* The effects */
enum
{
    EFF_RYUHA1_FOOT_L = 0x67,
    EFF_RYUHA1_FOOT_R = 0x68,
    EFF_RYUHA1_WEP = 0x6A,
    EFF_RYUHA1_WEP_2 = 0x6C,
    EFF_RYUHA4 = 0x6D,
    EFF_RYUHA4_JUMP = 0x6E,
    EFF_RYUHA4_HAND_L = 0x6F,
    EFF_CHARGE_0 = 0x148,
    EFF_CHARGE_SHOT = 0x149,
    EFF_CHARGE = 0x14A,
    EFF_CHARGE_SHOT_2 = 0x14B,
    EFF_CHARGE_UP = 0x14D,
    EFF_RYUHA2_SHOT = 0x14E,
    EFF_GROUND_HIT_WATER = 0x152,
    EFF_RYUHA3_GROUND = 0x153,
    EFF_RYUHA3_SHOT = 0x154,
    EFF_RYUHA4_WRIST = 0x184,
    EFF_SP_COMBO_BODY = 0x185,
    EFF_SP_COMBO_HAND = 0x186,
    EFF_SP_COMBO_GROUND = 0x188,
    EFF_CHARGE_1 = 0x189,
    EFF_RYUHA1_SHOT = 0x230,
    EFF_SP_COMBO_HAND_L = 0x231,
    EFF_SP_COMBO_WEP = 0x232,
    EFF_GROUND_HIT = 0x238,
    EFF_L_ATTACK_8 = 0x239,
    EFF_WEP2 = 0x23A,
    EFF_WEP4 = 0x23B,
    EFF_H_ATTACK_JUMP = 0x2DD,
    EFF_L_ATTACK_7 = 0x2DE
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_RYUHA4 = 38,
    SE_CHARGE_LEVEL = 81,
    SE_CHARGE_SHOT = 82,
    SE_CHARGE_SHOT_2 = 83,
    SE_CHARGE = 84
};

/* cPl::ckPlFlagBits */
enum
{
    CK_CHARGE_SE = 0x1,     /* the sound of the drawn bow is playing */
    CK_WEP_EFF = 0x2,       /* the effect of the weapon in the battle */
    CK_WEP_EFF_EVENT = 0x4  /* the same in a cutscene */
};

enum
{
    HOMING_MAX = 10          /* how many targets setHomingData() can sort */
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_ZMOVE, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 12},
    {ATK_PARAM::ATK_PARAM_ZMOVE, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 1},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 11}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0},
    {0},
    {0},
    {0},
    {1, 2, 2}, /* CPL_ATK_TYPE_RYUHA1 */
    {0},
    {0, 4, 5}, /* CPL_ATK_TYPE_RYUHA3 */
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {3} /* CPL_ATK_TYPE_SP */
};

cPl07::cPl07()
{
}

cPl07::~cPl07()
{
}

void cPl07::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;

    get_CreateWepData(id0, id1, isEmPl);
    if (id0 != WEP_NONE) {
        get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, isEmPl));
        plWep[1]->zanzouOn = 1;
        plWep[1]->wepNo = 1;
        plWep[1]->subKind = 0;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[0] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
        plWep[0]->zanzouOn = 1;
        plWep[0]->wepNo = 1;
        plWep[0]->subKind = 0;
    }
    if (check_EmPl()) {
        get_pPlWep()[2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL07_ARROW, isEmPl));
        plWep[2]->zanzouOn = 0;
        plWep[2]->wepNo = 0;
        plWep[2]->subKind = 1;
    }
}

/* Where his attacks differ from what commonInitialize() has set. The special attacks 2 and 4 and the super combo hit
   allies too, but without damage. His size is fixed at 0.8, even where enemies are larger than the player. */
void cPl07::Initialize()
{
    field_0x23c = 0;
    cParts::scale[0] = 0.8f;
    cParts::scale[1] = 0.8f;
    cParts::scale[2] = 0.8f;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 1;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (emflg & EMFLG_ENEMY) {
            attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        } else {
            attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        }
    }
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA1][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA1][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA2][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA3][2] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    u32 step;
    for (step = 0; step < ATTACK_STEP_MAX; step++)
        attackKind[CPL_ATK_TYPE_JUMP_L][step] = ATK_CK_WORK::ATK_KIND_WEAK;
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
    for (step = 0; step < 8; step++) { /* a slip: the same two each time, step is not used */
        ryuhaHitSe[2][0].no = 54;
        ryuhaHitSe[2][1].no = 54;
    }
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
}

void cPl07::Release()
{
    commonRelease();
}

/* A hit that he takes, or the start of the super combo, cancels the arrow that he holds. When the second attack ends,
   the sound of the drawn bow ends. (A slip: special attack 0 sets CK_CHARGE_SE too, and it is cleared at once.) */
void cPl07::plCk()
{
    if ((nowDamage > 0 || rno1 == PL_RNO1_SP_PREPARE || rno1 == PL_RNO1_SP_COMBO) && !(plStatusOld & PL_STATUS_SP_COMBO)) {
        if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
            TobiCtrl.Tobi_Cancel(tobiNo);
            tobiNo = TOBI_NONE;
        }
    }
    if ((ckPlFlagBits & CK_CHARGE_SE) && rno1 != PL_RNO1_L2_ATTACK) {
        ckPlFlagBits &= ~CK_CHARGE_SE;
        plSeReq3D(PL_SE_BANK_PL, SE_CHARGE_SHOT_2, pos);
    }
}

/* The effect of the weapon is active as long as the player is shown; a cutscene has its own. */
void cPl07::seqFreeChk(u32)
{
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
        if (state & OBJ_SHOW) {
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
void cPl07::AttrWepEffSet(u32 flag)
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;
    int on;
    u32 no;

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
        no = EFF_WEP2;
        on = 1;
        break;
    case 4:
        no = EFF_WEP4;
        on = 1;
        break;
    }
    if (on) {
        effect_sys.emi_set(no, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], EFF_CORE_PRIORITY, kind, 0, group);
        ckPlFlagBits |= flag;
    }
}

void cPl07::AttrWepEffDel(u32 flag)
{
    u32 no;
    u32 kind;

    ckPlFlagBits &= ~flag;
    if (flag & CK_WEP_EFF_EVENT)
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    else
        kind = cEFF_SYSTEM::EFF_KIND_0;
    if (wepKind == 2)
        no = EFF_WEP2;
    else
        no = EFF_WEP4;
    effect_sys.eff_del(no, kind, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0);
}

void cPl07::r0_init()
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

/* Eight attacks with the bow; the last one also shoots (frames 27 to 31). */
void cPl07::r1_lAttack()
{
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK + attackStep * 2, NULL, 0, sequencePtr, PL_MOT_L_ATTACK + attackStep * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        attackStep++;
        plPadInputClear();
        rno2 = 1;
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
            } else if (attackStep >= 8) {
                if (motFramePassCheck(28.0f))
                    effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motion.motion[MOTION_HALF_0].frame >= 27.0f && motion.motion[MOTION_HALF_0].frame <= 31.0f) {
                    TOBI_ATTACK_DATA data;

                    data.mat = plWep[0]->getPartsPtr(0)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 8, 7);
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_L_ATTACK, this, PL_PARTS_ROOT);
                    if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Control(tobiNo, plWep[0]->getPartsPtr(0)->worldMat[0]);
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0, NULL);
                    }
                    tobiNo = TOBI_NONE;
                }
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
            if (seq & PL_SEQ_EFF) {
                if (attackStep == 7)
                    effect_sys.emi_set(EFF_L_ATTACK_7, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                else
                    effect_sys.emi_set(EFF_COM_WEP_PL07, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    }
}

void cPl07::r1_lAttackBack()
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

static inline s16 getTimer(cPl *pl) { return pl->timer; }

/* He draws the bow, holds it as long as the button is held, and shoots: one arrow at level 0, three at level 1, five
   that pierce the enemies at level 2. If the button is held again during the shot, he draws the bow again. This attack
   starts at level 1. */
void cPl07::r1_l2Attack()
{
    setAttackType(CPL_ATK_TYPE_L2);
    switch (rno2) {
    case 0: /* the first arrow */
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        chargeMotNo = MOT_CHARGE;
        /* fall through */
    case 1: /* drawing the bow */
        chargeTime = 60;
        chargeEnd = 0;
        rno2++;
        chargeLevel = 1;
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_ARROW, this, PL_PARTS_HAND_R);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        resetWepMove();
        motion.setMotion(motionPtr, chargeMotNo, NULL, 0, sequencePtr, chargeMotNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 2:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 3: /* charging up */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_CHARGE_LOOP, NULL, 0, sequencePtr, MOT_CHARGE_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        timer = 0;
        timer2 = 0;
        timer3 = 0;
        timer4 = 0;
        /* fall through */
    case 4: { /* until the button is let go */
        if (chargeEnd || cPl07_Keyck_ryuha0_0() != 1) {
            chargeEnd = 1;
            rno2++;
        } else {
            chargeTime++;
        }
        s16 levelTbl[CHARGE_LEVEL_MAX * 2] = {0, 0, 60, 1, 120, 2}; /* time, level */
        u8 level;
        for (u16 i = 0; i < CHARGE_LEVEL_MAX; i++) {
            u16 no = i * 2;
            if (chargeTime >= levelTbl[no])
                level = levelTbl[no + 1];
            else
                break;
        }
        if (chargeLevel != level) {
            chargeLevel = level;
            if (chargeLevel != 2)
                timer3 = 0;
            else
                timer4 = 1; /* fully charged: the arrow shows it, cTobiBase::Move() */
            effect_sys.emi_set(EFF_CHARGE_UP, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            plSeReq3D(PL_SE_BANK_PL, SE_CHARGE_LEVEL, pos);
        }
        if (!motStopTimer) {
            motion.moveMotion();
            if (timer < 10) {
                timer++;
                if (timer >= 10)
                    ckPlFlagBits |= CK_CHARGE_SE;
            } else if (chargeTime % 15 == 0) {
                plSeReq3D(PL_SE_BANK_PL, SE_CHARGE, pos);
            }
            if (getTimer(this) >= 10) {
                timer2 %= 2;
                if (timer2 == 0)
                    effect_sys.emi_set(EFF_CHARGE, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                timer2++;
                if (chargeLevel == 0) {
                    timer3 %= 5;
                    if (timer3 == 0)
                        effect_sys.emi_set(EFF_CHARGE_0, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    timer3++;
                } else {
                    timer3 %= 4;
                    if (timer3 == 0)
                        effect_sys.emi_set(EFF_CHARGE_1, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    timer3++;
                }
            }
        }
        break;
    }
    case 5: /* the shot */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_CHARGE_SHOT, NULL, 0, sequencePtr, MOT_CHARGE_SHOT, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plSeReq3D(PL_SE_BANK_PL, SE_CHARGE_SHOT, pos);
        ckPlFlagBits &= ~CK_CHARGE_SE;
        plSeReq3D(PL_SE_BANK_PL, SE_CHARGE_SHOT_2, pos);
        timer = 0;
        /* fall through */
    case 6: /* at its end: button held again = back to 1, else 7 */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (timer) {
                    rno2 = 1;
                    chargeMotNo = MOT_CHARGE_AGAIN;
                } else {
                    rno2++;
                }
                break;
            }
            if (cPl07_Keyck_ryuha0_1() == 1)
                timer = 1;
            if (motFramePassCheck(1.0f)) {
                TOBI_ATTACK_DATA data;

                attackStep = chargeLevel;
                if (attackStep <= 0)
                    attackStep = 1;
                if (chargeLevel >= 2) {
                    if (tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Cancel(tobiNo);
                        tobiNo = TOBI_NONE;
                    }
                    data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 2, 7);
                    for (u16 i = 0; i < 5; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_ARROW_CHARGE, this, PL_PARTS_HAND_R);
                        if (tobiNo >= 0) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                        }
                        tobiNo = TOBI_NONE;
                    }
                } else {
                    data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 7);
                    if (tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0, NULL);
                        tobiNo = TOBI_NONE;
                    }
                    if (chargeLevel > 0) {
                        for (u16 i = 1; i < 3; i++) {
                            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_ARROW, this, PL_PARTS_HAND_R);
                            if (tobiNo >= 0) {
                                TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                                TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                            }
                            tobiNo = TOBI_NONE;
                        }
                    }
                }
                effect_sys.emi_set(EFF_CHARGE_SHOT, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_CHARGE_SHOT_2, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                /* a slip: these effects have EFF_KIND_PL_ATTACK, so the two calls find nothing */
                effect_sys.eff_del(EFF_CHARGE_0, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0);
                effect_sys.eff_del(EFF_CHARGE, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0);
            }
        }
        break;
    case 7: /* the way back */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_CHARGE_END, NULL, 0, sequencePtr, MOT_CHARGE_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 8:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

void cPl07::r1_l2AttackBack()
{
    pl_to_normal();
}

/* An attack in the air; started on the way down, it lifts him a little. */
void cPl07::r1_lAttackJump()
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
            } else if (motFramePassCheck(8.0f)) {
                effect_sys.emi_set(EFF_COM_WEP_PL07, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (attackStep > 8)
                attackStep = 8;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
            if (motion.motion[MOTION_HALF_0].seqFlag & PL_SEQ_EFF)
                effect_sys.emi_set(EFF_COM_WEP_PL07, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (plFlag & PLFLG_GROUND)
                setRno12(PL_RNO1_JUMP_LAND, 0);
        }
        break;
    }
}

/* He stops in the air and comes down with a heavy attack. */
void cPl07::r1_hAttackJump()
{
    switch (rno2) {
    case 0: /* preparing: he stops in the air */
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        attackStep++;
        rno2 = 1;
        plPadInputClear();
        speedY = 0.0f;
        gravity = 0.0f;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* the attack: down to the ground */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        timer = 0;
        gravity = gravityDef * 3.0f;
        speedY = -(gravityDef * 10.0f);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP_2, pos);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP, pos);
        /* fall through */
    case 3: /* until the ground is reached */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
        timer %= 2;
        if (timer == 0)
            effect_sys.emi_set(EFF_H_ATTACK_JUMP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer++;
        copyVec(airMove, unitVec);
        airMove[2] = 2.5f;
        break;
    case 4: /* landing */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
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
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & PL_SEQ_EFF)
            effect_sys.emi_set(EFF_COM_LAND, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (seq & (PL_SEQ_CANCEL_NORM | PL_SEQ_CANCEL_ATK))
            resetAttackStep();
        checkPadChangeAction(&seq);
        break;
    }
    }
}

/* The same as r1_l2Attack, but from level 0 on. */
void cPl07::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0: /* the first arrow */
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        chargeMotNo = MOT_CHARGE;
        /* fall through */
    case 1: /* drawing the bow */
        chargeTime = 0;
        chargeEnd = 0;
        chargeLevel = 0;
        rno2++;
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_ARROW, this, PL_PARTS_HAND_R);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        resetWepMove();
        motion.setMotion(motionPtr, chargeMotNo, NULL, 0, sequencePtr, chargeMotNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 2:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 3: /* charging up */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_CHARGE_LOOP, NULL, 0, sequencePtr, MOT_CHARGE_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        timer = 0;
        timer2 = 0;
        timer3 = 0;
        timer4 = 0;
        /* fall through */
    case 4: { /* until the button is let go */
        if (chargeEnd || cPl07_Keyck_ryuha0_0() != 1) {
            chargeEnd = 1;
            rno2++;
        } else {
            chargeTime++;
        }
        s16 levelTbl[CHARGE_LEVEL_MAX * 2] = {0, 0, 60, 1, 120, 2}; /* time, level */
        u8 level;
        for (u16 i = 0; i < CHARGE_LEVEL_MAX; i++) {
            u16 no = i * 2;
            if (chargeTime >= levelTbl[no])
                level = levelTbl[no + 1];
            else
                break;
        }
        if (chargeLevel != level) {
            chargeLevel = level;
            if (chargeLevel != 2)
                timer3 = 0;
            else
                timer4 = 1; /* fully charged: the arrow shows it, cTobiBase::Move() */
            effect_sys.emi_set(EFF_CHARGE_UP, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
        }
        if (!motStopTimer) {
            motion.moveMotion();
            if (timer < 10) {
                timer++;
                if (timer >= 10)
                    ckPlFlagBits |= CK_CHARGE_SE;
            } else if (chargeTime % 15 == 0) {
                plSeReq3D(PL_SE_BANK_USERYUHA, 4, pos);
            }
            if (getTimer(this) >= 10) {
                timer2 %= 2;
                if (timer2 == 0)
                    effect_sys.emi_set(EFF_CHARGE, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                timer2++;
                if (chargeLevel == 0) {
                    timer3 %= 5;
                    if (timer3 == 0)
                        effect_sys.emi_set(EFF_CHARGE_0, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    timer3++;
                } else {
                    timer3 %= 4;
                    if (timer3 == 0)
                        effect_sys.emi_set(EFF_CHARGE_1, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    timer3++;
                }
            }
        }
        break;
    }
    case 5: /* the shot */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_CHARGE_SHOT, NULL, 0, sequencePtr, MOT_CHARGE_SHOT, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        ckPlFlagBits &= ~CK_CHARGE_SE;
        plSeReq3D(PL_SE_BANK_USERYUHA, 3, pos);
        timer = 0;
        /* fall through */
    case 6: /* at its end: button held again = back to 1, else 7 */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (timer) {
                    rno2 = 1;
                    chargeMotNo = MOT_CHARGE_AGAIN;
                } else {
                    rno2++;
                }
                break;
            }
            if (cPl07_Keyck_ryuha0_1() == 1)
                timer = 1;
            if (motFramePassCheck(1.0f)) {
                TOBI_ATTACK_DATA data;

                attackStep = chargeLevel + 1;
                if (chargeLevel >= 2) {
                    if (tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Cancel(tobiNo);
                        tobiNo = TOBI_NONE;
                    }
                    data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 3, 7);
                    for (u16 i = 0; i < 5; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_ARROW_CHARGE, this, PL_PARTS_HAND_R);
                        if (tobiNo >= 0) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                        }
                        tobiNo = TOBI_NONE;
                    }
                } else {
                    data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 7);
                    if (tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0, NULL);
                        tobiNo = TOBI_NONE;
                    }
                    if (chargeLevel > 0) {
                        for (u16 i = 1; i < 3; i++) {
                            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_ARROW, this, PL_PARTS_HAND_R);
                            if (tobiNo >= 0) {
                                TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                                TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                            }
                            tobiNo = TOBI_NONE;
                        }
                    }
                }
                effect_sys.emi_set(EFF_CHARGE_SHOT, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_CHARGE_SHOT_2, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                /* a slip: these effects have EFF_KIND_PL_ATTACK, so the two calls find nothing */
                effect_sys.eff_del(EFF_CHARGE_0, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0);
                effect_sys.eff_del(EFF_CHARGE, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0);
            }
        }
        break;
    case 7: /* the way back */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_CHARGE_END, NULL, 0, sequencePtr, MOT_CHARGE_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 8:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* The second attack button is still held: he goes on charging up. */
int cPl07::cPl07_Keyck_ryuha0_0()
{
    if (padBit & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

/* The second attack button is held during the shot: he draws the bow again. */
int cPl07::cPl07_Keyck_ryuha0_1()
{
    if (padBit & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

/* He hits the enemies in front of him and shoots. If the button is pressed again, four shots at once follow, up to
   three times, as long as the button is pressed each time. */
void cPl07::r1_Attack_ryuha1()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    switch (rno2) {
    case 0: /* the attack (frames 30 to 32) and the first shot (frame 36) */
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_RYUHA1, this, PL_PARTS_HAND_R);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        effect_sys.emi_set(EFF_RYUHA1_FOOT_L, NULL, NULL, getPartsPtr(PL_PARTS_FOOT_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA1_FOOT_R, NULL, NULL, getPartsPtr(PL_PARTS_FOOT_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
        timer2 = 0;
        /* fall through */
    case 1: /* at its end: button pressed (from frame 22 on) = 4, else 2 */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (timer2 != 0)
                    rno2 = 4;
                else
                    rno2++;
                break;
            }
            if (motion.motion[MOTION_HALF_0].frame >= 22.0f) {
                if (cPl07_Keyck_ryuha1_0() == 1)
                    timer2 = 1;
            }
            if (motFramePassCheck(12.0f))
                setDmCnt(25);
            if (motFramePassCheck(36.0f)) {
                TOBI_ATTACK_DATA data;

                data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 2, 7);
                if (tobiNo != TOBI_NONE) {
                    TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0xFF, NULL);
                    tobiNo = TOBI_NONE;
                }
                plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
            }
            if (motFramePassCheck(30.0f))
                attackStep = 2;
            if (motion.motion[MOTION_HALF_0].frame >= 30.0f && motion.motion[MOTION_HALF_0].frame < 33.0f) {
                ATK_CK_WORK work;
                VEC atkPos = {0.0f, 10.0f, 10.0f, 1.0f};
                VEC oldPos;

                sceVu0ApplyMatrix(oldPos, get_oldLMat()[0], atkPos);
                sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                pl_AttackCk(&work, 12.5f, atkPos, oldPos, CPL_ATK_TYPE_RYUHA1, 1, 9);
            }
            if (motFramePassCheck(20.0f)) {
                effect_sys.emi_set(EFF_RYUHA1_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_RYUHA1_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    case 2: /* the way back after one shot */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1_END, NULL, 0, sequencePtr, MOT_RYUHA1_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    case 4: /* preparing the four shots */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1_NEXT, NULL, 0, sequencePtr, MOT_RYUHA1_NEXT, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 6: /* the four shots */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1_LOOP, NULL, 0, sequencePtr, MOT_RYUHA1_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        timer = 3;
        timer2 = 0;
        /* fall through */
    case 7: /* at their end: button pressed = again, three times at most */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                timer--;
                if (timer > 0 && timer2)
                    timer2 = 0;
                else
                    rno2++;
                break;
            }
            if (cPl07_Keyck_ryuha1_0() == 1)
                timer2 = 1;
            if (motFramePassCheck(3.0f)) {
                TOBI_ATTACK_DATA data;

                data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 3, 7);
                for (u16 i = 0; i < 4; i++) {
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_RYUHA1, this, PL_PARTS_HAND_R);
                    if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i + (timer - 1) * 4, NULL);
                    }
                    tobiNo = TOBI_NONE;
                }
                effect_sys.emi_set(EFF_RYUHA1_SHOT, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
            }
        }
        break;
    case 8: /* the way back */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1_LOOP_END, NULL, 0, sequencePtr, MOT_RYUHA1_LOOP_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 9:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

int cPl07::cPl07_Keyck_ryuha1_0()
{
    return (padBitTrg & get_RyuhaBatton(1)) != 0;
}

/* An arrow; lightning strikes where it ends (cTobiBase::Pl07_lightning_move). */
void cPl07::r1_Attack_ryuha2()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0: /* the shot */
        plPadInputClear();
        rno2 = 1;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_LIGHTNING, this, PL_PARTS_HAND_R);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        effect_sys.emi_set(EFF_COM_LIGHTNING_PL07, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else if (motFramePassCheck(32.0f)) {
                TOBI_ATTACK_DATA data;

                data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 1, 7);
                if (tobiNo != TOBI_NONE) {
                    TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
                    tobiNo = TOBI_NONE;
                }
                effect_sys.emi_set(EFF_RYUHA2_SHOT, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    case 2: /* the way back */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA2_END, NULL, 0, sequencePtr, MOT_RYUHA2_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* The big arrow: while he draws it, his right hand hits (frames 6 to 44). At frame 138 four of them fly to the
   nearest enemies in front of him, and then he hits all around him (frames 142 to 146). */
void cPl07::r1_Attack_ryuha3()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    switch (rno2) {
    case 0: /* drawing the big arrow; the shot is at frame 138 */
        plPadInputClear();
        rno2 = 1;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        timer2 = 0;
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_BIGARROW, this, PL_PARTS_HAND_R);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else {
                if (motion.motion[MOTION_HALF_0].frame >= 6.0f && motion.motion[MOTION_HALF_0].frame < 45.0f) {
                    timer2 += 10;
                    if (timer2 > 100)
                        timer2 = 100;
                    ATK_CK_WORK work;
                    f32 rate = timer2 / 100.0f;
                    VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldPos;

                    sceVu0ApplyMatrix(oldPos, getPartsPtr(PL_PARTS_HAND_R)->get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getPartsPtr(PL_PARTS_HAND_R)->getWMat2()[0], atkPos);
                    pl_AttackCk(&work, rate * 10.0f, atkPos, oldPos, CPL_ATK_TYPE_RYUHA3, 1, 9);
                }
                if (motFramePassCheck(138.0f)) {
                    cEnemy *target[4];
                    VEC targetPos;
                    int num = setHomingData(target, &targetPos, 4);
                    TOBI_ATTACK_DATA data;

                    data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 2, 8);
                    if (tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Shot2(tobiNo, data, target[0], 0, &targetPos);
                        tobiNo = TOBI_NONE;
                    }
                    for (u16 i = 0; i < 3; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_BIGARROW, this, PL_PARTS_HAND_R);
                        if (tobiNo >= 0) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                            cEnemy *em = i + 1 < num ? target[i + 1] : NULL;
                            TobiCtrl.Tobi_Shot2(tobiNo, data, em, i + 1, &targetPos);
                        }
                        tobiNo = TOBI_NONE;
                    }
                    effect_sys.emi_set(EFF_RYUHA3_SHOT, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
                }
                if (motFramePassCheck(142.0f))
                    effect_sys.emi_set(EFF_RYUHA3_GROUND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motion.motion[MOTION_HALF_0].frame >= 142.0f && motion.motion[MOTION_HALF_0].frame <= 146.0f) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldPos;

                    sceVu0ApplyMatrix(oldPos, get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                    pl_AttackCk(&work, 20.0f, atkPos, oldPos, CPL_ATK_TYPE_RYUHA3, 1, 9);
                }
            }
            motFramePassCheck(50.0f); /* nothing happens at this frame */
        }
        break;
    case 2: /* the way back */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA3_END, NULL, 0, sequencePtr, MOT_RYUHA3_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* He jumps up and shoots from the air, five shots in a round, up to six rounds as long as the button is pressed in
   each of them; then he falls down. */
void cPl07::r1_Attack_ryuha4()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    switch (rno2) {
    case 0: /* preparing */
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 1: /* leaves the ground at frame 20 */
        if (!motStopTimer) {
            motion.moveMotion();
            if (motion.motion[MOTION_HALF_0].frame >= 20.0f) {
                rno2++;
                plFlag |= PLFLG_AIR;
                speedY = 0.6f * 3.0f;   /* GUESS: the two values are written as products */
                gravity = 5.0f * 0.01f;
                copyVec(airMove, unitVec);
                effect_sys.emi_set(EFF_RYUHA4_JUMP, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
            }
        }
        break;
    case 2: /* until the highest point is reached */
        if (!motStopTimer)
            motion.moveMotion();
        if (plStatusOld & PL_STATUS_JUMP_D)
            rno2++;
        break;
    case 3: /* the shots; he stays where he is in the air */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4_LOOP, NULL, 0, sequencePtr, MOT_RYUHA4_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        timer = 6;
        timer2 = 0;
        timer3 = 0;
        timer4 = 0;
        speedY = 0.0f;
        gravity = 0.0f;
        effect_sys.emi_set(EFF_RYUHA4_HAND_L, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA4_WRIST, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
        /* fall through */
    case 4: /* at the end of a round: button pressed = again, six rounds at most */
        setDmCnt(2);
        if (cPl07_Keyck_ryuha4_0() == 1)
            timer2++;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                timer--;
                if (timer <= 0 || timer2 <= 0) {
                    rno2++;
                } else {
                    timer2 = 0;
                    timer3 = 0;
                    effect_sys.emi_set(EFF_RYUHA4_HAND_L, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_RYUHA4_WRIST, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
                break;
            }
            if (motion.motion[MOTION_HALF_0].seqFlag & PL_SEQ_EFF) {
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL07_RYUHA4, this, PL_PARTS_HAND_R);
                if (tobiNo >= 0) {
                    TOBI_ATTACK_DATA data;

                    data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 20.0f, (CPL_ATK_TYPE)nowAttackType, 1, 7);
                    TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                    TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, timer3, NULL);
                }
                tobiNo = TOBI_NONE;
                timer3++;
                if (timer4 == 0) {
                    plSeReq3D(PL_SE_BANK_PL, SE_RYUHA4, pos);
                    timer4 = 1;
                }
                plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
            }
        }
        break;
    case 5: /* falling */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_JUMP_D, NULL, 0, sequencePtr, PL_MOT_JUMP_D, 0.0f, 10.0f, _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        speedY = 0.0f;
        gravity = gravityDef;
        /* fall through */
    case 6: /* until the ground is reached */
        if (plFlag & PLFLG_GROUND) {
            plPadInputClear();
            setRno12(PL_RNO1_JUMP_LAND, 0);
            r1_jumpLand();
        } else if (!motStopTimer) {
            motion.moveMotion();
        }
        break;
    }
}

int cPl07::cPl07_Keyck_ryuha4_0()
{
    return (padBitTrg & get_RyuhaBatton(4)) != 0;
}

/* The rain of arrows: one shot flies up, then arrows come down again and again while he waits (cTobiBase::Arrowrain_move). */
void cPl07::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_SP);
    switch (rno2) {
    case 0: /* the shot, at frame 155 */
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_ARROWRAIN, this, PL_PARTS_HAND_R);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        effect_sys.emi_set(EFF_SP_COMBO_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_GROUND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_HAND_L, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        setSpComboLight(1, 30);
        plCameraReq(PL_CAMERA_SP_COMBO, 0);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else if (motFramePassCheck(155.0f)) {
                TOBI_ATTACK_DATA data;

                data.mat = getPartsPtr(PL_PARTS_HAND_R)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 1, 8);
                if (tobiNo != TOBI_NONE) {
                    TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0, NULL);
                    tobiNo = TOBI_NONE;
                }
                for (u16 i = 1; i < 12; i++) {
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_ARROWRAIN, this, PL_PARTS_HAND_R);
                    if (tobiNo >= 0) {
                        TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                    }
                    tobiNo = TOBI_NONE;
                }
            }
        }
        break;
    case 2: /* the arrows come down */
        rno2++;
        motion.setMotion(motionPtr, MOT_SP_COMBO_LOOP, NULL, 0, sequencePtr, MOT_SP_COMBO_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        timer = 180;
        timer2 = 0;
        Flg_off(Sys.stopFlag, STOP_ENEMY);
        /* fall through */
    case 3: /* for 180 frames */
        if (!motStopTimer) {
            motion.moveMotion();
            timer--;
            if (timer <= 0) {
                rno2++;
            } else if (timer2 >= 0) {
                timer2++;
                if (timer2 == 80) {
                    timer2 = -1;
                    plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                }
            }
        }
        break;
    case 4: /* the way back */
        rno2++;
        motion.setMotion(motionPtr, MOT_SP_COMBO_END, NULL, 0, sequencePtr, MOT_SP_COMBO_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
                effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
                plSpComboEndProc();
                pl_to_normal();
                retSpComboLight(30);
            }
        }
        break;
    }
}

/* 1 = at least one of these flags is set. */
static inline bool isEmflg(cEnemy *em, u32 flag)
{
    return (em->emflg & flag) != 0;
}

/* Finds the enemies in front, the nearest first, and a position in front where the arrows without an enemy come down.
   Returns how many enemies it has found. */
int cPl07::setHomingData(cEnemy **list, MTX target, u16 num)
{
    u16 count = 0;
    f32 dist[HOMING_MAX];
    VEC start;
    VEC emPos;
    MTX mat;
    VEC top;
    VEC bottom;
    VEC hitPos;
    u32 hit;

    if (num > HOMING_MAX)
        num = HOMING_MAX;
    for (u16 i = 0; i < num; i++)
        list[i] = NULL;
    for (cEnemyHuman *em = EmCtrl.emArrayMoveBegin(); em; em = em->next) {
        if (isEmflg(em, EMFLG_DIE_EVENT))
            continue;
        if (isEmflg(em, EMFLG_FRIEND))
            continue;
        if (isEmflg(em, EMFLG_NO_TARGET))
            continue;
        if (isEmflg(em, EMFLG_NO_HIT | EMFLG_DIE_EVENT))
            continue;
        if (!Dest_ck(pos, ang[1], em->pos, PI / 4.0f))
            continue;
        if (!(em->emflgOld & EMFLG_MOVED))
            continue;
        copyVec(start, pos);
        copyVec(emPos, em->pos);
        f32 length = capVu0LengthAB(start, emPos);
        if (length > 250.0f)
            continue;
        for (u16 i = 0; i < num; i++) {
            if (list[i] == NULL || length <= dist[i]) {
                for (u16 j = num - 1; j > i; j--) {
                    list[j] = list[j - 1];
                    dist[j] = dist[j - 1];
                }
                if (count < num)
                    count++;
                list[i] = em;
                dist[i] = length;
                break;
            }
        }
    }
    start[0] = 0.0f;
    start[1] = 0.0f;
    start[2] = 100.0f;
    start[3] = 1.0f;
    sceVu0RotMatrixY(mat, unitMat, ang[1]);
    sceVu0ApplyMatrix(start, mat[0], start);
    capVu0AddVectorXYZ(start, pos, start);
    top = start;
    bottom = start;
    top[1] += 200.0f;
    bottom[1] -= FLOOR_DEPTH;
    u32 *poly = cAD.HitCheck(hit, top, bottom, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        start[1] = hitPos[1];
    } else {
        start[1] = start[1] - 20.0f;
    }
    copyVec(target[0], start);
    return count;
}
