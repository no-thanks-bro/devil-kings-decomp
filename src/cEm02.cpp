/* The archers and the soldiers with a gun. They shoot from a distance, run away when the target comes near, and some of them
   guard a position. An EM_TYPE_YUMI_RENSYA shoots four to six arrows in a row; the arrows of some archers burn. */
#include "cEm02.h"
#include "caplib.h"
#include "cEmCtrl.h"
#include "cEmWep.h"
#include "cGame.h"
#include "cTobiCtrl.h"
#include "sub_draw.h"

enum /* rno2 of em02_r1_move_atk_wait() */
{
    RNO2_NO_TAMA = 0x80 /* all projectiles are in use: it waits */
};

void cEm02::Initialize()
{
    switch (emType) {
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
    case EM_TYPE_TEPPOU:
        scale = 1.0f;
        em_base_initialize();
        setRno01(R0_INIT, 0);
        oba.Oba_init_mat(this, 4.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
        break;
    default:
        cEm16::Initialize();
        break;
    }
}

void cEm02::r0_init()
{
    int special;

    switch (emType) {
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
    case EM_TYPE_TEPPOU:
        EmCtrl.EnemyInit(this, 0);
        em_base_init();
        if (wep00Ptr) {
            wep00Ptr->attachParent(this, PARTS_HAND_L);
            wep00Ptr->setOyaPtr(this);
        }
        em_base_wep_init();
        em02Flag = 0;
        special = variant & VARIANT_SPECIAL;
        if (special == 1) {
            if (getEmType() == EM_TYPE_TEPPOU)
                em02Flag = EM02_FLAG_SUWARI;
            else if (getEmType() == EM_TYPE_YUMI || getEmType() == EM_TYPE_YUMI_RENSYA)
                em02Flag = EM02_FLAG_FIRE;
        }
        if (firstSet == 1)
            spType = 1;
        if (spType == 1 && (u32)variant >> VARIANT_FIX_SHIFT == VARIANT_FIX)
            em02Flag |= EM02_FLAG_FIX;
        if ((u32)variant >> VARIANT_FIX_SHIFT == VARIANT_FIX_ALWAYS)
            em02Flag |= EM02_FLAG_FIX | EM02_FLAG_NO_NIGE;
        shotNum = 0;
        setRno01(R0_MOVE, R1_WAIT00);
        PartsWorldCalc();
        break;
    default:
        cEm16::r0_init();
        break;
    }
}

/* For archers and gunners some states mean something else than in cEmBase: R1_WAIT01, R1_MOVE and R1_ATK_DASH = wait for
   a chance to shoot, R1_UKAGAI_L = runs away, R1_UKAGAI_R = goes to the target, R1_MOVE2 = goes back to the position that
   it guards. */
void cEm02::r0_move()
{
    switch (emType) {
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
    case EM_TYPE_TEPPOU:
        em_kage_set();
        switch (rno1) {
        default:
            setRno01(R0_MOVE, R1_WAIT00);
            /* fall through */
        case R1_WAIT00:
            em02_r1_move_wait();
            break;
        case R1_WAIT01:
        case R1_MOVE:
        case R1_ATK_DASH:
            em02_r1_move_atk_wait();
            break;
        case R1_MOVE2:
            em02_r1_move_go_home();
            break;
        case R1_UKAGAI_L:
            em02_r1_move_move();
            break;
        case R1_UKAGAI_R:
            em02_r1_move_target();
            break;
        case R1_B_ATK01:
        case R1_B_ATK02:
        case R1_B_ATK03:
        case R1_B_ATK04:
        case R1_S_ATK01:
        case R1_S_ATK02:
        case R1_S_ATK03:
        case R1_S_ATK04:
            em02_r1_move_atk();
            break;
        case R1_NIGE:
            em_r1_move_nige();
            break;
        }
        break;
    default:
        cEm16::r0_move();
        break;
    }
}

/* Puts its arrow or bullet away and stands until the target is near enough, or goes back to the position that it guards. */
void cEm02::em02_r1_move_wait()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f, MOT_FLG_DEFAULT);
        if (tobiNo != -1) {
            TobiCtrl.Tobi_Cancel(tobiNo);
            tobiNo = -1;
        }
        rno2++;
        /* fall through */
    case 1: /* aims if the target is near enough (with EM02_FLAG_FIX always), or returns to the position that it guards */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT)) {
                if (targetDist < battleDist)
                    setRno01(R0_MOVE, R1_WAIT01);
                else if (emBaseFlg & EMBASEFLG_GENE)
                    setRno01(R0_MOVE, R1_UKAGAI_R);
            } else if (targetDist >= 10.0f) {
                setRno01(R0_MOVE, R1_MOVE2);
            }
        }
        if (em02Flag & EM02_FLAG_FIX)
            setRno01(R0_MOVE, R1_WAIT01);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        setKyoukouRtn();
        break;
    }
}

/* Holds its arrow or bullet and waits for a chance to shoot. */
void cEm02::em02_r1_move_atk_wait()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* takes a projectile */
        if (tobiNo == -1) {
            switch (emType) {
            case EM_TYPE_YUMI:
            case EM_TYPE_YUMI_RENSYA:
                if (em02Flag & EM02_FLAG_FIRE)
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_YUMI_FIRE, this, PARTS_HAND_R);
                else
                    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_YUMI, this, PARTS_HAND_R);
                break;
            case EM_TYPE_TEPPOU:
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_TEPPOU, this, PARTS_HAND_R);
                break;
            }
            if (tobiNo == -1) {
                motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f, MOT_FLG_DEFAULT);
                motion.moveMotion();
                rno2 = RNO2_NO_TAMA;
                break;
            }
        }
        motion.setMotion(motionPtr, mot_no_ret_atk_end(), NULL, 0, sequencePtr, mot_no_ret_atk_end(), 0.0f, 60.0f, MOT_FLG_DEFAULT);
        if (emType == EM_TYPE_YUMI_RENSYA)
            setMotionSpeed(this, 4.0f);
        rno2++;
        /* fall through */
    case 1: /* turns to the target until the motion ends */
        if (get_motStopTimer())
            break;
        if (!(em02Flag & EM02_FLAG_FIX))
            ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 5.0f);
        if (motion.moveMotion())
            rno2++;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* begins to aim */
        u8 no;
        if (em02Flag & EM02_FLAG_SUWARI) {
            no = mot_no_ret_suwari_atk_wait();
            timer2 = 60;
        } else {
            no = mot_no_ret_atk_wait();
            if (emType == EM_TYPE_YUMI_RENSYA)
                timer2 = 20;
            else
                timer2 = 0;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 60.0f, MOT_FLG_DEFAULT);
        if (emType == EM_TYPE_YUMI_RENSYA)
            setMotionSpeed(this, 4.0f);
        field_0x838 = 0;
        rno2++;
        /* fall through */
    case 3: /* aims, some types for a minimum time; then shoots at random, flees from a near target or gives up a far one */
        if (get_motStopTimer())
            break;
        if (!(em02Flag & EM02_FLAG_FIX) && ((emBaseFlg & EMBASEFLG_STAY) || (emBaseFlg & EMBASEFLG_EVENT_ROOT))) {
            if (targetDist >= 10.0f)
                setRno01(R0_MOVE, R1_MOVE2);
            else
                setRno01(R0_MOVE, R1_WAIT00);
        }
        motion.moveMotion();
        if (timer2 == 0) {
            u8 rate = 255;
            if (!(emBaseFlg & EMBASEFLG_BUKA_ATK))
                rate = emExt->atkFreq + EmCtrl.attackRate;
            if (GameRnd() % 10 < rate || shotNum) {
                if (emType == EM_TYPE_YUMI_RENSYA) {
                    if (shotNum)
                        shotNum--;
                    else
                        shotNum = GameRnd() % 3 + 3;
                }
                setRno01(R0_MOVE, R1_B_ATK01);
            }
            if (!(em02Flag & EM02_FLAG_FIX) && targetDist > searchDist) {
                if (tobiNo != -1) {
                    TobiCtrl.Tobi_Cancel(tobiNo);
                    tobiNo = -1;
                }
                setRno01(R0_MOVE, R1_WAIT00);
            }
            if (!(emBaseFlg & EMBASEFLG_BUKA_ATK) && !(em02Flag & EM02_FLAG_NO_NIGE) &&
                !(emBaseFlg & EMBASEFLG_STAY) && targetDist < emExt->fleeDist && shotNum == 0) {
                if (tobiNo != -1) {
                    TobiCtrl.Tobi_Cancel(tobiNo);
                    tobiNo = -1;
                }
                setRno01(R0_MOVE, R1_UKAGAI_L);
                if (em02Flag & EM02_FLAG_FIX) {
                    spType = 0;
                    em02Flag &= ~EM02_FLAG_FIX;
                }
            }
        } else {
            timer2--;
        }
        if (!(em02Flag & EM02_FLAG_FIX))
            ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 5.0f);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case RNO2_NO_TAMA: /* until the motion ends; then tries again */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2 = 0;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Runs away from the target. */
void cEm02::em02_r1_move_move()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        timer = 0;
        timer1 = 0;
        rno2++;
        nigeAng = Muki_plus_y(pos, targetPos, ang[1], PI);
        nigeAng = Adjust_theta(nigeAng + PI);
        /* fall through */
    case 1: /* runs for three rounds of the motion, away from walls */
        if (get_motStopTimer())
            break;
        ang[1] = Rot_theta_AB(nigeAng, ang[1], PI / 6.0f);
        if (motion.moveMotion()) {
            timer++;
            if (timer >= 3)
                setRno01(R0_MOVE, R1_WAIT01);
        }
        timer1++;
        if (timer1 % 10 == 0) {
            MTX rot;
            VEC to = {0.0f, 0.0f, 0.0f, 1.0f};
            f32 wallAng;

            to[2] = 20.0f;
            sceVu0UnitMatrix(rot);
            sceVu0RotMatrixY(rot, rot, ang[1]);
            sceVu0ApplyMatrix(to, rot[0], to);
            capVu0AddVectorXYZ(to, pos, to);
            if (atari_Check(pos, to, wallAng))
                nigeAng = wallAng;
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Shoots: the motion triggers em_Tobi_Shot(). */
void cEm02::em02_r1_move_atk()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        u8 no;
        if (em02Flag & EM02_FLAG_SUWARI)
            no = mot_no_ret_b_atk_3();
        else
            no = mot_no_ret_b_atk_1();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 30.0f, MOT_FLG_DEFAULT);
        if (emType == EM_TYPE_YUMI_RENSYA)
            setMotionSpeed(this, 4.0f);
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_WAIT01);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Goes to the target. */
void cEm02::em02_r1_move_target()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
        if ((emBaseFlg & EMBASEFLG_GENE) && targetDist > searchDist)
            setMotionSpeed(this, 3.0f);
        else
            setMotionSpeed(this, 1.0f);
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 6.0f);
        motion.moveMotion();
        if (battleDist > targetDist)
            setRno01(R0_MOVE, R1_WAIT00);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Returns to the position that it guards. */
void cEm02::em02_r1_move_go_home()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f, MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 6.0f);
        motion.moveMotion();
        if (!(emBaseFlg & EMBASEFLG_STAY) || targetDist < 10.0f)
            setRno01(R0_MOVE, R1_WAIT00);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Shoots its projectile at the target; with EM02_FLAG_FIX an archer shoots straight ahead. */
void cEm02::em_Tobi_Shot()
{
    TOBI_ATTACK_DATA data;

    switch (emType) {
    case EM_TYPE_YUMI:
        copyMtx(data.mat, getPartsPtr(PARTS_HAND_R)->getWMat2());
        break;
    case EM_TYPE_YUMI_RENSYA:
        copyMtx(data.mat, getPartsPtr(PARTS_HAND_R)->getWMat2());
        break;
    case EM_TYPE_TEPPOU:
        if (wep00Ptr == NULL) {
            copyMtx(data.mat, getPartsPtr(PARTS_HAND_R)->getWMat2());
        } else {
            copyMtx(data.mat, wep00Ptr->getPartsPtr(PARTS_ROOT)->getWMat2());
        }
        break;
    }
    data.atk.range = 0.01f;
    data.atk.power = atkPower + atkPowerAdd;
    data.atk.type = ATK_CK_WORK::ATK_TYPE_TAMA;
    data.atk.basaraUpTime = 0;
    data.atk.no = 1;
    data.atk.kind = ATK_CK_WORK::ATK_KIND_NOKE;
    if (em02Flag & EM02_FLAG_FIRE) {
        if (Game.get_roomNo() == STAGE_HONNOUJI_B) /* in this stage the burning arrows have the dark element */
            data.atk.attr = ATK_CK_WORK::ATK_ATTR_DARK;
        else
            data.atk.attr = ATK_CK_WORK::ATK_ATTR_FIRE;
    } else {
        data.atk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    }
    data.atk.se = em_check_WepType_SE();
    if (emflg & EMFLG_FRIEND)
        data.atk.flag = ATK_CK_WORK::ATK_FLAG_PASS_PL | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND | ATK_CK_WORK::ATK_FLAG_08;
    else
        data.atk.flag = ATK_CK_WORK::ATK_FLAG_PASS_ENEMY | ATK_CK_WORK::ATK_FLAG_08;
    if (em02Flag & EM02_FLAG_FIX) {
        if (getEmType() == EM_TYPE_YUMI || getEmType() == EM_TYPE_YUMI_RENSYA) {
            VEC to;
            MTX rot;

            to[0] = 0.0f;
            to[1] = 10.0f;
            to[2] = 205.0f;
            to[3] = 1.0f;
            sceVu0UnitMatrix(rot);
            sceVu0RotMatrixY(rot, rot, ang[1]);
            sceVu0ApplyMatrix(to, rot[0], to);
            capVu0AddVectorXYZ(to, getWMat2()[3], to);
            TobiCtrl.Tobi_Shot(tobiNo, data, &to);
        } else {
            TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
        }
    } else {
        VEC to;

        to[0] = 0.0f;
        to[1] = 10.0f;
        to[2] = 0.0f;
        to[3] = 1.0f;
        capVu0AddVectorXYZ(to, targetPos, to);
        TobiCtrl.Tobi_Shot(tobiNo, data, &to);
    }
    tobiNo = -1;
}
