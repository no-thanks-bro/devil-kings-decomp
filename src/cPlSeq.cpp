/* The player: what the sequence of his motion starts at certain frames, such as effects of the feet, attacks, sounds and
   voices. */
#include "cObj.h"
#include "cPl.h"
#include "AtariCtrl.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "main.h"

enum
{
    EFF_WAVES = 0x2,       /* around the player on FLOOR_WAVES, every 6 frames */
    EFF_WAVES_2 = 0x15     /* the same, every 20 frames */
};

/* The effect and the sound of a step; also the waves around him in water, and an effect when he attacks in grass. */
void cPl::seqFootEffect(u32 seq)
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    if (seq & PL_SEQ_FOOT_L) {
        plFootEffSet(CPL_JNT_TBL_FOOT_L, kind, group);
        plFootSEReq(0);
    }
    if (seq & PL_SEQ_FOOT_R) {
        plFootEffSet(CPL_JNT_TBL_FOOT_R, kind, group);
        plFootSEReq(1);
    }
    if (floorFlag & FLOOR_WAVES) {
        VEC effPos;
        f32 waterY = Game.get_pRoom()->getWaterY() + 1.0f;

        copyVec(effPos, pos);
        effPos[1] = waterY;
        if (Game.get_pRoom()->gameFrameCnt % 6u == 0)
            effect_sys.emi_set(EFF_WAVES, effPos, NULL, NULL, this, 0, kind, 0, 0);
        if (Game.get_pRoom()->gameFrameCnt % 20u == 0)
            effect_sys.emi_set(EFF_WAVES_2, effPos, NULL, NULL, this, 0, kind, 0, 0);
    }
    if ((floorFlag & FLOOR_GRASS) && (seq & (PL_SEQ_ATK_R | PL_SEQ_ATK_L))) {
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
            if (effNo[Game.get_roomNo()] != cEFF_SYSTEM::EFF_NONE)
                effect_sys.emi_set(effNo[Game.get_roomNo()], effPos, NULL, NULL, this, 0, kind, 0, 0);
        }
    }
}

void cPl::seqLandEffect(u32 seq)
{
    if (seq & PL_SEQ_LAND) {
        if (get_PlId() == PL_ID_MECHA) {
            SndSE.seReq3D(plEmBankNo, MECHA_SE_LAND, pos, 0, 0, 0, 0);
        } else {
            u32 no;

            switch (footKind) {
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
        if (get_PlId() == PL_ID_MECHA) {
            SndSE.seReq3D(plEmBankNo, MECHA_SE_DOWN, pos, 0, 0, 0, 0);
        } else {
            u32 no;

            switch (footKind) {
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
    if (seq & PL_SEQ_NO_TURN)
        plStatus |= PL_STATUS_NO_TURN;
    else if (seq & PL_SEQ_TURN_SLOW)
        plStatus |= PL_STATUS_TURN_SLOW;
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
        plStatus |= PL_STATUS_ATK_R;
}

void cPl::seqAtkLBitChk(u32 seq)
{
    if (seq & PL_SEQ_ATK_L)
        plStatus |= PL_STATUS_ATK_L;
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

/* A voice for the attack, one of several at random; for most ordinary attacks only every second time on average. */
int cPl::seqCallPlAtkVoiceChk(u32 seq)
{
    if (seq & PL_SEQ_VOICE) {
        if (plStatus & PL_STATUS_RYUHA) {
            if ((u32)get_PlId() < LORD_HOUJO) { /* the lords from LORD_HOUJO on have no voice for it */
                u32 voice[] = { PL_SE_BANK_PL, 0x42, PL_SE_BANK_PL, 0x43, PL_SE_BANK_USERYUHA, 0xB }; /* PL_SE_BANK, number */
                u8 no = GameRnd() % 3 * 2;

                plSeReq3D(voice[no], voice[no + 1], pos);
            }
        } else if (nowAttackType == CPL_ATK_TYPE_L2) {
            u32 voice[] = { PL_SE_BANK_PL, 0x42, PL_SE_BANK_PL, 0x43, PL_SE_BANK_PL, 0x5B };
            u8 no = GameRnd() % 3 * 2;

            plSeReq3D(voice[no], voice[no + 1], pos);
        } else if (nowAttackType == CPL_ATK_TYPE_L && (attackStep & 7) == 0) {
            plSeReq3D(PL_SE_BANK_PL, GameRnd() % 3 + 0x29, pos);
        } else if (GameRnd() & 1) {
            u32 no = GameRnd() % 5 + 0x24;

            if (plFlag & PLFLG_UMA)
                plSeReq3D(PL_SE_BANK_PL, no, getWMat2()[3]);
            else
                plSeReq3D(PL_SE_BANK_PL, no, pos);
        }
        return 1;
    }
    return 0;
}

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

    if (floorFlag & FLOOR_WATER) {
        VEC effPos;
        f32 waterY = Game.get_pRoom()->getWaterY() + 1.5f;

        effPos[0] = (*mat)[3][0];
        effPos[1] = waterY;
        effPos[2] = (*mat)[3][2];
        effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, kind, 0, group);
    } else {
        u32 no = effect_sys.plLefEffCall(0, floorFlag);

        if (no != cEFF_SYSTEM::EFF_NONE)
            effect_sys.emi_set(no, (*mat)[3], NULL, NULL, this, 0, kind, 0, group);
    }
}

/* The sound of a foot: 0 or 1. */
void cPl::plFootSEReq(u32 foot)
{
    if (get_PlId() == PL_ID_MECHA) {
        SndSE.seReq3D(plEmBankNo, foot + 10, pos, 0, 0, 0, 0);
    } else {
        switch (footKind) {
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
    if (floorFlag & FLOOR_WATER)
        no += 100;
    else if (floorFlag & FLOOR_MUD)
        no += 80;
    else
        no += 60;
    SndSE.seReq3D(Game.get_pRoom()->plComBankNo, no, pos, 0, 0, 0, 0);
}
