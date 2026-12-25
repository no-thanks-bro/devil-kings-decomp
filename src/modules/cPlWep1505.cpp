/* The three doubles of cPl15: they attack in the super combo, and one is the whirlwind of the special attack 4. */
#include "cObj.h"
#include "cPlWep1505.h"
#include "cPl15.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cCockpit.h"
#include "cRoom.h"
#include "caplib.h"
#include "global.h"

/* The motions of the player that a double plays */
enum
{
    MOT_WAIT = 0,
    MOT_SP_COMBO_LOOP = 111,
    MOT_SP_COMBO_END = 112,
    MOT_RYUHA4 = 170
};

enum
{
    EFF_TYPHOON = 0x340,
    EFF_SP = 0x345,
    EFF_SP_END = 0x346
};

/* rno1 */
enum
{
    R1_WAIT = 0,
    R1_SP = 20,
    R1_TYPHOON = 30
};

enum
{
    SEQ_ATTACK_SP = PL_SEQ_ATK_L | PL_SEQ_ATK_R /* the bits of a sequence with which the double attacks */
};

cPlWep1505::cPlWep1505()
{
}

cPlWep1505::~cPlWep1505()
{
}

void cPlWep1505::Initialize()
{
    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attackNum = 1;
    keep_AttackTbl(1);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, 0, 1, 6.0f, 0.0f, 0.0f, 2.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = EFF_COM_SHOT;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_COM_SHOT;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 33;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 34;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 34;
    hitSe = 9;
}

void cPlWep1505::Release()
{
    commonRelease();
}

void cPlWep1505::r0_init()
{
    rno0 = PL_RNO0_MOVE;
    Hide();
}

void cPlWep1505::r0_move()
{
    switch (rno1) {
    case R1_WAIT:
        Hide();
        alpha = ALPHA_OPAQUE;
        cParts::scale[0] = cParts::scale[1] = cParts::scale[2] = 1.0f;
        switch ((u32)parentPl->get_nowAttackType()) {
        case cPl::CPL_ATK_TYPE_RYUHA4:
            if (kageNo == 0)
                rno1 = R1_TYPHOON;
            break;
        case cPl::CPL_ATK_TYPE_SP:
            rno1 = R1_SP;
            copyVec(pos, parentPl->pos);
            break;
        }
        break;
    case R1_SP:
        r1_sp();
        break;
    case R1_TYPHOON:
        r1_typhoon();
        break;
    }
}

/* One of the three doubles around the player in the super combo */
void cPlWep1505::r1_sp()
{
    u32 seq;

    if (parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_SP) {
        rno1 = R1_WAIT;
        rno2 = 0;
        Hide();
        return;
    }
    switch (rno2) {
    case 0: /* hidden until frame 45 of the player's motion */
        Hide();
        if (parentPl->motion.motion[MOTION_HALF_0].frame < 45.0f)
            break;
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        ang[1] = parentPl->ang[1];
        spDist = 0.0f;
        spAng = kageNo * 120 - 180;
        copyVec(pos, parentPl->pos);
        ownMotion = 0;
        /* fall through */
    case 1: /* moves away from the player */
        Show();
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].frame >= 14.0f)
            rno2++;
        sp_eff_set();
        spDist += 1.0f;
        set_sp_kage_pos(spAng, spDist);
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & SEQ_ATTACK_SP)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    case 2: /* the attack, until the player starts his last motion */
        Show();
        motion.moveMotion();
        set_sp_kage_pos(spAng, spDist);
        sp_eff_set();
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & SEQ_ATTACK_SP)
            wepFlag |= WEP_FLAG_ATTACK;
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == MOT_SP_COMBO_END)
            rno2++;
        break;
    case 3: /* the last attack: circles the player, farther and farther away */
        rno2++;
        motion.setMotion(motionPtr, MOT_SP_COMBO_LOOP, NULL, 0, sequencePtr, MOT_SP_COMBO_LOOP, 0.0f, 0.0f, 0);
        effect_sys.emi_set(EFF_SP_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 4:
        Show();
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].frame >= 28.0f)
            rno2++;
        spDist += 160.0f * 0.01f;
        spAng += 6;
        if (spAng >= 180)
            spAng -= 360;
        set_sp_kage_pos(spAng, spDist);
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & SEQ_ATTACK_SP)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    case 5: /* fades out from frame 40 on */
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].frame >= 40.0f) {
            if (alpha > 4)
                alpha -= 4;
            else
                alpha = 0;
        }
        break;
    }
}

void cPlWep1505::sp_eff_set()
{
    ownMotion %= 3;
    if (ownMotion == 0)
        effect_sys.emi_set(EFF_SP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    ownMotion++;
}

/* The whirlwind of the special attack 4; ownMotion: remaining time */
void cPlWep1505::r1_typhoon()
{
    f32 speed;

    switch (rno2) {
    case 0:
        rno2++;
        Hide();
        motion.setMotion(motionPtr, MOT_WAIT, NULL, 0, sequencePtr, MOT_WAIT, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        speed = 0.0f;
        if (motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE)
            speed = -speed;
        motion.motion[MOTION_HALF_0].speed = speed;
        ownAttackType = cPl::CPL_ATK_TYPE_RYUHA4;
        ownAttackStep = 1;
        /* fall through */
    case 1: /* hidden until frame 44 of the player's motion */
        Hide();
        if (typhoon_end_ck() == 1)
            return;
        if (parentPl->motion.motion[MOTION_HALF_0].frame >= 44.0f) {
            rno2++;
            ownMotion = 120;
            ownMotionTime = 0;
        }
        break;
    case 2: /* appears in front of the player */
        Show();
        rno2++;
        motion.setMotion(motionPtr, MOT_RYUHA4, NULL, 0, sequencePtr, MOT_RYUHA4, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        set_typhoon_pos(parentPl->ang[1], 20.0f);
        effect_sys.emi_set(EFF_TYPHOON, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 3: { /* the attack: moves straight ahead on the ground for 120 frames */
        Show();
        if (typhoon_end_ck() == 1)
            return;
        motion.moveMotion();
        if (--ownMotion <= 0)
            rno2++;
        VEC move;
        VEC old;
        MTX mat;
        VEC back;
        VEC dir;
        VEC koten;
        VEC start;
        VEC end;
        u32 hit;
        wepFlag |= WEP_FLAG_ATTACK;
        wepStatus |= WEP_STATUS_OWN_ATTACK;
        copyVec(old, pos);
        move[0] = move[1] = 0.0f;
        move[2] = 7.075f;
        move[3] = 1.0f;
        sceVu0RotMatrixY(mat, unitMat, ang[1]);
        sceVu0ApplyMatrix(move, mat[0], move);
        capVu0NormalizeW(dir, move);
        capVu0AddVectorXYZ(pos, pos, move);
        copyVec(start, old);
        copyVec(end, pos);
        start[1] += 3.0f;
        end[1] += 3.0f;
        u32 *poly = cAD.HitCheck(hit, start, end, ATARI_WALL_PL, 0, 0, NULL, NULL);
        if (hit) {
            cAD.getKoten(poly, 0, koten);
            copyVec(move, koten);
        } else {
            copyVec(move, pos);
        }
        /* 5.66 back again, with or without a wall: so it moves 1.415 in a frame */
        capVu0ScaleVector(back, dir, 5.66f);
        capVu0SubVectorXYZ(move, move, back);
        copyVec(start, move);
        copyVec(end, move);
        start[1] += 50.0f;
        end[1] -= FLOOR_DEPTH;
        poly = cAD.HitCheck(hit, start, end, ATARI_GROUND_PL, 0, 0, NULL, NULL);
        if (hit) {
            cAD.getKoten(poly, 0, koten);
            copyVec(pos, koten);
        } else {
            move[1] = old[1];
            copyVec(pos, move);
        }
        break;
    }
    case 4: /* gets thinner */
        Show();
        if (typhoon_end_ck() == 1)
            return;
        cParts::scale[0] -= 0.3f;
        if (cParts::scale[0] <= 0.0f) {
            rno1 = R1_WAIT;
            rno2 = 0;
            Hide();
            cParts::scale[1] = 0.0f;
            parentPl->ckPlFlagBits &= ~cPl15::CK_RYUHA4;
        }
        cParts::scale[2] = cParts::scale[0];
        break;
    case 5: /* never reached */
        Show();
        if (typhoon_end_ck() == 1)
            return;
        cParts::scale[1] -= 0.3f;
        if (cParts::scale[1] <= 0.0f) {
            rno1 = R1_WAIT;
            rno2 = 0;
            Hide();
            cParts::scale[1] = 0.0f;
            parentPl->ckPlFlagBits &= ~cPl15::CK_RYUHA4;
        }
        break;
    }
}

void cPlWep1505::attackPosScale(u32 no, VEC &, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        if (no == 0)
            work.range = 8.0f;
        break;
    }
}

void cPlWep1505::set_sp_kage_pos(s16 angle, f32 dist)
{
    VEC move;
    MTX mat;

    move[0] = 0.0f;
    move[1] = 0.0f;
    move[2] = dist;
    move[3] = 1.0f;
    sceVu0RotMatrixY(mat, unitMat, angle * (PI / 180.0f));
    sceVu0ApplyMatrix(move, mat[0], move);
    capVu0AddVectorXYZ(pos, parentPl->pos, move);
}

int cPlWep1505::typhoon_end_ck()
{
    if ((parentPl->plStatus & PL_STATUS_SP_COMBO) ||
        ((parentPl->plStatus & PL_STATUS_RYUHA) && parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA5) ||
        (rno2 < 2 && (!(parentPl->plStatus & PL_STATUS_RYUHA) ||
                      parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_RYUHA4))) {
        rno1 = R1_WAIT;
        rno2 = 0;
        Hide();
        effect_sys.eff_del(EFF_TYPHOON, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
        parentPl->ckPlFlagBits &= ~cPl15::CK_RYUHA4;
        return 1;
    }
    return 0;
}

/* Puts the whirlwind on the floor, dist in front of the player in the direction angle, or at the wall if there is one
   before that. */
void cPlWep1505::set_typhoon_pos(f32 angle, f32 dist)
{
    VEC move;
    MTX mat;
    VEC koten;
    VEC start;
    VEC end;
    VEC back;
    VEC dir;
    u32 hit;

    move[0] = 0.0f;
    move[1] = 0.0f;
    move[2] = dist;
    move[3] = 1.0f;
    sceVu0RotMatrixY(mat, unitMat, angle);
    sceVu0ApplyMatrix(move, mat[0], move);
    capVu0AddVectorXYZ(pos, parentPl->pos, move);
    copyVec(start, parentPl->pos);
    copyVec(end, pos);
    start[1] += 2.0f;
    end[1] += 2.0f;
    u32 *poly = cAD.HitCheck(hit, start, end, ATARI_WALL_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, koten);
        copyVec(move, koten);
    } else {
        copyVec(move, pos);
    }
    /* a slip: dir is never set; it was probably meant to be the direction towards the wall, to stay away from it */
    capVu0ScaleVector(back, dir, 5.66f);
    capVu0SubVectorXYZ(move, move, back);
    copyVec(start, move);
    copyVec(end, move);
    start[1] += 50.0f;
    end[1] -= FLOOR_DEPTH;
    poly = cAD.HitCheck(hit, start, end, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, koten);
        copyVec(pos, koten);
    } else {
        move[1] = parentPl->pos[1];
        copyVec(pos, move);
    }
    copyVec(ang, parentPl->ang);
    ang[1] = angle;
}
