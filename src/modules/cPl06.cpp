#include "cObj.h"
#include "cPl06.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "include_asm.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "main.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_L_ATTACK_8 = 49,
    MOT_L_ATTACK_JUMP = 73
};

enum
{
    PARTS_HAND_R = 8
};

/* The effects */
enum
{
    EFF_L_ATTACK_8 = 0x49,
    EFF_L_ATTACK_8_HAND = 0x4A
};

/* The weapon that it does not take from its equipment */
enum
{
    EM_ID_WEP_3 = 0x2C4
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
    u8 level;

    get_CreateWepData(id0, id1, level);
    if (id0 != WEP_NONE) {
        get_pPlWep()[0] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, level));
        plWep[0]->zanzouOn = 1;
        plWep[0]->wepNo = 0;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, level));
        plWep[2]->zanzouOn = 1;
        plWep[2]->wepNo = 0;
    }
    get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)EM_ID_WEP_3, level));
}

void cPl06::Initialize()
{
    field_0x16f0 = 0;
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    airSpeed = PL_AIR_SPEED;
    defaultWepNum = 3;
    for (u16 i = 0; i < 8; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_80;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_20000;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_20000;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_04;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_80;
        if (emflg & EMFLG_ENEMY)
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        else
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        attackFlag[CPL_ATK_TYPE_17][i] |= ATK_CK_WORK::ATK_FLAG_80;
        attackFlag[CPL_ATK_TYPE_17][i] |= ATK_CK_WORK::ATK_FLAG_20000;
    }
    attackKind[CPL_ATK_TYPE_L][0] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_L][1] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_L][3] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_L][4] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_L][5] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_L][6] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_3;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_3;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_3;
    attackKind[CPL_ATK_TYPE_SP][2] = ATK_CK_WORK::ATK_KIND_3;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_RYUHA0][2] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_RYUHA0][3] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_RYUHA0][4] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_RYUHA0][5] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_RYUHA0][6] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_RYUHA0][7] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_9;
    attackKind[CPL_ATK_TYPE_RYUHA1][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_3;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_1;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_2;
    attackKind[CPL_ATK_TYPE_17][0] = ATK_CK_WORK::ATK_KIND_3;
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
    ryuhaHitSe[3][0].no = 25;
    ryuhaHitSe[3][1].no = 28;
    createYarareAtWork(1, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = 0;
}

void cPl06::Release()
{
    commonRelease();
}

void cPl06::r0_init()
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

void cPl06::r1_lAttack()
{
    plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_08;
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
    case 1:
        plStatus |= PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8) {
                    setRno12(PL_RNO1_L_ATTACK_BACK, 0);
                } else {
                    plStatus |= PL_STATUS_NO_CANCEL;
                    pl_to_normal();
                }
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_NO_CANCEL;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_L_ATTACK_8) {
                if (motFramePassCheck(18.0f) == 1)
                    effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_99, 0, 0);
                if (motFramePassCheck(20.0f) == 1)
                    effect_sys.emi_set(EFF_L_ATTACK_8_HAND, NULL, NULL, getPartsPtr(PARTS_HAND_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_99, 0, 0);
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

INCLUDE_ASM(r1_l2Attack__5cPl06);

void cPl06::r1_l2AttackBack()
{
    pl_to_normal();
}

void cPl06::r1_lAttackJump()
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

INCLUDE_ASM(r1_hAttackJump__5cPl06);

INCLUDE_ASM(r1_Attack_ryuha0__5cPl06);

INCLUDE_ASM(r1_Attack_ryuha1__5cPl06);

INCLUDE_ASM(r1_Attack_ryuha2__5cPl06);

INCLUDE_ASM(r1_Attack_ryuha3__5cPl06);

INCLUDE_ASM(r1_spCombo__5cPl06);

INCLUDE_ASM(plCk__5cPl06);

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
