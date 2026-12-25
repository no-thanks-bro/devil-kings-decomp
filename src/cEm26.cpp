/* The horseman: a soldier with a spear and his horse in one model. He charges at the player from a distance; near him he
   circles around him and attacks with the spear. */
#include "cEm26.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cEmWep.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "main.h"
#include "sub.h"
#include "sub_draw.h"

enum
{
    /* The joints of the horse and its rider */
    PARTS_UMA_HEAD = 3,     /* the point that hits during a charge */
    PARTS_FOOT_FRONT = 6,
    PARTS_FOOT_BACK = 13,
    PARTS_RIDER_HAND = 23,
    /* The effects */
    EFF_DASH_STEP = 0x1C9,
    EFF_DASH_WEP = 0x1CA,
    EFF_UKAGAI_WEP = 0x1D4,
    EFF_DASH = 0x1D5,
    EFF_UKAGAI = 0x1D6,
    /* The motions */
    MOT_DAMAGE = 5,
    MOT_DEAD = 6,
    /* The sounds of cEmCtrl::seBankNo */
    SE_RUN = 0x2A,
    SE_NEIGH = 0x2E,
    SE_DEAD = 0x2F,
    /* of cEmCtrl::dmSeBankNo */
    SE_RUN_WATER = 0xE0,
    SE_FALL = 0xE1,
    SE_FALL_WATER = 0xE2,
    /* of cRoom::stageBankNo */
    SE_STAGE_DASH = 0x26,
    SE_RATE = 32, /* neighs if GameRnd() is below this */
    WAIT_SE_TIME = 300,
    MOVE_TIME_MAX = 180
};

/* The events in the sequence of a motion (_Motion::seqFlag) */
enum
{
    SEQ_STEP_FRONT = 0x1000000,
    SEQ_STEP_BACK = 0x2000000,
    SEQ_STEP_BOTH = 0x4000000
};

void cEm26::Initialize()
{
    scale = 1.0f;
    em_base_initialize();
    setRno0123(R0_INIT, 0, 0, 0);
    moveArea = 60;
    oba.Oba_init_mat(this, 8.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
    oba.flag |= cOba::OBA_HEAVY;
}

void cEm26::r0_init()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (wep00Ptr) {
        wep00Ptr->attachParent(this, PARTS_RIDER_HAND);
        wep00Ptr->setOyaPtr(this);
        wep00Ptr->defMotFlg = 0;
    }
    setRno01(R0_MOVE, R1_WAIT00);
    if (variant == VARIANT_FOLLOW) {
        cEnemyHuman *leader = groupManager;
        follow = 1;
        emBaseFlg |= EMBASEFLG_GAMAN;
        emflg |= EMFLG_ALWAYS_MOVE;
        if (leader) {
            VEC ofs;
            MTX mat;
            capVu0UnitVector(ofs);
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, leader->ang[1]);
            sceVu0ApplyMatrix(ofs, mat[0], groupOfs);
            capVu0AddVectorXYZ(pos, leader->pos, ofs);
        }
    } else {
        follow = 0;
    }
    em_base_wep_init();
}

/* A horseman with VARIANT_FOLLOW copies the state of the head of its group. */
void cEm26::r0_move()
{
    cEnemyHuman *leader = NULL;

    em_kage_set();
    if (follow == 1) {
        leader = groupManager;
        if (leader) {
            rno1 = leader->rno1;
            rno2 = leader->rno2;
        }
    }
    switch (rno1) {
    default:
        setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        /* fall through */
    case R1_WAIT00:
    case R1_WAIT01:
        Em26_r1_move_wait();
        break;
    case R1_MOVE:
        Em26_r1_move_move();
        break;
    case R1_MOVE2:
        Em26_r1_move_move2();
        break;
    case R1_UKAGAI_L:
    case R1_UKAGAI_R:
        Em26_r1_move_ukagai_l();
        break;
    case R1_B_ATK01:
    case R1_B_ATK02:
    case R1_B_ATK03:
    case R1_B_ATK04:
    case R1_S_ATK01:
    case R1_S_ATK02:
    case R1_S_ATK03:
    case R1_S_ATK04:
        Em26_r1_move_atk();
        em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SPEAR, 1, 0, 0);
        break;
    case R1_ATK_DASH:
        Em26_r1_move_atk_dash();
        break;
    }
    if (follow == 1 && leader)
        copyVec(ang, leader->ang);
}

/* Stands, sometimes neighs, and checks the distance to its target. */
void cEm26::Em26_r1_move_wait()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f,
                         MOT_FLG_DEFAULT);
        timer = WAIT_SE_TIME;
        rno2++;
        /* fall through */
    case 1:
        if (motion.moveMotion()) {
            if (!(emBaseFlg & EMBASEFLG_STAY)) {
                if (emBaseFlg & EMBASEFLG_EVENT_ROOT) {
                    setRno0123(R0_MOVE, R1_UKAGAI_L, 0, 0);
                } else if (emBaseFlg & EMBASEFLG_TARGET_PL) {
                    if (targetDist < emExt->battleDist)
                        setRno0123(R0_MOVE, R1_MOVE, 0, 0);
                    else if (targetDist < searchDist)
                        setRno0123(R0_MOVE, R1_UKAGAI_L, 0, 0);
                }
            } else {
                if (targetDist >= 40.0f)
                    setRno0123(R0_MOVE, R1_UKAGAI_L, 0, 0);
            }
        }
        if (timer == 0) {
            if (GameRnd() < SE_RATE)
                SndSE.seReq3D(voiceBank(), SE_NEIGH, pos, 0, 0, 0, 0);
            timer = WAIT_SE_TIME;
        } else {
            timer--;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Circles around the target. */
void cEm26::Em26_r1_move_move()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        setMotionSpeed(this, 1.0f);
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        motion.moveMotion();
        if (timer > MOVE_TIME_MAX)
            setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        if (!(emBaseFlg & EMBASEFLG_STAY)) {
            if (targetDist < 15.0f && Dest_ck(pos, ang[1], targetPos, PI / 180.0f * 140.0f) == 1
                && !Dest_ck(pos, ang[1], targetPos, PI / 180.0f * 40.0f)
                && (int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate) {
                setRno0123(R0_MOVE, R1_S_ATK01, 0, 0);
            } else if (targetDist < emExt->battleDist) {
                if (timer % 10 == 0) {
                    VEC dir;
                    capVu0SubVectorXYZ(dir, targetPos, pos);
                    sceVu0Normalize(dir, dir);
                    sceVu0ScaleVectorXYZ(aroundMove, dir, 0.2f);
                    if (Side_ck(get_oldWMat(), targetPos))
                        aroundAng = -PI / 2;
                    else
                        aroundAng = PI / 2;
                }
                capVu0AddVectorXYZ(pos, pos, aroundMove);
            } else {
                setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
            }
            ang[1] = Muki_plus_y(pos, movePos, Adjust_theta(ang[1] + aroundAng), PI / 180.0f);
            ang[1] = Adjust_theta(ang[1] - aroundAng);
        } else {
            setRno0123(R0_MOVE, R1_UKAGAI_L, 0, 0);
        }
        timer++;
        break;
    }
}

/* Attacks for two or three rounds of the motion, with two attacks in each. */
void cEm26::Em26_r1_move_atk()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: {
        u8 no = mot_no_ret_s_atk_1();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 30.0f, MOT_FLG_DEFAULT);
        atkCnt = (GameRnd() & 1) + 1;
        rno2++;
    }
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (atkCnt == 0)
                setRno01(R0_MOVE, R1_WAIT00);
            else
                atkCnt--;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Turns to the target and gets ready to charge. */
void cEm26::Em26_r1_move_ukagai_l()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        setMotionSpeed(this, 1.0f);
        if (wep00Ptr)
            effect_sys.emi_set(EFF_UKAGAI_WEP, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if ((floorFlag & FLOOR_WATER) || (floorFlag & FLOOR_SHORE))
            effect_sys.emi_set(EFF_COM_UMA_JUMP_WATER, NULL, NULL, partsMat(getPartsPtr(PARTS_FOOT_FRONT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        else
            effect_sys.emi_set(EFF_UKAGAI, NULL, NULL, partsMat(getPartsPtr(PARTS_FOOT_FRONT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        copyVec(aroundMove, movePos);
        if (GameRnd() < SE_RATE)
            SndSE.seReq3D(voiceBank(), SE_NEIGH, pos, 0, 0, 0, 0);
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* turns until the motion ends; if the target is near, it circles around it instead of charging */
        if (get_motStopTimer())
            break;
        if (timer >= 6)
            ang[1] = Muki_plus_y(pos, aroundMove, ang[1], 0.1f);
        timer++;
        if (motion.moveMotion()) {
            if ((emBaseFlg & EMBASEFLG_STAY) || (emBaseFlg & EMBASEFLG_EVENT_ROOT))
                setRno0123(R0_MOVE, R1_MOVE2, 0, 0);
            else if (targetDist <= emExt->battleDist)
                setRno0123(R0_MOVE, R1_MOVE, 0, 0);
            else if (Dest_ck(pos, ang[1], movePos, PI / 180.0f * 10.0f))
                setRno0123(R0_MOVE, R1_ATK_DASH, 0, 0);
            else
                setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Charges until the target has been out of view for a while or rising ground is in front of it; then it slows down. */
void cEm26::Em26_r1_move_atk_dash()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* starts to charge */
        motion.setMotion(motionPtr, mot_no_ret_b_atk_2(), NULL, 0, sequencePtr, mot_no_ret_b_atk_2(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        timer = (GameRnd() & 0x1F) + 30;
        timer1 = 0;
        timer2 = 0;
        dashEnd = 0;
        if (GameRnd() < SE_RATE) {
            u32 bank;
            u32 no;
            if (GameRnd() % 5 < 4) {
                bank = voiceBank();
                no = VOICE_KAKARE + (GameRnd() & 3);
            } else {
                bank = Game.get_pRoom()->get_stageBankNo();
                no = SE_STAGE_DASH;
            }
            SndSE.seReq3D(bank, no, pos, 0, 0, 0, 0);
        }
        rno2++;
        /* fall through */
    case 1: /* charges; dashEnd ends it at the end of a round of the motion */
        if (get_motStopTimer())
            return;
        if (follow != 1)
            ang[1] = Muki_plus_y(pos, movePos, ang[1], 0.005f);
        if (motion.moveMotion()) {
            if (dashEnd)
                rno2++;
            timer2 = 0;
        }
        if (!Dest_ck(pos, ang[1], targetPos, PI / 4)) {
            if (timer == 0)
                dashEnd = 1;
            else
                timer--;
        }
        if (timer1 % 3 == 0) {
            if (!(emBaseFlg & EMBASEFLG_CLIP))
                dash_atk_set();
        } else if (timer1 % 3 == 1) {
            if (check_Kabe())
                dashEnd = 1;
        }
        if (timer2 == 9) {
            if (floorFlag & FLOOR_WATER)
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_RUN_WATER, pos, 0, 0, 0, 0);
            else
                SndSE.seReq3D(voiceBank(), SE_RUN, pos, 0, 0, 0, 0);
        }
        timer2++;
        if (timer1 == 10)
            effect_sys.emi_set(EFF_DASH, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (timer1 % 2 == 0)
            effect_sys.emi_set(EFF_DASH_STEP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (!(emBaseFlg & EMBASEFLG_CLIP) && timer1 % 4 == 0 && wep00Ptr)
            effect_sys.emi_set(EFF_DASH_WEP, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        timer1++;
        break;
    case 2: /* slows down */
        motion.setMotion(motionPtr, mot_no_ret_b_atk_3(), NULL, 0, sequencePtr, mot_no_ret_b_atk_3(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 3:
        if (get_motStopTimer())
            return;
        timer++;
        if (motion.moveMotion())
            setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        break;
    }
    if (!get_motStopTimer()) {
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
    }
}

/* Returns whether something is in front of it. It does not look for walls, but for rising ground. */
int cEm26::check_Kabe()
{
    MTX mat;
    VEC end = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC start;

    end[2] = 40.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, ang[1]);
    sceVu0ApplyMatrix(end, mat[0], end);
    capVu0AddVectorXYZ(end, pos, end);
    copyVec(start, pos);
    end[1] += 15.0f;
    start[1] += 15.0f;
    return cAD.HitCheck(start, end, ATARI_GROUND, 0);
}

/* Returns on which side of the matrix mat the point is; 1 = right, 0 = left. */
int cEm26::Side_ck(MTX mat, f32 *to)
{
    VEC dir;

    capVu0SubVectorXYZ(dir, to, mat[3]);
    if (mat[2][0] * dir[2] < mat[2][2] * dir[0])
        return 0;
    return 1;
}

/* It has only two reactions: flinching and dying. */
void cEm26::R0_damage_base()
{
    emBaseFlgDm = 0;
    if (rno1 == R1_DM_DOWN)
        em26_r1_dm_dead();
    else
        em26_r1_dm_damage();
}

void cEm26::em26_r1_dm_damage()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_DAMAGE, NULL, 0, sequencePtr, MOT_DAMAGE, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 1: /* flinches until the motion ends; then it stands or dies */
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (emflg & EMFLG_DIE_EVENT)
                setRno01(R0_DAMAGE, R1_DM_DOWN);
            else
                setRno01(R0_MOVE, R1_WAIT00);
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm26::em26_r1_dm_dead()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* rears up, then falls over */
        motion.setMotion(motionPtr, MOT_DEAD, NULL, 0, sequencePtr, MOT_DEAD, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        SndSE.seReq3D(voiceBank(), SE_DEAD, pos, 0, 0, 0, 0);
        if (floorFlag & FLOOR_WATER)
            effect_sys.emi_set(EFF_COM_UMA_JUMP_WATER, NULL, NULL, partsMat(getPartsPtr(PARTS_FOOT_FRONT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        else
            effect_sys.emi_set(EFF_COM_UMA_JUMP, NULL, NULL, partsMat(getPartsPtr(PARTS_FOOT_FRONT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* hits the ground after 50 frames; at the end of the motion it is taken away */
        setDmCnt(1);
        emBaseFlgDm |= DMFLG_LIE;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (emflg & EMFLG_DIE_EVENT)
                emflg |= EMFLG_DIE;
        }
        if (timer == 50) {
            if ((floorFlag & FLOOR_WATER) || (floorFlag & FLOOR_SHORE))
                effect_sys.emi_set(EFF_COM_UMA_FALL_WATER, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            else
                effect_sys.emi_set(EFF_COM_UMA_FALL, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            if (floorFlag & FLOOR_WATER)
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_FALL_WATER, pos, 0, 0, 0, 0);
            else
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_FALL, pos, 0, 0, 0, 0);
        }
        timer++;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* The head of the horse hits the player and his allies in its way. */
void cEm26::dash_atk_set()
{
    ATK_CK_WORK work;
    VEC p;

    work.power = emExt->spAtkPower;
    work.kind = ATK_CK_WORK::ATK_KIND_FLY_HIGH;
    work.flag = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_PASS_ENEMY;
    work.range = 8.0f;
    work.type = EM_ATK_TYPE_B;
    work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    work.se = ATK_CK_WORK::ATK_SE_UMA;
    work.basaraUpTime = 0;
    work.no = 0;
    copyVec(p, getPartsPtr(PARTS_UMA_HEAD)->get_oldWMat()[3]);
    Attack_ck(*this, p, p, work);
}

/* Runs along the route or back to its position, without fighting. */
void cEm26::Em26_r1_move_move2()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* starts to run */
        motion.setMotion(motionPtr, mot_no_ret_b_atk_2(), NULL, 0, sequencePtr, mot_no_ret_b_atk_2(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        setMotionSpeed(this, 1.0f);
        timer = 0;
        rno2++;
        timer2 = 0;
        /* fall through */
    case 1: /* runs until it has arrived, has no route any more or the ground rises in front of it */
        if (get_motStopTimer())
            return;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], 0.02f);
        if (motion.moveMotion())
            timer2 = 0;
        if (get_Vu0LengthAB(pos, movePos) < 15.0f)
            rno2 = 2;
        if (emBaseFlg & EMBASEFLG_STAY) {
            if (targetDist < 40.0f)
                rno2 = 2;
        } else if (!(emBaseFlg & EMBASEFLG_EVENT_ROOT)) {
            rno2 = 2;
        }
        if (timer1 % 3 == 0) { /* a slip: nothing counts timer1 here, only timer */
            if (check_Kabe())
                rno2 = 2;
        }
        if (timer2 == 9) {
            if (floorFlag & FLOOR_WATER)
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_RUN_WATER, pos, 0, 0, 0, 0);
            else
                SndSE.seReq3D(voiceBank(), SE_RUN, pos, 0, 0, 0, 0);
        }
        timer2++;
        timer++;
        break;
    case 2: /* slows down */
        motion.setMotion(motionPtr, mot_no_ret_b_atk_3(), NULL, 0, sequencePtr, mot_no_ret_b_atk_3(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 3:
        if (get_motStopTimer())
            return;
        timer++;
        if (motion.moveMotion())
            setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        break;
    }
    if (!get_motStopTimer()) {
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
    }
}

/* It only attacks the player. */
void cEm26::Search_Target()
{
    if ((u32)Game.get_pRoom()->gameFrameCnt % ((uniqueId & 7) + 1) == 0) {
        VEC to;
        int go;

        emBaseFlg &= ~EMBASEFLG_TARGET_PL;
        if (emflg & EMFLG_FRIEND)
            target = EmCtrl.EmSearchNear(*this, EMFLG_ENEMY, targetDist);
        else
            target = EmCtrl.EmSearchNear(*this, EMFLG_FRIEND, targetDist);
        emBaseFlg &= ~EMBASEFLG_STAY;
        emBaseFlg &= ~EMBASEFLG_EVENT_ROOT;
        if (target && PlCtrl.pPl == target) {
            emBaseFlg |= EMBASEFLG_TARGET_PL;
            copyVec(to, target->getOldWorldPos());
            if (group->rootState == cEmGroupInfo::UNIT_WALK) {
                if (group->unit->rootKind & cEmGroupInfo::ROOT_KEEP_WAY)
                    go = GO_EVENT_ROOT;
                else
                    go = EmCtrl.getBlockNo(to) != blockNo ? GO_EVENT_ROOT : GO_TARGET;
            } else {
                go = GO_BASE;
                if (emBaseFlg & EMBASEFLG_TARGET_PL)
                    go = GO_TARGET;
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
            targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
            if (SearchRoot(to) == 1)
                go = GO_BASE;
            break;
        case GO_EVENT_ROOT:
            Search_EventRoot();
            copyVec(targetPos, to);
            targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
            emBaseFlg |= EMBASEFLG_EVENT_ROOT;
            break;
        }
        if (go == GO_BASE) {
            emBaseFlg |= EMBASEFLG_STAY;
            copyVec(targetPos, basePos);
            targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
            if (SearchRoot(basePos) == 1) {
                copyVec(targetPos, getWorldPos());
                targetDist = 0.0f;
            }
        }
    } else {
        target = NULL;
    }
    if (PlCtrl.pPl->hp == -1) {
        emBaseFlg |= EMBASEFLG_STAY;
        emBaseFlg &= ~EMBASEFLG_ROOT;
        copyVec(targetPos, getWorldPos());
        targetDist = get_Vu0LengthAB(targetPos, getWorldPos());
    }
    guardWait--;
    if (guardWait < 0)
        guardWait = 0;
    if (target && target != PlCtrl.pPl)
        guardWait = 1200;
}

/* The effects of the hooves: dust, or splashes in water. */
void cEm26::check_Seq_Original(u32 seqFlag, u32 group)
{
    f32 (*mat)[4];

    if (seqFlag & SEQ_STEP_FRONT) {
        mat = getPartsPtr(PARTS_FOOT_FRONT)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_UMA_STEP_WATER, effPos, ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else {
            effect_sys.emi_set(EFF_COM_UMA_STEP, mat[3], ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
    }
    if (seqFlag & SEQ_STEP_BACK) {
        mat = getPartsPtr(PARTS_FOOT_BACK)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_UMA_STEP_WATER, effPos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else {
            effect_sys.emi_set(EFF_COM_UMA_STEP, mat[3], ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
    }
    if (seqFlag & SEQ_STEP_BOTH) {
        mat = getPartsPtr(PARTS_FOOT_FRONT)->getWMat2();
        f32 (*matBack)[4] = getPartsPtr(PARTS_FOOT_BACK)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            VEC effPosBack;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_UMA_STEP_2_WATER, effPos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
            effPosBack[0] = matBack[3][0];
            effPosBack[1] = y;
            effPosBack[2] = matBack[3][2];
            effect_sys.emi_set(EFF_COM_UMA_STEP_2_WATER, effPosBack, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else {
            effect_sys.emi_set(EFF_COM_UMA_STEP_2, mat[3], ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
            effect_sys.emi_set(EFF_COM_UMA_STEP_2, matBack[3], ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
    }
}
