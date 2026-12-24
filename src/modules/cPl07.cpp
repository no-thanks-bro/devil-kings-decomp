#include "cObj.h"
#include "cPl07.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "include_asm.h"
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
    MOT_L_ATTACK_JUMP = 73,
    MOT_SP_COMBO = 110,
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

enum
{
    PARTS_FOREARM_R = 7,
    PARTS_HAND_R = 8,
    PARTS_HAND_L = 13,
    PARTS_FOOT_R = 17,
    PARTS_FOOT_L = 20
};

/* What it shoots */
enum
{
    EM_ID_TAMA_RYUHA3 = 0x3BD,
    EM_ID_TAMA_ARROW = 0x3C3,
    EM_ID_TAMA_RYUHA2 = 0x3C5,
    EM_ID_TAMA_SP_COMBO = 0x3C6,
    EM_ID_TAMA_RYUHA4 = 0x3C7,
    EM_ID_TAMA_ARROW_CHARGE = 0x3C8,
    EM_ID_TAMA_RYUHA1 = 0x3C9,
    EM_ID_TAMA_L_ATTACK = 0x3CE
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
    EFF_LAND = 0xBE,
    EFF_CHARGE_0 = 0x148,
    EFF_CHARGE_SHOT = 0x149,
    EFF_CHARGE = 0x14A,
    EFF_CHARGE_SHOT_2 = 0x14B,
    EFF_CHARGE_UP = 0x14D,
    EFF_RYUHA2_SHOT = 0x14E,
    EFF_RYUHA2 = 0x150,
    EFF_GROUND_HIT_WATER = 0x152,
    EFF_RYUHA3_GROUND = 0x153,
    EFF_RYUHA3_SHOT = 0x154,
    EFF_RYUHA4_FOREARM = 0x184,
    EFF_SP_COMBO_BODY = 0x185,
    EFF_SP_COMBO_HAND = 0x186,
    EFF_SP_COMBO_GROUND = 0x188,
    EFF_CHARGE_1 = 0x189,
    EFF_SP_COMBO = 0x1F7,
    EFF_RYUHA1_SHOT = 0x230,
    EFF_SP_COMBO_HAND_L = 0x231,
    EFF_SP_COMBO_WEP = 0x232,
    EFF_WEP = 0x237,
    EFF_GROUND_HIT = 0x238,
    EFF_L_ATTACK_8 = 0x239,
    EFF_WEP2 = 0x23A,
    EFF_WEP4 = 0x23B,
    EFF_H_ATTACK_JUMP = 0x2DD,
    EFF_L_ATTACK_7 = 0x2DE
};

/* cPl::ckPlFlagBits */
enum
{
    CK_CHARGE_SE = 0x1,     /* the sound of the drawn bow is on */
    CK_WEP_EFF = 0x2,       /* the effect of the weapon in the game */
    CK_WEP_EFF_EVENT = 0x4  /* and that in a scene */
};

enum
{
    ATARI_GROUND = 0x100000, /* for cAtariData: only what the player can stand on */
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
    u8 level;

    get_CreateWepData(id0, id1, level);
    if (id0 != WEP_NONE) {
        get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, level));
        plWep[1]->zanzouOn = 1;
        plWep[1]->wepNo = 1;
        plWep[1]->hide = 0;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[0] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, level));
        plWep[0]->zanzouOn = 1;
        plWep[0]->wepNo = 1;
        plWep[0]->hide = 0;
    }
    if (check_EmPl()) {
        get_pPlWep()[2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL07 + 7), level));
        plWep[2]->zanzouOn = 0;
        plWep[2]->wepNo = 0;
        plWep[2]->hide = 1;
    }
}

void cPl07::Initialize()
{
    field_0x23c = 0;
    cParts::scale[0] = 0.8f;
    cParts::scale[1] = 0.8f;
    cParts::scale[2] = 0.8f;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 1;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < 8; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] &= ~ATK_CK_WORK::ATK_FLAG_04;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_20000;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] &= ~ATK_CK_WORK::ATK_FLAG_04;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_04;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_80;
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
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA1][1] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_RYUHA1][2] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_RYUHA2][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_0;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA3][2] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_0;
    u32 step;
    for (step = 0; step < 8; step++)
        attackKind[CPL_ATK_TYPE_JUMP_L][step] = ATK_CK_WORK::ATK_KIND_0;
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
    for (step = 0; step < 8; step++) {
        ryuhaHitSe[2][0].no = 54;
        ryuhaHitSe[2][1].no = 54;
    }
    createYarareAtWork(1, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = 0;
}

void cPl07::Release()
{
    commonRelease();
}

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
        plSeReq3D(PL_SE_BANK_PL, 83, pos);
    }
}

void cPl07::seqFreeChk(u32)
{
    if (check_EmPl() && (emflg & EMFLG_DIE_EVENT)) {
        if (ckPlFlagBits & CK_WEP_EFF)
            AttrWepEffDel(CK_WEP_EFF);
    }
    if (!(emflg & EMFLG_DIE_EVENT)) {
        if (!(state & 0x4)) {
            if (ckPlFlagBits & CK_WEP_EFF)
                AttrWepEffDel(CK_WEP_EFF);
        } else {
            if (!(ckPlFlagBits & CK_WEP_EFF))
                AttrWepEffSet(CK_WEP_EFF);
        }
    }
    if (rno1 == PL_RNO1_EVENT) {
        if (state & 0x4) {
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

void cPl07::AttrWepEffSet(u32 bit)
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;
    int isSet;
    u32 no;

    if (bit & CK_WEP_EFF_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_5;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    isSet = 0;
    switch (wepKind) {
    case 2:
        no = EFF_WEP2;
        isSet = 1;
        break;
    case 4:
        no = EFF_WEP4;
        isSet = 1;
        break;
    }
    if (isSet) {
        effect_sys.emi_set(no, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 8, kind, 0, group);
        ckPlFlagBits |= bit;
    }
}

void cPl07::AttrWepEffDel(u32 bit)
{
    u32 no;
    u32 kind;

    ckPlFlagBits &= ~bit;
    if (bit & CK_WEP_EFF_EVENT)
        kind = cEFF_SYSTEM::EFF_KIND_5;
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
    case 1:
        plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8) {
                    setRno12(PL_RNO1_L_ATTACK_BACK, 0);
                } else {
                    plStatus |= PL_STATUS_NO_CANCEL;
                    pl_to_normal();
                }
            } else if (attackStep >= 8) {
                if (motFramePassCheck(28.0f))
                    effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                if (motion.motion[MOTION_HALF_0].frame >= 27.0f && motion.motion[MOTION_HALF_0].frame <= 31.0f) {
                    TOBI_ATTACK_DATA data;

                    data.mat = plWep[0]->getPartsPtr(0)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 8, 7);
                    tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_L_ATTACK, this, 0);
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
                plStatus |= PL_STATUS_NO_CANCEL;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
            if (seq & PL_SEQ_EFF) {
                if (attackStep == 7)
                    effect_sys.emi_set(EFF_L_ATTACK_7, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                else
                    effect_sys.emi_set(EFF_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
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

INCLUDE_ASM(r1_l2Attack__5cPl07);

void cPl07::r1_l2AttackBack()
{
    pl_to_normal();
}

void cPl07::r1_lAttackJump()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_L_ATTACK_JUMP, NULL, 0, sequencePtr, MOT_L_ATTACK_JUMP, 0.0f, 0.0f, 0);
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
        plSeReq3D(PL_SE_BANK_PL, 44, pos);
    case 1:
        plStatus |= PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_NO_CANCEL;
                u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                int stat;
                if ((stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                    setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                else if (plStatusOld & PL_STATUS_JUMP_U)
                    setRno12(PL_RNO1_JUMP_U, 0);
                else
                    setRno12(PL_RNO1_JUMP_D, 0);
            } else if (motFramePassCheck(8.0f)) {
                effect_sys.emi_set(EFF_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
            if (attackStep > 8)
                attackStep = 8;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
            if (motion.motion[MOTION_HALF_0].seqFlag & PL_SEQ_EFF)
                effect_sys.emi_set(EFF_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            if (plFlag & PLFLG_GROUND)
                setRno12(PL_RNO1_JUMP_LAND, 0);
        }
        break;
    }
}

void cPl07::r1_hAttackJump()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        attackStep++;
        rno2 = 1;
        plPadInputClear();
        speedY = 0.0f;
        gravity = 0.0f;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2:
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        timer = 0;
        gravity = gravityDef * 3.0f;
        speedY = -(gravityDef * 10.0f);
        plSeReq3D(PL_SE_BANK_PL, 45, pos);
        plSeReq3D(PL_SE_BANK_PL, 2, pos);
    case 3:
        plStatus |= PL_STATUS_08;
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
        timer %= 2;
        if (timer == 0)
            effect_sys.emi_set(EFF_H_ATTACK_JUMP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        timer++;
        copyVec(airMove, unitVec);
        airMove[2] = 2.5f;
        break;
    case 4:
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        if (floorFlag & FLOOR_WATER)
            effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        else
            effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        plSeReq3D(PL_SE_BANK_PL, 4, pos);
        copyVec(airMove, unitVec);
    case 5: {
        plStatus |= PL_STATUS_H_ATK_LAND | PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_NO_CANCEL;
                pl_to_normal();
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & PL_SEQ_EFF)
            effect_sys.emi_set(EFF_LAND, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (seq & (PL_SEQ_CANCEL_NORM | PL_SEQ_CANCEL_ATK))
            resetAttackStep();
        checkPadChangeAction(&seq);
        break;
    }
    }
}

INCLUDE_ASM(r1_Attack_ryuha0__5cPl07);

int cPl07::cPl07_Keyck_ryuha0_0()
{
    if (padBit & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

int cPl07::cPl07_Keyck_ryuha0_1()
{
    if (padBit & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

void cPl07::r1_Attack_ryuha1()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    switch (rno2) {
    case 0:
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_RYUHA1, this, 8);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        effect_sys.emi_set(EFF_RYUHA1_FOOT_L, NULL, NULL, getPartsPtr(PARTS_FOOT_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_RYUHA1_FOOT_R, NULL, NULL, getPartsPtr(PARTS_FOOT_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
        timer2 = 0;
    case 1:
        plStatus |= PL_STATUS_08;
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

                data.mat = getPartsPtr(PARTS_HAND_R)->worldMat[0];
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
                effect_sys.emi_set(EFF_RYUHA1_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                effect_sys.emi_set(EFF_RYUHA1_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
        }
        break;
    case 2:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1_END, NULL, 0, sequencePtr, MOT_RYUHA1_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    case 4:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1_NEXT, NULL, 0, sequencePtr, MOT_RYUHA1_NEXT, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 6:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1_LOOP, NULL, 0, sequencePtr, MOT_RYUHA1_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        timer = 3;
        timer2 = 0;
    case 7:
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

                data.mat = getPartsPtr(PARTS_HAND_R)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 3, 7);
                for (u16 i = 0; i < 4; i++) {
                    tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_RYUHA1, this, 8);
                    if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i + (timer - 1) * 4, NULL);
                    }
                    tobiNo = TOBI_NONE;
                }
                effect_sys.emi_set(EFF_RYUHA1_SHOT, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
            }
        }
        break;
    case 8:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1_LOOP_END, NULL, 0, sequencePtr, MOT_RYUHA1_LOOP_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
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

void cPl07::r1_Attack_ryuha2()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0:
        plPadInputClear();
        rno2 = 1;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_RYUHA2, this, 8);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else if (motFramePassCheck(32.0f)) {
                TOBI_ATTACK_DATA data;

                data.mat = getPartsPtr(PARTS_HAND_R)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 1, 7);
                if (tobiNo != TOBI_NONE) {
                    TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
                    tobiNo = TOBI_NONE;
                }
                effect_sys.emi_set(EFF_RYUHA2_SHOT, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
        }
        break;
    case 2:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA2_END, NULL, 0, sequencePtr, MOT_RYUHA2_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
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

void cPl07::r1_Attack_ryuha3()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    switch (rno2) {
    case 0:
        plPadInputClear();
        rno2 = 1;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        timer2 = 0;
        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_RYUHA3, this, 8);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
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

                    sceVu0ApplyMatrix(oldPos, getPartsPtr(PARTS_HAND_R)->get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getPartsPtr(PARTS_HAND_R)->getWMat2()[0], atkPos);
                    pl_AttackCk(&work, rate * 10.0f, atkPos, oldPos, CPL_ATK_TYPE_RYUHA3, 1, 9);
                }
                if (motFramePassCheck(138.0f)) {
                    cEnemy *target[4];
                    VEC targetPos;
                    int num = setHomingData(target, &targetPos, 4);
                    TOBI_ATTACK_DATA data;

                    data.mat = getPartsPtr(PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 2, 8);
                    if (tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Shot2(tobiNo, data, target[0], 0, &targetPos);
                        tobiNo = TOBI_NONE;
                    }
                    for (u16 i = 0; i < 3; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_RYUHA3, this, 8);
                        if (tobiNo >= 0) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
                            cEnemy *em = i + 1 < num ? target[i + 1] : NULL;
                            TobiCtrl.Tobi_Shot2(tobiNo, data, em, i + 1, &targetPos);
                        }
                        tobiNo = TOBI_NONE;
                    }
                    effect_sys.emi_set(EFF_RYUHA3_SHOT, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                    plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
                }
                if (motFramePassCheck(142.0f))
                    effect_sys.emi_set(EFF_RYUHA3_GROUND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                if (motion.motion[MOTION_HALF_0].frame >= 142.0f && motion.motion[MOTION_HALF_0].frame <= 146.0f) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldPos;

                    sceVu0ApplyMatrix(oldPos, get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                    pl_AttackCk(&work, 20.0f, atkPos, oldPos, CPL_ATK_TYPE_RYUHA3, 1, 9);
                }
            }
            motFramePassCheck(50.0f);
        }
        break;
    case 2:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA3_END, NULL, 0, sequencePtr, MOT_RYUHA3_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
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

void cPl07::r1_Attack_ryuha4()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    switch (rno2) {
    case 0:
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
    case 1:
        if (!motStopTimer) {
            motion.moveMotion();
            if (motion.motion[MOTION_HALF_0].frame >= 20.0f) {
                rno2++;
                plFlag |= PLFLG_AIR;
                speedY = 0.6f * 3.0f;   /* GUESS: this and the next one as products */
                gravity = 5.0f * 0.01f;
                copyVec(airMove, unitVec);
                effect_sys.emi_set(EFF_RYUHA4_JUMP, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                plSeReq3D(PL_SE_BANK_USERYUHA, 0, pos);
            }
        }
        break;
    case 2:
        if (!motStopTimer)
            motion.moveMotion();
        if (plStatusOld & PL_STATUS_JUMP_D)
            rno2++;
        break;
    case 3:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4_LOOP, NULL, 0, sequencePtr, MOT_RYUHA4_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        timer = 6;
        timer2 = 0;
        dmComboTimer = 0;
        tameSeTime = 0;
        speedY = 0.0f;
        gravity = 0.0f;
        effect_sys.emi_set(EFF_RYUHA4_HAND_L, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_RYUHA4_FOREARM, NULL, NULL, getPartsPtr(PARTS_FOREARM_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
    case 4:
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
                    dmComboTimer = 0;
                    effect_sys.emi_set(EFF_RYUHA4_HAND_L, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                    effect_sys.emi_set(EFF_RYUHA4_FOREARM, NULL, NULL, getPartsPtr(PARTS_FOREARM_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                }
                break;
            }
            if (motion.motion[MOTION_HALF_0].seqFlag & PL_SEQ_EFF) {
                tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_RYUHA4, this, 8);
                if (tobiNo >= 0) {
                    TOBI_ATTACK_DATA data;

                    data.mat = getPartsPtr(PARTS_HAND_R)->worldMat[0];
                    set_plAtkWork(&data.atk, 20.0f, (CPL_ATK_TYPE)nowAttackType, 1, 7);
                    TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
                    TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, dmComboTimer, NULL);
                }
                tobiNo = TOBI_NONE;
                dmComboTimer++;
                if (tameSeTime == 0) {
                    plSeReq3D(PL_SE_BANK_PL, 38, pos);
                    tameSeTime = 1;
                }
                plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
            }
        }
        break;
    case 5:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_JUMP_D, NULL, 0, sequencePtr, PL_MOT_JUMP_D, 0.0f, 10.0f, _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        speedY = 0.0f;
        gravity = gravityDef;
    case 6:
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

void cPl07::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_08;
    setAttackType(CPL_ATK_TYPE_SP);
    switch (rno2) {
    case 0:
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_SP_COMBO, NULL, 0, sequencePtr, MOT_SP_COMBO, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_SP_COMBO, this, 8);
        if (tobiNo >= 0)
            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
        else
            tobiNo = TOBI_NONE;
        effect_sys.emi_set(EFF_SP_COMBO_BODY, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_HAND, NULL, NULL, getPartsPtr(PARTS_HAND_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_HAND, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_GROUND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_HAND_L, NULL, NULL, getPartsPtr(PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        setSpComboLight(1, 30);
        plCameraReq(15, 0);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Voice.playVoice(get_PlId(), 3, 1, 100);
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else if (motFramePassCheck(155.0f)) {
                TOBI_ATTACK_DATA data;

                data.mat = getPartsPtr(PARTS_HAND_R)->worldMat[0];
                set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 1, 8);
                if (tobiNo != TOBI_NONE) {
                    TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0, NULL);
                    tobiNo = TOBI_NONE;
                }
                for (u16 i = 1; i < 12; i++) {
                    tobiNo = TobiCtrl.Tobi_Standby((eEmId)EM_ID_TAMA_SP_COMBO, this, 8);
                    if (tobiNo >= 0) {
                        TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->worldMat[0]);
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                    }
                    tobiNo = TOBI_NONE;
                }
            }
        }
        break;
    case 2:
        rno2++;
        motion.setMotion(motionPtr, MOT_SP_COMBO_LOOP, NULL, 0, sequencePtr, MOT_SP_COMBO_LOOP, 0.0f, 10.0f, _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        timer = 180;
        timer2 = 0;
        Flg_off(Sys.stopFlag, STOP_ENEMY);
    case 3:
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
    case 4:
        rno2++;
        motion.setMotion(motionPtr, MOT_SP_COMBO_END, NULL, 0, sequencePtr, MOT_SP_COMBO_END, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                Voice.playVoice(get_PlId(), 4, 1, 100);
                effect_sys.eff_del(EFF_SP_COMBO, cEFF_SYSTEM::EFF_KIND_99, getPartsPtr(0)->worldMat, this, 0);
                plSpComboEndProc();
                pl_to_normal();
                retSpComboLight(30);
            }
        }
        break;
    }
}

/* Looks for the enemies in front, the nearest first, and for a place where an arrow without one of them comes down.
   Returns how many it has found. */
INCLUDE_ASM(setHomingData__5cPl07PP6cEnemyPA3_fUs);
