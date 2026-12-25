/* The three doubles of cPl09: two repeat what he does (special attack 5), all three attack around him in the super combo,
   and one is the whirlwind of the special attack 4. */
#include "cObj.h"
#include "cPlWep0905.h"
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
    MOT_SP_COMBO_END_2 = 113,
    MOT_BUNSHIN = 180
};

enum
{
    EFF_TYPHOON = 0x4E,
    EFF_TYPHOON_2 = 0x4F,
    EFF_SP_COMBO_HAND = 0x158,
    EFF_SP = 0x159,
    EFF_BUNSHIN_END = 0x164,
    EFF_BUNSHIN_SPLIT = 0x165,
    EFF_BUNSHIN = 0x16A,
    EFF_BUNSHIN_2 = 0x16E,
    EFF_SP_END = 0x177,
    EFF_TYPHOON_END = 0x227,
    EFF_TYPHOON_3 = 0x296,
    EFF_TYPHOON_4 = 0x297,
    EFF_TYPHOON_5 = 0x298
};

/* rno1 */
enum
{
    R1_WAIT = 0,
    R1_BUNSHIN = 10,
    R1_SP = 20,
    R1_TYPHOON = 30
};

enum
{
    SEQ_ATTACK = PL_SEQ_EFF | PL_SEQ_ATK_L | PL_SEQ_ATK_R, /* the bits of a sequence with which the double attacks */
    SEQ_ATTACK_SP = PL_SEQ_ATK_L | PL_SEQ_ATK_R
};

cPlWep0905::cPlWep0905()
{
}

cPlWep0905::~cPlWep0905()
{
}

void cPlWep0905::Initialize()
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

void cPlWep0905::Release()
{
    commonRelease();
}

void cPlWep0905::r0_init()
{
    rno0 = PL_RNO0_MOVE;
    if (wepNo == 0)
        delay = 1;
    else
        delay = 1;
    Hide();
}

void cPlWep0905::r0_move()
{
    switch (rno1) {
    case R1_WAIT:
        Hide();
        alpha = ALPHA_OPAQUE;
        cParts::scale[0] = cParts::scale[1] = cParts::scale[2] = 1.0f;
        switch ((u32)parentPl->get_nowAttackType()) {
        case cPl::CPL_ATK_TYPE_RYUHA4:
            if (bunshinNo == 0)
                rno1 = R1_TYPHOON;
            break;
        case cPl::CPL_ATK_TYPE_RYUHA5:
            if (bunshinNo != 2) {
                rno1 = R1_BUNSHIN;
                copyVec(pos, parentPl->pos);
            }
            break;
        case cPl::CPL_ATK_TYPE_SP:
            rno1 = R1_SP;
            copyVec(pos, parentPl->pos);
            break;
        }
        break;
    case R1_BUNSHIN:
        r1_bunshin();
        break;
    case R1_SP:
        r1_sp();
        break;
    case R1_TYPHOON:
        r1_typhoon();
        break;
    }
    if (parentPl->rno1 == PL_RNO1_EVENT)
        Hide();
}

/* A double that fights beside the player: it repeats what the player does, one frame later. */
void cPlWep0905::r1_bunshin()
{
    switch (rno2) {
    case 0: /* hidden until frame 38 of the player's motion */
        Hide();
        if (bunshin_end_ck() == 1)
            return;
        if (parentPl->motion.motion[MOTION_HALF_0].frame >= 38.0f) {
            rno2++;
            motion.setMotion(motionPtr, MOT_BUNSHIN, NULL, 0, sequencePtr, MOT_BUNSHIN,
                             parentPl->motion.motion[MOTION_HALF_0].frame, 0.0f, 0);
            appX = 0.0f;
            appZ = 0.0f;
            ang[1] = parentPl->ang[1];
            appTimer = 10;
            appSpeed = 1.0f;
            appStep = 0;
            if (bunshinNo == 0) {
                effect_sys.emi_set(EFF_BUNSHIN, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_BUNSHIN_2, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        break;
    case 1: /* moves away from the player to its position */
        Show();
        if (bunshin_end_ck() == 1)
            return;
        if (motion.moveMotion() == _Motion::STATE_END) {
            rno2++;
            motion.setMotion(motionPtr, MOT_WAIT, NULL, 0, sequencePtr, MOT_WAIT, 0.0f, 0.0f, _Motion::FLAG_LOOP);
            posGetNo = 0;
            posSetNo = 0;
            posSetTimer = 0;
            for (u16 i = 0; i < MOT_DATA_MAX; i++)
                motData[i].timer = 0;
            preMotNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
        } else {
            f32 move;
            switch (appStep) {
            case 0: /* back */
                move = appSpeed / 8.0f;
                appSpeed -= move;
                if (appSpeed < 0.01f)
                    move = 0.01f;
                appZ -= move * 10.0f;
                if (appZ <= -10.0f) {
                    appTimer = 40;
                    appZ = -10.0f;
                    appStep++;
                }
                break;
            case 1: /* waits; the doubles split up at the end */
                if (--appTimer <= 0) {
                    appStep++;
                    appTimer = 3;
                    appSpeed = 1.0f;
                    if (bunshinNo == 1) {
                        effect_sys.emi_set(EFF_BUNSHIN, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                        effect_sys.emi_set(EFF_BUNSHIN_2, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                    }
                } else if (appTimer == 10 && bunshinNo == 0) {
                    VEC effPos;
                    VEC effAng;
                    copyVec(effPos, pos);
                    copyVec(effAng, ang);
                    effect_sys.emi_set(EFF_BUNSHIN_SPLIT, effPos, effAng, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                }
                break;
            case 2: /* to the side */
                move = appSpeed / 3.0f;
                appSpeed -= move;
                if (appSpeed < 0.01f)
                    move = 0.01f;
                if (wepNo != 0) {
                    appX += move * 10.0f;
                    if (appX >= 10.0f) {
                        appX = 10.0f;
                        appStep++;
                    }
                } else {
                    appX -= move * 10.0f;
                    if (appX <= -10.0f) {
                        appX = -10.0f;
                        appStep++;
                    }
                }
                break;
            }
        }
        set_app_kage_pos(appX, appZ);
        break;
    case 2: /* stores the first position of the player: one frame, as delay is 1 */
        Show();
        if (bunshin_end_ck() == 1)
            return;
        set_position();
        get_motion();
        set_motion();
        if (posGetNo == posSetNo)
            rno2++;
        motion.moveMotion();
        break;
    case 3: /* repeats the player until the special attack ends */
        Show();
        if (bunshin_end_ck() == 1)
            return;
        get_position();
        set_position();
        get_motion();
        set_motion();
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].seqFlag & SEQ_ATTACK)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    }
}

/* One of the three doubles around the player in the super combo */
void cPlWep0905::r1_sp()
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
        if (parentPl->motion.motion[MOTION_HALF_0].frame >= 45.0f) {
            rno2++;
            motion.setMotion(motionPtr, MOT_SP_COMBO_LOOP, NULL, 0, sequencePtr, MOT_SP_COMBO_LOOP, 0.0f, 0.0f,
                             _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
            ang[1] = parentPl->ang[1];
            spDist = 0.0f;
            spAng = bunshinNo * 120 - 180;
            copyVec(pos, parentPl->pos);
            effect_sys.emi_set(EFF_SP, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    case 1: /* the attack, moving away from the player */
        Show();
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].frame >= 14.0f)
            rno2++;
        else if (motion.motion[MOTION_HALF_0].oldFrame < 6.0f && motion.motion[MOTION_HALF_0].frame >= 6.0f)
            effect_sys.emi_set(EFF_SP_COMBO_HAND, NULL, NULL, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0,
                               0);
        spDist += 1.0f;
        set_sp_kage_pos(spAng, spDist);
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & SEQ_ATTACK_SP)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    case 2: /* the attack, until the player starts his last motion */
        Show();
        motion.moveMotion();
        if (parentPl->motion.motion[MOTION_HALF_0].motionNo == MOT_SP_COMBO_END) {
            rno2++;
            motion.setMotion(motionPtr, MOT_SP_COMBO_END_2, NULL, 0, sequencePtr, MOT_SP_COMBO_END_2, 0.0f, 0.0f, 0);
        }
        set_sp_kage_pos(spAng, spDist);
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & SEQ_ATTACK_SP)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    case 3: /* circles the player, farther and farther away */
        Show();
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].oldFrame < 19.0f && motion.motion[MOTION_HALF_0].frame >= 19.0f)
            effect_sys.eff_del(EFF_SP_COMBO_HAND, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_HAND_R)->worldMat, this, 0);
        if (motion.motion[MOTION_HALF_0].frame >= 28.0f) {
            rno2++;
            effect_sys.eff_del(EFF_SP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
        }
        spDist += 160.0f * 0.01f;
        spAng += 6;
        if (spAng >= 180)
            spAng -= 360;
        set_sp_kage_pos(spAng, spDist);
        seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & SEQ_ATTACK_SP)
            wepFlag |= WEP_FLAG_ATTACK;
        break;
    case 4: /* fades out from frame 40 on */
        motion.moveMotion();
        if (motion.motion[MOTION_HALF_0].frame >= 40.0f && motion.motion[MOTION_HALF_0].oldFrame < 40.0f)
            effect_sys.emi_set(EFF_SP_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (motion.motion[MOTION_HALF_0].frame >= 40.0f) {
            if (alpha > 4)
                alpha -= 4;
            else
                alpha = 0;
        }
        break;
    }
}

/* The whirlwind of the special attack 4; ownMotion: remaining time, ownMotionTime: counts the frames for its effects */
void cPlWep0905::r1_typhoon()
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
    case 1: /* hidden until frame 37 of the player's motion */
        Hide();
        if (typhoon_end_ck() == 1)
            return;
        if (parentPl->motion.motion[MOTION_HALF_0].frame >= 37.0f) {
            rno2++;
            ownMotion = 120;
            ownMotionTime = 0;
        }
        break;
    case 2: /* appears in front of the player */
        Show();
        rno2++;
        motion.setMotion(motionPtr, MOT_SP_COMBO_LOOP, NULL, 0, sequencePtr, MOT_SP_COMBO_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        set_typhoon_pos(parentPl->ang[1], 20.0f);
        effect_sys.emi_set(EFF_TYPHOON, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_TYPHOON_2, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        /* fall through */
    case 3: { /* the attack: moves straight ahead on the ground for 120 frames */
        Show();
        if (typhoon_end_ck() == 1)
            return;
        motion.moveMotion();
        if (--ownMotion <= 0) {
            rno2++;
            effect_sys.emi_set(EFF_TYPHOON_END, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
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
        if (ownMotionTime % 2 == 0) {
            effect_sys.emi_set(EFF_TYPHOON_3, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
            effect_sys.emi_set(EFF_TYPHOON_5, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (ownMotionTime % 25 == 0)
            effect_sys.emi_set(EFF_TYPHOON_4, NULL, NULL, getPartsPtr(0)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK,
                               0, 0);
        ownMotionTime++;
        ownMotionTime %= 50;
        break;
    }
    case 4: /* gets thinner */
        Show();
        if (typhoon_end_ck() == 1)
            return;
        cParts::scale[0] -= 0.3f;
        if (cParts::scale[0] <= 0.1f) {
            cParts::scale[0] = 0.1f;
            rno2++;
        }
        cParts::scale[2] = cParts::scale[0];
        break;
    case 5: /* gets lower and vanishes */
        Show();
        if (typhoon_end_ck() == 1)
            return;
        cParts::scale[1] -= 0.3f;
        if (cParts::scale[1] <= 0.0f) {
            rno1 = R1_WAIT;
            rno2 = 0;
            Hide();
            effect_sys.eff_del(EFF_TYPHOON, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(0)->worldMat, this, 0);
            effect_sys.eff_del(EFF_TYPHOON_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
            cParts::scale[1] = 0.0f;
            parentPl->ckPlFlagBits &= ~cPl09::CK_RYUHA4;
        }
        break;
    }
}

void cPlWep0905::attackPosScale(u32 no, VEC &, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        if (no == 0)
            work.range = 8.0f;
        break;
    }
}

/* Stores a motion that the player has started, in the first free slot; if none is free, in place of the waiting motion with
   the longest time left. A slip: with more than one slot that motion would be lost too when a later slot is free. */
void cPlWep0905::set_motion()
{
    int motionNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;

    if (preMotNo != motionNo) {
        u16 min = 0xFFFF;
        u16 i;
        for (i = 0; i < MOT_DATA_MAX; i++) {
            if (motData[i].timer <= 0) {
                motData[i].motionNo = motionNo;
                motData[i].flag = parentPl->motion.motion[MOTION_HALF_0].flag;
                motData[i].timer = delay;
                motData[i].field_0x09 = 0;
                break;
            }
            if (min != 0xFFFF) {
                if (motData[min].timer < motData[i].timer)
                    min = i;
            } else {
                min = i;
            }
        }
        if (i != 0) {
            motData[min].motionNo = motionNo;
            motData[min].flag = parentPl->motion.motion[MOTION_HALF_0].flag;
            motData[min].timer = delay;
            motData[min].field_0x09 = 0;
        }
    }
    preMotNo = motionNo;
}

/* Starts a stored motion when its delay is over. */
void cPlWep0905::get_motion()
{
    for (u16 i = 0; i < MOT_DATA_MAX; i++) {
        if (motData[i].timer > 0) {
            motData[i].timer--;
            if (motData[i].timer <= 0)
                motion.setMotion(motionPtr, motData[i].motionNo, NULL, 0, sequencePtr, motData[i].motionNo, 0.0f, 0.0f,
                                 motData[i].flag);
        }
    }
}

void cPlWep0905::set_position()
{
    if (--posSetTimer <= 0) {
        posSetTimer = 1;
        copyVec(posData[posSetNo].pos, parentPl->pos);
        posData[posSetNo].ang = parentPl->ang[1];
        posData[posSetNo].attackType = parentPl->get_nowAttackType();
        posData[posSetNo].attackStep = parentPl->get_attackStep() % 8;
        posSetNo = (posSetNo + 1) % delay;
    }
}

void cPlWep0905::get_position()
{
    if (--posGetTimer <= 0) {
        posGetTimer = 1;
        set_kage_pos(wepNo, posData[posGetNo].pos, posData[posGetNo].ang);
        posGetNo = (posGetNo + 1) % delay;
    }
}

/* Puts the double at base plus an offset to one side or the other and to -z. The offset does not turn with the direction of the player. */
void cPlWep0905::set_kage_pos(u8 no, f32 *base, f32 angle)
{
    VEC move;

    if (no == 0) {
        move[0] = -10.0f;
        move[1] = 0.0f;
        move[2] = -10.0f;
        move[3] = 1.0f;
    } else {
        move[0] = 10.0f;
        move[1] = 0.0f;
        move[2] = -10.0f;
        move[3] = 1.0f;
    }
    sceVu0ApplyMatrix(move, unitMat[0], move);
    capVu0AddVectorXYZ(pos, base, move);
    ang[1] = angle;
}

void cPlWep0905::set_app_kage_pos(f32 x, f32 z)
{
    VEC move;

    move[0] = x;
    move[1] = 0.0f;
    move[2] = z;
    move[3] = 1.0f;
    sceVu0ApplyMatrix(move, unitMat[0], move);
    capVu0AddVectorXYZ(pos, parentPl->pos, move);
}

void cPlWep0905::set_sp_kage_pos(s16 angle, f32 dist)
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

int cPlWep0905::bunshin_end_ck()
{
    if (parentPl->ck_PlFlag(cPl09::CK_RYUHA5) != 1) {
        if (rno2 != 0) {
            effect_sys.eff_del(EFF_BUNSHIN, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
            effect_sys.eff_del(EFF_BUNSHIN_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(0)->worldMat, this, 0);
            effect_sys.emi_set(EFF_BUNSHIN_END, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        rno1 = R1_WAIT;
        rno2 = 0;
        Hide();
        return 1;
    }
    return 0;
}

int cPlWep0905::typhoon_end_ck()
{
    if ((parentPl->plStatus & PL_STATUS_SP_COMBO) ||
        ((parentPl->plStatus & PL_STATUS_RYUHA) && parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_RYUHA5) ||
        (rno2 < 2 && (!(parentPl->plStatus & PL_STATUS_RYUHA) ||
                      parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_RYUHA4))) {
        rno1 = R1_WAIT;
        rno2 = 0;
        Hide();
        effect_sys.eff_del(EFF_TYPHOON, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(0)->worldMat, this, 0);
        effect_sys.eff_del(EFF_TYPHOON_2, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, worldMat, this, 0);
        parentPl->ckPlFlagBits &= ~cPl09::CK_RYUHA4;
        return 1;
    }
    return 0;
}

/* Puts the whirlwind on the floor, dist in front of the player in the direction angle, or at the wall if there is one
   before that. */
void cPlWep0905::set_typhoon_pos(f32 angle, f32 dist)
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
