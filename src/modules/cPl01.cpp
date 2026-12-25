/* Masamune ("Azure Dragon" in the English texts): fights with one sword and, for a limited time, with six at once (roku). */
#include "cObj.h"
#include "cPl01.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cPlWep0100.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "caplib.h"
#include "global.h"
#include "main.h"

/* The effects */
enum
{
    EFF_L_ATTACK_8_WATER = 0x1A7,
    EFF_L_ATTACK_8 = 0xEE,
    EFF_ROKU_L_ATTACK = 0xDE,
    EFF_RYUHA0 = 0xD6,
    EFF_ROKU_RENDA_R = 0xDB,
    EFF_ROKU_RENDA_L = 0xDC,
    EFF_RYUHA2 = 0xDD,
    EFF_RYUHA2_HAND = 0xE0,
    EFF_ROKU_HAND = 0xE1,
    EFF_ROKU = 0xE2,
    EFF_RYUHA2_2 = 0xE6,
    EFF_RYUHA2_WEP = 0xE7,
    EFF_RYUHA1_PARTS = 0xE8,
    EFF_ROKU_WAIT_PARTS = 0xEA,
    EFF_RYUHA4_WEP_2 = 0xEB,
    EFF_RYUHA4_BEAM = 0xEC,
    EFF_RYUHA4_WEP = 0xED,
    EFF_RYUHA1 = 0xEF,
    EFF_GROUND_HIT = 0x1AD,
    EFF_WEP4 = 0x1E8,
    EFF_ROKU_END = 0x1F3,
    EFF_GROUND_HIT_WATER = 0x20E,
    EFF_ROKU_WAIT = 0x241,
    EFF_RYUHA4_END = 0x246,
    EFF_ROKU_EMPL = 0x271, /* in place of EFF_ROKU when the AI controls him */
    EFF_WEP5 = 0x351,
    EFF_WEP2 = 0x4AF,
    EFF_L2_ATTACK_4 = 0x4D6,
    EFF_L2_ATTACK_8 = 0x4D7,
    EFF_L2_ATTACK_7 = 0x4D8,
    EFF_L2_ATTACK_PARTS = 0x4DA
};

/* The player's own bits of the sequences (the common ones: PL_SEQ) */
enum
{
    SEQ_FOOT_R_EFF = 0x2000000,
    SEQ_FOOT_L_EFF = 0x4000000
};

/* rno2 of the combo with six swords (r1_l2Attack, r1_Attack_ryuha3). From the first to the second of these values it cannot be cancelled. */
enum
{
    ROKU_RENDA_START = 10,
    ROKU_RENDA_ATTACK = 13
};

/* A cutscene in which his weapon has its effect */
enum
{
    EVENT_FILE_WEP_EFF = 0x764
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 4},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 30.0f * 0.01f, 5.0f * 0.01f, 0.0f, 0.0f, 0, 12},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 30.0f * 0.01f, 5.0f * 0.01f, 0.0f, 0.0f, 0, 12},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 1.3f, 0.3f * 0.1f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 34},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 1.3f, 0.3f * 0.1f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 34},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE, 1.3f, 0.3f * 0.1f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0},
    {2, 3},
    {0},
    {0},
    {4, 5, 6}
};

/* What changes while he has all six swords in his hands. */
static cPl::_SPSTAT_DATA rokuSpStat[] = {
    {SP_STAT_DM, 2.0f},
    {SP_STAT_ATK, 300.0f},
    {0, 0.0f}
};

cPl01::cPl01()
{
}

cPl01::~cPl01()
{
}

/* Creates all weapons he can ever hold: the six swords, taken by turns from the two models of the weapon, and four
   sheaths. Those that he does not use at the moment are hidden. */
void cPl01::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;

    get_CreateWepData(id0, id1, isEmPl);
    if (id0 != WEP_NONE) {
        for (u16 i = 0; i < ROKU_WEP_NUM / 2; i++) {
            get_pPlWep()[i * 2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, isEmPl));
            cPlWep0100 *wep = dynamic_cast<cPlWep0100 *>(get_pPlWep()[i * 2]);
            wep->rokuNo = i * 2;
            wep->wepNo = 0;
        }
    }
    if (id1 != WEP_NONE) {
        for (u16 i = 0; i < ROKU_WEP_NUM / 2; i++) {
            get_pPlWep()[i * 2 + 1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
            cPlWep0100 *wep = dynamic_cast<cPlWep0100 *>(get_pPlWep()[i * 2 + 1]);
            wep->rokuNo = i * 2 + 1;
            wep->wepNo = 1;
        }
    }
    /* The sheaths of each weapon */
    int sayaId[WEP_KIND_MAX][SAYA_NUM] = {
        {EM_ID_WEP_PL01_SAYA, EM_ID_WEP_PL01_SAYA + 1, EM_ID_WEP_PL01_SAYA + 2, EM_ID_WEP_PL01_SAYA + 3},
        {EM_ID_WEP_PL01_SAYA + 4, EM_ID_WEP_PL01_SAYA + 5, EM_ID_WEP_PL01_SAYA + 6, EM_ID_WEP_PL01_SAYA + 7},
        {EM_ID_WEP_PL01_SAYA + 8, EM_ID_WEP_PL01_SAYA + 9, EM_ID_WEP_PL01_SAYA + 10, EM_ID_WEP_PL01_SAYA + 11},
        {EM_ID_WEP_PL01_SAYA + 12, EM_ID_WEP_PL01_SAYA + 13, EM_ID_WEP_PL01_SAYA + 14, EM_ID_WEP_PL01_SAYA + 15},
        {EM_ID_WEP_PL01_SAYA, EM_ID_WEP_PL01_SAYA + 1, EM_ID_WEP_PL01_SAYA + 16, EM_ID_WEP_PL01_SAYA + 17},
        {EM_ID_WEP_PL01_SAYA + 19, EM_ID_WEP_PL01_SAYA + 20, EM_ID_WEP_PL01_SAYA + 21, EM_ID_WEP_PL01_SAYA + 22}
    };
    u8 kind = wepKind;
    get_pPlWep()[WEP_SAYA] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)sayaId[kind][0], isEmPl));
    plWep[WEP_SAYA]->wepNo = 0;
    plWep[WEP_SAYA]->zanzouOn = 0;
    plWep[WEP_SAYA]->subKind = 1;
    get_pPlWep()[WEP_SAYA + 1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)sayaId[kind][1], isEmPl));
    plWep[WEP_SAYA + 1]->wepNo = 1;
    plWep[WEP_SAYA + 1]->zanzouOn = 0;
    plWep[WEP_SAYA + 1]->subKind = 1;
    get_pPlWep()[WEP_SAYA + 2] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)sayaId[kind][2], isEmPl));
    plWep[WEP_SAYA + 2]->wepNo = 0;
    plWep[WEP_SAYA + 2]->zanzouOn = 0;
    plWep[WEP_SAYA + 2]->subKind = 0;
    get_pPlWep()[WEP_SAYA + 3] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)sayaId[kind][3], isEmPl));
    plWep[WEP_SAYA + 3]->wepNo = 1;
    plWep[WEP_SAYA + 3]->zanzouOn = 0;
    plWep[WEP_SAYA + 3]->subKind = 0;
}

/* Where his attacks differ from what commonInitialize() has set. Special attack 4, the beam, hits allies too, but without
   damage; the super combo cannot be guarded. */
void cPl01::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = ROKU_WEP_NUM;
    airSpeed = PL_AIR_SPEED;
    setWepEffFlagSet(1);
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA4][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (emflg & EMFLG_ENEMY)
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        else
            attackFlag[CPL_ATK_TYPE_RYUHA4][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
    }
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_L2][3] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_L2][7] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_JUMP_L][2] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA1][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA1][2] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA1][3] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_PUSH_FAR;
    attackKind[CPL_ATK_TYPE_RYUHA2][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_SIRI_MOTI;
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
    ryuhaHitSe[0][0].no = 28;
    ryuhaHitSe[0][1].no = 52;
    ryuhaHitSe[1][0].no = 28;
    ryuhaHitSe[1][1].no = 52;
    ryuhaHitSe[2][0].no = 28;
    ryuhaHitSe[4][0].no = 28;
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
    rokuTime = 0;
    rokuWaitEffTimer = 0;
    rokuEffTimer = 0;
}

void cPl01::Release()
{
    commonRelease();
}

void cPl01::r0_init()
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

/* The effects that last: of the six swords, of the weapons 2, 4 and 5, of the beam. */
void cPl01::plCk()
{
    roku_check();
    if (ck_PlFlag(CK_ROKU) == 1) {
        if (motion.motion[MOTION_HALF_0].motionNo != MOT_ROKU) {
            if (--rokuEffTimer <= 0) {
                rokuEffTimer = 3;
                effect_sys.emi_set(EFF_ROKU_WAIT, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_ROKU_WAIT) {
            if (--rokuWaitEffTimer <= 0) {
                rokuWaitEffTimer = 6;
                effect_sys.emi_set(EFF_ROKU_WAIT_PARTS, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_ROKU_WAIT_PARTS, NULL, NULL, getPartsPtr(PARTS_ROKU_R)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_ROKU_WAIT_PARTS, NULL, NULL, getPartsPtr(PARTS_ROKU_R_2)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_ROKU_WAIT_PARTS, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_ROKU_WAIT_PARTS, NULL, NULL, getPartsPtr(PARTS_ROKU_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_ROKU_WAIT_PARTS, NULL, NULL, getPartsPtr(PARTS_ROKU_L_2)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
    }
    if (check_EmPl() && isEmDie()) {
        if (ckPlFlagBits & CK_WEP_EFF)
            AttrWepEffDel(CK_WEP_EFF);
    }
    if (!isEmDie()) {
        if (ck_PlFlag(CK_ROKU) == 1 || motion.motion[MOTION_HALF_0].motionNo == PL_MOT_TAME) {
            if (ckPlFlagBits & CK_WEP_EFF)
                AttrWepEffDel(CK_WEP_EFF);
        } else {
            if (!(ckPlFlagBits & CK_WEP_EFF))
                AttrWepEffSet(CK_WEP_EFF);
        }
    }
    if (rno1 == PL_RNO1_EVENT && (isEmDie() || plEventFileCode == EVENT_FILE_WEP_EFF)) {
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
    if (ck_PlFlag(CK_BEAM) == 1) {
        if (!(plStatusOld & PL_STATUS_RYUHA) || nowAttackType != CPL_ATK_TYPE_RYUHA4) {
            ckPlFlagBits &= ~CK_BEAM;
            effect_sys.eff_del(EFF_RYUHA4_BEAM, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0);
            if (!(plStatusOld & PL_STATUS_SP_COMBO))
                retSpComboLight(1);
            padVibReq(PL_VIB_STOP, 0, 0, 0, 0, 0, NULL);
        }
    }
    if (plFlag & PLFLG_UMA) {
        setWepEffFlagSet(0);
        plWep[0]->zanzouOn = 1;
    }
}

/* The effect of the weapons 2, 4 and 5. flag: CK_WEP_EFF, or CK_WEP_EFF_EVENT in a cutscene. */
void cPl01::AttrWepEffSet(u32 flag)
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (flag & CK_WEP_EFF_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (wepKind == 2) {
        effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], EFF_CORE_PRIORITY, kind, 0, group);
        ckPlFlagBits |= flag;
    } else if (wepKind == 4) {
        effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], EFF_CORE_PRIORITY, kind, 0, group);
        ckPlFlagBits |= flag;
    } else if (wepKind == 5) {
        effect_sys.emi_set(EFF_WEP5, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], EFF_CORE_PRIORITY, kind, 0, group);
        ckPlFlagBits |= flag;
    }
}

void cPl01::AttrWepEffDel(u32 flag)
{
    u32 no;
    cEFF_SYSTEM::EFF_KIND kind;

    if (flag & CK_WEP_EFF_EVENT)
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    else
        kind = cEFF_SYSTEM::EFF_KIND_0;
    ckPlFlagBits &= ~flag;
    switch (wepKind) {
    case 2:
        no = EFF_WEP2;
        break;
    case 4:
        no = EFF_WEP4;
        break;
    default:
        no = EFF_WEP5;
        break;
    }
    effect_sys.eff_del(no, kind, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0);
}

/* The time with all six swords: what it changes, and when it ends: the time is up, he gets on a horse, or he is hit
   (not when the AI plays him: then only a super combo can harm him, and it does not end the time). */
void cPl01::roku_check()
{
    if (ck_PlFlag(CK_ROKU) == 1) {
        if ((!check_EmPl() && check_nowDamage()) || (plFlag & PLFLG_UMA)
            || (rno1 != PL_RNO1_EVENT && --rokuTime <= 0)) {
            ckPlFlagBits &= ~CK_ROKU;
            if (check_EmPl())
                plFlag &= ~PLFLG_NO_DAMAGE;
            effect_sys.emi_set(EFF_ROKU_END, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            sp_eff_del();
            if (rno1 == PL_RNO1_WAIT)
                rno2 = 0;
            else if (rno1 == PL_RNO1_RUN)
                rno2 = 0;
        }
    }
    if (ck_PlFlag(CK_ROKU) == 1) {
        if (check_EmPl()) {
            plFlag |= PLFLG_NO_DAMAGE;
        } else {
            plStatus |= PL_STATUS_SP_COMBO;
            setDmCnt(3);
        }
        zanzouKind = 2;
        zanzouKindSub = 2;
        set_SpStatData(rokuSpStat);
        plStatus |= PL_STATUS_NO_GUARD;
    } else {
        zanzouKind = 1;
        zanzouKindSub = 1;
        if (check_EmPl())
            plFlag &= ~PLFLG_NO_DAMAGE;
    }
}

void cPl01::sp_eff_del()
{
    effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
    effect_sys.eff_del(EFF_COM_SP_COMBO_BODY, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
}

void cPl01::seqFreeChk(u32 seq)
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
    if (seq & SEQ_FOOT_R_EFF)
        plFootEffSet(CPL_JNT_TBL_FOOT_R, kind, group);
    if (seq & SEQ_FOOT_L_EFF)
        plFootEffSet(CPL_JNT_TBL_FOOT_L, kind, group);
}

/* One light attack of a combo of eight: with one sword, or with all six (CK_ROKU, with motions and effects of its own). */
void cPl01::r1_lAttack()
{
    /* The effect of each attack with six swords, and its joint */
    u16 rokuEff[8 * 2] = {0, 0, 0, 0, 0, 0, 0, 0, 0xE4, 23, 0xE5, 8, 0, 0, 0xDF, 0};
    int motionNo;
    u32 effNo;

    plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        if (ck_PlFlag(CK_ROKU) == 1) {
            setWepEffFlagSet(1);
        } else {
            setWepEffFlagSet(0);
            plWep[0]->zanzouOn = 1;
        }
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        if (ck_PlFlag(CK_ROKU) == 1)
            motionNo = MOT_ROKU_L_ATTACK;
        else
            motionNo = PL_MOT_L_ATTACK;
        motionNo += attackStep * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        if (ck_PlFlag(CK_ROKU) == 1 && (effNo = rokuEff[attackStep * 2]) != 0)
            effect_sys.emi_set(effNo, NULL, NULL, getPartsPtr(rokuEff[attackStep * 2 + 1])->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        attackStep++;
        rno2 = 1;
        plPadInputClear();
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8) {
                    setRno12(PL_RNO1_L_ATTACK_BACK, 0);
                } else {
                    plStatus |= PL_STATUS_ATTACK_END;
                    pl_to_normal();
                }
            }
            if (ck_PlFlag(CK_ROKU) == 1) {
                if (motion.motion[MOTION_HALF_0].seqFlag & PL_SEQ_EFF)
                    effect_sys.emi_set(EFF_ROKU_L_ATTACK, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            } else if (attackStep >= 8) {
                if (motFramePassCheck(30.0f) == 1) {
                    if (floorFlag & FLOOR_WATER)
                        effect_sys.emi_set(EFF_L_ATTACK_8_WATER, NULL, NULL, worldMat, this, 0,
                                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    else
                        effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, worldMat, this, 0,
                                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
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

void cPl01::r1_lAttackBack()
{
    int motionNo;
    int step;

    switch (rno2) {
    case 0:
        step = 1;
        resetWepMove();
        if (ck_PlFlag(CK_ROKU) == 1)
            motionNo = MOT_ROKU_L_ATTACK_BACK;
        else
            motionNo = PL_MOT_L_ATTACK_BACK;
        motionNo += (attackStep - 1) * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        rno2 = step;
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

/* The second attack: each of its eight attacks launches projectiles, the swords themselves do not hit. With six
   swords it is a combo that lasts while the button is pressed again and again. */
void cPl01::r1_l2Attack()
{
    int motionNo;

    if (rno2 == 0 && ck_PlFlag(CK_ROKU) == 1)
        rno2 = ROKU_RENDA_START;
    switch (rno2) {
    case 0: { /* one of the eight attacks */
        setAttackType(CPL_ATK_TYPE_L2);
        setlAtkStep();
        int atkMotionNo = MOT_L2_ATTACK + attackStep * 2;
        motion.setMotion(motionPtr, atkMotionNo, NULL, 0, sequencePtr, atkMotionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        attackStep++;
        rno2 = 1;
        plPadInputClear();
        timer = 0;
        timer2 = 0;
    }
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
            {
                /* The frames of each attack in which it launches a projectile */
                f32 frame1[] = {10.0f, -1.0f};
                f32 frame2[] = {14.0f, -1.0f};
                f32 frame3[] = {8.0f, -1.0f};
                f32 frame4[] = {-1.0f};
                f32 frame5[] = {6.0f, 6.0f, -1.0f};
                f32 frame6[] = {4.0f, 17.0f, -1.0f};
                f32 frame7[] = {-1.0f};
                f32 frame8[] = {10.0f, 10.0f, -1.0f};
                f32 *frameTbl[8] = {frame1, frame2, frame3, frame4, frame5, frame6, frame7, frame8};
                f32 *frames = frameTbl[attackStep - 1];
                for (u16 i = 0; frames[i] >= 0.0f; i++) {
                    if (motFramePassCheck(frames[i])) {
                        TOBI_ATTACK_DATA data;

                        data.mat = getPartsPtr(PL_PARTS_ROOT)->worldMat[0];
                        set_plAtkWork(&data.atk, 3.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 9);
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL01_L2ATK, this, PL_PARTS_ROOT);
                        if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_ROOT)->worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                        }
                        tobiNo = TOBI_NONE;
                    }
                }
                f32 frame = -1.0f;
                /* the fourth and the seventh attack have only one of another kind, which stays near him; the eighth has it too */
                int kind = 0xFF;
                if (attackStep == 4) {
                    frame = 16.0f;
                    kind = 0;
                } else if (attackStep == 7) {
                    frame = 0.0f;
                    kind = 2;
                } else if (attackStep == 8) {
                    frame = 10.0f;
                    kind = 1;
                }
                if (frame >= 0.0f) {
                    if (motFramePassCheck(frame)) {
                        TOBI_ATTACK_DATA data;

                        data.mat = getPartsPtr(PL_PARTS_ROOT)->worldMat[0];
                        set_plAtkWork(&data.atk, 8.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 9);
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_TAIKI_2, this, PL_PARTS_ROOT);
                        if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_ROOT)->worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, kind, NULL);
                        }
                        tobiNo = TOBI_NONE;
                    }
                }
            }
            f32 frame = -1.0f;
            u32 effNo;
            switch (nowMotionNo) {
            case MOT_L2_ATTACK_4:
                effNo = EFF_L2_ATTACK_4;
                frame = 15.0f;
                break;
            case MOT_L2_ATTACK_8:
                effNo = EFF_L2_ATTACK_8;
                frame = 0.0f;
                break;
            }
            if (frame >= 0.0f) {
                if (motFramePassCheck(frame))
                    effect_sys.emi_set(effNo, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            timer = (timer + 1) % 2;
            if (timer == 0) {
                s8 partsNo[8][2] = {
                    {PL_PARTS_WRIST_R, PL_PARTS_WRIST_L}, {PL_PARTS_WRIST_R, PL_PARTS_WRIST_L},
                    {PL_PARTS_WRIST_R, PL_PARTS_WRIST_L}, {PL_PARTS_WRIST_R, PL_PARTS_WRIST_L},
                    {PL_PARTS_WRIST_R, PL_PARTS_WRIST_L}, {PL_PARTS_WRIST_R, PL_PARTS_WRIST_L},
                    {PL_PARTS_WRIST_R, PL_PARTS_WRIST_L}, {PL_PARTS_WRIST_R, PL_PARTS_WRIST_L}
                };
                for (u16 i = 0; i < 2; i++) {
                    if (partsNo[attackStep - 1][i] >= 0)
                        effect_sys.emi_set(EFF_L2_ATTACK_PARTS, NULL, NULL, getPartsPtr(partsNo[attackStep - 1][i])->worldMat, this, 0,
                                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
            }
            if (nowMotionNo == MOT_L2_ATTACK_7 && motion.motion[MOTION_HALF_0].frame <= 31.0f) {
                if (timer2 == 0)
                    effect_sys.emi_set(EFF_L2_ATTACK_7, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                timer2 = (timer2 + 1) % 3;
            }
        }
        break;
    case ROKU_RENDA_START: /* he has the six swords: preparing */
        rno2++;
        setAttackType(CPL_ATK_TYPE_ROKU_RENDA);
        motion.setMotion(motionPtr, MOT_ROKU_RENDA, NULL, 0, sequencePtr, MOT_ROKU_RENDA, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        plCameraReq(0, 0);
        zanzouKindSub = 0;
        zanzouKind = 0;
        /* fall through */
    case 11:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rendaCount = 0;
                rno2++;
            }
        }
        break;
    case 12: { /* the next attack, right and left in turn, faster after every three */
        int effNo;

        rno2++;
        if (rendaCount & 1) {
            motionNo = MOT_ROKU_RENDA_L;
            effNo = EFF_ROKU_RENDA_L;
            attackStep = 2;
        } else {
            motionNo = MOT_ROKU_RENDA_R;
            effNo = EFF_ROKU_RENDA_R;
            attackStep = 1;
        }
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(effNo, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        f32 speed = rendaCount / 3 * 0.2f + 1.0f;
        if (speed >= 3.0f)
            speed = 3.0f;
        setPlMotionSpeed(this, speed);
        rendaNum = 0;
    }
        /* fall through */
    case ROKU_RENDA_ATTACK: /* the attack; button pressed once (twice from the sixth attack on) and time left = back to 12, at most 31 attacks */
        plStatus |= PL_STATUS_ATTACK;
        setWepEffFlagSet(0);
        if (rendaCount & 1) {
            plWep[1]->zanzouOn = 1;
            plWep[3]->zanzouOn = 1;
            plWep[5]->zanzouOn = 1;
        } else {
            plWep[0]->zanzouOn = 1;
            plWep[2]->zanzouOn = 1;
            plWep[4]->zanzouOn = 1;
        }
        if (cPl01_Keyck_ryuha3_0() == 1) {
            if (rendaNum < 100)
                rendaNum++;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                int need = (s16)(rendaCount / 5 + 1);
                if (need >= 2)
                    need = 2;
                if (rendaNum >= need && rendaCount < 30 && ck_PlFlag(CK_ROKU)) {
                    rno2--;
                    rendaCount++;
                } else {
                    rno2++;
                    resetAttackStep();
                }
                rendaNum = 0;
            }
        }
        break;
    case 14: /* no more attacks: the way back */
        rno2++;
        motionNo = (rendaCount & 1) ? MOT_ROKU_RENDA_L_END : MOT_ROKU_RENDA_R_END;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 15:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    if (rno2 < ROKU_RENDA_START || rno2 > ROKU_RENDA_ATTACK) {
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
    }
}

void cPl01::r1_l2AttackBack()
{
    int motionNo;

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

/* Three attacks in the air. One that hits lifts him up again. */
void cPl01::r1_lAttackJump()
{
    int motionNo[] = {MOT_L_ATTACK_JUMP, MOT_L_ATTACK_JUMP + 1, MOT_L_ATTACK_JUMP + 2};

    switch (rno2) {
    case 0:
        setWepEffFlagSet(0);
        plWep[0]->zanzouOn = 1;
        motion.setMotion(motionPtr, motionNo[attackStep], NULL, 0, sequencePtr, motionNo[attackStep], 0.0f, 0.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_L);
        attackStep++;
        rno2 = 1;
        if (plStatusOld & PL_STATUS_JUMP_D) {
            speedY = jumpSpeed * 0.25f;
            plStatus |= PL_STATUS_JUMP_U;
        }
        gravity = gravityDef;
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (plStatusOld & PL_STATUS_ATK_HIT) {
            speedY = 0.5f;
            gravity = 1.2f * 0.1f;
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
            copyVec(airMove, unitVec);
            if (Pl_Keyck_jumpD())
                airMove[2] = airSpeed;
        }
        break;
    }
}

/* The heavy attack in the air. */
void cPl01::r1_hAttackJump()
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
        setWepEffFlagSet(0);
        plWep[0]->zanzouOn = 1;
        plWep[2]->zanzouOn = 1;
        plWep[4]->zanzouOn = 1;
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

void cPl01::r1_Attack_ryuha0()
{
    int step;

    zanzouKind = 2;
    zanzouKindSub = 2;
    setWepEffFlagSet(1);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0:
        step = 1;
        rno2 = step;
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        roku_end_set();
        /* fall through */
    case 1: {
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(50.0f) == 1)
                    attackStep = 2;
                if (motFramePassCheck(60.0f) == 1)
                    effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
    }
}

/* An attack upwards. If the button is held until its end he rises too, still attacking, and comes down with the heavy attack in the air. */
void cPl01::r1_Attack_ryuha1()
{
    int step;

    zanzouKind = 5;
    zanzouKindSub = 5;
    setWepEffFlagSet(1);
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    switch (rno2) {
    case 0: /* the attack: hits from frame 36 to the end */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        setMotionSpeed(this, 1.4f);
        step = 1;
        attackStep = step;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        copyVec(airMove, unitVec);
        timer = step;
        keyOff = 0;
        roku_end_set();
        /* fall through */
    case 1: /* at its end: button held = 2, let go = 10 */
        plStatus |= PL_STATUS_ATTACK;
        if (!keyOff) {
            if (!cPl01_Keyck_ryuha1_0())
                keyOff = 1;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (keyOff)
                    rno2 = 10;
                else
                    rno2++;
            }
            if (motFramePassCheck(35.0f) == 1)
                effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    case 2: /* rises; still hits up to frame 24 */
        rno2++;
        plFlag |= PLFLG_AIR;
        plStatus |= PL_STATUS_JUMP_U;
        attackStep = 3;
        motion.setMotion(motionPtr, MOT_RYUHA1_UP, NULL, 0, sequencePtr, MOT_RYUHA1_UP, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        speedY = 1.3f;
        gravity = 0.3f * 0.1f;
        timer = 1;
        /* fall through */
    case 3: /* up to frame 30; the attack button starts the light attack in the air instead */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END || motion.motion[MOTION_HALF_0].frame >= 30.0f) {
                int stat;
                if ((stat = getPlPadStat(NULL)) && stat == PL_PAD_STAT_L_ATTACK) {
                    resetAttackStep();
                    setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                } else {
                    rno2++;
                }
            }
        }
        break;
    case 4: /* the heavy attack in the air, as in r1_hAttackJump: preparing */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
        attackStep = 4;
        speedY = jumpSpeed / 5.0f;
        gravity = gravityDef / 5.4f;
        plStatus |= PL_STATUS_JUMP_U;
        plStatus &= ~PL_STATUS_JUMP_D;
        plStatusOld &= ~PL_STATUS_JUMP_D;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 6: /* the attack: down to the ground */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP_2, pos);
        /* fall through */
    case 7: /* until the ground is reached */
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
    case 8: /* landing */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        timer = 0;
        effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 9:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                pl_to_normal();
            }
        }
        break;
    case 10: /* the button was let go: the way back; still hits up to frame 10 */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA1_END, NULL, 0, sequencePtr, MOT_RYUHA1_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        attackStep = 2;
        /* fall through */
    case 11: {
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
    }
    if (motion.motion[MOTION_HALF_0].seqFlag & PL_SEQ_EFF) {
        effect_sys.emi_set(EFF_RYUHA1_PARTS, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA1_PARTS, NULL, NULL, getPartsPtr(PARTS_ROKU_L)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA1_PARTS, NULL, NULL, getPartsPtr(PARTS_ROKU_L_2)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
}

void cPl01::r1_Attack_ryuha2()
{
    int step;

    zanzouKind = 2;
    zanzouKindSub = 2;
    setWepEffFlagSet(1);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0:
        step = 1;
        rno2 = step;
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA2_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA2_WEP, NULL, NULL, plWep[2]->getPartsPtr(0)->worldMat, plWep[2], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA2_WEP, NULL, NULL, plWep[4]->getPartsPtr(0)->worldMat, plWep[4], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA2_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_RYUHA2_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        roku_end_set();
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(30.0f) == 1)
                    attackStep = 2;
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Draws all six swords; if he has them already, the combo of r1_l2Attack. */
void cPl01::r1_Attack_ryuha3()
{
    int motionNo;

    setWepEffFlagSet(1);
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    if (rno2 == 0 && ck_PlFlag(CK_ROKU) == 1)
        rno2 = ROKU_RENDA_START;
    switch (rno2) {
    case 0:
        rno2++;
        motion.setMotion(motionPtr, MOT_ROKU, NULL, 0, sequencePtr, MOT_ROKU, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        plCameraReq(0, 0);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rokuTime = 270;
                ckPlFlagBits |= CK_ROKU;
                if (check_EmPl())
                    plFlag |= PLFLG_NO_DAMAGE;
                resetEvtCam();
                pl_to_normal();
            } else {
                if (motFramePassCheck(24.0f) == 1) {
                    effect_sys.emi_set(EFF_ROKU_HAND, NULL, NULL, getPartsPtr(PARTS_ROKU_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_ROKU_HAND, NULL, NULL, getPartsPtr(PARTS_ROKU_L)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    if (check_EmPl())
                        effect_sys.emi_set(EFF_ROKU_EMPL, NULL, NULL, worldMat, this, 0,
                                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    else
                        effect_sys.emi_set(EFF_ROKU, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
            }
        }
        break;
    case ROKU_RENDA_START: /* he has the six swords: preparing */
        rno2++;
        motion.setMotion(motionPtr, MOT_ROKU_RENDA, NULL, 0, sequencePtr, MOT_ROKU_RENDA, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        plCameraReq(0, 0);
        zanzouKindSub = 0;
        zanzouKind = 0;
        /* fall through */
    case 11:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rendaCount = 0;
                rno2++;
            }
        }
        break;
    case 12: { /* the next attack, right and left in turn, faster after every three */
        int effNo;

        rno2++;
        if (rendaCount & 1) {
            motionNo = MOT_ROKU_RENDA_L;
            effNo = EFF_ROKU_RENDA_L;
            attackStep = 2;
        } else {
            motionNo = MOT_ROKU_RENDA_R;
            effNo = EFF_ROKU_RENDA_R;
            attackStep = 1;
        }
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(effNo, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        f32 speed = rendaCount / 3 * 0.2f + 1.0f;
        if (speed >= 3.0f)
            speed = 3.0f;
        setPlMotionSpeed(this, speed);
        rendaNum = 0;
    }
        /* fall through */
    case ROKU_RENDA_ATTACK: /* the attack; button pressed once (twice from the sixth attack on) = back to 12, at most 31 attacks */
        plStatus |= PL_STATUS_ATTACK;
        setWepEffFlagSet(0);
        if (rendaCount & 1) {
            plWep[1]->zanzouOn = 1;
            plWep[3]->zanzouOn = 1;
            plWep[5]->zanzouOn = 1;
        } else {
            plWep[0]->zanzouOn = 1;
            plWep[2]->zanzouOn = 1;
            plWep[4]->zanzouOn = 1;
        }
        if (cPl01_Keyck_ryuha3_0() == 1) {
            if (rendaNum < 100)
                rendaNum++;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                int need = (s16)(rendaCount / 5 + 1);
                if (need >= 2)
                    need = 2;
                if (rendaNum >= need && rendaCount < 30) {
                    rendaCount++;
                    rno2--;
                } else {
                    rno2++;
                }
                rendaNum = 0;
            }
        }
        break;
    case 14: /* no more attacks: the way back */
        rno2++;
        motionNo = (rendaCount & 1) ? MOT_ROKU_RENDA_L_END : MOT_ROKU_RENDA_R_END;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 15:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    if (rno2 < ROKU_RENDA_START || rno2 > ROKU_RENDA_ATTACK) {
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
    }
}

/* The beam: he charges up as long as the button is held, 120 frames at most, then shoots it. It reaches to the first
   wall, but not farther than 320. */
void cPl01::r1_Attack_ryuha4()
{
    zanzouKind = 2;
    zanzouKindSub = 2;
    setWepEffFlagSet(1);
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    switch (rno2) {
    case 0: /* preparing */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA4);
        tameTime = 0;
        keyOff = 0;
        tameLevel = 0;
        timer = 0;
        roku_end_set();
        retSpComboLight(1);
        /* fall through */
    case 1: /* at its end: button held = 2, let go = 4 */
        if (!keyOff) {
            if (cPl01_Keyck_ryuha4_0() == 1)
                tameTime++;
            else
                keyOff = 1;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (keyOff)
                    rno2 = 4;
                else
                    rno2++;
            }
            if (motFramePassCheck(2.0f) == 1) {
                ckPlFlagBits |= CK_BEAM;
                setSpComboLight(1, 30);
            }
        }
        timer %= 3;
        if (timer == 0)
            effect_sys.emi_set(EFF_RYUHA4_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer++;
        break;
    case 2: /* charging up */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA4_TAME, NULL, 0, sequencePtr, MOT_RYUHA4_TAME, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP);
        timer2 = 0;
        timer4 = 0;
        padVibReq(PL_VIB_0, 120, 0, 0, 0, 0, NULL);
        /* fall through */
    case 3: { /* until the button is let go or he is fully charged (120 frames) */
        if (!keyOff) {
            if (tameLevel < 2 && cPl01_Keyck_ryuha4_0() == 1) {
                tameTime++;
            } else {
                keyOff = 1;
                rno2++;
            }
        }
        s16 level = 0;
        if (tameTime >= 60) {
            if (tameTime < 120)
                level = 1;
            else
                level = 2;
        }
        if (tameLevel != level)
            tameLevel = level;
        if (!motStopTimer)
            motion.moveMotion();
        timer %= 3;
        if (timer == 0)
            effect_sys.emi_set(EFF_RYUHA4_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer2 %= 4;
        if (timer2 == 0)
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer++;
        timer2++;
        timer4 %= 30;
        if (timer4 == 0)
            plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
        timer4++;
        break;
    }
    case 4: /* the shot starts */
        rno2++;
        attackStep = tameLevel + 1;
        motion.setMotion(motionPtr, MOT_RYUHA4_SHOT, NULL, 0, sequencePtr, MOT_RYUHA4_SHOT, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        padVibReq(PL_VIB_STOP, 0, 0, 0, 0, 0, NULL);
        /* fall through */
    case 5:
        timer %= 3;
        if (timer == 0)
            effect_sys.emi_set(EFF_RYUHA4_WEP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer2 %= 4;
        if (timer2 == 0)
            effect_sys.emi_set(EFF_RYUHA4_WEP_2, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer++;
        timer2++;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 6: { /* the beam; it reaches to the first wall */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA4_BEAM, NULL, 0, sequencePtr, MOT_RYUHA4_BEAM, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        timer = 40;
        timer2 = 0;
        effect_sys.emi_set(EFF_RYUHA4_BEAM, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_DENJIN, this, PL_PARTS_ROOT);
        if (tobiNo >= 0) {
            TOBI_ATTACK_DATA data;
            MTX mat;

            mat = plWep[0]->getPartsPtr(0)->worldMat[0];
            data.mat = mat;
            set_plAtkWork(&data.atk, 10.0f, (CPL_ATK_TYPE)nowAttackType, attackStep, 0);
            TobiCtrl.Tobi_Control(tobiNo, mat);
            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, tameLevel, NULL);
            tobiNo = TOBI_NONE;
        }
        {
            VEC from;
            VEC to;
            VEC wall;
            MTX mat;
            u32 num;

            from = pos;
            from[1] += 12.0f;
            f32 length = 320.0f;
            to[0] = to[1] = 0.0f;
            to[2] = length;
            to[3] = 1.0f;
            sceVu0RotMatrixY(mat, unitMat, ang[1]);
            sceVu0ApplyMatrix(to, mat[0], to);
            capVu0AddVectorXYZ(to, to, pos);
            to[1] += 12.0f;
            u32 *poly = cAD.HitCheck(num, from, to, ATARI_SHOT, 0, 0, NULL, NULL);
            if (num) {
                cAD.getKoten(poly, 0, wall);
                beamLength = capVu0LengthAB(from, wall);
                if (beamLength < 10.0f)
                    beamLength = 10.0f;
            } else {
                beamLength = length;
            }
        }
    }
        /* fall through */
    case 7: /* it hits for 40 frames; every 6 frames it reaches further */
        if (!motStopTimer) {
            motion.moveMotion();
            if (--timer <= 0)
                rno2++;
            timer2++;
            ATK_CK_WORK work;
            f32 range = 5.0f * attackStep + 5.0f;
            VEC ofs = {0.0f, 12.0f, 10.0f, 1.0f};
            u16 num = timer2 / 6 + 1;
            /* spheres side by side along the beam, none beyond its end */
            for (u16 i = 0; i < num; i++) {
                VEC hitPos;
                sceVu0ApplyMatrix(hitPos, getWMat2()[0], ofs);
                pl_AttackCk(&work, range, hitPos, hitPos, (CPL_ATK_TYPE)nowAttackType, attackStep, 0);
                ofs[2] += range * 2.0f;
                if (ofs[2] >= beamLength)
                    ofs[2] = beamLength;
            }
        }
        break;
    case 8: /* the way back */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA4_END, NULL, 0, sequencePtr, MOT_RYUHA4_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        ckPlFlagBits &= ~CK_BEAM;
        retSpComboLight(1);
        /* fall through */
    case 9:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(10.0f) == 1)
                    effect_sys.emi_set(EFF_RYUHA4_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Puts the six swords away again. */
void cPl01::r1_Attack_ryuha9()
{
    int step;

    plStatus |= PL_STATUS_RUN;
    switch (rno2) {
    case 0:
        step = 1;
        rno2 = step;
        motion.setMotion(motionPtr, MOT_ROKU, NULL, 0, sequencePtr, MOT_ROKU, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        rokuTime = 0;
        ckPlFlagBits &= ~CK_ROKU;
        plPadInputClear();
        attackStep = step;
        break;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
}

/* The super combo hits all enemies around him in frames 30 to 32; then he has the six swords for 600 frames. */
void cPl01::r1_spCombo()
{
    VEC color = {0.25f, 0.25f, 0.25f, 0.0f}; /* not used */
    VEC effPos;                              /* not used */
    int step;

    setWepEffFlagSet(1);
    plStatus |= PL_STATUS_SP_COMBO;
    setAttackType(CPL_ATK_TYPE_SP);
    switch (rno2) {
    case 0:
        step = 1;
        rno2 = step;
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        plCameraReq(0, 0);
        sp_eff_del();
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        retSpComboLight(1);
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rokuTime = 600;
                ckPlFlagBits |= CK_ROKU;
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
                resetEvtCam();
                retSpComboLight(30);
                plSpComboEndProc();
                pl_to_normal();
            } else {
                if (motion.motion[MOTION_HALF_0].seqFlag & PL_SEQ_EFF) {
                    ATK_CK_WORK work;
                    VEC ofs = {0.0f, 15.0f, 0.0f, 1.0f};

                    sceVu0ApplyMatrix(ofs, getWMat2()[0], ofs);
                    pl_AttackCk(&work, 50.0f, ofs, ofs, CPL_ATK_TYPE_SP, 1, 10);
                }
                if (motFramePassCheck(24.0f) == 1) {
                    effect_sys.emi_set(EFF_ROKU_HAND, NULL, NULL, getPartsPtr(PARTS_ROKU_R)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_ROKU_HAND, NULL, NULL, getPartsPtr(PARTS_ROKU_L)->worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    if (check_EmPl())
                        effect_sys.emi_set(EFF_ROKU_EMPL, NULL, NULL, worldMat, this, 0,
                                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    else
                        effect_sys.emi_set(EFF_ROKU, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
            }
            if (motFramePassCheck(2.0f) == 1)
                setSpComboLight(0, 30);
            if (motFramePassCheck(36.0f) == 1) {
                effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
                Flg_off(Sys.stopFlag, STOP_ENEMY);
            }
            if (motFramePassCheck(110.0f))
                Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
            if (motFramePassCheck(97.0f) == 1)
                Flg_on(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(113.0f) == 1)
                Flg_off(Sys.stopFlag, STOP_ENEMY);
        }
        break;
    }
}

void cPl01::spEnd()
{
    rokuTime = 270;
    ckPlFlagBits |= CK_ROKU;
    sp_eff_del();
    retSpComboLight(30);
    resetEvtCam();
    plSpComboEndProc();
}

/* Chooses which of the six swords hit, by the attack. */
void cPl01::setDefaultWepAttack(u8 no)
{
    switch (nowAttackType) {
    case CPL_ATK_TYPE_JUMP_L:
        plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_RYUHA0:
        plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        plWep[1]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_RYUHA1:
        if (attackStep < 4) {
            plWep[1]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[3]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[5]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        } else {
            plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[2]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[4]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        }
        break;
    case CPL_ATK_TYPE_JUMP_H:
    case CPL_ATK_TYPE_RYUHA2:
    case CPL_ATK_TYPE_RYUHA3:
        for (u16 i = 0; i < (u32)defaultWepNum; i++) {
            if (plWep[i]->wepNo == no)
                plWep[i]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        }
        break;
    case CPL_ATK_TYPE_SP:
        switch (attackStep) {
        case 1:
            plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            break;
        case 2:
            plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[2]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            break;
        case 3:
            plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[2]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            break;
        case 4:
            plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[2]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            break;
        case 5:
            plWep[2]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[3]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            break;
        case 6:
        case 7:
        case 8:
            plWep[3]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[5]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            break;
        }
        break;
    default:
        if (ck_PlFlag(CK_ROKU) == 1) {
            if (plWep[0]->wepNo == no)
                plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            if (plWep[1]->wepNo == no)
                plWep[1]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        } else {
            plWep[0]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        }
        break;
    }
}

/* Turns the trails of all six swords on or off. */
void cPl01::setWepEffFlagSet(u8 on)
{
    u8 flag = on != 0;
    for (u16 i = 0; i < (u32)defaultWepNum; i++)
        plWep[i]->zanzouOn = flag;
}

void cPl01::roku_end_set()
{
}

int cPl01::cPl01_Keyck_ryuha4_0()
{
    return (padBit & get_RyuhaBatton(4)) != 0;
}

int cPl01::cPl01_Keyck_ryuha3_0()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

int cPl01::cPl01_Keyck_ryuha1_0()
{
    return (padBit & get_RyuhaBatton(1)) != 0;
}

int cPl01::cPl01_Keyck_ryuha1_1()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK)
        return 1;
    return 0;
}

int cPl01::cPl01_Keyck_ryuha1_2()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

int cPl01::cPl01_Keyck_ryuha1_3()
{
    return (padBit & PL_PAD_BIT_MOVE) != 0;
}
