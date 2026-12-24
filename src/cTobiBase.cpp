#include "cTobiBase.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cEmBase.h"
#include "cGame.h"
#include "cPl.h"
#include "cRoom.h"
#include "cTobiCtrl.h"
#include "include_asm.h"
#include "libc.h"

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
    EFF_KUNAI = 0x287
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
    field_0x6f1 = 0;
    field_0x6f0 = 0;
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
        if (!field_0x6f0)
            effect_sys.eff_del(0x155, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_BIGARROW:
        effect_sys.eff_del(atk.no + 0x144, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        effect_sys.eff_del(0x18A, 0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_TOP + 11:
        if (!field_0x6f0) {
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

INCLUDE_ASM(Tobi_UpDown_AtkCk__9cTobiBasePfUs);

INCLUDE_ASM(Tobi_Pl07BigArrow_AtkCk__9cTobiBase);

INCLUDE_ASM(Tobi_Pl07Lightning_AtkCk__9cTobiBase);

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

INCLUDE_ASM(Parabola_move__9cTobiBase);

INCLUDE_ASM(Straight_move__9cTobiBase);

INCLUDE_ASM(Taiki_move__9cTobiBase);

INCLUDE_ASM(Iwa_move__9cTobiBase);

INCLUDE_ASM(Pl07_bigarrow_move__9cTobiBase);

INCLUDE_ASM(Pl07_lightning_move__9cTobiBase);

INCLUDE_ASM(Homing_move__9cTobiBase);

INCLUDE_ASM(Kantsu_move__9cTobiBase);

INCLUDE_ASM(Drop_move__9cTobiBase);

INCLUDE_ASM(NinBomb_move__9cTobiBase);

INCLUDE_ASM(Bomb_line_move__9cTobiBase);

INCLUDE_ASM(Taiho_move__9cTobiBase);

INCLUDE_ASM(Xavi_move__9cTobiBase);

INCLUDE_ASM(Xavi_move_sub__9cTobiBasePf);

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
