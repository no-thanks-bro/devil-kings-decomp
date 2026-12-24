#include "cObj.h"
#include "cPl.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "include_asm.h"
#include "main.h"

/* The bits of a sequence: what happens in this frame of an animation. */
enum PL_SEQ
{
    PL_SEQ_FOOT_L = 0x1, /* GUESS: which side is which */
    PL_SEQ_FOOT_R = 0x2,
    PL_SEQ_ROT_4 = 0x4,
    PL_SEQ_ROT_2 = 0x8,
    PL_SEQ_ATK_R = 0x10,
    PL_SEQ_ATK_R_EFF = 0x20,
    PL_SEQ_ATK_SE = 0x500,
    PL_SEQ_VOICE = 0x200,
    PL_SEQ_SHAKE = 0x800,
    PL_SEQ_CANCEL_NORM = 0x1000,
    PL_SEQ_CANCEL_ATK = 0x2000,
    PL_SEQ_ATK_L_EFF = 0x8000,
    PL_SEQ_ATK_L = 0x10000,
    PL_SEQ_LAND = 0x20000,
    PL_SEQ_DOWN = 0x40000,
    PL_SEQ_CANCEL_HIGH = 0x100000,
    PL_SEQ_NO_BUTTON = 0x200000
};

enum
{
    PL_ID_21 = 21, /* the character without sounds of his own for steps and falls */
    EFF_NONE = 0xFFF
};

void cPl::seqFootEffect(u32 seq)
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (rno1 == 0x40) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_5;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (seq & PL_SEQ_FOOT_R) {
        plFootEffSet((CPL_JNT_TBL)2, kind, group);
        plFootSEReq(0);
    }
    if (seq & PL_SEQ_FOOT_L) {
        plFootEffSet((CPL_JNT_TBL)3, kind, group);
        plFootSEReq(1);
    }
    if (floorFlag & 0x800) {
        VEC effPos;
        f32 waterY = Game.get_pRoom()->getWaterY() + 1.0f;

        copyVec(effPos, pos);
        effPos[1] = waterY;
        if (Game.get_pRoom()->gameFrameCnt % 6u == 0)
            effect_sys.emi_set(2, effPos, 0, 0, this, 0, kind, 0, 0);
        if (Game.get_pRoom()->gameFrameCnt % 20u == 0)
            effect_sys.emi_set(21, effPos, 0, 0, this, 0, kind, 0, 0);
    }
    if ((floorFlag & 0x100) && (seq & (PL_SEQ_ATK_R | PL_SEQ_ATK_L))) {
        if (Game.get_pRoom()->gameFrameCnt % 20u == 0) {
            VEC effPos;

            copyVec(effPos, child->getWMat2()[3]);
            /* by the number of the room */
            u16 effNo[] = {
                0x12A, 0x12B, 0x12C, 0xFFF, 0x12E, 0x12F, 0x130, 0xFFF,
                0xFFF, 0x133, 0xFFF, 0xFFF, 0x135, 0xFFF, 0x137, 0x1EF,
                0x10B, 0x12A, 0x1EF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF,
                0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF,
                0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF,
                0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF
            };
            if (effNo[Game.get_roomNo()] != EFF_NONE)
                effect_sys.emi_set(effNo[Game.get_roomNo()], effPos, 0, 0, this, 0, kind, 0, 0);
        }
    }
}

void cPl::seqLandEffect(u32 seq)
{
    if (seq & PL_SEQ_LAND) {
        if (get_PlId() == PL_ID_21) {
            SndSE.seReq3D(plEmBankNo, 12, pos, 0, 0, 0, 0);
        } else {
            u32 no;

            switch (field_0x7e0) {
            case 0:
            default:
                no = 2;
                break;
            case 1:
                no = 2 + 4;
                break;
            case 2:
                no = 2 + 8;
                break;
            }
            plSEGroundReq(no);
        }
    }
}

void cPl::seqDownEffect(u32 seq)
{
    if (seq & PL_SEQ_DOWN) {
        if (get_PlId() == PL_ID_21) {
            SndSE.seReq3D(plEmBankNo, 13, pos, 0, 0, 0, 0);
        } else {
            u32 no;

            switch (field_0x7e0) {
            case 0:
            default:
                no = 3;
                break;
            case 1:
                no = 3 + 4;
                break;
            case 2:
                no = 3 + 8;
                break;
            }
            plSEGroundReq(no);
        }
    }
}

void cPl::seqRotControl(u32 seq)
{
    if (seq & PL_SEQ_ROT_2)
        plStatus |= 0x2;
    else if (seq & PL_SEQ_ROT_4)
        plStatus |= 0x4;
}

void cPl::seqCallCamVibe(u32 seq)
{
    if (seq & PL_SEQ_SHAKE) {
        if (!check_EmPl())
            CamWork.Start_Shake_Camera();
    }
}

void cPl::seqAtkRBitChk(u32 seq)
{
    if (seq & PL_SEQ_ATK_R)
        plStatus |= 0x2000;
}

void cPl::seqAtkLBitChk(u32 seq)
{
    if (seq & PL_SEQ_ATK_L)
        plStatus |= 0x100000;
}

int cPl::seqCallAtkREffChk(u32 seq)
{
    if (seq & PL_SEQ_ATK_R_EFF)
        return 1;
    return 0;
}

int cPl::seqCallAtkLEffChk(u32 seq)
{
    if (seq & PL_SEQ_ATK_L_EFF)
        return 1;
    return 0;
}

int cPl::seqCallWepAtkSeChk(u32 seq)
{
    if (seq & PL_SEQ_ATK_SE)
        return 1;
    return 0;
}

INCLUDE_ASM(seqCallPlAtkVoiceChk__3cPlUi);

int cPl::seqIsMotCancelableByAtk(u32 seq)
{
    if (seq & PL_SEQ_CANCEL_ATK)
        return 1;
    return 0;
}

int cPl::seqIsMotCancelableByNorm(u32 seq)
{
    if (seq & PL_SEQ_CANCEL_NORM)
        return 1;
    return 0;
}

int cPl::seqIsMotHighLankCancel(u32 seq)
{
    if (seq & PL_SEQ_CANCEL_HIGH)
        return 1;
    return 0;
}

int cPl::seqNoButtonChk(u32 seq)
{
    if (seq & PL_SEQ_NO_BUTTON)
        return 1;
    return 0;
}

/* The dust or the splash of a foot. */
void cPl::plFootEffSet(CPL_JNT_TBL jnt, cEFF_SYSTEM::EFF_KIND kind, u8 group)
{
    MTX *mat = (MTX *)getPartsPtr(jntNo[jnt])->getWMat2();

    if (floorFlag & 0x10) {
        VEC effPos;
        f32 waterY = Game.get_pRoom()->getWaterY() + 1.5f;

        effPos[0] = (*mat)[3][0];
        effPos[1] = waterY;
        effPos[2] = (*mat)[3][2];
        effect_sys.emi_set(167, effPos, 0, 0, 0, 0, kind, 0, group);
    } else {
        u32 no = effect_sys.plLefEffCall(0, floorFlag);

        if (no != EFF_NONE)
            effect_sys.emi_set(no, (*mat)[3], 0, 0, this, 0, kind, 0, group);
    }
}

/* The sound of a foot: 0 or 1. */
void cPl::plFootSEReq(u32 foot)
{
    if (get_PlId() == PL_ID_21) {
        SndSE.seReq3D(plEmBankNo, foot + 10, pos, 0, 0, 0, 0);
    } else {
        switch (field_0x7e0) {
        case 0:
            break;
        case 1:
            foot += 4;
            break;
        case 2:
            foot += 8;
            break;
        }
        plSEGroundReq(foot);
    }
}

/* A sound that depends on the ground. */
void cPl::plSEGroundReq(u32 no)
{
    if (floorFlag & 0x10)
        no += 100;
    else if (floorFlag & 0x4)
        no += 80;
    else
        no += 60;
    SndSE.seReq3D(Game.get_pRoom()->plComBankNo, no, pos, 0, 0, 0, 0);
}
