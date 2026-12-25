/* The soldiers with a spear and a large shield, which blocks everything that comes from the front until it breaks. A super
   combo, a critical hit and some attacks and items of the player break it at once. */
#include "cEm16.h"
#include "AtariCtrl.h"
#include "Damage.h"
#include "caplib.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmWep.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cSndSE.h"
#include "sub.h"
#include "sub_draw.h"

enum
{
    SHIELD_LIFE = 10,
    SHIELD_LIFE_CONV = 15, /* with cEmCtrl::EM_TYPE_CONV_HARD */
    /* The effects */
    EFF_SHIELD_GUARD = 0xAE,
    EFF_SHIELD_BREAK = 0xAB,
    EFF_SHIELD_BREAK_ANEGAWA = 0x4F4,
    EFF_SHIELD_BREAK_ODAWARA = 0x4F5,
    EFF_SHIELD_BREAK_YAMAZAKI = 0x4F6,
    /* The motions */
    MOT_SHIELD_GUARD = 0x9C,
    MOT_SHIELD_BREAK = 0x9D,
    /* The sounds of cEmCtrl::seBankNo */
    SE_SHIELD_BREAK = 0x1A
};

void cEm16::Initialize()
{
    switch (emType) {
    case EM_TYPE_SHIELD:
        scale = 1.0f;
        em_base_initialize();
        setRno0123(R0_INIT, 0, 0, 0);
        oba.Oba_init_mat(this, 6.0f, 20.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
        break;
    default:
        cEm06::Initialize();
        break;
    }
}

/* Gives the shield its strength; a soldier who lost it before his model was removed (spType 0) comes back as an EM_TYPE_SPEAR. */
void cEm16::r0_init()
{
    shieldLife = SHIELD_NONE;
    switch (emType) {
    case EM_TYPE_SHIELD:
        EmCtrl.EnemyInit(this, 0);
        em_base_init();
        if (uniqueId & 1)
            setRno01(R0_MOVE, R1_WAIT00);
        else
            setRno01(R0_MOVE, R1_WAIT01);
        if (firstSet == 1)
            spType = 1;
        if (spType == 0)
            emType = EM_TYPE_SPEAR;
        if (wep00Ptr) {
            if (defMotFlg & _Motion::FLAG_MIRROR) {
                wep00Ptr->attachParent(this, PARTS_HAND_L);
                wep00Ptr->pos[1] = -0.5f;
                wep00Ptr->ang[0] = PI;
                wep00Ptr->defMotFlg |= _Motion::FLAG_MIRROR;
            } else {
                wep00Ptr->attachParent(this, PARTS_HAND_R);
            }
            wep00Ptr->setOyaPtr(this);
        }
        if (emType == EM_TYPE_SHIELD) {
            if (wep01Ptr) {
                if (defMotFlg & _Motion::FLAG_MIRROR) {
                    wep01Ptr->attachParent(this, PARTS_HAND_R);
                    wep01Ptr->defMotFlg |= _Motion::FLAG_MIRROR;
                } else {
                    wep01Ptr->attachParent(this, PARTS_HAND_L);
                }
                ((cEmWep *)wep01Ptr)->setOyaPtr(this);
            }
            em_base_wep_init();
            if (EmCtrl.emTypeConv == cEmCtrl::EM_TYPE_CONV_HARD)
                shieldLife = SHIELD_LIFE_CONV;
            else
                shieldLife = SHIELD_LIFE;
            oba.flag |= cOba::OBA_HEAVY;
        }
        break;
    default:
        cEm06::r0_init();
        break;
    }
}

void cEm16::r0_move()
{
    em_kage_set();
    switch (emType) {
    case EM_TYPE_SHIELD:
        Shield_On();
        break;
    default:
        cEm06::r0_move();
        break;
    }
}

/* The movement of a soldier who still has his shield, by rno1. */
void cEm16::Shield_On()
{
    switch (rno1) {
    default:
        setRno01(R0_MOVE, R1_WAIT00);
        em16_r1_move_wait00();
        break;
    case R1_MOVE:
        em16_r1_move_move();
        break;
    case R1_MOVE2:
        em16_r1_move_tate_hakai();
        break;
    case R1_UKAGAI_L:
        em16_r1_move_ukagai_l();
        break;
    case R1_UKAGAI_R:
        em16_r1_move_ukagai_r();
        break;
    case R1_B_ATK01:
    case R1_B_ATK02:
    case R1_B_ATK03:
    case R1_B_ATK04:
    case R1_S_ATK01:
    case R1_S_ATK02:
    case R1_S_ATK03:
    case R1_S_ATK04:
        em16_r1_move_b_atk();
        em_atk_set(EM_ATK_TYPE_B, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SPEAR, 1, 0, 0);
        break;
    case R1_WAIT00:
    case R1_WAIT01:
    case R1_ATK_DASH:
        em16_r1_move_wait00();
        break;
    case R1_GUARD:
        em16_r1_move_guard();
        break;
    }
}

/* Stands behind the shield, turns to its route and decides whether it goes to the target,
   circles around it, attacks or waits on. */
void cEm16::em16_r1_move_wait00()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        act_flag = 0;
        rno2++;
        /* fall through */
    case 1: { /* turns to its route; near the target it attacks or circles around it, at random, otherwise it walks there */
        emBaseFlg2 |= EMBASEFLG2_NO_POS_Y;
        if (get_motStopTimer())
            break;
        int end = motion.moveMotion();
        if (!(emBaseFlg & EMBASEFLG_STAY) && !(emBaseFlg & EMBASEFLG_EVENT_ROOT) && targetOn) {
            ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 10.0f);
            if (emBaseFlg & EMBASEFLG_GENE) {
                setRno01(R0_MOVE, R1_MOVE);
            } else if (end) {
                if (targetDist < battleDist) {
                    VEC camAng; /* not used, nor is the angle of dir */
                    VEC dir;
                    copyVec(camAng, CamWork.get_ang());
                    copyVec(dir, CamWork.get_pos());
                    capVu0SubVectorXYZ(dir, pos, dir);
                    atan2f(dir[0], dir[2]);
                    u32 rnd = GameRnd();
                    if (rnd < 0x40) {
                        if (rnd & 1)
                            setRno01(R0_MOVE, R1_UKAGAI_R);
                        else
                            setRno01(R0_MOVE, R1_UKAGAI_L);
                    }
                    if ((int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate)
                        setRno01(R0_MOVE, R1_B_ATK01);
                } else if (targetDist < searchDist) {
                    if (!groupManager || ((cEmBase *)groupManager)->get_act_flag() == 1) {
                        setRno01(R0_MOVE, R1_MOVE);
                        act_flag = 1;
                    }
                }
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
    if ((emBaseFlg & EMBASEFLG_BUKA_ATK) && nameId == -1 && isBukaAtkReady(EmCtrl)) {
        emBaseFlg &= ~EMBASEFLG_BUKA_ATK;
        if ((emBaseFlg & EMBASEFLG_TARGET_PL) && targetDist < battleDist * 1.5f) {
            setDmCnt(20);
            setRno0123(R0_MOVE, R1_B_ATK01, 0, 0);
        }
    }
}

void cEm16::em16_r1_move_wait01()
{
}

/* A hit on the shield pushes it back. */
void cEm16::em16_r1_move_guard()
{
    switch (rno2) {
    case 0: /* blocks the hit */
        motion.setMotion(motionPtr, MOT_SHIELD_GUARD, NULL, 0, sequencePtr, MOT_SHIELD_GUARD, 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        if (wep01Ptr) {
            effect_sys.emi_set(EFF_SHIELD_GUARD, NULL, NULL, partsMat(wep01Ptr->getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            EmCtrl.call_Attack_SE(pos, (eEmId)wep01Ptr->getId());
        }
        guardSpeed = 3.0f;
        rno2++;
        /* fall through */
    case 1: { /* slides back, slower and slower, until the motion ends */
        if (get_motStopTimer())
            break;
        MTX mat;
        VEC back = {0.0f, 0.0f, 0.0f, 1.0f};
        back[2] = -guardSpeed;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, ang[1]);
        capVu0ApplyMatrixXYZ(back, mat, back);
        capVu0AddVectorXYZ(pos, pos, back);
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_WAIT00);
        if (guardSpeed > 0.0f)
            guardSpeed -= 0.5f;
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

void cEm16::em16_r1_move_move()
{
    emBaseFlg2 |= EMBASEFLG2_MOVE;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 15.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: { /* walks, faster with EMBASEFLG_GENE while the target is far away; stands still near the target */
        if ((emBaseFlg & EMBASEFLG_GENE) && targetDist > searchDist)
            setMotionSpeed(this, 1.5f);
        else
            setMotionSpeed(this, 1.0f);
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 6.0f);
        motion.moveMotion();
        if (targetDist < battleDist) {
            if (emBaseFlg & EMBASEFLG_STAY)
                setRno01(R0_MOVE, R1_WAIT00);
            else
                setRno01(R0_MOVE, R1_WAIT00);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
    if ((emBaseFlg & EMBASEFLG_BUKA_ATK) && nameId == -1 && isBukaAtkReady(EmCtrl)) {
        emBaseFlg &= ~EMBASEFLG_BUKA_ATK;
        if ((emBaseFlg & EMBASEFLG_TARGET_PL) && targetDist < battleDist * 1.5f) {
            setDmCnt(20);
            setRno0123(R0_MOVE, R1_B_ATK01, 0, 0);
        }
    }
}

void cEm16::em16_r1_move_ukagai_l()
{
    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: /* begins, for three to six rounds of the motion */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 15.0f,
                         defMotFlg | MOT_FLG_DEFAULT | _Motion::FLAG_REVERSE);
        rno2++;
        timer = (GameRnd() & 3) + 2;
        /* fall through */
    case 1: { /* looks at the target and may attack after each round; then it goes the other way round, or stands */
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 5.0f);
        if (motion.moveMotion()) {
            if (--timer < 0) {
                if (GameRnd() < 0x40)
                    setRno01(R0_MOVE, R1_UKAGAI_R);
                else
                    setRno01(R0_MOVE, R1_WAIT00);
            }
            if ((int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate)
                setRno01(R0_MOVE, R1_B_ATK01);
            if (targetDist > battleDist * 2.0f)
                setRno01(R0_MOVE, R1_MOVE);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
    if ((emBaseFlg & EMBASEFLG_BUKA_ATK) && nameId == -1 && isBukaAtkReady(EmCtrl)) {
        emBaseFlg &= ~EMBASEFLG_BUKA_ATK;
        if ((emBaseFlg & EMBASEFLG_TARGET_PL) && targetDist < battleDist * 1.5f) {
            setDmCnt(20);
            setRno0123(R0_MOVE, R1_B_ATK01, 0, 0);
        }
    }
}

void cEm16::em16_r1_move_ukagai_r()
{
    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: /* begins, for three to six rounds of the motion */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_r(), NULL, 0, sequencePtr, mot_no_ret_ukagai_r(), 0.0f, 15.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        timer = (GameRnd() & 3) + 2;
        /* fall through */
    case 1: { /* as in em16_r1_move_ukagai_l(), but it looks where it goes */
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 10.0f);
        if (motion.moveMotion()) {
            if (--timer < 0) {
                if (GameRnd() < 0x40)
                    setRno01(R0_MOVE, R1_UKAGAI_L);
                else
                    setRno01(R0_MOVE, R1_WAIT00);
            }
            if ((int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate)
                setRno01(R0_MOVE, R1_B_ATK01);
            if (targetDist > battleDist * 1.5f)
                setRno0123(R0_MOVE, R1_MOVE, 0, 0);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

void cEm16::em16_r1_move_b_atk()
{
    emBaseFlg2 |= EMBASEFLG2_ATK_STEP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_b_atk_1(), NULL, 0, sequencePtr, mot_no_ret_b_atk_1(), 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: {
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* The shield breaks: from now on it is an ordinary soldier with a spear. */
void cEm16::em16_r1_move_tate_hakai()
{
    switch (rno2) {
    case 0: {
        motion.setMotion(motionPtr, MOT_SHIELD_BREAK, NULL, 0, sequencePtr, MOT_SHIELD_BREAK, 0.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        f32 (*mat)[4] = getPartsPtr(PARTS_HAND_L)->getWMat2();
        u32 eff;
        switch (Game.get_roomNo()) {
        case STAGE_ODAWARA:
            eff = EFF_SHIELD_BREAK_ODAWARA;
            break;
        case STAGE_ANEGAWA:
            eff = EFF_SHIELD_BREAK_ANEGAWA;
            break;
        case STAGE_YAMAZAKI:
            eff = EFF_SHIELD_BREAK_YAMAZAKI;
            break;
        default:
            eff = EFF_SHIELD_BREAK;
            break;
        }
        effect_sys.emi_set(eff, mat[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        spType = 0;
        emType = EM_TYPE_SPEAR;
        SndSE.seReq3D(voiceBank(), SE_SHIELD_BREAK, pos, 0, 0, 0, 0);
        rno2++;
    }
        /* fall through */
    case 1: {
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* The shield stops hits from the front until its strength is used up; some attacks break it at once. Returns 1 if the hit
   was stopped. */
int cEm16::Guard_ck()
{
    if (shieldLife >= 0) {
        if (Dest_ck(pos, ang[1], dm.pos, PI / 2.0f)) {
            if (PlCtrl.ckPlEquipBit(PL_EQUIP_SHIELD_BREAK) == 1 || dm.atk.type == cPl::CPL_ATK_TYPE_SP
                || (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL)) {
                shieldLife = SHIELD_NONE;
            } else if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK) {
                shieldLife = SHIELD_NONE;
            } else {
                switch (dm.atk.powerType) {
                case ATK_CK_WORK::POWER_LIGHT:
                    shieldLife -= 3;
                    break;
                case ATK_CK_WORK::POWER_NORMAL:
                    shieldLife -= 4;
                    break;
                case ATK_CK_WORK::POWER_HEAVY:
                    shieldLife -= 6;
                    break;
                }
            }
            if (shieldLife >= 0) {
                setDmCnt(5);
                setRno0123(R0_MOVE, R1_GUARD, 0, 0);
            } else {
                setRno01(R0_MOVE, R1_MOVE2);
                oba.flag &= ~cOba::OBA_HEAVY;
            }
            return 1;
        }
        return 0;
    }
    return guard_move();
}
