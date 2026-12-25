/* A single item: its model, its effects, and how it flies and falls to the ground. */
#include "cObj.h"
#include "cComboRewardItemBox.h"
#include "caplib.h"
#include "cComboRewardCtrl.h"
#include "cEffSys.h"
#include "cEmBase.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cWorldLight.h"
#include "global.h"
#include "main.h"
#include "sub.h"
#include "sub_draw.h"

/* The effects of the items. */
enum
{
    EFF_ITEM_KAGE = 41,       /* the shadow under every item; if it did not fall, only until the player comes near */
    EFF_ITEM_LIFE = 75,       /* 75, 155 and 453: on the item itself */
    EFF_ITEM_GAUGE = 155,
    EFF_ITEM_WEAPON = 453,    /* on all that are not for life or gauge alone, and no coins */
    EFF_ITEM_EXP_500 = 1083,
    EFF_ITEM_KIRA = 1127      /* now and then on one of ITEM_EXP_... */
};

enum
{
    ITEM_GET_TIME = 1460,  /* once so many frames are left the player can have it */
    ITEM_GET_TIME_MAX = 60, /* so long it flies to him at the most */
    ITEM_LIGHT_MAX = 127,
    ITEM_KIRA_MAX = 200    /* no sparks when there are this many effects or more */
};

/* What CheckGround() returns where there is no ground. */
#define NO_GROUND -1000.0f
/* The height of an item above the ground. */
#define ITEM_HEIGHT 10.0f

u16 ItemBaseData_Tbl[4] = {7500, 15000, 2000, 4000};

cComboRewardItemBox::cComboRewardItemBox()
{
    drawflag = 0;
}

cComboRewardItemBox::~cComboRewardItemBox()
{
}

void cComboRewardItemBox::Initialize()
{
}

void cComboRewardItemBox::Main()
{
}

f32 cComboRewardItemBox::CheckGround(f32 *checkPos)
{
    VEC to;
    VEC from;
    u32 hit;

    copyVec(to, checkPos);
    copyVec(from, checkPos);
    from[1] += 30.0f;
    to[1] -= 1000.0f;
    u32 *poly = cAD.HitCheck(hit, from, to, ATARI_GROUND | ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, from);
        return from[1];
    }
    return NO_GROUND;
}

/* Whether there is a wall between the player and setPos. If so, newPos is a position in front of it. */
int cComboRewardItemBox::check_Wall(f32 *setPos, f32 *newPos)
{
    VEC to;
    VEC from;
    VEC plPos;
    u32 hit;

    copyVec(plPos, PlCtrl.get_pPl()->getWMat2()[3]);
    copyVec(from, plPos);
    copyVec(to, setPos);
    from[1] += 10.0f;
    to[1] += 10.0f;
    u32 *poly = cAD.HitCheck(hit, from, to, ATARI_WALL_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, from);
        cAD.getHosen(poly, 0, to);
        capVu0ScaleVector(to, to, 2.0f);
        capVu0AddVectorXYZ(newPos, from, to);
        return 1;
    }
    return 0;
}

/* Puts the item id at setPos for setTime frames. If isGround is 0 it falls to the ground first and flies to the player wherever he is. */
void cComboRewardItemBox::init(f32 *setPos, u32 setTime, u8 id)
{
    VEC newPos;
    f32 ground;

    time = setTime;
    field_0x54c = 0;
    itemId = id;
    if (check_Wall(setPos, newPos))
        copyVec(pos, newPos);
    else
        copyVec(pos, setPos);
    isGet = 0;
    getTime = 0;
    isMove = 0;
    spdZ = 0.0f;
    spdY = 0.0f;
    gravity = 0.0f;
    capVu0UnitVector(spd);
    isChange = 0;
    waitTime = 4;
    getSpeed = 2.0f;
    lightNo = GameRnd() % ITEM_LIGHT_MAX;
    if (isGround == 0) {
        ground = CheckGround(pos);
        effect_sys.emi_set(EFF_ITEM_KAGE, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        kage_y = ground;
        isGet = 1;
        gravity = 0.05f;
        spdY = 0.0f;
    } else {
        ground = CheckGround(pos);
        if (ground != NO_GROUND)
            pos[1] = ground;
        effect_sys.emi_set(EFF_ITEM_KAGE, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        kage_y = pos[1];
        pos[1] += ITEM_HEIGHT;
    }
    Show();
    alpha = ALPHA_OPAQUE;
    scale[0] = 1.0f;
    scale[1] = 1.0f;
    scale[2] = 1.0f;
    if (itemId == ITEM_EXP_10)
        scale[2] = scale[1] = scale[0] = 0.5f;
    if (itemId == ITEM_EXP_50)
        scale[2] = scale[1] = scale[0] = 1.0f;
    if (itemId == ITEM_EXP_100)
        scale[2] = scale[1] = scale[0] = 1.5f;
    if (itemId == ITEM_EXP_500)
        scale[2] = scale[1] = scale[0] = 2.0f;
    effect_sys.emi_set(EFF_COM_ITEM_FLASH, NULL, NULL, partsMat(getPartsPtr(0)), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    switch (itemId) {
    case ITEM_LIFE:
    case ITEM_LIFE_BIG:
        effect_sys.emi_set(EFF_ITEM_LIFE, NULL, NULL, partsMat(getPartsPtr(0)), this, EFF_CORE_PRIORITY, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case ITEM_GAUGE:
    case ITEM_GAUGE_BIG:
        effect_sys.emi_set(EFF_ITEM_GAUGE, NULL, NULL, partsMat(getPartsPtr(0)), this, EFF_CORE_PRIORITY, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case ITEM_WEAPON:
    case ITEM_LIFE_GAUGE:
    case ITEM_RARE:
    case ITEM_BOMB:
        effect_sys.emi_set(EFF_ITEM_WEAPON, NULL, NULL, partsMat(getPartsPtr(0)), this, EFF_CORE_PRIORITY, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case ITEM_EXP_100:
    case ITEM_EXP_10:
    case ITEM_EXP_50:
    case ITEM_EXP_500:
        effTime = GameRnd() % 20 + 15;
        ang[1] = GameRand_set_sp1_1() * PI;
        break;
    }
    switch (itemId) {
    case ITEM_LIFE:
        SetClutNo(0);
        break;
    case ITEM_LIFE_BIG:
        SetClutNo(0);
        break;
    case ITEM_GAUGE:
        SetClutNo(1);
        break;
    case ITEM_GAUGE_BIG:
        SetClutNo(1);
        break;
    case ITEM_LIFE_GAUGE:
        SetClutNo(2);
        break;
    default:
        SetClutNo(0);
        break;
    }
    PartsInit();
}

/* One frame: the item falls or bounces, then flies to the player once he has come near. Returns its kind (ITEM_LIFE ...) when he
   gets it, MOVE_WAIT before it has started and MOVE_NONE otherwise; when its time is over cComboRewardCtrl removes it. */
int cComboRewardItemBox::move()
{
    if (waitTime) {
        waitTime--;
        return MOVE_WAIT;
    }
    if (drawflag == 0)
        drawflag = 1;
    cPl *pl = PlCtrl.get_pPl();
    isChange = 0;
    if (isGround == 0) {
        spdY += gravity;
        pos[1] -= spdY;
        if (pos[1] < kage_y + ITEM_HEIGHT) {
            pos[1] = kage_y + ITEM_HEIGHT;
            isGround = 1;
            PartsInit();
        }
        isChange = 1;
    }
    switch (itemId) {
    case ITEM_EXP_100:
    case ITEM_EXP_10:
    case ITEM_EXP_50:
    case ITEM_EXP_500:
        if (isGet == 0) {
            switch (itemId) {
            case ITEM_EXP_100:
            case ITEM_EXP_10:
            case ITEM_EXP_50:
            case ITEM_EXP_500:
                effTime--;
                if (effTime == 0) {
                    if (effect_sys.espNum < ITEM_KIRA_MAX) {
                        VEC effPos = {1.5f, 1.4f, 1.0f, 1.0f};
                        sceVu0ScaleVectorXYZ(effPos, effPos, scale[0]);
                        capVu0AddVectorXYZ(effPos, effPos, getPartsPtr(0)->getWMat2()[3]);
                        effect_sys.emi_set(EFF_ITEM_KIRA, effPos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                    }
                    effTime = GameRnd() % 60 + 15;
                }
                break;
            }
        }
        if (time >= 1000) {
            if (time < ITEM_GET_TIME && isGet) {
                ang[1] = Adjust_theta(ang[1] + 0.3f);
                isChange = 1;
            }
        }
        break;
    default:
        ang[1] = Adjust_theta(ang[1] + 0.05f);
        isChange = 1;
        break;
    }
    if (itemId == ITEM_EXP_500) {
        ang[1] = Adjust_theta(ang[1] + 0.3f);
        effect_sys.emi_set(EFF_ITEM_EXP_500, getPartsPtr(0)->getWMat2()[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        isChange = 1;
    }
    if (isMove && isGet == 0) {
        move_Item();
        isChange = 1;
    }
    time--;
    if (time < 0)
        time = -1;
    if (isGet == 0) {
        if (time <= 0)
            effect_sys.emi_set(EFF_COM_ITEM_FLASH, getPartsPtr(0)->getWMat2()[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    /* it has flown long enough: he gets it even if it has not reached him */
    } else if (getTime > ITEM_GET_TIME_MAX) {
        time = 0;
        return itemId;
    }

    VEC plPos;
    VEC myPos;
    copyVec(plPos, pl->pos);
    plPos[1] = 0.0f;
    copyVec(myPos, pos);
    myPos[1] = 0.0f;
    f32 length = capVu0LengthAB(myPos, plPos);
    if (length < ComboRewardCtrl.get_GetRange() * 2.0f) {
        if (isGet == 0)
            effect_sys.eff_del(EFF_ITEM_KAGE, cEFF_SYSTEM::EFF_KIND_0, NULL, this, 0);
        isGet = 1;
    }
    if (time < ITEM_GET_TIME && isGet) {
        MTX mat;
        VEC move;
        f32 angY;
        f32 angX;

        Muki_plus_xy(pos, 0.0f, 0.0f, *(VEC *)pl->getPartsPtr(1)->getWMat2()[3], PI, PI, &angY, &angX);
        move[0] = 0.0f;
        move[1] = 0.0f;
        move[2] = getSpeed;
        move[3] = 1.0f;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixX(mat, mat, angX);
        sceVu0RotMatrixY(mat, mat, angY);
        sceVu0ApplyMatrix(move, mat[0], move);
        capVu0AddVectorXYZ(pos, pos, move);
        isChange = 1;
        getTime++;
    }
    if (isChange)
        PartsWorldCalc();
    /* the player is defeated: the item disappears */
    if (pl->hp == -1) {
        if (isGet) {
            time = -1;
            effect_sys.emi_set(EFF_COM_ITEM_FLASH, getPartsPtr(0)->getWMat2()[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        return MOVE_NONE;
    }
    if (length > 5.0f)
        return MOVE_NONE;
    if (time > ITEM_GET_TIME)
        return MOVE_NONE;
    time = 0;
    return itemId;
}

void cComboRewardItemBox::Release()
{
    switch (itemId) {
    case ITEM_LIFE:
    case ITEM_LIFE_BIG:
        effect_sys.eff_del(EFF_ITEM_LIFE, cEFF_SYSTEM::EFF_KIND_0, NULL, this, 0);
        break;
    case ITEM_GAUGE:
    case ITEM_GAUGE_BIG:
        effect_sys.eff_del(EFF_ITEM_GAUGE, cEFF_SYSTEM::EFF_KIND_0, NULL, this, 0);
        break;
    case ITEM_WEAPON:
    case ITEM_LIFE_GAUGE:
    case ITEM_RARE:
    case ITEM_BOMB:
        effect_sys.eff_del(EFF_ITEM_WEAPON, cEFF_SYSTEM::EFF_KIND_0, NULL, this, 0);
        break;
    }
    effect_sys.eff_del(EFF_ITEM_KAGE, cEFF_SYSTEM::EFF_KIND_0, NULL, this, 0);
    drawflag = 0;
}

/* Throws the item in the direction angY. */
void cComboRewardItemBox::set_Move_value(f32 speedZ, f32 speedY, f32 grav, f32 angY)
{
    VEC move;
    MTX mat;

    isMove = 1;
    spdZ = speedZ;
    spdY = speedY;
    gravity = grav;
    capVu0UnitVector(move);
    move[2] = spdZ;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, angY);
    sceVu0ApplyMatrix(spd, mat[0], move);
}

/* One frame of the throw: the item bounces off walls and jumps on the ground until it lies still. */
void cComboRewardItemBox::move_Item()
{
    VEC from;
    VEC to;
    u32 hit;

    copyVec(from, pos);
    capVu0AddVectorXYZ(to, pos, spd);
    from[1] += 5.0f;
    to[1] += 5.0f;
    u32 *poly = cAD.HitCheck(hit, from, to, ATARI_WALL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, pos);
        capVu0ScaleVector(spd, spd, -1.0f);
    } else {
        capVu0AddVectorXYZ(pos, pos, spd);
    }
    pos[1] += spdY;
    spdY += gravity;
    f32 ground = CheckGround(pos);
    if (ground != NO_GROUND && pos[1] - ground < ITEM_HEIGHT) {
        pos[1] = ground + ITEM_HEIGHT;
        spdY *= -0.5f;
        if (spdY < 0.05f) {
            spdY = 0.0f;
            isMove = 0;
        }
    }
}

/* The light of the coins changes all the time. */
void cComboRewardItemBox::CalcWorldLight()
{
    VEC ambient;

    f32 (*world)[4] = getWMat2();

    switch (itemId) {
    case ITEM_EXP_100:
    case ITEM_EXP_10:
    case ITEM_EXP_50:
    case ITEM_EXP_500:
        ambient[3] = ambient[2] = ambient[1] = ambient[0] = 1.3f;
        WorldLight.LightMatSetItem(*lightDirMat, *lightColorMat, world, pos, ambient, lightNo);
        if (!Flg_ck(Sys.stopFlag, STOP_ENEMY)) {
            lightNo += 2;
            if (lightNo >= ITEM_LIGHT_MAX)
                lightNo = 0;
        }
        break;
    default:
        ambient[3] = ambient[2] = ambient[1] = ambient[0] = 1.0f;
        WorldLight.LightMatSet(*lightDirMat, *lightColorMat, world, pos, ambient);
        break;
    }
}
