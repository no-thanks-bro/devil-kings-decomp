/* Xavier ("Q-Ball" in the English texts): fights with a cannon on each hand and flies with a jet. He also exists as a machine,
   which has its own sounds. */
#include "cObj.h"
#include "cPl11.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCockpit.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "caplib.h"
#include "global.h"
#include "sub.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_SHOT = 130,
    MOT_SHOT_LOOP = 131,
    MOT_SHOT_END = 132,
    MOT_RYUHA1 = 140,
    MOT_RYUHA2 = 150,
    MOT_RYUHA3 = 160,
    MOT_RYUHA3_RUSH = 161,
    MOT_RYUHA3_END = 162,
    MOT_RYUHA3_FALL = 163,
    MOT_RYUHA4 = 170,
    MOT_RYUHA5 = 180
};

/* The effects */
enum
{
    EFF_RYUHA1_2 = 0x1DE,
    EFF_SHOT = 0x1F1,
    EFF_RYUHA1 = 0x245,
    EFF_SP_COMBO_2 = 0x249,
    EFF_SP_COMBO = 0x24C,
    EFF_LAND = 0x267,
    EFF_LAND_END = 0x268,
    EFF_RYUHA5 = 0x272,
    EFF_RYUHA2 = 0x273,
    EFF_JET_WEAK = 0x274,
    EFF_JET_WEAK_SMOKE = 0x278,
    EFF_RYUHA3_START = 0x279,
    EFF_RYUHA3_STOP = 0x27A,
    EFF_RYUHA3_END = 0x27B,
    EFF_L_ATTACK_8 = 0x27E,
    EFF_JET = 0x27F,
    EFF_JET_SMOKE = 0x280,
    EFF_RYUHA4 = 0x281,
    EFF_MECHA_DIE = 0x3B7,
    EFF_MECHA_DIE_FIRE = 0x3B8, /* small flames, smoke and sparks */
    EFF_MECHA = 0x3CB,
    EFF_MECHA_L_ATTACK = 0x442,
    EFF_WEP2 = 0x489,
    EFF_WEP4 = 0x48A,
    EFF_WEP5 = 0x48F,
    EFF_RYUHA3_END_WATER = 0x4CD,
    EFF_LAND_END_WATER = 0x4CE,
    EFF_LAND_WATER = 0x4CF
};

/* cPl::get_PlId() of the two machine versions */
enum
{
    ID_MECHA = PL_ID_MECHA,
    ID_MECHA_EMPL = EM_ID_PL_LAST /* the same as an enemy or an ally */
};

/* cPl::plEmBankNo of the machine: the sounds of its light attacks (the others: MECHA_SE_... in cPl.h) */
enum
{
    MECHA_SE_L_ATTACK_1 = 16,
    MECHA_SE_L_ATTACK_2 = 17,
    MECHA_SE_L_ATTACK_3 = 18,
    MECHA_SE_L_ATTACK_4 = 19,
    MECHA_SE_L_ATTACK_8 = 20
};

enum
{
    RYUHA_ARMOR = 4 /* the special attack with the pieces of armour */
};

/* plWep */
enum
{
    WEP_SP = 2,     /* for the super combo; one that the AI plays has none */
    WEP_RYUHA1 = 3, /* only used in special attack 1 */
    WEP_ARMOR = 4   /* the pieces of armour of special attack 4 */
};

/* cPl::ckPlFlagBits: what is active now */
enum
{
    CK_MECHA_EFF = 0x1,
    CK_MECHA_DIE = 0x2,
    CK_WEP_EFF = 0x4,
    CK_WEP_EFF_EVENT = 0x8, /* the same in a cutscene */
    CK_MECHA_DIE_SE = 0x10  /* every second spark has a sound */
};

enum
{
    SEQ_NO_WEP_EFF = 0x40000000, /* in a cutscene: the weapons without their effect */
    ARMOR_MAX = 5,               /* the pieces of armour of special attack 4 */
    PARTS_WHEEL = 29, /* the machine: this joint and the next one turn */
    SHOT_NUM = 3                 /* how many shots at most while the button is pressed again and again */
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 4}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {{0}, {0}, {0}, {1}, {0}, {1}};

cPl11::cPl11()
{
}

cPl11::~cPl11()
{
}

void cPl11::CreateWeapon()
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
    if (!check_EmPl()) {
        get_pPlWep()[WEP_SP] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL11_SP, isEmPl));
        plWep[WEP_SP]->zanzouOn = 0;
        plWep[WEP_SP]->subKind = 2;
    }
    for (u16 i = 0; i < RYUHA_USE_MAX; i++) {
        switch (ryuhaNo[i]) {
        case 1:
            get_pPlWep()[WEP_RYUHA1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL11_RYUHA1, isEmPl));
            plWep[WEP_RYUHA1]->zanzouOn = 0;
            plWep[WEP_RYUHA1]->subKind = 1;
            break;
        case 4:
            for (u16 j = 0; j < ARMOR_MAX; j++) {
                get_pPlWep()[j + WEP_ARMOR] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL11_ARMOR, isEmPl));
                plWep[j + WEP_ARMOR]->zanzouOn = 0;
                plWep[j + WEP_ARMOR]->subKind = j;
            }
            break;
        }
    }
}

/* A hit that he takes, or the start of the super combo, removes the effects of special attack 1; the machine loses its own when it dies. */
void cPl11::plCk()
{
    if ((nowDamage > 0 || rno1 == PL_RNO1_SP_PREPARE || rno1 == PL_RNO1_SP_COMBO) && (plStatusOld & PL_STATUS_RYUHA) &&
        nowAttackType == CPL_ATK_TYPE_RYUHA1) {
        effect_sys.eff_del(EFF_RYUHA1, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
        effect_sys.eff_del(EFF_RYUHA1_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
    }
    int id = get_PlId();
    if ((id == ID_MECHA || id == ID_MECHA_EMPL) && (ckPlFlagBits & CK_MECHA_EFF) && (emflg & EMFLG_DIE_EVENT)) {
        effect_sys.eff_del(EFF_MECHA, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
        ckPlFlagBits &= ~CK_MECHA_EFF;
    }
}

/* How the machine breaks down, and the effect of the weapons, which is off during special attack 1 and the super combo. */
void cPl11::seqFreeChk(u32 seq)
{
    int id = get_PlId();
    f32 frame = motion.motion[MOTION_HALF_0].frame;

    if (id == ID_MECHA) {
        if (rno1 == PL_RNO1_DIE) {
            if (motFramePassCheck(245.0f)) {
                effect_sys.emi_set(EFF_MECHA_DIE, NULL, NULL, worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                mechaTimer = 0;
                SndSE.seReq3D(Game.get_pRoom()->stageBankNo, 61, pos, 0, 0, 0, 0);
            }
            if (frame <= 245.0f)
                mecha_die_eff_set();
            if (motFramePassCheck(120.0f))
                SndSE.seReq3D(Game.get_pRoom()->stageBankNo, 60, pos, 0, 0, 0, 0);
        } else if (rno1 == PL_RNO1_FLY_DIE) {
            if (!(ckPlFlagBits & CK_MECHA_DIE)) {
                if (dmStatus & PL_DMST_FLY_BOUND) {
                    effect_sys.emi_set(EFF_MECHA_DIE, NULL, NULL, worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                    mechaTimer = 0;
                    ckPlFlagBits |= CK_MECHA_DIE;
                    SndSE.seReq3D(Game.get_pRoom()->stageBankNo, 60, pos, 0, 0, 0, 0);
                    SndSE.seReq3D(Game.get_pRoom()->stageBankNo, 61, pos, 0, 0, 0, 0);
                } else {
                    mecha_die_eff_set();
                }
            }
        }
    }
    if (check_EmPl() && (emflg & EMFLG_DIE_EVENT)) {
        if (ckPlFlagBits & CK_WEP_EFF)
            AttrWepEffDel(CK_WEP_EFF);
    }
    if (!(emflg & EMFLG_DIE_EVENT)) {
        if (nowAttackType == CPL_ATK_TYPE_SP || nowAttackType == CPL_ATK_TYPE_RYUHA1) {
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

/* A spark every 5 to 15 frames until the machine explodes. */
void cPl11::mecha_die_eff_set()
{
    if (--mechaTimer <= 0) {
        effect_sys.emi_set(EFF_MECHA_DIE_FIRE, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        mechaTimer = GameRnd() % 11 + 5;
        ckPlFlagBits ^= CK_MECHA_DIE_SE;
        if (ckPlFlagBits & CK_MECHA_DIE_SE)
            SndSE.seReq3D(Game.get_pRoom()->stageBankNo, 61, pos, 0, 0, 0, 0);
    }
}

/* The effect of the weapons 2, 4 and 5. flag: CK_WEP_EFF, or CK_WEP_EFF_EVENT in a cutscene. */
void cPl11::AttrWepEffSet(u32 flag)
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
    case 5:
        effNo = EFF_WEP5;
        on = 1;
        break;
    }
    if (on) {
        effect_sys.emi_set(effNo, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], EFF_CORE_PRIORITY, kind, 0, group);
        effect_sys.emi_set(effNo, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], EFF_CORE_PRIORITY, kind, 0, group);
        ckPlFlagBits |= flag;
    }
}

void cPl11::AttrWepEffDel(u32 flag)
{
    u32 effNo;
    int kind = cEFF_SYSTEM::EFF_KIND_0;

    ckPlFlagBits &= ~flag;
    if (flag & CK_WEP_EFF_EVENT)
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
    effect_sys.eff_del(effNo, kind, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0);
    effect_sys.eff_del(effNo, kind, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0);
}

/* Where his attacks differ from what commonInitialize() has set. The shots (second attack, special attack 0), special
   attack 1 and the super combo hit allies too, but without damage. */
void cPl11::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    airSpeed = PL_AIR_SPEED;
    defaultWepNum = 2;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA0][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_L2][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK | ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK | ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (emflg & EMFLG_ENEMY) {
            attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_L2][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        } else {
            attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_L2][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        }
    }
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA0][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_L2][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_HIZA_TUKI;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA2][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA5][0] = ATK_CK_WORK::ATK_KIND_MEGUMI;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_SP][2] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_SP][3] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    for (u32 i = 0; i < ATTACK_STEP_MAX; i++)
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
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    partsAng = 0.0f;
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    mechaTimer = 0;
    rno0 = PL_RNO0_INIT;
}

void cPl11::Release()
{
    commonRelease();
}

void cPl11::r0_init()
{
    motion.setMotion(motionPtr, PL_MOT_WAIT, NULL, 0, sequencePtr, PL_MOT_WAIT, 0.0f, 0.0f, _Motion::FLAG_LOOP);
    rno0 = PL_RNO0_MOVE;
    effect_sys.emi_set(PL_EFF_BIG_KAGE_BODY, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ROOT])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_BODY_2, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ROOT])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ELBOW_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_WRIST_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_R])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_FOOT_R])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    /* a slip: the left knee a second time; the left foot and the right arm get none */
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    VEC effPos = {0.0f, -2.4f, 0.0f, 1.0f};
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, effPos, NULL, getPartsPtr(PL_PARTS_KNEE_L)->worldMat, this, EFF_CORE_10, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, effPos, NULL, getPartsPtr(PL_PARTS_KNEE_R)->worldMat, this, EFF_CORE_10, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    int id = get_PlId();
    if (id == ID_MECHA || id == ID_MECHA_EMPL) {
        effect_sys.emi_set(EFF_MECHA, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        ckPlFlagBits |= CK_MECHA_EFF;
    }
}

/* Eight attacks; from the fourth to the seventh the jet is on (timer4). The machine has its own sounds. */
void cPl11::r1_lAttack()
{
    switch (rno2) {
    case 0: {
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK + attackStep * 2, NULL, 0, sequencePtr,
                         PL_MOT_L_ATTACK + attackStep * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        plPadInputClear();
        attackStep++;
        if (attackStep >= 5 && attackStep <= 7)
            timer4 = 0;
        else
            timer4 = -1;
        int id = get_PlId();
        if (id == ID_MECHA || id == ID_MECHA_EMPL)
            effect_sys.emi_set(EFF_MECHA_L_ATTACK, NULL, NULL, getPartsPtr(PL_PARTS_HEAD)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        rno2 = 1;
    }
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
            } else {
                switch (attackStep) {
                case 8:
                    if (motFramePassCheck(12.0f))
                        effect_sys.emi_set(EFF_L_ATTACK_8, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    break;
                case 4:
                    if (motFramePassCheck(14.0f))
                        timer4 = 0;
                    set_jet_eff(1);
                    break;
                case 7:
                    if (motFramePassCheck(19.0f))
                        timer4 = -1;
                    set_jet_eff(1);
                    break;
                case 5:
                case 6:
                    set_jet_eff(1);
                    break;
                }
                if (get_PlId() == ID_MECHA) {
                    switch (attackStep) {
                    case 1:
                        if (motFramePassCheck(17.0f))
                            SndSE.seReq3D(get_plEmBankNo(), MECHA_SE_L_ATTACK_1, pos, 0, 0, 0, 0);
                        break;
                    case 2:
                        if (motFramePassCheck(25.0f))
                            SndSE.seReq3D(get_plEmBankNo(), MECHA_SE_L_ATTACK_2, pos, 0, 0, 0, 0);
                        break;
                    case 3:
                        if (motFramePassCheck(10.0f))
                            SndSE.seReq3D(get_plEmBankNo(), MECHA_SE_L_ATTACK_3, pos, 0, 0, 0, 0);
                        break;
                    case 4:
                        if (motFramePassCheck(10.0f))
                            SndSE.seReq3D(get_plEmBankNo(), MECHA_SE_L_ATTACK_4, pos, 0, 0, 0, 0);
                        break;
                    case 8:
                        if (motFramePassCheck(13.0f))
                            SndSE.seReq3D(get_plEmBankNo(), MECHA_SE_L_ATTACK_8, pos, 0, 0, 0, 0);
                        break;
                    }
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

void cPl11::r1_lAttackBack()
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

/* He shoots with both hands, up to SHOT_NUM times as long as the button is pressed again each time. */
void cPl11::r1_l2Attack()
{
    setAttackType(CPL_ATK_TYPE_L2);
    switch (rno2) {
    case 0: /* preparing */
        rno2++;
        attackStep = 1;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_SHOT, NULL, 0, sequencePtr, MOT_SHOT, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* the shots */
        rno2++;
        motion.setMotion(motionPtr, MOT_SHOT_LOOP, NULL, 0, sequencePtr, MOT_SHOT_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP);
        timer = SHOT_NUM;
        timer2 = 0;
        /* fall through */
    case 3: /* after each shot: button not pressed again = 4; SHOT_NUM shots at most */
        if (cPl11_Keyck_ryuha0_0() == 1)
            timer2 = 1;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                if (--timer > 0) {
                    if (timer2 == 0)
                        rno2++;
                    else
                        timer2 = 0;
                } else {
                    rno2++;
                }
            } else {
                if (motFramePassCheck(1.0f)) {
                    effect_sys.emi_set(EFF_SHOT, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_SHOT, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
                if (motFramePassCheck(6.0f)) {
                    int partsNo[2] = {PL_PARTS_HAND_R, PL_PARTS_HAND_L};
                    for (u16 i = 0; i < 2; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL11, this, partsNo[i]);
                        if (tobiNo >= 0) {
                            TOBI_ATTACK_DATA data;
                            data.mat = getPartsPtr(partsNo[i])->worldMat[0];
                            set_plAtkWork(&data.atk, 2.0f, (CPL_ATK_TYPE)nowAttackType, 1, 6);
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, SHOT_NUM - timer, NULL);
                            tobiNo = TOBI_NONE;
                        }
                    }
                }
            }
        }
        break;
    case 4: /* the way back */
        rno2++;
        motion.setMotion(motionPtr, MOT_SHOT_END, NULL, 0, sequencePtr, MOT_SHOT_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

void cPl11::r1_l2AttackBack()
{
    pl_to_normal();
}

/* A shot in the air: it hits right in front of him and pushes him back. */
void cPl11::r1_lAttackJump()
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
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = -1.0f;
        dmMove[3] = 1.0f;
        timer = 0;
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
            } else {
                if (motFramePassCheck(6.0f)) {
                    effect_sys.emi_set(EFF_SHOT, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_SHOT, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    copyVec(airMove, unitVec);
                    timer = 1;
                    speedY = 0.0f;
                }
                f32 frame = motion.motion[MOTION_HALF_0].frame;
                if (frame >= 6.0f && frame <= 12.0f) {
                    ATK_CK_WORK work;
                    VEC hitPos = {0.0f, -2.0f, 16.0f, 1.0f};
                    VEC oldHitPos;

                    sceVu0ApplyMatrix(oldHitPos, get_oldLMat()[0], hitPos);
                    sceVu0ApplyMatrix(hitPos, getWMat2()[0], hitPos);
                    pl_AttackCk(&work, 14.0f, hitPos, oldHitPos, CPL_ATK_TYPE_JUMP_L, attackStep, 6);
                }
                if (timer) {
                    MTX mat;

                    sceVu0RotMatrixY(mat, unitMat, ang[1]);
                    sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
                }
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

/* He stops in the air and comes down with a heavy attack. */
void cPl11::r1_hAttackJump()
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
        timer4 = -1;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
            else if (motFramePassCheck(16.0f))
                timer4 = 0;
            set_jet_eff(0);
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
        set_jet_eff(0);
        break;
    case 4: /* landing */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        if (floorFlag & FLOOR_WATER)
            effect_sys.emi_set(EFF_LAND_WATER, NULL, NULL, worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        else
            effect_sys.emi_set(EFF_LAND, NULL, NULL, worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_LAND, pos);
        copyVec(airMove, unitVec);
        /* fall through */
    case 5: {
        plStatus |= PL_STATUS_H_ATK_LAND | PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                pl_to_normal();
            } else if (motFramePassCheck(60.0f)) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_LAND_END_WATER, NULL, NULL, worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                else
                    effect_sys.emi_set(EFF_LAND_END, NULL, NULL, worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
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

/* The same as r1_l2Attack. */
void cPl11::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0: /* preparing */
        rno2++;
        attackStep = 1;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_SHOT, NULL, 0, sequencePtr, MOT_SHOT, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* the shots */
        rno2++;
        motion.setMotion(motionPtr, MOT_SHOT_LOOP, NULL, 0, sequencePtr, MOT_SHOT_LOOP, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP);
        timer = SHOT_NUM;
        timer2 = 0;
        /* fall through */
    case 3: /* after each shot: button not pressed again = 4; SHOT_NUM shots at most */
        if (cPl11_Keyck_ryuha0_0() == 1)
            timer2 = 1;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                if (--timer > 0 && timer2 != 0)
                    timer2 = 0;
                else
                    rno2++;
            } else {
                if (motFramePassCheck(1.0f)) {
                    effect_sys.emi_set(EFF_SHOT, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    effect_sys.emi_set(EFF_SHOT, NULL, NULL, plWep[1]->getPartsPtr(0)->worldMat, plWep[1], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
                if (motFramePassCheck(6.0f)) {
                    int partsNo[2] = {PL_PARTS_HAND_R, PL_PARTS_HAND_L};
                    for (u16 i = 0; i < 2; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL11, this, partsNo[i]);
                        if (tobiNo >= 0) {
                            TOBI_ATTACK_DATA data;
                            data.mat = getPartsPtr(partsNo[i])->worldMat[0];
                            set_plAtkWork(&data.atk, 2.0f, (CPL_ATK_TYPE)nowAttackType, 1, 6);
                            TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PL_PARTS_HAND_R)->worldMat[0]);
                            TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
                            tobiNo = TOBI_NONE;
                        }
                    }
                }
            }
        }
        break;
    case 4: /* the way back */
        rno2++;
        motion.setMotion(motionPtr, MOT_SHOT_END, NULL, 0, sequencePtr, MOT_SHOT_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

int cPl11::cPl11_Keyck_ryuha0_0()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

/* From frame 75 to 284 all enemies around him are brought to their knees. */
void cPl11::r1_Attack_ryuha1()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    switch (rno2) {
    case 0: {
        int step = 1;
        rno2 = step;
        attackStep = step;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        plWep[WEP_RYUHA1]->wepFlag |= cPlWep::WEP_FLAG_RESET_MOVE;
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(75.0f)) {
                    effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    if (!check_EmPl())
                        effect_sys.emi_set(EFF_RYUHA1_2, NULL, NULL, worldMat, this, 0,
                                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
                f32 frame = motion.motion[MOTION_HALF_0].frame;
                if (frame >= 75.0f && frame < 285.0f) {
                    ATK_CK_WORK work;
                    VEC hitPos = {0.0f, 0.0f, 0.0f, 1.0f};
                    VEC oldHitPos;

                    set_plAtkWork(&work, 30.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                    sceVu0ApplyMatrix(oldHitPos, get_oldLMat()[0], hitPos);
                    sceVu0ApplyMatrix(hitPos, getWMat2()[0], hitPos);
                    if (Attack_ck(*this, hitPos, oldHitPos, work))
                        setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
                }
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* He shoots three projectiles at once, at frame 70. */
void cPl11::r1_Attack_ryuha2()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0: {
        int step = 1;
        rno2 = step;
        attackStep = step;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else {
                if (motFramePassCheck(70.0f)) {
                    for (u16 i = 0; i < 3; i++) {
                        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL11_RYUHA2, this, PL_PARTS_ROOT);
                        if (tobiNo >= 0) {
                            TOBI_ATTACK_DATA data;
                            data.mat = worldMat[0];
                            set_plAtkWork(&data.atk, 2.0f, (CPL_ATK_TYPE)nowAttackType, 1, 9);
                            TobiCtrl.Tobi_Control(tobiNo, worldMat[0]);
                            TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, i, NULL);
                            tobiNo = TOBI_NONE;
                        }
                    }
                    plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
                }
                if (motFramePassCheck(15.0f))
                    effect_sys.emi_set(EFF_RYUHA2, NULL, NULL, worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* He rushes forward with the jet and hits the enemies in front of him. */
void cPl11::r1_Attack_ryuha3()
{
    MTX mat;

    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    switch (rno2) {
    case 0: /* preparing; hits from frame 35 on */
        rno2++;
        attackStep = 1;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_RYUHA3, NULL, 0, sequencePtr, MOT_RYUHA3, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        timer4 = -1;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
            } else {
                if (motFramePassCheck(30.0f)) {
                    effect_sys.emi_set(EFF_RYUHA3_START, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    timer4 = 0;
                }
                set_jet_eff(0);
            }
            if (motion.motion[MOTION_HALF_0].frame >= 35.0f)
                rush_hit_set();
        }
        break;
    case 2: /* the rush, for two rounds of the motion */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA3_RUSH, NULL, 0, sequencePtr, MOT_RYUHA3_RUSH, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        plFlag |= PLFLG_AIR;
        copyVec(airMove, unitVec);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = 1.9f;
        dmMove[3] = 1.0f;
        timer = 2;
        speedY = -gravityDef;
        gravity = 0.0f;
        timer2 = 0;
        /* fall through */
    case 3: /* at its end: still above the ground = 4, else 6 */
        sceVu0RotMatrixY(mat, unitMat, ang[1]);
        sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
        if (!motStopTimer) {
            if (--timer2 <= 0) {
                timer2 = 20;
                padVibReq(PL_VIB_0, 20, 0, 0, 0, 0, NULL);
            }
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                if (--timer <= 0) {
                    effect_sys.emi_set(EFF_RYUHA3_STOP, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    if (plFlag & PLFLG_GROUND) {
                        rno2 = 6;
                        plFlag &= ~PLFLG_AIR;
                    } else {
                        rno2++;
                    }
                }
            } else {
                set_jet_eff(0);
            }
            rush_hit_set();
        }
        break;
    case 4: /* falling */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA3_FALL, NULL, 0, sequencePtr, MOT_RYUHA3_FALL, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        gravity = gravityDef;
        /* fall through */
    case 5: /* until the ground is reached */
        sceVu0RotMatrixY(mat, unitMat, ang[1]);
        sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        break;
    case 6: /* coming to a stop */
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA3_END, NULL, 0, sequencePtr, MOT_RYUHA3_END, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        padVibReq(PL_VIB_1, 30, 0, 0x80, 0, 0, NULL);
        /* fall through */
    case 7:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
            } else if (motFramePassCheck(10.0f)) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_RYUHA3_END_WATER, NULL, NULL, worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                else
                    effect_sys.emi_set(EFF_RYUHA3_END, NULL, NULL, worldMat, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* The hit in front of him during the rush. */
void cPl11::rush_hit_set()
{
    ATK_CK_WORK work;
    VEC hitPos = {0.0f, 12.0f, 8.0f, 1.0f};
    VEC oldHitPos;

    sceVu0ApplyMatrix(oldHitPos, get_oldWMat()[0], hitPos);
    sceVu0ApplyMatrix(hitPos, getWMat2()[0], hitPos);
    pl_AttackCk(&work, 12.0f, hitPos, oldHitPos, CPL_ATK_TYPE_RYUHA3, 1, 9);
}

/* Five pieces of armour protect him until hits have broken them (cPlWep1107). */
void cPl11::r1_Attack_ryuha4()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    setDmCnt(2);
    switch (rno2) {
    case 0: {
        int step = 1;
        rno2 = step;
        attackStep = step;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        plFlag &= ~PLFLG_ARMOR;
        armorNum = 0;
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
        /* fall through */
    case 1: /* only reached from case 0 */
        rno2++;
        /* fall through */
    case 2: /* at frame 2 he gets the armour */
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

/* A touch of the right hand (frames 68 to 80): a soldier without a name dies at once (ATK_KIND_MEGUMI). */
void cPl11::r1_Attack_ryuha5()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA5);
    switch (rno2) {
    case 0: {
        int step = 1;
        rno2 = step;
        attackStep = step;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        motion.setMotion(motionPtr, MOT_RYUHA5, NULL, 0, sequencePtr, MOT_RYUHA5, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            if (motFramePassCheck(0.0f))
                effect_sys.emi_set(EFF_RYUHA5, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            if (frame >= 68.0f && frame <= 80.0f) {
                ATK_CK_WORK work;
                VEC hitPos = {0.0f, 0.0f, 0.0f, 1.0f};

                sceVu0ApplyMatrix(hitPos, getPartsPtr(PL_PARTS_HAND_R)->getWMat2()[0], hitPos);
                pl_AttackCk(&work, 10.0f, hitPos, hitPos, CPL_ATK_TYPE_RYUHA5, 1, 9);
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* An attack all around (frames 24 to 28), nine projectiles that come down in three groups, each nearer than the last
   (frames 120, 156 and 190), and two more attacks (frames 272 to 282 and 398 to 408). The weapon of the super combo hits
   too, until frame 61 and from frame 259 on (cPlWep1100). */
void cPl11::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_SP);
    switch (rno2) {
    case 0: {
        int step = 1;
        rno2 = step;
        attackStep = step;
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        plWep[WEP_SP]->wepFlag |= cPlWep::WEP_FLAG_RESET_MOVE;
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        effect_sys.emi_set(EFF_SP_COMBO, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        setSpComboLight(1, 30);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        plCameraReq(PL_CAMERA_SP_COMBO, 0);
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
    }
        /* fall through */
    case 1:
        if (motStopTimer)
            break;
        if (motion.moveMotion() == _Motion::STATE_END) {
            /* a slip: the effect has EFF_KIND_PL_ATTACK, so this finds nothing */
            effect_sys.eff_del(EFF_SP_COMBO, cEFF_SYSTEM::EFF_KIND_0, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
            pl_to_normal();
            plSpComboEndProc();
        } else {
            if (motFramePassCheck(380.0f) == 1)
                Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            if (motFramePassCheck(22.0f))
                effect_sys.emi_set(EFF_SP_COMBO_2, NULL, NULL, worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (frame >= 24.0f && frame <= 28.0f) {
                ATK_CK_WORK work;
                VEC hitPos = {0.0f, 7.0f, 0.0f, 1.0f};
                VEC oldHitPos;

                sceVu0ApplyMatrix(oldHitPos, get_oldLMat()[0], hitPos);
                sceVu0ApplyMatrix(hitPos, getWMat2()[0], hitPos);
                pl_AttackCk(&work, 20.0f, hitPos, oldHitPos, CPL_ATK_TYPE_SP, 1, 9);
            }
            if (motFramePassCheck(44.0f))
                Flg_on(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(111.0f))
                Flg_off(Sys.stopFlag, STOP_ENEMY);
            if (frame >= 272.0f && frame <= 282.0f) {
                attackStep = 3;
                ATK_CK_WORK work;
                VEC hitPos = {0.0f, 0.0f, 0.0f, 1.0f};
                VEC oldHitPos;

                sceVu0ApplyMatrix(oldHitPos, get_oldLMat()[0], hitPos);
                sceVu0ApplyMatrix(hitPos, getWMat2()[0], hitPos);
                pl_AttackCk(&work, 20.0f, hitPos, oldHitPos, CPL_ATK_TYPE_SP, 3, 9);
                retSpComboLight(30);
            }
            if (frame >= 398.0f && frame <= 408.0f) {
                ATK_CK_WORK work;
                VEC hitPos = {0.0f, 7.0f, 0.0f, 1.0f};
                VEC oldHitPos;

                sceVu0ApplyMatrix(oldHitPos, get_oldLMat()[0], hitPos);
                sceVu0ApplyMatrix(hitPos, getWMat2()[0], hitPos);
                pl_AttackCk(&work, 20.0f, hitPos, oldHitPos, CPL_ATK_TYPE_SP, 4, 9);
            }
            /* the three groups of projectiles */
            int no = 0;
            int on = 0;
            if (motFramePassCheck(120.0f))
                on = 1;
            if (motFramePassCheck(156.0f)) {
                on = 1;
                no = 1;
            }
            if (motFramePassCheck(190.0f)) {
                on = 1;
                no = 2;
            }
            if (on) {
                f32 dist[3] = {150.0f, 100.0f, 50.0f};
                VEC center;
                VEC back;
                VEC dir;
                VEC koten;
                VEC start;
                MTX mat;
                VEC end;
                u32 hit;

                center[0] = 0.0f;
                center[1] = 15.0f;
                center[2] = dist[no];
                center[3] = 1.0f;
                sceVu0RotMatrixY(mat, unitMat, ang[1]);
                sceVu0ApplyMatrix(center, mat[0], center);
                capVu0AddVectorXYZ(center, pos, center);
                copyVec(start, pos);
                start[1] += 15.0f;
                copyVec(end, center);
                u32 *poly = cAD.HitCheck(hit, start, end, ATARI_GROUND | ATARI_GROUND_PL | ATARI_WALL | ATARI_WALL_PL,
                                         0, 0, NULL, NULL);
                /* something is in the way: the group comes down in front of it */
                if (hit) {
                    cAD.getKoten(poly, 0, koten);
                    capVu0SubVectorXYZ(dir, end, start);
                    capVu0NormalizeW(dir, dir);
                    capVu0ScaleVector(back, dir, 1.415f);
                    capVu0SubVectorXYZ(center, koten, back);
                }
                f32 shotAng[3][4] = {
                    {-90.0f, 90.0f, -90.0f, 90.0f}, {-90.0f, 0.0f, 90.0f, 0.0f}, {-90.0f, 90.0f, 0.0f, 0.0f}};
                f32 shotDist[3][4] = {
                    {20.0f, 20.0f, 40.0f, 40.0f}, {30.0f, 0.0f, 30.0f, 0.0f}, {20.0f, 20.0f, 0.0f, 0.0f}};

                for (u16 i = 0; i < 4 - no; i++) {
                    VEC target;

                    target[0] = 0.0f;
                    target[1] = 0.0f;
                    target[2] = shotDist[no][i];
                    target[3] = 1.0f;
                    sceVu0RotMatrixY(mat, unitMat, Adjust_theta(ang[1] + shotAng[no][i] * (PI / 180.0f)));
                    sceVu0ApplyMatrix(target, mat[0], target);
                    capVu0AddVectorXYZ(target, center, target);
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_PL11_SP, this, PL_PARTS_ROOT);
                    if (tobiNo >= 0) {
                        TOBI_ATTACK_DATA data;
                        data.mat = worldMat[0];
                        set_plAtkWork(&data.atk, 45.0f, CPL_ATK_TYPE_SP, 2, 6);
                        TobiCtrl.Tobi_Control(tobiNo, worldMat[0]);
                        TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, 0, &target);
                        tobiNo = TOBI_NONE;
                    }
                }
                padVibReq(PL_VIB_1, 30, 0, 0x80, 0, 0, NULL);
            }
            if (motFramePassCheck(60.0f))
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
        }
        break;
    }
}

/* The effects of the jet, while timer4 is not negative. */
void cPl11::set_jet_eff(u8 strong)
{
    int effNo;
    int effNoSmoke;

    if (strong) {
        effNo = EFF_JET;
        effNoSmoke = EFF_JET_SMOKE;
    } else {
        effNo = EFF_JET_WEAK;
        effNoSmoke = EFF_JET_WEAK_SMOKE;
    }
    if (timer4 >= 0) {
        timer4 %= 2;
        if (timer4 == 0)
            effect_sys.emi_set(effNo, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer4++;
        effect_sys.emi_set(effNoSmoke, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
}

/* The wheels of the machine turn. */
void cPl11::parts_rot_proc()
{
    int id = get_PlId();

    if (id == ID_MECHA || id == ID_MECHA_EMPL) {
        MTX mat;
        VEC partsPos;
        cParts *parts;

        parts = getPartsPtr(PARTS_WHEEL);
        partsAng = Adjust_theta(partsAng + 11.0f * (PI / 180.0f));
        sceVu0RotMatrixX(mat, unitMat, partsAng);
        copyVec(partsPos, parts->getLMat2()[3]);
        capVu0MulMatrix2(parts->getLMat2(), mat, parts->getLMat2());
        copyVec(parts->getLMat2()[3], partsPos);
        parts = getPartsPtr(PARTS_WHEEL + 1);
        sceVu0RotMatrixX(mat, unitMat, partsAng);
        copyVec(partsPos, parts->getLMat2()[3]);
        capVu0MulMatrix2(parts->getLMat2(), mat, parts->getLMat2());
        copyVec(parts->getLMat2()[3], partsPos);
    }
}

/* No new armour as long as a piece of the old one is left. */
int cPl11::plRyuhaOkCk(u8 no)
{
    if (no == RYUHA_ARMOR && armorNum)
        return 0;
    return 1;
}
