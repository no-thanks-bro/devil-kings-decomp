/* Kasuga ("Venus" in the English texts), a ninja: throws two large shurikens on chains, glides below a bird, vanishes and
   fights with three doubles of herself. */
#include "cObj.h"
#include "cPl15.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cPlWep1500.h"
#include "cPlWep1505.h"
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
    MOT_RYUHA5 = 180,
    MOT_L2_ATTACK_BACK = 199, /* + 2 * attackStep: the way back of the first seven attacks */
    MOT_L2_ATTACK = 200 /* eight of them, every second number */
};

/* The effects */
enum
{
    EFF_RYUHA1 = 0x2CA,
    EFF_RYUHA1_MOGURI = 0x2CB, /* a red ring on the ground above the player while she digs */
    EFF_RYUHA1_MOGURI_2 = 0x2CC,
    EFF_RYUHA1_JUMP = 0x2CD,
    EFF_RYUHA2 = 0x2D0,
    EFF_RYUHA3 = 0x2D2,
    EFF_RYUHA3_APPEAR = 0x2D3,
    EFF_RYUHA3_FALL = 0x2D4,
    EFF_RYUHA3_LAND = 0x2D5,
    EFF_NO_RYUHA3 = 0x2D6, /* the player wanted to vanish and could not */
    EFF_CHAIN = 0x2D7,     /* between the hand and the weapon */
    EFF_ZANZOU = 0x2D8,    /* a red ring around the weapon */
    EFF_RYUHA0_WEP = 0x2D9,
    EFF_RYUHA0 = 0x2DA,
    EFF_RYUHA0_LOOP = 0x2DB,
    EFF_RYUHA0_END = 0x2DC,
    EFF_RYUHA4 = 0x33E,
    EFF_RYUHA4_WRIST = 0x33F,
    EFF_SP_COMBO_2 = 0x341,
    EFF_SP_COMBO_LOOP_2 = 0x342,
    EFF_SP_COMBO_END_3 = 0x343,
    EFF_SP_COMBO_END = 0x344,
    EFF_GROUND_HIT = 0x34C,
    EFF_GROUND_HIT_WATER = 0x34D,
    EFF_L_ATTACK_KICK = 0x34E,
    EFF_L_ATTACK_KICK_2 = 0x34F,
    EFF_WEP2 = 0x370,
    EFF_RYUHA5_WRIST = 0x3A3,
    EFF_RYUHA5 = 0x3A4,
    EFF_RYUHA5_END = 0x3A5,
    EFF_SP_COMBO_END_2 = 0x3A7,
    EFF_L_ATTACK_JUMP_3 = 0x3A8,
    EFF_RYUHA5_2 = 0x3B0,
    EFF_WEP4 = 0x3E9,
    EFF_WEP5 = 0x3FE,
    EFF_L2_ATTACK_8 = 0x4E9,
    EFF_L2_ATTACK_7 = 0x4EA,
    EFF_L2_ATTACK_6 = 0x4EB,
    EFF_L2_ATTACK_5 = 0x4EC,
    EFF_L2_ATTACK_4 = 0x4ED,
    EFF_L2_ATTACK_2 = 0x4EE, /* also of the third attack */
    EFF_L2_ATTACK_1 = 0x4EF
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_WAIT = 5,
    SE_SP_COMBO_LOOP = 11,
    SE_L_ATTACK_JUMP_3 = 41 /* one of three */
};

/* The player's own bits of the sequences (the common ones: PL_SEQ) */
enum
{
    SEQ_TRACK_R = 0x2000000,
    SEQ_TRACK_L = 0x4000000,
    SEQ_CHAIN_R = 0x8000000,
    SEQ_CHAIN_L = 0x10000000,
    SEQ_NO_WEP_EFF = 0x40000000
};

enum
{
    RYUHA3 = 3,              /* the special attack in which the player vanishes */
    RYUHA4 = 4,              /* the whirlwind */
    RYUHA5 = 5,              /* the pieces of armour */
    ARMOR_TIME = 900,        /* duration in frames */
    SP_COMBO_TIME = 210,
    HIT_RYUHA3_TIME = 10,
    EVENT_7D2 = 0x7D2        /* cPl::plEventFileCode: the cutscene in which the player makes no sound while standing */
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

cPl15::cPl15()
{
}

cPl15::~cPl15()
{
}

/* Besides the two shurikens: the three doubles (WEP_KAGE), the bird (WEP_WING), and pieces of armour if special attack 5
   is equipped. */
void cPl15::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;
    cPlWep1505 *kage;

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
    get_pPlWep()[WEP_KAGE] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL15_KAGE, isEmPl));
    plWep[WEP_KAGE]->zanzouOn = 0;
    plWep[WEP_KAGE]->wepNo = 0;
    kage = dynamic_cast<cPlWep1505 *>(get_pPlWep()[WEP_KAGE]);
    kage->kageNo = 0;
    get_pPlWep()[WEP_KAGE + 1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL15_KAGE, isEmPl));
    plWep[WEP_KAGE + 1]->zanzouOn = 0;
    plWep[WEP_KAGE + 1]->wepNo = 1;
    kage = dynamic_cast<cPlWep1505 *>(get_pPlWep()[WEP_KAGE + 1]);
    kage->kageNo = 1;
    get_pPlWep()[WEP_KAGE + 2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL15_KAGE, isEmPl));
    plWep[WEP_KAGE + 2]->zanzouOn = 0;
    plWep[WEP_KAGE + 2]->wepNo = 1;
    kage = dynamic_cast<cPlWep1505 *>(get_pPlWep()[WEP_KAGE + 2]);
    kage->kageNo = 2;
    get_pPlWep()[WEP_WING] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL15_07, isEmPl));
    plWep[WEP_WING]->zanzouOn = 0;
    plWep[WEP_WING]->wepNo = 0;
    for (u16 i = 0; i < RYUHA_USE_MAX; i++) {
        if (ryuhaNo[i] == RYUHA5) {
            for (u16 j = 0; j < ARMOR_MAX; j++) {
                get_pPlWep()[WEP_ARMOR + j] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL15_ARMOR, isEmPl));
                plWep[WEP_ARMOR + j]->zanzouOn = 0;
                plWep[WEP_ARMOR + j]->subKind = 1;
                cPlWep1500 *armor = dynamic_cast<cPlWep1500 *>(plWep[WEP_ARMOR + j]);
                armor->armorNo = j;
            }
        }
    }
}

/* Where her attacks differ from what commonInitialize() has set. Special attack 4, the whirlwind, hits allies too, but
   without damage; the special attacks 2 and 3 stun. */
void cPl15::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 2;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA2][0] |= ATK_CK_WORK::ATK_FLAG_PIYO;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_RYUHA3][0] |= ATK_CK_WORK::ATK_FLAG_PIYO;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (emflg & EMFLG_ENEMY)
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        else
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
    }
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][6] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_L][2] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_L2][7] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_HIKIYOSE;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA5][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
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
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    kakkuOk = 1;
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
}

void cPl15::Release()
{
    commonRelease();
}

/* Every frame: the end of special attack 0 and of the pieces of armour, and special attack 3, which only starts here. */
void cPl15::plCk()
{
    if (ck_PlFlag(CK_RYUHA0) == 1 && !((plStatusOld & PL_STATUS_RYUHA) && nowAttackType == CPL_ATK_TYPE_RYUHA0)) {
        ckPlFlagBits &= ~CK_RYUHA0;
        effect_sys.eff_del(EFF_RYUHA0_WEP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(1)->worldMat, plWep[0], 0);
        effect_sys.eff_del(EFF_RYUHA0_END, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0);
        effect_sys.eff_del(EFF_RYUHA0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0);
        effect_sys.eff_del(EFF_RYUHA0_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0);
    }
    if (ck_PlFlag(CK_COMBO_TIMER_STOP) &&
        (nowDamage > 0 || rno1 == PL_RNO1_SP_PREPARE || rno1 == PL_RNO1_SP_COMBO)) {
        ckPlFlagBits &= ~CK_COMBO_TIMER_STOP;
        plFlag &= ~PLFLG_COMBO_TIMER_STOP;
    }
    if (!(emflg & EMFLG_DIE) && !((plStatusOld & PL_STATUS_RYUHA) && nowAttackType == CPL_ATK_TYPE_RYUHA3))
        alpha = ALPHA_OPAQUE;
    if (nowDamage)
        hitRyuha3Time = HIT_RYUHA3_TIME;
    else if (hitRyuha3Time > 0)
        hitRyuha3Time--;
    /* Just hit, the player can vanish; otherwise there is only a sound and an effect */
    if (rno1 != PL_RNO1_EVENT && cPl15_Keyck_ryuha3_0() == 1) {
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
    if (ckPlFlagBits & CK_ARMOR) {
        if (!((plStatusOld & PL_STATUS_RYUHA) && nowAttackType == CPL_ATK_TYPE_RYUHA5) && --armorTime <= 0) {
            armorNum = 0;
            ckPlFlagBits &= ~CK_ARMOR;
        }
        if (ckPlFlagBits & CK_ARMOR)
            set_SpStatData_1(SP_STAT_NO_GAUGE_ADD, 0.0f);
    }
    if (plEventFileCode != EVENT_7D2 && motion.motion[MOTION_HALF_0].motionNo == PL_MOT_WAIT &&
        motFramePassCheck(146.0f) == 1)
        plSeReq3D(PL_SE_BANK_PL, SE_WAIT, pos);
    if (rno1 == PL_RNO1_WAIT || (plFlag & PLFLG_UMA)) { /* both branches are the same */
        zanzouKindSub = 0;
        zanzouKind = 0;
    } else {
        zanzouKindSub = 0;
        zanzouKind = 0;
    }
}

/* The trails of the weapons and their chains, when the sequence asks for them. The effect of each weapon is on as
   long as the player is visible, that of the left one not while she glides; in a cutscene they have their own flags. */
void cPl15::seqFreeChk(u32 seq)
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (!(plStatus & PL_STATUS_RYUHA) || nowAttackType != CPL_ATK_TYPE_RYUHA1)
        oba.flag &= ~cOba::OBA_OFF;
    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (seq & SEQ_TRACK_R)
        effect_sys.emi_set(EFF_ZANZOU, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0, kind, 0, group);
    if (seq & SEQ_TRACK_L)
        effect_sys.emi_set(EFF_ZANZOU, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0, kind, 0, group);
    if (seq & SEQ_CHAIN_R) {
        if (!(ckPlFlagBits & CK_CHAIN_R)) {
            effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, NULL,
                                   plWep[0]->getPartsPtr(0)->worldMat, this, 0, kind, 0, group);
            ckPlFlagBits |= CK_CHAIN_R;
        }
    } else if (ckPlFlagBits & CK_CHAIN_R) {
        ckPlFlagBits &= ~CK_CHAIN_R;
        effect_sys.eff_del(EFF_CHAIN, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0);
    }
    if (seq & SEQ_CHAIN_L) {
        if (!(ckPlFlagBits & CK_CHAIN_L)) {
            effect_sys.emi_set_tnd(EFF_CHAIN, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, NULL,
                                   plWep[1]->getPartsPtr(0)->worldMat, this, 0, kind, 0, group);
            ckPlFlagBits |= CK_CHAIN_L;
        }
    } else if (ckPlFlagBits & CK_CHAIN_L) {
        ckPlFlagBits &= ~CK_CHAIN_L;
        effect_sys.eff_del(EFF_CHAIN, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0);
    }
    if (check_EmPl()) {
        if ((emflg & EMFLG_DIE_EVENT) && (ckPlFlagBits & CK_WEP_EFF_L))
            AttrWepEffDel(CK_WEP_EFF_L);
        if ((emflg & EMFLG_DIE_EVENT) && (ckPlFlagBits & CK_WEP_EFF_R))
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
void cPl15::AttrWepEffSet(u32 flag)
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

void cPl15::AttrWepEffDel(u32 flag)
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

void cPl15::r0_init()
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

/* A combo of eight attacks; the fourth and the fifth hit with the right foot, the sixth with the body, the others with the weapons. */
void cPl15::r1_lAttack()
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
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            switch (attackStep) {
            case 4:
                if (frame >= 17.0f && frame <= 22.0f) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldPos;
                    sceVu0ApplyMatrix(oldPos, getPartsPtr(PL_PARTS_FOOT_R)->get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getPartsPtr(PL_PARTS_FOOT_R)->getWMat2()[0], atkPos);
                    pl_AttackCk(&work, 8.0f, atkPos, oldPos, CPL_ATK_TYPE_L, attackStep, 10);
                }
                if (motFramePassCheck(16.0f))
                    effect_sys.emi_set(EFF_L_ATTACK_KICK, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                break;
            case 5:
                if (frame >= 5.0f && frame <= 16.0f) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldPos;
                    sceVu0ApplyMatrix(oldPos, getPartsPtr(PL_PARTS_FOOT_R)->get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getPartsPtr(PL_PARTS_FOOT_R)->getWMat2()[0], atkPos);
                    pl_AttackCk(&work, 8.0f, atkPos, oldPos, CPL_ATK_TYPE_L, attackStep, 10);
                }
                if (motFramePassCheck(6.0f))
                    effect_sys.emi_set(EFF_L_ATTACK_KICK_2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                break;
            case 6:
                if (frame >= 23.0f && frame <= 35.0f) {
                    ATK_CK_WORK work;
                    VEC atkPos = {0.0f, 10.0f, 0.0f, 1.0f};
                    VEC oldPos;
                    sceVu0ApplyMatrix(oldPos, get_oldLMat()[0], atkPos);
                    sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                    pl_AttackCk(&work, 8.0f, atkPos, oldPos, CPL_ATK_TYPE_L, attackStep, 10);
                }
                if (motFramePassCheck(23.0f))
                    effect_sys.emi_set(EFF_L_ATTACK_KICK, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                break;
            }
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        }
        break;
    }
}

void cPl15::r1_lAttackBack()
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

/* When and from which joint the shots of the second attack start */
struct L2_SHOT
{
    f32 frame;  /* 0x0: negative after the last one */
    u8 partsNo; /* 0x4 */
};

/* A combo of eight attacks; in each of them two to eight shots fly straight ahead, the weapons themselves do not hit. */
void cPl15::r1_l2Attack()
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
            int nowMotionNo = motion.motion[MOTION_HALF_0].motionNo;
            if (nowMotionNo == MOT_L2_ATTACK && motFramePassCheck(17.0f))
                effect_sys.emi_set(EFF_L2_ATTACK_1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if ((nowMotionNo == MOT_L2_ATTACK + 2 && motFramePassCheck(20.0f)) ||
                (nowMotionNo == MOT_L2_ATTACK + 4 && motFramePassCheck(25.0f)))
                effect_sys.emi_set(EFF_L2_ATTACK_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (nowMotionNo == MOT_L2_ATTACK + 6 && motFramePassCheck(30.0f))
                effect_sys.emi_set(EFF_L2_ATTACK_4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (nowMotionNo == MOT_L2_ATTACK + 8 && motFramePassCheck(18.0f))
                effect_sys.emi_set(EFF_L2_ATTACK_5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (nowMotionNo == MOT_L2_ATTACK + 10 && motFramePassCheck(13.0f))
                effect_sys.emi_set(EFF_L2_ATTACK_6, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (nowMotionNo == MOT_L2_ATTACK + 12 && motFramePassCheck(10.0f))
                effect_sys.emi_set(EFF_L2_ATTACK_7, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (nowMotionNo == MOT_L2_ATTACK + 14 && motFramePassCheck(20.0f))
                effect_sys.emi_set(EFF_L2_ATTACK_8, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            L2_SHOT shot1[] = {{16.0f, PL_PARTS_WRIST_L}, {18.0f, PL_PARTS_WRIST_R}, {-1.0f, 0}};
            L2_SHOT shot2[] = {{20.0f, PL_PARTS_WRIST_R}, {20.0f, PL_PARTS_WRIST_L}, {-1.0f, 0}};
            L2_SHOT shot3[] = {{27.0f, PL_PARTS_WRIST_R}, {28.0f, PL_PARTS_WRIST_R}, {29.0f, PL_PARTS_WRIST_R}, {-1.0f, 0}};
            L2_SHOT shot4[] = {{30.0f, PL_PARTS_WRIST_L}, {31.0f, PL_PARTS_WRIST_L}, {32.0f, PL_PARTS_WRIST_L}, {-1.0f, 0}};
            L2_SHOT shot5[] = {{20.0f, PL_PARTS_WRIST_R}, {20.0f, PL_PARTS_WRIST_L}, {-1.0f, 0}};
            L2_SHOT shot6[] = {{15.0f, PL_PARTS_WRIST_R}, {15.0f, PL_PARTS_WRIST_L}, {15.0f, PL_PARTS_WRIST_L}, {-1.0f, 0}};
            L2_SHOT shot7[] = {{9.0f, PL_PARTS_WRIST_R}, {9.0f, PL_PARTS_WRIST_L}, {9.0f, PL_PARTS_WRIST_L}, {-1.0f, 0}};
            L2_SHOT shot8[] = {{26.0f, PL_PARTS_WRIST_L}, {26.0f, PL_PARTS_WRIST_L}, {27.0f, PL_PARTS_WRIST_L}, {28.0f, PL_PARTS_WRIST_L}, {29.0f, PL_PARTS_WRIST_L},
                               {30.0f, PL_PARTS_WRIST_L}, {31.0f, PL_PARTS_WRIST_L}, {31.0f, PL_PARTS_WRIST_L}, {-1.0f, 0}};
            L2_SHOT *shotTbl[] = {shot1, shot2, shot3, shot4, shot5, shot6, shot7, shot8};
            for (u16 i = 0; i < 8; i++) {
                L2_SHOT *shot = shotTbl[attackStep - 1];
                f32 frame = shot[i].frame;
                if (frame < 0.0f)
                    break;
                if (motFramePassCheck(frame)) {
                    TOBI_ATTACK_DATA data;
                    data.mat = getPartsPtr(shot[i].partsNo)->worldMat[0];
                    set_plAtkWork(&data.atk, 5.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 3);
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_STRAIGHT, this, shot[i].partsNo);
                    if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                        TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(shot[i].partsNo)->worldMat[0]);
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                    }
                    tobiNo = TOBI_NONE;
                }
            }
        }
        break;
    }
}

void cPl15::r1_l2AttackBack()
{
    u32 motionNo;

    switch (rno2) {
    case 0:
        resetWepMove();
        motionNo = MOT_L2_ATTACK_BACK + attackStep * 2;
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

/* Three attacks in the air: with the left weapon, the right one and both; the third lifts the player up, and so does each one that hits. */
void cPl15::r1_lAttackJump()
{
    int motionNo[] = {MOT_L_ATTACK_JUMP, MOT_L_ATTACK_JUMP + 1, MOT_L_ATTACK_JUMP + 2};

    switch (rno2) {
    case 0: {
        int no = motionNo[attackStep];
        if (attackStep <= 0) /* both branches are the same */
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
            zanzouKindSub = 0;
            zanzouKind = 0;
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
                if (motFramePassCheck(5.0f)) { /* nothing happens at this frame */
                }
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            int stat;
            if (attackStep < 3 && nextAtkOk && (stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
            if (plFlag & PLFLG_GROUND)
                setRno12(PL_RNO1_JUMP_LAND, 0);
            copyVec(airMove, unitVec);
            if (Pl_Keyck_jumpD())
                airMove[2] = airSpeed;
        }
        break;
    }
}

/* The player stops in the air and falls down with a heavy attack. */
void cPl15::r1_hAttackJump()
{
    switch (rno2) {
    case 0: /* preparing: the player stops in the air */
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

/* Three attacks with the right weapon while the player glides. */
void cPl15::r1_lAttackKakku()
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
                if (motFramePassCheck(8.0f)) { /* nothing happens at this frame */
                }
            }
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

/* A heavy attack with the right weapon while the player glides; it counts as a light one in the air (CPL_ATK_TYPE_JUMP_L). */
void cPl15::r1_hAttackKakku()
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
            }
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_H);
            if (motFramePassCheck(12.0f)) { /* nothing happens at this frame */
            }
        }
        break;
    }
}

/* Throws the right weapon on its chain and pulls the enemies in. */
void cPl15::r1_Attack_ryuha0()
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
        ckPlFlagBits |= CK_RYUHA0;
        timer = 0;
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
                    if (!check_EmPl()) {
                        ckPlFlagBits &= ~CK_COMBO_TIMER_STOP;
                        plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                    }
                }
                if (motFramePassCheck(80.0f))
                    effect_sys.emi_set(EFF_RYUHA0_END, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                f32 frame = motion.motion[MOTION_HALF_0].frame;
                if (frame <= 20.0f)
                    effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                if (frame >= 30.0f && frame <= 80.0f) {
                    timer %= 2;
                    if (timer == 0)
                        effect_sys.emi_set(EFF_RYUHA0_LOOP, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    timer++;
                }
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* The player digs herself in, moves on unseen for 30 frames, and jumps out with an attack that throws the enemies up. */
void cPl15::r1_Attack_ryuha1()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    switch (rno2) {
    case 0: /* digging in */
        attackStep = 1;
        plPadInputClear();
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        kakkuNum = 1;
        effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        kageDispSet(0);
        timer2 = -1;
        /* fall through */
    case 1: /* at its end the player is invisible */
        setDmCnt(2);
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
                timer = 30;
                setPlMotionSpeed(this, 0.0f);
                Hide();
                oba.flag |= cOba::OBA_OFF;
            } else {
                if (motFramePassCheck(10.0f))
                    timer2 = 0;
                moguri_eff_set();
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
        moguri_eff_set();
        break;
    }
    case 3: /* the attack: the player jumps out */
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
        kageDispSet(1);
        oba.flag &= ~cOba::OBA_OFF;
        /* fall through */
    case 4: /* at its end the player falls */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END ||
                motion.motion[MOTION_HALF_0].frame >= 110.0f) {
                setRno12(PL_RNO1_JUMP_D, 0);
                plPadInputClear();
                gravity = gravityDef;
            }
        }
        break;
    }
}

/* The ground above the player while she digs; timer2 is below 0 until these effects start. */
void cPl15::moguri_eff_set()
{
    if (timer2 >= 0) {
        timer2 %= 12;
        if (timer2 == 0)
            effect_sys.emi_set(EFF_RYUHA1_MOGURI, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA1_MOGURI_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer2++;
    }
}

/* A flash of light in front of the player that stuns the enemies and cannot be guarded. */
void cPl15::r1_Attack_ryuha2()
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
        effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(30.0f) == 1) {
                    VEC target;
                    setWarpPos(30.0f, ang[1], 10.0f * 0.01f, &pos, &target);
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_SENKO_2, this, PL_PARTS_ROOT);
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

/* Used right after being hit (plCk): the player fades away, gets some health back, appears above the place and falls
   down; the fall hits, and the landing up to frame 10. */
void cPl15::r1_Attack_ryuha3()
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
        effect_sys.emi_set(EFF_RYUHA3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 1: /* until the player is invisible */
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
    case 2: /* unseen for 20 frames; then the player gets health back */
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
    case 3: /* the player appears in the air */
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
        }
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        } else {
            timer %= 6;
            if (timer == 0)
                effect_sys.emi_set(EFF_RYUHA3_FALL, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            timer++;
        }
        break;
    case 7: /* landing */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA3_LAND, NULL, 0, sequencePtr, MOT_RYUHA3_LAND, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        effect_sys.emi_set(EFF_RYUHA3_LAND, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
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

/* Makes a whirlwind that moves forward for 120 frames (cPlWep1505). */
void cPl15::r1_Attack_ryuha4()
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
        effect_sys.emi_set(EFF_RYUHA4_WRIST, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                           0);
        effect_sys.emi_set(EFF_RYUHA4_WRIST, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                           0);
        ckPlFlagBits |= CK_RYUHA4;
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            }
            if (motFramePassCheck(45.0f))
                effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* For a while pieces of armour move with the player and hurt the enemies they touch (cPlWep1500). */
void cPl15::r1_Attack_ryuha5()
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
        ckPlFlagBits &= ~CK_ARMOR;
        armorNum = 0;
        motion.setMotion(motionPtr, MOT_RYUHA5, NULL, 0, sequencePtr, MOT_RYUHA5, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 1: /* only right after case 0 */
        rno2++;
        /* fall through */
    case 2: /* at frame 2 the player gets the armour */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            if (motFramePassCheck(2.0f)) {
                armorNum = ARMOR_MAX;
                armorTime = ARMOR_TIME;
                ckPlFlagBits |= CK_ARMOR;
            }
            if (motFramePassCheck(43.0f)) {
                effect_sys.emi_set(EFF_RYUHA5_WRIST, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_R)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_RYUHA5_WRIST, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motFramePassCheck(70.0f)) {
                effect_sys.emi_set(EFF_RYUHA5, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                                   0, 0);
                effect_sys.emi_set(EFF_RYUHA5_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motFramePassCheck(110.0f))
                effect_sys.emi_set(EFF_RYUHA5_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* The player's weapons and her three doubles (cPlWep1505) attack all around her, and the stick moves her; an attack all around ends it. */
void cPl15::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_SP);
    zanzouKindSub = 0;
    zanzouKind = 0;
    switch (rno2) {
    case 0: /* preparing; the weapons already hit from frame 45 on */
        plPadInputClear();
        rno2++;
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        plWep[WEP_KAGE]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        plWep[WEP_KAGE + 1]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        plWep[WEP_KAGE + 2]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_SP);
        resetWepMove();
        Show();
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_SP_COMBO_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO_BODY_2, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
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
                if (motFramePassCheck(45.0f))
                    plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                if (motFramePassCheck(30.0f))
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
            }
        }
        break;
    case 2: /* the attacks with the doubles */
        rno2++;
        timer = SP_COMBO_TIME;
        timer2 = 0;
        timer3 = 0;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_SP_COMBO_LOOP, NULL, 0, sequencePtr, MOT_SP_COMBO_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                           0, 0);
        effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
        /* fall through */
    case 3: /* for SP_COMBO_TIME; the stick moves the player */
        if (!motStopTimer) {
            motion.moveMotion();
            timer2 %= 3;
            if (timer2 == 0)
                effect_sys.emi_set(EFF_SP_COMBO_LOOP_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            timer2++;
            if (--timer3 <= 0) {
                timer3 = 20;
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
    case 4: /* the last attack, all around, wider every frame */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, MOT_SP_COMBO_END, NULL, 0, sequencePtr, MOT_SP_COMBO_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_SP_COMBO_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_COMBO_END_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer = 10;
        attackStep++;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                sp_end();
                pl_to_normal();
            }
            if (motFramePassCheck(10.0f) == 1)
                Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
            if (motFramePassCheck(102.0f))
                effect_sys.emi_set(EFF_SP_COMBO_END_3, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            if (frame >= 0.0f && frame <= 12.0f) {
                ATK_CK_WORK work;
                VEC center;
                VEC to; /* not used */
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
        if (motFramePassCheck(102.0f) == 1)
            Flg_off(Sys.stopFlag, STOP_ENEMY);
        break;
    }
}

void cPl15::sp_end()
{
    set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
    plWep[WEP_KAGE]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_L);
    plWep[WEP_KAGE + 1]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_L);
    plWep[WEP_KAGE + 2]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_L);
    effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
    effect_sys.eff_del(EFF_COM_SP_COMBO_BODY_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
    resetEvtCam();
    plSpComboEndProc();
}

/* Which weapons hit in this frame; in special attack 4 always the left one. */
void cPl15::setDefaultWepAttack(u8 no)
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

/* Whether the button of the special attack is pressed together with R1. */
int cPl15::cPl15_Keyck_ryuha3_0()
{
    if ((padBitTrg & get_RyuhaBatton(RYUHA3)) && (padBit & PL_PAD_BIT_R1))
        return 1;
    return 0;
}

/* Special attack 3 never starts with its button alone: plCk() starts it. */
int cPl15::plRyuhaOkCk(u8 no)
{
    switch (no) {
    case RYUHA4:
        if (ck_PlFlag(CK_RYUHA4))
            return 0;
        break;
    case RYUHA3:
        return 0;
    case RYUHA5:
        if (armorNum)
            return 0;
        break;
    }
    return 1;
}
