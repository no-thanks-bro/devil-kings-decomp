/* The large soldier who throws rocks. No enemy is a cEm18: cEm20 has a copy of this code for EM_TYPE_IWA. */
#include "cEm18.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmWep.h"
#include "cTobiCtrl.h"
#include "main.h"
#include "sub.h"
#include "sub_draw.h"

enum
{
    MOT_ATK_WAIT = 0xA8, /* picks up the next rock */
    WEP_EFF_WAIT = 3
};

/* The events in the sequence of a motion, in addition to those of all enemies. */
enum
{
    SEQ_ATK_EFF_18 = 0x1000000,
    SEQ_WEP_EFF_ON = 0x2000000,
    SEQ_WEP_EFF_OFF = 0x4000000
};

void cEm18::Initialize()
{
    scale = 1.0f;
    em_base_initialize();
    setRno0123(R0_INIT, 0, 0, 0);
    oba.Oba_init_mat(this, 4.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
}

void cEm18::r0_init()
{
    EmCtrl.EnemyInit(this, 0);
    em_base_init();
    if (wep00Ptr) {
        wep00Ptr->attachParent(this, PARTS_HAND_R);
        wep00Ptr->setOyaPtr(this);
    }
    setRno01(R0_MOVE, R1_WAIT00);
    em_base_wep_init();
    wepEffWait = 0;
    oba.flag |= cOba::OBA_HEAVY;
    emBaseFlg |= EMBASEFLG_GAMAN;
}

void cEm18::r0_move()
{
    em_kage_set();
    switch (rno1) {
    default:
        setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        /* fall through */
    case R1_WAIT00:
        Em18_r1_move_wait();
        break;
    case R1_MOVE:
        Em18_r1_move_move();
        break;
    case R1_ATK:
        Em18_r1_move_atk();
        break;
    case R1_ATK_WAIT:
        Em18_r1_move_atk_wait();
        break;
    }
}

/* Waits, and throws its rock when the target is near enough; if the target is not in front of it, it turns first. */
void cEm18::Em18_r1_move_wait()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f,
                         _Motion::FLAG_ROOT_MOVE);
        timer3 = 10;
        rno2++;
        /* fall through */
    case 1: /* stands for ten frames, then looks for the target */
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (timer3 == 0) {
            if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT) && target
                && capVu0LengthABnotY(pos, target->pos) < battleDist
                && (int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate) {
                if (tobiNo != -1)
                    TobiCtrl.Tobi_Cancel(tobiNo);
                tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_IWA, this, PARTS_HAND_R);
                if (tobiNo != -1)
                    setRno0123(R0_MOVE, R1_ATK, 0, 0);
                else
                    rno2++;
            }
            if (!Dest_ck(pos, ang[1], targetPos, PI / 180.0f * 15.0f))
                setRno01(R0_MOVE, R1_MOVE);
        } else {
            timer3--;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* no projectile was free: tries again every frame */
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (tobiNo != -1)
            TobiCtrl.Tobi_Cancel(tobiNo);
        tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_IWA, this, PARTS_HAND_R);
        if (tobiNo != -1)
            setRno0123(R0_MOVE, R1_ATK, 0, 0);
        if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT)
            && !Dest_ck(pos, ang[1], targetPos, PI / 180.0f * 15.0f))
            setRno01(R0_MOVE, R1_MOVE);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Turns to the target. */
void cEm18::Em18_r1_move_move()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 60.0f,
                         MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1:
        if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT))
            ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 2.0f);
        if (motion.moveMotion() && Dest_ck(pos, ang[1], targetPos, PI / 180.0f * 10.0f))
            setRno01(R0_MOVE, R1_WAIT00);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Throws the rock: the motion triggers em_Tobi_Shot(). */
void cEm18::Em18_r1_move_atk()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_b_atk_1(), NULL, 0, sequencePtr, mot_no_ret_b_atk_1(), 0.0f, 30.0f,
                         _Motion::FLAG_ROOT_MOVE);
        setMotionSpeed(this, 1.5f);
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_ATK_WAIT);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Picks up the next rock. */
void cEm18::Em18_r1_move_atk_wait()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_ATK_WAIT, NULL, 0, sequencePtr, MOT_ATK_WAIT, 0.0f, 60.0f,
                         _Motion::FLAG_ROOT_MOVE);
        setMotionSpeed(this, 1.5f);
        if (wep00Ptr)
            wep00Ptr->Show();
        rno2++;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (wepEffWait == 0) {
            if (wepEff) {
                if (wep00Ptr)
                    effect_sys.emi_set(EFF_COM_IWA_DUST, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                wepEffWait = WEP_EFF_WAIT;
            }
        } else {
            wepEffWait--;
        }
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_WAIT00);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEm18::check_Seq_Original(u32 seqFlag, u32 group)
{
    if (seqFlag & SEQ_ATK_EFF_18)
        effect_sys.emi_set(EFF_COM_IWA_THROW, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    if (seqFlag & SEQ_WEP_EFF_ON)
        wepEff = 1;
    if (seqFlag & SEQ_WEP_EFF_OFF)
        wepEff = 0;
}

void cEm18::em_Tobi_Shot()
{
    TOBI_ATTACK_DATA data;

    if (wep00Ptr) {
        wep00Ptr->Hide();
        copyMtx(data.mat, wep00Ptr->getPartsPtr(PARTS_ROOT)->getWMat2());
    } else {
        copyMtx(data.mat, getPartsPtr(PARTS_ROOT)->getWMat2());
    }
    data.atk.range = 0.01f;
    data.atk.power = atkPower + atkPowerAdd;
    data.atk.no = 1;
    data.atk.type = ATK_CK_WORK::ATK_TYPE_TAMA;
    data.atk.basaraUpTime = 0;
    data.atk.flag = ATK_CK_WORK::ATK_FLAG_NO_ENEMY | ATK_CK_WORK::ATK_FLAG_08;
    data.atk.kind = ATK_CK_WORK::ATK_KIND_NOKE;
    data.atk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    data.atk.se = em_check_WepType_SE();
    TobiCtrl.Tobi_Control(tobiNo, data.mat);
    VEC to = {0.0f, 10.0f, 0.0f, 1.0f};
    capVu0AddVectorXYZ(to, targetPos, to);
    TobiCtrl.Tobi_Shot(tobiNo, data, &to);
    tobiNo = -1;
}
