/* Shimadsu ("Zaan" in the English texts): fights with a great sword and shoots a beam in one of his special attacks. */
#include "cObj.h"
#include "cPl12.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cRoom.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"
#include "main.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_RYUHA0 = 130,
    MOT_RYUHA1 = 140,
    MOT_RYUHA2 = 150,
    MOT_RYUHA3 = 160,
    MOT_RYUHA4 = 170,
    MOT_RYUHA4_TAME = 171, /* charging up, as long as the button is held */
    MOT_RYUHA4_TAME_END = 172,
    MOT_RYUHA4_SHOT = 173,
    MOT_RYUHA4_END = 174
};

/* The effects */
enum
{
    EFF_GROUND_HIT_SMALL = 0x2E0, /* only the dust of EFF_GROUND_HIT, without the flash */
    EFF_GROUND_HIT = 0x2E1,
    EFF_GROUND_HIT_WATER = 0x2E2,
    EFF_RYUHA0_WEP = 0x2E5,
    EFF_RYUHA0_WEP_2 = 0x2E6,
    EFF_RYUHA0 = 0x2E7,
    EFF_RYUHA1 = 0x2E8,
    EFF_RYUHA1_ATTACK = 0x2E9,
    EFF_RYUHA2 = 0x2EB,
    EFF_RYUHA3_GROUND = 0x2EC,
    EFF_RYUHA3 = 0x2ED,
    EFF_RYUHA3_WATER = 0x2EE,
    EFF_RYUHA3_SNOW = 0x2EF,
    EFF_HADOU = 0x330,
    EFF_HADOU_TAME = 0x331,
    EFF_HADOU_TAME_LOOP = 0x332,
    EFF_HADOU_SHOT_START = 0x333,
    EFF_HADOU_SHOT = 0x334,
    EFF_HADOU_SHOT_2 = 0x335,
    EFF_SP_START = 0x337,
    EFF_SP_START_2 = 0x338,
    EFF_SP_END = 0x339,
    EFF_WEP4 = 0x482,
    EFF_WEP2 = 0x486
};

enum
{
    TAME_LEVEL_MAX = 2,
    SCR_NO_SNOW = 1 /* cRoom::scrNo: snow everywhere */
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 10.0f, 0.0f, 0, 4}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0},
    {0},
    {0},
    {0},
    {1}
};

cPl12::cPl12()
{
}

cPl12::~cPl12()
{
}

void cPl12::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;

    get_CreateWepData(id0, id1, isEmPl);
    if (id0 != WEP_NONE) {
        get_pPlWep()[0] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, isEmPl));
        plWep[0]->zanzouOn = 1;
        plWep[0]->subKind = 0;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
        plWep[1]->zanzouOn = 1;
        plWep[1]->subKind = 0;
    }
    get_pPlWep()[2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL12_JAR, isEmPl));
    plWep[2]->zanzouOn = 0;
    plWep[2]->wepNo = 0;
    plWep[2]->subKind = 1;
}

/* The light goes back to normal when special attack 0 has ended or was interrupted. */
void cPl12::plCk()
{
    if (ck_PlFlag(PL_CK_RYUHA0) == 1) {
        if (!(plStatusOld & PL_STATUS_RYUHA) || nowAttackType != CPL_ATK_TYPE_RYUHA0) {
            ckPlFlagBits &= ~PL_CK_RYUHA0;
            if (!(plStatusOld & PL_STATUS_SP_COMBO))
                retSpComboLight(1);
        }
    }
    zanzouKindSub = 0;
    zanzouKind = 0;
}

/* The effect of the weapon is active as long as the player is shown; a cutscene has its own. */
void cPl12::seqFreeChk(u32 seq)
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
void cPl12::AttrWepEffSet(u32 flag)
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
        ckPlFlagBits |= flag;
    }
}

/* Removes it. Called only when the flag is set, so wepKind is one of the two. */
void cPl12::AttrWepEffDel(u32 flag)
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
}

/* Where his attacks differ from what commonInitialize() has set. The special attacks 2, 3 and 4 hit allies too, but
   without damage. */
void cPl12::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    airSpeed = PL_AIR_SPEED;
    defaultWepNum = 1;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (emflg & EMFLG_ENEMY) {
            attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        } else {
            attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        }
    }
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_DOWN;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_RENDA;
    attackKind[CPL_ATK_TYPE_RYUHA1][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI_2;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA4][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA4][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    u32 i;
    for (i = 0; i < ATTACK_STEP_MAX; i++) {
        attackKind[CPL_ATK_TYPE_JUMP_H][i] = ATK_CK_WORK::ATK_KIND_WEAK;
        attackKind[CPL_ATK_TYPE_JUMP_L][i] = ATK_CK_WORK::ATK_KIND_WEAK;
    }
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
        ryuhaHitSe[0][i].no = 26;
        ryuhaHitSe[1][i].no = 26;
    }
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
}

void cPl12::Release()
{
    commonRelease();
}

void cPl12::r0_init()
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

/* Eight attacks. For the player, the first one has to hit before another action can follow (timer). */
void cPl12::r1_lAttack()
{
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK + attackStep * 2, NULL, 0, sequencePtr,
                         PL_MOT_L_ATTACK + attackStep * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        setlAtkStep();
        attackStep++;
        plStatusOld &= ~PL_STATUS_ATK_HIT;
        plPadInputClear();
        if (check_EmPl() || attackStep >= 2)
            timer = 1;
        else
            timer = 0;
        rno2 = 1;
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_ATTACK;
        if (!timer && (plStatusOld & PL_STATUS_ATK_HIT))
            timer = 1;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8) {
                    setRno12(PL_RNO1_L_ATTACK_BACK, 0);
                } else {
                    plStatus |= PL_STATUS_ATTACK_END;
                    pl_to_normal();
                }
            }
            if (attackStep == 8 && motFramePassCheck(35.0f)) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                                       0, 0);
                else
                    effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            if (timer)
                checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        }
        break;
    }
}

/* The way back from an attack. That of the first one stirs up the ground. */
void cPl12::r1_lAttackBack()
{
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK_BACK + (attackStep - 1) * 2, NULL, 0, sequencePtr,
                         PL_MOT_L_ATTACK_BACK + (attackStep - 1) * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        if (attackStep == 1) {
            if (floorFlag & FLOOR_WATER)
                effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            else
                effect_sys.emi_set(EFF_GROUND_HIT_SMALL, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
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
void cPl12::r1_lAttackJump()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_L_ATTACK_JUMP, 0.0f, 10.0f, 0);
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
void cPl12::r1_hAttackJump()
{
    switch (rno2) {
    case 0: /* preparing: a little up once more */
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
        attackStep++;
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
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LOOP, 0.0f,
                         0.0f, _Motion::FLAG_LOOP);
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
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND, 0.0f,
                         0.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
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
            if (motFramePassCheck(7.0f)) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                                       0, 0);
                else
                    effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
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

/* One mighty attack with the sword (frames 25 to 65), for which it gets dark, then a hit in front of him (frames 70 to 76). */
void cPl12::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        ckPlFlagBits |= PL_CK_RYUHA0;
        timer = 0;
        retSpComboLight(1);
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA0;
                retSpComboLight(30);
                pl_to_normal();
            } else {
                f32 frame = motion.motion[MOTION_HALF_0].frame;
                if (frame <= 100.0f && timer % 2 == 0)
                    effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (frame <= 125.0f)
                    effect_sys.emi_set(EFF_RYUHA0_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(65.0f))
                    effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                timer = (timer + 1) % 2;
                if (frame >= 70.0f && frame <= 76.0f) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 0.0f, 16.0f, 1.0f};

                    sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                    for (u16 i = 0; i < 2; i++) { /* it counts as a light attack, not as the special attack */
                        pl_AttackCk(&work, 10.0f, atkPos, atkPos, CPL_ATK_TYPE_L, 2, 10);
                        atkPos[1] += 20.0f;
                    }
                }
                if (motFramePassCheck(2.0f))
                    setSpComboLight(1, 30);
                if (motFramePassCheck(64.0f))
                    padVibReq(PL_VIB_1, 30, 0, 0x80, 0, 0, NULL);
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Many quick attacks (frames 8 to 42); from frame 34 on (attackStep 2) they knock the enemies away. */
void cPl12::r1_Attack_ryuha1()
{
    zanzouKindSub = 1;
    zanzouKind = 1;
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    switch (rno2) {
    case 0:
        plPadInputClear();
        rno2 = 1;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            else if (motFramePassCheck(30.0f))
                effect_sys.emi_set(EFF_RYUHA1_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(34.0f))
                attackStep++;
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* For a while the units of both sides panic (cEmGroupInfo::setKyoukouMituhide). */
void cPl12::r1_Attack_ryuha2()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(30.0f))
                    effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(34.0f))
                    pEmGroupInfo->setKyoukouMituhide();
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Attacks out of the ground, one after the other, each farther away from him; the sword hits too (frames 39 to 48). */
void cPl12::r1_Attack_ryuha3()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        timer = 0;
        timer2 = 0;
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(35.0f))
                    effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motion.motion[MOTION_HALF_0].frame >= 35.0f) {
                    if (timer2 < 8) {
                        timer %= 12;
                        if (!timer) {
                            VEC effPos;
                            MTX mat;
                            u32 attr;

                            effPos[0] = 0.0f;
                            effPos[1] = 0.0f;
                            effPos[2] = timer2 * 12.0f + 12.0f;
                            effPos[3] = 1.0f;
                            sceVu0RotMatrixY(mat, unitMat, ang[1]);
                            sceVu0ApplyMatrix(effPos, mat[0], effPos);
                            capVu0AddVectorXYZ(effPos, pos, effPos);
                            effPos[1] = GetPosYAttr(effPos, ATARI_GROUND, attr);
                            if (effPos[1] == POS_Y_NONE)
                                effPos[1] = pos[1];
                            effect_sys.emi_set(get_ryuha3_effNo(attr), effPos, ang, NULL, this, 0,
                                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                            ATK_CK_WORK work;
                            effPos[1] += 10.0f;
                            pl_AttackCk(&work, 15.0f, effPos, effPos, CPL_ATK_TYPE_RYUHA3, attackStep, 9);
                            timer2++;
                        }
                    }
                    timer++;
                }
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

int cPl12::get_ryuha3_effNo(u32 attr)
{
    if (attr & FLOOR_WATER)
        return EFF_RYUHA3_WATER;
    if ((attr & FLOOR_SNOW) || Game.get_pRoom()->scrNo == SCR_NO_SNOW)
        return EFF_RYUHA3_SNOW;
    return EFF_RYUHA3_GROUND;
}

/* He charges up as long as the button is held, and shoots a beam. */
void cPl12::r1_Attack_ryuha4()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    switch (rno2) {
    case 0: /* preparing */
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA4);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        timer2 = 0;
        /* fall through */
    case 1:
        if (!get_motStopTimer()) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
            effect_sys.emi_set(EFF_HADOU, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            hadou_tame_eff_set();
        }
        break;
    case 2: /* charging up */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4_TAME, NULL, 0, sequencePtr, MOT_RYUHA4_TAME, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        tameTime = 0;
        tameLevel = 0;
        /* fall through */
    case 3: /* until the button is let go or the level is TAME_LEVEL_MAX */
        if (!get_motStopTimer()) {
            if (tameLevel >= TAME_LEVEL_MAX || cPl12_Keyck_ryuha4_0() != 1)
                rno2++;
            else
                tameTime++;
            s16 tameTbl[6] = {0, 0, 60, 1, 120, 2}; /* time, level */
            u8 level;
            for (u16 i = 0; i < 3; i++) {
                u16 no = i * 2;
                if (tameTime >= tameTbl[no])
                    level = tameTbl[no + 1];
                else
                    break;
            }
            if (tameLevel != level)
                tameLevel = level;
            motion.moveMotion();
            hadou_tame_eff_set();
            effect_sys.emi_set(EFF_HADOU_TAME_LOOP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    case 4: /* the shot begins */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4_TAME_END, NULL, 0, sequencePtr, MOT_RYUHA4_TAME_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        timer2 = 0;
        /* fall through */
    case 5:
        if (!get_motStopTimer()) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else {
                if (motFramePassCheck(8.0f))
                    effect_sys.emi_set(EFF_HADOU_SHOT_START, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motion.motion[MOTION_HALF_0].frame >= 8.0f)
                    hadou_shot_eff_set();
            }
        }
        break;
    case 6: /* the beam, stronger with each level */
        rno2++;
        attackStep = tameLevel + 1;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4_SHOT, NULL, 0, sequencePtr, MOT_RYUHA4_SHOT, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        timer = 40;
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_HADOUKEN, this, PL_PARTS_ROOT);
        if (tobiNo >= 0) {
            TOBI_ATTACK_DATA data;
            MTX mat;

            mat = plWep[0]->getPartsPtr(0)->worldMat[0];
            data.mat = mat;
            set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 9);
            TobiCtrl.Tobi_Control(tobiNo, mat);
            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, tameLevel, NULL);
            tobiNo = TOBI_NONE;
        }
        /* fall through */
    case 7: /* for 40 frames */
        if (!get_motStopTimer()) {
            motion.moveMotion();
            timer--;
            if (timer <= 0)
                rno2++;
            hadou_shot_eff_set();
        }
        break;
    case 8: /* the way back */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4_END, NULL, 0, sequencePtr, MOT_RYUHA4_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 9:
        if (!get_motStopTimer()) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* The button is still held. */
int cPl12::cPl12_Keyck_ryuha4_0()
{
    return (padBit & get_RyuhaBatton(4)) != 0;
}

/* The effect while he charges up */
void cPl12::hadou_tame_eff_set()
{
    timer2 %= 3;
    if (!timer2)
        effect_sys.emi_set(EFF_HADOU_TAME, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    timer2++;
}

/* The effects while he shoots */
void cPl12::hadou_shot_eff_set()
{
    if (timer2 % 4 == 0)
        effect_sys.emi_set(EFF_HADOU_SHOT, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    if (timer2 % 2 == 0)
        effect_sys.emi_set(EFF_HADOU_SHOT_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    timer2 = (timer2 + 1) % 8;
}

/* A long combo; from frame 420 on (attackStep 2) it throws the enemies up. */
void cPl12::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_SP);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_SP_START, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_START_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        retSpComboLight(1);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        timer = 0;
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
                effect_sys.eff_del(EFF_COM_SP_COMBO_BODY, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
                pl_to_normal();
                plSpComboEndProc();
            }
            if (motFramePassCheck(590.0f) == 1)
                Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
            if (motFramePassCheck(125.0f)) {
                effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
            }
            if (motFramePassCheck(165.0f))
                effect_sys.emi_set(EFF_GROUND_HIT_SMALL, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(395.0f))
                effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(630.0f))
                effect_sys.emi_set(EFF_SP_END, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            if (frame >= 125.0f) {
                timer %= 3;
                if (!timer)
                    effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                timer++;
            }
            if (motFramePassCheck(420.0f))
                attackStep++;
            if (frame >= 432.0f && frame <= 442.0f) {
                ATK_CK_WORK work;
                VEC ofs = {0.0f, 10.0f, 20.0f, 1.0f};
                VEC atkPos;

                sceVu0ApplyMatrix(atkPos, getWMat2()[0], ofs);
                pl_AttackCk(&work, 15.0f, atkPos, atkPos, CPL_ATK_TYPE_SP, 2, 10);
                atkPos[1] += 20.0f;
                pl_AttackCk(&work, 15.0f, atkPos, atkPos, CPL_ATK_TYPE_SP, 2, 10);
            }
            if (motFramePassCheck(163.0f))
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
        }
        if (motFramePassCheck(150.0f))
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(441.0f) == 1)
            Flg_on(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(630.0f) == 1)
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}
