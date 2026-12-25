/* A playable character, the player's or one of the AI: how he moves on the ground, along walls, in a jump and in a fall. */
#include "cObj.h"
#include "cPl.h"
#include "AtariCtrl.h"
#include "RoomBase.h"
#include "YsClip.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cRoom.h"
#include "cScenario.h"
#include "caplib.h"
#include "global.h"

/* Moves the character. A wall stops him or turns the move along it. */
void cPl::moveXZ(VEC &speed, VEC &turn)
{
    f32 rate = 1.0f;
    int blocked = 0;
    VEC move;
    VEC spd;
    VEC sideDir;
    MTX mat;
    plFlag &= ~PLFLG_KABE;
    wallFlag = 0;
    if (rno1 == PL_RNO1_RUN || (get_PlId() == LORD_KENSHIN && rno1 == PL_RNO1_RYUHA3)) {
        if (spStatFlag & SP_STAT_SPEED)
            rate = spStatSpeed;
        rate *= equipSpeedRate;
        if (rate >= 1.6f)
            rate = 1.6f;
    }
    capVu0ScaleVector(spd, speed, rate);

    f32 up = 5.0f; /* above the ground */
    f32 radius = kabe_r;
    f32 angle[] = { 0.0f, PI / 6.0f, -PI / 6.0f }; /* straight ahead and 30 degrees to both sides */
    VEC dir;
    VEC side;
    VEC from;
    VEC to;
    VEC hitPos;
    VEC normal;
    VEC along;
    VEC cross;
    u32 hit;

    copyVec(move, spd);
    f32 length = capVu0Length(spd);
    f32 dist = length + radius;
    capVu0NormalizeW(dir, spd);
    capVu0ScaleVector(dir, dir, dist);
    for (u16 i = 0; i < 3; i++) {
        u32 kind = ATARI_WALL_PL;
        u32 *poly;

        sceVu0RotMatrixY(mat, unitMat, angle[i]);
        sceVu0ApplyMatrix(sideDir, mat[0], spd);
        capVu0NormalizeW(sideDir, sideDir);
        capVu0ScaleVector(side, sideDir, dist);
        copyVec(from, pos);
        from[1] += up;
        capVu0AddVectorXYZ(to, from, side);
        if (Scenario && (emflg & EMFLG_PL_SELF)) {
            poly = cAD.HitCheck(hit, from, to, ATARI_WALL_PL, 0, 0x800000, &Scenario->get_FlagObj()->num, (cObj **)Scenario->get_FlagObj()->mdl);
        } else {
            kind = ATARI_WALL;
            poly = cAD.HitCheck(hit, from, to, kind, 0, 0, NULL, NULL);
        }
        if (hit) {
            plFlag |= PLFLG_KABE;
            cAD.getFlag(poly, 0, wallFlag);
            cAD.getKoten(poly, 0, hitPos);
            cAD.getHosen(poly, 0, normal);
            /* along: the direction along the wall, the side to which he moves already */
            capVu0NormalizeW(along, dir);
            along[1] = normal[1] = 0.0f;
            sceVu0OuterProduct(cross, normal, along);
            sceVu0UnitMatrix(mat);
            if (cross[1] >= 0.0f)
                sceVu0RotMatrixY(mat, mat, PI / 2.0f);
            else
                sceVu0RotMatrixY(mat, mat, -PI / 2.0f);
            sceVu0ApplyMatrix(along, mat[0], normal);
            capVu0NormalizeW(along, along);
            capVu0ScaleVector(along, along, dist);
            capVu0ScaleVector(to, normal, radius);
            capVu0AddVectorXYZ(to, hitPos, to);
            capVu0AddVectorXYZ(to, to, along);
            cAD.HitCheck(hit, from, to, kind, 0, 0, NULL, NULL);
            if (hit) {
                blocked = 1; /* a second wall */
            } else {
                capVu0SubVectorXYZ(along, to, from);
                capVu0NormalizeW(along, along);
                f32 wallDir = getWorldDirY(normal);
                f32 diff = ABS(Adjust_theta(ang[1] - wallDir));

                diff = 1.0f - diff / PI; /* the more directly he faces the wall, the slower */
                capVu0ScaleVector(along, along, length * diff);
                copyVec(move, along);
                if (move[0] < 1e-8f && move[0] > -1e-8f)
                    move[0] = 0.0f;
                if (move[2] < 1e-8f && move[2] > -1e-8f)
                    move[2] = 0.0f;
            }
            break;
        }
    }
    if (!blocked)
        motion.addNullMove(move, turn);
    if (!check_EmPl()) {
        u32 stop = cCockpit_Stop::STOP_NONE;

        if (wallFlag & ATARI_BATTLE_END)
            stop = cCockpit_Stop::STOP_NO_WAY;
        Game.get_pRoom()->pCockpit->stopPicture.setPop(stop);
    }
}

/* The height: jump, fall or ground; also the height of the shadow. */
void cPl::moveY()
{
    VEC from;
    VEC to;
    VEC hitPos;
    u32 hit;

    plFlag &= ~PLFLG_GROUND;
    emBaseFlg &= ~EMBASEFLG_GROUND;
    if (plFlag & PLFLG_UMA) {
        plFlag |= PLFLG_GROUND;
        emBaseFlg |= EMBASEFLG_GROUND;
        return;
    }
    if (!(plStatus & PL_STATUS_NO_MOVE_Y)) {
        if (plFlag & PLFLG_AIR) {
            if (speedY > 0.0f)
                plStatus |= PL_STATUS_JUMP_U;
            else
                plStatus |= PL_STATUS_JUMP_D;
            if (plStatus & PL_STATUS_JUMP_U)
                moveY_jumpU();
            else
                moveY_jumpD();
        } else {
            moveY_ground();
        }
    }
    from = pos;
    to = pos;
    from[1] += 20.0f;
    to[1] -= FLOOR_DEPTH;
    u32 *poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        kageY = hitPos[1];
    }
}

void cPl::moveY_jumpU()
{
    if (!motStopTimer) {
        pos[1] += speedY;
        speedY -= gravity;
    }
    if (moveY_jumpU_sub()) {
        plStatus &= ~PL_STATUS_JUMP_U;
        plStatus |= PL_STATUS_JUMP_D;
    }
}

/* Returns 1 when the fall starts. */
int cPl::moveY_jumpU_sub()
{
    VEC from;
    VEC to;
    VEC hitPos;
    u32 hit;
    u32 *poly;

    from = pos;
    to = pos;
    from[1] = oldPos[1];
    to[1] += height;
    poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        if (hitPos[1] <= pos[1] + height)
            moveY_Ceil_proc(poly);
    }
    from = pos;
    to = pos;
    from[1] += 10.0f;
    to[1] -= FLOOR_DEPTH;
    poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        if (hitPos[1] >= pos[1])
            pos[1] = hitPos[1];
    }
    if (speedY <= 0.0f)
        return 1;
    return 0;
}

/* Slides along a ceiling. */
void cPl::moveY_Ceil_proc(u32 *poly)
{
    VEC normal;
    VEC slide;
    VEC from;
    VEC to;
    VEC hitPos;
    u32 hit;
    f32 speed = speedY;

    if (speed <= 0.0f)
        return;
    cAD.getHosen(poly, 0, normal);
    capVu0NormalizeW(normal, normal);
    if (normal[1] < 0.0f)
        normal[1] += 1.0f;
    capVu0ScaleVector(slide, normal, speed);
    capVu0AddVectorXYZ(from, pos, slide);
    copyVec(to, from);
    to[1] = pos[1] + height;
    u32 *hitPoly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(hitPoly, 0, hitPos);
        copyVec(pos, hitPos);
        pos[1] = hitPos[1] - height;
    } else {
        copyVec(pos, from);
    }
}

void cPl::moveY_jumpD()
{
    if (!motStopTimer) {
        pos[1] += speedY;
        speedY -= gravity;
    }
    moveY_jumpD_sub();
}

/* Returns 1 when he is on the ground, and also when there is none below him. */
int cPl::moveY_jumpD_sub()
{
    VEC from;
    VEC to;
    VEC hitPos;
    u32 hit;

    if (plStatusOld & PL_STATUS_FALL)
        plStatus |= PL_STATUS_FALL;
    from = pos;
    to = pos;
    from[1] = oldPos[1] + 5.0f;
    to[1] -= FLOOR_DEPTH;
    u32 *poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        groundY = hitPos[1];
        if (pos[1] - hitPos[1] < 0.0f) {
            pos[1] = hitPos[1];
            if (plStatus & PL_STATUS_ATTACK)
                plStatus |= PL_STATUS_ATTACK_END;
            cAD.getFlag(poly, 0, floorFlag);
            if (floorFlag & ATARI_WALL_PL) {
                moveY_noride_proc(poly);
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        if (plStatus & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
    }
    plFlag |= PLFLG_GROUND;
    emBaseFlg |= EMBASEFLG_GROUND;
    if (plStatusOld & PL_STATUS_FALL) {
        plFlag &= ~PLFLG_AIR;
        plStatus &= ~PL_STATUS_FALL;
    }
    return 1;
}

/* Keeps him on the floor. Without a floor within 5 below him, or if that floor also counts as a wall, he starts to fall.
   If there is no floor at all, he stays at his height. */
void cPl::moveY_ground()
{
    VEC from;
    VEC to;
    VEC hitPos;
    u32 hit;
    u32 *poly;

    from = pos;
    to = pos;
    from[1] += 25.0f;
    to[1] -= FLOOR_DEPTH;
    if (Scenario && (emflg & EMFLG_PL_SELF))
        poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0x800000, &Scenario->get_FlagObj()->num, (cObj **)Scenario->get_FlagObj()->mdl);
    else
        poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        if (pos[1] - hitPos[1] < 5.0f) {
            cAD.getFlag(poly, 0, floorFlag);
            if (floorFlag & ATARI_WALL_PL) {
                moveY_ground_to_jumpD(hitPos[1]);
            } else {
                plFlag |= PLFLG_GROUND;
                emBaseFlg |= EMBASEFLG_GROUND;
                pos[1] = hitPos[1];
            }
        } else {
            moveY_ground_to_jumpD(hitPos[1]);
        }
    } else {
        plFlag |= PLFLG_GROUND;
        emBaseFlg |= EMBASEFLG_GROUND;
    }
}

/* Whether he keeps his action when the ground is gone. */
static inline int isFallAttack(cPl *pl)
{
    int ret = 0;

    if (pl->plStatus & (PL_STATUS_H_ATK_LAND | PL_STATUS_DM))
        ret = 1;
    else if ((u32)pl->nowAttackType <= cPl::CPL_ATK_TYPE_SP)
        ret = (u32)pl->nowAttackType >= cPl::CPL_ATK_TYPE_RYUHA0;
    return ret;
}

void cPl::moveY_ground_to_jumpD(f32 y)
{
    if (isFallAttack(this)) {
        plFlag |= PLFLG_AIR;
        plStatus |= PL_STATUS_FALL;
        speedY = 0.0f;
        gravity = gravityDef;
    } else {
        rno1 = PL_RNO1_JUMP_D;
        kakkuNum = 1;
        rno2 = 0;
        gravity = gravityDef;
        speedY = gravityDef * 4.0f;
    }
}

/* Slides down a polygon that is a wall for the player. */
void cPl::moveY_noride_proc(u32 *poly)
{
    VEC normal;
    VEC slide;
    VEC to;
    VEC from;
    VEC hitPos;
    u32 hit;
    f32 speed = speedY;

    if (speed >= 0.0f)
        return;
    speed = -speed;
    cAD.getHosen(poly, 0, normal);
    capVu0NormalizeW(normal, normal);
    if (normal[1] > 0.0f)
        normal[1] += -1.0f;
    capVu0ScaleVector(slide, normal, speed);
    capVu0AddVectorXYZ(to, pos, slide);
    copyVec(from, to);
    from[1] = pos[1];
    u32 *hitPoly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(hitPoly, 0, hitPos);
        copyVec(pos, hitPos);
    } else {
        copyVec(pos, to);
    }
}

void cPl::setJump()
{
    plFlag |= PLFLG_AIR;
    plStatus &= ~PL_STATUS_FALL;
    plStatusOld &= ~PL_STATUS_FALL;
}
