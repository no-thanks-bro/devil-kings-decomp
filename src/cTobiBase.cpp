#include "cTobiBase.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cEmBase.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cPl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "global.h"
#include "include_asm.h"
#include "libc.h"
#include "sub.h"
#include "YsClip.h"

/* The numbers of what is shot, eEmId */
enum
{
    EM_ID_TAMA_IWA = 0x3BD,      /* GUESS */
    EM_ID_TAMA_BIGARROW = 0x3C3, /* GUESS */
    EM_ID_TAMA_KUNAI = 0x3D0     /* GUESS */
};

/* What stops a shot, for cAtariData */
enum
{
    ATARI_TAMA_0 = 0x2000000,
    ATARI_TAMA_1 = 0x200000,
    ATARI_TAMA_2 = 0x100000
};

/* The effects */
enum
{
    ROOM_NO_DARK_ARROW = 10, /* here the burning arrows are dark */
    EFF_BIGARROW_TAME = 0x14C,
    EFF_BIGARROW_FULL = 0x18A,
    EFF_KUNAI_DARK = 0x285,
    EFF_KUNAI = 0x287,
    EFF_IWA_SMOKE = 0x7,
    EFF_BROKEN = 0x1E, /* it was struck down */
    EFF_BAKUHATU_GROUND = 0x108,
    EFF_BAKUHATU = 0x109,
    EFF_IWA_BROKEN = 0x17C,
    EFF_IWA_GROUND = 0x192,
    EFF_IWA_WATER = 0x1AA /* GUESS */
};

/* The sounds */
enum
{
    SE_BAKUHATU = 0xD2,
    SE_IWA = 0xD4
};

void cTobiBase::Initialize()
{
}

void cTobiBase::Main()
{
}

void cTobiBase::Release()
{
}

INCLUDE_ASM(Init__9cTobiBaseP6cEnemyUc);

void cTobiBase::Shot_Init(TOBI_ATTACK_DATA &data, MTX to, cEnemy *em, u8 kind)
{
    state = STATE_SHOT;
    atk = data.atk;
    shotKind = kind;
    atk.range = atkRange;
    set_ShotPos(&data.mat, to);
    if (to) {
        hasTarget = 1;
        copyVec(targetPos, to[0]);
    } else {
        hasTarget = 0;
    }
    target = em;
    isHoming = 0;
    moveStep = 0;
}

int cTobiBase::Move()
{
    switch (state) {
    case STATE_STANDBY:
        alpha = owner->alpha;
        PartsWorldCalc();
        switch (getId()) {
        case EM_ID_TAMA_IWA:
            cParts::scale[0] += 0.02f;
            if (cParts::scale[0] >= 1.0f)
                cParts::scale[0] = 1.0f;
            cParts::scale[2] = cParts::scale[1] = cParts::scale[0];
            break;
        case EM_ID_TAMA_BIGARROW:
            if (owner->motion.motion[MOTION_HALF_0].motionNo == 0x83) {
                if (--timer <= 0) {
                    timer = 5;
                    effect_sys.emi_set(EFF_BIGARROW_TAME, NULL, NULL, (MTX *)this, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
                if (dynamic_cast<cPl *>(owner)->tameSeTime) {
                    effTimer %= 4;
                    if (effTimer == 0)
                        effect_sys.emi_set(EFF_BIGARROW_FULL, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                    effTimer++;
                }
            }
            break;
        case EM_ID_TAMA_KUNAI:
            if (!((cEnemyHuman *)owner)->hideOld) {
                bool isHide = ((cEnemyHuman *)owner)->hide;
                if (isHide == 1) {
                    if (Game.get_roomNo() == ROOM_NO_DARK_ARROW)
                        effect_sys.eff_del(EFF_KUNAI_DARK, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
                    else
                        effect_sys.eff_del(EFF_KUNAI, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
                }
            } else if (!((cEnemyHuman *)owner)->hide) {
                if (Game.get_roomNo() == ROOM_NO_DARK_ARROW)
                    effect_sys.emi_set(EFF_KUNAI_DARK, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                else
                    effect_sys.emi_set(EFF_KUNAI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
            break;
        }
        break;
    case STATE_SHOT:
        state = STATE_FLY;
        ShotInitSub();
        break;
    case STATE_FLY:
        hitWall = 0;
        if (Move_Base()) {
            if (yarare)
                freeYarareAtWork();
            return 1;
        }
        break;
    }
    return 0;
}

INCLUDE_ASM(ShotInitSub__9cTobiBase);

void cTobiBase::set_ShotPos(MTX *mat, MTX to)
{
    if (!to) {
        Tobi_SetPos(*mat);
        if (moveKind == MOVE_PARABOLA || moveKind == MOVE_IWA || moveKind == MOVE_BOMB_DROP) {
            speedXZ = syosoku * cosf(-ang[0]);
            speedY = syosoku * sinf(-ang[0]);
        }
    } else if (moveKind == MOVE_HOMING || moveKind == MOVE_PL07_BIGARROW) {
        Tobi_SetPos(*mat);
    } else if (moveKind != MOVE_TAIKI) {
        Tobi_SetTargetPos(*mat, to[0]);
    }
    copyVec(startPos, pos);
}

void cTobiBase::detach_SetPos()
{
    capVu0UnitVector(pos);
    capVu0UnitVector(ang);
    PartsWorldCalc();
    detachParent();

    f32 (*to)[4] = hasTarget ? &targetPos : NULL;
    set_ShotPos((MTX *)getWMat2(), to);
    PartsWorldCalc();
}

int cTobiBase::Move_Base()
{
    switch (moveKind) {
    case MOVE_PARABOLA:
        return Parabola_move();
    case MOVE_STRAIGHT:
        return Straight_move();
    case MOVE_TAIKI:
        return Taiki_move();
    case MOVE_IWA:
        return Iwa_move();
    case MOVE_PL07_BIGARROW:
        return Pl07_bigarrow_move();
    case MOVE_PL07_LIGHTNING:
        return Pl07_lightning_move();
    case MOVE_HOMING:
        return Homing_move();
    case MOVE_KANTSU:
        return Kantsu_move();
    case MOVE_DROP:
        return Drop_move();
    case MOVE_TAIHO:
        return Taiho_move();
    case MOVE_XAVI:
        return Xavi_move();
    case MOVE_DENJIN:
        return Denjin_move();
    case MOVE_BOMB_DROP:
        return Bomb_Drop_move();
    case MOVE_SENKO:
        return Senko_move();
    case MOVE_ARROWRAIN:
        return Arrowrain_move();
    case MOVE_NINBOMB:
        return NinBomb_move();
    case MOVE_PL08_SNOWBALL:
        return Pl08_snowball_move();
    case MOVE_HADOUKEN:
        return Hadouken_move();
    case MOVE_OFFENCE:
        return Offence_move();
    case MOVE_PL08_JSB:
        return Pl08_jsb_move();
    case MOVE_PL08_SNOWMAN:
        return Pl08_snowman_move();
    case MOVE_PL14_HAWK:
    case MOVE_PL14_HAWK_2:
        return Pl14_hawk_move();
    case MOVE_SENBON:
        return Senbon_move();
    case MOVE_PL01_L2ATK:
        return Pl01_l2atk_move();
    }
    return 0;
}

void cTobiBase::TB_del_eff()
{
    switch (getId()) {
    case EM_ID_TAMA_TOP:
        effect_sys.eff_del(0xB0, 0, partsMat(getPartsPtr(PARTS_ROOT)), NULL, 0);
        break;
    case EM_ID_TAMA_TOP + 1:
        effect_sys.eff_del(0x56, 0, partsMat(getPartsPtr(PARTS_ROOT)), NULL, 0);
        break;
    case EM_ID_TAMA_IWA:
        if (!moveStep)
            effect_sys.eff_del(0x155, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_BIGARROW:
        effect_sys.eff_del(atk.no + 0x144, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        effect_sys.eff_del(0x18A, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_TOP + 11:
        if (!moveStep) {
            effect_sys.eff_del(0x14F, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
            effect_sys.eff_del(0x150, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        } else {
            effect_sys.eff_del(0x151, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        }
        break;
    case EM_ID_TAMA_TOP + 12:
        if (shotKind)
            effect_sys.eff_del(0x235, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        else
            effect_sys.eff_del(0x145, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_TOP + 13:
        effect_sys.eff_del(0x182, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_TOP + 14:
        effect_sys.eff_del(atk.no + 0x144, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_TOP + 15:
        effect_sys.eff_del(0x69, 0, partsMat(this), this, 0);
        break;
    case EM_ID_TAMA_TOP + 17:
        effect_sys.eff_del(0x21, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        effect_sys.eff_del(0x83, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_TOP + 20:
        effect_sys.eff_del(0x145, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_KUNAI:
        if (Game.get_roomNo() == ROOM_NO_DARK_ARROW)
            effect_sys.eff_del(EFF_KUNAI_DARK, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        else
            effect_sys.eff_del(EFF_KUNAI, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_TOP + 29:
        effect_sys.eff_del(0x414, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_TOP + 30:
        effect_sys.eff_del(0x4D4, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_TOP + 33:
        effect_sys.eff_del(0x4F3, 0, partsMat(getPartsPtr(PARTS_ROOT)), NULL, 0);
        break;
    }
}

int cTobiBase::check_damage()
{
    if (!yarare)
        return 0;
    return isDamaged() != 0;
}

void cTobiBase::CalculateAngle_mat(f32 *out, MTX mat)
{
    out[0] = atan2f(sqrtf(mat[2][0] * mat[2][0] + mat[2][2] * mat[2][2]), mat[2][1]) - PI / 2;
    out[1] = atan2f(mat[2][0], mat[2][2]);
    if (mat[1][1] < 0.0f) {
        if (out[0] < 0.0f)
            out[0] = -PI - out[0];
        else
            out[0] = PI - out[0];
        out[1] += PI;
    }
    out[0] = Adjust_theta(out[0]);
    out[1] = Adjust_theta(out[1]);
}

void cTobiBase::CalculateAngle(f32 x, f32 y, f32 z)
{
    ang[0] = -atan2f(y, sqrtf(x * x + z * z));
    ang[1] = atan2f(x, z);
    if (ang[0] > PI / 2)
        ang[0] = PI - ang[0];
    else if (ang[0] < -PI / 2)
        ang[0] = -PI - ang[0];
    ang[0] = Adjust_theta(ang[0]);
    ang[1] = Adjust_theta(ang[1]);
}

void cTobiBase::Tobi_SetPos(MTX mat)
{
    VEC center = {0.0f, 0.0f, 0.0f, 1.0f};

    sceVu0ApplyMatrix(pos, mat[0], center);
    CalculateAngle(mat[2][0], mat[2][1], mat[2][2]);
}

void cTobiBase::Tobi_SetTargetPos(MTX mat, f32 *to)
{
    VEC dir = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 up = 0.0f;

    sceVu0ApplyMatrix(pos, mat[0], dir);
    capVu0SubVectorXYZ(dir, to, pos);
    if (dir[0] == 0.0f && dir[2] == 0.0f) {
        speedY = syosoku;
        if (getId() == EM_ID_FLY_SHOT)
            ang[0] = -PI / 2;
        else
            ang[0] = PI / 2;
        ang[1] = 0.0f;
        ang[2] = 0.0f;
        ang[3] = 1.0f;
        return;
    }
    if (moveKind == MOVE_PARABOLA || moveKind == MOVE_IWA || moveKind == MOVE_BOMB_DROP || moveKind == MOVE_PL08_SNOWMAN)
        up = capVu0Length(dir) / syosoku * 0.5f * gravity;
    CalculateAngle(dir[0], dir[1], dir[2]);
    if (moveKind == MOVE_PARABOLA || moveKind == MOVE_IWA || moveKind == MOVE_BOMB_DROP || moveKind == MOVE_PL08_SNOWMAN) {
        speedXZ = syosoku * cosf(-ang[0]);
        speedY = syosoku * sinf(-ang[0]) + up;
    }
}

int cTobiBase::CheckDistance(f32 *a, f32 *b, f32 dist)
{
    VEC diff;

    capVu0SubVectorXYZ(diff, a, b);
    if (capVu0Length(diff) < dist)
        return 1;
    return 0;
}

void cTobiBase::Tobi_move()
{
    MTX rot;
    VEC move = {0.0f, 0.0f, 0.0f, 1.0f};

    move[2] = syosoku;
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixX(rot, rot, ang[0]);
    sceVu0RotMatrixY(rot, rot, ang[1]);
    sceVu0ApplyMatrix(move, rot[0], move);
    capVu0AddVectorXYZ(pos, pos, move);
}

void cTobiBase::Tobi_move(f32 *out, f32 *from, f32 *step, f32 *angle, f32 up)
{
    MTX rot;
    VEC move = {0.0f, 0.0f, 0.0f, 1.0f};

    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixX(rot, rot, angle[0]);
    sceVu0RotMatrixY(rot, rot, angle[1]);
    sceVu0ApplyMatrix(move, rot[0], step);
    capVu0AddVectorXYZ(out, from, move);
    if (up != 0.0f)
        out[1] += up;
}

void cTobiBase::Tobi_parabola_move()
{
    MTX rot;
    VEC move = {0.0f, 0.0f, 0.0f, 1.0f};

    move[2] = speedXZ;
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixY(rot, rot, ang[1]);
    sceVu0ApplyMatrix(move, rot[0], move);
    capVu0AddVectorXYZ(pos, pos, move);
    pos[1] += speedY;
    ang[0] = -atan2f(speedY, speedXZ);
    speedY -= gravity;
}

int cTobiBase::Tobi_AtkCk()
{
    return Tobi_AtkCk_Sub(pos, oldPos);
}

int cTobiBase::Tobi_AtkCk_Sub(f32 *start, f32 *end)
{
    return Attack_ck_tama(*this, owner, start, end, atk) != 0;
}

int cTobiBase::Tobi_UpDown_AtkCk(f32 *height, u16 num)
{
    VEC offset;
    VEC to;

    for (u16 i = 0; i < num; i++) {
        offset[0] = offset[2] = 0.0f;
        offset[1] = height[i];
        offset[3] = 1.0f;
        sceVu0ApplyMatrix(to, worldMat[0][0], offset);
        if (Tobi_AtkCk_Sub(to, to) == 1)
            return 1;
    }
    return 0;
}

int cTobiBase::Tobi_Pl07BigArrow_AtkCk()
{
    f32 depth[2] = {0.0f, 10.0f};
    VEC offset;
    VEC to;
    VEC old;

    for (u16 i = 0; i < 2; i++) {
        offset[0] = offset[1] = 0.0f;
        offset[2] = depth[i];
        offset[3] = 1.0f;
        sceVu0ApplyMatrix(old, get_oldWMat()[0], offset);
        sceVu0ApplyMatrix(to, worldMat[0][0], offset);
        if (Tobi_AtkCk_Sub(to, old) == 1)
            return 1;
    }
    return 0;
}

int cTobiBase::Tobi_Pl07Lightning_AtkCk()
{
    VEC offset;
    VEC to;
    VEC old;

    for (u16 i = 0; i < 2; i++) {
        offset[0] = offset[2] = 0.0f;
        offset[1] = atk.range * i + atk.range * 0.5f;
        offset[3] = 1.0f;
        sceVu0ApplyMatrix(old, get_oldWMat()[0], offset);
        sceVu0ApplyMatrix(to, worldMat[0][0], offset);
        if (Tobi_AtkCk_Sub(to, old) == 1)
            return 1;
    }
    return 0;
}

int cTobiBase::Tobi_ScrCk(f32 *old)
{
    if (getId() == EM_ID_TAMA_TOP || getId() == EM_ID_TAMA_TOP + 33) {
        if ((u32)Game.get_pRoom()->gameFrameCnt % 2 == 1 && uniqueId % 2)
            return 0;
    }

    u32 kind = 0;
    switch (wallKind) {
    case WALL_0:
        kind = ATARI_TAMA_0;
        break;
    case WALL_1:
        kind = ATARI_TAMA_1;
        break;
    case WALL_2:
        kind = ATARI_TAMA_2;
        break;
    }
    if (wallKind != WALL_NONE) {
        u32 hit;
        u32 *poly = cAD.HitCheck(hit, old, pos, kind, 0, 0, NULL, NULL);
        if (hit) {
            VEC point;
            cAD.getKoten(poly, 0, point);
            hitWall = 1;
            copyVec(pos, point);
            cAD.getFlag(poly, 0, hitFlag);
            return 1;
        }
    }
    return !CheckDistance(pos, startPos, maxDist);
}

int cTobiBase::Tobi_EndCk(f32 *old)
{
    if (Tobi_AtkCk() == 1 || Tobi_ScrCk(old) == 1) {
        TB_del_eff();
        return 1;
    }
    return 0;
}

int cTobiBase::Parabola_move()
{
    VEC old;

    copyVec(old, pos);
    if (check_damage()) {
        effect_sys.emi_set(EFF_BROKEN, (*partsMat(getPartsPtr(PARTS_ROOT)))[3], NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        TB_del_eff();
        return 1;
    }
    capVu0AddVectorXYZ(pos, pos, move);
    pos[1] += speedY;
    ang[0] = -atan2f(speedY, speedXZ);
    speedY -= gravity;
    PartsWorldCalc();
    if (Tobi_EndCk(old) == 1)
        return 1;
    return 0;
}

int cTobiBase::Straight_move()
{
    VEC old;

    copyVec(old, pos);
    if (check_damage()) {
        effect_sys.emi_set(EFF_BROKEN, (*partsMat(getPartsPtr(PARTS_ROOT)))[3], NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        TB_del_eff();
        return 1;
    }
    Tobi_move();
    PartsWorldCalc();
    if (Tobi_EndCk(old) == 1) {
        TB_del_eff();
        return 1;
    }
    return 0;
}

int cTobiBase::Taiki_move()
{
    Hide();
    if (getId() == EM_ID_TAMA_TOP + 32) {
        if (shotKind == 0) {
            f32 height[4] = {0.0f, 12.0f, 24.0f, 36.0f};
            Tobi_UpDown_AtkCk(height, 4);
        } else {
            Tobi_AtkCk();
        }
    } else {
        Tobi_AtkCk();
    }
    PartsWorldCalc();
    if (--timer <= 0) {
        TB_del_eff();
        return 1;
    }
    return 0;
}

INCLUDE_ASM(Iwa_move__9cTobiBase);

int cTobiBase::Pl07_bigarrow_move()
{
    VEC old;

    copyVec(old, pos);
    switch (moveStep) {
    case 0:
        {
            VEC to;
            int isAim = 0;

            copyVec(old, pos);
            if (isHoming) {
                if (target) {
                    if (target->isEmDie() || (*target->getEmflg() & EMFLG_EVENT))
                        target = NULL;
                    if (target) {
                        isAim = 1;
                        copyVec(to, target->pos);
                        to[1] += 5.0f;
                    }
                }
            } else {
                isAim = 1;
                copyVec(to, targetPos);
            }
            if (isAim) {
                VEC dir;
                VEC from;
                VEC at;

                ang[1] = Adjust_theta(ang[1] + Adjust_theta(Adjust_theta(getWorldDirY2(pos, to)) - ang[1]) / 6.0f);
                copyVec(from, pos);
                copyVec(at, to);
                dir[0] = -(at[1] - from[1]);
                from[1] = at[1] = 0.0f;
                dir[2] = capVu0LengthAB(from, at);
                ang[0] = Adjust_theta(ang[0] + Adjust_theta(Adjust_theta(getWorldDirY(dir)) - ang[0]) / 12.0f);
            }
        }
        Tobi_move();
        motion.moveMotion();
        PartsWorldCalc();
        if (--timer <= 0 || Tobi_Pl07BigArrow_AtkCk() == 1 || Tobi_ScrCk(old) == 1) {
            TB_del_eff();
            timer = 10;
            moveStep++;
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 30.0f, (cPl::CPL_ATK_TYPE)atk.type, 3, atk.hitNum);
            atkRange = atk.range;
            {
                VEC effPos = {0.0f, 0.0f, 0.0f, 1.0f};
                VEC effAng = {0.0f, 0.0f, 0.0f, 1.0f};
                MTX rot;

                sceVu0RotMatrixY(rot, unitMat, ang[1]);
                sceVu0ApplyMatrix(effPos, rot[0], effPos);
                capVu0AddVectorXYZ(effPos, pos, effPos);
                effect_sys.emi_set(0x156, effPos, effAng, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
            SndSE.seReq3D(EmCtrl.dmSeBankNo, 0x36, pos, 0, 0, 0, 0);
        }
        break;
    case 1:
        Hide();
        Tobi_AtkCk();
        PartsWorldCalc();
        if (--timer <= 0) {
            TB_del_eff();
            return 1;
        }
        break;
    }
    return 0;
}

INCLUDE_ASM(Pl07_lightning_move__9cTobiBase);

int cTobiBase::Homing_move()
{
    VEC to;
    VEC old;

    copyVec(old, pos);
    int isAim = 0;
    if (isHoming) {
        if (target) {
            if (target->isEmDie() || !(*target->getEmflg() & EMFLG_ON_MAT_KEEP))
                target = NULL;
            if (target) {
                isAim = 1;
                copyVec(to, target->pos);
                to[1] += 5.0f;
            }
        }
    } else {
        isAim = 1;
        copyVec(to, targetPos);
    }
    if (isAim) {
        VEC dir;
        VEC from;
        VEC at;

        ang[1] = Adjust_theta(ang[1] + Adjust_theta(Adjust_theta(getWorldDirY2(pos, to)) - ang[1]) / 6.0f);
        copyVec(from, pos);
        copyVec(at, to);
        dir[0] = -(at[1] - from[1]);
        from[1] = at[1] = 0.0f;
        dir[2] = capVu0LengthAB(from, at);
        ang[0] = Adjust_theta(ang[0] + Adjust_theta(Adjust_theta(getWorldDirY(dir)) - ang[0]) / 12.0f);
    }
    Tobi_move();
    PartsWorldCalc();
    return Tobi_EndCk(old) == 1;
}

int cTobiBase::Kantsu_move()
{
    VEC old;

    copyVec(old, pos);
    Tobi_move();
    PartsWorldCalc();
    if (getId() == EM_ID_TAMA_TOP + 14) {
        f32 height[2] = {2.0f, -2.0f};
        Tobi_UpDown_AtkCk(height, 2);
    } else {
        Tobi_AtkCk();
    }
    if (Tobi_ScrCk(old) == 1) {
        if (getId() == EM_ID_TAMA_TOP + 13) {
            VEC effPos;
            VEC effAng;

            effAng[0] = 0.0f;
            effAng[1] = ang[1];
            effAng[2] = 0.0f;
            effAng[3] = 1.0f;
            for (u16 i = 0; i < 3; i++) {
                copyVec(effPos, pos);
                if (i != 0) {
                    effPos[0] += (int)(GameRnd() % 50 - 25) / 10.0f * 10.0f;
                    effPos[2] += (int)(GameRnd() % 50 - 25) / 10.0f * 10.0f;
                }
                effect_sys.emi_set(0x183, effPos, effAng, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
        }
        TB_del_eff();
        return 1;
    }
    return 0;
}

int cTobiBase::Drop_move()
{
    VEC old;
    VEC step = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX rot;
    VEC now;

    copyVec(old, pos);
    switch (rno2) {
    case 0:
        pos[1] += syosoku;
        if (pos[1] < targetPos[1]) {
            pos[1] = targetPos[1];
            syosoku = 0.0f;
            rno2++;
            count = 0;
        } else {
            syosoku -= 0.18f;
        }
        PartsWorldCalc();
        break;
    case 1:
        if (ang[0] < -PI) {
            ang[0] = -PI;
            count = 0;
            rno2++;
        } else {
            ang[0] -= 0.15f;
        }
        copyVec(now, pos);
        step[2] = 2.01f;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixX(rot, rot, ang[0]);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(step, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, step);
        PartsWorldCalc();
        copyVec(pos, now);
        break;
    case 2:
        if (count == 0)
            copyMtx(getWMat2(), get_oldWMat());
        if (count > 20)
            rno2++;
        count++;
        break;
    case 3:
        if (alpha > 16) {
            alpha -= 16;
            break;
        }
        return 1;
    }
    return 0;
}

int cTobiBase::NinBomb_move()
{
    VEC old;
    VEC step = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX rot;
    VEC now;

    copyVec(old, pos);
    switch (rno2) {
    case 0:
        pos[1] += syosoku;
        if (pos[1] < targetPos[1]) {
            pos[1] = targetPos[1];
            syosoku = 0.0f;
            rno2++;
            count = 0;
        } else {
            syosoku -= 0.18f;
        }
        PartsWorldCalc();
        break;
    case 1:
        if (ang[2] < -PI) {
            ang[2] = -PI;
            count = 0;
            rno2++;
        } else {
            ang[0] -= 0.15f;
        }
        copyVec(now, pos);
        step[0] = 0.1f;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0RotMatrixZ(rot, rot, ang[2]);
        sceVu0ApplyMatrix(step, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, step);
        PartsWorldCalc();
        break;
    case 2:
        Bomb_line_move();
        if (count > 40)
            rno2++;
        count++;
        break;
    case 3:
        Bomb_atk(pos, atk.power, 20.0f, ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_HINOTAMA);
        return 1;
    }
    return 0;
}

void cTobiBase::Bomb_line_move()
{
    MTX rot;
    VEC axis;
    VEC center;
    MTX inv;
    cParts *line = getPartsPtr(1);
    cParts *oya = line->parent;

    copyVec(axis, line->getWMat2()[0]);
    Make_RotMat(rot, axis, unitVec, 0.01f);
    f32 (*mat)[4] = line->getWMat2();
    copyVec(center, mat[3]);
    capVu0MulMatrix2(mat, rot, mat);
    copyVec(mat[3], center);
    sceVu0InversMatrix(inv, oya->getWMat2());
    mat = line->getWMat2();
    capVu0MulMatrix2(line->getLMat2(), inv, mat);
    PartsWorldCalc();
}

INCLUDE_ASM(Taiho_move__9cTobiBase);

int cTobiBase::Xavi_move()
{
    VEC old;
    VEC center;

    copyVec(old, pos);
    switch (moveStep) {
    case 0:
        Tobi_move();
        if (Xavi_move_sub(old))
            moveStep++;
        /* fall through */
    case 1:
        motion.moveMotion();
        PartsWorldCalc();
        center[0] = center[2] = 0.0f;
        center[1] = 5.0f;
        center[3] = 1.0f;
        sceVu0ApplyMatrix(center, worldMat[0][0], center);
        if (Tobi_AtkCk_Sub(center, center) == 1) {
            moveStep = 3;
            timer = 30;
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 15.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitNum);
            atkRange = atk.range;
            effect_sys.emi_set(EFF_BAKUHATU_GROUND, getPartsPtr(PARTS_ROOT)->getWMat2()[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        } else if (--timer <= 0) {
            timer = 75;
            count = 0;
            effTimer = 0;
            moveStep++;
        }
        break;
    case 2:
        motion.moveMotion();
        ang[1] = Adjust_theta(ang[1] + 20.0f * (PI / 180.0f));
        PartsWorldCalc();
        center[0] = center[2] = 0.0f;
        center[1] = 5.0f;
        center[3] = 1.0f;
        sceVu0ApplyMatrix(center, worldMat[0][0], center);
        if (Tobi_AtkCk_Sub(center, center) == 1 || --timer <= 0) {
            timer = 30;
            moveStep++;
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 15.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitNum);
            atkRange = atk.range;
            effect_sys.emi_set(EFF_BAKUHATU_GROUND, getPartsPtr(PARTS_ROOT)->getWMat2()[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_BAKUHATU, pos, 0, 0, 0, 0);
        } else if (--count <= 0) {
            dynamic_cast<cPl *>(owner)->plSeReq3D(ryuhaIdx + 2, 2, pos);
            count = 55;
        }
        effTimer %= 6;
        if (effTimer == 0)
            effect_sys.emi_set(0x2BD, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        effTimer++;
        break;
    case 3:
        Hide();
        center[0] = center[2] = 0.0f;
        center[1] = 10.0f;
        center[3] = 1.0f;
        sceVu0ApplyMatrix(center, worldMat[0][0], center);
        Tobi_AtkCk_Sub(center, center);
        PartsWorldCalc();
        if (--timer <= 0) {
            TB_del_eff();
            return 1;
        }
        break;
    }
    return 0;
}

int cTobiBase::Xavi_move_sub(f32 *old)
{
    VEC now;
    VEC point;
    VEC from;
    VEC to;
    u32 hit;
    int isWall = 0;

    copyVec(from, old);
    copyVec(to, pos);
    from[1] += 5.0f;
    to[1] += 5.0f;
    cAD.HitCheck(hit, from, to, 0x1000, 0, 0, NULL, NULL);
    if (hit) {
        copyVec(now, old);
        isWall = 1;
    } else {
        copyVec(now, pos);
    }
    copyVec(from, now);
    copyVec(to, now);
    from[1] += 50.0f;
    to[1] -= 10000.0f;
    u32 *poly = cAD.HitCheck(hit, from, to, ATARI_TAMA_2, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, point);
        copyVec(pos, point);
    } else {
        now[1] = old[1];
        copyVec(pos, now);
    }
    return isWall;
}

INCLUDE_ASM(Denjin_move__9cTobiBase);

INCLUDE_ASM(Bomb_Drop_move__9cTobiBase);

INCLUDE_ASM(Bomb_atk__9cTobiBasePfffUi);

INCLUDE_ASM(Senko_move__9cTobiBase);

INCLUDE_ASM(Arrowrain_move__9cTobiBase);

INCLUDE_ASM(Pl08_snowball_move__9cTobiBase);

INCLUDE_ASM(Pl08_snowball_move_sub__9cTobiBasePf);

INCLUDE_ASM(Hadouken_move__9cTobiBase);

INCLUDE_ASM(Offence_move__9cTobiBase);

INCLUDE_ASM(Pl08_jsb_move__9cTobiBase);

INCLUDE_ASM(Pl08_snowman_move__9cTobiBase);

INCLUDE_ASM(Pl14_hawk_move__9cTobiBase);

INCLUDE_ASM(Senbon_move__9cTobiBase);

INCLUDE_ASM(Pl01_l2atk_move__9cTobiBase);

INCLUDE_ASM(Pl01_l2atk_wall_sub__9cTobiBasePf);

INCLUDE_ASM(Pl01_l2atk_grd_sub__9cTobiBase);

INCLUDE_ASM(__static_initialization_and_destruction_0$cTobiBase);

INCLUDE_ASM(_GLOBAL_$I$D__muhon_prog_cTobiBase.cppyhbaaa);

INCLUDE_ASM(_GLOBAL_$D$D__muhon_prog_cTobiBase.cppWocaaa);
