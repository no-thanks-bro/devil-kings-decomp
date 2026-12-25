/* Sasuke ("Talon" in the English texts), a ninja: throws two bladed stars on chains, glides through the air, vanishes and fights beside doubles of himself. */
#include "cObj.h"
#include "cPl09.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cPlWep0905.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "caplib.h"
#include "global.h"
#include "main.h"
#include "pad.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_L_ATTACK_KAKKU = 53, /* three of them */
    MOT_H_ATTACK_KAKKU = 56,
    MOT_L_ATTACK_JUMP = 60, /* three of them */
    MOT_SP_COMBO_LOOP = 111,
    MOT_SP_COMBO_END = 112,
    MOT_RYUHA0 = 130,
    MOT_RYUHA1 = 140,
    MOT_RYUHA1_JUMP = 141,
    MOT_RYUHA2 = 150,
    MOT_RYUHA3 = 160,
    MOT_RYUHA3_FALL = 161,
    MOT_RYUHA3_LAND = 162,
    MOT_RYUHA4 = 170,
    MOT_RYUHA5 = 180
};

/* The effects */
enum
{
    EFF_CHAIN = 0x19, /* the chain from the hand to the weapon */
    EFF_L_ATTACK_KNEE = 0xA1,
    EFF_NO_RYUHA3 = 0x113, /* he wanted to vanish and could not */
    EFF_SP_COMBO_END = 0x122,
    EFF_SP_COMBO_3 = 0x13C,
    EFF_SP_COMBO_HAND = 0x158, /* only removed here; the doubles (cPlWep0905) start it for themselves */
    EFF_RYUHA1_2 = 0x15B,
    EFF_RYUHA1_JUMP_2 = 0x15C,
    EFF_SP_COMBO_END_2 = 0x15E,
    EFF_GROUND_HIT = 0x15F,
    EFF_ZANZOU = 0x160, /* rings around the spinning weapon */
    EFF_RYUHA2 = 0x161,
    EFF_RYUHA0 = 0x166,
    EFF_RYUHA1 = 0x167,
    EFF_RYUHA0_ARM = 0x168,
    EFF_RYUHA1_JUMP = 0x169,
    EFF_RYUHA0_WEP = 0x16B,
    EFF_RYUHA0_HAND = 0x16C,
    EFF_RYUHA3_FALL = 0x16F,
    EFF_RYUHA3_APPEAR = 0x171,
    EFF_RYUHA3 = 0x172,
    EFF_RYUHA3_FALL_3 = 0x173,
    EFF_RYUHA3_LAND = 0x174,
    EFF_GROUND_HIT_WATER = 0x175,
    EFF_SP_COMBO_2 = 0x176,
    EFF_RYUHA4 = 0x1C3,
    EFF_RYUHA4_2 = 0x1C4,
    EFF_RYUHA4_3 = 0x1C6,
    EFF_ZANZOU_4 = 0x1D3, /* the trail of the weapon */
    EFF_L_ATTACK_JUMP_3 = 0x221,
    EFF_RYUHA4_4 = 0x226,
    EFF_WEP2 = 0x254,
    EFF_WEP4 = 0x258,
    EFF_SP_COMBO_WEP_2 = 0x25F,
    EFF_L_ATTACK_8 = 0x291,
    EFF_L_ATTACK_7 = 0x292,
    EFF_RYUHA3_FALL_2 = 0x299,
    EFF_RYUHA3_FALL_4 = 0x29A,
    EFF_RYUHA4_PL = 0x2C0,
    EFF_WEP5 = 0x4D1
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_WAIT = 5,
    SE_SP_COMBO_LOOP = 12,
    SE_L_ATTACK_JUMP_3 = 41 /* one of three */
};

/* The player's own bits of the sequences (the common ones: PL_SEQ) */
enum
{
    SEQ_TRACK_R = 0x2000000,
    SEQ_TRACK_L = 0x4000000,
    SEQ_FOOT_L = 0x8000000,
    SEQ_FOOT_R = 0x10000000,
    SEQ_NO_WEP_EFF = 0x40000000
};

enum
{
    RYUHA3 = 3,              /* the special attack in which he vanishes */
    RYUHA4 = 4,              /* the whirlwind */
    RYUHA5 = 5,              /* his doubles */
    RYUHA5_TIME = 1200,      /* how many frames special attack 5 lasts */
    SP_COMBO_TIME = 210,
    HIT_RYUHA3_TIME = 10
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 110.0f * 0.01f,
     10.0f * 0.01f, 0.0f, 0.0f, 0, 8},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 120.0f * 0.01f,
     10.0f * 0.01f, 0.0f, 0.0f, 0, 8},
    {ATK_PARAM::ATK_PARAM_ZMOVE, 0.0f, 0.0f, 0.0f, 0.0f, 10.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 24},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE, 3.1f, 0.14f, 0.0f, 0.0f, 4.7f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 10}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0, 0, 0, 0, 0, 0, 5, 0},
    {1, 2, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {3, 3, 0, 0, 0, 0, 0, 0},
    {4, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {6, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0}
};

/* What special attack 5 changes while it lasts */
static cPl::_SPSTAT_DATA ryuha5SpStat[] = {
    {SP_STAT_DM, 2.0f},
    {SP_STAT_NO_GAUGE_ADD, 0.0f},
    {0, 0.0f}
};

cPl09::cPl09()
{
}

cPl09::~cPl09()
{
}

void cPl09::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;
    cPlWep0905 *bunshin;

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
    if (!check_EmPl()) {
        get_pPlWep()[2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL09_BUNSHIN, isEmPl));
        plWep[2]->zanzouOn = 0;
        plWep[2]->wepNo = 0;
        bunshin = dynamic_cast<cPlWep0905 *>(get_pPlWep()[2]);
        bunshin->bunshinNo = 0;
        get_pPlWep()[3] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL09_BUNSHIN, isEmPl));
        plWep[3]->zanzouOn = 0;
        plWep[3]->wepNo = 1;
        bunshin = dynamic_cast<cPlWep0905 *>(get_pPlWep()[3]);
        bunshin->bunshinNo = 1;
        get_pPlWep()[4] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL09_BUNSHIN, isEmPl));
        plWep[4]->zanzouOn = 0;
        plWep[4]->wepNo = 1;
        bunshin = dynamic_cast<cPlWep0905 *>(get_pPlWep()[4]);
        bunshin->bunshinNo = 2;
    }
    get_pPlWep()[5] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL09_07, isEmPl));
    plWep[5]->zanzouOn = 0;
    plWep[5]->wepNo = 0;
}

/* Where his attacks differ from what commonInitialize() has set. Special attack 4, the whirlwind, hits allies too, but
   without damage; special attack 2, the flash, stuns. */
void cPl09::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 2;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_L2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        if (emflg & EMFLG_ENEMY)
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        else
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
    }
    attackFlag[CPL_ATK_TYPE_RYUHA2][0] |= ATK_CK_WORK::ATK_FLAG_PIYO;
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][6] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_L][2] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_HIKIYOSE;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_L2][0] = ATK_CK_WORK::ATK_KIND_HIKIYOSE;
    u32 i;
    for (i = 0; i < ATTACK_STEP_MAX; i++)
        attackKind[CPL_ATK_TYPE_RYUHA1][i] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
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
        ryuhaHitSe[0][i].no = 40;
        ryuhaHitSe[1][i].no = 40;
        ryuhaHitSe[4][i].no = 50;
    }
    for (i = 0; i < ATTACK_STEP_MAX; i++)
        l2AttackHitSe[i] = 40;
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    field_0x16f0 = 4.0f;
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    kakkuOk = 1;
    rno0 = PL_RNO0_INIT;
}

void cPl09::Release()
{
    commonRelease();
}

/* What each frame needs: the effects on the arm, the chains, the end of special attack 5, and special attack 3, which only starts here. */
void cPl09::plCk()
{
    /* A slip: special attack 0 sets the bit too, and its effects are removed in the next frame */
    if (ck_PlFlag(CK_RYUHA0) == 1 && rno1 != PL_RNO1_L2_ATTACK) {
        ckPlFlagBits &= ~CK_RYUHA0;
        effect_sys.eff_del(EFF_RYUHA0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0);
        effect_sys.eff_del(EFF_RYUHA0_ARM, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ELBOW_R)->worldMat, this, 0);
        effect_sys.eff_del(EFF_RYUHA0_ARM, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0);
        effect_sys.eff_del(EFF_RYUHA0_WEP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, plWep[0], 0);
        effect_sys.eff_del(EFF_RYUHA0_HAND, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0);
    }
    if (ck_PlFlag(CK_COMBO_TIMER_STOP) &&
        (nowDamage > 0 || rno1 == PL_RNO1_SP_PREPARE || rno1 == PL_RNO1_SP_COMBO)) {
        ckPlFlagBits &= ~CK_COMBO_TIMER_STOP;
        plFlag &= ~PLFLG_COMBO_TIMER_STOP;
    }
    int motionNo = motion.motion[MOTION_HALF_0].motionNo;
    if (motionNo == PL_MOT_WAIT) {
        if (motFramePassCheck(144.0f))
            chain_eff_set(PL_MOT_WAIT, CHAIN_R);
        if (motFramePassCheck(205.0f))
            chain_eff_del();
    } else if (motionNo == PL_MOT_UMA_L_ATTACK) {
        if (motFramePassCheck(0.0f))
            chain_eff_set(PL_MOT_UMA_L_ATTACK, CHAIN_R);
        if (motFramePassCheck(19.0f))
            chain_eff_del();
        if (motFramePassCheck(36.0f))
            chain_eff_set(PL_MOT_UMA_L_ATTACK, CHAIN_R);
        if (motFramePassCheck(57.0f))
            chain_eff_del();
    }
    if (ck_PlFlag(CK_CHAIN) == 1 && chainMotNo != motionNo)
        chain_eff_del();
    if (ck_PlFlag(CK_RYUHA5) == 1) {
        if (nowDamage || (plStatusOld & PL_STATUS_SP_COMBO) ||
            ((plStatusOld & PL_STATUS_RYUHA) && nowAttackType != CPL_ATK_TYPE_RYUHA5) || --ryuha5Time <= 0) {
            ryuha5Time = 0;
            ckPlFlagBits &= ~CK_RYUHA5;
            resetEvtCam();
        }
    }
    if (ck_PlFlag(CK_RYUHA5) == 1)
        set_SpStatData(ryuha5SpStat);
    if (!(emflg & EMFLG_DIE) && !((plStatusOld & PL_STATUS_RYUHA) && nowAttackType == CPL_ATK_TYPE_RYUHA3))
        alpha = ALPHA_OPAQUE;
    if (nowDamage)
        hitRyuha3Time = HIT_RYUHA3_TIME;
    else if (hitRyuha3Time > 0)
        hitRyuha3Time--;
    /* Just after a hit he can vanish; otherwise there is only a sound and an effect */
    if (rno1 != PL_RNO1_EVENT && cPl09_Keyck_ryuha3_0() == 1) {
        u8 idx = get_ryuhaIdx(RYUHA3);
        if (!((plStatusOld & PL_STATUS_RYUHA) && nowAttackType == CPL_ATK_TYPE_RYUHA3) &&
            !(plStatusOld & PL_STATUS_SP_COMBO) && hp > 0 && ck_ryuhaStartSub(idx) && hitRyuha3Time > 0) {
            useryuhaIdx = idx;
            hitRyuha3Time = 0;
            setRno12(PL_RNO1_RYUHA3, 0);
        } else if (!(plFlag & PLFLG_AIR) && !(plFlag & PLFLG_UMA) && !(emflg & EMFLG_DIE_EVENT) &&
                   rno1 != PL_RNO1_HUTTOBI_DAMAGE && rno1 != PL_RNO1_UTU_OKI_DAMAGE &&
                   rno1 != PL_RNO1_AO_OKI_DAMAGE && rno1 != PL_RNO1_DOWN_DAMAGE &&
                   rno1 != PL_RNO1_UTU_DOWN_DAMAGE && rno1 != PL_RNO1_AO_DOWN_DAMAGE &&
                   rno1 != PL_RNO1_FLY_BOUND_DAMAGE && rno1 != PL_RNO1_KABE_DWON_DAMAGE &&
                   rno1 != PL_RNO1_FLY_DAMAGE && rno1 != PL_RNO1_BOUND_DAMAGE &&
                   !(plStatusOld & (PL_STATUS_RYUHA | PL_STATUS_SP_COMBO))) {
            effect_sys.emi_set(EFF_NO_RYUHA3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            plSeReq3D(idx + PL_SE_BANK_RYUHA0, 0, pos);
        }
    }
    /* A sound while he waits, but not in these cutscenes */
    if (plEventFileCode != 0x7A0 && plEventFileCode != 0x79E && plEventFileCode != 0x7A4 && plEventFileCode != 0x7A6 &&
        motion.motion[MOTION_HALF_0].motionNo == PL_MOT_WAIT && motFramePassCheck(146.0f) == 1)
        plSeReq3D(PL_SE_BANK_PL, SE_WAIT, pos);
    if (rno1 == PL_RNO1_WAIT || (plFlag & PLFLG_UMA) || rno1 == PL_RNO1_EVENT) {
        zanzouKindSub = 0;
        zanzouKind = 0;
    } else {
        zanzouKindSub = 2;
        zanzouKind = 1;
    }
}

/* The effect of each weapon is active as long as the player is shown, that of the left one not while he glides; a
   cutscene has its own. */
void cPl09::seqFreeChk(u32 seq)
{
    if (!(plStatus & PL_STATUS_RYUHA) || nowAttackType != CPL_ATK_TYPE_RYUHA1)
        oba.flag &= ~cOba::OBA_OFF;
    if (check_EmPl() && (emflg & EMFLG_DIE_EVENT)) {
        if (ckPlFlagBits & CK_WEP_EFF_L)
            AttrWepEffDel(CK_WEP_EFF_L);
        if (ckPlFlagBits & CK_WEP_EFF_R)
            AttrWepEffDel(CK_WEP_EFF_R);
    }
    if (!(emflg & EMFLG_DIE_EVENT)) {
        if (!(state & OBJ_SHOW)) {
            if (ckPlFlagBits & CK_WEP_EFF_L)
                AttrWepEffDel(CK_WEP_EFF_L);
            if (ckPlFlagBits & CK_WEP_EFF_R)
                AttrWepEffDel(CK_WEP_EFF_R);
        } else {
            if (plStatus & PL_STATUS_KAKKU) {
                if (ckPlFlagBits & CK_WEP_EFF_L)
                    AttrWepEffDel(CK_WEP_EFF_L);
                if (!(ckPlFlagBits & CK_WEP_EFF_R))
                    AttrWepEffSet(CK_WEP_EFF_R);
            } else {
                if (!(ckPlFlagBits & CK_WEP_EFF_L))
                    AttrWepEffSet(CK_WEP_EFF_L);
                if (!(ckPlFlagBits & CK_WEP_EFF_R))
                    AttrWepEffSet(CK_WEP_EFF_R);
            }
        }
    }
    if (rno1 == PL_RNO1_EVENT) {
        if (!(seq & SEQ_NO_WEP_EFF) && (state & OBJ_SHOW)) {
            if (!(ckPlFlagBits & CK_WEP_EFF_EVENT_L))
                AttrWepEffSet(CK_WEP_EFF_EVENT_L);
            if (!(ckPlFlagBits & CK_WEP_EFF_EVENT_R))
                AttrWepEffSet(CK_WEP_EFF_EVENT_R);
        } else {
            if (ckPlFlagBits & CK_WEP_EFF_EVENT_L)
                AttrWepEffDel(CK_WEP_EFF_EVENT_L);
            if (ckPlFlagBits & CK_WEP_EFF_EVENT_R)
                AttrWepEffDel(CK_WEP_EFF_EVENT_R);
        }
    } else {
        if (ckPlFlagBits & CK_WEP_EFF_EVENT_L)
            AttrWepEffDel(CK_WEP_EFF_EVENT_L);
        if (ckPlFlagBits & CK_WEP_EFF_EVENT_R)
            AttrWepEffDel(CK_WEP_EFF_EVENT_R);
    }
}

/* The effect of the weapons 2, 4 and 5. flag: the bit for the left or the right one, CK_WEP_EFF_EVENT_... in a cutscene. */
void cPl09::AttrWepEffSet(u32 flag)
{
    u32 effNo;
    cEFF_SYSTEM::EFF_KIND kind;
    u8 group;
    int on;

    if (flag & (CK_WEP_EFF_EVENT_L | CK_WEP_EFF_EVENT_R)) {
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
    case 5:
        effNo = EFF_WEP5;
        on = 1;
        break;
    }
    if (on) {
        u32 no;
        if (flag & (CK_WEP_EFF_L | CK_WEP_EFF_EVENT_L))
            no = 1;
        else
            no = 0;
        effect_sys.emi_set(effNo, NULL, NULL, plWep[no]->getPartsPtr(1)->worldMat, plWep[no], EFF_CORE_PRIORITY,
                           kind, 0, group);
        ckPlFlagBits |= flag;
    }
}

void cPl09::AttrWepEffDel(u32 flag)
{
    u32 effNo;
    int kind = cEFF_SYSTEM::EFF_KIND_0;

    ckPlFlagBits &= ~flag;
    if (flag & (CK_WEP_EFF_EVENT_L | CK_WEP_EFF_EVENT_R))
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    switch (wepKind) {
    case 2:
        effNo = EFF_WEP2;
        break;
    case 4:
        effNo = EFF_WEP4;
        break;
    default:
        effNo = EFF_WEP5;
        break;
    }
    u32 no;
    if (flag & (CK_WEP_EFF_L | CK_WEP_EFF_EVENT_L))
        no = 1;
    else
        no = 0;
    effect_sys.eff_del(effNo, kind, plWep[no]->getPartsPtr(1)->worldMat, plWep[no], 0);
}

void cPl09::r0_init()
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

/* Eight attacks; steps 4 and 5 hit only with the right foot, step 6 only with the body. */
void cPl09::r1_lAttack()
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
        if (attackStep >= 8) {
            zanzouKindSub = 0;
            zanzouKind = 0;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8) {
                    setRno12(PL_RNO1_L_ATTACK_BACK, 0);
                } else {
                    plStatus |= PL_STATUS_ATTACK_END;
                    pl_to_normal();
                }
            } else {
                u32 flag = motion.motion[MOTION_HALF_0].seqFlag;
                if (flag & SEQ_FOOT_L)
                    effect_sys.emi_set(EFF_L_ATTACK_KNEE, NULL, NULL, getPartsPtr(PL_PARTS_KNEE_L)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, cEFF_SYSTEM::EMI_SET_KEEP, 2);
                if (flag & SEQ_FOOT_R)
                    effect_sys.emi_set(EFF_L_ATTACK_KNEE, NULL, NULL, getPartsPtr(PL_PARTS_KNEE_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, cEFF_SYSTEM::EMI_SET_KEEP, 2);
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            switch (attackStep) {
            case 4:
                if (seq & PL_SEQ_EFF) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldPos;
                    sceVu0ApplyMatrix(oldPos, getPartsPtr(PL_PARTS_FOOT_R)->get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getPartsPtr(PL_PARTS_FOOT_R)->getWMat2()[0], atkPos);
                    pl_AttackCk(&work, 8.0f, atkPos, oldPos, CPL_ATK_TYPE_L, attackStep, 10);
                }
                break;
            case 5:
                if (seq & PL_SEQ_EFF) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldPos;
                    sceVu0ApplyMatrix(oldPos, getPartsPtr(PL_PARTS_FOOT_R)->get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getPartsPtr(PL_PARTS_FOOT_R)->getWMat2()[0], atkPos);
                    pl_AttackCk(&work, 8.0f, atkPos, oldPos, CPL_ATK_TYPE_L, attackStep, 10);
                }
                break;
            case 6:
                if (seq & PL_SEQ_EFF) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 10.0f, 0.0f, 1.0f};
                    VEC oldPos;
                    sceVu0ApplyMatrix(oldPos, get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                    pl_AttackCk(&work, 8.0f, atkPos, oldPos, CPL_ATK_TYPE_L, attackStep, 10);
                }
                break;
            case 7:
                if (motFramePassCheck(20.0f))
                    effect_sys.emi_set(EFF_L_ATTACK_7, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                break;
            case 8:
                if (motFramePassCheck(49.0f)) {
                    effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
                if (motFramePassCheck(23.0f))
                    chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_BOTH);
                if (motFramePassCheck(54.0f))
                    chain_eff_del();
                break;
            }
            eff_track_ck();
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        }
        break;
    }
}

void cPl09::r1_lAttackBack()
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

/* He throws the right weapon on its chain and pulls the enemies in. */
void cPl09::r1_l2Attack()
{
    setAttackType(CPL_ATK_TYPE_L2);
    zanzouKindSub = 0;
    zanzouKind = 0;
    switch (rno2) {
    case 0: {
        int step = 1;
        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA0_ARM, NULL, NULL, getPartsPtr(PL_PARTS_ELBOW_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                           0);
        effect_sys.emi_set(EFF_RYUHA0_ARM, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                           0);
        ckPlFlagBits |= CK_RYUHA0;
        chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_R);
        if (!check_EmPl()) {
            ckPlFlagBits |= CK_COMBO_TIMER_STOP;
            plFlag |= PLFLG_COMBO_TIMER_STOP;
        }
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~CK_RYUHA0;
                pl_to_normal();
            } else {
                if (motFramePassCheck(30.0f) == 1) {
                    effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_RYUHA0_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    if (!check_EmPl()) {
                        ckPlFlagBits &= ~CK_COMBO_TIMER_STOP;
                        plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                    }
                }
            }
        }
        break;
    }
    eff_track_ck();
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

void cPl09::r1_l2AttackBack()
{
    pl_to_normal();
}

/* Three attacks in the air, with the left weapon, the right one and both. The third lifts him up, and so does each
   one that hits or is started on the way down. */
void cPl09::r1_lAttackJump()
{
    int motionNo[] = {MOT_L_ATTACK_JUMP, MOT_L_ATTACK_JUMP + 1, MOT_L_ATTACK_JUMP + 2};

    switch (rno2) {
    case 0: {
        int no = motionNo[attackStep];
        if (attackStep <= 0) /* both the same */
            motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, 0);
        else
            motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_L);
        attackStep++;
        rno2 = 1;
        if (attackStep >= 3) {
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
        u32 seNo = PL_SE_L_ATTACK_JUMP;
        if (attackStep >= 3)
            seNo = GameRnd() % 3 + SE_L_ATTACK_JUMP_3;
        plSeReq3D(PL_SE_BANK_PL, seNo, pos);
        if (attackStep >= 3)
            effect_sys.emi_set(EFF_L_ATTACK_JUMP_3, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        nextAtkOk = 1;
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (attackStep >= 3) {
            zanzouKindSub = 3;
            zanzouKind = 3;
        }
        if (plStatusOld & PL_STATUS_ATK_HIT) {
            speedY = 40.0f * 0.01f;
            gravity = 0.108f;
            plStatus &= ~PL_STATUS_JUMP_D;
            plStatus |= PL_STATUS_JUMP_U;
            kakkuNum = 1;
            nextAtkOk = 1;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatusOld |= PL_STATUS_JUMP_D;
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
            if (attackStep == 3) {
                if (motFramePassCheck(3.0f))
                    chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_BOTH);
                if (motFramePassCheck(22.0f))
                    chain_eff_del();
            }
            eff_track_ck();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            int stat;
            if (attackStep < 3 && nextAtkOk && (stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
            if (!(plStatus & PL_STATUS_JUMP_U) && (plFlag & PLFLG_GROUND))
                setRno12(PL_RNO1_JUMP_LAND, 0);
            copyVec(airMove, unitVec);
            if (Pl_Keyck_jumpD())
                airMove[2] = airSpeed;
        }
        break;
    }
}

/* He stops in the air and comes down with a heavy attack. */
void cPl09::r1_hAttackJump()
{
    switch (rno2) {
    case 0: /* preparing: he stops in the air */
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        attackStep++;
        rno2 = 1;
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
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP_2, pos);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP, pos);
        speedY = -(gravityDef * 10.0f);
        gravity = gravityDef * 3.0f;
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
        copyVec(airMove, unitVec);
        airMove[2] = 2.5f;
        break;
    case 4: /* landing */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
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
            effect_sys.emi_set(EFF_COM_LAND, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (seq & (PL_SEQ_CANCEL_NORM | PL_SEQ_CANCEL_ATK))
            resetAttackStep();
        checkPadChangeAction(&seq);
        break;
    }
    }
}

/* Three attacks while he glides. */
void cPl09::r1_lAttackKakku()
{
    int motionNo[] = {MOT_L_ATTACK_KAKKU, MOT_L_ATTACK_KAKKU + 1, MOT_L_ATTACK_KAKKU + 2};

    plStatus |= PL_STATUS_KAKKU;
    switch (rno2) {
    case 0: {
        motion.setMotion(motionPtr, motionNo[attackStep], NULL, 0, sequencePtr, motionNo[attackStep], 0.0f, 0.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_L);
        attackStep++;
        rno2 = 1;
        u32 seNo;
        if (attackStep < 3)
            seNo = PL_SE_L_ATTACK_JUMP;
        else
            seNo = GameRnd() % 3 + SE_L_ATTACK_JUMP_3;
        plSeReq3D(PL_SE_BANK_PL, seNo, pos);
        nextAtkOk = 1;
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (attackStep >= 3) {
            zanzouKindSub = 0;
            zanzouKind = 0;
        }
        if (plFlag & PLFLG_GROUND) {
            plFlag &= ~PLFLG_AIR;
            setRno12(PL_RNO1_KAKKU_LAND, 0);
            r1_KakkuLand();
            return;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                switch (getPlPadStat(&seq)) {
                case PL_PAD_STAT_L_ATTACK:
                    setRno12(PL_RNO1_L_ATTACK_KAKKU, 0);
                    break;
                case PL_PAD_STAT_L2_ATTACK:
                    setRno12(PL_RNO1_H_ATTACK_KAKKU, 0);
                    break;
                case PL_PAD_STAT_NONE:
                default:
                    setRno12(PL_RNO1_KAKKU, 0);
                    break;
                }
            }
            if (attackStep > 3)
                attackStep = 3;
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            if (attackStep == 3) {
                if (motFramePassCheck(7.0f))
                    chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_R);
                if (motFramePassCheck(32.0f))
                    chain_eff_del();
            }
            eff_track_ck();
            int stat;
            if (attackStep < 3 && nextAtkOk && (stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                setRno12(PL_RNO1_L_ATTACK_KAKKU, 0);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
        }
        break;
    }
}

/* A heavy attack while he glides; it counts as a light one in the air (CPL_ATK_TYPE_JUMP_L). */
void cPl09::r1_hAttackKakku()
{
    zanzouKindSub = 0;
    zanzouKind = 0;
    plStatus |= PL_STATUS_KAKKU;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_H_ATTACK_KAKKU, NULL, 0, sequencePtr, MOT_H_ATTACK_KAKKU, 0.0f, 10.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_L);
        attackStep++;
        rno2 = 1;
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (plFlag & PLFLG_GROUND) {
            plFlag &= ~PLFLG_AIR;
            setRno12(PL_RNO1_KAKKU_LAND, 0);
            r1_KakkuLand();
            return;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                switch (getPlPadStat(&seq)) {
                case PL_PAD_STAT_L_ATTACK:
                    setRno12(PL_RNO1_L_ATTACK_KAKKU, 0);
                    break;
                case PL_PAD_STAT_L2_ATTACK:
                    setRno12(PL_RNO1_H_ATTACK_KAKKU, 0);
                    break;
                case PL_PAD_STAT_NONE:
                default:
                    setRno12(PL_RNO1_KAKKU, 0);
                    break;
                }
            } else {
                if (motFramePassCheck(15.0f))
                    chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_R);
                if (motFramePassCheck(44.0f))
                    chain_eff_del();
            }
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
            eff_track_ck();
        }
        break;
    }
}

/* The same as r1_l2Attack. */
void cPl09::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    zanzouKindSub = 0;
    zanzouKind = 0;
    switch (rno2) {
    case 0: {
        int step = 1;
        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA0_ARM, NULL, NULL, getPartsPtr(PL_PARTS_ELBOW_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                           0);
        effect_sys.emi_set(EFF_RYUHA0_ARM, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                           0);
        ckPlFlagBits |= CK_RYUHA0;
        chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_R);
        if (!check_EmPl()) {
            ckPlFlagBits |= CK_COMBO_TIMER_STOP;
            plFlag |= PLFLG_COMBO_TIMER_STOP;
        }
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~CK_RYUHA0;
                pl_to_normal();
            } else {
                if (motFramePassCheck(30.0f) == 1) {
                    effect_sys.emi_set(EFF_RYUHA0_WEP, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_RYUHA0_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    if (!check_EmPl()) {
                        ckPlFlagBits &= ~CK_COMBO_TIMER_STOP;
                        plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                    }
                }
            }
        }
        break;
    }
    eff_track_ck();
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* He vanishes, moves on unseen for 30 frames, and jumps out with an attack that throws the enemies up. */
void cPl09::r1_Attack_ryuha1()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    switch (rno2) {
    case 0: /* preparing */
        attackStep = 1;
        plPadInputClear();
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        kakkuNum = 1;
        effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA1_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 1: /* at its end he vanishes */
        setDmCnt(2);
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
                timer = 30;
                setPlMotionSpeed(this, 0.0f);
                Hide();
                oba.flag |= cOba::OBA_OFF;
            }
        }
        break;
    case 2: { /* unseen for 30 frames, pushed forward */
        setDmCnt(2);
        Hide();
        motion.moveMotion();
        if (--timer <= 0)
            rno2++;
        MTX mat;
        pushMove[0] = 0.0f;
        pushMove[1] = 0.0f;
        pushMove[2] = 1.0f;
        pushMove[3] = 1.0f;
        sceVu0RotMatrixY(mat, unitMat, ang[1]);
        sceVu0ApplyMatrix(pushMove, mat[0], pushMove);
        break;
    }
    case 3: /* the attack: he jumps out */
        rno2++;
        Show();
        copyVec(airMove, unitVec);
        plFlag |= PLFLG_AIR;
        plStatus |= PL_STATUS_JUMP_U;
        speedY = 1.1f;
        gravity = 2.5f * 0.01f;
        motion.setMotion(motionPtr, MOT_RYUHA1_JUMP, NULL, 0, sequencePtr, MOT_RYUHA1_JUMP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA1_JUMP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA1_JUMP_2, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                           0, 0);
        oba.flag &= ~cOba::OBA_OFF;
        /* fall through */
    case 4: /* at its end he falls */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                setRno12(PL_RNO1_JUMP_D, 0);
                plPadInputClear();
                gravity = gravityDef;
            }
        }
        break;
    }
}

/* A flash of light in front of him that stuns the enemies. */
void cPl09::r1_Attack_ryuha2()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0: {
        int step = 1;
        plPadInputClear();
        rno2 = step;
        attackStep = step;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(5.0f) == 1)
                    effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(30.0f) == 1) {
                    VEC target;
                    setWarpPos(30.0f, ang[1], 10.0f * 0.01f, &pos, &target);
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_SENKO, this, PL_PARTS_ROOT);
                    if (tobiNo >= 0) {
                        TOBI_ATTACK_DATA data;
                        MTX mat;
                        sceVu0RotMatrixY(mat, unitMat, ang[1]);
                        sceVu0TransMatrix(mat, mat, target);
                        data.mat = mat;
                        set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, 1, 3);
                        TobiCtrl.Tobi_Control(tobiNo, mat);
                        TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
                        tobiNo = TOBI_NONE;
                    }
                }
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Just after a hit that he has taken: he fades away, gets some health back, appears in the air above the same
   position and falls down. The fall and the landing hit the enemies. */
void cPl09::r1_Attack_ryuha3()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    setDmCnt(2);
    switch (rno2) {
    case 0: /* fading away */
        plPadInputClear();
        alpha = ALPHA_OPAQUE;
        rno2++;
        attackStep = 1;
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_WAIT, NULL, 0, sequencePtr, PL_MOT_WAIT, 0.0f, 60.0f, 0);
        setPlMotionSpeed(this, 0.0f);
        plFlag &= ~PLFLG_PIYO;
        plStatus |= PL_STATUS_NO_MOVE;
        effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 1: /* until he is invisible */
        plStatus |= PL_STATUS_NO_MOVE | PL_STATUS_ATTACK;
        motion.moveMotion();
        if (alpha > 0x10) {
            alpha -= 0x10;
        } else {
            rno2++;
            timer = 20;
            alpha = 0;
            Hide();
        }
        break;
    case 2: /* unseen for 20 frames; then he gets health back */
        plStatus |= PL_STATUS_NO_MOVE | PL_STATUS_ATTACK;
        Hide();
        motion.moveMotion();
        if (--timer <= 0) {
            VEC start;
            VEC end;
            VEC koten;
            u32 hit;
            rno2++;
            hp = hp + 1000 > initHp ? initHp : hp + 1000;
            pos[1] += 10.0f;
            start = pos;
            end = pos;
            start[1] = pos[1] + 5.0f;
            end[1] -= FLOOR_DEPTH;
            u32 *poly = cAD.HitCheck(hit, start, end, ATARI_GROUND_PL, 0, 0, NULL, NULL);
            if (hit) {
                cAD.getKoten(poly, 0, koten);
                pos[1] = koten[1] + 30.0f;
            }
            plFlag |= PLFLG_AIR;
            plStatus |= PL_STATUS_JUMP_U;
            plStatus &= ~PL_STATUS_JUMP_D;
            speedY = 0.0f;
            gravity = 0.0f;
        }
        break;
    case 3: /* he appears in the air */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        alpha = ALPHA_OPAQUE;
        Show();
        copyVec(airMove, unitVec);
        effect_sys.emi_set(EFF_RYUHA3_APPEAR, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                           0, 0);
        /* fall through */
    case 4:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 5: /* falling */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA3_FALL, NULL, 0, sequencePtr, MOT_RYUHA3_FALL, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP);
        speedY = -gravityDef * 10.0f;
        gravity = gravityDef;
        alpha = ALPHA_OPAQUE;
        Show();
        timer = 0;
        plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
        /* fall through */
    case 6: /* until the ground is reached */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            motion.moveMotion();
            if (timer % 35 == 0)
                effect_sys.emi_set(EFF_RYUHA3_FALL, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (timer % 2 == 0)
                effect_sys.emi_set(EFF_RYUHA3_FALL_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (timer % 15 == 0)
                effect_sys.emi_set(EFF_RYUHA3_FALL_3, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (timer % 6 == 0)
                effect_sys.emi_set(EFF_RYUHA3_FALL_4, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            timer = (timer + 1) % 6300; /* = 35 * 2 * 15 * 6 */
        }
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        break;
    case 7: /* landing */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA3_LAND, NULL, 0, sequencePtr, MOT_RYUHA3_LAND, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA3_LAND, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                           0);
        /* fall through */
    case 8:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* The whirlwind (cPlWep0905). */
void cPl09::r1_Attack_ryuha4()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    switch (rno2) {
    case 0: {
        int step = 1;
        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, 0);
        ckPlFlagBits |= CK_RYUHA4;
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(10.0f)) {
                    effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_L)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
                if (motFramePassCheck(25.0f))
                    effect_sys.emi_set(EFF_RYUHA4_2, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(39.0f))
                    effect_sys.emi_set(EFF_RYUHA4_3, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(40.0f)) {
                    effect_sys.emi_set(EFF_RYUHA4_4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    if (!check_EmPl())
                        effect_sys.emi_set(EFF_RYUHA4_PL, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                                           0);
                }
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* For a while doubles fight at his side (cPlWep0905); as long as they do, hits do twice the damage to him. */
void cPl09::r1_Attack_ryuha5()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA5);
    setDmCnt(2);
    switch (rno2) {
    case 0: {
        int step = 1;
        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA5, NULL, 0, sequencePtr, MOT_RYUHA5, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        ryuha5Time = RYUHA5_TIME;
        ckPlFlagBits |= CK_RYUHA5;
        plCameraReq(0, 0);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(110.0f) == 1)
                    plCameraReq(1, 0);
            }
        }
        break;
    }
}

/* The weapons turn around him on their chains, and the stick moves him; an attack all around ends it. */
void cPl09::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_SP);
    zanzouKindSub = 0;
    zanzouKind = 0;
    switch (rno2) {
    case 0: /* preparing; the weapons hit from frame 45 on */
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        plWep[WEP_BUNSHIN]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        plWep[WEP_BUNSHIN + 1]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        plWep[WEP_BUNSHIN + 2]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plCameraReq(PL_CAMERA_SP_COMBO_START, 0);
        Show();
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                           0, 0);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else {
                if (motFramePassCheck(30.0f) == 1)
                    effect_sys.emi_set(EFF_SP_COMBO_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(45.0f) == 1) {
                    effect_sys.emi_set(EFF_SP_COMBO_3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    plCameraReq(PL_CAMERA_SP_COMBO, 0);
                }
                if (motFramePassCheck(41.0f))
                    chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_BOTH);
                if (motFramePassCheck(45.0f))
                    plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                if (motFramePassCheck(30.0f))
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
            }
        }
        break;
    case 2: /* the weapons turn */
        rno2++;
        timer = SP_COMBO_TIME;
        timer2 = 0;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_SP_COMBO_LOOP, NULL, 0, sequencePtr, MOT_SP_COMBO_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                           0, 0);
        effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
        effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, NULL, plWep[0]->getPartsPtr(1)->worldMat,
                               this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, NULL, plWep[1]->getPartsPtr(1)->worldMat,
                               this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_ZANZOU, NULL, NULL, plWep[0]->getPartsPtr(1)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_ZANZOU, NULL, NULL, plWep[1]->getPartsPtr(1)->worldMat, plWep[1], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_WEP_2, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        chain_eff_del();
        chain_eff_set(motion.motion[MOTION_HALF_0].motionNo, CHAIN_BOTH);
        /* fall through */
    case 3: /* for SP_COMBO_TIME; the stick moves him */
        if (!motStopTimer) {
            motion.moveMotion();
            if (--timer2 <= 0) {
                timer2 = 20;
                plSeReq2D(PL_SE_BANK_PL, SE_SP_COMBO_LOOP, 0, pos);
            }
        }
        if (padBit & PL_PAD_BIT_MOVE) {
            VEC move;
            MTX mat;
            move[0] = 0.0f;
            move[1] = 0.0f;
            move[2] = 1.0f;
            move[3] = 1.0f;
            f32 dir = Ang_mult_late(Sys.pad[PAD_1].worldAngle, ang[1], 1.0f);
            sceVu0RotMatrixY(mat, unitMat, dir);
            sceVu0ApplyMatrix(move, mat[0], move);
            pushMove[0] += move[0];
            pushMove[2] += move[2];
        }
        if (--timer <= 0)
            rno2++;
        break;
    case 4: /* the last attack, all around (frames 0 to 12) */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_SP_COMBO_END, NULL, 0, sequencePtr, MOT_SP_COMBO_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.eff_del(EFF_ZANZOU, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, plWep[0], 0);
        effect_sys.eff_del(EFF_ZANZOU, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[1]->getPartsPtr(1)->worldMat, plWep[1], 0);
        effect_sys.eff_del(EFF_SP_COMBO_WEP_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(0)->worldMat, plWep[0],
                           0);
        effect_sys.eff_del(EFF_SP_COMBO_WEP_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[1]->getPartsPtr(0)->worldMat, plWep[1],
                           0);
        chain_eff_del();
        attackStep++;
        timer = 10;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                sp_end();
                pl_to_normal();
            } else {
                if (motFramePassCheck(10.0f) == 1)
                    Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
                if (motFramePassCheck(0.0f) == 1)
                    effect_sys.emi_set(EFF_SP_COMBO_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (motFramePassCheck(28.0f) == 1)
                    effect_sys.eff_del(EFF_SP_COMBO_HAND, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0);
                if (motFramePassCheck(35.0f) == 1)
                    effect_sys.eff_del(EFF_SP_COMBO_3, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
                if (motFramePassCheck(102.0f))
                    effect_sys.emi_set(EFF_SP_COMBO_END_2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            if (frame >= 0.0f && frame <= 12.0f) {
                ATK_CK_WORK work;
                VEC center;
                VEC to;
                /* timer is the radius here: it grows by 2 every frame */
                center[0] = 0.0f;
                center[1] = 10.0f;
                center[2] = 0.0f;
                center[3] = 1.0f;
                sceVu0ApplyMatrix(center, getWMat2()[0], center);
                pl_AttackCk(&work, timer / 10.0f * 10.0f, center, center, CPL_ATK_TYPE_SP, 2, 10);
                timer += 2;
            }
        }
        if (motFramePassCheck(10.0f) == 1)
            Flg_on(Sys.stopFlag, STOP_ENEMY);
        if (motFramePassCheck(103.0f) == 1)
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        break;
    }
    eff_track_ck();
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

void cPl09::sp_end()
{
    set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
    plWep[WEP_BUNSHIN]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_L);
    plWep[WEP_BUNSHIN + 1]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_L);
    plWep[WEP_BUNSHIN + 2]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_L);
    effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
    effect_sys.eff_del(EFF_COM_SP_COMBO_BODY, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
    resetEvtCam();
    plSpComboEndProc();
}

/* Which weapons hit in this frame; in special attack 4 always the left one. */
void cPl09::setDefaultWepAttack(u8 no)
{
    switch (nowAttackType) {
    case CPL_ATK_TYPE_RYUHA4:
        plWep[1]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_L:
    default:
        for (u16 i = 0; i < (u32)defaultWepNum; i++) {
            if (plWep[i]->wepNo == no)
                plWep[i]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        }
        break;
    }
}

/* The button of the special attack together with R1. */
int cPl09::cPl09_Keyck_ryuha3_0()
{
    if ((padBitTrg & get_RyuhaBatton(RYUHA3)) && (padBit & PL_PAD_BIT_R1))
        return 1;
    return 0;
}

void cPl09::setShadowDisp(u8 on)
{
    MTX mat;
    cParts *parts;

    sceVu0UnitMatrix(mat);
    parts = getPartsPtr(jntNo[CPL_JNT_TBL_ROOT]);
    effect_sys.eff_disp(on, PL_EFF_KAGE_BODY, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
    parts = getPartsPtr(jntNo[CPL_JNT_TBL_ROOT]);
    effect_sys.eff_disp(on, PL_EFF_KAGE_BODY_2, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
    parts = getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_L]);
    effect_sys.eff_disp(on, PL_EFF_KAGE_LIMB, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
    parts = getPartsPtr(jntNo[CPL_JNT_TBL_ELBOW_L]);
    effect_sys.eff_disp(on, PL_EFF_KAGE_LIMB, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
    parts = getPartsPtr(jntNo[CPL_JNT_TBL_WRIST_L]);
    effect_sys.eff_disp(on, PL_EFF_KAGE_LIMB, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
    parts = getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_R]);
    effect_sys.eff_disp(on, PL_EFF_KAGE_LIMB, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
    parts = getPartsPtr(jntNo[CPL_JNT_TBL_FOOT_R]);
    effect_sys.eff_disp(on, PL_EFF_KAGE_LIMB, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
    parts = getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_L]);
    effect_sys.eff_disp(on, PL_EFF_KAGE_LIMB, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
    parts = getPartsPtr(PL_PARTS_KNEE_L);
    effect_sys.eff_disp(on, PL_EFF_KAGE_LIMB, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
    parts = getPartsPtr(PL_PARTS_KNEE_R);
    effect_sys.eff_disp(on, PL_EFF_KAGE_LIMB, cEFF_SYSTEM::EFF_KIND_0, parts->worldMat, this);
}

/* The trails of the weapons, when the sequence asks for them. */
void cPl09::eff_track_ck()
{
    u16 i;
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;

    if (seq & SEQ_TRACK_R) {
        for (i = 0; i < (u32)defaultWepNum; i++) {
            if (plWep[i]->wepNo == 0)
                effect_sys.emi_set(EFF_ZANZOU_4, NULL, NULL, plWep[i]->getPartsPtr(0)->worldMat, plWep[i],
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, cEFF_SYSTEM::EMI_SET_KEEP, 2);
        }
    }
    if (seq & SEQ_TRACK_L) {
        for (i = 0; i < (u32)defaultWepNum; i++) {
            if (plWep[i]->wepNo != 0)
                effect_sys.emi_set(EFF_ZANZOU_4, NULL, NULL, plWep[i]->getPartsPtr(0)->worldMat, plWep[i],
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, cEFF_SYSTEM::EMI_SET_KEEP, 2);
        }
    }
}

void cPl09::chain_eff_set(u32 motionNo, u8 side)
{
    chainMotNo = motionNo;
    ckPlFlagBits |= CK_CHAIN;
    switch (side) {
    case CHAIN_R:
        effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, NULL, plWep[0]->getPartsPtr(0)->worldMat,
                               this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case CHAIN_L:
        effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, NULL, plWep[1]->getPartsPtr(0)->worldMat,
                               this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case CHAIN_BOTH:
        effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, NULL, plWep[0]->getPartsPtr(0)->worldMat,
                               this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, NULL, plWep[1]->getPartsPtr(0)->worldMat,
                               this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    }
}

void cPl09::chain_eff_del()
{
    ckPlFlagBits &= ~CK_CHAIN;
    effect_sys.eff_del(EFF_CHAIN, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0);
    effect_sys.eff_del(EFF_CHAIN, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0);
}

/* Special attack 3 never starts with its button alone: plCk() does it. 4 and 5 cannot start again while they last. */
int cPl09::plRyuhaOkCk(u8 no)
{
    switch (no) {
    case RYUHA4:
        if (ck_PlFlag(CK_RYUHA4))
            return 0;
        break;
    case RYUHA5:
        if (ck_PlFlag(CK_RYUHA5))
            return 0;
        break;
    case RYUHA3:
        return 0;
    }
    return 1;
}
