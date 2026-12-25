/* The swords of cPl01: the one he always holds, and the other five that appear when he fights with all six. */
#include "cObj.h"
#include "cPlWep0100.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cPl01.h"

/* The effects */
enum
{
    EFF_ZANZOU = 0xD7,
    EFF_ZANZOU_2 = 0xDA,
    EFF_ROKU_RENDA_R = 0xDB,
    EFF_ROKU_RENDA_L = 0xDC,
    EFF_ZANZOU_5 = 0xE9,
    EFF_RYUHA1 = 0xEF,
    EFF_WEP1_ROKU = 0x23F, /* while the player holds all six swords */
    EFF_WEP1 = 0x240
};

/* The weapon whose swords glow (wep1EffSet) */
enum
{
    WEP_KIND_EFF = 1
};

/* cPl::plEventFileCode: the motion file of a cutscene, see event_mot_index in cEvent.cpp */
enum
{
    EVENT_FILE_ENEMY = 0x75E,       /* he is an enemy */
    EVENT_FILE_STAGE_CLEAR = 0x760, /* the player has cleared the stage */
    EVENT_FILE_PL_DEAD = 0x762,     /* the player is defeated */
    EVENT_FILE_NONE = 0x19A6        /* a cutscene without a motion file of its own: he plays the motions of the battle */
};

/* The two values of each sword in frameTbl of ck_Wep1EffDisp() */
enum
{
    FRAME_START,
    FRAME_END
};

cPlWep0100::cPlWep0100()
{
}

cPlWep0100::~cPlWep0100()
{
}

void cPlWep0100::Initialize()
{
    /* The joint of the player that each of the six swords is attached to */
    int partsNo[cPl01::ROKU_WEP_NUM] = {PL_PARTS_HAND_R,       PL_PARTS_HAND_L,         cPl01::PARTS_ROKU_R,
                                 cPl01::PARTS_ROKU_L,   cPl01::PARTS_ROKU_R_2,   cPl01::PARTS_ROKU_L_2};
    int no = 0;

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, partsNo[rokuNo]);
    attackNum = 2;
    keep_AttackTbl(2);
    attackPosScaleType = cPl::ATTACK_POS_SCALE_TYPE_L;
    setAttackTbl(this, no++, 0, 6.0f, 0.0f, 0.0f, 5.0f);
    setAttackTbl(this, no++, 0, 6.0f, 0.0f, 0.0f, 10.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = EFF_ZANZOU;
    zanzouEff[2][0].partsNo = 0;
    zanzouEff[2][0].effNo = EFF_ZANZOU_2;
    zanzouEff[3][0].partsNo = 0;
    zanzouEff[3][0].effNo = EFF_ROKU_RENDA_R;
    zanzouEff[4][0].partsNo = 0;
    zanzouEff[4][0].effNo = EFF_ROKU_RENDA_L;
    zanzouEff[5][0].partsNo = 0;
    zanzouEff[5][0].effNo = EFF_ZANZOU_5;
    zanzouEff[6][0].partsNo = 0;
    zanzouEff[6][0].effNo = EFF_RYUHA1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][0] = 0;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][1] = 1;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][2] = 2;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][3] = 3;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][4] = 4;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][5] = 5;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][6] = 6;
    wepAtkSeNo[cPl::CPL_ATK_TYPE_L][7] = 7;
    hitSe = 0;
}

void cPlWep0100::Release()
{
    commonRelease();
}

void cPlWep0100::r0_init()
{
    rno0 = PL_RNO0_MOVE;
    ownMotion = 0;
    ownMotionTime = 0;
    eventEffOn = 0;
}

void cPlWep0100::r0_move()
{
    if (wepFlag & WEP_FLAG_RESET_MOVE)
        rno1 = 0;
    if (parentPl->rno1 != PL_RNO1_EVENT)
        eventEffOn = 0;
    switch (rno1) {
    case 0:
        motion.setMotion(motionPtr, parentPl->motion.motion[MOTION_HALF_0].motionNo, NULL, 0, sequencePtr,
                         parentPl->motion.motion[MOTION_HALF_0].motionNo, 0.0f, 0.0f, parentPl->motion.motion[MOTION_HALF_0].flag);
        rno1 = 1;
        /* fall through */
    case 1:
        motion.moveMotion();
        if (seqCallfreeChk(parentPl->motion.motion[MOTION_HALF_0].seqFlag, SEQ_WEP_CHANGE)) {
            Show();
        } else {
            if (rokuNo != 0)
                Hide();
            else
                Show();
        }
        wep1EffSet();
        break;
    }
}

/* The two attack points lie one behind the other on the blade (z). Other values than normal: light attacks with six
   swords, light attacks in the air, special attack 0 (its points a little nearer or farther), the second step of special
   attack 2 and the super combo (large points around the hilt). work.no: the step of the attack. */
void cPlWep0100::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_L:
        if (parentPl->ckPlFlagBits & cPl01::CK_ROKU) {
            switch (no) {
            case 0:
                pos[2] = 5.0f;
                work.range = 6.0f;
                break;
            case 1:
                pos[2] = 11.0f;
                work.range = 7.0f;
                break;
            }
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_JUMP_L:
        switch (no) {
        case 0:
            pos[2] = 7.0f;
            work.range = 5.0f;
            break;
        case 1:
            pos[2] = 13.0f;
            work.range = 7.0f;
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA0:
        switch (no) {
        case 0:
            pos[2] = 5.0f;
            work.range = 6.0f;
            break;
        case 1:
            pos[2] = 11.0f;
            work.range = 7.0f;
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_RYUHA2:
        switch (work.no) {
        case 2:
            switch (no) {
            case 0:
                pos[2] = 2.0f;
                work.range = 12.0f;
                break;
            case 1:
                pos[2] = 2.0f;
                work.range = 12.0f;
                break;
            }
            break;
        }
        break;
    case cPl::ATTACK_POS_SCALE_TYPE_SP:
        switch (work.no) {
        case 3:
            if (rokuNo == 0) {
                switch (no) {
                case 0:
                    pos[2] = 4.0f;
                    work.range = 8.0f;
                    break;
                case 1:
                    pos[2] = -4.0f;
                    work.range = 8.0f;
                    break;
                }
            }
            break;
        case 4:
            switch (no) {
            case 0:
                pos[2] = 4.0f;
                work.range = 8.0f;
                break;
            case 1:
                pos[2] = -4.0f;
                work.range = 8.0f;
                break;
            }
            break;
        case 5:
            if (rokuNo == 3) {
                switch (no) {
                case 0:
                    pos[2] = 5.0f;
                    work.range = 6.0f;
                    break;
                case 1:
                    pos[2] = 11.0f;
                    work.range = 7.0f;
                    break;
                }
            } else {
                switch (no) {
                case 0:
                    pos[2] = 4.0f;
                    work.range = 8.0f;
                    break;
                case 1:
                    pos[2] = -4.0f;
                    work.range = 8.0f;
                    break;
                }
            }
            break;
        case 6:
            switch (no) {
            case 0:
                pos[2] = 5.0f;
                work.range = 6.0f;
                break;
            case 1:
                pos[2] = 11.0f;
                work.range = 7.0f;
                break;
            }
            break;
        }
        break;
    }
}

/* The glow of the swords of weapon 1: starts and ends it as ck_Wep1EffDisp() decides, with a different one for six
   swords. Cutscenes have an effect of their own; eventEffOn and ownMotion say whether it is on. */
void cPlWep0100::wep1EffSet()
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (parentPl->get_WepKind() != WEP_KIND_EFF)
        return;
    if (parentPl->rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    ck_Wep1EffDisp();
    if (parentPl->ck_PlFlag(cPl01::CK_WEP1_EFF << rokuNo) == 1) {
        if ((parentPl->rno1 == PL_RNO1_EVENT && !eventEffOn) || (parentPl->rno1 != PL_RNO1_EVENT && !ownMotion)) {
            if (parentPl->rno1 == PL_RNO1_EVENT)
                eventEffOn = 1;
            else
                ownMotion = 1;
            if (parentPl->ck_PlFlag(cPl01::CK_ROKU) == 1) {
                effect_sys.emi_set(EFF_WEP1_ROKU, NULL, NULL, getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
                ownMotionTime = 1;
            } else {
                effect_sys.emi_set(EFF_WEP1, NULL, NULL, getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
                ownMotionTime = 0;
            }
        } else {
            eff_chg_ck();
        }
    } else {
        if ((parentPl->rno1 == PL_RNO1_EVENT && eventEffOn == 1) || (parentPl->rno1 != PL_RNO1_EVENT && ownMotion == 1)) {
            if (parentPl->rno1 == PL_RNO1_EVENT)
                eventEffOn = 0;
            else
                ownMotion = 0;
            effect_sys.eff_del(EFF_WEP1_ROKU, kind, getPartsPtr(0)->worldMat, this, 0);
            effect_sys.eff_del(EFF_WEP1, kind, getPartsPtr(0)->worldMat, this, 0);
        }
    }
}

/* Sets in the bits CK_WEP1_EFF whether the effect of the weapon 1 is on at this sword in this frame. */
void cPlWep0100::ck_Wep1EffDisp()
{
    int motionNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
    f32 frame = parentPl->motion.motion[MOTION_HALF_0].frame;
    /* The first and the last frame of the effect for each of the six swords; first = -1: no effect, last = 0: until the motion ends */
    s16 frameTbl[14][cPl01::ROKU_WEP_NUM * 2] = {
        {0, 0, 9, 89, 9, 89, 9, 89, 9, 89, 9, 89},             /* MOT_RYUHA0 */
        {0, 0, 11, 40, -1, -1, 11, 40, -1, -1, 11, 40},        /* MOT_RYUHA1 */
        {0, 0, 0, 44, -1, -1, 0, 44, -1, -1, 0, 44},           /* MOT_RYUHA1_UP */
        {0, 0, 0, 20, -1, -1, 0, 20, -1, -1, 0, 20},           /* MOT_RYUHA1_END */
        {0, 0, -1, -1, 5, 74, -1, -1, 5, 74, -1, -1},          /* MOT_RYUHA2 */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},                  /* PL_MOT_SP_COMBO */
        {0, 0, -1, -1, 5, 19, -1, -1, 5, 19, -1, -1},          /* PL_MOT_H_ATTACK_JUMP */
        {0, 0, -1, -1, 0, 1, -1, -1, 0, 1, -1, -1},            /* PL_MOT_H_ATTACK_JUMP_LOOP */
        {0, 0, -1, -1, 0, 17, -1, -1, 0, 17, -1, -1},          /* PL_MOT_H_ATTACK_JUMP_LAND */
        {0, 0, 12, 90, 12, 90, 12, 90, 12, 90, 12, 90},        /* MOT_ROKU */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},                  /* MOT_ROKU_WAIT and all behind it: with six swords */
        {360, 0, 360, 0, 360, 0, 360, 0, 360, 0, 360, 0},      /* the cutscenes, in the order of EVENT_FILE_ENEMY, _STAGE_CLEAR and _PL_DEAD */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}
    };
    int no;

    parentPl->ckPlFlagBits &= ~(cPl01::CK_WEP1_EFF << rokuNo);
    if (parentPl->rno1 != PL_RNO1_EVENT) {
        if (rokuNo == 0) {
            parentPl->ckPlFlagBits |= cPl01::CK_WEP1_EFF << rokuNo;
            return;
        }
    }
    if (parentPl->rno1 == PL_RNO1_EVENT && (u32)parentPl->plEventFileCode != EVENT_FILE_NONE) {
        switch ((u32)parentPl->plEventFileCode) {
        case EVENT_FILE_ENEMY:
            if (motionNo != 0)
                return;
            no = 11;
            break;
        case EVENT_FILE_STAGE_CLEAR:
            if (motionNo != 0)
                return;
            no = 12;
            break;
        case EVENT_FILE_PL_DEAD:
            if (motionNo != 0)
                return;
            no = 13;
            break;
        default:
            return;
        }
    } else {
        switch (motionNo) {
        case cPl01::MOT_RYUHA0:
            no = 0;
            break;
        case cPl01::MOT_RYUHA1:
            no = 1;
            break;
        case cPl01::MOT_RYUHA1_UP:
            no = 2;
            break;
        case cPl01::MOT_RYUHA1_END:
            no = 3;
            break;
        case cPl01::MOT_RYUHA2:
            no = 4;
            break;
        case PL_MOT_SP_COMBO:
            no = 5;
            break;
        case PL_MOT_H_ATTACK_JUMP:
            no = 6;
            break;
        case PL_MOT_H_ATTACK_JUMP_LOOP:
            no = 7;
            break;
        case PL_MOT_H_ATTACK_JUMP_LAND:
            no = 8;
            break;
        case cPl01::MOT_ROKU:
            no = 9;
            break;
        case cPl01::MOT_ROKU_WAIT:
        case cPl01::MOT_ROKU_RUN:
        case cPl01::MOT_ROKU_JUMP_U0:
        case cPl01::MOT_ROKU_JUMP_U:
        case cPl01::MOT_ROKU_JUMP_D:
        case cPl01::MOT_ROKU_JUMP_LAND:
        case cPl01::MOT_ROKU_RENDA:
        case cPl01::MOT_ROKU_RENDA_R:
        case cPl01::MOT_ROKU_RENDA_R_END:
        case cPl01::MOT_ROKU_RENDA_L:
        case cPl01::MOT_ROKU_RENDA_L_END:
        /* the eight light attacks with six swords and the ways back; the eighth has none */
        case cPl01::MOT_ROKU_L_ATTACK:
        case cPl01::MOT_ROKU_L_ATTACK_BACK:
        case cPl01::MOT_ROKU_L_ATTACK + 2:
        case cPl01::MOT_ROKU_L_ATTACK_BACK + 2:
        case cPl01::MOT_ROKU_L_ATTACK + 4:
        case cPl01::MOT_ROKU_L_ATTACK_BACK + 4:
        case cPl01::MOT_ROKU_L_ATTACK + 6:
        case cPl01::MOT_ROKU_L_ATTACK_BACK + 6:
        case cPl01::MOT_ROKU_L_ATTACK + 8:
        case cPl01::MOT_ROKU_L_ATTACK_BACK + 8:
        case cPl01::MOT_ROKU_L_ATTACK + 10:
        case cPl01::MOT_ROKU_L_ATTACK_BACK + 10:
        case cPl01::MOT_ROKU_L_ATTACK + 12:
        case cPl01::MOT_ROKU_L_ATTACK_BACK + 12:
        case cPl01::MOT_ROKU_L_ATTACK + 14:
            no = 10;
            break;
        default:
            return;
        }
    }
    f32 start = frameTbl[no][rokuNo * 2 + FRAME_START];
    f32 end = frameTbl[no][rokuNo * 2 + FRAME_END];
    if (start >= 0.0f && start <= frame && (end == 0.0f || frame <= end))
        parentPl->ckPlFlagBits |= cPl01::CK_WEP1_EFF << rokuNo;
}

void cPlWep0100::eff_chg_ck()
{
    if (ownMotionTime) {
        if (!parentPl->ck_PlFlag(cPl01::CK_ROKU)) {
            eff_chg_6to1();
            ownMotionTime = 0;
        }
    } else {
        if (parentPl->ck_PlFlag(cPl01::CK_ROKU) == 1) {
            eff_chg_1to6();
            ownMotionTime = 1;
        }
    }
}

void cPlWep0100::eff_chg_1to6()
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (parentPl->rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    effect_sys.eff_del(EFF_WEP1, kind, getPartsPtr(0)->worldMat, this, 0);
    effect_sys.emi_set(EFF_WEP1_ROKU, NULL, NULL, getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
}

void cPlWep0100::eff_chg_6to1()
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (parentPl->rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    effect_sys.eff_del(EFF_WEP1_ROKU, kind, getPartsPtr(0)->worldMat, this, 0);
    effect_sys.emi_set(EFF_WEP1, NULL, NULL, getPartsPtr(0)->worldMat, this, EFF_CORE_PRIORITY, kind, 0, group);
}
