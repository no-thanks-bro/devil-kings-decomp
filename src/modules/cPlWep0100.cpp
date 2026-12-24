#include "cObj.h"
#include "cPlWep0100.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cPl01.h"
#include "include_asm.h"

/* The effects */
enum
{
    EFF_WEP1_ROKU = 0x23F, /* while it has all six swords */
    EFF_WEP1 = 0x240
};

/* The weapon that has an effect while a blow is on its way */
enum
{
    WEP_KIND_EFF = 1
};

/* The scenes in which the player shows its blows (cPl::plEventFileCode) */
enum
{
    EVENT_FILE_L_ATTACK = 0x75E,
    EVENT_FILE_RYUHA = 0x760,
    EVENT_FILE_SP_COMBO = 0x762,
    EVENT_FILE_ALL = 0x19A6 /* GUESS: the motions are those of a battle */
};

/* The columns of the list in ck_Wep1EffDisp() */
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
    /* The part of the player that each of the six hangs on */
    int partsNo[ROKU_WEP_NUM] = {8, 13, 21, 23, 22, 24};

    commonInitialize();
    cParts::scale[0] = 1.0f;
    cParts::scale[1] = 1.0f;
    cParts::scale[2] = 1.0f;
    attachParent(parentPl, partsNo[rokuNo]);
    attackNum = 2;
    keep_AttackTbl(2);
    attackPosScaleType = 0;
    setAttackTbl(this, 0, 0, 6.0f, 0.0f, 0.0f, 5.0f);
    setAttackTbl(this, 1, 0, 6.0f, 0.0f, 0.0f, 10.0f);
    zanzouEffCallPartsNum = 1;
    zanzouEff[1][0].partsNo = 0;
    zanzouEff[1][0].effNo = 0xD7;
    zanzouEff[2][0].partsNo = 0;
    zanzouEff[2][0].effNo = 0xDA;
    zanzouEff[3][0].partsNo = 0;
    zanzouEff[3][0].effNo = 0xDB;
    zanzouEff[4][0].partsNo = 0;
    zanzouEff[4][0].effNo = 0xDC;
    wepAtkSeNo[0][4] = 4; /* FAKE: stands here twice for the order in which the numbers are loaded */
    zanzouEff[5][0].partsNo = 0;
    zanzouEff[5][0].effNo = 0xE9;
    zanzouEff[6][0].partsNo = 0;
    zanzouEff[6][0].effNo = 0xEF;
    wepAtkSeNo[0][0] = 0;
    wepAtkSeNo[0][1] = 1;
    wepAtkSeNo[0][2] = 2;
    wepAtkSeNo[0][3] = 3;
    wepAtkSeNo[0][4] = 4;
    wepAtkSeNo[0][5] = 5;
    wepAtkSeNo[0][6] = 6;
    wepAtkSeNo[0][7] = 7;
    hitNum = 0;
}

void cPlWep0100::Release()
{
    commonRelease();
}

void cPlWep0100::r0_init()
{
    rno0 = 1;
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

void cPlWep0100::attackPosScale(u32 no, VEC &pos, ATK_CK_WORK &work)
{
    switch (attackPosScaleType) {
    case cPl::ATTACK_POS_SCALE_TYPE_L:
        if (parentPl->ckPlFlagBits & cPl01::CK_PLFLG_ROKU) {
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

void cPlWep0100::wep1EffSet()
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (parentPl->get_WepKind() != WEP_KIND_EFF)
        return;
    if (parentPl->rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_5;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    ck_Wep1EffDisp();
    if (parentPl->ck_PlFlag(cPl01::CK_PLFLG_WEP1_EFF << rokuNo) == 1) {
        if ((parentPl->rno1 == PL_RNO1_EVENT && !eventEffOn) || (parentPl->rno1 != PL_RNO1_EVENT && !ownMotion)) {
            if (parentPl->rno1 == PL_RNO1_EVENT)
                eventEffOn = 1;
            else
                ownMotion = 1;
            if (parentPl->ck_PlFlag(cPl01::CK_PLFLG_ROKU) == 1) {
                effect_sys.emi_set(EFF_WEP1_ROKU, NULL, NULL, getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
                ownMotionTime = 1;
            } else {
                effect_sys.emi_set(EFF_WEP1, NULL, NULL, getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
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

void cPlWep0100::ck_Wep1EffDisp()
{
    int motNo = parentPl->motion.motion[MOTION_HALF_0].motionNo;
    f32 frame = parentPl->motion.motion[MOTION_HALF_0].frame;
    /* From which frame to which one the effect of each of the six swords is there; -1 = not at all, 0 = to the end */
    s16 frameTbl[14][ROKU_WEP_NUM * 2] = {
        {0, 0, 9, 89, 9, 89, 9, 89, 9, 89, 9, 89},             /* 130 */
        {0, 0, 11, 40, -1, -1, 11, 40, -1, -1, 11, 40},        /* 180 */
        {0, 0, 0, 44, -1, -1, 0, 44, -1, -1, 0, 44},           /* 181 */
        {0, 0, 0, 20, -1, -1, 0, 20, -1, -1, 0, 20},           /* 184 */
        {0, 0, -1, -1, 5, 74, -1, -1, 5, 74, -1, -1},          /* 190 */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},                  /* 110 */
        {0, 0, -1, -1, 5, 19, -1, -1, 5, 19, -1, -1},          /* 71 */
        {0, 0, -1, -1, 0, 1, -1, -1, 0, 1, -1, -1},            /* 72 */
        {0, 0, -1, -1, 0, 17, -1, -1, 0, 17, -1, -1},          /* 74 */
        {0, 0, 12, 90, 12, 90, 12, 90, 12, 90, 12, 90},        /* 150 */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},                  /* 151 to 176 */
        {360, 0, 360, 0, 360, 0, 360, 0, 360, 0, 360, 0},      /* the scenes */
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}
    };
    int no;

    parentPl->ckPlFlagBits &= ~(cPl01::CK_PLFLG_WEP1_EFF << rokuNo);
    if (parentPl->rno1 != PL_RNO1_EVENT) {
        if (rokuNo == 0) {
            parentPl->ckPlFlagBits |= cPl01::CK_PLFLG_WEP1_EFF << rokuNo;
            return;
        }
    } else {
        u32 fileCode = parentPl->plEventFileCode;
        if (fileCode != EVENT_FILE_ALL) {
            switch (fileCode) {
            case EVENT_FILE_L_ATTACK:
                if (motNo != 0)
                    return;
                no = 11;
                goto check;
            case EVENT_FILE_RYUHA:
                if (motNo != 0)
                    return;
                no = 12;
                goto check;
            case EVENT_FILE_SP_COMBO:
                if (motNo != 0)
                    return;
                no = 13;
                goto check;
            default:
                return;
            }
        }
    }
    switch (motNo) {
    case 130:
        no = 0;
        break;
    case 180:
        no = 1;
        break;
    case 181:
        no = 2;
        break;
    case 184:
        no = 3;
        break;
    case 190:
        no = 4;
        break;
    case 110:
        no = 5;
        break;
    case 71:
        no = 6;
        break;
    case 72:
        no = 7;
        break;
    case 74:
        no = 8;
        break;
    case 150:
        no = 9;
        break;
    case 151:
    case 152:
    case 153:
    case 154:
    case 155:
    case 156:
    case 157:
    case 158:
    case 159:
    case 160:
    case 161:
    case 162:
    case 163:
    case 164:
    case 165:
    case 166:
    case 167:
    case 168:
    case 169:
    case 170:
    case 171:
    case 172:
    case 173:
    case 174:
    case 175:
    case 176:
        no = 10;
        break;
    default:
        return;
    }
check:
    f32 start = frameTbl[no][rokuNo * 2];
    f32 end = frameTbl[no][rokuNo * 2 + 1];
    if (start >= 0.0f && start <= frame && (end == 0.0f || frame <= end))
        parentPl->ckPlFlagBits |= cPl01::CK_PLFLG_WEP1_EFF << rokuNo;
}

void cPlWep0100::eff_chg_ck()
{
    if (ownMotionTime) {
        if (!parentPl->ck_PlFlag(cPl01::CK_PLFLG_ROKU)) {
            eff_chg_6to1();
            ownMotionTime = 0;
        }
    } else {
        if (parentPl->ck_PlFlag(cPl01::CK_PLFLG_ROKU) == 1) {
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
        kind = cEFF_SYSTEM::EFF_KIND_5;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    effect_sys.eff_del(EFF_WEP1, kind, getPartsPtr(0)->worldMat, this, 0);
    effect_sys.emi_set(EFF_WEP1_ROKU, NULL, NULL, getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
}

void cPlWep0100::eff_chg_6to1()
{
    u8 group;
    cEFF_SYSTEM::EFF_KIND kind;

    if (parentPl->rno1 == PL_RNO1_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_5;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    effect_sys.eff_del(EFF_WEP1_ROKU, kind, getPartsPtr(0)->worldMat, this, 0);
    effect_sys.emi_set(EFF_WEP1, NULL, NULL, getPartsPtr(0)->worldMat, this, 8, kind, 0, group);
}
