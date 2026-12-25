/* The projectiles of the players and the enemies: arrows, bullets, rocks, bombs, and what special attacks send out. The eEmId
   decides about speed, range and MOVE, the way in which a projectile moves. cTobiCtrl creates them. */
#include "cObj.h"
#include "cTobiBase.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cEmBase.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlWep.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "global.h"
#include "libc.h"
#include "sub.h"
#include "YsClip.h"

/* The effects */
enum
{
    EFF_IWA_SMOKE = 0x7,
    EFF_BOMB_KAGE = 0xA, /* the shadow of a falling bomb */
    EFF_BROKEN = 0x1E, /* a projectile that was destroyed by an attack */
    EFF_DENJIN_LIGHT = 0x21, /* the light of the ball on what is around it */
    EFF_DENJIN = 0x24, /* the ball itself */
    EFF_DENJIN_BOLT = 0x25, /* shaking bolts across the ball */
    EFF_TEPPOU = 0x56,
    EFF_PL07_RYUHA1 = 0x69,
    EFF_DENJIN_WEP = 0x83, /* from the weapon to the ball */
    EFF_YUMI = 0xB0,
    EFF_BAKUHATU_GROUND = 0x108,
    EFF_PL07_ARROW = 0x144, /* + atk.no: a different one for each step of the attack */
    EFF_ARROWRAIN_UP = 0x145,
    EFF_ARROW_TAME = 0x14C,
    EFF_LIGHTNING = 0x14F,
    EFF_LIGHTNING_HIT = 0x151,
    EFF_BIGARROW = 0x155,
    EFF_BIGARROW_HIT = 0x156,
    EFF_SENKO = 0x16D,
    EFF_PL07_RYUHA4 = 0x182,
    EFF_KANTSU_HIT = 0x183,
    EFF_ARROW_FULL = 0x18A,
    EFF_IWA_GROUND = 0x192,
    EFF_IWA_WATER = 0x1AA, /* the rock falls into water */
    EFF_ARROWRAIN_START = 0x234,
    EFF_ARROWRAIN = 0x235,
    EFF_ARROWRAIN_HIT = 0x236,
    EFF_TAIKI = 0x24B,
    EFF_XAVI = 0x2BD,
    EFF_SENKO_2 = 0x2CF,
    EFF_HADOUKEN = 0x336,
    EFF_SNOWBALL_BROKEN = 0x33C,
    EFF_SNOWBALL = 0x348,
    EFF_HAWK_FEATHER_2 = 0x376,
    EFF_HAWK_HIT_2 = 0x377, /* feathers too */
    EFF_SNOWMAN_BROKEN = 0x3B4,
    EFF_JSB_BROKEN = 0x3BC,
    EFF_HAWK_HIT = 0x3C1, /* feathers too */
    EFF_HAWK_FEATHER = 0x3CF,
    EFF_OFFENCE = 0x3E2,
    EFF_OFFENCE_2 = 0x40D,
    EFF_SENBON = 0x414,
    EFF_SENBON_HIT = 0x41E,
    EFF_PL01_L2ATK = 0x4D2,
    EFF_PL01_L2ATK_2 = 0x4D3,
    EFF_STRAIGHT = 0x4D4,
    EFF_PL01_L2ATK_START = 0x4D9,
    EFF_EM24_ARROW = 0x4F3
};

/* The sounds of cEmCtrl::dmSeBankNo */
enum
{
    SE_THUNDER = 0x36,
    SE_YUMI = 0xCE,
    SE_TEPPOU = 0xD0,
    SE_BAKUHATU = 0xD2,
    SE_IWA_SHOT = 0xD3,
    SE_IWA = 0xD4
};

/* The sounds of the players; get_plSeBankNo() gives the bank of each */
enum
{
    SE_PL07_LIGHTNING = 1,
    SE_PL11_XAVI = 2,
    SE_PL08_SNOW_BREAK = 6,
    SE_PL07_ARROWRAIN_UP = 12,
    SE_PL07_ARROWRAIN = 13,
    SE_SNOWBALL_HIT = 0x32
};

enum
{
    MOT_PL07_CHARGE_LOOP = 131 /* cPl07 holds the bow and charges the arrow */
};

cTobiBase TB;

void cTobiBase::Initialize()
{
}

void cTobiBase::Main()
{
}

void cTobiBase::Release()
{
}

/* Sets speed, path and size of the projectile that em is going to shoot. no = the joint that holds it, of em or of its
   weapon; for EM_ID_TAMA_OFFENCE and EM_ID_TAMA_STRAIGHT the joint from which it starts. */
void cTobiBase::Init(cEnemy *em, u8 no)
{
    owner = em;
    if (em)
        emflg |= em->emflg;
    else
        emflg |= EMFLG_ENEMY;
    state = STATE_STANDBY;
    capVu0UnitVector(move);
    maxDist = 600.0f;
    gravity = 0.02f;
    wallKind = WALL_SHOT;
    switch (getId()) {
    case EM_ID_TAMA_YUMI:
    case EM_ID_TAMA_EM24_ARROW:
        syosoku = 2.0f;
        atkRange = 0.5f;
        moveKind = MOVE_PARABOLA;
        attachParent(em, no);
        if ((*getEmflg() & EMFLG_PL_SELF) == 0 && (*getEmflg() & EMFLG_PL_WEP) == 0) {
            /* held by an enemy */
            pos[0] = -1.0f;
            pos[2] = -0.5f;
            ang[1] = -PI * 0.6f;
        }
        break;
    case EM_ID_TAMA_TEPPOU:
        syosoku = 4.0f;
        atkRange = 0.5f;
        moveKind = MOVE_STRAIGHT;
        break;
    case EM_ID_TAMA_IWA: {
        syosoku = 1.3f;
        atkRange = 4.0f;
        moveKind = MOVE_IWA;
        f32 size = em->scale;
        cParts::scale[0] *= size;
        cParts::scale[1] *= size;
        cParts::scale[2] *= size;
        wallKind = WALL_GROUND;
        break;
    }
    case EM_ID_TAMA_PL07_BIGARROW:
        syosoku = 3.0f;
        atkRange = 5.0f;
        moveKind = MOVE_PL07_BIGARROW;
        maxDist = 150.0f;
        attachParent(em, no);
        cParts::scale[0] = cParts::scale[1] = cParts::scale[2] = 0.2f;
        motion.init(this, motionPtr);
        effect_sys.emi_set(EFF_BIGARROW_TAME, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case EM_ID_TAMA_PL08_SNOWMAN:
        syosoku = 1.9f;
        atkRange = 10.0f;
        moveKind = MOVE_PL08_SNOWMAN;
        break;
    case EM_ID_TAMA_PL14_HAWK:
        syosoku = 1.5f;
        atkRange = 10.0f;
        moveKind = MOVE_PL14_HAWK_2;
        hawkEffNo = 0;
        motion.init(this, motionPtr);
        break;
    case EM_ID_TAMA_TAIHO:
        syosoku = 3.0f;
        atkRange = 0.5f;
        moveKind = MOVE_TAIHO;
        attachParent(em, no);
        break;
    case EM_ID_TAMA_XAVI:
        syosoku = 80.0f * 0.01f;
        atkRange = 3.0f;
        moveKind = MOVE_XAVI;
        motion.init(this, motionPtr);
        break;
    case EM_ID_TAMA_PL07_ARROW:
        syosoku = 6.0f;
        atkRange = 0.5f;
        moveKind = MOVE_STRAIGHT;
        maxDist = 400.0f;
        attachParent(em, no);
        timer = 0;
        effTimer = 0;
        break;
    case EM_ID_TAMA_SENKO:
    case EM_ID_TAMA_SENKO_2:
        syosoku = 0.0f;
        atkRange = 5.0f;
        moveKind = MOVE_SENKO;
        timer = 2;
        break;
    case EM_ID_TAMA_PL07_LIGHTNING:
        syosoku = 3.0f;
        atkRange = 0.5f;
        moveKind = MOVE_PL07_LIGHTNING;
        maxDist = 240.0f;
        wallKind = WALL_GROUND;
        attachParent(em, no);
        break;
    case EM_ID_TAMA_ARROWRAIN:
        syosoku = 2.0f;
        atkRange = 12.0f;
        moveKind = MOVE_ARROWRAIN;
        attachParent(em, no);
        break;
    case EM_ID_TAMA_PL07_RYUHA4:
        syosoku = 8.0f;
        atkRange = 8.0f;
        moveKind = MOVE_KANTSU;
        attachParent(em, no);
        break;
    case EM_ID_TAMA_PL07_ARROW_CHARGE:
        syosoku = 6.0f;
        atkRange = 0.5f;
        moveKind = MOVE_KANTSU;
        maxDist = 400.0f;
        attachParent(em, no);
        break;
    case EM_ID_TAMA_PL07_RYUHA1:
        syosoku = 3.0f;
        atkRange = 4.0f;
        moveKind = MOVE_KANTSU;
        maxDist = 150.0f;
        attachParent(em, no);
        break;
    case EM_ID_KAWARIMI:
        syosoku = 0.0f;
        atkRange = 0.0f;
        moveKind = MOVE_DROP;
        break;
    case EM_ID_TAMA_DENJIN:
        syosoku = 6.0f;
        atkRange = 10.0f;
        moveKind = MOVE_DENJIN;
        break;
    case EM_ID_FLY_SHOT:
        syosoku = 2.0f;
        atkRange = 4.0f;
        moveKind = MOVE_BOMB_DROP;
        wallKind = WALL_GROUND;
        effect_sys.emi_set(EFF_BOMB_KAGE, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_2, 0, 0);
        break;
    case EM_ID_TAMA_PL07_L_ATTACK:
        syosoku = 6.0f;
        atkRange = 0.5f;
        moveKind = MOVE_STRAIGHT;
        maxDist = 400.0f;
        attachParent(dynamic_cast<cPl *>(owner)->plWep[0], no);
        break;
    case EM_ID_TAMA_TAIKI:
        syosoku = 0.0f;
        atkRange = 45.0f;
        moveKind = MOVE_TAIKI;
        break;
    case EM_ID_TAMA_YUMI_FIRE:
        syosoku = 2.0f;
        atkRange = 0.5f;
        moveKind = MOVE_PARABOLA;
        attachParent(em, no);
        if ((*getEmflg() & EMFLG_PL_SELF) == 0 && (*getEmflg() & EMFLG_PL_WEP) == 0) {
            /* held by an enemy */
            pos[0] = -1.0f;
            pos[2] = -0.5f;
            ang[1] = -PI * 0.6f;
            if (Game.get_roomNo() == STAGE_HONNOUJI_B)
                effect_sys.emi_set(EFF_FIRE_ARROW_DARK, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            else
                effect_sys.emi_set(EFF_FIRE_ARROW, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        break;
    case EM_ID_TAMA_PL08_SNOWBALL:
        syosoku = 2.5f;
        atkRange = 10.0f;
        moveKind = MOVE_PL08_SNOWBALL;
        break;
    case EM_ID_TAMA_HADOUKEN:
        syosoku = 6.0f;
        atkRange = 20.0f;
        moveKind = MOVE_HADOUKEN;
        maxDist = 320.0f;
        break;
    case EM_ID_TAMA_OFFENCE:
        syosoku = 5.0f;
        atkRange = 3.0f;
        moveKind = MOVE_OFFENCE;
        timer = no;
        break;
    case EM_ID_TAMA_PL08_JSB:
        syosoku = 1.0f;
        atkRange = 2.0f;
        moveKind = MOVE_PL08_JSB;
        break;
    case EM_ID_TAMA_PL00:
    case EM_ID_TAMA_PL14_HAWK_2:
        syosoku = 1.5f;
        atkRange = 10.0f;
        moveKind = MOVE_PL14_HAWK_2;
        hawkEffNo = 1;
        motion.init(this, motionPtr);
        break;
    case EM_ID_TAMA_SENBON:
        syosoku = 5.0f;
        atkRange = 3.0f;
        moveKind = MOVE_SENBON;
        break;
    case EM_ID_TAMA_STRAIGHT:
        syosoku = 5.0f;
        atkRange = 3.0f;
        moveKind = MOVE_STRAIGHT;
        maxDist = 60.0f;
        timer = no;
        break;
    case EM_ID_TAMA_PL01_L2ATK:
        syosoku = 4.0f;
        atkRange = 3.0f;
        moveKind = MOVE_PL01_L2ATK;
        maxDist = 78.0f;
        break;
    case EM_ID_TAMA_TAIKI_2:
        syosoku = 0.0f;
        atkRange = 6.0f;
        moveKind = MOVE_TAIKI;
        break;
    default:
        moveKind = MOVE_NONE;
        break;
    }
}

/* Shoots the projectile with the attack data in data, at the point to (NULL: in the direction of data.mat) or at em. */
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

/* Once per frame, 1 = it is gone. STATE_STANDBY: still in the hand of its owner, with the effects of charging;
   STATE_SHOT: the frame in which it is shot; STATE_FLY: moves until Move_Base() says that it has ended. */
int cTobiBase::Move()
{
    switch (state) {
    case STATE_STANDBY:
        alpha = owner->alpha;
        PartsWorldCalc();
        switch (getId()) {
        case EM_ID_TAMA_PL07_BIGARROW:
            cParts::scale[0] += 0.02f;
            if (cParts::scale[0] >= 1.0f)
                cParts::scale[0] = 1.0f;
            cParts::scale[2] = cParts::scale[1] = cParts::scale[0];
            break;
        case EM_ID_TAMA_PL07_ARROW:
            if (owner->motion.motion[MOTION_HALF_0].motionNo == MOT_PL07_CHARGE_LOOP) {
                if (--timer <= 0) {
                    timer = 5;
                    effect_sys.emi_set(EFF_ARROW_TAME, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
                if (dynamic_cast<cPl *>(owner)->timer4) { /* cPl07: fully charged */
                    effTimer %= 4;
                    if (effTimer == 0)
                        effect_sys.emi_set(EFF_ARROW_FULL, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                    effTimer++;
                }
            }
            break;
        case EM_ID_TAMA_YUMI_FIRE:
            if (!((cEnemyHuman *)owner)->hideOld) {
                bool isHide = ((cEnemyHuman *)owner)->hide;
                if (isHide == 1) {
                    if (Game.get_roomNo() == STAGE_HONNOUJI_B)
                        effect_sys.eff_del(EFF_FIRE_ARROW_DARK, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
                    else
                        effect_sys.eff_del(EFF_FIRE_ARROW, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
                }
            } else if (!((cEnemyHuman *)owner)->hide) {
                if (Game.get_roomNo() == STAGE_HONNOUJI_B)
                    effect_sys.emi_set(EFF_FIRE_ARROW_DARK, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                else
                    effect_sys.emi_set(EFF_FIRE_ARROW, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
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

/* GUESS: these three were functions of their classes */
static inline u32 getSeBankNo()
{
    return EmCtrl.dmSeBankNo;
}

static inline f32 *getPos(cEnemy *em)
{
    return em->pos;
}

static inline f32 *getAng(cEnemy *em)
{
    return em->ang;
}

/* The projectile was shot: sets its direction and starts its effect and sound. Attacks can destroy the ones for which
   createYarareAtWork() is called. */
void cTobiBase::ShotInitSub()
{
    MTX rot;
    VEC dir = {0.0f, 0.0f, 0.0f, 1.0f};

    switch (getId()) {
    case EM_ID_TAMA_YUMI:
        detach_SetPos();
        dir[2] = speedXZ;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], dir);
        effect_sys.emi_set(EFF_YUMI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        SndSE.seReq3D(getSeBankNo(), SE_YUMI, pos, 0, 0, 0, 0);
        createYarareAtWork(0, 0, 4.0f, 0.0f, 0.0f, 0.0f);
        break;
    case EM_ID_TAMA_TEPPOU:
        effect_sys.emi_set(EFF_TEPPOU, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        SndSE.seReq3D(getSeBankNo(), SE_TEPPOU, pos, 0, 0, 0, 0);
        createYarareAtWork(0, 0, 4.0f, 0.0f, 0.0f, 0.0f);
        break;
    case EM_ID_TAMA_IWA:
        dir[2] = speedXZ;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], dir);
        capVu0AddVectorXYZ(pos, pos, move);
        atk.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
        atk.flag |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        SndSE.seReq3D(getSeBankNo(), SE_IWA_SHOT, pos, 0, 0, 0, 0);
        createYarareAtWork(0, 0, 5.0f, 0.0f, 0.0f, 0.0f);
        PartsWorldCalc();
        effTimer = 0;
        break;
    case EM_ID_TAMA_PL07_BIGARROW:
        detach_SetPos();
        /* four arrows, 30 degrees apart */
        ang[1] = Adjust_theta(ang[1] + (-45.0f + shotKind * 30.0f) * (PI / 180.0f));
        if (target) {
            isHoming = 1;
            timer = 80;
        } else {
            isHoming = 0;
            timer = 40;
        }
        effect_sys.emi_set(EFF_BIGARROW, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        cParts::scale[0] = cParts::scale[1] = cParts::scale[2] = 1.0f;
        motion.setMotion(getMotionPtr(), 0, NULL, 0, getSequencePtr(), 0, 0.0f, 0.0f, _Motion::FLAG_LOOP);
        effect_sys.eff_del(EFF_BIGARROW_TAME, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_PL08_SNOWMAN:
        capVu0UnitVector(move);
        move[2] = speedXZ;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], move);
        break;
    case EM_ID_TAMA_TAIHO: {
        detach_SetPos();
        copyVec(ang, getAng(owner));
        ang[0] = Adjust_theta(-30.0f * (PI / 180.0f));
        f32 speed[6] = {2.0f, 3.0f, 4.0f, 3.0f, 8.0f, 2.0f}; /* for each kind: degrees that it turns downwards per frame, syosoku */
        targetPos[0] = speed[shotKind * 2];
        syosoku = speed[shotKind * 2 + 1];
        break;
    }
    case EM_ID_TAMA_XAVI: {
        cPl *pl = dynamic_cast<cPl *>(owner);
        ang[0] = 0.0f;
        ang[1] = Adjust_theta(ang[1] + (-30.0f + shotKind * 30.0f) * (PI / 180.0f));
        timer = 120;
        ryuhaIdx = pl->get_useryuhaIdx();
        motion.setMotion(getMotionPtr(), 0, NULL, 0, getSequencePtr(), 0, 0.0f, 0.0f, _Motion::FLAG_LOOP);
        break;
    }
    case EM_ID_TAMA_PL07_ARROW:
        detach_SetPos();
        ang[0] = 0.0f;
        if (shotKind)
            ang[1] = Adjust_theta(ang[1] + (-10.0f + (shotKind - 1) * 20.0f) * (PI / 180.0f));
        effect_sys.emi_set(atk.no + EFF_PL07_ARROW, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case EM_ID_TAMA_SENKO:
        effect_sys.emi_set(EFF_SENKO, pos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case EM_ID_TAMA_PL07_LIGHTNING:
        detach_SetPos();
        timer = 40;
        effect_sys.emi_set(EFF_LIGHTNING, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case EM_ID_TAMA_ARROWRAIN:
        detach_SetPos();
        ang[0] = -PI / 2;
        timer = 18;
        if (!shotKind)
            effect_sys.emi_set(EFF_ARROWRAIN_UP, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case EM_ID_TAMA_PL07_RYUHA4: {
        detach_SetPos();
        f32 angX[5] = {45.0f, 30.0f, 30.0f, 45.0f, 45.0f};
        f32 angY[5] = {30.0f, -15.0f, 15.0f, 0.0f, -30.0f};
        ang[0] = angX[shotKind] * (PI / 180.0f);
        ang[1] = Adjust_theta(getAng(owner)[1] + angY[shotKind] * (PI / 180.0f));
        effect_sys.emi_set(EFF_PL07_RYUHA4, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    }
    case EM_ID_TAMA_PL07_ARROW_CHARGE:
        detach_SetPos();
        ang[0] = 0.0f;
        ang[1] = Adjust_theta(ang[1] + (-20.0f + shotKind * 10.0f) * (PI / 180.0f));
        effect_sys.emi_set(atk.no + EFF_PL07_ARROW, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case EM_ID_TAMA_PL07_RYUHA1:
        detach_SetPos();
        if (shotKind != 0xFF) {
            /* rounds of four, each round turned a little further */
            int step = shotKind / 4;
            int turn = shotKind % 4;
            ang[0] = -75.0f * (PI / 180.0f);
            ang[1] = Adjust_theta((turn * 90.0f + step * 60.0f) * (PI / 180.0f));
        } else { /* the first one is alone */
            ang[0] = -85.0f * (PI / 180.0f);
            ang[1] = getAng(owner)[1];
        }
        effect_sys.emi_set(EFF_PL07_RYUHA1, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case EM_ID_KAWARIMI:
        /* falls from above to the position of its owner */
        cParts::scale[2] = 0.3f;
        copyVec(pos, getPos(owner));
        ang[0] -= PI / 2;
        pos[1] += 15.0f;
        copyVec(targetPos, getPos(owner));
        targetPos[1] += 1.005f;
        break;
    case EM_ID_TAMA_DENJIN: {
        ang[0] = 0.0f;
        effect_sys.emi_set(EFF_DENJIN_LIGHT, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        cPlWep *wep = dynamic_cast<cPl *>(owner)->plWep[0];
        effect_sys.emi_set_tnd(EFF_DENJIN_WEP, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), NULL,
                               partsMat(wep->getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        f32 speed[3] = {3.0f, 4.5f, 6.0f};
        timer = 0;
        effTimer = 40;
        syosoku = speed[shotKind];
        break;
    }
    case EM_ID_TAMA_PL07_L_ATTACK:
        detach_SetPos();
        effect_sys.emi_set(EFF_ARROWRAIN_UP, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    case EM_ID_TAMA_TAIKI:
        timer = 40;
        copyVec(pos, targetPos);
        copyVec(ang, getAng(owner));
        effect_sys.emi_set(EFF_TAIKI, pos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        SndSE.seReq3D(getSeBankNo(), SE_BAKUHATU, pos, 0, 0, 0, 0);
        break;
    case EM_ID_TAMA_YUMI_FIRE:
        detach_SetPos();
        dir[2] = speedXZ;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], dir);
        SndSE.seReq3D(getSeBankNo(), SE_YUMI, pos, 0, 0, 0, 0);
        createYarareAtWork(0, 0, 4.0f, 0.0f, 0.0f, 0.0f);
        break;
    case EM_ID_TAMA_SENKO_2:
        effect_sys.emi_set(EFF_SENKO_2, pos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        break;
    case EM_ID_TAMA_HADOUKEN: {
        timer = 0;
        ang[0] = 0.0f;
        /* the longer the charge, the slower it flies and the longer it lasts */
        int n = shotKind << 1;
        if (n == 0)
            n = 1;
        effTimer = n * 48;
        n = shotKind << 2;
        if (n == 0)
            n = 1;
        syosoku /= n;
        break;
    }
    case EM_ID_TAMA_OFFENCE: {
        cPlWep *wep = dynamic_cast<cPl *>(owner)->plWep[2];
        VEC line = {0.0f, 5.0f, 0.0f, 1.0f};
        VEC flat;
        /* flies in the direction from one joint of the weapon to the next */
        MTX *mat = (MTX *)wep->getPartsPtr(timer)->getWMat2();
        MTX *mat2 = (MTX *)wep->getPartsPtr(timer - 1)->getWMat2();
        copyVec(pos, (*mat)[3]);
        capVu0SubVectorXYZ(line, (*mat)[3], (*mat2)[3]);
        copyVec(flat, line);
        flat[1] = 0.0f;
        flat[0] = capVu0Length(flat);
        flat[1] = line[1];
        ang[0] = Adjust_theta(atan2f(flat[0], flat[1]));
        ang[0] = Adjust_theta(0.0f - ang[0]);
        ang[1] = Adjust_theta(atan2f(line[0], line[2]));
        ang[2] = 0.0f;
        ang[3] = 1.0f;
        PartsWorldCalc();
        break;
    }
    case EM_ID_TAMA_PL08_JSB:
        cParts::scale[0] = cParts::scale[1] = cParts::scale[2] = 0.06f;
        break;
    case EM_ID_TAMA_SENBON: {
        cPlWep *wep = dynamic_cast<cPl *>(owner)->plWep[shotKind];
        VEC line = {0.0f, 0.0f, 5.0f, 1.0f};
        f32 (*mat)[4] = wep->getPartsPtr(PARTS_ROOT)->getWMat2();
        sceVu0ApplyMatrix(line, mat[0], line);
        copyVec(pos, line);
        capVu0SubVectorXYZ(line, pos, mat[3]);
        ang[0] = Adjust_theta(30.0f * (PI / 180.0f));
        ang[1] = Adjust_theta(atan2f(line[0], line[2]));
        ang[2] = 0.0f;
        ang[3] = 1.0f;
        PartsWorldCalc();
        effect_sys.emi_set(EFF_SENBON, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    }
    case EM_ID_TAMA_STRAIGHT: {
        cPl *pl = dynamic_cast<cPl *>(owner);
        copyVec(pos, pl->getPartsPtr(timer)->getWMat2()[3]);
        /* for each step of the attack and each shot: the angles in degrees, y relative to the direction of the owner */
        VEC lv1[2] = {{0.0f, 5.0f, 0.0f, 1.0f}, {0.0f, -5.0f, 0.0f, 1.0f}};
        VEC lv2[2] = {{0.0f, 10.0f, 0.0f, 1.0f}, {0.0f, -10.0f, 0.0f, 1.0f}};
        VEC lv3[3] = {{0.0f, 5.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, -10.0f, 0.0f, 1.0f}};
        VEC lv4[3] = {{0.0f, -5.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 10.0f, 0.0f, 1.0f}};
        VEC lv5[2] = {{0.0f, 10.0f, 0.0f, 1.0f}, {0.0f, -10.0f, 0.0f, 1.0f}};
        VEC lv6[3] = {{0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 10.0f, 0.0f, 1.0f}, {0.0f, -10.0f, 0.0f, 1.0f}};
        VEC lv7[3] = {{0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 20.0f, 0.0f, 1.0f}, {0.0f, -20.0f, 0.0f, 1.0f}};
        VEC lv8[8] = {{0.0f, -12.0f, 0.0f, 1.0f}, {0.0f, -10.0f, 0.0f, 1.0f}, {0.0f, -5.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f},
                      {0.0f, 3.0f, 0.0f, 1.0f},   {0.0f, 6.0f, 0.0f, 1.0f},   {0.0f, 10.0f, 0.0f, 1.0f}, {0.0f, 12.0f, 0.0f, 1.0f}};
        VEC *tbl[8] = {lv1, lv2, lv3, lv4, lv5, lv6, lv7, lv8};
        VEC *lv = tbl[atk.no - 1];
        ang[0] = Adjust_theta(lv[shotKind][0] * (PI / 180.0f));
        ang[1] = Adjust_theta(getAng(owner)[1] + lv[shotKind][1] * (PI / 180.0f));
        PartsWorldCalc();
        effect_sys.emi_set(EFF_STRAIGHT, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (atk.no >= 8) /* the last step passes through everybody */
            moveKind = MOVE_KANTSU;
        break;
    }
    case EM_ID_TAMA_PL01_L2ATK: {
        /* for each step of the attack and each shot: x of its start, the angle y in degrees, z of its start */
        VEC lv1[1] = {{-3.0f, 5.0f, 10.0f, 1.0f}};
        VEC lv2[1] = {{3.0f, -5.0f, 6.0f, 1.0f}};
        VEC lv3[1] = {{-2.0f, 5.0f, 3.0f, 1.0f}};
        VEC lv5[2] = {{5.0f, -5.0f, 1.0f, 1.0f}, {5.0f, -15.0f, 1.0f, 1.0f}};
        VEC lv6[2] = {{-6.0f, 5.0f, 2.0f, 1.0f}, {-6.0f, 15.0f, 2.0f, 1.0f}};
        VEC lv7[3] = {{0.0f, 0.0f, 5.0f, 1.0f}, {0.0f, 15.0f, 5.0f, 1.0f}, {0.0f, -15.0f, 5.0f, 1.0f}};
        VEC lv8[2] = {{0.0f, 60.0f, 0.0f, 1.0f}, {0.0f, -60.0f, 0.0f, 1.0f}};
        VEC *tbl[8] = {lv1, lv2, lv3, lv3, lv5, lv6, lv7, lv8};
        VEC *lv = tbl[atk.no - 1];
        MTX turn;
        VEC start;
        start[0] = lv[shotKind][0];
        start[1] = 0.0f;
        start[2] = lv[shotKind][2];
        start[3] = 1.0f;
        sceVu0RotMatrixY(turn, unitMat, getAng(owner)[1]);
        sceVu0ApplyMatrix(start, turn[0], start);
        capVu0AddVectorXYZ(pos, getPos(owner), start);
        ang[0] = 0.0f;
        ang[1] = Adjust_theta(getAng(owner)[1] + lv[shotKind][1] * (PI / 180.0f));
        ang[2] = 0.0f;
        ang[3] = 1.0f;
        effCount = 0;
        if (atk.no - 1 != 7) /* not for the last step */
            effect_sys.emi_set(EFF_PL01_L2ATK_START, pos, ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        copyVec(targetPos, pos);
        break;
    }
    case EM_ID_TAMA_TAIKI_2: {
        /* by shotKind: far in front of the owner, in front, above */
        VEC ofs[3] = {{0.0f, 0.0f, 19.0f, 1.0f}, {0.0f, 12.0f, 12.0f, 1.0f}, {0.0f, 12.0f, 2.0f, 1.0f}};
        VEC point;
        VEC from;
        VEC to;
        MTX turn;
        VEC back;
        VEC center;
        VEC line;
        u32 hit;

        sceVu0RotMatrixY(turn, unitMat, getAng(owner)[1]);
        sceVu0ApplyMatrix(center, turn[0], ofs[shotKind]);
        capVu0AddVectorXYZ(center, getPos(owner), center);
        copyVec(from, pos);
        copyVec(to, center);
        /* not behind a wall */
        from[1] += 5.0f;
        u32 *poly = cAD.HitCheck(hit, from, to, ATARI_WALL_PL | ATARI_WALL | ATARI_GROUND_PL | ATARI_GROUND, 0, 0, NULL, NULL);
        if (hit) {
            cAD.getKoten(poly, 0, point);
            capVu0SubVectorXYZ(line, to, from);
            capVu0NormalizeW(line, line);
            capVu0ScaleVector(back, line, 2.0f);
            capVu0SubVectorXYZ(center, point, back);
        }
        copyVec(pos, center);
        switch (shotKind) {
        case 1:
            atk.range = atkRange = 18.0f;
            break;
        case 2:
            atk.range = atkRange = 12.0f;
            break;
        }
        timer = 20;
        capVu0UnitVector(ang);
        break;
    }
    case EM_ID_TAMA_EM24_ARROW:
        detach_SetPos();
        dir[2] = speedXZ;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], dir);
        Hide();
        effect_sys.emi_set(EFF_EM24_ARROW, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        SndSE.seReq3D(getSeBankNo(), SE_YUMI, pos, 0, 0, 0, 0);
        createYarareAtWork(0, 0, 4.0f, 0.0f, 0.0f, 0.0f);
        break;
    }
}

/* Sets position and direction: those of mat, or from there to the point to. The two kinds that turn towards a target
   start in the direction of mat in any case. */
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

/* The owner lets go of the projectile; it flies on from where it was held. */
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

/* Moves it for one frame in the way of moveKind. 1 = it has ended. */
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

/* Ends the effect that is attached to the projectile. */
void cTobiBase::TB_del_eff()
{
    switch (getId()) {
    case EM_ID_TAMA_YUMI:
        effect_sys.eff_del(EFF_YUMI, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), NULL, 0);
        break;
    case EM_ID_TAMA_TEPPOU:
        effect_sys.eff_del(EFF_TEPPOU, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), NULL, 0);
        break;
    case EM_ID_TAMA_PL07_BIGARROW:
        if (!moveStep)
            effect_sys.eff_del(EFF_BIGARROW, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_PL07_ARROW:
        effect_sys.eff_del(atk.no + EFF_PL07_ARROW, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        effect_sys.eff_del(EFF_ARROW_FULL, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_PL07_LIGHTNING:
        if (!moveStep) {
            effect_sys.eff_del(EFF_LIGHTNING, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
            effect_sys.eff_del(EFF_COM_LIGHTNING_PL07, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        } else {
            effect_sys.eff_del(EFF_LIGHTNING_HIT, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        }
        break;
    case EM_ID_TAMA_ARROWRAIN:
        if (shotKind)
            effect_sys.eff_del(EFF_ARROWRAIN, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        else
            effect_sys.eff_del(EFF_ARROWRAIN_UP, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_PL07_RYUHA4:
        effect_sys.eff_del(EFF_PL07_RYUHA4, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_PL07_ARROW_CHARGE:
        effect_sys.eff_del(atk.no + EFF_PL07_ARROW, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_PL07_RYUHA1:
        effect_sys.eff_del(EFF_PL07_RYUHA1, cEFF_SYSTEM::EFF_KIND_0, partsMat(this), this, 0);
        break;
    case EM_ID_TAMA_DENJIN:
        effect_sys.eff_del(EFF_DENJIN_LIGHT, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        effect_sys.eff_del(EFF_DENJIN_WEP, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_PL07_L_ATTACK:
        effect_sys.eff_del(EFF_ARROWRAIN_UP, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_YUMI_FIRE:
        if (Game.get_roomNo() == STAGE_HONNOUJI_B)
            effect_sys.eff_del(EFF_FIRE_ARROW_DARK, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        else
            effect_sys.eff_del(EFF_FIRE_ARROW, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_SENBON:
        effect_sys.eff_del(EFF_SENBON, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_STRAIGHT:
        effect_sys.eff_del(EFF_STRAIGHT, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
        break;
    case EM_ID_TAMA_EM24_ARROW:
        effect_sys.eff_del(EFF_EM24_ARROW, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), NULL, 0);
        break;
    }
}

/* Returns whether an attack has destroyed the projectile. */
int cTobiBase::check_damage()
{
    if (!yarare)
        return 0;
    return isDamaged() != 0;
}

/* Returns the angles x and y of mat in out. */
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

/* Turns the projectile to the direction x, y, z. */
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
    f32 up = 0.0f; /* added to speedY, so that it comes down at to */

    sceVu0ApplyMatrix(pos, mat[0], dir);
    capVu0SubVectorXYZ(dir, to, pos);
    if (dir[0] == 0.0f && dir[2] == 0.0f) { /* straight up or down */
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

/* Returns whether the distance between a and b is less than dist. */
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

/* Tobi_AtkCk() at several heights above the origin of the projectile. */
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

/* Returns whether an obstacle has stopped the projectile or it has reached its range. old = its position in the previous frame. */
int cTobiBase::Tobi_ScrCk(f32 *old)
{
    /* A slip: half of the arrows are checked only in every second frame, and only from the previous position. They
       pass through what is on the way of the frame between. */
    if (getId() == EM_ID_TAMA_YUMI || getId() == EM_ID_TAMA_EM24_ARROW) {
        if ((u32)Game.get_pRoom()->gameFrameCnt % 2 == 1 && uniqueId % 2)
            return 0;
    }

    u32 kind = 0;
    switch (wallKind) {
    case WALL_SHOT:
        kind = ATARI_SHOT;
        break;
    case WALL_GROUND:
        kind = ATARI_GROUND;
        break;
    case WALL_GROUND_PL:
        kind = ATARI_GROUND_PL;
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

/* Returns whether the projectile has hit somebody or an obstacle. */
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
        effect_sys.emi_set(EFF_BROKEN, (*partsMat(getPartsPtr(PARTS_ROOT)))[3], NULL, NULL, NULL, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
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
        effect_sys.emi_set(EFF_BROKEN, (*partsMat(getPartsPtr(PARTS_ROOT)))[3], NULL, NULL, NULL, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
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

/* Stays in its place, invisible, and attacks there until its time is over. */
int cTobiBase::Taiki_move()
{
    Hide();
    if (getId() == EM_ID_TAMA_TAIKI_2) {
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

/* A rock: breaks on the ground, on a wall, when it hits Tadakatsu, and when an attack destroys it. */
int cTobiBase::Iwa_move()
{
    VEC old;
    VEC normal = {0.0f, 0.0f, 0.0f, 1.0f};
    u32 hit;
    u32 flag = 0;
    int isEnd = 0;

    copyVec(old, pos);
    switch (moveStep) {
    case IWA_START:
        copyVec(oldPos, pos);
        moveStep++;
        /* fall through */
    case IWA_FLY: {
        if (check_damage()) {
            effect_sys.emi_set(EFF_COM_IWA_BROKEN, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_IWA, pos, 0, 0, 0, 0);
            timer = 60;
            moveStep++;
            break;
        }
        capVu0AddVectorXYZ(pos, pos, move);
        pos[1] += speedY;
        speedY -= gravity;
        ang[0] -= 0.2f;
        ang[0] = Adjust_theta(ang[0]);
        PartsWorldCalc();
        if (effTimer == 0) {
            effect_sys.emi_set(EFF_IWA_SMOKE, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            effTimer = 3;
        } else {
            effTimer--;
        }
        if (Tobi_AtkCk() == 1) {
            /* it passes through everybody else */
            for (u16 i = 0; i < atkHitEmNum; i++) {
                cEnemyHuman *em = getAtkHitEmPtr(i);
                if (em->getId() == LORD_TADAKATSU || em->getId() == EM_ID_PL_TOP + LORD_TADAKATSU)
                    isEnd = 1;
            }
        }
        u32 *poly = cAD.HitCheck(hit, old, pos, ATARI_WALL | ATARI_GROUND, 0, 0, NULL, NULL);
        if (hit) {
            VEC point;

            cAD.getKoten(poly, 0, point);
            copyVec(pos, point);
            cAD.getHosen(poly, 0, normal);
            cAD.getFlag(poly, 0, flag);
            isEnd = 1;
        } else if (!CheckDistance(pos, startPos, 600.0f)) {
            isEnd = 1;
        }
        if (isEnd == 1) {
            VEC up;

            timer = 60;
            moveStep++;
            up[0] = 0.0f;
            up[1] = 1.0f;
            up[2] = 0.0f;
            up[3] = 1.0f;
            if (sceVu0InnerProduct(up, normal) > 0.7f) { /* the ground, not a wall */
                if (flag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_IWA_WATER, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                else
                    effect_sys.emi_set(EFF_IWA_GROUND, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            } else {
                effect_sys.emi_set(EFF_COM_IWA_BROKEN, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_IWA, pos, 0, 0, 0, 0);
            /* the pieces: they hit everybody, but do not harm the player and his allies */
            atk.flag = ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            atk.range = atkRange = 10.0f;
            Tobi_AtkCk();
        }
        break;
    }
    case IWA_BROKEN:
        Hide();
        PartsWorldCalc();
        if (--timer <= 0) {
            TB_del_eff();
            return 1;
        }
        break;
    }
    return 0;
}

/* The large arrow turns towards its target and explodes when it hits something or its time is over. */
int cTobiBase::Pl07_bigarrow_move()
{
    VEC old;

    copyVec(old, pos);
    switch (moveStep) {
    case BIGARROW_FLY:
        {
            VEC to;
            int isAim = 0;

            copyVec(old, pos);
            if (isHoming) {
                if (target) {
                    if (target->isEmDie() || (*target->getEmflg() & EMFLG_NO_HIT))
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
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 30.0f, (cPl::CPL_ATK_TYPE)atk.type, 3, atk.hitSe);
            atkRange = atk.range;
            {
                VEC effPos = {0.0f, 0.0f, 0.0f, 1.0f};
                VEC effAng = {0.0f, 0.0f, 0.0f, 1.0f};
                MTX rot;

                sceVu0RotMatrixY(rot, unitMat, ang[1]);
                sceVu0ApplyMatrix(effPos, rot[0], effPos);
                capVu0AddVectorXYZ(effPos, pos, effPos);
                effect_sys.emi_set(EFF_BIGARROW_HIT, effPos, effAng, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_THUNDER, pos, 0, 0, 0, 0);
        }
        break;
    case BIGARROW_HIT:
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

/* Lightning strikes the ground for 120 frames where the arrow ends. */
int cTobiBase::Pl07_lightning_move()
{
    VEC old;

    copyVec(old, pos);
    switch (moveStep) {
    case LIGHTNING_FLY:
        Tobi_move();
        PartsWorldCalc();
        Tobi_AtkCk();
        if (Tobi_ScrCk(old) == 1 || --timer <= 0) {
            VEC point;
            VEC from;
            VEC to;
            u32 hit;
            cPl *pl = dynamic_cast<cPl *>(owner);

            TB_del_eff();
            moveStep++;
            timer = 120;
            pl->set_plAtkWork(&atk, 25.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitSe);
            atkRange = atk.range;
            ang[0] = 0.0f;
            copyVec(pos, old);
            copyVec(from, pos);
            copyVec(to, pos);
            from[1] += 2.0f;
            to[1] -= 10000.0f;
            u32 *poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
            if (hit) {
                cAD.getKoten(poly, 0, point);
                copyVec(pos, point);
            } else {
                pos[1] = pl->pos[1];
            }
            effect_sys.emi_set(EFF_LIGHTNING_HIT, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            int bank = pl->get_plSeBankNo(cPl::PL_SE_BANK_USERYUHA);
            SndSE.seReq3D(bank, SE_PL07_LIGHTNING, pos, 0, 0, 0, 0);
        }
        break;
    case LIGHTNING_GROUND:
        Hide();
        PartsWorldCalc();
        Tobi_Pl07Lightning_AtkCk();
        if (--timer <= 0) {
            TB_del_eff();
            return 1;
        }
        break;
    }
    return 0;
}

/* Turns towards its target. Nothing uses it. */
int cTobiBase::Homing_move()
{
    VEC to;
    VEC old;

    copyVec(old, pos);
    int isAim = 0;
    if (isHoming) {
        if (target) {
            if (target->isEmDie() || !(*target->getEmflg() & EMFLG_MOVED))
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

/* Passes through everybody; only an obstacle or the end of its range stops it. */
int cTobiBase::Kantsu_move()
{
    VEC old;

    copyVec(old, pos);
    Tobi_move();
    PartsWorldCalc();
    if (getId() == EM_ID_TAMA_PL07_ARROW_CHARGE) {
        f32 height[2] = {2.0f, -2.0f};
        Tobi_UpDown_AtkCk(height, 2);
    } else {
        Tobi_AtkCk();
    }
    if (Tobi_ScrCk(old) == 1) {
        if (getId() == EM_ID_TAMA_PL07_RYUHA4) {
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
                effect_sys.emi_set(EFF_KANTSU_HIT, effPos, effAng, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
        }
        TB_del_eff();
        return 1;
    }
    return 0;
}

/* The wooden log that a ninja leaves in his place: falls down, tips over, lies there and fades out. */
int cTobiBase::Drop_move()
{
    VEC old;
    VEC step = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX rot;
    VEC now;

    copyVec(old, pos);
    switch (rno2) {
    case DROP_FALL:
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
    case DROP_TIP:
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
    case DROP_LIE:
        if (count == 0)
            copyMtx(getWMat2(), get_oldWMat());
        if (count > 20)
            rno2++;
        count++;
        break;
    case DROP_FADE:
        if (alpha > 16) {
            alpha -= 16;
            break;
        }
        return 1;
    }
    return 0;
}

/* A bomb that falls down and explodes after a while. Nothing uses it. */
int cTobiBase::NinBomb_move()
{
    VEC old;
    VEC step = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX rot;
    VEC now;

    copyVec(old, pos);
    switch (rno2) {
    case NINBOMB_FALL:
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
    case NINBOMB_TIP:
        if (ang[2] < -PI) {
            ang[2] = -PI;
            count = 0;
            rno2++;
        } else {
            ang[0] -= 0.15f; /* a slip: ang[2] is the angle that is checked, so this state never ends */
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
    case NINBOMB_LIE:
        Bomb_line_move();
        if (count > 40)
            rno2++;
        count++;
        break;
    case NINBOMB_EXPLODE:
        Bomb_atk(pos, atk.power, 20.0f, EFF_BAKUHATU_GROUND);
        return 1;
    }
    return 0;
}

/* Turns joint 1 of a bomb, the fuse, a little. */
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

/* Turns downwards more and more and explodes. */
int cTobiBase::Taiho_move()
{
    VEC old;

    copyVec(old, pos);
    switch (moveStep) {
    case TAIHO_FLY:
        ang[0] = Adjust_theta(ang[0] + targetPos[0] * (PI / 180.0f));
        if (ang[0] < -PI / 2 || ang[0] > PI / 2)
            ang[0] = PI / 2;
        Tobi_move();
        PartsWorldCalc();
        if (Tobi_EndCk(old) == 1) {
            timer = 30;
            moveStep++;
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 30.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitSe);
            atkRange = atk.range;
            if (hitWall && !(hitFlag & (FLOOR_80 | ATARI_WALL_PL))) {
                effect_sys.emi_set(EFF_BAKUHATU_GROUND, getPartsPtr(PARTS_ROOT)->getWMat2()[3], NULL, NULL, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            } else {
                effect_sys.emi_set(EFF_COM_BAKUHATU, getPartsPtr(PARTS_ROOT)->getWMat2()[3], NULL, NULL, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_BAKUHATU, pos, 0, 0, 0, 0);
        }
        break;
    case TAIHO_HIT:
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

/* Walks straight ahead, spins around and explodes, when it hits somebody or after a while. */
int cTobiBase::Xavi_move()
{
    VEC old;
    VEC center;

    copyVec(old, pos);
    switch (moveStep) {
    case XAVI_WALK:
        Tobi_move();
        if (Xavi_move_sub(old))
            moveStep++;
        /* fall through */
    case XAVI_STAND:
        motion.moveMotion();
        PartsWorldCalc();
        center[0] = center[2] = 0.0f;
        center[1] = 5.0f;
        center[3] = 1.0f;
        sceVu0ApplyMatrix(center, worldMat[0][0], center);
        if (Tobi_AtkCk_Sub(center, center) == 1) {
            moveStep = XAVI_HIT;
            timer = 30;
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 15.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitSe);
            atkRange = atk.range;
            effect_sys.emi_set(EFF_BAKUHATU_GROUND, getPartsPtr(PARTS_ROOT)->getWMat2()[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        } else if (--timer <= 0) {
            timer = 75;
            count = 0;
            effTimer = 0;
            moveStep++; /* from XAVI_WALK this leads to XAVI_STAND: it stands for these 75 frames too */
        }
        break;
    case XAVI_TURN:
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
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 15.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitSe);
            atkRange = atk.range;
            effect_sys.emi_set(EFF_BAKUHATU_GROUND, getPartsPtr(PARTS_ROOT)->getWMat2()[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_BAKUHATU, pos, 0, 0, 0, 0);
        } else if (--count <= 0) {
            dynamic_cast<cPl *>(owner)->plSeReq3D(cPl::PL_SE_BANK_RYUHA0 + ryuhaIdx, SE_PL11_XAVI, pos);
            count = 55;
        }
        effTimer %= 6;
        if (effTimer == 0)
            effect_sys.emi_set(EFF_XAVI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        effTimer++;
        break;
    case XAVI_HIT:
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

/* Puts it on the ground. Returns whether a wall has stopped it. */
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
    cAD.HitCheck(hit, from, to, ATARI_WALL_PL, 0, 0, NULL, NULL);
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
    u32 *poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, point);
        copyVec(pos, point);
    } else {
        now[1] = old[1];
        copyVec(pos, now);
    }
    return isWall;
}

/* A ball of lightning: an obstacle stops it, but it stays there. It lasts 40 frames, or until its owner ends the special attack. */
int cTobiBase::Denjin_move()
{
    VEC old;

    copyVec(old, pos);
    Tobi_move();
    PartsWorldCalc();
    Tobi_AtkCk();
    switch (moveStep) {
    case DENJIN_FLY:
        if (Tobi_ScrCk(old) == 1) {
            moveStep++;
            syosoku = 0.0f;
            pos = old;
        }
        /* fall through */
    case DENJIN_STAND:
        if (timer % 3 == 0)
            effect_sys.emi_set(EFF_DENJIN, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (timer % 6 == 0)
            effect_sys.emi_set(EFF_DENJIN_BOLT, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        timer++;
        timer %= 18;
        {
            cPl *pl = dynamic_cast<cPl *>(owner);
            if (--effTimer <= 0 || !pl->isRyuhaNow() || pl->nowAttackType != cPl::CPL_ATK_TYPE_RYUHA4) {
                TB_del_eff();
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* A bomb: explodes on everything that it hits. */
int cTobiBase::Bomb_Drop_move()
{
    VEC old;
    VEC now;

    copyVec(old, pos);
    Tobi_parabola_move();
    copyVec(now, pos);
    if (ang[1] != 0.0f) {
        MTX rot;
        VEC step;

        step[1] = step[0] = 0.0f;
        step[2] = 5.5f;
        step[3] = 1.0f;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[0]); /* GUESS: a slip, Y instead of X */
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(step, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, step);
        PartsWorldCalc();
        copyVec(pos, now);
    } else {
        PartsWorldCalc();
    }
    if (Tobi_AtkCk() == 1) {
        effect_sys.eff_del(EFF_BOMB_KAGE, cEFF_SYSTEM::EFF_KIND_2, worldMat, this, 0);
        Bomb_atk(pos, atk.power, 20.0f, EFF_COM_BAKUHATU);
        return 1;
    }

    VEC point;
    VEC normal;
    VEC up;
    u32 hit;
    int isHit = 0;
    u32 *poly = cAD.HitCheck(hit, old, pos, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, point);
        copyVec(pos, point);
        cAD.getHosen(poly, 0, normal);
        isHit = 1;
    } else if (!CheckDistance(pos, startPos, 600.0f)) {
        effect_sys.eff_del(EFF_BOMB_KAGE, cEFF_SYSTEM::EFF_KIND_2, worldMat, this, 0);
        return 1;
    }
    if (isHit) {
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        up[3] = 1.0f;
        if (sceVu0InnerProduct(up, normal) > 0.7f) { /* the ground, not a wall */
            effect_sys.eff_del(EFF_BOMB_KAGE, cEFF_SYSTEM::EFF_KIND_2, worldMat, this, 0);
            Bomb_atk(pos, atk.power, 20.0f, EFF_BAKUHATU_GROUND);
        } else {
            effect_sys.eff_del(EFF_BOMB_KAGE, cEFF_SYSTEM::EFF_KIND_2, worldMat, this, 0);
            Bomb_atk(pos, atk.power, 20.0f, EFF_COM_BAKUHATU);
        }
        return 1;
    }
    return 0;
}

/* An explosion at center: it hits everybody near, on both sides. */
void cTobiBase::Bomb_atk(f32 *center, f32 power, f32 range, u32 effect)
{
    ATK_CK_WORK bomb;

    bomb.power = power;
    bomb.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    bomb.flag = ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_NO_GUARD;
    bomb.range = range;
    bomb.type = cPl::CPL_ATK_TYPE_NONE;
    bomb.attr = ATK_CK_WORK::ATK_ATTR_NONE;
    bomb.se = ATK_CK_WORK::ATK_SE_WEP010;
    bomb.basaraUpTime = 0;
    bomb.no = 0;
    Attack_ck(*this, center, center, bomb);
    effect_sys.emi_set(effect, center, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_BAKUHATU, center, 0, 0, 0, 0);
}

/* A flash that stays in its place and attacks twice, the second time with the data of the next step. */
int cTobiBase::Senko_move()
{
    switch (moveStep) {
    case SENKO_ATTACK_1:
        Tobi_AtkCk();
        PartsWorldCalc();
        if (--timer <= 0) {
            timer = 5;
            moveStep++;
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 30.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitSe);
        }
        break;
    case SENKO_ATTACK_2:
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

/* shotKind 0 is the visible shot that flies up. The others follow it and come down several times, each time from the
   point that they had reached. */
int cTobiBase::Arrowrain_move()
{
    switch (moveStep) {
    case ARROWRAIN_UP:
        Tobi_move();
        PartsWorldCalc();
        if (!shotKind) {
            Tobi_AtkCk();
            if (--timer <= 0) {
                timer = 200;
                moveStep++;
                effect_sys.emi_set(EFF_ARROWRAIN_START, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                effect_sys.eff_del(EFF_ARROWRAIN_UP, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_ROOT)), this, 0);
                cPl *pl = dynamic_cast<cPl *>(owner);
                int bank = pl->get_plSeBankNo(cPl::PL_SE_BANK_PL);
                int se = pl->change_plEmSeCode(cPl::PL_SE_BANK_PL, SE_PL07_ARROWRAIN_UP);
                SndSE.seReq3D(bank, se, pos, 0, 0, 0, 0);
            }
        } else {
            if (--timer <= 0) {
                Hide();
                timer = 20;
                effTimer = 180;
                moveStep++;
            }
        }
        break;
    case ARROWRAIN_WAIT:
        Hide();
        PartsWorldCalc();
        if (--timer <= 0) {
            if (shotKind) {
                moveStep++;
                Show();
                syosoku = 8.0f;
                copyVec(targetPos, pos);
                effect_sys.emi_set(EFF_ARROWRAIN, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            } else {
                TB_del_eff();
                return 1;
            }
        }
        break;
    case ARROWRAIN_DOWN_START: {
        moveStep = ARROWRAIN_DOWN;
        copyVec(pos, targetPos);
        /* downwards and sideways, in degrees; the last one is never used */
        f32 angle[11][2] = {{30.0f, 0.0f},   {75.0f, 0.0f},   {45.0f, 30.0f},  {45.0f, -30.0f},  {45.0f, 90.0f}, {75.0f, 120.0f},
                            {45.0f, 150.0f}, {45.0f, -90.0f}, {75.0f, -120.0f}, {45.0f, -150.0f}, {60.0f, 180.0f}};
        u8 no = (shotKind - 1) % 10;
        ang[0] = Adjust_theta(angle[no][0] * (PI / 180.0f));
        ang[1] = Adjust_theta(owner->ang[1] + (angle[no][1] + ((int)(GameRnd() % 40) - 20)) * (PI / 180.0f));
        if ((shotKind - 1) % 4 == 0) {
            cPl *pl = dynamic_cast<cPl *>(owner);
            int bank = pl->get_plSeBankNo(cPl::PL_SE_BANK_PL);
            int se = pl->change_plEmSeCode(cPl::PL_SE_BANK_PL, SE_PL07_ARROWRAIN);
            SndSE.seReq3D(bank, se, pos, 0, 0, 0, 0);
        }
    }
        /* fall through */
    case ARROWRAIN_DOWN: {
        VEC old;

        copyVec(old, pos);
        if (effTimer > 0)
            effTimer--;
        Tobi_move();
        PartsWorldCalc();
        Tobi_AtkCk();
        if (Tobi_ScrCk(old) == 1) {
            effect_sys.emi_set(EFF_ARROWRAIN_HIT, pos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            if (effTimer <= 0) {
                TB_del_eff();
                return 1;
            }
            moveStep = ARROWRAIN_DOWN_START;
        }
        break;
    }
    }
    return 0;
}

/* Rolls over the ground and grows, until it reaches a wall or 50 frames have passed. */
int cTobiBase::Pl08_snowball_move()
{
    VEC step = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX rot;
    VEC old;
    VEC ground;
    VEC to;
    VEC from;
    u32 hit;
    f32 rate = 0.1f;
    u32 *poly;

    switch (moveStep) {
    case SNOWBALL_START:
        effTimer = 1;
        speedY = 4.0f; /* here: height of its centre above the ground */
        isHitNow = 0;
        moveStep++;
        cParts::scale[0] = 0.1f;
        cParts::scale[1] = 0.1f;
        cParts::scale[2] = 0.1f;
        /* fall through */
    case SNOWBALL_GROW:
        copyVec(old, pos);
        copyVec(oldPos, pos);
        step[2] = syosoku;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, move);
        if (Pl08_snowball_move_sub(old)) {
            isHitNow = 0;
            moveStep = SNOWBALL_BREAK;
            break;
        }
        copyVec(to, pos);
        copyVec(from, pos);
        from[1] = pos[1] + 5.0f;
        to[1] = -500.0f;
        poly = cAD.HitCheck(hit, from, to, ATARI_GROUND, 0, 0, NULL, NULL);
        if (hit) {
            cAD.getKoten(poly, 0, from);
            pos[1] = from[1];
            copyVec(ground, pos);
        }
        cParts::scale[0] += rate;
        cParts::scale[1] += rate;
        cParts::scale[2] += rate;
        if (cParts::scale[0] > 1.0f)
            cParts::scale[2] = cParts::scale[1] = cParts::scale[0] = 1.0f;
        speedY += timer * rate;
        pos[1] += speedY;
        ang[0] += 0.4f;
        ang[0] = Adjust_theta(ang[0]);
        PartsWorldCalc();
        if (timer % 6 == 0)
            effect_sys.emi_set(EFF_SNOWBALL, ground, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        atk.range = atkRange = cParts::scale[0] * 10.0f;
        if (Tobi_AtkCk()) {
            isHitNow = 1;
            cPl *pl = dynamic_cast<cPl *>(owner);
            int bank = pl->get_plSeBankNo(cPl::PL_SE_BANK_PLCOM);
            int se = pl->change_plEmSeCode(cPl::PL_SE_BANK_PLCOM, SE_SNOWBALL_HIT);
            SndSE.seReq3D(bank, se, pos, 0, 0, 0, 0);
        }
        if (timer++ >= 10) {
            isHitNow = 0;
            moveStep++;
            atk.range = atkRange = 10.0f;
        }
        break;
    case SNOWBALL_ROLL:
        copyVec(old, pos);
        copyVec(oldPos, pos);
        step[2] = syosoku;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, move);
        if (Pl08_snowball_move_sub(old)) {
            isHitNow = 0;
            moveStep++;
            break;
        }
        copyVec(to, pos);
        copyVec(from, pos);
        from[1] = pos[1] + 5.0f;
        to[1] = -500.0f;
        poly = cAD.HitCheck(hit, from, to, ATARI_GROUND, 0, 0, NULL, NULL);
        if (hit) {
            cAD.getKoten(poly, 0, from);
            pos[1] = from[1];
            copyVec(ground, pos);
        }
        speedY = 15.0f;
        pos[1] += speedY;
        ang[0] += 0.4f;
        ang[0] = Adjust_theta(ang[0]);
        PartsWorldCalc();
        syosoku -= syosoku / 64.0f;
        if (Tobi_AtkCk()) {
            isHitNow = 1;
            for (int i = 0; i < atkHitEmNum; i++) {
                /* nothing is done with them */
            }
            cPl *pl = dynamic_cast<cPl *>(owner);
            int bank = pl->get_plSeBankNo(cPl::PL_SE_BANK_PLCOM);
            int se = pl->change_plEmSeCode(cPl::PL_SE_BANK_PLCOM, SE_SNOWBALL_HIT);
            SndSE.seReq3D(bank, se, pos, 0, 0, 0, 0);
        }
        if (timer % 6 == 0)
            effect_sys.emi_set(EFF_SNOWBALL, ground, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (timer++ >= 50) {
            isHitNow = 0;
            moveStep++;
        }
        break;
    case SNOWBALL_BREAK: {
        isHitNow = 0;
        cPl *pl = dynamic_cast<cPl *>(owner);
        int bank = pl->get_plSeBankNo(cPl::PL_SE_BANK_PL);
        int se = pl->change_plEmSeCode(cPl::PL_SE_BANK_PL, SE_PL08_SNOW_BREAK);
        SndSE.seReq3D(bank, se, pos, 0, 0, 0, 0);
        moveStep++;
        break;
    }
    case SNOWBALL_WAIT:
        moveStep++;
        break;
    case SNOWBALL_END:
        effect_sys.emi_set(EFF_SNOWBALL_BROKEN, getWMat2()[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        TB_del_eff();
        return 1;
    }
    return 0;
}

/* Puts it on the ground. Returns whether a wall has stopped it. */
int cTobiBase::Pl08_snowball_move_sub(f32 *old)
{
    VEC now;
    VEC point;
    VEC from;
    VEC to;
    u32 hit;
    int isWall = 0;

    copyVec(from, old);
    copyVec(to, pos);
    from[1] += 10.0f * 0.01f;
    to[1] += 10.0f * 0.01f;
    u32 *poly = cAD.HitCheck(hit, from, to, ATARI_WALL_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, point);
        copyVec(now, point);
        isWall = 1;
    } else {
        copyVec(now, pos);
    }
    copyVec(from, now);
    copyVec(to, now);
    from[1] += 50.0f;
    to[1] -= 10000.0f;
    poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, point);
        copyVec(pos, point);
    } else {
        now[1] = old[1];
        copyVec(pos, now);
    }
    return isWall;
}

/* Passes through everybody. It ends at an obstacle, when its time is over or when its owner ends the special attack. */
int cTobiBase::Hadouken_move()
{
    VEC old;

    copyVec(old, pos);
    Tobi_move();
    PartsWorldCalc();
    Tobi_AtkCk();
    if (Tobi_ScrCk(old) == 1 || --effTimer <= 0) {
        TB_del_eff();
        return 1;
    }
    timer %= 3;
    if (timer == 0)
        effect_sys.emi_set(EFF_HADOUKEN, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    timer++;
    cPl *pl = dynamic_cast<cPl *>(owner);
    if (!pl->isRyuhaNow() || pl->nowAttackType != cPl::CPL_ATK_TYPE_RYUHA4) {
        TB_del_eff();
        return 1;
    }
    return 0;
}

/* A shot from the weapon of cPl13: turns downwards and explodes. */
int cTobiBase::Offence_move()
{
    VEC old;

    copyVec(old, pos);
    switch (moveStep) {
    case OFFENCE_FLY:
        ang[0] = Adjust_theta(ang[0] + 3.5f * (PI / 180.0f));
        if (ang[0] < -PI / 2 || ang[0] > PI / 2)
            ang[0] = PI / 2;
        Tobi_move();
        PartsWorldCalc();
        if (Tobi_EndCk(old) == 1) {
            timer = 30;
            moveStep++;
            dynamic_cast<cPl *>(owner)->set_plAtkWork(&atk, 30.0f, (cPl::CPL_ATK_TYPE)atk.type, 2, atk.hitSe);
            atkRange = atk.range;
            {
                u32 effNo[3] = {EFF_OFFENCE, EFF_OFFENCE_2, 0};

                effect_sys.emi_set(effNo[shotKind], NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            }
            if (shotKind)
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_THUNDER, pos, 0, 0, 0, 0);
            else
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_BAKUHATU, pos, 0, 0, 0, 0);
        }
        break;
    case OFFENCE_HIT:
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

/* A small snowball, thrown from the air. */
int cTobiBase::Pl08_jsb_move()
{
    VEC old;
    VEC step = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX rot;

    switch (moveStep) {
    case JSB_FLY:
        copyVec(old, pos);
        if (check_damage()) {
            effect_sys.emi_set(EFF_JSB_BROKEN, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            moveStep++;
            break;
        }
        step[2] = syosoku;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, move);
        pos[1] -= gravity * 150.0f;
        PartsWorldCalc();
        if (Tobi_EndCk(old) == 1) {
            effect_sys.emi_set(EFF_JSB_BROKEN, getPartsPtr(PARTS_ROOT)->getWMat2()[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            moveStep++;
        }
        break;
    case JSB_WAIT:
    case JSB_WAIT_2:
        moveStep++;
        break;
    case JSB_END:
        return 1;
    }
    return 0;
}

/* Passes through everybody and breaks on the ground or at another obstacle. */
int cTobiBase::Pl08_snowman_move()
{
    VEC old;
    f32 size = 1.0f;

    copyVec(old, pos);
    switch (moveStep) {
    case SNOWMAN_START:
        size += (int)(GameRnd() % 50) * 0.01f;
        cParts::scale[0] *= size;
        cParts::scale[1] *= size;
        cParts::scale[2] *= size;
        effTimer = GameRnd() % 30 - 15;
        if (effTimer == 0)
            effTimer = 1;
        moveStep++;
        /* fall through */
    case SNOWMAN_FLY:
        ang[0] = 0.0f;
        ang[1] = Adjust_theta(ang[1] + effTimer * (PI / 180.0f));
        capVu0AddVectorXYZ(pos, pos, move);
        pos[1] += speedY;
        speedY -= gravity;
        Tobi_AtkCk();
        PartsWorldCalc();
        if (Tobi_ScrCk(old) == 1) {
            SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_BAKUHATU, pos, 0, 0, 0, 0);
            effect_sys.emi_set(EFF_SNOWMAN_BROKEN, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            moveStep++;
        }
        break;
    case SNOWMAN_BREAK: {
        cPl *pl = dynamic_cast<cPl *>(owner);
        int bank = pl->get_plSeBankNo(cPl::PL_SE_BANK_PL);
        int se = pl->change_plEmSeCode(cPl::PL_SE_BANK_PL, SE_PL08_SNOW_BREAK);
        SndSE.seReq3D(bank, se, pos, 0, 0, 0, 0);
        moveStep++;
        break;
    }
    case SNOWMAN_WAIT:
        moveStep++;
        break;
    case SNOWMAN_END:
        return 1;
    }
    return 0;
}

/* The hawk dives, glides close to the ground and rises again; at a wall it flies away upwards. */
int cTobiBase::Pl14_hawk_move()
{
    VEC old;
    VEC step = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX rot;
    VEC to;
    VEC from;
    VEC angle = {0.0f, 0.0f, 0.0f, 1.0f};
    u32 hit;
    f32 height; /* count / 10 */
    u32 *poly;

    copyVec(old, pos);
    switch (moveStep) {
    case HAWK_START:
        gravity = 2.0f;
        timer = 0;
        effTimer = 0;
        speedY = -5.5f;
        motion.setMotion(motionPtr, 0, NULL, 0, sequencePtr, 0, 0.0f, 0.0f, _Motion::FLAG_LOOP);
        cParts::scale[0] = 2.0f;
        cParts::scale[1] = 2.0f;
        cParts::scale[2] = 2.0f;
        count = GameRnd() % 7 | 8; /* height above the ground at which it glides */
        moveStep++;
        /* fall through */
    case HAWK_DIVE:
        if (effCount % 6 == 0) {
            if (hawkEffNo == 0)
                effect_sys.emi_set(EFF_HAWK_FEATHER, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            else
                effect_sys.emi_set(EFF_HAWK_FEATHER_2, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        motion.moveMotion();
        pos[1] += speedY;
        gravity -= gravity * 0.3f;
        speedY += gravity;
        step[2] = syosoku;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, move);
        copyVec(to, pos);
        copyVec(from, pos);
        from[1] = 5000.0f;
        to[1] = -1000.0f;
        poly = cAD.HitCheck(hit, from, to, ATARI_GROUND, 0, 0, NULL, NULL);
        if (hit) {
            cAD.getKoten(poly, 0, from);
            height = count * 0.1f;
            f32 ground = from[1] + height * 10.0f;
            if (pos[1] <= ground) {
                pos[1] = ground;
                moveStep++;
                motion.setMotion(motionPtr, 1, NULL, 0, sequencePtr, 1, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
            }
        } else {
            moveStep++;
            motion.setMotion(motionPtr, 1, NULL, 0, sequencePtr, 1, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        }
        if (timer++ >= 240) {
            moveStep++;
            motion.setMotion(motionPtr, 1, NULL, 0, sequencePtr, 1, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        }
        Tobi_AtkCk();
        CalculateAngle_mat(angle, rot);
        ang[0] = angle[0];
        ang[1] = angle[1];
        ang[2] = angle[2];
        PartsWorldCalc();
        if (Tobi_ScrCk(old) == 1) {
            timer = 0;
            ang[0] = -PI / 4;
            moveStep = HAWK_WALL;
            if (hawkEffNo == 0)
                effect_sys.emi_set(EFF_HAWK_HIT, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            else
                effect_sys.emi_set(EFF_HAWK_HIT_2, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            motion.setMotion(motionPtr, 1, NULL, 0, sequencePtr, 1, 0.0f, 0.0f, _Motion::FLAG_LOOP);
        }
        break;
    case HAWK_MOTION:
        timer = 0;
        if (effTimer == 0 && motion.moveMotion() == _Motion::STATE_END) {
            effTimer = 1;
            moveStep++;
        }
        /* fall through */
    case HAWK_MOTION_END:
        if (effTimer == 1) {
            motion.setMotion(motionPtr, 0, NULL, 0, sequencePtr, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
            moveStep++;
        }
        /* fall through */
    case HAWK_GLIDE:
        if (effCount % 6 == 0) {
            if (hawkEffNo == 0)
                effect_sys.emi_set(EFF_HAWK_FEATHER, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            else
                effect_sys.emi_set(EFF_HAWK_FEATHER_2, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        step[2] = syosoku;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, move);
        copyVec(to, pos);
        copyVec(from, pos);
        from[1] = 5000.0f;
        to[1] = -1000.0f;
        poly = cAD.HitCheck(hit, from, to, ATARI_GROUND, 0, 0, NULL, NULL);
        if (hit) {
            cAD.getKoten(poly, 0, from);
            height = count * 0.1f;
            f32 ground = from[1] + height * 10.0f;
            if (pos[1] <= ground)
                pos[1] = ground;
        }
        if (timer++ >= 50) {
            timer = 0;
            ang[0] = -PI / 4;
            if (hawkEffNo == 0)
                effect_sys.emi_set(EFF_HAWK_HIT, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            else
                effect_sys.emi_set(EFF_HAWK_HIT_2, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            moveStep++;
            motion.setMotion(motionPtr, 1, NULL, 0, sequencePtr, 1, 0.0f, 0.0f, _Motion::FLAG_LOOP);
        }
        Tobi_AtkCk();
        CalculateAngle_mat(angle, rot);
        ang[0] = angle[0];
        ang[1] = angle[1];
        ang[2] = angle[2];
        PartsWorldCalc();
        if (Tobi_ScrCk(old) == 1) {
            timer = 0;
            ang[0] = -PI / 4;
            moveStep = HAWK_WALL;
            if (hawkEffNo == 0)
                effect_sys.emi_set(EFF_HAWK_HIT, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            else
                effect_sys.emi_set(EFF_HAWK_HIT_2, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            motion.setMotion(motionPtr, 1, NULL, 0, sequencePtr, 1, 0.0f, 0.0f, _Motion::FLAG_LOOP);
        }
        break;
    case HAWK_RISE:
        motion.moveMotion();
        pos[1] -= speedY;
        gravity -= gravity * 0.3f;
        speedY -= gravity;
        step[2] = syosoku * 0.5f;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, move);
        if (timer++ >= 10) {
            timer = 0;
            ang[0] = -PI / 8;
            speedY = -5.0f;
            gravity = 2.0f;
            moveStep++;
        }
        PartsWorldCalc();
        break;
    case HAWK_LEAVE:
        motion.moveMotion();
        pos[1] -= speedY;
        gravity -= gravity * 0.3f;
        speedY -= gravity;
        step[2] = syosoku;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, move);
        if (timer++ >= 40) {
            timer = 0;
            TB_del_eff();
            return 1;
        }
        PartsWorldCalc();
        break;
    case HAWK_WALL:
        motion.moveMotion();
        if (timer++ >= 10) {
            timer = 0;
            ang[0] = -PI / 8;
            speedY = -5.0f;
            gravity = 2.0f;
            moveStep++;
        }
        PartsWorldCalc();
        break;
    case HAWK_WALL_LEAVE:
        motion.moveMotion();
        pos[1] -= speedY;
        gravity -= gravity * 0.4f;
        speedY -= gravity;
        step[2] = syosoku / 10.0f;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], step);
        capVu0AddVectorXYZ(pos, pos, move);
        if (timer++ >= 40) {
            timer = 0;
            TB_del_eff();
            return 1;
        }
        PartsWorldCalc();
        break;
    }
    effCount++;
    effCount %= 100;
    return 0;
}

/* Only its effect is visible; it passes through everybody. */
int cTobiBase::Senbon_move()
{
    VEC old;

    copyVec(old, pos);
    switch (moveStep) {
    case SENBON_FLY: {
        VEC step;
        MTX rot;

        Hide();
        step[0] = step[1] = 0.0f;
        step[2] = syosoku;
        step[3] = 1.0f;
        sceVu0RotMatrixY(rot, unitMat, ang[1]);
        sceVu0ApplyMatrix(step, rot[0], step);
        if (shotKind)
            step[1] = -1.5f * 1.2f;
        else
            step[1] = -1.5f;
        capVu0AddVectorXYZ(pos, pos, step);
        PartsWorldCalc();
        Tobi_AtkCk();
        if (Tobi_ScrCk(old) == 1) {
            timer = 30;
            moveStep++;
            effect_sys.emi_set(EFF_SENBON_HIT, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        break;
    }
    case SENBON_HIT:
        Hide();
        PartsWorldCalc();
        if (--timer <= 0) {
            TB_del_eff();
            return 1;
        }
        break;
    }
    return 0;
}

/* Runs over the ground and passes through everybody, up to a wall or the end of its range. */
int cTobiBase::Pl01_l2atk_move()
{
    VEC old;

    copyVec(old, pos);
    switch (moveStep) {
    case L2ATK_MOVE: {
        Tobi_move();
        if (Pl01_l2atk_wall_sub(old) || !CheckDistance(pos, startPos, maxDist))
            moveStep++;
        Pl01_l2atk_grd_sub();
        PartsWorldCalc();
        f32 height[2] = {0.0f, 6.0f};
        Tobi_UpDown_AtkCk(height, 2);
        if (effCount % 2 == 0)
            effect_sys.emi_set(EFF_PL01_L2ATK, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (effCount % 4 == 0)
            effect_sys.emi_set(EFF_PL01_L2ATK_2, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        effCount = (effCount + 1) % 8;
        break;
    }
    case L2ATK_END:
        TB_del_eff();
        return 1;
    }
    return 0;
}

/* Returns whether a wall has stopped it. */
int cTobiBase::Pl01_l2atk_wall_sub(f32 *old)
{
    VEC from;
    VEC to;
    u32 hit;

    copyVec(from, old);
    copyVec(to, pos);
    from[1] += 5.0f;
    to[1] += 5.0f;
    cAD.HitCheck(hit, from, to, ATARI_WALL_PL, 0, 0, NULL, NULL);
    if (hit) {
        copyVec(pos, old);
        return 1;
    }
    return 0;
}

/* Puts it on the ground if that is less than 6 above or below. */
void cTobiBase::Pl01_l2atk_grd_sub()
{
    VEC point;
    VEC from;
    VEC to;
    u32 hit;

    copyVec(from, pos);
    copyVec(to, pos);
    from[1] += 6.0f;
    to[1] -= 6.0f;
    u32 *poly = cAD.HitCheck(hit, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, point);
        copyVec(pos, point);
    }
}
