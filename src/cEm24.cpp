/* The war machine: a tower on four legs that tramples everybody in its way. Near the player it swings the scythe under its body
   and throws bombs; from farther away it shoots arrows. It explodes when it is defeated. */
#include "cEm24.h"
#include "caplib.h"
#include "cCamera.h"
#include "cCockpit.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "cVib.h"
#include "main.h"
#include "sub.h"
#include "sub_draw.h"

/* Its joints */
enum
{
    PARTS_ASHI_1 = 4, /* 1 and 2: the front feet */
    PARTS_ASHI_2 = 7,
    PARTS_ASHI_3 = 10, /* 3 and 4: the back feet */
    PARTS_ASHI_4 = 13,
    PARTS_KAMA = 15
};

enum
{
    MOT_KAMA_DASHI = 1, /* brings out the scythe */
    MOT_DIE = 6         /* starts with the scythe out */
};

/* The events in the sequence of a motion */
enum
{
    SEQ_ASHI_STAND = 0x800000, /* all four feet are on the ground: it can stop here */
    SEQ_ASHI_1 = 0x1000000, /* the foot is in the air */
    SEQ_ASHI_2 = 0x2000000,
    SEQ_ASHI_3 = 0x4000000,
    SEQ_ASHI_4 = 0x8000000,
    SEQ_ASHI_EFF_1 = 0x10000000, /* the foot is about to touch the ground */
    SEQ_ASHI_EFF_2 = 0x20000000,
    SEQ_ASHI_EFF_3 = 0x40000000,
    SEQ_ASHI_EFF_4 = 0x80000000
};

enum
{
    EFF_KAMA_END = 0x17,
    EFF_KAMA = 0x1A,
    EFF_KAMA_DASHI = 0x2E,
    EFF_KAMA_DASHI_2 = 0x2F,
    EFF_KAMA_ATK_2 = 0x30,
    EFF_KAMA_ATK_1 = 0x33,
    EFF_ASHI_UP = 0x139,   /* a foot leaves the ground */
    EFF_HIT = 0x195,
    EFF_ASHI_DOWN = 0x2AC, /* a foot touches the ground */
    EFF_FALL = 0x2AD,
    EFF_FALL_ASHI = 0x2AE,
    EFF_EXPLOSION = 0x2AF
};

/* The sounds of cRoom::stageBankNo */
enum
{
    SE_ASHI_UP = 0x28,
    SE_ASHI_DOWN = 0x29,
    SE_KAMA_DASHI = 0x2A,
    SE_KAMA_1 = 0x2B,
    SE_KAMA_2 = 0x2C,
    SE_KAMA_3 = 0x2D,
    SE_KAMA_SHIMAI = 0x2E,
    SE_DIE_KAMA = 0x2F,
    SE_FALL = 0x30,
    SE_EXPLOSION = 0x32,
    SE_EXPLOSION_2 = 0x33,
    SE_DIE = 0x36,
    SE_PL_COM_EXPLOSION = 0xD2 /* of cRoom::plComBankNo */
};

/* How often cEm24 uses each of its three patterns of throwing bombs, 256 in all. */
u8 Em24_Bomb_type_tbl[cEm24::BOMB_TYPE_NUM] = {0x60, 0x60, 0x40};

/* Where the bombs of the first pattern land, relative to cEm24 */
VEC Em24_TargetPos_0[8] = {
    {-57.0f, 0.0f, 58.0f, 1.0f},
    {-80.0f, 0.0f, 34.0f, 1.0f},
    {-80.0f, 0.0f, -34.0f, 1.0f},
    {-57.0f, 0.0f, -58.0f, 1.0f},
    {57.0f, 0.0f, -58.0f, 1.0f},
    {80.0f, 0.0f, -34.0f, 1.0f},
    {80.0f, 0.0f, 34.0f, 1.0f},
    {57.0f, 0.0f, 58.0f, 1.0f}
};

/* Where the bombs of the second pattern land, relative to cEm24 */
VEC Em24_TargetPos_1[8] = {
    {-44.0f, 0.0f, 28.0f, 1.0f},
    {-44.0f, 0.0f, -28.0f, 1.0f},
    {44.0f, 0.0f, 28.0f, 1.0f},
    {44.0f, 0.0f, -28.0f, 1.0f},
    {-65.0f, 0.0f, 45.0f, 1.0f},
    {-65.0f, 0.0f, -45.0f, 1.0f},
    {65.0f, 0.0f, 45.0f, 1.0f},
    {65.0f, 0.0f, -45.0f, 1.0f}
};

/* Where the bombs of the third pattern land, relative to cEm24 */
VEC Em24_TargetPos_2[10] = {
    {-44.0f, 0.0f, 28.0f, 1.0f},
    {-44.0f, 0.0f, -28.0f, 1.0f},
    {44.0f, 0.0f, -28.0f, 1.0f},
    {44.0f, 0.0f, 28.0f, 1.0f},
    {-56.0f, 0.0f, 55.0f, 1.0f},
    {-74.0f, 0.0f, 0.0f, 1.0f},
    {-56.0f, 0.0f, -55.0f, 1.0f},
    {56.0f, 0.0f, -55.0f, 1.0f},
    {74.0f, 0.0f, 0.0f, 1.0f},
    {56.0f, 0.0f, 55.0f, 1.0f}
};

/* cEm24::centerPos in each stage that has one */
VEC Em24_CenterPos[3] = {
    {1615.6f, 34.2f, 664.1f, 1.0f},
    {2008.5f, 177.8f, 1313.6f, 1.0f},
    {1307.3f, 250.0f, 1674.3f, 1.0f}
};

void cEm24::Initialize()
{
    scale = 1.0f;
    em_base_initialize();
    setRno0123(R0_INIT, 0, 0, 0);
    oba.Oba_init_mat(this, 10.0f, 20.0f, partsMat(getPartsPtr(PARTS_ASHI_1)), 0.0f, -10.0f, 0.0f, 0);
    oba.Oba_init_mat(this, 10.0f, 20.0f, partsMat(getPartsPtr(PARTS_ASHI_2)), 0.0f, -10.0f, 0.0f, 0);
    oba.Oba_init_mat(this, 10.0f, 20.0f, partsMat(getPartsPtr(PARTS_ASHI_3)), 0.0f, -10.0f, 0.0f, 0);
    oba.Oba_init_mat(this, 10.0f, 20.0f, partsMat(getPartsPtr(PARTS_ASHI_4)), 0.0f, -10.0f, 0.0f, 0);
    oba.flag |= cOba::OBA_HEAVY;
    emBaseFlg |= EMBASEFLG_GAMAN;
}

void cEm24::r0_init()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    setRno01(R0_MOVE, R1_MOVE);
    capVu0UnitVector(centerPos);
    if (Game.get_roomNo() == STAGE_SHIKOKU)
        copyVec(centerPos, Em24_CenterPos[0]);
    else if (Game.get_roomNo() == STAGE_ANEGAWA)
        copyVec(centerPos, Em24_CenterPos[1]);
    else if (Game.get_roomNo() == STAGE_XAVIER)
        copyVec(centerPos, Em24_CenterPos[2]);
    em_base_wep_init();
    kamaOn = 0;
    field_0x880 = 0;
    field_0x881 = 0;
    dieOn = 0;
    bombStep = BOMB_SELECT;
    bombNo = 0;
    pPl = PlCtrl.pPl;
    arrowTime = 0;
    oldSeqFlag = 0;
    if (Game.get_roomNo() == STAGE_XAVIER)
        clutNo = 1;
    else if (Game.get_roomNo() == STAGE_SHIKOKU)
        clutNo = 2;
    else
        clutNo = 0;
    SetClutNo(clutNo);
    emflg |= EMFLG_NO_GAUGE;
    hitClutOn = 0;
    hitClutTime = 0;
    dieSeOn = 0;
    dieSeWait = 0;
    dieSeWait2 = 0;
}

void cEm24::em_Yarare_set()
{
    createYarareAtWork(PARTS_ASHI_1, 0, scale * 17.0f, 0.0f, 0.0f, 0.0f);
    createYarareAtWork(PARTS_ASHI_2, 0, scale * 17.0f, 0.0f, 0.0f, 0.0f);
    createYarareAtWork(PARTS_ASHI_3, 0, scale * 17.0f, 0.0f, 0.0f, 0.0f);
    createYarareAtWork(PARTS_ASHI_4, 0, scale * 17.0f, 0.0f, 0.0f, 0.0f);
    createYarareAtWork(PARTS_BODY, 0, scale * 25.0f, 0.0f, 0.0f, 0.0f);
}

void cEm24::r0_move()
{
    switch (rno1) {
    default:
        setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        /* fall through */
    case R1_WAIT00:
    case R1_WAIT01:
        setRno0123(R0_MOVE, R1_MOVE, 0, 0);
        /* fall through */
    case R1_MOVE:
    case R1_MOVE2:
        Em24_r1_move_move();
        break;
    case R1_HOUKOU_TENKAN:
        Em24_r1_move_houkou_tenkan();
        break;
    case R1_NONE:
        break;
    case R1_B_ATK01:
    case R1_B_ATK02:
    case R1_B_ATK03:
    case R1_B_ATK04:
        Em24_r1_move_atk();
        break;
    case R1_KAMA_DASHI:
        Em24_r1_move_kama_dashi();
        break;
    case R1_KAMA_SHIMAI:
        Em24_r1_move_kama_shimai();
        break;
    }
}

void cEm24::sub_main()
{
    if (!(emflg & EMFLG_EVENT_WAIT))
        Game.get_pRoom()->pCockpit->setATATGauge(this);
    arrow_atk_set();
    if (hitClutTime == 0) {
        if (hitClutOn == 1) {
            SetClutNo(clutNo);
            hitClutOn = 0;
        }
    } else {
        hitClutTime--;
    }
    if (dieSeOn == 0 && hp == -1) {
        dieSeWait = 30;
        dieSeOn = 1;
    }
    if (dieSeWait > 0) {
        if (dieSeWait == 1) {
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_DIE, pos, 0, 0, 0, 0);
            dieSeWait2 = 30;
        }
        dieSeWait--;
    }
    if (dieSeWait2 > 0) {
        if (dieSeWait2 == 1)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_EXPLOSION, pos, 0, 0, 0, 0);
        dieSeWait2--;
    }
}

/* Walks to movePos; stops to turn when that is no longer in front of it, or to attack when the player is near. */
void cEm24::Em24_r1_move_move()
{
    VEC move;
    VEC turn;
    u32 seqFlag;

    switch (rno2) {
    case 0: /* starts to walk, or continues the motion where it stopped */
        if (!(moveFlag & MOVE_FLAG_KEEP_MOTION)) {
            motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f,
                             MOT_FLG_DEFAULT);
            setMotionSpeed(this, 1.0f);
        }
        if (emBaseFlg & EMBASEFLG_EVENT_ROOT)
            setMotionSpeed(this, 1.0f);
        else
            setMotionSpeed(this, 3.0f);
        moveFlag &= ~MOVE_FLAG_KEEP_MOTION;
        rno2++;
        /* fall through */
    case 1: /* walks; to turn = 4, to attack = 2 */
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], 0.001f);
        seqFlag = motion.motion[MOTION_HALF_0].seqFlag;
        if (!isEmDie() && (seqFlag & SEQ_ASHI_STAND)
            && !Dest_ck(pos, ang[1], movePos, PI / 180.0f * 45.0f)) {
            rno2 = 4; /* it stops first */
            moveFlag |= MOVE_FLAG_KEEP_MOTION;
        }
        if (motion.moveMotion()) {
            if (!(*getEmBaseFlg() & EMBASEFLG_STAY) && (*getEmBaseFlg() & EMBASEFLG_TARGET_PL)
                && targetDist < emExt->battleDist
                && (int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate)
                rno2++;
            if (isEmDie())
                setRno0123(R0_DAMAGE, R1_DM_DOWN, 0, 0);
        }
        if (!isEmDie() && !(emflg & EMFLG_EVENT_WAIT)
            && (u32)Game.get_pRoom()->gameFrameCnt % 120 == 0)
            arrowTime = 60;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* stops for the attack */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        motion.moveMotion();
        timer = 0;
        rno2++;
        /* fall through */
    case 3: /* after 60 frames it brings out the scythe */
        if (get_motStopTimer())
            break;
        if (timer > 60)
            setRno0123(R0_MOVE, R1_KAMA_DASHI, 0, 0);
        else
            timer++;
        if (isEmDie())
            setRno01(R0_DAMAGE, R1_DM_DOWN);
        break;
    case 4: /* stops for the turn */
        motion.stopMoveMotion();
        timer = 0;
        rno2++;
        /* fall through */
    case 5: /* after 120 frames it turns */
        if (get_motStopTimer())
            break;
        if (timer > 120)
            setRno01(R0_MOVE, R1_HOUKOU_TENKAN);
        else
            timer++;
        break;
    }
}

/* Walks on the spot until movePos is in front of it. */
void cEm24::Em24_r1_move_houkou_tenkan()
{
    u32 seqFlag;

    switch (rno2) {
    case 0: /* starts to walk, or continues the motion where it stopped */
        if (!(moveFlag & MOVE_FLAG_KEEP_MOTION)) {
            motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f,
                             MOT_FLG_DEFAULT);
            timer2 = 0;
            setMotionSpeed(this, 1.0f);
        }
        if (emBaseFlg & EMBASEFLG_EVENT_ROOT)
            setMotionSpeed(this, 1.0f);
        else
            setMotionSpeed(this, 3.0f);
        moveFlag &= ~MOVE_FLAG_KEEP_MOTION;
        rno2++;
        /* fall through */
    case 1: /* turns; movePos in front of it = 4, to attack = 2 */
        if (get_motStopTimer())
            break;
        if (emBaseFlg & EMBASEFLG_EVENT_ROOT)
            ang[1] = Muki_plus_y(pos, movePos, ang[1], 0.005f);
        else
            ang[1] = Muki_plus_y(pos, movePos, ang[1], 0.015f);
        seqFlag = motion.motion[MOTION_HALF_0].seqFlag;
        if (!isEmDie() && (seqFlag & SEQ_ASHI_STAND)
            && Dest_ck(pos, ang[1], movePos, PI / 180.0f * 30.0f) == 1) {
            rno2 = 4; /* it stops first */
            moveFlag |= MOVE_FLAG_KEEP_MOTION;
        }
        if (motion.moveMotion()) {
            if (!(*getEmBaseFlg() & EMBASEFLG_STAY) && (*getEmBaseFlg() & EMBASEFLG_TARGET_PL)
                && targetDist < emExt->battleDist
                && (int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate)
                rno2++;
            if (isEmDie())
                setRno01(R0_DAMAGE, R1_DM_DOWN);
        }
        break;
    case 2: /* stops for the attack */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        motion.moveMotion();
        timer = 0;
        rno2++;
        /* fall through */
    case 3: /* after 120 frames it brings out the scythe */
        if (get_motStopTimer())
            break;
        if (timer > 120)
            setRno01(R0_MOVE, R1_KAMA_DASHI);
        else
            timer++;
        break;
    case 4: /* stops */
        motion.stopMoveMotion();
        timer = 0;
        rno2++;
        /* fall through */
    case 5: /* after 60 frames it walks on */
        if (get_motStopTimer())
            break;
        if (timer > 60)
            setRno01(R0_MOVE, R1_MOVE);
        else
            timer++;
        break;
    }
}

/* Brings out the scythe, which already hits, and attacks. */
void cEm24::Em24_r1_move_kama_dashi()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        kamaOn = 1;
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            setRno0123(R0_MOVE, R1_ATK, 0, 0);
            if (isEmDie())
                setRno0123(R0_DAMAGE, R1_DM_DOWN, 0, 0);
        }
        if (timer == 40) {
            effect_sys.emi_set(EFF_KAMA_DASHI, NULL, NULL, partsMat(getPartsPtr(PARTS_KAMA)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            effect_sys.emi_set(EFF_KAMA_DASHI_2, NULL, NULL, partsMat(getPartsPtr(PARTS_KAMA)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_DASHI, pos, 0, 0, 0, 0);
        }
        kama_atk_set();
        timer++;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Puts the scythe away and walks on. */
void cEm24::Em24_r1_move_kama_shimai()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_ukagai_r(), NULL, 0, sequencePtr, mot_no_ret_ukagai_r(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        timer1 = 4;
        timer = 0;
        rno2++;
        kamaOn = 0;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (timer % 41 == 0 && timer1 > 0) {
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_SHIMAI, pos, 0, 0, 0, 0);
            timer1--;
        }
        timer++;
        if (motion.moveMotion()) {
            setRno0123(R0_MOVE, R1_MOVE, 0, 0);
            if (isEmDie())
                setRno01(R0_DAMAGE, R1_DM_DOWN);
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Attacks with the scythe: a first swing, then the same swings over and over while it throws the bombs, then a last one. */
void cEm24::Em24_r1_move_atk()
{
    switch (rno2) {
    case 0: /* the first attack */
        motion.setMotion(motionPtr, mot_no_ret_b_atk_1(), NULL, 0, sequencePtr, mot_no_ret_b_atk_1(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        effect_sys.emi_set(EFF_KAMA_ATK_1, NULL, NULL, partsMat(getPartsPtr(PARTS_KAMA)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        effect_sys.emi_set(EFF_KAMA, NULL, NULL, partsMat(getPartsPtr(PARTS_KAMA)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        bombEnd = 0;
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* until the motion ends; if it is dying, straight on to 4 */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            rno2++;
            if (isEmDie())
                rno2 = 4;
        }
        kama_atk_set();
        if (timer == 28)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_1, pos, 0, 0, 0, 0);
        if (timer == 75)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_2, pos, 0, 0, 0, 0);
        if (timer == 82)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_3, pos, 0, 0, 0, 0);
        timer++;
        break;
    case 2: /* the next attacks */
        motion.setMotion(motionPtr, mot_no_ret_b_atk_2(), NULL, 0, sequencePtr, mot_no_ret_b_atk_2(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        kamaEffOn = 1;
        timer = 0;
        rno2++;
        /* fall through */
    case 3: /* repeated until all bombs are thrown */
        if (get_motStopTimer())
            break;
        if (kamaEffOn) {
            effect_sys.emi_set(EFF_KAMA_ATK_2, NULL, NULL, partsMat(getPartsPtr(PARTS_KAMA)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            kamaEffOn = 0;
        }
        if (bombEnd == 0)
            bombEnd = bomb_atk_set();
        if (timer == 20)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_2, pos, 0, 0, 0, 0);
        if (timer == 29)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_3, pos, 0, 0, 0, 0);
        if (timer == 63)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_1, pos, 0, 0, 0, 0);
        if (timer == 75)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_3, pos, 0, 0, 0, 0);
        if (motion.moveMotion()) {
            if (bombEnd) {
                rno2++;
            } else {
                timer = 0;
                kamaEffOn = 1;
            }
            if (isEmDie())
                rno2++; /* a slip: with bombEnd set too, step 4 is skipped */
        }
        timer++;
        kama_atk_set();
        break;
    case 4: /* the last attack */
        motion.setMotion(motionPtr, mot_no_ret_b_atk_3(), NULL, 0, sequencePtr, mot_no_ret_b_atk_3(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        effect_sys.emi_set(EFF_KAMA_END, NULL, NULL, partsMat(getPartsPtr(PARTS_KAMA)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        timer = 0;
        rno2++;
        /* fall through */
    case 5: /* at the end of the motion it puts the scythe away */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            effect_sys.eff_del(EFF_KAMA, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_KAMA)), this, 0);
            setRno0123(R0_MOVE, R1_KAMA_SHIMAI, 0, 0);
            if (isEmDie())
                setRno0123(R0_DAMAGE, R1_DM_DOWN, 0, 0);
        }
        if (timer == 7)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_2, pos, 0, 0, 0, 0);
        if (timer == 19)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_3, pos, 0, 0, 0, 0);
        if (timer == 44)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_1, pos, 0, 0, 0, 0);
        kama_atk_set();
        break;
    }
    if (!get_motStopTimer()) {
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
    }
}

/* The attack of a foot at p: down = 1: it touches the ground in this frame, 0: it is in the air. */
void cEm24::ashi_atk_set(f32 *p, u8 down)
{
    if (dieSeOn == 1) {
        if (down == 1)
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_ASHI_DOWN, p, 0, 0, 0, 0);
    } else if (down == 1) {
        ATK_CK_WORK work;
        work.power = emExt->atkPower;
        work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
        work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
        work.flag = ATK_CK_WORK::ATK_FLAG_NO_ENEMY | ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08;
        work.range = 20.0f;
        work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
        work.se = ATK_CK_WORK::ATK_SE_ASHI;
        work.basaraUpTime = 0;
        work.no = 0;
        Attack_ck(*this, p, p, work);
        SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_ASHI_DOWN, p, 0, 0, 0, 0);
    } else if (Game.get_pRoom()->gameFrameCnt & 1) {
        ATK_CK_WORK work;
        work.power = emExt->atkPower;
        work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
        work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
        work.flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08;
        work.range = 12.0f;
        work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
        work.se = ATK_CK_WORK::ATK_SE_ASHI;
        work.basaraUpTime = 0;
        work.no = 0;
        Attack_ck(*this, p, p, work);
    }
}

/* The scythe hits at three points along its blade. */
void cEm24::kama_atk_set()
{
    if (Game.get_pRoom()->gameFrameCnt & 1)
        return;

    ATK_CK_WORK work;
    MTX mat;
    VEC p;
    work.power = 20000.0f;
    work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    work.flag = ATK_CK_WORK::ATK_FLAG_NO_ENEMY | ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08;
    work.range = 12.0f;
    work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
    work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    work.se = ATK_CK_WORK::ATK_SE_KAMA;
    work.basaraUpTime = 0;
    work.no = 0;
    VEC ofs[3] = {
        {0.0f, -30.0f, 25.0f, 1.0f},
        {0.0f, -35.0f, 0.0f, 1.0f},
        {0.0f, -30.0f, -25.0f, 1.0f},
    };
    copyMtx(mat, getPartsPtr(PARTS_KAMA)->getWMat2());
    for (int i = 0; i < 3; i++) {
        sceVu0ApplyMatrix(p, mat[0], ofs[i]);
        Attack_ck(*this, p, p, work);
    }
}

/* It is defeated: brings out the scythe, if it is not out yet, falls over and explodes. */
void cEm24::em_r1_dm_down()
{
    if (dieOn == 0) {
        if (kamaOn)
            rno2 = 2;
        else
            rno2 = 0;
        dieOn = 1;
    }
    switch (rno2) {
    case 0: /* brings out the scythe */
        motion.setMotion(motionPtr, MOT_KAMA_DASHI, NULL, 0, sequencePtr, MOT_KAMA_DASHI, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_KAMA_DASHI, pos, 0, 0, 0, 0);
        rno2++;
        /* fall through */
    case 1: {
        VEC move;
        VEC turn;
        setDmCnt(1);
        emBaseFlgDm |= DMFLG_LIE;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    case 2: /* begins to fall over */
        motion.setMotion(motionPtr, MOT_DIE, NULL, 0, sequencePtr, MOT_DIE, 0.0f, 60.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_DIE_KAMA, pos, 0, 0, 0, 0);
        timer = 0;
        rno2++;
        /* fall through */
    case 3: { /* falls and hits everybody near its body, but harms no enemies; until the motion ends */
        VEC move;
        VEC turn;
        setDmCnt(1);
        emBaseFlgDm |= DMFLG_LIE;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        ATK_CK_WORK work;
        work.range = 30.0f;
        work.power = 300.0f;
        work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
        work.flag = ATK_CK_WORK::ATK_FLAG_NO_ENEMY | ATK_CK_WORK::ATK_FLAG_08;
        work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
        work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
        work.se = ATK_CK_WORK::ATK_SE_WEP010;
        work.basaraUpTime = 0;
        work.no = 0;
        Attack_ck(*this, getPartsPtr(PARTS_BODY)->getWMat2()[3], getPartsPtr(PARTS_BODY)->getWMat2()[3], work);
        if (timer == 223) {
            effect_sys.emi_set(EFF_FALL, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_FALL, pos, 0, 0, 0, 0);
            CamWork.Start_Shake_Camera();
            Vib.setVib2(20, 0x80, 0);
        }
        if (timer == 157) {
            effect_sys.emi_set(EFF_FALL_ASHI, NULL, NULL, partsMat(getPartsPtr(PARTS_ASHI_2)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            effect_sys.emi_set(EFF_FALL_ASHI, NULL, NULL, partsMat(getPartsPtr(PARTS_ASHI_4)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        timer++;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    case 4: /* has fallen */
        timer = 0;
        emBaseFlg |= EMBASEFLG_2000000;
        rno2++;
        /* fall through */
    case 5: /* sinks slowly, with small explosions; the large one after 320 frames, after 380 it is taken away */
        motion.moveMotion();
        emBaseFlgDm |= DMFLG_LIE;
        if (get_motStopTimer())
            break;
        if (timer < 320) {
            if (timer % 10 == 0)
                little_Explosion(getPartsPtr(PARTS_BODY)->getWMat2()[3]);
        } else {
            if (timer == 320) {
                VEC p;
                p[0] = 0.0f;
                p[1] = 10.0f;
                p[2] = 0.0f;
                p[3] = 1.0f;
                sceVu0ApplyMatrix(p, getPartsPtr(PARTS_BODY)->get_oldWMat()[0], p);
                p[1] += 5.0f;
                ATK_CK_WORK work;
                work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
                work.flag = ATK_CK_WORK::ATK_FLAG_NO_ENEMY | ATK_CK_WORK::ATK_FLAG_08;
                work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
                work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                work.se = ATK_CK_WORK::ATK_SE_WEP010;
                work.range = 100.0f;
                work.power = 1500.0f;
                work.no = 0;
                work.basaraUpTime = 0;
                Explosion(EFF_EXPLOSION, p, work);
                SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_EXPLOSION, p, 0, 0, 0, 0);
            }
            if (timer == 380 && isEmDie())
                emflg |= EMFLG_DIE;
        }
        pos[1] -= 0.1f;
        PartsWorldCalc();
        timer++;
        break;
    }
}

/* A small explosion at a random point around p */
void cEm24::little_Explosion(f32 *p)
{
    VEC effPos;

    copyVec(effPos, p);
    effPos[0] += GameRand_set_sp1_1() * 60.0f;
    effPos[1] += GameRand_set_sp1_1() * 10.0f;
    effPos[2] += GameRand_set_sp1_1() * 60.0f;
    ATK_CK_WORK work;
    work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
    work.flag = ATK_CK_WORK::ATK_FLAG_NO_ENEMY | ATK_CK_WORK::ATK_FLAG_08;
    work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    work.se = ATK_CK_WORK::ATK_SE_WEP010;
    work.range = 20.0f;
    work.power = 300.0f;
    work.no = 0;
    work.basaraUpTime = 0;
    Explosion(EFF_COM_BAKUHATU, effPos, work);
    switch ((u8)(GameRnd() % 3)) {
    case 0:
        SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_EXPLOSION, effPos, 0, 0, 0, 0);
        break;
    case 1:
        SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_EXPLOSION_2, effPos, 0, 0, 0, 0);
        break;
    case 2:
        SndSE.seReq3D(Game.get_pRoom()->get_plComBankNo(), SE_PL_COM_EXPLOSION, effPos, 0, 0, 0, 0);
        break;
    }
}

void cEm24::Explosion(u32 effNo, f32 *p, ATK_CK_WORK &work)
{
    effect_sys.emi_set(effNo, p, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    Attack_ck(*this, p, p, work);
}

/* Throws its bombs in one of three patterns. Returns whether all of them are thrown. */
int cEm24::bomb_atk_set()
{
    u8 sum = 0;

    switch (bombStep) {
    case BOMB_SELECT: {
        timer2 = 0;
        u32 rnd = GameRnd();
        for (int i = 0; i < BOMB_TYPE_NUM; i++) {
            sum += Em24_Bomb_type_tbl[i];
            if (i == BOMB_TYPE_NUM - 1 || rnd < sum) {
                bombStep = i + 1;
                break;
            }
        }
        bombNo = 0;
        break;
    }
    case BOMB_AROUND:
        if (timer2 == 0) {
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_FLY_SHOT, this, PARTS_HAND_L);
            if (tobiNo != -1) {
                VEC to;
                TOBI_ATTACK_DATA data;
                sceVu0ApplyMatrix(to, getWMat2()[0], Em24_TargetPos_0[bombNo & 7]);
                ATK_CK_WORK work;
                work.range = 4.0f;
                work.power = 800.0f;
                work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
                work.flag = ATK_CK_WORK::ATK_FLAG_PASS_ENEMY | ATK_CK_WORK::ATK_FLAG_08;
                work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
                work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                work.se = ATK_CK_WORK::ATK_SE_WEP010;
                work.basaraUpTime = 0;
                work.no = 0;
                data.atk = work;
                copyMtx(data.mat, getPartsPtr(PARTS_ROOT)->getWMat2());
                TobiCtrl.Tobi_Shot(tobiNo, data, &to);
                tobiNo = -1;
            }
            timer2 = 20;
            bombNo++;
        } else {
            timer2--;
        }
        if (bombNo >= 16)
            bombStep = BOMB_END;
        break;
    case BOMB_FOUR:
        if (timer2 == 0) {
            for (int i = 0; i < 4; i++) {
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_FLY_SHOT, this, PARTS_HAND_L);
                if (tobiNo != -1) {
                    VEC to;
                    TOBI_ATTACK_DATA data;
                    sceVu0ApplyMatrix(to, getWMat2()[0], Em24_TargetPos_1[bombNo & 7]);
                    ATK_CK_WORK work;
                    work.range = 4.0f;
                    work.power = 800.0f;
                    work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
                    work.flag = ATK_CK_WORK::ATK_FLAG_PASS_ENEMY | ATK_CK_WORK::ATK_FLAG_08;
                    work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
                    work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                    work.se = ATK_CK_WORK::ATK_SE_WEP010;
                    work.basaraUpTime = 0;
                    work.no = 0;
                    data.atk = work;
                    copyMtx(data.mat, getPartsPtr(PARTS_ROOT)->getWMat2());
                    TobiCtrl.Tobi_Shot(tobiNo, data, &to);
                    tobiNo = -1;
                }
                bombNo++;
            }
            timer2 = 40;
        } else {
            timer2--;
        }
        if (bombNo >= 16)
            bombStep = BOMB_END;
        break;
    case BOMB_MANY:
        if (timer2 == 0) {
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_FLY_SHOT, this, PARTS_HAND_L);
            if (tobiNo != -1) {
                VEC to;
                TOBI_ATTACK_DATA data;
                sceVu0ApplyMatrix(to, getWMat2()[0], Em24_TargetPos_2[bombNo % 10u]);
                ATK_CK_WORK work;
                work.range = 4.0f;
                work.power = 800.0f;
                work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
                work.flag = ATK_CK_WORK::ATK_FLAG_PASS_ENEMY | ATK_CK_WORK::ATK_FLAG_08;
                work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
                work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                work.se = ATK_CK_WORK::ATK_SE_WEP010;
                work.basaraUpTime = 0;
                work.no = 0;
                data.atk = work;
                copyMtx(data.mat, getPartsPtr(PARTS_ROOT)->getWMat2());
                TobiCtrl.Tobi_Shot(tobiNo, data, &to);
                tobiNo = -1;
            }
            timer2 = 20;
            bombNo++;
        } else {
            timer2--;
        }
        if (bombNo >= 30)
            bombStep = BOMB_END;
        break;
    case BOMB_END:
        bombStep = BOMB_SELECT;
        return 1;
    }
    return 0;
}

/* Shoots an arrow every ten frames while arrowTime runs. Returns whether the target is too near or too far away for
   them; the result is never used. */
int cEm24::arrow_atk_set()
{
    if (arrowTime != 0) {
        if (targetDist < emExt->battleDist)
            return 1;
        if (targetDist > 400.0f)
            return 1;
        if (arrowTime % 10 == 0) {
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_EM24_ARROW, this, PARTS_BODY);
            if (tobiNo != -1) {
                TOBI_ATTACK_DATA data;
                VEC to;
                copyMtx(data.mat, getPartsPtr(PARTS_BODY)->get_oldWMat());
                copyVec(to, targetPos);
                to[1] += 10.0f;
                ATK_CK_WORK work;
                work.power = 300.0f;
                work.range = 0.01f;
                work.flag = ATK_CK_WORK::ATK_FLAG_08;
                work.type = ATK_CK_WORK::ATK_TYPE_TAMA;
                work.basaraUpTime = 0;
                work.no = 1;
                work.kind = ATK_CK_WORK::ATK_KIND_NOKE;
                work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                work.se = ATK_CK_WORK::ATK_SE_WEP002;
                data.atk = work;
                TobiCtrl.Tobi_ChangeData(tobiNo, 3.0f, 0.02f);
                TobiCtrl.Tobi_Shot(tobiNo, data, &to);
                tobiNo = -1;
            }
        }
        arrowTime--;
    }
    return 0;
}

/* Follows the route of its unit; while the player is near centerPos it goes for the nearest opponent instead. */
void cEm24::Search_Target()
{
    if ((u32)Game.get_pRoom()->gameFrameCnt % ((uniqueId & 7) + 1) == 0) {
        VEC to;
        u32 go;

        emBaseFlg &= ~EMBASEFLG_TARGET_PL;
        if (emflg & EMFLG_FRIEND)
            target = EmCtrl.EmSearchNear(*this, EMFLG_ENEMY, targetDist);
        else
            target = EmCtrl.EmSearchNear(*this, EMFLG_FRIEND, targetDist);
        emBaseFlg &= ~EMBASEFLG_STAY;
        emBaseFlg &= ~EMBASEFLG_EVENT_ROOT;
        if (target) {
            if (pPl == target)
                emBaseFlg |= EMBASEFLG_TARGET_PL;
            copyVec(to, target->getOldWorldPos());
            if (group->rootState == cEmGroupInfo::UNIT_WALK) {
                go = GO_EVENT_ROOT;
                if (capVu0LengthAB(pPl->getWorldPos(), centerPos) < 200.0f)
                    go = GO_TARGET;
            } else {
                go = GO_BASE;
            }
            targetOn = 1;
        } else {
            if (group->rootState == cEmGroupInfo::UNIT_WALK) {
                go = GO_EVENT_ROOT;
                capVu0UnitVector(to);
                targetOn = 1;
            } else {
                go = GO_BASE;
                targetOn = 0;
            }
        }
        switch (go) {
        case GO_TARGET:
            copyVec(targetPos, to);
            SearchRoot(to);
            targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
            break;
        case GO_EVENT_ROOT:
            Search_EventRoot();
            copyVec(targetPos, to);
            targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
            emBaseFlg |= EMBASEFLG_EVENT_ROOT;
            break;
        case GO_BASE:
            copyVec(targetPos, basePos);
            emBaseFlg |= EMBASEFLG_STAY;
            SearchRoot(basePos);
            targetDist = get_Vu0LengthAB(targetPos, pos);
            break;
        }
    } else {
        target = NULL;
    }
    if (pPl->hp == -1) {
        emBaseFlg |= EMBASEFLG_STAY;
        emBaseFlg &= ~EMBASEFLG_ROOT;
        copyVec(targetPos, getWorldPos());
        targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
    }
}

/* The spark at the joint that was hit; the machine changes its colours for a moment. */
void cEm24::hit_mark_eff_call()
{
    VEC effAng;
    int hit = 0;

    effAng[0] = 0.0f;
    effAng[1] = dm.effAng;
    effAng[2] = 0.0f;
    effAng[3] = 1.0f;
    if (isEmDie()) {
        if (dieTime == 0)
            effect_sys.emi_set(EFF_HIT, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    } else {
        effect_sys.emi_set(EFF_HIT, NULL, NULL, partsMat(getPartsPtr(dm.partsNo)), this, 0, cEFF_SYSTEM::EFF_KIND_0,
                           0, 0);
        hit = 1;
    }
    if (hit && hitClutOn == 0) {
        SetClutNo(CLUT_HIT);
        hitClutTime = 3;
        hitClutOn = 1;
    }
}

/* The feet: the attack while one is in the air and when it comes down, the effects and the sound. */
void cEm24::em_base_seq_move(u32 isEvent)
{
    if (get_motStopTimer())
        return;
    u32 seqFlag = motion.motion[MOTION_HALF_0].seqFlag;
    u32 group = isEvent == 1 ? 2 : 0; /* of the effects: a cutscene stops only group 0 */
    VEC effAng = {0.0f, 0.0f, 0.0f, 1.0f};
    if (seqFlag & SEQ_ASHI_1) {
        ashi_atk_set(getPartsPtr(PARTS_ASHI_1)->getWMat2()[3], 0);
        if (!(oldSeqFlag & SEQ_ASHI_1)) {
            effect_sys.emi_set(EFF_ASHI_UP, NULL, effAng, partsMat(getPartsPtr(PARTS_ASHI_1)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_ASHI_UP,
                          getPartsPtr(PARTS_ASHI_1)->get_oldWMat()[3], 0, 0, 0, 0);
        }
    } else if (oldSeqFlag & SEQ_ASHI_1) {
        ashi_atk_set(getPartsPtr(PARTS_ASHI_1)->getWMat2()[3], 1);
    }
    if (seqFlag & SEQ_ASHI_2) {
        ashi_atk_set(getPartsPtr(PARTS_ASHI_2)->getWMat2()[3], 0);
        if (!(oldSeqFlag & SEQ_ASHI_2)) {
            effect_sys.emi_set(EFF_ASHI_UP, NULL, effAng, partsMat(getPartsPtr(PARTS_ASHI_2)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_ASHI_UP,
                          getPartsPtr(PARTS_ASHI_2)->get_oldWMat()[3], 0, 0, 0, 0);
        }
    } else if (oldSeqFlag & SEQ_ASHI_2) {
        ashi_atk_set(getPartsPtr(PARTS_ASHI_2)->getWMat2()[3], 1);
    }
    if (seqFlag & SEQ_ASHI_3) {
        ashi_atk_set(getPartsPtr(PARTS_ASHI_3)->getWMat2()[3], 0);
        if (!(oldSeqFlag & SEQ_ASHI_3)) {
            effect_sys.emi_set(EFF_ASHI_UP, NULL, effAng, partsMat(getPartsPtr(PARTS_ASHI_3)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_ASHI_UP,
                          getPartsPtr(PARTS_ASHI_3)->get_oldWMat()[3], 0, 0, 0, 0);
        }
    } else if (oldSeqFlag & SEQ_ASHI_3) {
        ashi_atk_set(getPartsPtr(PARTS_ASHI_3)->getWMat2()[3], 1);
    }
    if (seqFlag & SEQ_ASHI_4) {
        ashi_atk_set(getPartsPtr(PARTS_ASHI_4)->getWMat2()[3], 0);
        if (!(oldSeqFlag & SEQ_ASHI_4)) {
            effect_sys.emi_set(EFF_ASHI_UP, NULL, effAng, partsMat(getPartsPtr(PARTS_ASHI_4)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), SE_ASHI_UP,
                          getPartsPtr(PARTS_ASHI_4)->get_oldWMat()[3], 0, 0, 0, 0);
        }
    } else if (oldSeqFlag & SEQ_ASHI_4) {
        ashi_atk_set(getPartsPtr(PARTS_ASHI_4)->getWMat2()[3], 1);
    }
    if (seqFlag & SEQ_ASHI_EFF_1)
        effect_sys.emi_set(EFF_ASHI_DOWN, NULL, effAng, partsMat(getPartsPtr(PARTS_ASHI_1)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, group);
    if (seqFlag & SEQ_ASHI_EFF_2)
        effect_sys.emi_set(EFF_ASHI_DOWN, NULL, effAng, partsMat(getPartsPtr(PARTS_ASHI_2)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, group);
    if (seqFlag & SEQ_ASHI_EFF_3)
        effect_sys.emi_set(EFF_ASHI_DOWN, NULL, effAng, partsMat(getPartsPtr(PARTS_ASHI_3)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, group);
    if (seqFlag & SEQ_ASHI_EFF_4)
        effect_sys.emi_set(EFF_ASHI_DOWN, NULL, effAng, partsMat(getPartsPtr(PARTS_ASHI_4)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, group);
    oldSeqFlag = seqFlag;
}
