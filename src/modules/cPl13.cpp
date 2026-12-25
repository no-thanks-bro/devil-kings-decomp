/* Tadakatsu ("Iron OX" in the English texts): fights with a giant spear and with four modes, in which he runs
   faster, has shields, shoots, or hurts whoever is near. */
#include "cObj.h"
#include "cPl13.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCamera.h"
#include "cCockpit.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cPlWep.h"
#include "cPlWep1300.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "caplib.h"
#include "global.h"
#include "main.h"

/* The motions of this player (the common ones: PL_MOT) */
enum
{
    MOT_WIND = 130,
    MOT_WIND_RUN = 131, /* three of them by cPl13::mode_step; that is always 2 here, so the last one */
    MOT_WIND_END = 134,
    MOT_FOREST = 140,
    MOT_FOREST_END = 141,
    MOT_FIRE = 150,
    MOT_FIRE_END = 151,
    MOT_MOUNTAIN = 160,
    MOT_MOUNTAIN_END = 161,
    MOT_L2_ATTACK = 200,
    MOT_L2_ATTACK_LOOP = 201,
    MOT_L2_ATTACK_END = 202
};

/* The effects */
enum
{
    EFF_WIND = 0x3D3,
    EFF_WIND_WEP = 0x3D4, /* one of three by cPl13::mode_step; that is always 2 here, so EFF_WIND_WEP_3 */
    EFF_WIND_BODY = 0x3D5,
    EFF_MOUNTAIN_WEP = 0x3D9,
    EFF_MOUNTAIN = 0x3DA,
    EFF_MOUNTAIN_BODY = 0x3DB,
    EFF_MOUNTAIN_ARM = 0x3DC,
    EFF_FOREST = 0x3DD,
    EFF_WIND_GROUND = 0x3E0, /* clouds of dust that spread over the ground */
    EFF_FIRE_SHOT = 0x3E1,
    EFF_MOUNTAIN_END = 0x3E3,
    EFF_WIND_WEP_2 = 0x400,
    EFF_WIND_WEP_3 = 0x401,
    EFF_FOOT = 0x402,
    EFF_SP_AXE = 0x409,
    EFF_SP_AXE_2 = 0x40A,
    EFF_FIRE_SHOT_BIG = 0x40C,
    EFF_SP_BODY = 0x412,
    EFF_SP_BEAM = 0x421, /* a beam with lightning from above, and rings of light on the ground */
    EFF_GROUND_HIT_WATER = 0x459,
    EFF_GROUND_HIT = 0x45A,
    EFF_WEP2 = 0x497,
    EFF_WEP4 = 0x498,
    EFF_WEP5 = 0x499,
    EFF_DIE = 0x4A4,
    EFF_L2_ATTACK = 0x4DB,
    EFF_L2_ATTACK_2 = 0x4DC,
    EFF_L2_ATTACK_3 = 0x4DD,
    EFF_L2_ATTACK_4 = 0x4DE
};

/* The player's own sounds in PL_SE_BANK_PL (the common ones: PL_SE) */
enum
{
    SE_RUN = 6,
    SE_MOUNTAIN = 14,
    SE_SP_BEAM = 19
};

enum
{
    MODE_TIME = 1200, /* duration of a mode in frames */
    RYUHA_FOREST = 1,
    SEQ_NO_KEY = 0x8000000 /* the button for the next attack does not count yet */
};

static ATK_PARAM atkParam[] = {
    {0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0},
    {ATK_PARAM::ATK_PARAM_DM_CNT | ATK_PARAM::ATK_PARAM_ZMOVE, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 10},
    {ATK_PARAM::ATK_PARAM_DM_CNT, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 4}
};

static s16 atkParamNo[cPl::CPL_ATK_TYPE_MAX][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {2, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0}
};

/* What each mode changes while it lasts */
static cPl::_SPSTAT_DATA windSpStat[] = {
    {SP_STAT_DM, 1.5f},
    {SP_STAT_SPEED, 1.17f},
    {0, 0.0f}
};
static cPl::_SPSTAT_DATA forestSpStat[] = {
    {SP_STAT_DEFENCE, 300.0f},
    {SP_STAT_ATK_HALF, 0.0f},
    {SP_STAT_SPEED, 0.8f},
    {0, 0.0f}
};
static cPl::_SPSTAT_DATA fireSpStat[] = {
    {SP_STAT_NO_DEFENCE, 0.0f},
    {SP_STAT_ATK, 300.0f},
    {0, 0.0f}
};
static cPl::_SPSTAT_DATA mountainSpStat[] = {
    {SP_STAT_DM, 2.0f},
    {SP_STAT_ATK, 300.0f},
    {SP_STAT_SPEED, 0.5f},
    {SP_STAT_NO_HP_ADD, 0.0f},
    {SP_STAT_NO_JUMP, 0.0f},
    {SP_STAT_NO_KAIHI, 0.0f},
    {SP_STAT_NO_GAUGE_ADD, 0.0f},
    {0, 0.0f}
};

cPl13::cPl13()
{
}

cPl13::~cPl13()
{
}

void cPl13::CreateWeapon()
{
    u16 id0;
    u16 id1;
    u8 isEmPl;

    get_CreateWepData(id0, id1, isEmPl);
    if (id0 != WEP_NONE) {
        get_pPlWep()[0] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id0, isEmPl));
        plWep[0]->zanzouOn = 1;
        plWep[0]->wepNo = 0;
        plWep[0]->subKind = cPlWep1300::KIND_WEP;
    }
    if (id1 != WEP_NONE) {
        get_pPlWep()[1] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm((eEmId)id1, isEmPl));
        plWep[1]->zanzouOn = 1;
        plWep[1]->wepNo = 1;
        plWep[1]->subKind = cPlWep1300::KIND_WEP;
    }
    get_pPlWep()[WEP_MODE] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL13_MODE, isEmPl));
    plWep[WEP_MODE]->zanzouOn = 0;
    plWep[WEP_MODE]->wepNo = 0;
    plWep[WEP_MODE]->subKind = cPlWep1300::KIND_MODE;
    if (!check_EmPl()) {
        get_pPlWep()[WEP_SP] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL13_SP, isEmPl));
        plWep[WEP_SP]->zanzouOn = 0;
        plWep[WEP_SP]->wepNo = 0;
        plWep[WEP_SP]->subKind = cPlWep1300::KIND_SP;
    }
    for (u16 i = 0; i < RYUHA_USE_MAX; i++) {
        if (ryuhaNo[i] == RYUHA_FOREST) {
            for (u16 j = 0; j < SHIELD_MAX; j++) {
                get_pPlWep()[j + WEP_SHIELD] = dynamic_cast<cPlWep *>(EmCtrl.CreateEm(EM_ID_WEP_PL13_SHIELD, isEmPl));
                plWep[j + WEP_SHIELD]->zanzouOn = 0;
                plWep[j + WEP_SHIELD]->subKind = cPlWep1300::KIND_SHIELD;
                dynamic_cast<cPlWep1300 *>(plWep[j + WEP_SHIELD])->shieldNo = j;
            }
        }
    }
}

/* Every frame: the mode with what it changes and its end (special attack 9), the effects, and the sounds of the player. */
void cPl13::plCk()
{
    ckPlFlagBits &= ~CK_FOREST_START;
    if (ckPlFlagBits & CK_MODE)
        plFlag |= PLFLG_NO_RYUHA;
    if (rno1 != PL_RNO1_EVENT && (ckPlFlagBits & CK_MODE)) {
        modeTime--;
        if (modeTime <= 0) {
            modeTime = 0;
            if (!(plFlag & PLFLG_AIR) && !(plStatusOld & PL_STATUS_DM) && !(emflg & EMFLG_DIE_EVENT) &&
                rno1 != PL_RNO1_PIYO && rno1 != PL_RNO1_SP_PREPARE && rno1 != PL_RNO1_SP_COMBO && nowDamage <= 0)
                setRno12(PL_RNO1_RYUHA9, 0);
        }
    }
    u32 mode = ckPlFlagBits & CK_MODE;
    if (mode) {
        _SPSTAT_DATA *stat = NULL;

        switch (mode) {
        case CK_MODE_WIND:
            stat = windSpStat;
            break;
        case CK_MODE_FOREST:
            stat = forestSpStat;
            break;
        case CK_MODE_FIRE:
            stat = fireSpStat;
            break;
        case CK_MODE_MOUNTAIN:
            stat = mountainSpStat;
            break;
        }
        if (stat)
            set_SpStatData(stat);
    }
    if (ckPlFlagBits & CK_WIND_EFF) {
        if (windEffTimer % 4 == 0) {
            u32 effNo[] = {EFF_WIND_WEP, EFF_WIND_WEP_2, EFF_WIND_WEP_3};

            effect_sys.emi_set(effNo[mode_step], NULL, NULL, plWep[WEP_MODE]->getPartsPtr(5)->worldMat,
                               plWep[WEP_MODE], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (windEffTimer % 2 == 0)
            effect_sys.emi_set(EFF_WIND_BODY, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        windEffTimer = (windEffTimer + 1) % 8;
        if (rno1 == PL_RNO1_RUN) {
            windSeTimer--;
            if (windSeTimer <= 0) {
                windSeTimer = 12;
                plSeReq3D(PL_SE_BANK_USERYUHA, 1, pos);
            }
        } else {
            windSeTimer = 5;
        }
    }
    if (ckPlFlagBits & CK_MOUNTAIN_EFF) {
        if (mountainEffTimer % 3 == 0)
            effect_sys.emi_set(EFF_MOUNTAIN_BODY, NULL, NULL, getPartsPtr(PL_PARTS_TORSO)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (mountainEffTimer % 5 == 0) {
            effect_sys.emi_set(EFF_MOUNTAIN_ARM, NULL, NULL, getPartsPtr(PL_PARTS_ELBOW_R)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            effect_sys.emi_set(EFF_MOUNTAIN_ARM, NULL, NULL, getPartsPtr(PL_PARTS_ELBOW_L)->worldMat, this, 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        if (mountainEffTimer % 25 == 0)
            plSeReq3D(PL_SE_BANK_PL, SE_MOUNTAIN, pos);
        mountainEffTimer = (mountainEffTimer + 1) % 375;
    }
    if (ckPlFlagBits & CK_MOUNTAIN_WEP_EFF) {
        mountainWepEffTimer %= 3;
        if (!mountainWepEffTimer)
            effect_sys.emi_set(EFF_MOUNTAIN_WEP, NULL, NULL, plWep[WEP_MODE]->getPartsPtr(0)->worldMat,
                               plWep[WEP_MODE], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        mountainWepEffTimer++;
    }
    if (check_EmPl() && (emflg & EMFLG_DIE_EVENT) && (ckPlFlagBits & CK_WEP_EFF)) {
        u32 effNo;

        ckPlFlagBits &= ~CK_WEP_EFF;
        switch (wepKind) {
        case 2:
            effNo = EFF_WEP2;
            break;
        case 4:
            effNo = EFF_WEP4;
            break;
        default:
            effNo = EFF_WEP5;
            break;
        }
        effect_sys.eff_del(effNo, cEFF_SYSTEM::EFF_KIND_0, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0);
    }
    if (rno1 == PL_RNO1_DIE && !motStopTimer) {
        if (motFramePassCheck(0.0f))
            effect_sys.emi_set(EFF_DIE, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
    if ((u32)Game.get_pRoom()->gameFrameCnt % 26 == 0)
        SndSE.seReq3D(get_plSeBankNo(PL_SE_BANK_WEP), 17, pos, 0, 0, 0, 0);
    if (rno1 == PL_RNO1_RUN) {
        runSeTimer--;
        if (runSeTimer <= 0) {
            runSeTimer = 12;
            plSeReq3D(PL_SE_BANK_PL, SE_RUN, pos);
        }
    } else {
        runSeTimer = 5;
    }
}

/* Attacks that are independent of the state: the second attack, the mountain mode, and the shots that the fire mode
   adds to the second attack. Then the effect of the weapon. */
void cPl13::seqFreeChk(u32 seq)
{
    if (nowAttackType == CPL_ATK_TYPE_L2 && (seq & PL_SEQ_EFF_3)) {
        ATK_CK_WORK work;
        VEC atkPos;

        copyVec(atkPos, getPartsPtr(PL_PARTS_WRIST_L)->getWMat2()[3]);
        pl_AttackCk(&work, 20.0f, atkPos, atkPos, CPL_ATK_TYPE_L2, attackStep, 9);
    }
    ckPlFlagBits &= ~CK_FIRE_SHOT;
    if ((ckPlFlagBits & CK_MOUNTAIN_ATTACK) && !(emflg & EMFLG_DIE_EVENT)) {
        ATK_CK_WORK work;
        VEC atkPos = {0.0f, 10.0f, 0.0f, 1.0f};

        sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
        pl_AttackCk(&work, 25.0f, atkPos, atkPos, CPL_ATK_TYPE_RYUHA3, 1, 10);
    }
    if (!(emflg & EMFLG_DIE_EVENT) && (ckPlFlagBits & CK_MODE_FIRE) &&
        motion.motion[MOTION_HALF_0].motionNo == MOT_L2_ATTACK_LOOP && motFramePassCheck(1.0f) &&
        (ckPlFlagBits & CK_FIRE_READY)) {
        int partsNo[] = {2, 4};
        u32 effNo[] = {EFF_FIRE_SHOT, EFF_FIRE_SHOT_BIG, 0};
        TOBI_ATTACK_DATA data;
        u8 big;
        CPL_ATK_TYPE type;

        if (equipFlag & PL_EQUIPFLG_BIG_FIRE_SHOT) {
            type = CPL_ATK_TYPE_RYUHA2;
            big = 1;
        } else {
            type = CPL_ATK_TYPE_FIRE_SHOT;
            big = 0;
        }
        set_plAtkWork(&data.atk, 2.0f, type, 1, 6);
        ckPlFlagBits |= CK_FIRE_SHOT;
        for (u16 i = 0; i < 2; i++) {
            tobiNo = TobiCtrl.Tobi_Standby(EM_ID_TAMA_OFFENCE, this, partsNo[i]);
            if (tobiNo >= 0) {
                data.mat = getPartsPtr(partsNo[i])->worldMat[0];
                TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(partsNo[i])->worldMat[0]);
                TobiCtrl.Tobi_Shot2(tobiNo, data, NULL, big, NULL);
                tobiNo = TOBI_NONE;
            }
            effect_sys.emi_set(effNo[big], NULL, NULL, plWep[WEP_MODE]->getPartsPtr(partsNo[i])->worldMat,
                               plWep[WEP_MODE], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        plSeReq3D(PL_SE_BANK_USERYUHA, 2, pos);
    }
    if (seq & PL_SEQ_EFF)
        effect_sys.emi_set(EFF_FOOT, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_FOOT_R])->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    if (seq & PL_SEQ_EFF_2)
        effect_sys.emi_set(EFF_FOOT, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_FOOT_L])->worldMat, this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    if (check_EmPl() && (emflg & EMFLG_DIE_EVENT)) {
        if (ckPlFlagBits & CK_WEP_EFF)
            AttrWepEffDel(CK_WEP_EFF);
    }
    if (!(emflg & EMFLG_DIE_EVENT)) {
        if (!(state & OBJ_SHOW)) {
            if (ckPlFlagBits & CK_WEP_EFF)
                AttrWepEffDel(CK_WEP_EFF);
        } else {
            if (!(ckPlFlagBits & CK_WEP_EFF))
                AttrWepEffSet(CK_WEP_EFF);
        }
    }
    if (rno1 == PL_RNO1_EVENT) {
        if (state & OBJ_SHOW) {
            if (!(ckPlFlagBits & CK_WEP_EFF_EVENT))
                AttrWepEffSet(CK_WEP_EFF_EVENT);
        } else {
            if (ckPlFlagBits & CK_WEP_EFF_EVENT)
                AttrWepEffDel(CK_WEP_EFF_EVENT);
        }
    } else {
        if (ckPlFlagBits & CK_WEP_EFF_EVENT)
            AttrWepEffDel(CK_WEP_EFF_EVENT);
    }
}

/* The effect of the weapons 2, 4 and 5. flag: CK_WEP_EFF, or CK_WEP_EFF_EVENT in a cutscene. */
void cPl13::AttrWepEffSet(u32 flag)
{
    u32 effNo;
    cEFF_SYSTEM::EFF_KIND kind;
    u8 group;
    int on;

    if (flag & CK_WEP_EFF_EVENT) {
        group = 1;
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    } else {
        group = 0;
        kind = cEFF_SYSTEM::EFF_KIND_0;
    }
    on = 0;
    switch (wepKind) {
    case 2:
        effNo = EFF_WEP2;
        on = 1;
        break;
    case 4:
        effNo = EFF_WEP4;
        on = 1;
        break;
    case 5:
        effNo = EFF_WEP5;
        on = 1;
        break;
    }
    if (on) {
        effect_sys.emi_set(effNo, NULL, NULL, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], EFF_CORE_PRIORITY, kind, 0, group);
        ckPlFlagBits |= flag;
    }
}

/* Removes the effect. Called only when the flag is set, so wepKind is one of the three. */
void cPl13::AttrWepEffDel(u32 flag)
{
    u32 effNo;
    int kind;

    ckPlFlagBits &= ~flag;
    if (flag & CK_WEP_EFF_EVENT)
        kind = cEFF_SYSTEM::EFF_KIND_EVENT;
    else
        kind = cEFF_SYSTEM::EFF_KIND_0;
    switch (wepKind) {
    case 2:
        effNo = EFF_WEP2;
        break;
    case 4:
        effNo = EFF_WEP4;
        break;
    default:
        effNo = EFF_WEP5;
        break;
    }
    effect_sys.eff_del(effNo, kind, plWep[0]->getPartsPtr(0)->worldMat, plWep[0], 0);
}

/* Where his attacks differ from what commonInitialize() has set. The special attacks 2 and 3, the shots of the fire mode
   and the super combo hit allies too, but without damage. He cannot ride a horse. */
void cPl13::Initialize()
{
    field_0x23c = 0;
    oba.Oba_init_mat(this, 4.0f, 17.0f, worldMat, 0.0f, 0.0f, 0.0f, 0);
    airSpeed = PL_AIR_SPEED;
    defaultWepNum = 1;
    for (u16 i = 0; i < ATTACK_STEP_MAX; i++) {
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_FIRE_SHOT][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_FIRE_SHOT][i] |= ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_COMBO;
        attackFlag[CPL_ATK_TYPE_SP][i] &= ~ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
        attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_GUARD;
        if (emflg & EMFLG_ENEMY) {
            attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
            attackFlag[CPL_ATK_TYPE_FIRE_SHOT][i] |= ATK_CK_WORK::ATK_FLAG_NO_ENEMY;
        } else {
            attackFlag[CPL_ATK_TYPE_RYUHA2][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_RYUHA3][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_SP][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
            attackFlag[CPL_ATK_TYPE_FIRE_SHOT][i] |= ATK_CK_WORK::ATK_FLAG_NO_FRIEND;
        }
    }
    attackKind[CPL_ATK_TYPE_L][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_L][7] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_JUMP_H][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA2][1] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][2] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA2][3] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA2][4] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_RYUHA2][5] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_RYUHA3][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    attackKind[CPL_ATK_TYPE_SP][0] = ATK_CK_WORK::ATK_KIND_WEAK;
    attackKind[CPL_ATK_TYPE_SP][1] = ATK_CK_WORK::ATK_KIND_SIRI_MOTI;
    attackKind[CPL_ATK_TYPE_SP][2] = ATK_CK_WORK::ATK_KIND_RENDA;
    attackKind[CPL_ATK_TYPE_SP][3] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    for (u32 i = 0; i < ATTACK_STEP_MAX; i++)
        attackKind[CPL_ATK_TYPE_JUMP_L][i] = ATK_CK_WORK::ATK_KIND_WEAK;
    zanzouKindSub = 0;
    zanzouKind = 0;
    jntNo[CPL_JNT_TBL_HAND_R] = PL_PARTS_HAND_R;
    jntNo[CPL_JNT_TBL_HAND_L] = PL_PARTS_HAND_L;
    jntNo[CPL_JNT_TBL_FOOT_L] = PL_PARTS_FOOT_L;
    jntNo[CPL_JNT_TBL_FOOT_R] = PL_PARTS_FOOT_R;
    jntNo[CPL_JNT_TBL_ROOT] = PL_PARTS_ROOT;
    jntNo[CPL_JNT_TBL_KNEE_L] = PL_PARTS_KNEE_L;
    jntNo[CPL_JNT_TBL_KNEE_R] = PL_PARTS_KNEE_R;
    jntNo[CPL_JNT_TBL_ELBOW_L] = PL_PARTS_ELBOW_L;
    jntNo[CPL_JNT_TBL_ELBOW_R] = PL_PARTS_ELBOW_R;
    jntNo[CPL_JNT_TBL_WRIST_L] = PL_PARTS_WRIST_L;
    jntNo[CPL_JNT_TBL_WRIST_R] = PL_PARTS_WRIST_R;
    jntNo[CPL_JNT_TBL_HEAD] = PL_PARTS_HEAD;
    jntNo[CPL_JNT_TBL_TORSO] = PL_PARTS_TORSO;
    createYarareAtWork(PL_PARTS_TORSO, 0, 22.0f, 0.0f, 0.0f, 0.0f);
    atkParamTbl = atkParam;
    atkParamNoTbl = atkParamNo[0];
    plFlag |= PLFLG_NO_UMA;
    rno0 = PL_RNO0_INIT;
}

void cPl13::Release()
{
    commonRelease();
}

void cPl13::r0_init()
{
    motion.setMotion(motionPtr, PL_MOT_WAIT, NULL, 0, sequencePtr, PL_MOT_WAIT, 0.0f, 0.0f, _Motion::FLAG_LOOP);
    rno0 = PL_RNO0_MOVE;
    effect_sys.emi_set(PL_EFF_BIG_KAGE_BODY, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ROOT])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_BODY_2, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ROOT])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_ELBOW_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_WRIST_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_R])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_FOOT_R])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    /* a slip: the left knee a second time; the left foot and the right arm get none */
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, NULL, NULL, getPartsPtr(jntNo[CPL_JNT_TBL_KNEE_L])->worldMat, this, EFF_CORE_10,
                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    VEC effPos = {0.0f, -2.4f, 0.0f, 1.0f};
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, effPos, NULL, getPartsPtr(PL_PARTS_KNEE_L)->worldMat, this, EFF_CORE_10, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    effect_sys.emi_set(PL_EFF_BIG_KAGE_LIMB, effPos, NULL, getPartsPtr(PL_PARTS_KNEE_R)->worldMat, this, EFF_CORE_10, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
}

/* A combo of eight attacks; the fourth one hits the ground, the last one knocks the enemies away. */
void cPl13::r1_lAttack()
{
    switch (rno2) {
    case 0:
        setAttackType(CPL_ATK_TYPE_L);
        setlAtkStep();
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK + attackStep * 2, NULL, 0, sequencePtr,
                         PL_MOT_L_ATTACK + attackStep * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        attackStep++;
        rno2 = 1;
        plPadInputClear();
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_L_ATTACK | PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (attackStep < 8) {
                    setRno12(PL_RNO1_L_ATTACK_BACK, 0);
                } else {
                    plStatus |= PL_STATUS_ATTACK_END;
                    pl_to_normal();
                }
            }
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            if (attackStep == 4 && motFramePassCheck(15.0f)) {
                if (floorFlag & FLOOR_WATER)
                    effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                else
                    effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            checkPadChangeAction(&seq);
            if (seqIsMotCancelableByAtk(seq) || seqIsMotCancelableByAtk(seq))
                plStatus |= PL_STATUS_ATTACK_END;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        }
        break;
    }
}

void cPl13::r1_lAttackBack()
{
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK_BACK + (attackStep - 1) * 2, NULL, 0, sequencePtr,
                         PL_MOT_L_ATTACK_BACK + (attackStep - 1) * 2, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        rno2 = 1;
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_L_ATTACK_BACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* Attacks with the left hand; it goes on as long as the button is pressed again in every round. seqFreeChk() makes the hits. */
void cPl13::r1_l2Attack()
{
    setAttackType(CPL_ATK_TYPE_L2);
    switch (rno2) {
    case 0: /* preparing */
        rno2++;
        attackStep = 1;
        motion.setMotion(motionPtr, MOT_L2_ATTACK, NULL, 0, sequencePtr, MOT_L2_ATTACK, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        plPadInputClear();
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* the attacks, one in each round of the motion */
        rno2++;
        motion.setMotion(motionPtr, MOT_L2_ATTACK_LOOP, NULL, 0, sequencePtr, MOT_L2_ATTACK_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_LOOP);
        timer = 0;
        timer2 = 0;
        /* fall through */
    case 3: /* at the end of a round: button pressed after the attack = once more, else 4 */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_LOOP) {
                if (timer <= 0) {
                    rno2++;
                } else {
                    timer = 0;
                    timer2++;
                }
            } else if (!(motion.motion[MOTION_HALF_0].seqFlag & SEQ_NO_KEY) && cPl13_Keyck_l2Attack_0()) {
                timer = 1;
            }
            if (motFramePassCheck(3.0f)) {
                effect_sys.emi_set(EFF_L2_ATTACK, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_L2_ATTACK_2, NULL, NULL, getPartsPtr(PL_PARTS_SHOULDER_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.emi_set(EFF_L2_ATTACK_3, NULL, NULL, getPartsPtr(PL_PARTS_ELBOW_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
            if (motFramePassCheck(42.0f))
                effect_sys.emi_set(EFF_L2_ATTACK_4, NULL, NULL, getPartsPtr(PL_PARTS_SHOULDER_L)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    case 4: /* the way back */
        rno2++;
        plPadInputClear();
        motion.setMotion(motionPtr, MOT_L2_ATTACK_END, NULL, 0, sequencePtr, MOT_L2_ATTACK_END, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* Whether another attack follows. */
int cPl13::cPl13_Keyck_l2Attack_0()
{
    if (padBitTrg & PL_PAD_BIT_ATTACK_2)
        return 1;
    return 0;
}

void cPl13::r1_l2AttackBack()
{
    pl_to_normal();
}

/* An attack in the air; started on the way down, it lifts the player a little. */
void cPl13::r1_lAttackJump()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_L_ATTACK_JUMP, 0.0f, 10.0f, 0);
        resetWepMove();
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_JUMP_L);
        attackStep++;
        rno2 = 1;
        if (plStatusOld & PL_STATUS_JUMP_D) {
            gravity = gravityDef;
            speedY = jumpSpeed * 0.5f;
            plStatus |= PL_STATUS_JUMP_U;
        }
        plSeReq3D(PL_SE_BANK_PL, PL_SE_L_ATTACK_JUMP, pos);
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                int stat;
                if ((stat = getPlPadStat(&seq)) && stat == PL_PAD_STAT_L_ATTACK)
                    setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                else if (plStatusOld & PL_STATUS_JUMP_U)
                    setRno12(PL_RNO1_JUMP_U, 0);
                else
                    setRno12(PL_RNO1_JUMP_D, 0);
            }
            if (attackStep > 8)
                attackStep = 8;
            set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
            if (plFlag & PLFLG_GROUND)
                setRno12(PL_RNO1_JUMP_LAND, 0);
        }
        break;
    }
}

/* The heavy attack in the air. */
void cPl13::r1_hAttackJump()
{
    switch (rno2) {
    case 0: /* preparing: a little up once more */
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        attackStep++;
        rno2 = 1;
        speedY = jumpSpeed / 5.0f;
        gravity = gravityDef / 5.4f;
        plStatus |= PL_STATUS_JUMP_U;
        plStatus &= ~PL_STATUS_JUMP_D;
        plStatusOld &= ~PL_STATUS_JUMP_D;
        plPadInputClear();
        /* fall through */
    case 1:
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* the attack: down to the ground */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP_2, pos);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP, pos);
        /* fall through */
    case 3: /* until the ground is reached */
        plStatus |= PL_STATUS_ATTACK;
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        break;
    case 4: /* landing */
        rno2++;
        motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plPadInputClear();
        if (floorFlag & FLOOR_WATER)
            effect_sys.emi_set(EFF_GROUND_HIT_WATER, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        else
            effect_sys.emi_set(EFF_GROUND_HIT, NULL, NULL, worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_LAND, pos);
        copyVec(airMove, unitVec);
        /* fall through */
    case 5: {
        plStatus |= PL_STATUS_H_ATK_LAND | PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_ATTACK_END;
                pl_to_normal();
            }
        }
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & (PL_SEQ_CANCEL_NORM | PL_SEQ_CANCEL_ATK))
            resetAttackStep();
        checkPadChangeAction(&seq);
        break;
    }
    }
}

/* Starts the wind mode: the player runs faster. */
void cPl13::r1_Attack_ryuha0()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA0);
    setDmCnt(2);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA0);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_WIND, NULL, 0, sequencePtr, MOT_WIND, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        ckPlFlagBits |= CK_MODE_WIND;
        modeTime = MODE_TIME;
        mode_step = 2;
        if (!check_EmPl())
            Flg_on(Sys.stopFlag, STOP_ENEMY);
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                windEffTimer = 0;
                pl_to_normal();
                if (!check_EmPl())
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
            }
            if (motFramePassCheck(35.0f))
                effect_sys.emi_set(EFF_WIND, NULL, NULL, plWep[WEP_MODE]->getPartsPtr(5)->worldMat, plWep[WEP_MODE],
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(50.0f))
                effect_sys.emi_set(EFF_WIND_GROUND, NULL, NULL, worldMat, this,
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            if (motFramePassCheck(60.0f)) {
                windSeTimer = 0;
                ckPlFlagBits |= CK_WIND_EFF;
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Starts the forest mode: shields protect the player. */
void cPl13::r1_Attack_ryuha1()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA1);
    setDmCnt(2);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA1);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_FOREST, NULL, 0, sequencePtr, MOT_FOREST, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        if (ckPlFlagBits & CK_MODE_FOREST) {
            mode_step++;
            if (mode_step > 2)
                mode_step = 2;
        } else {
            ckPlFlagBits |= CK_MODE_FOREST;
            mode_step = 2;
        }
        ckPlFlagBits |= CK_FOREST_START;
        modeTime = MODE_TIME;
        if (!check_EmPl())
            Flg_on(Sys.stopFlag, STOP_ENEMY);
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
                if (!check_EmPl())
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
            }
            if (motFramePassCheck(55.0f))
                effect_sys.emi_set(EFF_FOREST, NULL, NULL, plWep[WEP_MODE]->getPartsPtr(0)->worldMat, plWep[WEP_MODE],
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Starts the fire mode: the second attack shoots too (seqFreeChk). */
void cPl13::r1_Attack_ryuha2()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA2);
    setDmCnt(2);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA2);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_FIRE, NULL, 0, sequencePtr, MOT_FIRE, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        ckPlFlagBits |= CK_MODE_FIRE;
        ckPlFlagBits &= ~(CK_FIRE_READY | CK_FIRE_SHOT);
        modeTime = MODE_TIME;
        mode_step = 0;
        if (!check_EmPl())
            Flg_on(Sys.stopFlag, STOP_ENEMY);
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
                if (!check_EmPl())
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Starts the mountain mode: the player is slow and cannot jump, but no hit interrupts him, and
   enemies near him are knocked away. */
void cPl13::r1_Attack_ryuha3()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA3);
    setDmCnt(2);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_RYUHA3);
        resetWepMove();
        motion.setMotion(motionPtr, MOT_MOUNTAIN, NULL, 0, sequencePtr, MOT_MOUNTAIN, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        ckPlFlagBits |= CK_MODE_MOUNTAIN;
        modeTime = MODE_TIME;
        ckPlFlagBits &= ~CK_MOUNTAIN_EFF;
        plFlag |= PLFLG_NO_REEL;
        mode_step = 0;
        timer = 0;
        windEffTimer = 0;
        if (!check_EmPl())
            Flg_on(Sys.stopFlag, STOP_ENEMY);
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
                if (!check_EmPl())
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
            }
            if (motFramePassCheck(60.0f))
                effect_sys.emi_set(EFF_MOUNTAIN, NULL, NULL, plWep[WEP_MODE]->getPartsPtr(0)->worldMat, plWep[WEP_MODE],
                                   0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            if (frame >= 60.0f)
                ckPlFlagBits |= CK_MOUNTAIN_ATTACK | CK_MOUNTAIN_WEP_EFF;
            if (frame >= 120.0f)
                ckPlFlagBits |= CK_MOUNTAIN_EFF;
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Ends the mode. */
void cPl13::r1_Attack_ryuha9()
{
    plStatus |= PL_STATUS_RYUHA;
    setAttackType(CPL_ATK_TYPE_RYUHA9);
    setDmCnt(2);
    switch (rno2) {
    case 0: {
        u32 endMotionNo[] = {MOT_WIND_END, MOT_FOREST_END, MOT_FIRE_END, MOT_MOUNTAIN_END};
        s16 flag[] = {CK_MODE_WIND, CK_MODE_FOREST, CK_MODE_FIRE, CK_MODE_MOUNTAIN, -1, -1};
        rno2++;
        u16 no = 0;
        attackStep = 1;
        plPadInputClear();
        resetWepMove();
        for (u16 i = 0; flag[i] >= 0; i++) {
            if (ck_PlFlag(flag[i])) {
                no = i;
                break;
            }
        }
        u32 motionNo = endMotionNo[no];
        motion.setMotion(motionPtr, motionNo, NULL, 0, sequencePtr, motionNo, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        if (ckPlFlagBits & CK_MODE_WIND)
            ckPlFlagBits &= ~CK_WIND_EFF;
        if (ckPlFlagBits & CK_MODE_MOUNTAIN) {
            plFlag &= ~PLFLG_NO_REEL;
            ckPlFlagBits &= ~CK_MOUNTAIN_ATTACK;
            effect_sys.emi_set(EFF_MOUNTAIN_END, NULL, NULL, plWep[WEP_MODE]->getPartsPtr(0)->worldMat,
                               plWep[WEP_MODE], 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        }
        ckPlFlagBits &= ~CK_MODE;
        mode_step = 0;
        if (!check_EmPl())
            Flg_on(Sys.stopFlag, STOP_ENEMY);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                pl_to_normal();
                if (!check_EmPl())
                    Flg_off(Sys.stopFlag, STOP_ENEMY);
            }
            if (motion.motion[MOTION_HALF_0].motionNo == MOT_MOUNTAIN_END) {
                f32 frame = motion.motion[MOTION_HALF_0].frame;
                if (frame >= 0.0f)
                    ckPlFlagBits &= ~CK_MOUNTAIN_WEP_EFF;
                if (frame >= 160.0f)
                    ckPlFlagBits &= ~CK_MOUNTAIN_EFF;
            }
        }
        break;
    }
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    checkPadChangeAction(&seq);
}

/* Ends the mode. An attack close around the player (frames 57 to 59) and one with a long range (frames 61 to 67);
   then beams fall from the sky in front of the camera, and every frame an attack hits at random positions there, not
   those of the beams (frames 247 to 412); the spear hits too. The last attack has the longest range (frames 424 to 432).
   */
void cPl13::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO | PL_STATUS_ATTACK;
    setAttackType(CPL_ATK_TYPE_SP);
    switch (rno2) {
    case 0: {
        int step = 1;

        plPadInputClear();
        rno2 = step;
        attackStep = step;
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_SP_COMBO, NULL, 0, sequencePtr, PL_MOT_SP_COMBO, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        plCameraReq(PL_CAMERA_SP_COMBO, 0);
        setSpComboLight(1, 30);
        plFlag |= PLFLG_COMBO_TIMER_STOP;
        mode_step = 0;
        ckPlFlagBits &= ~(CK_MODE | CK_WIND_EFF | CK_MOUNTAIN_EFF | CK_MOUNTAIN_WEP_EFF | CK_MOUNTAIN_ATTACK);
        effect_sys.emi_set(EFF_SP_AXE, NULL, NULL, plWep[WEP_SP]->getPartsPtr(1)->worldMat, plWep[WEP_SP], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_AXE_2, NULL, NULL, plWep[WEP_SP]->getPartsPtr(1)->worldMat, plWep[WEP_SP], 0,
                           cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_SP_BODY, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        effect_sys.emi_set(EFF_COM_SP_COMBO, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        timer = 0;
        timer2 = 0;
        timer3 = 0;
        Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO, cVoice::FLAG_WAIT, 100);
    }
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
                resetEvtCam();
                pl_to_normal();
                retSpComboLight(30);
                plSpComboEndProc();
            } else if (motFramePassCheck(247.0f)) {
                plFlag &= ~PLFLG_COMBO_TIMER_STOP;
            }
            f32 frame = motion.motion[MOTION_HALF_0].frame;
            if (frame >= 57.0f && frame <= 59.0f) {
                ATK_CK_WORK work;
                VEC atkPos = {0.0f, 0.0f, 5.0f, 1.0f};

                sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                pl_AttackCk(&work, 25.0f, atkPos, atkPos, CPL_ATK_TYPE_SP, 1, 10);
            }
            if (frame >= 61.0f && frame <= 67.0f) {
                ATK_CK_WORK work;
                VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};

                sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                pl_AttackCk(&work, 380.0f, atkPos, atkPos, CPL_ATK_TYPE_SP, 2, 10);
            }
            if (frame >= 247.0f && frame <= 412.0f) {
                VEC start;
                VEC dir;
                VEC hitPos;
                VEC move;
                MTX rot;
                VEC from;
                VEC to;
                VEC koten;
                u32 num;
                f32 rate;

                f32 *camPos = start;
                copyVec(camPos, CamWork.get_pos());
                copyVec(dir, CamWork.get_dir());
                /* a random point in front of the camera: 100 to 390 away, up to 20 degrees to the side */
                rate = (int)(GameRnd() % 30);
                rate += 10.0f;
                rate *= 10.0f;
                capVu0ScaleVector(move, dir, rate);
                rate = (int)(GameRnd() % 40 - 20);
                rate *= PI / 180.0f;
                sceVu0RotMatrixY(rot, unitMat, rate);
                sceVu0ApplyMatrix(move, rot[0], move);
                capVu0AddVectorXYZ(hitPos, camPos, move);
                from = hitPos;
                to = hitPos;
                from[1] += 500.0f;
                to[1] -= FLOOR_DEPTH;
                u32 *poly = cAD.HitCheck(num, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
                if (num) {
                    cAD.getKoten(poly, 0, koten);
                    copyVec(hitPos, koten);
                }

                ATK_CK_WORK work;
                f32 angle = 0.0f;
                f32 dist = 60.0f;

                /* there and at six more points, each 60 away from the one before */
                for (u16 i = 0; i < 7; i++) {
                    MTX mat;
                    VEC step;

                    step[0] = step[1] = 0.0f;
                    step[2] = dist;
                    step[3] = 1.0f;
                    if (i == 0) {
                        step[2] = 0.0f;
                    } else {
                        sceVu0RotMatrixY(mat, unitMat, angle);
                        sceVu0ApplyMatrix(step, mat[0], step);
                    }
                    capVu0AddVectorXYZ(hitPos, hitPos, step);
                    pl_AttackCk(&work, 30.0f, hitPos, hitPos, CPL_ATK_TYPE_SP, 3, 10);
                    angle = Adjust_theta(angle + 60.0f); /* a slip: degrees, but the angle is in radians */
                }
                timer2--;
                if (timer2 <= 0) {
                    timer2 = 20;
                    padVibReq(PL_VIB_0, 20, 0, 0, 0, 0, NULL);
                }
            }
            if (frame >= 424.0f && frame <= 432.0f) {
                ATK_CK_WORK work;
                VEC atkPos = {0.0f, 0.0f, 0.0f, 1.0f};

                sceVu0ApplyMatrix(atkPos, getWMat2()[0], atkPos);
                pl_AttackCk(&work, 450.0f, atkPos, atkPos, CPL_ATK_TYPE_SP, 4, 10);
            }
            /* what falls is drawn at random points of its own, not where it hits */
            if (frame >= 245.0f && frame <= 415.0f) {
                timer %= 4;
                if (!timer) {
                    VEC start;
                    VEC dir;
                    VEC hitPos;
                    VEC move;
                    MTX rot;
                    VEC from;
                    VEC to;
                    VEC koten;
                    u32 num;
                    f32 rate;

                    f32 *camPos = start;
                    copyVec(camPos, CamWork.get_pos());
                    copyVec(dir, CamWork.get_dir());
                    rate = (int)(GameRnd() % 20);
                    rate += 10.0f;
                    rate *= 10.0f;
                    capVu0ScaleVector(move, dir, rate);
                    rate = (int)(GameRnd() % 40 - 20);
                    rate *= PI / 180.0f;
                    sceVu0RotMatrixY(rot, unitMat, rate);
                    sceVu0ApplyMatrix(move, rot[0], move);
                    capVu0AddVectorXYZ(hitPos, camPos, move);
                    from = hitPos;
                    to = hitPos;
                    from[1] += 500.0f;
                    to[1] -= FLOOR_DEPTH;
                    u32 *poly = cAD.HitCheck(num, from, to, ATARI_GROUND_PL, 0, 0, NULL, NULL);
                    if (num) {
                        cAD.getKoten(poly, 0, koten);
                        copyVec(hitPos, koten);
                    }

                    VEC effAng;

                    effAng[0] = effAng[1] = effAng[2] = 0.0f;
                    effAng[3] = 1.0f;

                    effect_sys.emi_set(EFF_SP_BEAM, hitPos, effAng, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                    timer3 ^= 1;
                    if (!timer3)
                        plSeReq3D(PL_SE_BANK_PL, SE_SP_BEAM, hitPos);
                }
                timer++;
            }
            if (motFramePassCheck(245.0f)) {
                effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
                effect_sys.eff_del(EFF_COM_SP_COMBO, cEFF_SYSTEM::EFF_KIND_PL_ATTACK, getPartsPtr(PL_PARTS_ROOT)->worldMat, this, 0);
            }
            if (motFramePassCheck(453.0f))
                padVibReq(PL_VIB_1, 30, 0, 0x80, 0, 0, NULL);
            if (motFramePassCheck(80.0f))
                Flg_on(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(240.0f))
                Flg_off(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(425.0f) == 1)
                Flg_on(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(560.0f) == 1)
                Flg_off(Sys.stopFlag, STOP_ENEMY);
            if (motFramePassCheck(560.0f))
                Voice.playVoice(get_PlId(), PL_VOICE_SP_COMBO_2, cVoice::FLAG_WAIT, 100);
        }
        break;
    }
}

/* In the wind mode the player runs with another motion. */
int cPl13::get_run_motNo()
{
    int motionNo = PL_MOT_RUN;

    if (ck_PlFlag(CK_MODE_WIND))
        motionNo = MOT_WIND_RUN + mode_step;
    return motionNo;
}

/* The AI does not use the forest while another mode is active. */
int cPl13::plRyuhaOkCk(u8 no)
{
    if (check_EmPl()) {
        switch (no) {
        case RYUHA_FOREST:
            if (ckPlFlagBits & CK_MODE) {
                if (!(ckPlFlagBits & CK_MODE_FOREST))
                    return 0;
                return 1;
            }
            break;
        default:
            return 1;
        }
    }
    return 1;
}
