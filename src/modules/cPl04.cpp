/* Nouhime ("Lady Butterfly" in the English texts): fights with two guns and kicks; two of her special attacks use a larger gun. */
#include "cObj.h"
#include "cPl04.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cGame.h"
#include "cVib.h"
#include "cVoice.h"
#include "caplib.h"
#include "global.h"
#include "libc.h"
#include "main.h"
#include "pad.h"

/* The effects */
enum
{
    EFF_COMBO_4 = 0x23,
    EFF_COMBO_0_R = 0xC6,
    EFF_COMBO_0_L = 0xC7,
    EFF_COMBO_1_R = 0xC8,
    EFF_COMBO_2 = 0xC9,
    EFF_GROUND_HIT = 0xCC,
    EFF_RYUHA0 = 0xCD,
    EFF_H_ATTACK_JUMP = 0xCE,
    EFF_SP_COMBO = 0xCF,
    EFF_RYUHA1_ATTACK = 0xD0,
    EFF_RYUHA1_WEP = 0xD1,
    EFF_RYUHA1_ATTACK_2 = 0xD2,
    EFF_RYUHA1 = 0xD5,
    EFF_SHOT_HAND = 0x1AC,
    EFF_GROUND_HIT_WATER = 0x212,
    EFF_RYUHA4 = 0x248,
    EFF_RYUHA5 = 0x263,
    EFF_WEP2 = 0x26A,
    EFF_WEP4 = 0x26B,
    EFF_COMBO_3 = 0x26C,
    EFF_SHOT_2 = 0x2A8,
    EFF_COMBO_1_L = 0x366,
    EFF_COMBO_4_ARM = 0x3B2,
    EFF_RYUHA5_WEP = 0x439
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_SP_COMBO = 10,
    SE_SP_COMBO_2 = 11
};

/* The player's own bits of the sequences (the common ones: PL_SEQ) */
enum
{
    SEQ_SHOT = 0x4000,
    SEQ_SHOT_R = 0x1000000,
    SEQ_SHOT_L = 0x2000000,
    SEQ_NEXT = 0x8000000,      /* the attack can go on from here */
    SEQ_WEP_HIDE = 0x20000000, /* with SEQ_WEP_OFF: the guns stay hidden afterwards */
    SEQ_WEP_OFF = 0x40000000   /* the guns are hidden in this frame */
};

/* plWep */
enum
{
    WEP_GUN_R,
    WEP_GUN_L,
    WEP_GATLING,
    WEP_LONG_GUN
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {0, 0.0f, 0.0f, -5.0f, 0.5f, 0.0f, 0.0f, 0, 7},
    {ATK_PARAM::ATK_PARAM_FLY | ATK_PARAM::ATK_PARAM_ZMOVE | ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 60.0f * 0.01f,
     0.8f * 0.1f, 1.0f, 0.0f, 0, 8}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0},
    {0},
    {0},
    {0},
    {0, 0, 2, 0, 0, 0, 0, 0}, /* CPL_ATK_TYPE_RYUHA1 */
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {0},
    {1, 0, 0, 0, 0, 0, 0, 0} /* CPL_ATK_TYPE_SP */
};

/* The muzzle flash of one of the two guns. */
static inline void setShotEff(cPl04 *pl, int no)
{
    switch (pl->wepKind) {
    case 1:
    case 4:
        effect_sys.emi_set(EFF_SHOT_2, NULL, NULL, pl->plWep[no]->getPartsPtr(0)->worldMat, pl, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    default:
        effect_sys.emi_set(EFF_COM_SHOT, NULL, NULL, pl->plWep[no]->getPartsPtr(0)->worldMat, pl, 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    }
}

cPl04::cPl04()
{
}

cPl04::~cPl04()
{
}

/* The two guns, and for the special attacks 1 and 2, if one of them is equipped, the larger gun it needs. */
void cPl04::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;

    get_CreateWepData(id0, id1, isEmPl);
    if (id0 != WEP_NONE) {
        get_pPlWep()[WEP_GUN_R] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, isEmPl));
        plWep[WEP_GUN_R]->zanzouOn = 1;
        plWep[WEP_GUN_R]->wepNo = 0;
    }
    if (id0 != WEP_NONE) { /* a slip: tests id0 instead of id1 */
        get_pPlWep()[WEP_GUN_L] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
        plWep[WEP_GUN_L]->zanzouOn = 1;
        plWep[WEP_GUN_L]->wepNo = 1;
    }
    switch (ryuhaNo[0]) {
    case 0:
        break;
    case 1:
        get_pPlWep()[WEP_LONG_GUN] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL04 + 6), isEmPl));
        plWep[WEP_LONG_GUN]->wepNo = 1;
        break;
    case 2:
        get_pPlWep()[WEP_GATLING] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL04 + 5), isEmPl));
        plWep[WEP_GATLING]->wepNo = 1;
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        break;
    }
    switch (ryuhaNo[1]) {
    case 0:
        break;
    case 1:
        get_pPlWep()[WEP_LONG_GUN] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL04 + 6), isEmPl));
        plWep[WEP_LONG_GUN]->wepNo = 1;
        break;
    case 2:
        get_pPlWep()[WEP_GATLING] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)(EM_ID_WEP_PL04 + 5), isEmPl));
        plWep[WEP_GATLING]->wepNo = 1;
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        break;
    }
}

/* Where her attacks differ from what commonInitialize() has set. Special attack 2 and the super combo hit allies too, but
   without damage. */
void cPl04::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    defaultWepNum = 2;
    airSpeed = PL_AIR_SPEED;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA0][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA1][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (!(emflg & EMFLG_ENEMY)) {
            attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        } else {
            attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        }
    }
    attackKind[CPL_ATK_TYPE_JUMP_L][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA0][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA1][0] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA1][1] = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    attackKind[CPL_ATK_TYPE_RYUHA1][2] = ATK_CK_WORK::ATK_KIND_FLY_HIGH_2;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA3][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA3][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA3][3] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA3][4] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA4][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA5][0] = ATK_CK_WORK::ATK_KIND_RENDA;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_HIKIYOSE2;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_L2][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][1] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L2][3] = ATK_CK_WORK::ATK_KIND_FLY;
    attackKind[CPL_ATK_TYPE_L2][4] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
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
    ryuhaHitSe[0][0].no = 51;
    ryuhaHitSe[1][0].no = 50;
    ryuhaHitSe[1][1].no = 44;
    ryuhaHitSe[2][0].no = 42;
    ryuhaHitSe[3][0].no = 51;
    ryuhaHitSe[3][1].no = 51;
    ryuhaHitSe[3][2].no = 51;
    ryuhaHitSe[3][3].no = 51;
    l2AttackHitSe[2] = 51;
    l2AttackHitSe[3] = 51;
    createYarareAtWork(PL_PARTS_TORSO, 0, 10.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    rno0 = PL_RNO0_INIT;
}

void cPl04::Release()
{
    commonRelease();
}

void cPl04::r0_init()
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

/* The directions of the stick (shotAng, stickAng): degrees, 0x10000 = once around */
enum
{
    ANG_45 = 0x2000,
    ANG_135 = 0x6000,
    ANG_225 = 0xA000,
    ANG_315 = 0xE000,
    ANG_MASK = 0xFFFF
};

/* Two shots, one with each gun. With the stick she shoots while she walks, the legs and the arms have motions of
   their own; if the stick has turned to the side by 45 to 135 degrees since the last attack without a turn, she turns with her
   whole body. Without it she stands. */
void cPl04::r1_lAttack()
{
    u8 motionNo;

    plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        if (plStatusOld & PL_STATUS_L_ATTACK) {
            if (attackStep > 8)
                attackStep = 0;
            isCombo = 1;
        } else {
            isCombo = 0;
            legMotNo = 0;
            attackStep = 0;
        }
        attackStep++;
        if (padBit & PL_PAD_BIT_MOVE) {
            Direction_ck();
            if (isCombo == 0)
                shotAng = stickAng;
            /* each side is tested in two parts where its range contains the angle 0 */
            if (turn == TURN_NONE) {
                if (shotAng > ANG_225 && shotAng < ANG_315) {
                    if ((stickAng > 0 && stickAng < ((shotAng + ANG_135) & ANG_MASK)) ||
                        (stickAng < ANG_MASK && stickAng > ((shotAng + ANG_45) & ANG_MASK)))
                        turn = TURN_L;
                } else {
                    if (stickAng > ((shotAng + ANG_45) & ANG_MASK) && stickAng < ((shotAng + ANG_135) & ANG_MASK))
                        turn = TURN_L;
                }
                if (shotAng > ANG_45 && shotAng < ANG_135) {
                    if ((stickAng > 0 && stickAng < ((shotAng - ANG_45) & ANG_MASK)) ||
                        (stickAng < ANG_MASK && stickAng > ((shotAng - ANG_135) & ANG_MASK)))
                        turn = TURN_R;
                } else {
                    if (stickAng > ((shotAng - ANG_135) & ANG_MASK) && stickAng < ((shotAng - ANG_45) & ANG_MASK))
                        turn = TURN_R;
                }
            } else if (turn == TURN_L) { /* after a turn only one to the other side can follow */
                turn = TURN_NONE;
                if (shotAng > ANG_45 && shotAng < ANG_135) {
                    if ((stickAng > 0 && stickAng < ((shotAng - ANG_45) & ANG_MASK)) ||
                        (stickAng < ANG_MASK && stickAng > ((shotAng - ANG_135) & ANG_MASK)))
                        turn = TURN_R;
                } else {
                    if (stickAng > ((shotAng - ANG_135) & ANG_MASK) && stickAng < ((shotAng - ANG_45) & ANG_MASK))
                        turn = TURN_R;
                }
            } else {
                turn = TURN_NONE;
                if (shotAng > ANG_225 && shotAng < ANG_315) {
                    if ((stickAng > 0 && stickAng < ((shotAng + ANG_135) & ANG_MASK)) ||
                        (stickAng < ANG_MASK && stickAng > ((shotAng + ANG_45) & ANG_MASK)))
                        turn = TURN_L;
                } else {
                    if (stickAng > ((shotAng + ANG_45) & ANG_MASK) && stickAng < ((shotAng + ANG_135) & ANG_MASK))
                        turn = TURN_L;
                }
            }
            wholeBody = 0;
            if (turn == TURN_L) {
                wholeBody = 1;
                side = 1;
                legMotNo = MOT_L_ATTACK_TURN_L;
                motion.setMotion(motionPtr, MOT_L_ATTACK_TURN_L, motionPtr, MOT_L_ATTACK_TURN_L, sequencePtr,
                                 MOT_L_ATTACK_TURN_L, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
            } else if (turn == TURN_R) {
                wholeBody = 1;
                side = 0;
                legMotNo = MOT_L_ATTACK_TURN_R;
                motion.setMotion(motionPtr, MOT_L_ATTACK_TURN_R, motionPtr, MOT_L_ATTACK_TURN_R, sequencePtr,
                                 MOT_L_ATTACK_TURN_R, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
            } else {
                shotAng = stickAng;
                wholeBody = 0;
                f32 blend = 0.0f;
                u8 legNo = MOT_L_ATTACK_LEG + side * MOT_L_ATTACK_SIDE_NUM;
                if (legNo != legMotNo)
                    motion.setMotionHalf(motionPtr, legNo, sequencePtr, legNo, 0.0f, blend,
                                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP, MOTION_HALF_0);
                legMotNo = legNo;
                armStep = ARM_STEP_SHOT;
                motionNo = MOT_L_ATTACK_ARM + side * MOT_L_ATTACK_SIDE_NUM;
                motion.setMotionHalf(motionPtr, motionNo, sequencePtr, motionNo, 0.0f, blend, _Motion::FLAG_ROOT_MOVE,
                                     MOTION_HALF_1);
            }
        } else {
            side = 0;
            turn = TURN_NONE;
            legMotNo = 0;
            wholeBody = 1;
            shotAng = stickAng;
            motion.setMotion(motionPtr, MOT_L_ATTACK_STAND, NULL, 0, sequencePtr, MOT_L_ATTACK_STAND, 0.0f, 0.0f,
                             _Motion::FLAG_ROOT_MOVE);
        }
        resetWepMove();
        rno2 = 1;
        plPadInputClear();
        /* fall through */
    case 1:
        if (!motStopTimer) {
            u32 seq;
            if (wholeBody) {
                if (motion.moveMotion() == _Motion::STATE_END)
                    pl_to_normal();
                seq = motion.motion[MOTION_HALF_0].seqFlag;
            } else {
                if (armStep == ARM_STEP_BACK_START) {
                    armStep = ARM_STEP_BACK;
                    motionNo = MOT_L_ATTACK_ARM_BACK + side * MOT_L_ATTACK_SIDE_NUM;
                    motion.setMotionHalf(motionPtr, motionNo, sequencePtr, motionNo,
                                         motion.motion[MOTION_HALF_0].frame, 0.0f, _Motion::FLAG_ROOT_MOVE,
                                         MOTION_HALF_1);
                }
                cMotion2 *mot = &motion;
                mot->moveMotion();
                if (mot->motion[MOTION_HALF_1].state == _Motion::STATE_END) {
                    if (armStep == ARM_STEP_BACK) {
                        armStep = ARM_STEP_SHOT;
                        pl_to_normal();
                    } else {
                        armStep = ARM_STEP_BACK_START;
                    }
                }
                seq = motion.motion[MOTION_HALF_0].seqFlag | motion.motion[MOTION_HALF_1].seqFlag;
            }
            if (seqCallfreeChk(seq, SEQ_SHOT_R)) {
                plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
                plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
                setShotEff(this, WEP_GUN_R);
                plSeReq3D(PL_SE_BANK_WEP, attackStep - 1, pos);
            }
            if (seqCallfreeChk(seq, SEQ_SHOT_L)) {
                plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
                plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
                setShotEff(this, WEP_GUN_L);
                plSeReq3D(PL_SE_BANK_WEP, attackStep - 1, pos);
            }
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        }
        break;
    }
}

/* stickAng: the direction of the stick or the direction buttons. */
void cPl04::Direction_ck()
{
    f32 x = Sys.pad[PAD_1].rawLeftX;
    f32 y = Sys.pad[PAD_1].rawLeftY;

    /* a slip: these four ask for one of two buttons, not for both; the next four undo them */
    if (padBit & (PL_PAD_BIT_UP | PL_PAD_BIT_LEFT)) {
        x = 255.0f;
        y = 255.0f;
    }
    if (padBit & (PL_PAD_BIT_UP | PL_PAD_BIT_RIGHT)) {
        x = 0.0f;
        y = 255.0f;
    }
    if (padBit & (PL_PAD_BIT_DOWN | PL_PAD_BIT_LEFT)) {
        x = 255.0f;
        y = 0.0f;
    }
    if (padBit & (PL_PAD_BIT_DOWN | PL_PAD_BIT_RIGHT)) {
        x = 0.0f;
        y = 0.0f;
    }
    if (padBit & PL_PAD_BIT_UP) {
        x = 128.0f;
        y = 255.0f;
    }
    if (padBit & PL_PAD_BIT_DOWN) {
        x = 128.0f;
        y = 0.0f;
    }
    if (padBit & PL_PAD_BIT_LEFT) {
        x = 255.0f;
        y = 128.0f;
    }
    if (padBit & PL_PAD_BIT_RIGHT) {
        x = 0.0f;
        y = 128.0f;
    }
    stickAng = (int)(atan2f(-(y - 128.0f), x - 128.0f) * 65536.0f / (2.0f * PI) + 0.5f) + 0x4000;
}

/* r1_lAttack contains its own way back. */
void cPl04::r1_lAttackBack()
{
}

/* Five attacks, each further one if the button is pressed again: all with the hands, only the third with the right knee. */
void cPl04::r1_l2Attack()
{
    u8 motionNo;

    plStatus |= PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_L2);
    switch (rno2) {
    case 0:
        comboStep = 0;
        attackStep = 1;
        rno2++;
        /* fall through */
    case 1: /* the next attack */
        motionNo = MOT_COMBO + comboStep * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        nextOn = 0;
        rno2++;
        /* fall through */
    case 2: { /* the attack; button pressed = back to 1, the fifth is the last */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (comboStep == 4) {
                    pl_to_normal();
                } else if (nextOn == 1) {
                    rno2 = 1;
                    comboStep++;
                    attackStep++;
                } else {
                    rno2++;
                }
            } else {
                if (check_EmPl())
                    nextOn = 1;
                else if (cPl04_Keyck_ryuha3_0() == 1)
                    nextOn = 1;
            }
        }
        if (comboStep == 0) {
            if (motFramePassCheck(8.0f) == 1)
                effect_sys.emi_set(EFF_COMBO_0_R, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(11.0f) == 1)
                effect_sys.emi_set(EFF_COMBO_0_L, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (comboStep == 1 && motFramePassCheck(0.0f) == 1) {
            effect_sys.emi_set(EFF_COMBO_1_R, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
            effect_sys.emi_set(EFF_COMBO_1_L, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
        }
        if (comboStep == 2 && motFramePassCheck(8.0f) == 1)
            effect_sys.emi_set(EFF_COMBO_2, NULL, NULL, getPartsPtr(PL_PARTS_FOOT_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                               0);
        if (comboStep == 3 && motFramePassCheck(6.0f) == 1)
            effect_sys.emi_set(EFF_COMBO_3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (comboStep == 4) {
            if (motFramePassCheck(12.0f) == 1)
                effect_sys.emi_set(EFF_COMBO_4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(66.0f) == 1)
                effect_sys.emi_set(EFF_COMBO_4_ARM, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        break;
    }
    case 3: /* the way back */
        motionNo = MOT_COMBO_BACK + comboStep * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 4:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

void cPl04::r1_l2AttackBack()
{
    pl_to_normal();
}

/* Two shots in the air. The first ones she starts while falling lift her up a little. */
void cPl04::r1_lAttackJump()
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
            if (jumpAttackNum == 0) {
                speedY = jumpSpeed * 0.4f;
                gravity = gravityDef * 1.2f;
            }
            jumpAttackNum++;
        }
        /* fall through */
    case 1: {
        u32 seqNow = motion.getSeqFlag(MOTION_HALF_0);
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                int stat;
                if ((stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK) {
                    setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                } else {
                    gravity = gravityDef;
                    if (plStatusOld & PL_STATUS_JUMP_U) /* the same for both */
                        setRno12(PL_RNO1_JUMP_D, 0);
                    else
                        setRno12(PL_RNO1_JUMP_D, 0);
                }
            }
            if (attackStep > 8)
                attackStep = 8;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
            if (seqCallfreeChk(seqNow, SEQ_SHOT_R)) {
                setShotEff(this, WEP_GUN_R);
                plSeReq3D(PL_SE_BANK_WEP, 0, pos);
            }
            if (seqCallfreeChk(seqNow, SEQ_SHOT_L)) {
                setShotEff(this, WEP_GUN_L);
                plSeReq3D(PL_SE_BANK_WEP, 0, pos);
            }
            if (plFlag & PLFLG_GROUND)
                setRno12(PL_RNO1_JUMP_LAND, 0);
        }
        break;
    }
    }
}

/* A kick from the air, with the right foot. */
void cPl04::r1_hAttackJump()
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
        effect_sys.emi_set(EFF_H_ATTACK_JUMP, NULL, NULL, getPartsPtr(PL_PARTS_KNEE_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                           0, 0);
        plWep[WEP_GUN_R]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_JUMP_H);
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
            gravity = gravityDef * 6.2f;
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        plWep[WEP_GUN_R]->set_attackPosScaleType(ATTACK_POS_SCALE_TYPE_JUMP_H);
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
        effect_sys.eff_del(EFF_H_ATTACK_JUMP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_KNEE_R)->worldMat, this, 0);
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

/* A kick with the right foot that knocks the enemies away. */
void cPl04::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA0, NULL, 0, sequencePtr, MOT_RYUHA0, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        rno2++;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(15.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA0, NULL, NULL, getPartsPtr(PL_PARTS_KNEE_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                               0);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        break;
    }
}

/* An attack with the long gun that knocks the enemies up into the air, then a shot with it that reaches high up. If
   the attack button is pressed during the first she shoots with the two guns instead, up to nine rounds of two shots. */
void cPl04::r1_Attack_ryuha1()
{
    u32 seq;
    f32 speed = 1.4f;

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA1;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    switch (rno2) {
    case 0: /* the attack with the long gun */
        motion.setMotion(motionPtr, MOT_RYUHA1, NULL, 0, sequencePtr, MOT_RYUHA1, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        setPlMotionSpeed(this, speed);
        plWep[WEP_GUN_R]->Hide();
        plWep[WEP_GUN_L]->Hide();
        plWep[WEP_LONG_GUN]->Show();
        effect_sys.emi_set(EFF_RYUHA1, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plCameraReq(0, 0);
        nextOn = 0;
        longGunEffOn = 1;
        rno2++;
        /* fall through */
    case 1: /* attack button pressed = 6 as soon as the motion allows it (SEQ_NEXT, frames 73 to 75) */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
                attackStep = 2;
            }
        }
        if (motFramePassCheck(30.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA1_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motFramePassCheck(59.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA1_ATTACK_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
            plStatus |= PL_STATUS_ATTACK_END;
        if (cPl04_Keyck_ryuha1_0() == 1)
            nextOn = 1;
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seqCallfreeChk(seq, SEQ_NEXT) && nextOn == 1) {
            rno2 = 6;
            work = 0;
        }
        break;
    case 2: /* the shot with the long gun */
        motion.setMotion(motionPtr, MOT_RYUHA1_LONG_SHOT, NULL, 0, sequencePtr, MOT_RYUHA1_LONG_SHOT, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        setPlMotionSpeed(this, speed);
        rno2++;
        /* fall through */
    case 3:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        checkPadChangeAction(&seq);
        if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
            plStatus |= PL_STATUS_ATTACK_END;
        if (seqCallfreeChk(seq, SEQ_SHOT_R))
            effect_sys.emi_set(EFF_RYUHA1_WEP, NULL, NULL, plWep[WEP_LONG_GUN]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case 4: /* the way back */
        motion.setMotion(motionPtr, MOT_RYUHA1_END, NULL, 0, sequencePtr, MOT_RYUHA1_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plWep[WEP_GUN_R]->Show();
                plWep[WEP_GUN_L]->Show();
                plWep[WEP_LONG_GUN]->Hide();
                ckPlFlagBits &= ~PL_CK_RYUHA1;
                pl_to_normal();
            }
        }
        break;
    case 6: /* the next shots with the two guns */
        motion.setMotion(motionPtr, MOT_RYUHA1_SHOT, NULL, 0, sequencePtr, MOT_RYUHA1_SHOT, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        nextOn = 0;
        attackStep = 3;
        plWep[WEP_GUN_R]->Show();
        plWep[WEP_GUN_L]->Show();
        plWep[WEP_LONG_GUN]->Hide();
        rno2++;
        /* fall through */
    case 7: /* the shots; attack button pressed = back to 6, at most eight times */
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seqCallfreeChk(seq, SEQ_SHOT_R)) {
            setShotEff(this, WEP_GUN_R);
            plSeReq3D(PL_SE_BANK_WEP, 0, pos);
        }
        if (seqCallfreeChk(seq, SEQ_SHOT_L)) {
            setShotEff(this, WEP_GUN_L);
            plSeReq3D(PL_SE_BANK_WEP, 0, pos);
        }
        if (cPl04_Keyck_ryuha1_0() == 1)
            nextOn = 1;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (nextOn == 1 && work < 8) {
                    rno2 = 6;
                    work++;
                } else {
                    rno2++;
                }
            }
        }
        break;
    case 8: /* the way back */
        motion.setMotion(motionPtr, MOT_RYUHA1_SHOT_END, NULL, 0, sequencePtr, MOT_RYUHA1_SHOT_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 9:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA1;
                pl_to_normal();
            }
        }
        break;
    }
}

/* The gatling gun: it goes on shooting as long as the button is pressed again, ten rounds and a last one; the stick
   turns her by up to 30 degrees to each side. */
void cPl04::r1_Attack_ryuha2()
{
    u8 motionNo;

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    ckPlFlagBits |= PL_CK_RYUHA2;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA2, NULL, 0, sequencePtr, MOT_RYUHA2, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        nextOn = 1;
        gatlingAng = ang[1];
        gatlingTurn = 0.0f;
        field_0x16f4 = 0;
        gatlingNum = 0;
        plWep[WEP_GATLING]->alpha = 0;
        if (check_EmPl() != 1)
            CamWork.SetGatlingMode();
        rno2++;
        /* fall through */
    case 1: {
        /* GUESS: the form of this test; it is always true, so the gun is there at once */
        int isShown = plWep[WEP_GATLING]->alpha + 8 >= 0;

        if (isShown)
            plWep[WEP_GATLING]->alpha = ALPHA_OPAQUE;
        else
            plWep[WEP_GATLING]->alpha += 8;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    }
    case 2: /* the next round, or no button was pressed: 4 */
        if (nextOn == 0) {
            rno2 = 4;
            break;
        }
        motionNo = gatlingNum == 10 ? MOT_RYUHA2_LAST_SHOT : MOT_RYUHA2_SHOT;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        nextOn = 0;
        rno2++;
        /* fall through */
    case 3: /* the shots; the button asks for the next round */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2 = 2;
                gatlingNum++;
            }
        }
        if (padBit & PL_PAD_BIT_MOVE) {
            f32 angY = Adjust_theta(ang[1]);
            f32 stickDir = Adjust_theta(Adjust_theta(Sys.pad[PAD_1].worldAngle) - angY);
            if (stickDir >= PI / 4 && stickDir <= PI * 3 / 4) {
                gatlingTurn += 1.0f;
                if (gatlingTurn > 30.0f)
                    gatlingTurn = 30.0f;
            } else if (stickDir >= -PI * 3 / 4 && stickDir <= -PI / 4) {
                gatlingTurn -= 1.0f;
                if (gatlingTurn < -30.0f)
                    gatlingTurn = -30.0f;
            }
            ang[1] = gatlingAng;
            ang[1] = Adjust_theta(ang[1] + gatlingTurn * (PI / 180.0f));
        }
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA2_SHOT)
            padVibReq(PL_VIB_1, 1, 0, 0x80, 0, 0, NULL);
        if (gatlingNum < 10) {
            if (check_EmPl())
                nextOn = 1;
            else if (cPl04_Keyck_ryuha2_0() == 1)
                nextOn = 1;
        }
        break;
    case 4: /* the way back, the gun fades away */
        motion.setMotion(motionPtr, MOT_RYUHA2_END, NULL, 0, sequencePtr, MOT_RYUHA2_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 5:
        if (plWep[WEP_GATLING]->alpha < 8)
            plWep[WEP_GATLING]->alpha = 0;
        else
            plWep[WEP_GATLING]->alpha -= 8;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA2;
                if (check_EmPl() != 1)
                    CamWork.SetNormalMode();
                pl_to_normal();
            }
        }
        break;
    }
}

/* The same five motions as in r1_l2Attack, but the fourth attack does not knock the enemies up into the air. */
void cPl04::r1_Attack_ryuha3()
{
    u8 motionNo;

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    switch (rno2) {
    case 0:
        comboStep = 0;
        attackStep = 1;
        rno2++;
        /* fall through */
    case 1: /* the next attack */
        motionNo = MOT_COMBO + comboStep * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        nextOn = 0;
        rno2++;
        /* fall through */
    case 2: /* the attack; button pressed = back to 1, the fifth is the last */
        if (check_EmPl())
            nextOn = 1;
        else if (cPl04_Keyck_ryuha3_0() == 1)
            nextOn = 1;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (comboStep == 4) {
                    pl_to_normal();
                } else if (nextOn == 1) {
                    rno2 = 1;
                    comboStep++;
                    attackStep++;
                } else {
                    rno2++;
                }
            }
        }
        if (comboStep == 0) {
            if (motFramePassCheck(8.0f) == 1)
                effect_sys.emi_set(EFF_COMBO_0_R, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(11.0f) == 1)
                effect_sys.emi_set(EFF_COMBO_0_L, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (comboStep == 1 && motFramePassCheck(0.0f) == 1) {
            effect_sys.emi_set(EFF_COMBO_1_R, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
            effect_sys.emi_set(EFF_COMBO_1_L, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
        }
        if (comboStep == 2 && motFramePassCheck(8.0f) == 1)
            effect_sys.emi_set(EFF_COMBO_2, NULL, NULL, getPartsPtr(PL_PARTS_FOOT_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                               0);
        if (comboStep == 3 && motFramePassCheck(6.0f) == 1)
            effect_sys.emi_set(EFF_COMBO_3, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (comboStep == 4) {
            if (motFramePassCheck(12.0f) == 1)
                effect_sys.emi_set(EFF_COMBO_4, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(66.0f) == 1)
                effect_sys.emi_set(EFF_COMBO_4_ARM, NULL, NULL, getPartsPtr(PL_PARTS_WRIST_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        break;
    case 3: /* the way back */
        motionNo = MOT_COMBO_BACK + comboStep * 2;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 4:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        break;
    }
}

/* First-person view: she walks with the stick, the attack button shoots, the second attack button ends it. */
void cPl04::r1_Attack_ryuha4()
{
    u8 motionNo = 0;
    u8 dir = MOVE_DIR_NONE;
    f32 stickDir = 0.0f;
    VEC speed = {0.0f, 0.0f, 0.8f, 1.0f};
    MTX mat;
    VEC move;
    VEC turnAng;
    f32 blend = 0.0f;

    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK | PL_STATUS_NO_TURN;
    plFlag |= PLFLG_FPS;
    plFlag |= PLFLG_NO_UMA;
    ckPlFlagBits |= PL_CK_RYUHA4;
    setAttackType(CPL_ATK_TYPE_RYUHA4);
    switch (rno2) {
    case 0: /* preparing */
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        stopMove[0] = 0.0f;
        stopMove[1] = 0.0f;
        stopMove[2] = 0.0f;
        stopMove[3] = 1.0f;
        Settokusyu_trans(stopMove, turnAng);
        work = MOVE_DIR_NONE;
        shotStep = SHOT_STEP_WAIT;
        if (check_EmPl() != 1)
            CamWork.SetFPSMode();
        rno2 = 1;
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2 = 2;
        }
        break;
    case 2: /* she aims; from here on legs and arms have motions of their own */
        blend = 0.0f;
        motion.setMotionHalf(motionPtr, MOT_RYUHA4_STAND, sequencePtr, MOT_RYUHA4_STAND, 0.0f, blend,
                             _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP, MOTION_HALF_0);
        motion.setMotionHalf(motionPtr, MOT_RYUHA4_AIM, sequencePtr, MOT_RYUHA4_AIM, 0.0f, blend,
                             _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP, MOTION_HALF_1);
        shotStep = SHOT_STEP_WAIT;
        rno2 = 3;
        motion.moveMotion();
        break;
    case 3: { /* walking and shooting, until the second attack button is pressed */
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        seq |= motion.motion[MOTION_HALF_1].seqFlag;
        if (cPl04_Keyck_ryuha4_0() == 1) {
            rno2 = 4;
            stopMove[0] = 0.0f;
            stopMove[1] = 0.0f;
            stopMove[2] = 0.0f;
            stopMove[3] = 1.0f;
            Settokusyu_trans(stopMove, turnAng);
        } else if (!motStopTimer) {
            if (padBit & PL_PAD_BIT_MOVE) {
                f32 angY = Adjust_theta(ang[1]);
                stickDir = Adjust_theta(Adjust_theta(Sys.pad[PAD_1].worldAngle) - angY);
                if (stickDir >= -PI / 4 && stickDir <= PI / 4) {
                    dir = MOVE_DIR_FRONT;
                    motionNo = MOT_RYUHA4_FRONT;
                } else if (stickDir >= PI / 4 && stickDir <= PI * 3 / 4) {
                    dir = MOVE_DIR_L;
                    motionNo = MOT_RYUHA4_L;
                } else if (stickDir >= -PI * 3 / 4 && stickDir <= -PI / 4) {
                    dir = MOVE_DIR_R;
                    motionNo = MOT_RYUHA4_R;
                } else if ((stickDir >= -PI && stickDir <= -PI * 3 / 4) || (stickDir >= PI * 3 / 4 && stickDir <= PI)) {
                    dir = MOVE_DIR_BACK;
                    motionNo = MOT_RYUHA4_BACK;
                }
            } else {
                dir = MOVE_DIR_NONE;
                motionNo = MOT_RYUHA4_STAND;
            }
            cMotion2 *mot = &motion;
            if (work != dir) {
                u8 frame = (u8)motion.motion[MOTION_HALF_0].frame;
                if (motionNo != legMotNo) { /* legMotNo is only set by the light attack */
                    blend = 0.0f;
                    mot->setMotionHalf(motionPtr, motionNo, sequencePtr, motionNo, frame, blend,
                                       _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP, MOTION_HALF_0);
                }
            }
            if (shotStep == SHOT_STEP_WAIT) {
                if (cPl04_Keyck_ryuha4_1() == 1) {
                    attackStep = 1;
                    shotStep = SHOT_STEP_START;
                }
            } else if (shotStep == SHOT_STEP_START) {
                shotStep = SHOT_STEP_SHOT;
                mot->setMotionHalf(motionPtr, MOT_RYUHA4_SHOT, sequencePtr, MOT_RYUHA4_SHOT, 0.0f, blend,
                                     _Motion::FLAG_ROOT_MOVE, MOTION_HALF_1);
            } else {
                if (mot->motion[MOTION_HALF_1].state == _Motion::STATE_END) {
                    shotStep = SHOT_STEP_WAIT;
                    mot->setMotionHalf(motionPtr, MOT_RYUHA4_AIM, sequencePtr, MOT_RYUHA4_AIM,
                                         motion.motion[MOTION_HALF_0].frame, blend,
                                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP, MOTION_HALF_1);
                }
            }
            mot->moveMotion();
            work = dir;
            if (seqCallfreeChk(seq, SEQ_SHOT_R)) {
                plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
                plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
                set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA4);
                setShotEff(this, WEP_GUN_R);
                plSeReq3D(PL_SE_BANK_WEP, 0, pos);
            }
            if (seqCallfreeChk(seq, SEQ_SHOT_L)) {
                plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
                plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
                setShotEff(this, WEP_GUN_L);
                plSeReq3D(PL_SE_BANK_WEP, 0, pos);
            }
            if (padBit & PL_PAD_BIT_MOVE) {
                f32 angY = Adjust_theta(Sys.pad[PAD_1].worldAngle);
                sceVu0RotMatrixY(mat, unitMat, angY);
                sceVu0ApplyMatrix(speed, mat[0], speed);
            } else {
                speed[0] = 0.0f;
                speed[1] = 0.0f;
                speed[2] = 0.0f;
            }
            speed[1] = 0.000001f;
            move[0] = speed[0];
            move[1] = speed[1];
            move[2] = speed[2];
            Settokusyu_trans(move, turnAng);
        }
        break;
    }
    case 4: /* the way back */
        blend = 0.0f;
        motion.setMotion(motionPtr, MOT_RYUHA4_END, NULL, 0, sequencePtr, MOT_RYUHA4_END, 0.0f, blend,
                         _Motion::FLAG_ROOT_MOVE);
        attackStep = 1;
        stopMove[0] = 0.0f;
        stopMove[1] = 0.0f;
        stopMove[2] = 0.0f;
        stopMove[3] = 1.0f;
        Settokusyu_trans(stopMove, turnAng);
        rno2++;
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                ckPlFlagBits &= ~PL_CK_RYUHA4;
                if (check_EmPl() != 1)
                    CamWork.SetNormalMode();
                plFlag &= ~PLFLG_NO_UMA;
                pl_to_normal();
            }
        }
        break;
    }
    if (fireEffTimer == 0)
        effect_sys.emi_set(EFF_RYUHA4, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    fireEffTimer++;
    fireEffTimer %= 6;
}

/* A series of quick shots with both guns; the hits are all checked at the right one. */
void cPl04::r1_Attack_ryuha5()
{
    plStatus |= PL_STATUS_RYUHA | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_RYUHA5);
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_RYUHA5, NULL, 0, sequencePtr, MOT_RYUHA5, 0.0f, 10.0f, _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        work = 0;
        rno2++;
        /* fall through */
    case 1: {
        if (work != 3) {
            if (work == 0)
                effect_sys.emi_set(EFF_RYUHA5, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                                   0, 0);
            work++;
            work %= 2;
        }
        if (motFramePassCheck(140.0f) == 1)
            work = 3;
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seqCallfreeChk(seq, SEQ_SHOT_R)) {
            effect_sys.emi_set(EFF_SHOT_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
            plSeReq3D(PL_SE_BANK_WEP, 0, pos);
        }
        if (seqCallfreeChk(seq, SEQ_SHOT_L)) {
            effect_sys.emi_set(EFF_SHOT_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
            plSeReq3D(PL_SE_BANK_WEP, 0, pos);
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
        }
        if (motFramePassCheck(195.0f) == 1)
            effect_sys.emi_set(EFF_RYUHA5_WEP, NULL, NULL, plWep[WEP_GUN_R]->getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA5);
        break;
    }
    }
}

/* The super combo pulls the enemies in and then knocks them away. */
void cPl04::r1_spCombo()
{
    VEC color = {0.2f, 0.2f, 0.2f, 0.0f}; /* not used */
    MTX mat[2];                           /* not used */
    VEC effPos;

    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    attackFlag[CPL_ATK_TYPE_SP][0] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
    attackFlag[CPL_ATK_TYPE_SP][1] |= ATK_CK_WORK::ATK_FLAG_NO_PIYO;
    switch (rno2) {
    case 0: {
        f32 y = 0.0f;
        setAttackType(CPL_ATK_TYPE_SP);
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        attackStep = 1;
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        Flg_on(Sys.stopFlag, STOP_ENEMY);
        CamWork.SetNormalMode();
        plCameraReq(PL_CAMERA_SP_COMBO, 0);
        setSpComboLight(1, 30);
        effPos[0] = 0.0f;
        effPos[1] = 1.5f;
        effPos[2] = 0.0f;
        if (floorFlag & FLOOR_WATER)
            y = Game.get_pRoom()->getWaterY();
        if (floorFlag & FLOOR_SNOW)
            effPos[1] = y + 2.0f; /* a slip: only on snow, so that the height of the water is never used */
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
        effect_sys.emi_set(EFF_SP_COMBO, effPos, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_PL, SE_SP_COMBO, pos);
        rno2++;
        break;
    }
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_0, NULL, NULL, 0);
                retSpComboLight(30);
                resetEvtCam();
                plSpComboEndProc();
                pl_to_normal();
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_SP);
        break;
    }
    if (motFramePassCheck(203.0f) == 1)
        plFlag &= ~PLFLG_COMBO_TIMER_STOP;
    if (motFramePassCheck(288.0f) == 1) {
        attackStep = 2;
        Vib.setVibStop();
    }
    if (motFramePassCheck(300.0f) == 1)
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
    if (motFramePassCheck(201.0f) == 1) {
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        Flg_off(Sys.stopFlag, STOP_ENEMY);
        padVibReq(PL_VIB_1, 87, 0, 0x80, 0, 0, NULL);
        plSeReq3D(PL_SE_BANK_PL, SE_SP_COMBO_2, pos);
    }
}

/* Chooses which weapon hits, by the attack. no: 0 = the right hand, 1 = the left one. */
void cPl04::setDefaultWepAttack(u8 no)
{
    switch (nowAttackType) {
    case CPL_ATK_TYPE_RYUHA0:
        plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_RYUHA1:
        switch (attackStep) {
        case 0:
        case 1:
        case 2:
            plWep[WEP_LONG_GUN]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            break;
        case 3:
            if (no == 0)
                plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            if (no == 1)
                plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            break;
        }
        break;
    case CPL_ATK_TYPE_RYUHA2:
        plWep[WEP_GATLING]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        plWep[WEP_GATLING]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
        break;
    case CPL_ATK_TYPE_RYUHA3:
        if (no == 0)
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        if (no == 1)
            plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_L2:
        if (no == 0)
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        if (no == 1)
            plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_RYUHA5:
        if (no == 0)
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        if (no == 1)
            plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    case CPL_ATK_TYPE_SP:
        plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        break;
    default:
        if (no == 0) {
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
        }
        if (no == 1) {
            plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
            plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
        }
        break;
    }
}

/* The effects of the weapons 2 and 4; which gun is shown and shoots; the end of a special attack that was interrupted. */
void cPl04::plCk()
{
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;

    plFlag &= ~PLFLG_FPS;
    /* the shots can hit allies too (cPlWep0400::r0_ATK0) */
    if (equipFlag & PL_EQUIPFLG_FRIEND) {
        plWep[WEP_GUN_R]->ownMotion = 1;
        plWep[WEP_GUN_L]->ownMotion = 1;
    } else {
        plWep[WEP_GUN_R]->ownMotion = 0;
        plWep[WEP_GUN_L]->ownMotion = 0;
    }
    if (wepHide == 0 && !seqCallfreeChk(seq, SEQ_WEP_OFF) && motion.motion[MOTION_HALF_0].motionNo != MOT_RYUHA1 &&
        motion.motion[MOTION_HALF_0].motionNo != MOT_RYUHA1_LONG_SHOT &&
        motion.motion[MOTION_HALF_0].motionNo != MOT_RYUHA1_END && nowAttackType != CPL_ATK_TYPE_RYUHA2) {
        u8 group;
        cEFF_SYSTEM::EFF_KIND kind;

        if (rno1 == PL_RNO1_EVENT) {
            group = 1;
            kind = cEFF_SYSTEM::EFF_KIND_EVENT;
        } else {
            group = 0;
            kind = cEFF_SYSTEM::EFF_KIND_0;
        }
        if (wepKind == 2 && wepEffTimer % 5 == 0) {
            effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[WEP_GUN_R]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
            effect_sys.emi_set(EFF_WEP2, NULL, NULL, plWep[WEP_GUN_L]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
        }
        if (wepKind == 4 && wepEffTimer % 5 == 0) {
            effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[WEP_GUN_R]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
            effect_sys.emi_set(EFF_WEP4, NULL, NULL, plWep[WEP_GUN_L]->getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
        }
        wepEffTimer++;
        wepEffTimer %= 100;
    }
    if (rno1 != PL_RNO1_JUMP_U && rno1 != PL_RNO1_JUMP_D && rno1 != PL_RNO1_L_ATTACK_JUMP)
        jumpAttackNum = 0;
    airSpeed = PL_AIR_SPEED;
    if (rno1 == PL_RNO1_L_ATTACK_JUMP)
        airSpeed = 10.0f * 0.01f;
    if (rno1 == PL_RNO1_H_ATTACK_JUMP)
        airSpeed = 10.0f * 0.01f;
    if (nowAttackType != CPL_ATK_TYPE_SP) {
        if (nowAttackType != CPL_ATK_TYPE_RYUHA2 && ck_PlFlag(PL_CK_RYUHA2) == 1) {
            ckPlFlagBits &= ~PL_CK_RYUHA2;
            if (check_EmPl() != 1)
                CamWork.SetNormalMode();
        }
        if (nowAttackType != CPL_ATK_TYPE_RYUHA4 && ck_PlFlag(PL_CK_RYUHA4) == 1) {
            ckPlFlagBits &= ~PL_CK_RYUHA4;
            if (check_EmPl() != 1)
                CamWork.SetNormalMode();
        }
    }
    if (seq & SEQ_SHOT) {
        plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
        plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
        if (nowAttackType == CPL_ATK_TYPE_RYUHA2)
            plWep[WEP_GATLING]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
        if (nowAttackType == CPL_ATK_TYPE_RYUHA4) {
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
            plWep[WEP_GUN_L]->wepFlag |= cPlWep::WEP_FLAG_SHOT;
        }
    }
    if (seq & PL_SEQ_ATK_R) {
        if (nowAttackType == CPL_ATK_TYPE_JUMP_H)
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        if (nowAttackType == CPL_ATK_TYPE_RYUHA0)
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        if (nowAttackType == CPL_ATK_TYPE_RYUHA3)
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        if (nowAttackType == CPL_ATK_TYPE_L2)
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
        if (nowAttackType == CPL_ATK_TYPE_RYUHA5)
            plWep[WEP_GUN_R]->wepFlag |= cPlWep::WEP_FLAG_ATTACK;
    }
    if (seqCallfreeChk(seq, SEQ_WEP_OFF)) {
        plWep[WEP_GUN_R]->Hide();
        plWep[WEP_GUN_L]->Hide();
        if (seqCallfreeChk(seq, SEQ_WEP_HIDE))
            wepHide = 1;
        return;
    }
    plWep[WEP_GUN_R]->Show();
    plWep[WEP_GUN_L]->Show();
    if (motion.getMotionNo(MOTION_HALF_0) == MOT_RYUHA1 ||
        motion.getMotionNo(MOTION_HALF_0) == MOT_RYUHA1_LONG_SHOT ||
        motion.getMotionNo(MOTION_HALF_0) == MOT_RYUHA1_END) {
        if (motion.getMotionNo(MOTION_HALF_0) != MOT_RYUHA1_END) {
            plWep[WEP_GUN_R]->Hide();
            plWep[WEP_GUN_L]->Hide();
        }
        plWep[WEP_LONG_GUN]->Show();
    } else if (ryuhaNo[0] == 1 || ryuhaNo[1] == 1) {
        plWep[WEP_LONG_GUN]->Hide();
        if (longGunEffOn == 1)
            effect_sys.eff_del(EFF_RYUHA1, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0);
    }
    if (motion.getMotionNo(MOTION_HALF_0) == MOT_RYUHA2 ||
        motion.getMotionNo(MOTION_HALF_0) == MOT_RYUHA2_SHOT ||
        motion.getMotionNo(MOTION_HALF_0) == MOT_RYUHA2_END ||
        motion.getMotionNo(MOTION_HALF_0) == MOT_RYUHA2_LAST_SHOT) {
        if (motion.getMotionNo(MOTION_HALF_0) != MOT_RYUHA2_END) {
            plWep[WEP_GUN_R]->Hide();
            plWep[WEP_GUN_L]->Hide();
        }
        plWep[WEP_GATLING]->Show();
    } else if (ryuhaNo[0] == 2 || ryuhaNo[1] == 2) {
        plWep[WEP_GATLING]->Hide();
    }
    if (nowAttackType == CPL_ATK_TYPE_RYUHA4) {
        Settokusyu_flag(1);
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA4)
            Settokusyu_flag(0);
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_RYUHA4_END)
            Settokusyu_flag(0);
    } else {
        plFlag &= ~PLFLG_NO_UMA;
        Settokusyu_flag(0);
    }
    if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_UMA_L_ATTACK) {
        if (seqCallfreeChk(seq, SEQ_SHOT_R)) {
            effect_sys.emi_set(EFF_SHOT_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
            plSeReq3D(PL_SE_BANK_WEP, 0, getWMat2()[3]);
        }
        if (seqCallfreeChk(seq, SEQ_SHOT_L)) {
            effect_sys.emi_set(EFF_SHOT_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_L)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
            plSeReq3D(PL_SE_BANK_WEP, 0, getWMat2()[3]);
        }
    }
    if (wepHide) {
        plWep[WEP_GUN_R]->Hide();
        plWep[WEP_GUN_L]->Hide();
    }
}

int cPl04::cPl04_Keyck_ryuha1_0()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK)
        return 1;
    return 0;
}

int cPl04::cPl04_Keyck_ryuha2_0()
{
    if (padBitTrg & get_RyuhaBatton(2))
        return 1;
    return 0;
}

int cPl04::cPl04_Keyck_ryuha3_0()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

int cPl04::cPl04_Keyck_ryuha4_0()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

int cPl04::cPl04_Keyck_ryuha4_1()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK)
        return 1;
    return 0;
}
