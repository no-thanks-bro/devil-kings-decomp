/* The ninjas. They attack with four quick cuts or with a jump, guard, and can vanish in smoke; an EM_TYPE_SHINOBI_2 can
   leave a wooden log in its place. Some fly with a kite or with wings and throw projectiles at points in front of them, until a
   hit by the player brings them down or their time in the air is over. */
#include "cEm06.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmWep013.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "main.h"
#include "sub.h"
#include "sub_draw.h"

enum
{
    /* The effects */
    EFF_NIGE = 0x26, /* flies away and leaves the battle */
    EFF_KAWARIMI = 0x1A4,
    EFF_SP_MOVE_LOOP = 0x480,
    EFF_SP_MOVE_START = 0x4B4,
    EFF_SP_MOVE_END = 0x4E7,
    /* The motions */
    MOT_JUMP_ATK_DOWN = 0x5F,
    MOT_JUMP_ATK_DOWN_LOOP = 0x60,
    MOT_JUMP_ATK_GROUND = 0x61,
    MOT_FLY_WING = 0xBD,
    /* The sounds of cEmCtrl::dmSeBankNo */
    SE_FLY_START = 0x17,
    SE_SP_MOVE = 0x18,
    SE_FLY_SHOT = 0xDD,
    SE_WARP = 0xDE,
    SE_KAWARIMI = 0xDF
};

VEC Em06_TargetPos[3] = {
    {5.0f, 0.0f, 3.0f, 1.0f},
    {0.0f, 0.0f, 8.0f, 1.0f},
    {-5.0f, 0.0f, 3.0f, 1.0f}
};

void cEm06::Initialize()
{
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        scale = 1.0f;
        em_base_initialize();
        setRno0123(R0_INIT, 0, 0, 0);
        oba.Oba_init_mat(this, 4.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 0.0f, 0);
        break;
    default:
        cEm08::Initialize();
        break;
    }
}

/* Chooses the kind of ninja (SHINOBI_TYPE) from variant and spType. One with wings first waits on the ground
   (R1_SP_WAIT), one with a kite starts high in the air. */
void cEm06::r0_init()
{
    shinobi_type = SHINOBI_TYPE_NORMAL;
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2: {
        EmCtrl.EnemyInit(this, 0);
        int side = cEmGroupInfo::SIDE_ENEMY;
        if (emflg & EMFLG_ENEMY)
            side = cEmGroupInfo::SIDE_ENEMY;
        else if (emflg & EMFLG_FRIEND)
            side = cEmGroupInfo::SIDE_FRIEND;
        if (EmCtrl.ck_DemonArmy(side) == 1)
            demonType = DEMON_TYPE_WING;
        if (firstSet == 1) {
            if (demonType == DEMON_TYPE_WING)
                spType = 2;
            else
                spType = 1;
        }
        if (spType != 0 && variant == VARIANT_FLY) {
            shinobi_type = SHINOBI_TYPE_FLY;
            emBaseFlg |= EMBASEFLG_NO_FALL;
        } else if (variant == VARIANT_NO_HIDE) {
            shinobi_type = SHINOBI_TYPE_NO_HIDE;
            emBaseFlg &= ~EMBASEFLG_NO_FALL;
        } else {
            shinobi_type = SHINOBI_TYPE_NORMAL;
            emBaseFlg &= ~EMBASEFLG_NO_FALL;
        }
        em_base_init();
        if (wep00Ptr) {
            if (defMotFlg & _Motion::FLAG_MIRROR) {
                wep00Ptr->attachParent(this, PARTS_HAND_L);
                wep00Ptr->pos[0] = 1.0f;
                wep00Ptr->pos[1] = -0.5f;
                wep00Ptr->ang[0] = PI;
                wep00Ptr->defMotFlg |= _Motion::FLAG_MIRROR;
            } else {
                wep00Ptr->attachParent(this, PARTS_HAND_R);
            }
            wep00Ptr->setOyaPtr(this);
        }
        if (wep01Ptr) {
            if (shinobi_type == SHINOBI_TYPE_FLY) {
                if (demonType == DEMON_TYPE_WING)
                    wep01Ptr->attachParent(this, PARTS_BODY);
                else
                    wep01Ptr->attachParent(this, PARTS_ROOT);
                ((cEmWep *)wep01Ptr)->setOyaPtr(this);
            }
        }
        if (uniqueId & 1)
            setRno01(R0_MOVE, R1_WAIT00);
        else
            setRno01(R0_MOVE, R1_WAIT01);
        if (shinobi_type == SHINOBI_TYPE_FLY) {
            if (demonType == DEMON_TYPE_WING && spType == 2) {
                emflg |= EMFLG_NO_HIT;
                emBaseFlg &= ~EMBASEFLG_NO_FALL;
                setRno01(R0_MOVE, R1_SP_WAIT);
                if (wep01Ptr)
                    wep01Ptr->Hide();
            } else {
                landState = LAND_NONE;
                pos[1] += 50.0f;
                landTimer = GameRnd() * 2 + 800;
            }
        } else {
            if (wep01Ptr)
                wep01Ptr->Hide();
        }
        warpNum = 0;
        kageOn = 1;
        shotTargetNo = 0;
        PartsInit();
        em_base_wep_init();
        break;
    }
    default:
        cEm08::r0_init();
        break;
    }
}

void cEm06::sub_main()
{
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        if (landState == LAND_COUNT) {
            if (landTimer == 0)
                landState = LAND_START;
            else
                landTimer--;
        }
        if (get_shinobi_type() == SHINOBI_TYPE_NORMAL && (get_em2_flag() & EM2_FLAG_HIDE)) {
            /* It was invisible, but has left the states in which it vanishes. */
            if (rno0 != R0_MOVE || (rno1 != R1_MOVE && rno1 != R1_MOVE2 && rno1 != R1_EM_ORIGINAL)) {
                Show();
                if (wep00Ptr)
                    wep00Ptr->Show();
                set_em2_flag_Off(EM2_FLAG_HIDE);
            }
        }
        break;
    default:
        cEmBase::sub_main();
        break;
    }
}

void cEm06::r0_move()
{
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        if (kageOn)
            em_kage_set();
        if (shinobi_type == SHINOBI_TYPE_FLY)
            Fly_move();
        else
            Normal_move();
        break;
    default:
        cEmBase::r0_move();
        break;
    }
}

/* The states of a ninja on the ground. */
void cEm06::Normal_move()
{
    switch (rno1) {
    default:
        setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        /* fall through */
    case R1_WAIT00:
    case R1_WAIT01:
        em_r1_move_wait00();
        break;
    case R1_MOVE:
        em_r1_move_move();
        break;
    case R1_MOVE2:
        em06_r1_move_move2();
        break;
    case R1_UKAGAI_L:
        em_r1_move_ukagai_l();
        break;
    case R1_UKAGAI_R:
        em_r1_move_ukagai_r();
        break;
    case R1_B_ATK01:
    case R1_S_ATK01:
        em_r1_move_s_atk01();
        em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 1, 0, 0);
        break;
    case R1_B_ATK02:
    case R1_S_ATK02:
        em_r1_move_s_atk02();
        em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 2, 0, 0);
        break;
    case R1_B_ATK03:
    case R1_S_ATK03:
        em_r1_move_s_atk03();
        em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 3, 0, 0);
        break;
    case R1_B_ATK04:
    case R1_S_ATK04:
        em_r1_move_s_atk04();
        em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 4, 0, 0);
        break;
    case R1_ATK_DASH:
        setRno01(R0_MOVE, R1_JUMP_ATK_UP);
        break;
    case R1_JUMP_UP:
        em_r1_move_jump_up();
        break;
    case R1_JUMP_TOP:
        em_r1_move_jump_top();
        break;
    case R1_JUMP_DOWN:
        em_r1_move_jump_down();
        break;
    case R1_JUMP_GROUND:
        em_r1_move_jump_ground();
        break;
    case R1_JUMP_ATK_UP:
        em06_r1_move_jump_atk_up();
        em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 1, 0, 0);
        break;
    case R1_JUMP_ATK_DOWN:
        em06_r1_move_jump_atk_down();
        em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 1, 0, 0);
        break;
    case R1_JUMP_ATK_GROUND:
        em06_r1_move_jump_atk_ground();
        em_atk_set(EM_ATK_TYPE_S, ATK_CK_WORK::ATK_ATTR_NONE, ATK_CK_WORK::ATK_SE_SWORD, 1, 0, 0);
        break;
    case R1_GUARD:
        em_r1_move_guard();
        break;
    case R1_EM_ORIGINAL:
        em06_r1_move_em_original();
        break;
    case R1_NIGE:
        em_r1_move_nige();
        break;
    }
}

/* The states of a flying ninja. */
void cEm06::Fly_move()
{
    int wing = 1; /* 1 = bobs up and down with its wings */

    switch (rno1) {
    default:
        setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        /* fall through */
    case R1_WAIT00:
    case R1_WAIT01:
        em06_r1_move_wait00();
        break;
    case R1_MOVE:
    case R1_MOVE2:
        em06_r1_move_move();
        break;
    case R1_B_ATK01:
    case R1_ATK_DASH:
        em06_r1_move_fly_atk();
        break;
    case R1_NIGE:
        em06_r1_move_nige();
        break;
    case R1_SP_WAIT:
        em06_SpecialWait();
        wing = 0;
        break;
    case R1_SP_MOVE:
        em06_SpecialMove();
        wing = 0;
        break;
    case R1_JUMP_UP:
        em06_r1_move_jump_up();
        wing = 0;
        break;
    case R1_JUMP_TOP:
        em_r1_move_jump_top();
        wing = 0;
        break;
    case R1_JUMP_DOWN:
        em_r1_move_jump_down();
        wing = 0;
        break;
    case R1_JUMP_GROUND:
        em06_r1_move_jump_ground();
        wing = 0;
        break;
    }
    if (wing && demonType == DEMON_TYPE_WING)
        em06_WingMove();
}

void cEm06::em06_WingMove()
{
    if (wep01Ptr)
        pos[1] += ((cEmWep013 *)wep01Ptr)->get_WingAccl() * 0.1f - 0.002f;
}

/* Hovers and turns to the player until he is near. If the ground is close below, it lands and walks from then on. */
void cEm06::em06_r1_move_wait00()
{
    switch (rno2) {
    case 0: {
        u8 no = demonType != DEMON_TYPE_WING ? MOT_SHINOBI_WAIT : MOT_FLY_WING;
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 60.0f, defMotFlg | MOT_FLG_DEFAULT);
        kageY = getPosY(ATARI_GROUND);
        rno2++;
    }
        /* fall through */
    case 1: {
        cPl *pl = PlCtrl.pPl;
        emBaseFlg2 |= EMBASEFLG2_NO_POS_Y;
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, pl->pos, ang[1], 0.015f);
        motion.moveMotion();
        if (targetOn && (emBaseFlg & EMBASEFLG_TARGET_PL) && capVu0LengthABnotY(pos, pl->pos) < searchDist) {
            setRno01(R0_MOVE, R1_MOVE);
            if (landState == LAND_NONE)
                landState = LAND_COUNT;
        }
        if (pos[1] - getKageY() < 20.0f) {
            shinobi_type = SHINOBI_TYPE_NORMAL;
            emBaseFlg &= ~EMBASEFLG_NO_FALL;
            if (emflg & EMFLG_KAGE)
                effect_sys.eff_del(EFF_COM_KAGE_SHINOBI, cEFF_SYSTEM::EFF_KIND_2, partsMat(this), this, 0);
            capVu0UnitVector(jumpMove);
            setRno01(R0_MOVE, R1_JUMP_TOP);
            spType = 0;
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        setKyoukouRtn();
        break;
    }
    }
}

/* Flies towards the player and starts to shoot when he is near. When its time in the air is over, it descends. */
void cEm06::em06_r1_move_move()
{
    VEC front = {0.0f, 0.0f, 0.5f, 1.0f};
    MTX mat;

    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: { /* begins to fly */
        u8 no = demonType != DEMON_TYPE_WING ? MOT_SHINOBI_WAIT : MOT_FLY_WING;
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 15.0f, defMotFlg | MOT_FLG_DEFAULT);
        shotTargetNo = GameRnd() % 3;
        rno2++;
    }
        /* fall through */
    case 1: { /* flies towards the player */
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        f32 y = getPosY(ATARI_GROUND);
        int fly = 1;
        kageY = y;
        if (y != POS_Y_NONE && pos[1] - y < 20.0f) {
            shinobi_type = SHINOBI_TYPE_NORMAL;
            emBaseFlg &= ~EMBASEFLG_NO_FALL;
            if (emflg & EMFLG_KAGE)
                effect_sys.eff_del(EFF_COM_KAGE_SHINOBI, cEFF_SYSTEM::EFF_KIND_2, partsMat(this), this, 0);
            capVu0UnitVector(jumpMove);
            setRno01(R0_MOVE, R1_JUMP_TOP);
            fly = 0;
            spType = 0;
        }
        if (fly) {
            cPl *pl = PlCtrl.pPl;
            ang[1] = Muki_plus_y(pos, pl->pos, ang[1], 0.015f);
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, ang[1]);
            sceVu0ApplyMatrix(front, mat[0], front);
            capVu0AddVectorXYZ(pos, pos, front);
            if (landState == LAND_START)
                rno2++;
            else if (capVu0LengthABnotY(pos, pl->pos) < 70.0f)
                setRno01(R0_MOVE, R1_B_ATK01);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    case 2: { /* descends until the ground is close below */
        pos[1] -= 0.12f;
        f32 y = getPosY(ATARI_GROUND);
        if (y != POS_Y_NONE && pos[1] - y < 20.0f) {
            shinobi_type = SHINOBI_TYPE_NORMAL;
            emBaseFlg &= ~EMBASEFLG_NO_FALL;
            if (emflg & EMFLG_KAGE)
                effect_sys.eff_del(EFF_COM_KAGE_SHINOBI, cEFF_SYSTEM::EFF_KIND_2, partsMat(this), this, 0);
            capVu0UnitVector(jumpMove);
            setRno01(R0_MOVE, R1_JUMP_TOP);
            spType = 0;
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
    setKyoukouRtn();
}

/* Throws two or three projectiles, 120 frames apart, each to a different point in front of it. */
void cEm06::em06_r1_move_fly_atk()
{
    emBaseFlg2 |= EMBASEFLG2_MOVE;
    switch (rno2) {
    case 0: {
        u8 no = demonType != DEMON_TYPE_WING ? MOT_SHINOBI_WAIT : MOT_FLY_WING;
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 15.0f, defMotFlg | MOT_FLG_DEFAULT);
        shotNum = (GameRnd() & 1) + 2;
        shotTargetNo = GameRnd() % 3;
        timer2 = 120;
        rno2++;
    }
        /* fall through */
    case 1: {
        if (get_motStopTimer())
            break;
        VEC to;
        motion.moveMotion();
        if (timer2 == 0) {
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_FLY_SHOT, this, PARTS_HAND_L);
            if (tobiNo != -1) {
                TOBI_ATTACK_DATA data;
                sceVu0ApplyMatrix(to, getWMat2()[0], Em06_TargetPos[shotTargetNo]);
                data.atk.range = 4.0f;
                data.atk.power = 800.0f;
                data.atk.type = ATK_CK_WORK::ATK_TYPE_EM_B;
                data.atk.flag = ATK_CK_WORK::ATK_FLAG_PASS_ENEMY | ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
                data.atk.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
                data.atk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
                data.atk.se = ATK_CK_WORK::ATK_SE_WEP010;
                data.atk.basaraUpTime = 0;
                data.atk.no = 0;
                copyMtx(data.mat, getPartsPtr(PARTS_ROOT)->getWMat2());
                TobiCtrl.Tobi_Shot(tobiNo, data, (f32 (*)[4])to);
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_FLY_SHOT, pos, 0, 0, 0, 0);
                tobiNo = -1;
            }
            timer2 = 120;
            shotNum--;
            if (shotNum == 0)
                setRno01(R0_MOVE, R1_MOVE);
            if (shotTargetNo < 2)
                shotTargetNo++;
            else
                shotTargetNo = 0;
        } else {
            timer2--;
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* Walks to the target. An EM_TYPE_SHINOBI_2 that is still far away sometimes vanishes and reappears beside its route,
   up to three times in a row. */
void cEm06::em_r1_move_move()
{
    VEC move;
    VEC turn;
    VEC ofs = {20.0f, 0.0f, 0.0f, 1.0f};
    VEC to;
    VEC from;

    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        emBaseFlg2 |= EMBASEFLG2_MOVE;
        switch (rno2) {
        case 0: /* begins to walk */
            motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 15.0f,
                             defMotFlg | MOT_FLG_DEFAULT);
            setMotionSpeed(this, walkSpeed + 0.5f);
            rno2++;
            /* fall through */
        case 1: /* walks; near the target it starts to circle around it */
            if ((emBaseFlg & EMBASEFLG_GENE) && targetDist > searchDist)
                setMotionSpeed(this, walkSpeed + 0.5f);
            else
                setMotionSpeed(this, walkSpeed + 0.0f);
            ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 6.0f);
            if (get_motStopTimer())
                break;
            if (motion.moveMotion() && emType == EM_TYPE_SHINOBI_2 && !(emBaseFlg & EMBASEFLG_EVENT_ROOT)
                && !(emBaseFlg & EMBASEFLG_STAY) && targetDist > 100.0f && GameRnd() < 0x40) {
                warpNum = GameRnd() % 3;
                if (GameRnd() & 1)
                    warpSide = 1.0f;
                else
                    warpSide = -1.0f;
                timer2 = 0;
                rno2++;
            }
            if (battleDist > targetDist) {
                if (emBaseFlg & EMBASEFLG_STAY) {
                    setRno01(R0_MOVE, R1_WAIT01);
                } else {
                    VEC camAng;
                    VEC dir;
                    copyVec(camAng, CamWork.get_ang());
                    copyVec(dir, CamWork.get_pos());
                    capVu0SubVectorXYZ(dir, pos, dir);
                    if (camAng[1] - atan2f(dir[0], dir[2]) < 0.0f)
                        setRno01(R0_MOVE, R1_UKAGAI_L);
                    else
                        setRno01(R0_MOVE, R1_UKAGAI_R);
                }
            } else {
                if (groupManager && (groupManager->emBaseFlg2 & EMBASEFLG2_NO_POS_Y))
                    setRno01(R0_MOVE, R1_WAIT00);
            }
            if (!(emBaseFlg & EMBASEFLG_STAY))
                em_r1_sub_battle_bk();
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            break;
        case 2: /* vanishes after ten frames; nothing can hit it during the last ones */
            if (get_motStopTimer())
                break;
            if (timer2 > 7)
                dmCnt = 600;
            if (timer2 > 10) {
                dmCnt = 600;
                effect_sys.emi_set(EFF_COM_WARP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                Hide();
                if (wep00Ptr)
                    wep00Ptr->Hide();
                set_em2_flag_On(EM2_FLAG_HIDE);
                rno2++;
                timer2 = 0;
            } else {
                timer2++;
            }
            motion.moveMotion();
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            break;
        case 3: /* invisible; after ten frames it reappears beside its route */
            if (timer2 > 10) {
                VEC koten;
                copyVec(from, pos);
                ofs[0] = (ofs[0] + GameRand_set_sp1_1() * 10.0f) * warpSide;
                ofs[2] += 5.0f;
                Show();
                if (wep00Ptr)
                    wep00Ptr->Show();
                set_em2_flag_Off(EM2_FLAG_HIDE);
                sceVu0ApplyMatrix(to, getWMat2()[0], ofs);
                from[1] += 5.0f;
                to[1] += 5.0f;
                u32 hit;
                u32 *poly = cAD.HitCheck(hit, from, to, ATARI_WALL, 0, 0, NULL, NULL);
                if (hit) {
                    cAD.getKoten(poly, 0, koten);
                    copyVec(pos, koten);
                } else {
                    copyVec(pos, to);
                }
                pos[1] = getPosY(ATARI_GROUND);
                ang[1] = Muki_plus_y(pos, movePos, ang[1], PI);
                dmCnt = 3;
                rno2++;
                timer2 = 0;
            } else {
                dmCnt = 600;
                timer2++;
            }
            break;
        case 4: /* walks on, or vanishes again */
            if (get_motStopTimer())
                break;
            if (warpNum == 0) {
                rno2 = 1;
            } else {
                warpNum--;
                rno2 = 2;
                timer2 = 0;
                warpSide = -warpSide;
            }
            motion.moveMotion();
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            break;
        }
        break;
    default:
        cEmBase::em_r1_move_move();
        break;
    }
}

/* The way up of a jump at the target; em06_r1_move_jump_atk_down() is the attack. */
void cEm06::em06_r1_move_jump_atk_up()
{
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
void cEm06::em06_r1_move_jump_atk_down()
{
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

void cEm06::em06_r1_move_jump_atk_ground()
{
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

/* Decides while it walks or circles: a ninja attacks with a jump or with cuts, or guards; the rest is decided as in cEmBase. */
void cEm06::em_r1_sub_battle_bk()
{
    int canAtk = 1;

    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        /* It attacks the player only from the front, unless he has not fought for a long time. */
        if (emBaseFlg & EMBASEFLG_TARGET_PL) {
            if (!Dest_ck(PlCtrl.pPl->pos, PlCtrl.pPl->ang[1], pos, PI / 3.0f))
                canAtk = 0;
        }
        if (EmCtrl.plWaitTime > 600)
            canAtk = 1;
        if (targetOn == 1 && (Game.get_pRoom()->gameFrameCnt + uniqueId) % EmCtrl.attackInterval == 0
            && battleWait == 0 && canBattle == 1 && canAtk == 1 && targetDist < battleDist * 1.5f
            && Dest_ck(pos, ang[1], targetPos, PI / 6.0f)) {
            if (!(battleDist > targetDist)) {
                if ((int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate) {
                    battleWait = 300;
                    if (set_moveXZ_jumping(pos, targetPos))
                        setRno01(R0_MOVE, R1_JUMP_ATK_UP);
                    else
                        setRno01(R0_MOVE, R1_S_ATK01);
                }
            } else {
                if ((int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate) {
                    battleWait = 300;
                    if (GameRnd() < 0x60) {
                        if (set_moveXZ_jumping(pos, targetPos))
                            setRno01(R0_MOVE, R1_JUMP_ATK_UP);
                        else
                            setRno01(R0_MOVE, R1_B_ATK01);
                    } else {
                        setRno01(R0_MOVE, R1_S_ATK01);
                    }
                }
            }
            if ((emBaseFlg & EMBASEFLG_TARGET_PL) && guardWait <= 0) {
                if ((PlCtrl.pPl->plStatus & PL_STATUS_ATTACK) && GameRnd() % 10 < emExt->guardRate)
                    setRno01(R0_MOVE, R1_GUARD);
            }
        }
        if ((emBaseFlg & EMBASEFLG_BUKA_ATK) && nameId == -1 && isBukaAtkReady(EmCtrl) && canAtk == 1) {
            emBaseFlg &= ~EMBASEFLG_BUKA_ATK;
            if ((emBaseFlg & EMBASEFLG_TARGET_PL) && targetDist < battleDist * 1.5f) {
                setDmCnt(20);
                setRno01(R0_MOVE, R1_ATK_DASH);
            }
        }
        if (targetOn == 0) {
            if (uniqueId & 1)
                setRno01(R0_MOVE, R1_WAIT00);
            else
                setRno01(R0_MOVE, R1_WAIT01);
        }
        break;
    }
    cEmBase::em_r1_sub_battle_bk();
}

/* A flying ninja dies from any hit by the player and falls down; for the others as in cEmBase. */
void cEm06::Dm_ck()
{
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        if (shinobi_type == SHINOBI_TYPE_FLY) {
            /* Any hit by the player brings down a flying ninja; hits by others do nothing. */
            int expRate = 1;
            if (nameId != -1)
                expRate = 3;
            dmSumTime++;
            if (dmSumTime > 40)
                dmSum = 0;
            dmComboTime++;
            if (dmComboTime > 40)
                dmComboNum = 0;
            if (isDamaged()) {
                if (dm.emflg & EMFLG_PL)
                    lifeDownSet(10000);
                if (emflg & EMFLG_DIE_EVENT) {
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_START, 0, 0);
                    setDmCnt(15);
                    gravity = 9.8f / 180.0f;
                    speedY = 0.5f;
                    if (emflg & EMFLG_KAGE)
                        effect_sys.eff_del(EFF_COM_KAGE_SHINOBI, cEFF_SYSTEM::EFF_KIND_2, partsMat(this), this, 0);
                    shinobi_type = SHINOBI_TYPE_NORMAL;
                    emBaseFlg &= ~EMBASEFLG_NO_FALL;
                    if (nameId != -1) {
                        SndSE.seReq3D(voiceBank(), GameRnd() % 5 + VOICE_NAME_DIE, pos, 0, 0, 0, 0);
                    } else {
                        if (GameRnd() % 5 == 0)
                            SndSE.seReq3D(voiceBank(), voiceNo + VOICE_DIE, pos, 0, 0, 0, 0);
                    }
                    if (dm.emflg & EMFLG_PL) {
                        int exp = PlCtrl.getExpEnemy(emExt->exp * expRate);
                        PlCtrl.pPl->addEmDieCounter++;
                        EmCtrl.setExpItem(this, exp);
                    }
                    int damage = 1400;
                    if (dieTime > 0)
                        damage = 0;
                    if (!(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_COMBO))
                        conboCountSet(damage, 1);
                    if (tobiNo != -1 && !(emBaseFlg & EMBASEFLG_GAMAN)) {
                        TobiCtrl.Tobi_Cancel(tobiNo);
                        tobiNo = -1;
                    }
                    hit_se_call();
                    hit_mark_eff_call();
                    zokusei_mark_eff_call();
                }
            }
        } else {
            cEmBase::Dm_ck();
        }
        break;
    default:
        cEmBase::Dm_ck();
        break;
    }
}

/* Leaves a wooden log in its place, vanishes in smoke and reappears in the air above. */
void cEm06::em06_r1_move_em_original()
{
    TOBI_ATTACK_DATA data;

    dmCnt = 600;
    switch (rno2) {
    case 1: /* the first state: everybody who calls check_Kawarimi() increments rno2 afterwards */
        timer2 = 0;
        rno2++;
        /* fall through */
    case 2: /* until the motion ends or 30 frames have passed */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        if (timer2 > 30) /* if both happen in the same frame, state 3 is skipped */
            rno2++;
        timer2++;
        break;
    case 3: /* vanishes */
        effect_sys.emi_set(EFF_KAWARIMI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_KAWARIMI, pos, 0, 0, 0, 0);
        Hide();
        if (wep00Ptr)
            wep00Ptr->Hide();
        set_em2_flag_On(EM2_FLAG_HIDE);
        lifeBarTypeSave = lifeBarType;
        lifeBarType = LIFE_BAR_NONE;
        if (emflg & EMFLG_KAGE) {
            emflg &= ~EMFLG_KAGE;
            effect_sys.eff_del(EFF_COM_KAGE, cEFF_SYSTEM::EFF_KIND_2, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
            kageOn = 0;
        }
        dmCnt = 600;
        timer3 = 0;
        rno2++;
        /* fall through */
    case 4: /* invisible for 60 frames; after ten of them the log appears */
        if (timer3 == 10) {
            lifeBarType = lifeBarTypeSave;
            if (kageOn == 0)
                kageOn = 1;
            data.mat = *(MTX *)getWMat2();
            TobiCtrl.Tobi_Shot(tobiNo, data, NULL);
            tobiNo = -1;
        }
        if (timer3 > 60)
            rno2++;
        dmCnt = 600;
        timer3++;
        break;
    case 5: /* reappears and falls */
        pos[1] += 20.0f;
        capVu0UnitVector(jumpMove);
        Show();
        if (wep00Ptr)
            wep00Ptr->Show();
        set_em2_flag_Off(EM2_FLAG_HIDE);
        motion.setMotion(motionPtr, MOT_JUMP_TOP, NULL, 0, sequencePtr, MOT_JUMP_TOP, 8.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        effect_sys.emi_set(EFF_KAWARIMI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        kageOn = 1;
        dmCnt = 3;
        capVu0UnitVector(jumpMove);
        setRno01(R0_MOVE, R1_JUMP_TOP);
        break;
    }
}

/* Vanishes and reappears beside its route, up to three times in a row, and then attacks. */
void cEm06::em06_r1_move_move2()
{
    VEC move;
    VEC turn;
    VEC ofs = {20.0f, 0.0f, 0.0f, 1.0f};
    VEC to;
    VEC from;

    emBaseFlg2 |= EMBASEFLG2_MOVE;
    switch (rno2) {
    case 0: /* starts to stand */
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 15.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        warpNum = GameRnd() % 3;
        if (GameRnd() & 1)
            warpSide = 1.0f;
        else
            warpSide = -1.0f;
        timer2 = 0;
        rno2++;
        /* fall through */
    case 1: /* vanishes after 30 frames */
        if (get_motStopTimer())
            break;
        if (timer2 > 30) {
            dmCnt = 600;
            effect_sys.emi_set(EFF_COM_WARP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_WARP, pos, 0, 0, 0, 0);
            Hide();
            if (wep00Ptr)
                wep00Ptr->Hide();
            set_em2_flag_On(EM2_FLAG_HIDE);
            rno2++;
            timer2 = 0;
        } else {
            timer2++;
        }
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* invisible; after ten frames it reappears beside its route */
        if (timer2 > 10) {
            VEC koten;
            copyVec(from, pos);
            ofs[0] = (ofs[0] + GameRand_set_sp1_1() * 10.0f) * warpSide;
            ofs[2] += 5.0f;
            Show();
            if (wep00Ptr)
                wep00Ptr->Show();
            set_em2_flag_Off(EM2_FLAG_HIDE);
            sceVu0ApplyMatrix(to, getWMat2()[0], ofs);
            from[1] += 5.0f;
            to[1] += 5.0f;
            u32 hit;
            u32 *poly = cAD.HitCheck(hit, from, to, ATARI_WALL, 0, 0, NULL, NULL);
            if (hit) {
                cAD.getKoten(poly, 0, koten);
                copyVec(pos, koten);
            } else {
                copyVec(pos, to);
            }
            pos[1] = getPosY(ATARI_GROUND);
            ang[1] = Muki_plus_y(pos, movePos, ang[1], PI);
            dmCnt = 3;
            rno2++;
            timer2 = 0;
        } else {
            dmCnt = 600;
            timer2++;
        }
        break;
    case 3: /* after 20 frames it attacks, or vanishes again */
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (timer2 > 20) {
            if (warpNum == 0) {
                setDmCnt(10);
                setRno01(R0_MOVE, R1_S_ATK01);
            } else {
                rno2 = 1;
                warpNum--;
                timer2 = 25;
                warpSide = -warpSide;
            }
        } else {
            timer2++;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* The guard has held a hit: is pushed back and guards on. Nothing uses it; em_r1_dm_hajiki_r() is used. */
void cEm06::em_r1_dm_hajiki_l()
{
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        switch (rno2) {
        case 0: { /* blocks the hit and is pushed back; an EM_TYPE_SHINOBI_2 may escape */
            motion.setMotion(motionPtr, mot_no_ret_g_hajiki_l(), NULL, 0, sequencePtr, mot_no_ret_g_hajiki_l(), 0.0f,
                             30.0f, defMotFlg | MOT_FLG_DEFAULT);
            effect_sys.emi_set(EFF_COM_GUARD, getPartsPtr(PARTS_HEAD)->getWMat2()[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            dmMove[0] = 0.0f;
            dmMove[1] = 0.0f;
            dmMove[2] = dmZmove;
            dmMove[3] = 1.0f;
            call_GuardSE();
            u32 rate = 5;
            if (nameId != -1)
                rate = 2;
            if (GameRnd() % rate == 0)
                call_GuardVoice();
            if (emType == EM_TYPE_SHINOBI_2 && GameRnd() < 0x40)
                check_Kawarimi();
            rno2++;
        }
            /* fall through */
        case 1: { /* at the end of the motion it continues to guard */
            ang[1] = Muki_plus_y(pos, dm.pos, 0.0f, PI / 180.0f);
            emBaseFlg |= EMBASEFLG_GUARD;
            if (get_motStopTimer())
                break;
            if (motion.moveMotion())
                setRno01(R0_MOVE, R1_GUARD);
            VEC slide;
            MTX mat;
            VEC move;
            VEC turn;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, dmAngY);
            capVu0ApplyMatrixXYZ(slide, mat, dmMove);
            capVu0AddVectorXYZ(pos, pos, slide);
            dmMove[2] *= 0.7f;
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            break;
        }
        }
        break;
    default:
        cEmBase::em_r1_dm_hajiki_l();
        break;
    }
}

/* The guard has held a hit: is pushed back and guards on; an EM_TYPE_SHINOBI_2 may escape with a wooden log in its place. */
void cEm06::em_r1_dm_hajiki_r()
{
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        switch (rno2) {
        case 0: { /* blocks the hit and is pushed back; an EM_TYPE_SHINOBI_2 may escape */
            motion.setMotion(motionPtr, mot_no_ret_g_hajiki_r(), NULL, 0, sequencePtr, mot_no_ret_g_hajiki_r(), 0.0f,
                             30.0f, defMotFlg | MOT_FLG_DEFAULT);
            effect_sys.emi_set(EFF_COM_GUARD, getPartsPtr(PARTS_HEAD)->getWMat2()[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            dmMove[0] = 0.0f;
            dmMove[1] = 0.0f;
            dmMove[2] = dmZmove;
            dmMove[3] = 1.0f;
            call_GuardSE();
            u32 rate = 5;
            if (nameId != -1)
                rate = 2;
            if (GameRnd() % rate == 0)
                call_GuardVoice();
            if (emType == EM_TYPE_SHINOBI_2 && GameRnd() < 0x40)
                check_Kawarimi();
            rno2++;
        }
            /* fall through */
        case 1: { /* at the end of the motion it continues to guard */
            ang[1] = Muki_plus_y(pos, dm.pos, 0.0f, PI / 180.0f);
            emBaseFlg |= EMBASEFLG_GUARD;
            if (get_motStopTimer())
                break;
            if (motion.moveMotion())
                setRno01(R0_MOVE, R1_GUARD);
            VEC slide;
            MTX mat;
            VEC move;
            VEC turn;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, dmAngY);
            capVu0ApplyMatrixXYZ(slide, mat, dmMove);
            capVu0AddVectorXYZ(pos, pos, slide);
            dmMove[2] *= 0.7f;
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            break;
        }
        }
        break;
    default:
        cEmBase::em_r1_dm_hajiki_r();
        break;
    }
}

/* Called when a hit makes it flinch: sometimes it escapes from a light attack of the player. */
void cEm06::em_original()
{
    if (getEmType() == EM_TYPE_SHINOBI || getEmType() == EM_TYPE_SHINOBI_2) {
        if (dm.atk.type == cPl::CPL_ATK_TYPE_L && GameRnd() < 0x10)
            check_Kawarimi();
    }
}

/* Escapes from a hit (em06_r1_move_em_original), if a slot for the log is free. */
void cEm06::check_Kawarimi()
{
    tobiNo = TobiCtrl.Tobi_Standby(EM_ID_KAWARIMI, this, PARTS_ROOT);
    if (tobiNo != -1)
        setRno01(R0_MOVE, R1_EM_ORIGINAL);
}

/* Runs away for a moment and vanishes in smoke for good. */
void cEm06::em_r1_move_nige()
{
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        switch (rno2) {
        case 0: { /* begins to run; one in five screams, or one in two of those with a name */
            motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f,
                             MOT_FLG_DEFAULT);
            timer1 = GameRnd() % 90 + 30;
            setMotionSpeed(this, 1.0f);
            u32 rate = 5;
            if (nameId != -1)
                rate = 2;
            if (GameRnd() % rate == 0)
                SndSE.seReq3D(voiceBank(), GameRnd() % 5 + VOICE_NIGE, pos, 0, 0, 0, 0);
            nigeAng = -Muki_plus_y(pos, targetPos, ang[1], PI);
            rno2++;
        }
            /* fall through */
        case 1: /* runs for 30 to 119 frames; then it vanishes */
            if (get_motStopTimer())
                break;
            ang[1] = Rot_theta_AB(nigeAng, ang[1], PI / 12.0f);
            motion.moveMotion();
            if (timer1 == 0) {
                effect_sys.emi_set(EFF_COM_WARP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_WARP, pos, 0, 0, 0, 0);
                emflg |= EMFLG_NO_HIT;
                Hide();
                if (wep00Ptr)
                    wep00Ptr->Hide();
                lifeBarType = LIFE_BAR_NONE;
                if (emflg & EMFLG_KAGE) {
                    emflg &= ~EMFLG_KAGE;
                    effect_sys.eff_del(EFF_COM_KAGE, cEFF_SYSTEM::EFF_KIND_2, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
                    kageOn = 0;
                }
                dmCnt = 600;
                timer = 60;
                rno2++;
            } else {
                timer1--;
            }
            VEC move;
            VEC turn;
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            break;
        case 2: /* invisible; after 60 frames it is taken away */
            if (timer == 0) {
                emflg |= EMFLG_DIE | EMFLG_DIE_EVENT;
                emBaseFlg |= EMBASEFLG_DIE_SOON;
            } else {
                timer--;
            }
            break;
        }
        break;
    default:
        cEmBase::em_r1_move_nige();
        break;
    }
}

/* A flying ninja flies up and backwards and fades out; its group counts as defeated. */
void cEm06::em06_r1_move_nige()
{
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        switch (rno2) {
        case 0: { /* begins to fly away; one in five screams, or one in two of those with a name */
            motion.setMotion(motionPtr, MOT_SHINOBI_WAIT, NULL, 0, sequencePtr, MOT_SHINOBI_WAIT, 0.0f, 30.0f,
                             MOT_FLG_DEFAULT);
            dmMove[0] = 0.0f;
            dmMove[1] = 0.0f;
            dmMove[2] = -0.02f;
            dmMove[3] = 1.0f;
            timer2 = 0;
            setMotionSpeed(this, 1.0f);
            u32 rate = 5;
            if (nameId != -1)
                rate = 2;
            if (GameRnd() % rate == 0)
                SndSE.seReq3D(voiceBank(), GameRnd() % 5 + VOICE_NIGE, pos, 0, 0, 0, 0);
            if (emflg & EMFLG_KAGE) {
                emflg &= ~EMFLG_KAGE;
                effect_sys.eff_del(EFF_COM_KAGE, cEFF_SYSTEM::EFF_KIND_2, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
                if (shinobi_type == SHINOBI_TYPE_FLY)
                    effect_sys.eff_del(EFF_COM_KAGE_SHINOBI, cEFF_SYSTEM::EFF_KIND_2, partsMat(this), this, 0);
                kageOn = 0;
            }
            effect_sys.emi_set(EFF_NIGE, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_2, 0, 0);
            group->flag |= cEmGroupInfo::GROUP_BEATEN;
            rno2++;
        }
            /* fall through */
        case 1: { /* flies up and backwards; after 30 frames it fades out */
            if (get_motStopTimer())
                break;
            motion.moveMotion();
            dmMove[1] += 0.03f;
            dmMove[2] += -0.03f;
            {
                VEC slide;
                MTX mat;
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixY(mat, mat, ang[1]);
                sceVu0ApplyMatrix(slide, mat[0], dmMove);
                capVu0AddVectorXYZ(pos, pos, slide);
            }
            if (timer2 > 30) {
                if (alpha > 8) {
                    alpha -= 8;
                } else {
                    Hide();
                    rno2++;
                }
            }
            timer2++;
            PartsWorldCalc();
            VEC move;
            VEC turn;
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            break;
        }
        case 2: /* is taken away */
            emflg |= EMFLG_DIE;
            emBaseFlg |= EMBASEFLG_DIE_SOON;
            break;
        }
        break;
    default:
        cEmBase::em_r1_move_nige();
        break;
    }
}

/* Stands on the ground, where nothing can hit it, until the player comes near; then it jumps back. */
void cEm06::em06_SpecialWait()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: {
        emBaseFlg2 |= EMBASEFLG2_NO_POS_Y;
        if (get_motStopTimer())
            break;
        if (!(emBaseFlg & EMBASEFLG_STAY) && targetOn) {
            ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 3.0f);
            if ((emBaseFlg & EMBASEFLG_TARGET_PL) && targetDist < searchDist * 0.7f) {
                VEC jump = {0.0f, 0.0f, -40.0f, 1.0f};
                VEC to;
                MTX mat;
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixY(mat, mat, ang[1]);
                capVu0ApplyMatrixXYZ(to, mat, jump);
                capVu0AddVectorXYZ(to, pos, to);
                set_moveXZ_jumping(pos, to);
                setRno01(R0_MOVE, R1_JUMP_UP);
            }
        }
        motion.moveMotion();
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* Rises spinning, spreads its wings and flies from then on. */
void cEm06::em06_SpecialMove()
{
    static f32 flyPosY; /* shared by all of them: with two at the same time, the later one sets the height */

    switch (rno2) {
    case 0: /* leaves the ground; nothing can hit it for 20 frames */
        motion.setMotion(motionPtr, MOT_JUMP_UP, NULL, 0, sequencePtr, MOT_JUMP_UP, 0.0f, 0.0f, defMotFlg);
        spType = 1;
        rno2++;
        effect_sys.emi_set(EFF_SP_MOVE_START, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        timer1 = 0;
        emBaseFlg |= EMBASEFLG_NO_FALL;
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_SP_MOVE, pos, 0, 0, 0, 0);
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_WARP, pos, 0, 0, 0, 0);
        flyPosY = pos[1] + 50.0f;
        emflg &= ~EMFLG_NO_HIT;
        setDmCnt(20);
        /* fall through */
    case 1: { /* rises, spinning */
        emBaseFlg2 |= EMBASEFLG2_UKAGAI;
        pos[1] += jumpSpeed;
        ang[1] = Adjust_theta(ang[1] + 1.2f);
        if (timer1 % 2 == 0)
            effect_sys.emi_set(EFF_SP_MOVE_LOOP, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (pos[1] >= flyPosY) {
            pos[1] = flyPosY;
            rno2++;
        }
        motion.moveMotion();
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    case 2: /* has reached its height */
        effect_sys.emi_set(EFF_SP_MOVE_END, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        timer = 0;
        rno2++;
        /* fall through */
    case 3: /* immediately spreads its wings and turns to the target */
        if (timer == 0) {
            ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI);
            if (wep01Ptr)
                wep01Ptr->Show();
            setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
            landState = LAND_NONE;
            landTimer = GameRnd() * 2 + 800;
        } else {
            timer--;
        }
        break;
    }
}

/* The jump back of em06_SpecialWait(), during which its wings grow. */
void cEm06::em06_r1_move_jump_up()
{
    emBaseFlg2 |= EMBASEFLG2_JUMP;
    switch (rno2) {
    case 0: /* leaves the ground; nothing can hit it for 20 frames */
        motion.setMotion(motionPtr, MOT_JUMP_UP, NULL, 0, sequencePtr, MOT_JUMP_UP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        speedY = 2.0f;
        gravity = gravityDef;
        setDmCnt(20);
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_FLY_START, pos, 0, 0, 0, 0);
        if (wep01Ptr) {
            wep01Ptr->Show();
            wep01Ptr->cObj::scale[0] = 0.0f;
            wep01Ptr->cObj::scale[1] = 0.0f;
            wep01Ptr->cObj::scale[2] = 0.0f;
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
            setRno01(R0_MOVE, R1_JUMP_DOWN);
        break;
    }
    /* unlike above, wep01Ptr is not tested for NULL */
    if (wep01Ptr->cObj::scale[0] < 1.0f) {
        wep01Ptr->cObj::scale[0] += 0.05f;
        wep01Ptr->cObj::scale[1] += 0.05f;
        wep01Ptr->cObj::scale[2] += 0.05f;
    } else if (wep01Ptr->cObj::scale[0] > 1.0f) {
        wep01Ptr->cObj::scale[0] = 1.0f;
        wep01Ptr->cObj::scale[1] = 1.0f;
        wep01Ptr->cObj::scale[2] = 1.0f;
    }
}

void cEm06::em06_r1_move_jump_ground()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_JUMP_GROUND, NULL, 0, sequencePtr, MOT_JUMP_GROUND, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: /* at the end of the motion it takes off (R1_SP_MOVE) */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_SP_MOVE);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}
