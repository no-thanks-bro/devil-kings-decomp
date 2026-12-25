/* The soldiers with a sword or a spear and the generals. They circle around the target, run at it with one attack or make a
   combo of four attacks, which is a single motion. The generals of Akechi with a scythe (DEMON_TYPE_KAMA) can fly at it spinning. */
#include "cEm08.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmWep.h"
#include "cGame.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "main.h"
#include "sub.h"
#include "sub_draw.h"

enum
{
    EFF_JUMP_ATK_KAITEN = 0xB2, /* it spins through the air */
    SE_JUMP_ATK_KAITEN = 0x3A   /* the same, a sound of cRoom::stageBankNo */
};

/* The motions */
enum
{
    MOT_JUMP_ATK_DOWN = 0x5F,
    MOT_JUMP_ATK_DOWN_LOOP = 0x60,
    MOT_JUMP_ATK_GROUND = 0x61,
    MOT_SIDE_STEP = 0xDE
};

void cEm08::Initialize()
{
    scale = 1.0f;
    em_base_initialize();
    setRno0123(R0_INIT, 0, 0, 0);
    oba.Oba_init_mat(this, 4.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
}

/* Takes the weapon in the right hand, in the left one if the soldier moves mirrored. In the army of Akechi the generals
   become demons (demonType). */
void cEm08::r0_init()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (uniqueId & 1)
        setRno01(R0_MOVE, R1_WAIT00);
    else
        setRno01(R0_MOVE, R1_WAIT01);
    int army = Game.get_pRoom()->armyTeki;
    if (emflg & EMFLG_ENEMY)
        army = Game.get_pRoom()->armyTeki;
    else if (emflg & EMFLG_FRIEND)
        army = Game.get_pRoom()->armyMikata;
    if (army == ARMY_AKECHI) {
        switch (emType) {
        case EM_TYPE_BUSYOU_10:
        case EM_TYPE_BUSYOU_11:
        case EM_TYPE_BUSYOU_12:
        case EM_TYPE_BUSYOU_13:
            demonType = DEMON_TYPE_KAMA;
            break;
        case EM_TYPE_BUSYOU_14:
        case EM_TYPE_BUSYOU_15:
            demonType = DEMON_TYPE_AKE;
            break;
        }
    }
    if (wep00Ptr) {
        switch (emType) {
        case EM_TYPE_BUSYOU_9:
        case EM_TYPE_BUSYOU_11:
        case EM_TYPE_BUSYOU_13:
        case EM_TYPE_BUSYOU_15:
            defMotFlg = 0;
            wep00Ptr->attachParent(this, PARTS_HAND_R);
            break;
        default:
            if (defMotFlg & _Motion::FLAG_MIRROR) {
                wep00Ptr->attachParent(this, PARTS_HAND_L);
                if (wep00Ptr->getId() != EM_ID_WEP009 && wep00Ptr->getId() != EM_ID_WEP012
                    && wep00Ptr->getId() != EM_ID_WEP015 && wep00Ptr->getId() != EM_ID_WEP023
                    && wep00Ptr->getId() != EM_ID_WEP024 && wep00Ptr->getId() != EM_ID_WEP031
                    && wep00Ptr->getId() != EM_ID_WEP032 && wep00Ptr->getId() != EM_ID_WEP042
                    && wep00Ptr->getId() != EM_ID_WEP043 && wep00Ptr->getId() != EM_ID_WEP052) {
                    wep00Ptr->pos[1] = -0.5f;
                    wep00Ptr->ang[0] = PI;
                }
                wep00Ptr->defMotFlg |= _Motion::FLAG_MIRROR;
            } else {
                wep00Ptr->attachParent(this, PARTS_HAND_R);
            }
            break;
        }
        wep00Ptr->setOyaPtr(this);
    }
    if (wep01Ptr) {
        wep01Ptr->attachParent(this, PARTS_BODY);
        ((cEmWep *)wep01Ptr)->setOyaPtr(this);
    }
    em_base_wep_init();
    oba.flag &= ~cOba::OBA_HEAVY;
}

void cEm08::em_r1_move_b_atk01()
{
    u8 se = em_check_WepType_SE();

    em_atk_set(EM_ATK_TYPE_B, ATK_CK_WORK::ATK_ATTR_NONE, se, 1, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_b_atk_1(), NULL, 0, sequencePtr, mot_no_ret_b_atk_1(), 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        Voice_call_kyou();
        if (emBaseFlg & EMBASEFLG_ATK_UP)
            setMotionSpeed(this, walkSpeed + 0.3f);
        else
            setMotionSpeed(this, walkSpeed);
        rno2++;
        /* fall through */
    case 1: /* turns to the target while it attacks; then it walks on */
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 10.0f);
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_MOVE);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm08::em_r1_move_b_atk02()
{
    u8 se = em_check_WepType_SE();

    em_atk_set(EM_ATK_TYPE_B, ATK_CK_WORK::ATK_ATTR_NONE, se, 2, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_b_atk_2(), NULL, 0, sequencePtr, mot_no_ret_b_atk_2(), 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        Voice_call_kyou();
        rno2++;
        /* fall through */
    case 1: /* attacks until the motion ends; then it walks on, or circles around a target that is near */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            setRno01(R0_MOVE, R1_MOVE);
            if (battleDist > targetDist) {
                if (GameRnd() & 1)
                    setRno01(R0_MOVE, R1_UKAGAI_L);
                else
                    setRno01(R0_MOVE, R1_UKAGAI_R);
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm08::em_r1_move_b_atk03()
{
    u8 se = em_check_WepType_SE();

    em_atk_set(EM_ATK_TYPE_B, ATK_CK_WORK::ATK_ATTR_NONE, se, 3, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_b_atk_3(), NULL, 0, sequencePtr, mot_no_ret_b_atk_3(), 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        Voice_call_kyou();
        rno2++;
        /* fall through */
    case 1: /* attacks until the motion ends; then it walks on, or circles around a target that is near */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            setRno01(R0_MOVE, R1_MOVE);
            if (battleDist > targetDist) {
                if (GameRnd() & 1)
                    setRno01(R0_MOVE, R1_UKAGAI_L);
                else
                    setRno01(R0_MOVE, R1_UKAGAI_R);
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm08::em_r1_move_b_atk04()
{
    u8 se = em_check_WepType_SE();

    em_atk_set(EM_ATK_TYPE_B, ATK_CK_WORK::ATK_ATTR_NONE, se, 4, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_b_atk_4(), NULL, 0, sequencePtr, mot_no_ret_b_atk_4(), 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        Voice_call_kyou();
        rno2++;
        /* fall through */
    case 1: /* attacks until the motion ends; then it walks on, or circles around a target that is near */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            setRno01(R0_MOVE, R1_MOVE);
            if (battleDist > targetDist) {
                if (GameRnd() & 1)
                    setRno01(R0_MOVE, R1_UKAGAI_L);
                else
                    setRno01(R0_MOVE, R1_UKAGAI_R);
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* The first quick attack. Soldiers and generals walk on after it, a ninja goes on with em_r1_move_s_atk02(). */
void cEm08::em_r1_move_s_atk01()
{
    u8 se = em_check_WepType_SE();

    em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, se, 1, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_s_atk_1(), NULL, 0, sequencePtr, mot_no_ret_s_atk_1(), 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        Voice_call_jaku();
        rno2++;
        /* fall through */
    case 1: /* attacks until the motion ends; then a ninja attacks again, all others walk on */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            switch (emType) {
            case EM_TYPE_SWORD:
            case EM_TYPE_SPEAR:
                setRno01(R0_MOVE, R1_MOVE);
                break;
            case EM_TYPE_BUSYOU_5:
            case EM_TYPE_BUSYOU:
            case EM_TYPE_BUSYOU_9:
                setRno01(R0_MOVE, R1_MOVE);
                break;
            case EM_TYPE_BUSYOU_10:
            case EM_TYPE_BUSYOU_11:
            case EM_TYPE_BUSYOU_12:
            case EM_TYPE_BUSYOU_13:
            case EM_TYPE_BUSYOU_14:
            case EM_TYPE_BUSYOU_15:
                setRno01(R0_MOVE, R1_MOVE);
                break;
            default:
                setRno01(R0_MOVE, R1_S_ATK02);
                break;
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* The second quick attack of a ninja; em_r1_move_s_atk03() follows. */
void cEm08::em_r1_move_s_atk02()
{
    u8 se = em_check_WepType_SE();

    em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, se, 2, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_s_atk_2(), NULL, 0, sequencePtr, mot_no_ret_s_atk_2(), 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        Voice_call_jaku();
        rno2++;
        /* fall through */
    case 1: /* attacks until the motion ends; only a ninja gets here, and it attacks again */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            switch (emType) {
            case EM_TYPE_SWORD:
            case EM_TYPE_SPEAR:
                setRno01(R0_MOVE, R1_S_ATK03);
                break;
            case EM_TYPE_BUSYOU_5:
            case EM_TYPE_BUSYOU:
            case EM_TYPE_BUSYOU_9:
            case EM_TYPE_BUSYOU_10:
            case EM_TYPE_BUSYOU_11:
            case EM_TYPE_BUSYOU_12:
            case EM_TYPE_BUSYOU_13:
            case EM_TYPE_BUSYOU_14:
            case EM_TYPE_BUSYOU_15:
                setRno01(R0_MOVE, R1_MOVE);
                break;
            case EM_TYPE_SHINOBI:
            case EM_TYPE_SHINOBI_2:
                setRno01(R0_MOVE, R1_S_ATK03);
                break;
            default:
                if (GameRnd() % 100 > 80)
                    setRno01(R0_MOVE, R1_B_ATK03);
                else
                    setRno01(R0_MOVE, R1_S_ATK03);
                break;
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* The third quick attack of a ninja; the fourth follows. */
void cEm08::em_r1_move_s_atk03()
{
    u8 se = em_check_WepType_SE();

    em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, se, 3, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_s_atk_3(), NULL, 0, sequencePtr, mot_no_ret_s_atk_3(), 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        Voice_call_jaku();
        rno2++;
        /* fall through */
    case 1: /* attacks until the motion ends; only a ninja gets here, and it attacks for the last time */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            switch (emType) {
            case EM_TYPE_SWORD:
            case EM_TYPE_SPEAR:
                if (GameRnd() & 1)
                    setRno01(R0_MOVE, R1_B_ATK04);
                else
                    setRno01(R0_MOVE, R1_S_ATK04);
                break;
            case EM_TYPE_BUSYOU_5:
            case EM_TYPE_BUSYOU:
            case EM_TYPE_BUSYOU_9:
            case EM_TYPE_BUSYOU_10:
            case EM_TYPE_BUSYOU_11:
            case EM_TYPE_BUSYOU_12:
            case EM_TYPE_BUSYOU_13:
            case EM_TYPE_BUSYOU_14:
            case EM_TYPE_BUSYOU_15:
                setRno01(R0_MOVE, R1_MOVE);
                break;
            case EM_TYPE_SHINOBI:
            case EM_TYPE_SHINOBI_2:
                setRno01(R0_MOVE, R1_S_ATK04);
                break;
            default:
                if (GameRnd() % 100 > 20)
                    setRno01(R0_MOVE, R1_B_ATK04);
                else
                    setRno01(R0_MOVE, R1_S_ATK04);
                break;
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm08::em_r1_move_s_atk04()
{
    u8 se = em_check_WepType_SE();

    em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, se, 4, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_s_atk_4(), NULL, 0, sequencePtr, mot_no_ret_s_atk_4(), 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        Voice_call_jaku();
        rno2++;
        /* fall through */
    case 1: /* attacks until the motion ends; then it walks on, or circles around a target that is near */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            setRno01(R0_MOVE, R1_MOVE);
            if (battleDist > targetDist) {
                if (GameRnd() & 1)
                    setRno01(R0_MOVE, R1_UKAGAI_L);
                else
                    setRno01(R0_MOVE, R1_UKAGAI_R);
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Runs at the target and attacks. In a joint attack ordered by a general it may stand for a moment first and then
   jump. */
void cEm08::em_r1_move_atk_dash()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;
    int atOnce = 0;
    f32 blend = 0.0f;

    u8 se = em_check_WepType_SE();
    em_atk_set(EM_ATK_TYPE_DASH, ATK_CK_WORK::ATK_ATTR_NONE, se, 1, 0, 0);
    if (rno2 == 0)
        blend = rno3;
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0: /* starts the attack and continues with 3, or stands first */
        if (EmCtrl.bukaAtkKind == 0 || (EmCtrl.bukaAtkKind == 1 && battleDist < targetDist))
            atOnce = 1;
        if (atOnce == 1 || !isBukaAtkStart(&EmCtrl)) {
            motion.setMotion(motionPtr, mot_no_ret_dash_atk(), NULL, 0, sequencePtr, mot_no_ret_dash_atk(), 0.0f,
                             blend, defMotFlg | MOT_FLG_DEFAULT);
            Voice_call_dash_atk();
            switch (emType) {
            case EM_TYPE_BUSYOU_9:
            case EM_TYPE_BUSYOU_11:
            case EM_TYPE_BUSYOU_13:
            case EM_TYPE_BUSYOU_15:
                if (GameRnd() % 100 > 70)
                    setDmCnt(30);
                break;
            }
            dmMove[0] = 0.0f;
            dmMove[1] = 0.0f;
            dmMove[2] = GameRand_set_sp0_1() * 2.0f + 1.0f;
            dmMove[3] = 1.0f;
            motion.moveMotion();
            rno2 = 3;
            break;
        }
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* stands for 40 frames; then it jumps at the target, or attacks from where it is if it cannot jump */
        emBaseFlg2 |= EMBASEFLG2_NO_POS_Y;
        if (get_motStopTimer())
            break;
        if (++timer > 40) {
            if (set_moveXZ_jumping(pos, targetPos))
                setRno01(R0_MOVE, R1_JUMP_ATK_UP);
            else
                setRno01(R0_MOVE, R1_S_ATK01);
        }
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* never reached: the same attack as in 0 */
        motion.setMotion(motionPtr, mot_no_ret_dash_atk(), NULL, 0, sequencePtr, mot_no_ret_dash_atk(), 0.0f, blend,
                         defMotFlg | MOT_FLG_DEFAULT);
        Voice_call_dash_atk();
        switch (emType) {
        case EM_TYPE_BUSYOU_9:
        case EM_TYPE_BUSYOU_11:
        case EM_TYPE_BUSYOU_13:
        case EM_TYPE_BUSYOU_15:
            if (GameRnd() % 100 > 70)
                setDmCnt(30);
            break;
        }
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = GameRand_set_sp0_1() * 2.0f + 1.0f;
        dmMove[3] = 1.0f;
        rno2++;
        /* fall through */
    case 3: /* slides forward during the attack, slower and slower, until the motion ends */
        if (get_motStopTimer())
            break;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, ang[1]);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.8f;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_MOVE);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Circles around the target at a random speed; after three to six rounds of the motion it turns round. */
void cEm08::em_r1_move_ukagai_l()
{
    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: { /* begins, for three to six rounds of the motion */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        timer = (GameRnd() & 3) + 2;
        u8 no = GameRnd() % 5;
        switch (no) {
        case 0:
            ukagaiSpeed = walkSpeed + 0.3f;
            break;
        case 1:
            ukagaiSpeed = walkSpeed + 0.5f;
            break;
        default:
            ukagaiSpeed = walkSpeed + 0.1f;
            break;
        }
        setMotionSpeed(this, ukagaiSpeed + 0.5f);
    }
        /* fall through */
    case 1: /* looks at the target; then it goes the other way round, or after the target when that is too far away */
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 5.0f);
        if (motion.moveMotion()) {
            if (--timer < 0)
                setRno01(R0_MOVE, R1_UKAGAI_R);
            if (emBaseFlg & EMBASEFLG_STAY)
                setRno01(R0_MOVE, R1_MOVE);
            if (targetDist > battleDist * 2.0f)
                setRno01(R0_MOVE, R1_MOVE);
        }
        if (emType == EM_TYPE_SHINOBI_2 && GameRnd() < 2)
            setRno01(R0_MOVE, R1_MOVE2);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        em_r1_sub_battle_bk();
        setKyoukouRtn();
        break;
    }
}

void cEm08::em_r1_move_ukagai_r()
{
    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: { /* begins, for three to six rounds of the motion */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT | _Motion::FLAG_REVERSE);
        rno2++;
        timer = (GameRnd() & 3) + 2;
        u8 no = GameRnd() % 5;
        switch (no) {
        case 0:
            ukagaiSpeed = walkSpeed + 0.3f;
            break;
        case 1:
            ukagaiSpeed = walkSpeed + 0.4f;
            break;
        default:
            ukagaiSpeed = walkSpeed + 0.1f;
            break;
        }
        setMotionSpeed(this, ukagaiSpeed + 0.5f);
    }
        /* fall through */
    case 1: /* as in em_r1_move_ukagai_l(), but it looks where it goes */
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 10.0f);
        if (motion.moveMotion()) {
            if (--timer < 0)
                setRno01(R0_MOVE, R1_UKAGAI_L);
            if (targetDist > battleDist * 2.0f)
                setRno01(R0_MOVE, R1_MOVE);
        }
        if (emType == EM_TYPE_SHINOBI_2 && GameRnd() < 2)
            setRno01(R0_MOVE, R1_MOVE2);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        em_r1_sub_battle_bk();
        setKyoukouRtn();
        break;
    }
}

/* A DEMON_TYPE_KAMA jumps away backwards, to come back spinning; the others jump at the target. */
void cEm08::em_r1_move_jump_atk_up()
{
    if (demonType != DEMON_TYPE_KAMA) {
        em08_r1_move_jump_atk_up();
        return;
    }
    emBaseFlg2 |= EMBASEFLG2_JUMP;
    switch (rno2) {
    case 0: { /* leaves the ground; nothing can hit it for 20 frames */
        motion.setMotion(motionPtr, MOT_JUMP_UP, NULL, 0, sequencePtr, MOT_JUMP_UP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        VEC jump = {0.0f, 0.0f, -30.0f, 1.0f};
        MTX mat;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, ang[1]);
        capVu0ApplyMatrixXYZ(jump, mat, jump);
        set_moveXZ_jumping_Direct(jumpMove, jump);
        speedY = jumpSpeed;
        gravity = gravityDef;
        setDmCnt(20);
    }
        /* fall through */
    case 1: /* on the way up */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        break;
    case 2: /* at the top */
        motion.setMotion(motionPtr, MOT_JUMP_TOP, NULL, 0, sequencePtr, MOT_JUMP_TOP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        /* fall through */
    case 3:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_JUMP_ATK_DOWN);
        break;
    }
}

/* The end of the jump attack. A demon with scythes (DEMON_TYPE_KAMA) comes back through the air, spinning; the others
   come down as em08_r1_move_jump_atk_down() says. */
void cEm08::em_r1_move_jump_atk_down()
{
    if (demonType != DEMON_TYPE_KAMA) {
        em08_r1_move_jump_atk_down();
        return;
    }
    emBaseFlg2 |= EMBASEFLG2_JUMP | EMBASEFLG2_NO_OBA | EMBASEFLG2_NO_PUSHED;
    switch (rno2) {
    case 0: { /* begins to spin */
        motion.setMotion(motionPtr, MOT_DM_KAITEN_LOOP, NULL, 0, sequencePtr, MOT_DM_KAITEN_LOOP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        VEC jump = {0.0f, 0.0f, 0.0f, 1.0f};
        MTX mat;
        gravity = 0.0f;
        speedY = -0.15f;
        timer = 300;
        jump[2] = 3.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, ang[1]);
        capVu0ApplyMatrixXYZ(jump, mat, jump);
        copyVec(jumpMove, jump);
        setDmCnt(10);
        SndSE.seReq3D(Game.get_pRoom()->stageBankNo, SE_JUMP_ATK_KAITEN, pos, 0, 0, 0, 0);
        ang[1] = Adjust_theta(ang[1] + PI);
        timer1 = 0;
        rno2++;
    }
        /* fall through */
    case 1: { /* comes back through the air, spinning, and hits everybody in its way; after 300 frames it falls */
        if (get_motStopTimer())
            break;
        if (!(emBaseFlg & EMBASEFLG_CLIP))
            kama_spatk_set();
        if (timer1 % 2 == 0)
            effect_sys.emi_set(EFF_JUMP_ATK_KAITEN, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0,
                               0);
        timer1++;
        if (timer == 1)
            gravity = gravityDef;
        if (timer > 0)
            timer--;
        motion.moveMotion();
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

void cEm08::em_r1_move_jump_atk_ground()
{
    if (demonType != DEMON_TYPE_KAMA) {
        em08_r1_move_jump_atk_ground();
    } else {
        dmZmove = 3.0f;
        dmAngY = Adjust_theta(ang[1] + PI);
        setRno01(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI);
        emBaseFlg |= EMBASEFLG_NO_PUSH;
    }
}

void cEm08::em08_r1_move_jump_atk_up()
{
    em_check_WepType_SE();
    em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 1, 0, 0);
    emBaseFlg2 |= EMBASEFLG2_JUMP;
    switch (rno2) {
    case 0: /* leaves the ground */
        motion.setMotion(motionPtr, MOT_JUMP_UP, NULL, 0, sequencePtr, MOT_JUMP_UP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        speedY = jumpSpeed;
        gravity = gravityDef;
        if (nameId != -1) {
            if (GameRnd() % 2 == 0)
                SndSE.seReq3D(voiceBank(), VOICE_NAME_JUMP_ATK, pos, 0, 0, 0, 0);
        } else {
            if (GameRnd() % 5 == 0)
                SndSE.seReq3D(voiceBank(), voiceNo + VOICE_JUMP_ATK, pos, 0, 0, 0, 0);
        }
        /* fall through */
    case 1: /* on the way up */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        break;
    case 2: /* at the top */
        motion.setMotion(motionPtr, MOT_JUMP_TOP, NULL, 0, sequencePtr, MOT_JUMP_TOP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        timer2 = 0;
        /* fall through */
    case 3: /* for five frames; then it attacks */
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (timer2 == 5)
            setRno01(R0_MOVE, R1_JUMP_ATK_DOWN);
        timer2++;
        break;
    }
}

/* The attack of the jump; moveY_jumpD() ends it on the ground. */
void cEm08::em08_r1_move_jump_atk_down()
{
    em_check_WepType_SE();
    em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 1, 0, 0);
    switch (rno2) {
    case 0: /* the attack */
        motion.setMotion(motionPtr, MOT_JUMP_ATK_DOWN, NULL, 0, sequencePtr, MOT_JUMP_ATK_DOWN, 0.0f, 5.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        /* fall through */
    case 1:
        emBaseFlg2 |= EMBASEFLG2_JUMP;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        break;
    case 2: /* falls on until it is on the ground */
        motion.setMotion(motionPtr, MOT_JUMP_ATK_DOWN_LOOP, NULL, 0, sequencePtr, MOT_JUMP_ATK_DOWN_LOOP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        /* fall through */
    case 3:
        emBaseFlg2 |= EMBASEFLG2_JUMP;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        break;
    }
}

void cEm08::em08_r1_move_jump_atk_ground()
{
    em_check_WepType_SE();
    em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 1, 0, 0);
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_JUMP_ATK_GROUND, NULL, 0, sequencePtr, MOT_JUMP_ATK_GROUND, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: /* at the end of the motion it circles around the target */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (GameRnd() & 1)
                setRno01(R0_MOVE, R1_UKAGAI_L);
            else
                setRno01(R0_MOVE, R1_UKAGAI_R);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Jumps aside and then runs at the target. Nothing calls it. */
void cEm08::em_r1_move_side_step_l()
{
    int no = 0;

    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: /* begins to jump */
        motion.setMotion(motionPtr, MOT_SIDE_STEP, NULL, 0, sequencePtr, MOT_SIDE_STEP, 0.0f, 5.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        if (defMotFlg & _Motion::FLAG_MIRROR)
            dmMove[0] = 5.0f;
        else
            dmMove[0] = -5.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = 0.0f;
        dmMove[3] = 1.0f;
        rno2++;
        /* fall through */
    case 1: { /* slides until it is slow enough, with dust or water at its feet */
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        dmMove[0] *= 0.85f;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 2.0f);
        MTX mat;
        VEC slide;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, ang[1]);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        if (!(Game.get_pRoom()->gameNonStopCnt & 3)) {
            f32 (*mat)[4] = getWMat2();
            if (floorFlag & FLOOR_WATER) {
                f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                VEC effPos;
                effPos[0] = mat[3][0];
                effPos[1] = y;
                effPos[2] = mat[3][2];
                effect_sys.emi_set(EFF_COM_FALL_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, no);
            } else if (effect_sys.emLefEffCall(1, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
                effect_sys.emi_set(effect_sys.emLefEffCall(1, floorFlag), mat[3], NULL, NULL, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, no);
            }
        }
        if (fabsf(dmMove[0]) < 0.5f)
            rno2++;
        break;
    }
    case 2: /* starts to stand */
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 40.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        timer = 20;
        rno2++;
        /* fall through */
    case 3: /* turns slowly to the target; after 20 frames it runs at it */
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 0.5f);
        if (timer > 0)
            timer--;
        else
            setRno0123(R0_MOVE, R1_ATK_DASH, 0, 40);
        motion.moveMotion();
        break;
    }
}

void cEm08::kama_spatk_set()
{
    ATK_CK_WORK work;
    VEC atkPos;

    work.power = emExt->spAtkPower;
    work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    work.flag = ATK_CK_WORK::ATK_FLAG_08;
    work.range = 16.0f;
    work.type = ATK_CK_WORK::ATK_TYPE_EM_B;
    work.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    work.se = ATK_CK_WORK::ATK_SE_UMA;
    work.basaraUpTime = 0;
    work.no = 0;
    copyVec(atkPos, getPartsPtr(PARTS_ROOT)->get_oldWMat()[3]);
    Attack_ck(*this, atkPos, atkPos, work);
}

void cEm08::Voice_call_jaku()
{
    if (nameId != -1) {
        if (GameRnd() % 2 == 0)
            SndSE.seReq3D(voiceBank(), GameRnd() % 5 + VOICE_NAME_S_ATK, pos, 0, 0, 0, 0);
    } else {
        if (GameRnd() % 5 == 0)
            SndSE.seReq3D(voiceBank(), voiceNo + VOICE_S_ATK + GameRnd() % 3, pos, 0, 0, 0, 0);
    }
}

void cEm08::Voice_call_kyou()
{
    if (nameId != -1) {
        if (GameRnd() % 2 == 0)
            SndSE.seReq3D(voiceBank(), (GameRnd() & 3) + VOICE_NAME_B_ATK, pos, 0, 0, 0, 0);
    } else {
        if (GameRnd() % 5 == 0)
            SndSE.seReq3D(voiceBank(), voiceNo + VOICE_B_ATK + (GameRnd() & 1), pos, 0, 0, 0, 0);
    }
}

void cEm08::Voice_call_dash_atk()
{
    if (nameId != -1) {
        if (GameRnd() % 2 == 0)
            SndSE.seReq3D(voiceBank(), VOICE_NAME_DASH_ATK, pos, 0, 0, 0, 0);
    } else {
        if (GameRnd() % 5 == 0)
            SndSE.seReq3D(voiceBank(), voiceNo + VOICE_DASH_ATK, pos, 0, 0, 0, 0);
    }
}
