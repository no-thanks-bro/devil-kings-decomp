/* The weapons of cPl13: his lance with a head that turns, the weapon that changes its form with his mode, the wheel of the super combo
   and the four shields. */
#include "cObj.h"
#include "cPlWep1300.h"
#include "cPl13.h"
#include "cPlMain.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmBase.h"
#include "cEmCtrl.h"
#include "caplib.h"
#include "global.h"

/* The motions of the weapon that changes its form: for each mode the change, the form itself and the change back,
   which the mode of the forest does not have. The mode of fire has a second form (OFFENCE) and a shot for each of the two */
enum
{
    MOT_WAIT = 0,
    MOT_WIND = 130,
    MOT_WIND_LOOP = 131,
    MOT_WIND_END = 132,
    MOT_FOREST = 140,
    MOT_FOREST_LOOP = 141,
    MOT_FIRE = 150,
    MOT_FIRE_LOOP = 151,
    MOT_FIRE_END = 152,
    MOT_FIRE_SHOT = 153,
    MOT_FIRE_OFFENCE_LOOP = 154,
    MOT_FIRE_OFFENCE_SHOT = 155,
    MOT_MOUNTAIN = 160,
    MOT_MOUNTAIN_LOOP = 161,
    MOT_MOUNTAIN_END = 162
};

/* The motions of the shields: MOT_SHIELD_START and MOT_SHIELD_END have one for each of the four shields */
enum
{
    MOT_SHIELD_START = 0,
    MOT_SHIELD_LOOP = 4,
    MOT_SHIELD_END = 5
};

enum
{
    EFF_WIND_END = 0x3D7,
    EFF_SHIELD_START = 0x3DE,
    EFF_SHIELD = 0x3DF
};

/* mode */
enum
{
    MODE_NONE = 0,
    MODE_WIND = 1,
    MODE_FOREST = 2,
    MODE_FIRE = 3,
    MODE_MOUNTAIN = 4
};

/* rno1 of the weapon that changes its form */
enum
{
    R1_NORMAL = 0,
    R1_MODE = 1,
    R1_SP = 2,
    R1_EVENT = 3
};

cPlWep1300::cPlWep1300()
{
}

cPlWep1300::~cPlWep1300()
{
}

void cPlWep1300::Initialize()
{
    int no = 0;

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    switch (subKind) {
    case KIND_MODE:
        attachParent(parentPl, PL_PARTS_TORSO);
        break;
    case KIND_SP:
    case KIND_SHIELD:
        break;
    default:
        if (wepNo != 0)
            attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_L));
        else
            attachParent(parentPl, parentPl->get_jntNo(cPl::CPL_JNT_TBL_HAND_R));
        break;
    }
    attackNum = 3;
    keep_AttackTbl(3);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, no++, 0, 8.0f, 0.0f, 0.0f, 10.0f);
    setAttackTbl(this, no++, 0, 7.0f, 0.0f, 0.0f, 20.0f);
    setAttackTbl(this, no++, 0, 9.0f, 0.0f, 0.0f, 0.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[0][0].partsNo = 0;
    zanzouEff[0][0].effNo = ZANZOU_EFF_NONE;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 1;
}

void cPlWep1300::Release()
{
    commonRelease();
}

void cPlWep1300::r0_init()
{
    rno0 = PL_RNO0_MOVE;
    if (subKind == KIND_MODE)
        modeOld = mode = MODE_NONE;
}

void cPlWep1300::r0_move()
{
    switch (subKind) {
    case KIND_WEP:
        r0_move0();
        break;
    case KIND_MODE:
        r0_move1();
        break;
    case KIND_SP:
        r0_move2();
        break;
    case KIND_SHIELD:
        r0_move3();
        break;
    }
}

/* The lance: plays the motion with the number of the player's motion and turns the head. */
void cPlWep1300::r0_move0()
{
    if (wepFlag & WEP_FLAG_RESET_MOVE)
        rno1 = 0;
    switch (rno1) {
    case 0:
        motion.setMotion(motionPtr, parentPl->motion.motion[MOTION_HALF_0].motionNo, NULL, 0, sequencePtr,
                         parentPl->motion.motion[MOTION_HALF_0].motionNo, 0.0f, 0.0f,
                         parentPl->motion.motion[MOTION_HALF_0].flag);
        rno1 = 1;
        /* fall through */
    case 1:
        motion.moveMotion();
        break;
    }

    cParts *parts = getPartsPtr(1);
    MTX mat;
    VEC trans;

    sceVu0RotMatrixZ(mat, unitMat, 83.0f * PI / 180.0f);
    copyVec(trans, parts->getLMat2()[3]);
    capVu0MulMatrix2(parts->getLMat2(), mat, parts->getLMat2());
    copyVec(parts->getLMat2()[3], trans);
}

/* The weapon that changes its form. A cutscene interrupts it; afterwards it goes on where it was. */
void cPlWep1300::r0_move1()
{
    /* cPl::ckPlFlagBits (-1 = the end) and its mode */
    s16 tbl[] = {
        cPl13::CK_MODE_WIND, MODE_WIND,
        cPl13::CK_MODE_FOREST, MODE_FOREST,
        cPl13::CK_MODE_FIRE, MODE_FIRE,
        cPl13::CK_MODE_MOUNTAIN, MODE_MOUNTAIN,
        -1, -1
    };

    modeOld = mode;
    mode = MODE_NONE;
    for (u16 i = 0; tbl[i * 2] >= 0; i++) {
        if (parentPl->ck_PlFlag(tbl[i * 2])) {
            mode = tbl[i * 2 + 1];
            break;
        }
    }
    if (rno1 != R1_EVENT && parentPl->rno1 == PL_RNO1_EVENT) {
        eventMotionNo = motion.motion[MOTION_HALF_0].motionNo;
        eventFrame = motion.motion[MOTION_HALF_0].frame;
        eventMotionFlag = motion.motion[MOTION_HALF_0].flag;
        eventRno1 = rno1;
        eventRno2 = rno2;
        setRno12(R1_EVENT, 0);
    }
    if (rno1 != R1_SP && rno1 != R1_EVENT && parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_SP)
        setRno12(R1_SP, 0);
    switch (rno1) {
    case R1_NORMAL:
        move1_normal();
        break;
    case R1_MODE:
        move1_mode();
        break;
    case R1_SP:
        move1_sp();
        break;
    case R1_EVENT:
        move1_event();
        break;
    }
}

/* Without a mode it waits; as soon as one is set, R1_MODE takes over. */
void cPlWep1300::move1_normal()
{
    switch (rno2) {
    case 0: /* waits for a mode */
        rno2 = 1;
        motion.setMotion(motionPtr, MOT_WAIT, NULL, 0, sequencePtr, MOT_WAIT, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        /* fall through */
    case 1:
        if (mode) {
            setRno12(R1_MODE, 0);
            move1_mode();
        } else {
            motion.moveMotion();
        }
        break;
    case 2: { /* changes back after a mode */
        u32 motionNo[] = {MOT_WAIT, MOT_WIND_END, MOT_WAIT, MOT_FIRE_END, MOT_MOUNTAIN_END};

        rno2 = 3;
        motion.setMotion(motionPtr, motionNo[modeOld], NULL, 0, sequencePtr, motionNo[modeOld], 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        if (modeOld == MODE_WIND)
            effect_sys.emi_set(EFF_WIND_END, NULL, NULL, getPartsPtr(5)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
    }
        /* fall through */
    case 3:
        if (mode) {
            setRno12(R1_MODE, 0);
            move1_mode();
        } else {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2 = 0;
        }
        break;
    }
}

/* The weapon while a mode of the player runs: it changes its form, keeps it until the mode ends, and in the fire mode
   shoots whenever the player does (CK_FIRE_SHOT). For running and dodging the fire mode has other motions (offence). */
void cPlWep1300::move1_mode()
{
    int no;

    if (mode == MODE_FOREST && parentPl->ck_PlFlag(cPl13::CK_FOREST_START))
        rno2 = 0;
    switch (rno2) {
    case 0: { /* changes its form */
        u32 motionNo[] = {MOT_WAIT, MOT_WIND, MOT_FOREST, MOT_FIRE, MOT_MOUNTAIN};

        rno2++;
        motion.setMotion(motionPtr, motionNo[mode], NULL, 0, sequencePtr, motionNo[mode], 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
    }
        /* fall through */
    case 1:
        if (motion.moveMotion() == _Motion::STATE_END)
            rno2++;
        break;
    case 2: { /* the form of the mode, until the mode ends or, in the mode of fire, a shot */
        u32 motionNo[] = {MOT_WAIT, MOT_WIND_LOOP, MOT_FOREST_LOOP, MOT_FIRE_LOOP, MOT_MOUNTAIN_LOOP};

        rno2++;
        if (mode == MODE_FIRE) {
            ck_offence_motion();
            no = MOT_FIRE_LOOP;
            if (offence)
                no = MOT_FIRE_OFFENCE_LOOP;
        } else {
            no = motionNo[mode];
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 20.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
    }
        /* fall through */
    case 3:
        if (move1_mode_normal_ck())
            break;
        if (mode == MODE_FIRE && ck_offence_motion()) {
            no = MOT_FIRE_LOOP;
            if (offence)
                no = MOT_FIRE_OFFENCE_LOOP;
            motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 20.0f,
                             _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        }
        motion.moveMotion();
        if (mode != MODE_FIRE)
            break;
        parentPl->ckPlFlagBits |= cPl13::CK_FIRE_READY;
        if (!parentPl->ck_PlFlag(cPl13::CK_FIRE_SHOT))
            break;
        rno2++;
        /* fall through */
    case 4: /* the shot; another shot = back to 4, at its end = 2 */
        rno2++;
        ck_offence_motion();
        no = MOT_FIRE_SHOT;
        if (offence)
            no = MOT_FIRE_OFFENCE_SHOT;
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (move1_mode_normal_ck())
            break;
        if (parentPl->ck_PlFlag(cPl13::CK_FIRE_SHOT))
            rno2 = 4;
        if (motion.moveMotion() == _Motion::STATE_END)
            rno2 = 2;
        break;
    }
}

int cPlWep1300::move1_mode_normal_ck()
{
    if (mode == MODE_NONE) {
        rno1 = R1_NORMAL;
        rno2 = 2;
        move1_normal();
        return 1;
    }
    return 0;
}

/* Returns 1 when offence has changed. */
int cPlWep1300::ck_offence_motion()
{
    u32 motionNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
    int now;

    if (mode != MODE_FIRE)
        return 0;
    switch (motionNo) {
    case PL_MOT_RUN:
    case PL_MOT_KAIHI_B:
    case PL_MOT_KAIHI_M:
        now = 1;
        break;
    default:
        now = 0;
        break;
    }
    if (offence != now) {
        offence = now;
        return 1;
    }
    return 0;
}

void cPlWep1300::move1_sp()
{
    switch (rno2) {
    case 0:
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 1:
        if (motion.moveMotion() == _Motion::STATE_END) {
            setRno12(R1_NORMAL, 0);
            move1_normal();
        }
        break;
    }
}

void cPlWep1300::move1_event()
{
    switch (rno2) {
    case 0:
        rno2++;
        motion.setMotion(motionPtr, MOT_WAIT, NULL, 0, sequencePtr, MOT_WAIT, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        /* fall through */
    case 1:
        if (parentPl->rno1 != PL_RNO1_EVENT) {
            rno1 = eventRno1;
            rno2 = eventRno2;
            motion.setMotion(motionPtr, eventMotionNo, NULL, 0, sequencePtr, eventMotionNo, eventFrame, 0.0f,
                             eventMotionFlag);
        } else {
            motion.moveMotion();
        }
        break;
    }
}

/* The wheel of the super combo: small at first, grows from frame 74 to 80 and shrinks again after 413. */
void cPlWep1300::r0_move2()
{
    switch (rno1) {
    case 0: /* hidden until the super combo starts */
        Hide();
        if (parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_SP)
            break;
        rno1++;
        /* fall through */
    case 1:
        rno1++;
        Show();
        motion.setMotion(motionPtr, 0, NULL, 0, sequencePtr, 0, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        spScale = 0.2f;
        /* fall through */
    case 2: { /* until the super combo or its own motion ends */
        if (parentPl->get_nowAttackType() != cPl::CPL_ATK_TYPE_SP) {
            rno1 = 0;
            break;
        }
        f32 plScale = parentPl->cParts::scale[0];

        if (motion.moveMotion() == _Motion::STATE_END) {
            rno1 = 0;
            Hide();
        }
        f32 frame = motion.motion[MOTION_HALF_0].frame;
        f32 scale;

        if (frame >= 0.0f && frame <= 74.0f) {
            scale = plScale * 0.2f;
        } else if (frame > 74.0f && frame <= 80.0f) {
            f32 max = plScale * 1.5f;

            scale = spScale + (max - plScale * 0.2f) / 6.0f;
            if (scale >= max)
                scale = max;
        } else if (frame > 80.0f && frame <= 413.0f) {
            scale = plScale * 1.5f;
        } else {
            scale = spScale - plScale * 1.5f / 10.0f;
            if (scale < 0.0f)
                scale = 0.0f;
        }
        spScale = scale;
        break;
    }
    }
    if (rno1) {
        MTX scaleMat;
        VEC scaleVec;

        sceVu0UnitMatrix(scaleMat);
        scaleVec[2] = spScale;
        scaleVec[1] = spScale;
        scaleVec[0] = spScale;
        scaleVec[3] = 1.0f;
        capVu0MakeScaleMatrix(scaleMat, scaleVec);
        f32(*mat)[4] = getPartsPtr(1)->getLMat2();
        capVu0MulMatrix2(mat, mat, scaleMat);
    }
    copyVec(pos, parentPl->pos);
    copyVec(ang, parentPl->ang);
}

/* A shield of the mode of the forest: one, two or all four appear, by the step of the mode. */
void cPlWep1300::r0_move3()
{
    struct SHIELD_PLACE
    {
        int partsNo;
        VEC ang;
        VEC pos;
    };
    SHIELD_PLACE place[] = {
        {11, {0.0f, PI, 0.0f, 1.0f}, {0.22f, 0.0f, -1.7f, 1.0f}},
        {6, {0.0f, PI, 0.0f, 1.0f}, {-0.22f, 0.0f, -1.7f, 1.0f}},
        {10, {-80.0f * (PI / 180.0f), PI, 0.0f, 1.0f}, {-0.72f, 3.568f, -0.872f, 1.0f}},
        {5, {-80.0f * (PI / 180.0f), -PI, 0.0f, 1.0f}, {0.72f, 3.568f, -0.872f, 1.0f}}
    };

    int motionNo;

    switch (rno1) {
    case 0: { /* hidden until the mode starts */
        Hide();
        if (!parentPl->ck_PlFlag(cPl13::CK_MODE_FOREST))
            break;
        s16 shieldNum[] = {1, 2, 4};
        cPl13 *pl = dynamic_cast<cPl13 *>(parentPl);
        if (shieldNo >= shieldNum[pl->get_mode_step() % 3])
            break;
        rno1++;
        motion.setMotion(motionPtr, MOT_SHIELD_START + shieldNo, NULL, 0, sequencePtr, MOT_SHIELD_START + shieldNo,
                         0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        cParts::scale[0] = cParts::scale[1] = cParts::scale[2] = parentPl->cParts::scale[0];
        ownMotion = 0;
        seReq = 0;
    }
        /* fall through */
    case 1: { /* appears */
        Show();
        if (motion.moveMotion() == _Motion::STATE_END)
            rno1++;
        copyVec(pos, parentPl->pos);
        copyVec(ang, parentPl->ang);
        f32 frame = motion.motion[MOTION_HALF_0].frame;
        if (frame >= 55.0f && frame <= 80.0f) {
            ownMotion %= 4;
            if (!ownMotion)
                effect_sys.emi_set(EFF_SHIELD_START, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            ownMotion++;
        }
        if (isStepOverFw(motion.motion[MOTION_HALF_0].oldFrame, motion.motion[MOTION_HALF_0].frame, 80.0f))
            effect_sys.emi_set(EFF_SHIELD, NULL, NULL, getPartsPtr(0)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        shield_end_ck();
        break;
    }
    case 2: /* attached to an arm of the player, until the mode ends */
        rno1++;
        setMotionSpeed(this, 0.0f);
        attachParent(parentPl, place[shieldNo].partsNo);
        cParts::scale[0] = cParts::scale[1] = cParts::scale[2] = 1.0f;
        motion.setMotion(motionPtr, MOT_SHIELD_LOOP, NULL, 0, sequencePtr, MOT_SHIELD_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        /* fall through */
    case 3:
        copyVec(pos, place[shieldNo].pos);
        copyVec(ang, place[shieldNo].ang);
        motion.moveMotion();
        shield_end_ck();
        break;
    case 4: /* the mode has ended: from frame 27 of the player's motion on it vanishes */
        motion.moveMotion();
        if (parentPl->motion.motion[MOTION_HALF_0].frame < 27.0f)
            break;
        rno1++;
        motionNo = MOT_SHIELD_END + shieldNo;
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (motion.moveMotion() == _Motion::STATE_END) {
            rno1 = 0;
            Hide();
            detachParent();
        } else {
            copyVec(pos, place[shieldNo].pos);
            copyVec(ang, place[shieldNo].ang);
            shield_end_ck();
        }
        break;
    }
}

int cPlWep1300::shield_end_ck()
{
    if (parentPl->get_nowAttackType() == cPl::CPL_ATK_TYPE_SP) {
        rno1 = 0;
        Hide();
        detachParent();
        return 1;
    }
    if (!seReq && !parentPl->ck_PlFlag(cPl13::CK_MODE_FOREST)) {
        rno1 = 4;
        seReq = 1;
    }
    return 0;
}

void cPlWep1300::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        switch (no) {
        case 0:
            pos[2] = 12.0f;
            work.range = 10.0f;
            break;
        case 1:
            pos[2] = 22.0f;
            work.range = 9.0f;
            break;
        case 2:
            pos[2] = 2.0f;
            work.range = 11.0f;
            break;
        }
        break;
    }
}
