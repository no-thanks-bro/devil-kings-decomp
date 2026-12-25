/* The common part of all soldiers and other enemies (class cEmBase): walking, waiting for a chance, guarding and jumping, and everything that an attack
   does to them. The allied soldiers use it too. The kinds in cEm*.cpp are derived from it. */
#include "cEmBase.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cCamera.h"
#include "cComboRewardCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmWep.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "global.h"
#include "libc.h"
#include "main.h"
#include "sub.h"
#include "sub_draw.h"
#include "YsClip.h"

/* Effects. */
enum
{
    EFF_DM_UKI = 0x8,    /* knocked up or away */
    EFF_SLASH = 0x10,
    EFF_SLASH_B = 0x11,
    EFF_SLASH_12 = 0x12,
    EFF_THRUST = 0x13,
    EFF_THRUST_B = 0x14,
    EFF_WEP005 = 0x22,
    EFF_DM_KAITEN = 0x5A,  /* only removed; neither the code nor the effect file of a room starts it */
    EFF_WEP015 = 0x12D,
    EFF_WEP009 = 0x181,
    EFF_HINOTAMA = 0x18E, /* knocked away and burning */
    EFF_HUTTOBI = 0x19D,  /* trail of one knocked away by a special attack */
    EFF_DM_SIRI_MOTI_STOP = 0x40B,
    EFF_DM_SPLINTER = 0xAC, /* splinters that fly off, after one in eight light attacks */
    EFF_DM_MEGUMI = 0x41C,
    EFF_DEVIL_START = 0x4F1
};

/* What the sequence of a motion triggers (_Motion::seqFlag). */
enum
{
    SEQ_STEP_R = 0x1,
    SEQ_STEP_L = 0x2,
    SEQ_TOBI_HOLD = 0x4,  /* the projectile follows the right hand */
    SEQ_TOBI_SHOT = 0x8,
    SEQ_ATK = 0x10,
    SEQ_ATK_EFF = 0x20,
    SEQ_FALL_EFF = 0x100,
    SEQ_FALL_SE = 0x200,
    SEQ_FALL_SE_2 = 0x400,
    SEQ_ATK_SE = 0x1800
};

/* Sounds of cEmCtrl::dmSeBankNo. */
enum
{
    SE_FLOOR_EARTH = 60, /* the first number for each kind of ground */
    SE_FLOOR_MUD = 80,
    SE_FLOOR_WATER = 100,
    SE_FLOOR_GRASS = 120,
    SE_FLOOR_40 = 140,
    SE_STEP_R = 12, /* these four are added to the number for the ground */
    SE_STEP_L = 13,
    SE_FALL = 14,
    SE_FALL_2 = 15,
    SE_HIT_CRITICAL = 0x3A,
    SE_HIT_BASARA_UP = 0xBE,
    SE_DEVIL_START = 0xBF,
    SE_GUARD = 0xDB /* or 0xDC, by chance */
};

/* Sounds of cRoom::stageBankNo. */
enum
{
    STAGE_SE_WAIT = 0x26 /* a waiting soldier: this number or 0x27 */
};

enum
{
    DEVIL_MODE_TIME = 600,
    DEVIL_MODE_MAX = 2,
    GUARD_DM_CNT = 10,
    RYUHA_MEGUMI = 5 /* cPl::ryuhaNo: the special attack with ATK_KIND_MEGUMI */
};

/* GUESS: the size of a general is written as a sum; 1.07f is a different number. */
#define EM_SCALE_BUSYOU (1.05f + 0.02f)

f32 em_scale_tbl[27] = {
    1.0f,
    1.0f,
    1.0f,
    1.05f,
    1.0f,
    1.05f,
    1.0f,
    1.05f,
    EM_SCALE_BUSYOU, /* EM_TYPE_BUSYOU */
    EM_SCALE_BUSYOU,
    1.06f,
    1.06f,
    EM_SCALE_BUSYOU,
    EM_SCALE_BUSYOU,
    EM_SCALE_BUSYOU,
    EM_SCALE_BUSYOU,
    1.0f, /* EM_TYPE_SHIELD */
    1.0f,
    1.2f,
    1.2f,
    1.75f, /* EM_TYPE_TOSSHIN */
    1.2f,
    1.0f,
    1.0f,
    1.05f, /* EM_TYPE_MACHINE */
    1.05f,
    1.2f
};

/* The rows start at EM_ATK_TYPE_B. */
u8 em_atk_kind_tbl[][cEmBase::EM_ATK_NO_MAX] = {
    {ATK_CK_WORK::ATK_KIND_NOKE, ATK_CK_WORK::ATK_KIND_NOKE, ATK_CK_WORK::ATK_KIND_NOKE, ATK_CK_WORK::ATK_KIND_FLY},
    {ATK_CK_WORK::ATK_KIND_WEAK, ATK_CK_WORK::ATK_KIND_WEAK, ATK_CK_WORK::ATK_KIND_WEAK, ATK_CK_WORK::ATK_KIND_WEAK},
    {ATK_CK_WORK::ATK_KIND_NOKE, ATK_CK_WORK::ATK_KIND_NOKE, ATK_CK_WORK::ATK_KIND_NOKE, ATK_CK_WORK::ATK_KIND_NOKE},
    {ATK_CK_WORK::ATK_KIND_FLY, ATK_CK_WORK::ATK_KIND_HUTTOBI, ATK_CK_WORK::ATK_KIND_HUTTOBI, ATK_CK_WORK::ATK_KIND_HUTTOBI},
    {ATK_CK_WORK::ATK_KIND_HUTTOBI, ATK_CK_WORK::ATK_KIND_HUTTOBI, ATK_CK_WORK::ATK_KIND_HUTTOBI, ATK_CK_WORK::ATK_KIND_HUTTOBI}
};

void cEmBase::sub_main()
{
    if (emType == EM_TYPE_SHIELD) {
        if (emBaseFlgDm == 0)
            oba.flag |= cOba::OBA_HEAVY;
        else
            oba.flag &= ~cOba::OBA_HEAVY;
    }
}

/* Transparent enough to be removed. */
static inline int isFaded(u8 alpha)
{
    return alpha <= cEmBase::DIE_ALPHA_STEP;
}

/* Once per frame: takes a hit, runs the state (rno0), looks for a target, plays the motion, moves up to the walls, moves
   the weapons and lets a dead enemy drop its item and fade out. On DIFFICULTY_HARD it also lets generals become devils for a
   while. */
void cEmBase::Main()
{
    Dm_ck();
    oldAngY = ang[1];
    if (devilTimer > 0) {
        devilTimer--;
        if (devilTimer == 0) {
            EmCtrl.subDevilModeNum();
            atkPowerAdd = 0.0f;
        }
    }
    if (Game.GetRealDifficulty() == DIFFICULTY_HARD && (emflg & EMFLG_ENEMY) && !(emflg & EMFLG_NO_TARGET) && busyouCk(1)
        && devilTimer == 0 && EmCtrl.devilModeWait == 0 && !(emBaseFlg & EMBASEFLG_CLIP)
        && EmCtrl.devilModeNum < DEVIL_MODE_MAX && Game.get_pRoom()->gameNonStopCnt % 20u == 0
        && GameRnd() < 10 && (emBaseFlg & EMBASEFLG_TARGET_PL) && !(emBaseFlg2 & EMBASEFLG2_ATTACK)) {
        devilTimer = DEVIL_MODE_TIME;
        battleWait = 120;
        EmCtrl.addDevilModeNum();
        atkPowerAdd = 5000.0f;
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_DEVIL_START, pos, 0, 0, 0, 0);
        effect_sys.emi_set(EFF_DEVIL_START, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
    if (EmCtrl.bukaAtkOn != 0) {
        if ((emflg & EMFLG_ENEMY) && !(emflg & EMFLG_NO_TARGET))
            emBaseFlg |= EMBASEFLG_BUKA_ATK;
    } else {
        emBaseFlg &= ~EMBASEFLG_BUKA_ATK;
    }
    if (isBukaAtkStart(&EmCtrl))
        emBaseFlg |= EMBASEFLG_FEVER;
    if (!(emBaseFlg & EMBASEFLG_CLIP) && ((emBaseFlg2 & EMBASEFLG2_DEVIL_EFF) || devilTimer > 0)) {
        if (Game.get_pRoom()->gameNonStopCnt % 3u == 0)
            effect_sys.emi_set(EFF_COM_DEVIL, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
    if (emBaseFlg & EMBASEFLG_CLIP) {
        setScrSetTimeMax(7);
        motion.motion[MOTION_HALF_0].flag |= _Motion::FLAG_NO_UPDATE;
    } else {
        setScrSetTimeMax(7);
        motion.motion[MOTION_HALF_0].flag &= ~_Motion::FLAG_NO_UPDATE;
    }
    moveKyoukou();
    if (emflg & EMFLG_EVENT_WAIT)
        setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
    emBaseFlg &= ~EMBASEFLG_GUARD;
    emBaseFlg2Old = emBaseFlg2;
    emBaseFlg2 = 0;
    switch (rno0) {
    case R0_INIT:
        r0_init();
        return;
    case R0_MOVE:
        r0_move();
        break;
    case R0_DAMAGE:
        R0_damage_base();
        break;
    }
    sub_main();
    motStopTimerMove();
    if ((emBaseFlg & EMBASEFLG_HIT_SE) && motStopTimer == 0) {
        emBaseFlg &= ~EMBASEFLG_HIT_SE;
        hit_se_call();
        hit_mark_eff_call();
    }
    if (emBaseFlg & EMBASEFLG_ATTR_EFF)
        zokusei_mark_eff_move();
    if (emBaseFlg & EMBASEFLG_CLIP) {
        Search_Target();
        NullWorldCalc();
    } else {
        Search_Target();
        motStopMotMove();
        PartsWorldCalc();
        gamanDm();
        em_base_seq_move(0);
    }
    if (!(emBaseFlg & EMBASEFLG_ON_MAT)) {
        if (!(emBaseFlg & EMBASEFLG_NO_FALL)) {
            if (emBaseFlg2 & EMBASEFLG2_JUMP) {
                moveXZ_jumping();
                em_oba_hit_ck();
                em_hit_ck();
                if (jumpDown == 0)
                    moveY_jumpU();
                else
                    moveY_jumpD();
            } else {
                em_oba_hit_ck();
                em_hit_ck();
                em_pos_setY();
                if (jumpDown == 1)
                    jumpDown = 0;
            }
        } else {
            em_oba_hit_ck();
            em_hit_ck();
        }
    }
    if (!(emBaseFlg & EMBASEFLG_CLIP) || emType == EM_TYPE_IWA) {
        if (wep00Ptr)
            wep00Ptr->Main();
        if (wep01Ptr)
            wep01Ptr->Main();
    } else {
        em_Hide_On();
    }
    if (!(emBaseFlg2 & EMBASEFLG2_ATTACK))
        emBaseFlg &= ~EMBASEFLG_FEVER;
    if (emflg & EMFLG_DIE_EVENT) {
        if (itemTblNo) {
            ComboRewardCtrl.set_NewItem(itemTblNo, getWorldPos(), 1);
            itemTblNo = 0;
            emflg &= ~EMFLG_DROP_ITEM;
        } else if (emflg & EMFLG_DROP_ITEM) {
            emflg &= ~EMFLG_DROP_ITEM;
            ComboRewardCtrl.set_NewItem(cComboRewardCtrl::TABLE_LIFE, getWorldPos(), 1);
        }
    }
    nextAlpha = alpha;
    if (emflg & EMFLG_DIE) {
        if (emBaseFlg & EMBASEFLG_DIE_SOON) {
            nextAlpha = 0;
        } else if (nextAlpha > DIE_ALPHA_STEP) {
            nextAlpha -= DIE_ALPHA_STEP;
        }
        if (isFaded(nextAlpha)) {
            nextAlpha = 0;
            Release();
        }
    } else if (camDist < EmCtrl.camFadeDist) {
        if (!(emBaseFlg & EMBASEFLG_NO_FADE) && nextAlpha < ALPHA_OPAQUE) {
            nextAlpha += 16;
            if (nextAlpha > ALPHA_OPAQUE)
                nextAlpha = ALPHA_OPAQUE;
        }
    } else if (nextAlpha > 8) {
        nextAlpha -= 8;
    } else {
        nextAlpha = 0;
    }
    SetAlpha(nextAlpha);
}

void cEmBase::Release()
{
    if ((emflg & EMFLG_DIE_EVENT) && groupManager == NULL)
        changeGroupManager();
    em_kage_del();
    freeYarareAtWork();
    oba.Oba_free();
    state &= ~OBJ_ACTIVE;
    state &= ~OBJ_SHOW;
    state &= ~OBJ_SIGNAL;
    detachParent();
    emBaseFlg |= EMBASEFLG_RELEASED;
    onMatFlag = NULL;
    onMatObj = NULL;
    onMatPartsNo = 0;
    if (tobiNo != -1) {
        TobiCtrl.Tobi_Cancel(tobiNo);
        tobiNo = -1;
    }
}

/* Sets everything to its first values when an enemy is created or used again: size and height by its emType, which
   soldiers move mirrored, and the speed. r0_init() of its class comes later. */
void cEmBase::em_base_initialize()
{
    PartsWorldCalc();
    yarareNum = 0;
    motStopTimer = 0;
    emBaseFlg = 0;
    emBaseFlg2 = 0;
    demonType = 0;
    memset(&dm, 0, sizeof(dm));
    atk.init();
    nextAlpha = alpha;
    gravityDef = 0.18f;
    jumpSpeed = 3.0f;
    speedY = -3.0f;
    dieTime = 0;
    rootBlockNo = 0;
    field_0x6e1 = 0;
    plFirst = 0;
    targetOn = 0;
    guardWait = 0;
    dmKind = 0;
    vsyncCount = 0;
    gamanAng = 0.0f;
    gamanPartsNo = 0;
    drawTime = 0;
    attrEffTimer = 0;
    kyoukou = 0;
    kyoukouTime = 0;
    gravity = 0.0f;
    atkType = 0;
    atkUpTime = 0;
    emBaseFlgDm = 0;
    tobiNo = -1;
    wallHitTime = 0;
    u8 type = emType;
    if (type < 29) { /* a slip: em_scale_tbl ends at 26 */
        scale = em_scale_tbl[type];
        if (nameId != -1)
            scale = em_scale_tbl[type] + 0.03f;
    }
    cObj::scale[2] = cObj::scale[1] = cObj::scale[0] = scale;
    /* in centimetres */
    f32 heightTbl[27] = {180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f,
                         180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 180.0f, 190.0f, 190.0f,
                         180.0f, 180.0f, 210.0f, 210.0f, 180.0f, 120.0f, 220.0f};
    u8 kind = emType;
    height = heightTbl[kind] * 0.1f * cObj::scale[1];
    emExt = &EmCtrl.emExt[kind];
    /* every other soldier of the kinds that have no case here moves mirrored */
    defMotFlg = 0;
    switch (kind) {
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
    case EM_TYPE_TEPPOU:
    case EM_TYPE_HORN:
    case EM_TYPE_IWA:
    case EM_TYPE_HAMMER:
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
    case EM_TYPE_BOMB:
    case EM_TYPE_NIGE:
    case EM_TYPE_MACHINE:
    case EM_TYPE_OBJECT:
    case EM_TYPE_KIBA:
    case EM_TYPE_DEMOLITION: /* no enemy has this type or the next one as its emType */
    case EM_TYPE_DENREI:
    case EM_TYPE_UMA:
    case EM_TYPE_EMPL:
        break;
    default:
        if ((workId & 1) && emType != EM_TYPE_MACHINE)
            defMotFlg = _Motion::FLAG_MIRROR;
        break;
    }
    searchDist = emExt->searchDist;
    act_flag = 0;
    PartsInit();
    atkUpTime = 0;
    walkSpeed = 1.0f;
    switch (emType) {
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_13:
        walkSpeed = 1.3f;
        break;
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_11:
        walkSpeed = 1.1f;
        break;
    }
    hitPoly[0] = NULL;
    hitPoly[1] = NULL;
    setScrSetTimeMax(7);
    moveArea = 2;
    copyVec(oldPos, pos);
    dmCnt = 3;
    wallKind = 0;
    getting = 0;
    basaraUpTime = 0;
    basaraUpKeizokuTime = 0;
    fireKill = 0;
    devilTimer = 0;
    shinobi_type = SHINOBI_TYPE_NORMAL;
    setRno0123(R0_INIT, 0, 0, 0);
    PartsInit();
}

void cEmBase::Initialize()
{
    PartsWorldCalc();
    cObj::scale[2] = cObj::scale[1] = cObj::scale[0] = scale;
}

void cEmBase::em_base_init()
{
    atkPower = emExt->atkPower;
    atkPowerAdd = 0.0f;
    defence = emExt->defence;
    if (nameId != -1)
        atkPower *= 1.2f;
    motion.init(this, motionPtr);
    u8 no = mot_no_ret_wait00();
    if (getEmType() == EM_TYPE_SHINOBI || getEmType() == EM_TYPE_SHINOBI_2) {
        if (shinobi_type == SHINOBI_TYPE_FLY)
            no = MOT_SHINOBI_WAIT;
    }
    motion.setMotion(motionPtr, no, NULL, 0, NULL, 0, 0.0f, 0.0f, defMotFlg);
    motion.moveMotion();
    em_Yarare_set();
    dm.field_0x58 = 0;
    dm.isHit = 0;
    dmSum = 0;
    dmSumTime = 0;
    dmComboNum = 0;
    dmComboTime = 0;
    guardCnt = 0;
    guardTime = 0;
    field_0x23c = 0;
    targetOn = 0;
    target = NULL;
    shieldLife = SHIELD_NONE;
    dmCnt = 3;
    kageY = pos[1] = GetPosY(pos, ATARI_GROUND);
    PartsInit();
    attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
    scrSetTime = workId % scrSetTimeMax;
    emBaseFlg |= EMBASEFLG_OLD_POS;
    battleDist = emExt->battleDist + GameRand_set_sp0_1() * 10.0f;
    turnStep = PI / 180.0f * 10.0f;
    wallTurnWait = 0;
    em2_flag = 0;
    noGroundTime = 0;
    setRno0123(R0_INIT, 0, 0, 0);
}

void cEmBase::em_base_wep_init()
{
    if (wep00Ptr)
        wep00Ptr->PartsInit();
    if (wep01Ptr)
        wep01Ptr->PartsInit();
}

/* Which kind of sound a hit with its weapon makes, by the eEmId of the weapon. */
u8 cEmBase::em_check_WepType_SE()
{
    if (wep00Ptr) {
        switch (wep00Ptr->getId()) {
        case EM_ID_WEP000:
        case EM_ID_WEP004:
        case EM_ID_WEP008:
        case EM_ID_WEP016:
        case EM_ID_WEP017:
        case EM_ID_WEP020:
        case EM_ID_WEP022:
        case EM_ID_WEP025:
        case EM_ID_WEP028:
        case EM_ID_WEP030:
        case EM_ID_WEP036:
        case EM_ID_WEP039:
        case EM_ID_WEP041:
        case EM_ID_WEP047:
        case EM_ID_WEP050:
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return ATK_CK_WORK::ATK_SE_SWORD;
        case EM_ID_WEP001:
        case EM_ID_WEP014:
        case EM_ID_WEP018:
        case EM_ID_WEP021:
        case EM_ID_WEP026:
        case EM_ID_WEP029:
        case EM_ID_WEP037:
        case EM_ID_WEP040:
        case EM_ID_WEP048:
        case EM_ID_WEP051:
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return ATK_CK_WORK::ATK_SE_SPEAR;
        case EM_ID_WEP002:
        case EM_ID_WEP019:
        case EM_ID_WEP027:
        case EM_ID_WEP038:
        case EM_ID_WEP049:
            return ATK_CK_WORK::ATK_SE_WEP002;
        case EM_ID_WEP005:
            return ATK_CK_WORK::ATK_SE_WEP005;
        case EM_ID_WEP010:
            return ATK_CK_WORK::ATK_SE_WEP010;
        case EM_ID_WEP003:
            return ATK_CK_WORK::ATK_SE_WEP003;
        case EM_ID_WEP009:
        case EM_ID_WEP012:
        case EM_ID_WEP023:
        case EM_ID_WEP031:
        case EM_ID_WEP042:
            return ATK_CK_WORK::ATK_SE_WEP009;
        case EM_ID_WEP015:
        case EM_ID_WEP024:
        case EM_ID_WEP032:
        case EM_ID_WEP043:
        case EM_ID_WEP052:
            return ATK_CK_WORK::ATK_SE_WEP015;
        }
    }
    return 0;
}

/* R0_MOVE: calls the function of the state rno1. The classes override those functions, so the same rno1 can mean
   something else there. */
void cEmBase::r0_move()
{
    em_kage_set();
    switch (rno1) {
    default:
        setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
        /* fall through */
    case R1_WAIT00:
        em_r1_move_wait00();
        break;
    case R1_WAIT01:
        em_r1_move_wait01();
        break;
    case R1_MOVE:
        em_r1_move_move();
        break;
    case R1_MOVE2:
        em_r1_move_move2();
        break;
    case R1_UKAGAI_L:
        em_r1_move_ukagai_l();
        break;
    case R1_UKAGAI_R:
        em_r1_move_ukagai_r();
        break;
    case R1_B_ATK01:
        em_r1_move_b_atk01();
        break;
    case R1_B_ATK02:
        em_r1_move_b_atk02();
        break;
    case R1_B_ATK03:
        em_r1_move_b_atk03();
        break;
    case R1_B_ATK04:
        em_r1_move_b_atk04();
        break;
    case R1_S_ATK01:
        em_r1_move_s_atk01();
        break;
    case R1_S_ATK02:
        em_r1_move_s_atk02();
        break;
    case R1_S_ATK03:
        em_r1_move_s_atk03();
        break;
    case R1_S_ATK04:
        em_r1_move_s_atk04();
        break;
    case R1_ATK_DASH:
        em_r1_move_atk_dash();
        break;
    case R1_JUMP_UP:
        em_r1_move_jump_up();
        break;
    case R1_JUMP_TOP:
        em_r1_move_jump_top();
        break;
    case R1_JUMP_DOWN:
        em_r1_move_jump_down();
        break;
    case R1_JUMP_GROUND:
        em_r1_move_jump_ground();
        break;
    case R1_JUMP_ATK_UP:
        em_r1_move_jump_atk_up();
        break;
    case R1_JUMP_ATK_DOWN:
        em_r1_move_jump_atk_down();
        break;
    case R1_JUMP_ATK_GROUND:
        em_r1_move_jump_atk_ground();
        break;
    case R1_GUARD:
        em_r1_move_guard();
        break;
    case R1_NIGE:
        em_r1_move_nige();
        break;
    }
}

/* R0_DAMAGE: calls the function of the reaction rno1 that Dm_ck() has chosen. emBaseFlgDm is made new in every frame;
   emBaseFlgDmOld keeps the one of the last frame. */
void cEmBase::R0_damage_base()
{
    emBaseFlgDmOld = emBaseFlgDm;
    emBaseFlgDm = 0;
    switch (rno1) {
    case R1_DM_BACK:
        em_r1_dm_back();
        break;
    case R1_DM_HIKIYOSE:
        em_r1_dm_hikiyose();
        break;
    case R1_DM_MEGUMI:
        em_r1_dm_megumi();
        break;
    case R1_DM_KUSI:
        em_r1_dm_kusi();
        break;
    case R1_DM_YUKIDAMA:
        em_r1_dm_yukidama();
        break;
    case R1_DM_SUITORI:
        em_r1_dm_suitori();
        break;
    case R1_DM_HIKIYOSE2:
        em_r1_dm_hikiyose2();
        break;
    case R1_DM_NOKE:
        em_r1_dm_noke();
        break;
    case R1_DM_NOKE_BIG:
        em_r1_dm_noke_big();
        break;
    case R1_DM_NOKE_BIG_YOROKE:
        em_r1_dm_noke_big_yoroke();
        break;
    case R1_DM_DOWN:
        em_r1_dm_down();
        break;
    case R1_DM_DOWN_UTU:
        em_r1_dm_down_utu();
        break;
    case R1_DM_DOWN_AO:
        em_r1_dm_down_ao();
        break;
    case R1_DM_DOWN_UTU_OKI:
        em_r1_dm_down_utu_oki();
        break;
    case R1_DM_DOWN_AO_OKI:
        em_r1_dm_down_ao_oki();
        break;
    case R1_DM_HUTTOBI:
        em_r1_dm_huttobi();
        break;
    case R1_DM_KAITEN_HUTTOBI:
        em_r1_dm_kaiten_huttobi();
        break;
    case R1_DM_HUTTOBI_S:
        em_r1_dm_huttobi_s();
        break;
    case R1_DM_PIYO:
        em_r1_dm_piyo();
        break;
    case R1_DM_TATAKITUKE:
        em_r1_dm_tatakituke();
        break;
    case R1_DM_KABE_DOWN:
        em_r1_dm_kabe_down();
        break;
    case R1_DM_HAJIKI_L:
        em_r1_dm_hajiki_l();
        break;
    case R1_DM_HAJIKI_R:
        em_r1_dm_hajiki_r();
        break;
    case R1_DM_HAJIKARE:
        em_r1_dm_hajikare();
        break;
    case R1_DM_UKI_UTU_START:
        em_r1_dm_uki_utu_start();
        break;
    case R1_DM_UKI_AO_START:
        em_r1_dm_uki_ao_start();
        break;
    case R1_DM_UKI_AO_LOOP:
        em_r1_dm_uki_ao_loop();
        break;
    case R1_DM_UKI_UTU_LOOP:
        em_r1_dm_uki_utu_loop();
        break;
    case R1_DM_UKI_AO_LOOP_KAITEN:
        em_r1_dm_uki_ao_loop_kaiten();
        break;
    case R1_DM_HIZA_TUKI_START:
        em_r1_dm_hiza_tuki_start();
        break;
    case R1_DM_HIZA_TUKI_END:
        em_r1_dm_hiza_tuki_end();
        break;
    case R1_DM_SIRI_MOTI_START:
        em_r1_dm_siri_moti_start();
        break;
    case R1_DM_SIRI_MOTI_END:
        em_r1_dm_siri_moti_end();
        break;
    }
}

int cEmBase::busyouCk(u32 all)
{
    /* the second switch has these two as well */
    if (all) {
        switch (emType) {
        case EM_TYPE_BUSYOU_14:
        case EM_TYPE_BUSYOU_15:
            return 1;
        }
    }
    switch (emType) {
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_14:
    case EM_TYPE_BUSYOU_15:
        return 1;
    }
    return 0;
}

void cEmBase::piyo_stop()
{
    emBaseFlg &= ~EMBASEFLG_PIYO;
    effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_KIND_PIYO, NULL, this, 0);
}

/* Whether the guard stops the hit: only from the front, and not a critical hit or one that cannot be guarded. The guard
   breaks more easily with each guarded hit (guardCnt). A heavy attack (POWER_HEAVY) always breaks that of a common
   soldier, a special attack without it everyone's. In devil mode it never breaks. */
int cEmBase::guard_move()
{
    int isBreak = 0;

    if (!(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL) && !(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_GUARD)) {
        if (emBaseFlg & EMBASEFLG_GUARD) {
            if (!Dest_ck(pos, ang[1], dm.pos, PI / 4.0f))
                return 0;
            piyo_stop();
            guardCnt++;
            guardTime = 0;
            emBaseFlg &= ~EMBASEFLG_GUARD;
            if (dm.atk.powerType == ATK_CK_WORK::POWER_HEAVY) {
                if (busyouCk(1)) {
                    if (dm.emflg & EMFLG_PL)
                        isBreak = PlCtrl.ckPlEquipBit(PL_EQUIP_GUARD_BREAK) == 1;
                    int breakRate = 0;
                    int rate = 16;
                    if (isBreak)
                        breakRate = guardCnt < 3 ? 0 : 255;
                    if (nameId != -1)
                        rate = 6;
                    if ((int)(GameRnd() % 100) < guardCnt * rate + breakRate) {
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKARE, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    } else {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    }
                    if (devilTimer > 0) {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    }
                } else {
                    setRno0123(R0_DAMAGE, R1_DM_HAJIKARE, 0, 0);
                    setDmCnt(GUARD_DM_CNT);
                }
            } else {
                switch (dm.atk.type) {
                case cPl::CPL_ATK_TYPE_RYUHA0:
                case cPl::CPL_ATK_TYPE_RYUHA1:
                case cPl::CPL_ATK_TYPE_RYUHA2:
                case cPl::CPL_ATK_TYPE_RYUHA3:
                case cPl::CPL_ATK_TYPE_RYUHA4:
                case cPl::CPL_ATK_TYPE_RYUHA5:
                case cPl::CPL_ATK_TYPE_RYUHA6:
                case cPl::CPL_ATK_TYPE_RYUHA7:
                case cPl::CPL_ATK_TYPE_RYUHA8:
                case cPl::CPL_ATK_TYPE_RYUHA9:
                    if (devilTimer > 0) {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                        break;
                    }
                    /* fall through */
                case cPl::CPL_ATK_TYPE_SP:
                case cPl::CPL_ATK_TYPE_GUARD_HAJIKI:
                    setRno0123(R0_DAMAGE, R1_DM_HAJIKARE, 0, 0);
                    setDmCnt(GUARD_DM_CNT);
                    if (devilTimer > 0) {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    }
                    break;
                default: {
                    if (dm.emflg & EMFLG_PL)
                        isBreak = PlCtrl.ckPlEquipBit(PL_EQUIP_GUARD_BREAK) == 1;
                    int breakRate = 0;
                    int rate = 16;
                    if (isBreak)
                        breakRate = guardCnt < 3 ? 0 : 255;
                    if (nameId != -1)
                        rate = 6;
                    if ((int)(GameRnd() % 100) < guardCnt * rate + breakRate) {
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKARE, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    } else {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    }
                    if (devilTimer > 0) {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    }
                    break;
                }
                }
            }
            return 1;
        }
    } else {
        emBaseFlg &= ~EMBASEFLG_GUARD;
    }
    return 0;
}

int cEmBase::Guard_ck()
{
    return guard_move();
}

/* Counts down what runs since the last hit (combo, guardCnt), then takes a new hit: guard, damage, stun, voice,
   experience and combo of the player. At the end it chooses the reaction (rno1) by the ATK_KIND and by whether the enemy is
   dead, stands, is in the air or lies on the ground. */
void cEmBase::Dm_ck()
{
    int expRate = 1;

    if (nameId != -1)
        expRate = 3;
    dmSumTime++;
    if (dmSumTime > 40)
        dmSum = 0;
    dmComboTime++;
    if (dmComboTime > 40)
        dmComboNum = 0;
    guardTime++;
    if (guardTime > 40)
        guardCnt = 0;
    if (atkUpTime > 0) {
        emBaseFlg2 |= EMBASEFLG2_DEVIL_EFF;
        emBaseFlg &= ~EMBASEFLG_ATK_UP;
        atkUpTime--;
    }
    if (rno0 != R0_DAMAGE)
        emBaseFlgDm = 0;
    if (emflg & EMFLG_DIE_EVENT) {
        dieTime++;
    } else {
        /* somebody who was knocked away has hit this enemy */
        if ((emBaseFlg & EMBASEFLG_DM_PUSHED) && !(emflg & EMFLG_NO_HIT)) {
            VEC dir;

            dmZmove = 3.0f;
            capVu0SubVectorXYZ(dir, pos, dm.pos);
            dmAngY = atan2f(dir[0], dir[2]);
            if (GameRnd() & 1)
                setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
            else
                setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
            piyo_stop();
            setDmCnt(20);
            emBaseFlg &= ~EMBASEFLG_DM_PUSHED;
            emBaseFlg |= EMBASEFLG_NO_PUSH;
        }
        dieTime = 0;
    }
    if (dieTime > 90) {
        oba.flag |= cOba::OBA_OFF;
        return;
    }
    if (!isDamaged())
        return;
    if (dmCnt == 0) {
        int damage;

        atkUpTime = 0;
        emBaseFlg &= ~EMBASEFLG_ATK_UP;
        emBaseFlg2 &= ~EMBASEFLG2_DEVIL_EFF;
        effect_sys.eff_del(EFF_COM_ATK_UP, cEFF_SYSTEM::EFF_NONE, partsMat(this), this, 0);
        piyo_stop();
        dmComboTime = 0;
        dmComboNum++;
        if (!(emflg & EMFLG_DIE_EVENT)) {
            if (Guard_ck())
                return;
        }
        emBaseFlg &= ~EMBASEFLG_GUARD;
        setDamageParamDmCnt();
        setDamageParamFlyParam();
        setDamageParamBlockTime();
        if (motStopTimer) {
            if (emBaseFlg & EMBASEFLG_GAMAN)
                motStopTimer = 0;
            if (motStopTimer)
                emBaseFlg |= EMBASEFLG_HIT_SE;
        } else {
            motStopTimer = 0;
            emBaseFlg &= ~EMBASEFLG_HIT_SE;
            if ((emBaseFlg & EMBASEFLG_GAMAN) && emType != EM_TYPE_MACHINE) {
                motStopTimer = 10;
                emBaseFlg |= EMBASEFLG_HIT_SE;
            }
        }
        setDamageParamZmove();
        setDamageParamAngY();
        dmKind = dm.atk.kind;
        if (dmKind == ATK_CK_WORK::ATK_KIND_SIBIRE) {
            if (emBaseFlgDm & DMFLG_PIYO)
                return;
            if (emBaseFlg & EMBASEFLG_PIYO)
                return;
        }
        /* only these attacks hit an enemy that lies on the ground */
        if (emBaseFlgDm & DMFLG_LIE) {
            switch (dmKind) {
            case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
            case ATK_CK_WORK::ATK_KIND_FLY:
            case ATK_CK_WORK::ATK_KIND_KUSI:
            case ATK_CK_WORK::ATK_KIND_PUSH:
                break;
            default:
                return;
            }
        }
        f32 devilDefence = 0.0f;
        if (devilTimer > 0) {
            devilDefence = 5000.0f;
            if (dm.atk.type == cPl::CPL_ATK_TYPE_SP)
                devilDefence = 500.0f;
        }
        damage = dmCalc((u32)(defence + devilDefence));
        if (kyoukou)
            damage *= 4;
        if (dm.emflg & EMFLG_PL) {
            Pl_Item_Kouka(damage);
            if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK) {
                if (damage > 0)
                    lifeDownSet(40);
            } else {
                lifeDownSet(damage);
            }
            groupSetPlOkkake();
        } else if (emflg & EMFLG_FRIEND) {
            if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK)
                lifeDownSet(40);
            else
                lifeDownSet(damage);
        } else if (hp > initHp / 2) { /* anyone but the player does a tenth of the damage to an enemy, and only down to half of its health */
            if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK)
                lifeDownSet(40);
            else
                lifeDownSet(damage / 10);
        }
        if (dmKind == ATK_CK_WORK::ATK_KIND_MEGUMI) {
            if (nameId == -1 && emType != EM_TYPE_MACHINE)
                lifeDownSet(HP_ALL);
            else
                dmKind = ATK_CK_WORK::ATK_KIND_NOKE;
        }
        if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_KILL)
            lifeDownSet(HP_ALL);
        if (dm.atk.basaraUpTime) {
            basaraUpTime = dm.atk.basaraUpTime;
            if (emBaseFlgDm)
                basaraUpTime = (s16)(dm.atk.basaraUpTime * 1.2f);
        }
        if (dm.atk.type == ATK_CK_WORK::ATK_TYPE_L2)
            basaraUpKeizokuTime = 0;
        dmSumTime = 0;
        dmSum += damage;
        if (!(emflg & EMFLG_DIE_EVENT)) {
            switch (dmKind) {
            case ATK_CK_WORK::ATK_KIND_WEAK:
            case ATK_CK_WORK::ATK_KIND_NOKE:
                if (basaraUpTime > 0 && (GameRnd() & 4)) {
                    if (GameRnd() & 1)
                        dmKind = ATK_CK_WORK::ATK_KIND_HIZA_TUKI;
                    if (GameRnd() & 1)
                        dmKind = ATK_CK_WORK::ATK_KIND_SIRI_MOTI;
                }
                break;
            }
            if (dm.emflg & EMFLG_PL) {
                int num = 4;
                int rate = 3;
                if (PlCtrl.ckPlEquipBit(PL_EQUIP_PIYO) == 1) {
                    num = 3;
                    rate = 4;
                }
                /* four hits in a row that take more than a third of its health stun it; with the item, three and a quarter */
                if (dmComboNum >= num && initHp / rate < dmSum) {
                    dm.atk.flag |= ATK_CK_WORK::ATK_FLAG_PIYO;
                    dmComboNum = 0;
                    dmSum = 0;
                }
            }
            if (emBaseFlg & EMBASEFLG_GAMAN)
                dm.atk.flag &= ~ATK_CK_WORK::ATK_FLAG_PIYO;
            if (emflg & EMFLG_NO_PIYO)
                dm.atk.flag &= ~ATK_CK_WORK::ATK_FLAG_PIYO;
            if ((emBaseFlgDm & DMFLG_NO_STAND) || (emBaseFlg2 & EMBASEFLG2_JUMP))
                dm.atk.flag &= ~ATK_CK_WORK::ATK_FLAG_PIYO;
            if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_PIYO)
                dm.atk.flag &= ~ATK_CK_WORK::ATK_FLAG_PIYO;
            if ((dm.atk.flag & ATK_CK_WORK::ATK_FLAG_PIYO) && !(emBaseFlg & EMBASEFLG_PIYO)) {
                switch (dmKind) {
                case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
                case ATK_CK_WORK::ATK_KIND_FLY:
                case ATK_CK_WORK::ATK_KIND_HIKIYOSE:
                case ATK_CK_WORK::ATK_KIND_MEGUMI:
                case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
                case ATK_CK_WORK::ATK_KIND_YUKIDAMA:
                case ATK_CK_WORK::ATK_KIND_KUSI:
                case ATK_CK_WORK::ATK_KIND_SUITORI:
                case ATK_CK_WORK::ATK_KIND_PUSH:
                case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
                case ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP:
                    dm.atk.flag &= ~ATK_CK_WORK::ATK_FLAG_PIYO;
                    emBaseFlg &= ~EMBASEFLG_PIYO;
                    break;
                default:
                    emBaseFlg |= EMBASEFLG_PIYO;
                    dmKind = ATK_CK_WORK::ATK_KIND_NOKE;
                    break;
                }
            } else {
                emBaseFlg &= ~EMBASEFLG_PIYO;
            }
            int voiceRate = 5;
            if (nameId != -1)
                voiceRate = 2;
            if (GameRnd() % voiceRate == 0 && !(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK)) {
                if (dmKind == ATK_CK_WORK::ATK_KIND_HUTTOBI || dmKind == ATK_CK_WORK::ATK_KIND_HUTTOBI_2) {
                    if (voiceNo == VOICE_NO_COMMON)
                        SndSE.seReq3D(voiceBank(), (GameRnd() & 1) + VOICE_NAME_DM_HUTTOBI, pos, 0, 0, 0, 0);
                    else
                        SndSE.seReq3D(voiceBank(), voiceNo + VOICE_DM_HUTTOBI, pos, 0, 0, 0, 0);
                } else if (dmKind == ATK_CK_WORK::ATK_KIND_WEAK || dmKind == ATK_CK_WORK::ATK_KIND_RENDA) {
                    if (voiceNo == VOICE_NO_COMMON)
                        SndSE.seReq3D(voiceBank(), GameRnd() % 6 + VOICE_NAME_DM_WEAK, pos, 0, 0, 0, 0);
                    else
                        SndSE.seReq3D(voiceBank(), voiceNo + GameRnd() % 3, pos, 0, 0, 0, 0);
                } else {
                    if (voiceNo == VOICE_NO_COMMON)
                        SndSE.seReq3D(voiceBank(), (GameRnd() & 3) + VOICE_NAME_DM, pos, 0, 0, 0, 0);
                    else
                        SndSE.seReq3D(voiceBank(), voiceNo + VOICE_DM + (GameRnd() & 1), pos, 0, 0, 0, 0);
                }
            }
        } else if (dieTime == 0) {
            if (nameId != -1) {
                SndSE.seReq3D(voiceBank(), GameRnd() % 5 + VOICE_NAME_DIE, pos, 0, 0, 0, 0);
            } else {
                u32 rand = GameRnd();
                int voiceOn;

                if (getEmType() == EM_TYPE_IWA || getEmType() == EM_TYPE_HAMMER || getEmType() == EM_TYPE_TOSSHIN
                    || getEmType() == EM_TYPE_FIRE)
                    voiceOn = 1;
                else
                    voiceOn = rand % 5 == 0;
                if (voiceOn == 1) {
                    u32 no = voiceNo + VOICE_DIE;
                    if (getEmType() == EM_TYPE_IWA || getEmType() == EM_TYPE_HAMMER) {
                        no = rand & 1 ? no : voiceNo + VOICE_DIE_BIG;
                    }
                    SndSE.seReq3D(voiceBank(), no, pos, 0, 0, 0, 0);
                }
            }
            if (dm.emflg & EMFLG_PL) {
                PlCtrl.pPl->addEmDieCounter++;
                int exp = PlCtrl.getExpEnemy(emExt->exp * expRate);
                if (EmCtrl.comboItemOn == 0) {
                    if (PlCtrl.pPl->emDieCounter < cPl::COMBO_MAX
                        && (PlCtrl.pPl->emDieCounter + PlCtrl.pPl->addEmDieCounter) % 100 == 0) {
                        EmCtrl.comboItemOn = 1;
                        emflg |= EMFLG_DROP_ITEM;
                    }
                }
                EmCtrl.setExpItem(this, exp);
            }
        }
        if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK) {
            if (emflg & EMFLG_DIE_EVENT)
                hit_se_call();
        } else {
            hit_se_call();
        }
        hit_mark_eff_call();
        zokusei_mark_eff_call();
        if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_WEAK) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                setDmCnt(0);
                return;
            }
            setDmCnt(40);
        }
        if (dieTime > 0)
            damage = 0;
        dmRepeat = 0;
        if (!(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_NO_COMBO)) {
            /* the combo counter: num for the hit, and add more for one that repeats itself */
            int add = 0;
            int num = 1;
            switch (dm.atk.type) {
            case cPl::CPL_ATK_TYPE_RYUHA0:
            case cPl::CPL_ATK_TYPE_RYUHA1:
            case cPl::CPL_ATK_TYPE_RYUHA2:
            case cPl::CPL_ATK_TYPE_RYUHA3:
            case cPl::CPL_ATK_TYPE_RYUHA4:
            case cPl::CPL_ATK_TYPE_RYUHA5:
            case cPl::CPL_ATK_TYPE_RYUHA6:
            case cPl::CPL_ATK_TYPE_RYUHA7:
            case cPl::CPL_ATK_TYPE_RYUHA8:
            case cPl::CPL_ATK_TYPE_RYUHA9:
                add = 1;
                break;
            case cPl::CPL_ATK_TYPE_GUARD_HAJIKI:
                num = 4;
                break;
            }
            if (dm.emflg & EMFLG_PL) {
                cPl *pl = PlCtrl.pPl;
                /* A hit that repeats itself (dmRepeat) adds one more to the combo counter: with the fourth of the six weapons
                   of every character, and with the sixth weapon of these five */
                if (pl->wepKind == 3)
                    add++;
                if (pl->wepKind == 5) {
                    switch (pl->getId()) {
                    case LORD_KENSHIN:
                    case LORD_RANMARU:
                    case LORD_ITSUKI:
                    case LORD_XAVIER:
                    case LORD_TADAKATSU:
                        add++;
                        break;
                    }
                }
            }
            if (dm.atk.type != ATK_CK_WORK::ATK_TYPE_L2 && basaraUpTime > 0) {
                if (dm.emflg & EMFLG_PL)
                    dmRepeat = 1;
                num = 2;
            }
            if (basaraUpKeizokuTime >= 90)
                num = 4;
            if (basaraUpKeizokuTime >= 180)
                num = 8;
            conboCountSet(damage, dmRepeat == 1 ? num + add : num);
        }
        if (tobiNo != -1 && !(emBaseFlg & EMBASEFLG_GAMAN)) {
            TobiCtrl.Tobi_Cancel(tobiNo);
            tobiNo = -1;
        }
        if (!(GameRnd() & 7) && dm.atk.type == cPl::CPL_ATK_TYPE_L && !(emBaseFlg & EMBASEFLG_ATTR_EFF)) {
            f32 (*mat)[4] = getPartsPtr(PARTS_BODY)->getWMat2();
            if (!(emflg & EMFLG_DIE_EVENT))
                effect_sys.emi_set(EFF_DM_SPLINTER, mat[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        if (PlCtrl.pPl->paramSkillFlg & PARAM_SKILL_HUTTOBI) {
            if (GameRnd() & 1)
                setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
            else
                setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
            setDmCnt(20);
            return;
        }
        if (emBaseFlg & EMBASEFLG_GAMAN) {
            if (emType == EM_TYPE_MACHINE)
                return;
            if (emflg & EMFLG_DIE_EVENT) {
                setRno0123(R0_DAMAGE, R1_DM_DOWN, 0, 0);
                return;
            }
            /* withstands the hit: only its body swings */
            gamanPartsNo = 0;
            gamanAng = PI / 180.0f * 25.0f;
            return;
        }
        if (emType == EM_TYPE_TOSSHIN) {
            emBaseFlg &= ~EMBASEFLG_PIYO;
            dm.atk.flag &= ~ATK_CK_WORK::ATK_FLAG_PIYO;
            dmKind = ATK_CK_WORK::ATK_KIND_WEAK;
        }
        switch (emType) {
        case EM_TYPE_IWA:
        case EM_TYPE_HAMMER:
        case EM_TYPE_TOSSHIN:
        case EM_TYPE_FIRE:
        case EM_TYPE_MACHINE:
        case EM_TYPE_OBJECT:
        case EM_TYPE_KIBA:
            dmKind = ATK_CK_WORK::ATK_KIND_WEAK;
            dmFlySpeedY = -3.0f;
            dmFlyAddY = 0.0f;
            dmFlySpeedY2 = 0.8f;
            dmFlyAddY2 = 0.05f;
            break;
        }
        if (emBaseFlg & EMBASEFLG_SUITORI)
            dmKind = ATK_CK_WORK::ATK_KIND_SUITORI;
        if (emBaseFlg & EMBASEFLG_YUKIDAMA)
            dmKind = ATK_CK_WORK::ATK_KIND_YUKIDAMA;
        /* no health left */
        if (emflg & EMFLG_DIE_EVENT) {
            if ((emBaseFlgDm & DMFLG_NO_STAND) || (emBaseFlg2 & EMBASEFLG2_JUMP)) {
                if (dmKind == ATK_CK_WORK::ATK_KIND_MEGUMI)
                    ComboRewardCtrl.create_Roulette(pos);
                speedY = dmFlySpeedY2;
                gravity = dmFlyAddY2;
                switch (dmKind) {
                case ATK_CK_WORK::ATK_KIND_WEAK:
                case ATK_CK_WORK::ATK_KIND_DOWN:
                case ATK_CK_WORK::ATK_KIND_RENDA:
                case ATK_CK_WORK::ATK_KIND_SIBIRE:
                case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
                case ATK_CK_WORK::ATK_KIND_HIKIYOSE2:
                    if (emBaseFlgDm & DMFLG_AIR_UTU)
                        setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_SUITORI:
                    if (emBaseFlg & EMBASEFLG_SUITORI) {
                        setRno0123(R0_DAMAGE, R1_DM_SUITORI, 0, 0);
                    } else {
                        if (emBaseFlgDm & DMFLG_AIR_UTU)
                            setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                        else
                            setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                    }
                    break;
                case ATK_CK_WORK::ATK_KIND_NOKE:
                case ATK_CK_WORK::ATK_KIND_MEGUMI:
                    setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_HUTTOBI:
                case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
                case ATK_CK_WORK::ATK_KIND_HIKIYOSE:
                    if (GameRnd() & 1)
                        setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
                case ATK_CK_WORK::ATK_KIND_FLY:
                case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
                    if (emBaseFlgDm & DMFLG_AIR_UTU)
                        setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_FLY_FAR:
                    setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_HIZA_TUKI_FAR:
                    dmZmove = 5.0f;
                    /* fall through */
                case ATK_CK_WORK::ATK_KIND_HIZA_TUKI:
                    if (GameRnd() & 1)
                        setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_SIRI_MOTI:
                    if (GameRnd() & 1)
                        setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP:
                    if (GameRnd() & 1)
                        setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_YUKIDAMA:
                    if (emBaseFlg & EMBASEFLG_YUKIDAMA) {
                        setRno0123(R0_DAMAGE, R1_DM_YUKIDAMA, 0, 0);
                    } else {
                        if (GameRnd() & 1)
                            setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                        else
                            setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                    }
                    break;
                default:
                    setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    break;
                }
            } else {
                speedY = dmFlySpeedY;
                gravity = dmFlyAddY;
                if (dmKind == ATK_CK_WORK::ATK_KIND_MEGUMI)
                    ComboRewardCtrl.create_Roulette(pos);
                switch (dmKind) {
                case ATK_CK_WORK::ATK_KIND_MEGUMI:
                    setRno0123(R0_DAMAGE, R1_DM_MEGUMI, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_WEAK:
                case ATK_CK_WORK::ATK_KIND_NOKE:
                case ATK_CK_WORK::ATK_KIND_DOWN:
                case ATK_CK_WORK::ATK_KIND_HAJIKI:
                case ATK_CK_WORK::ATK_KIND_RENDA:
                case ATK_CK_WORK::ATK_KIND_HIKIYOSE:
                case ATK_CK_WORK::ATK_KIND_HIZA_TUKI:
                case ATK_CK_WORK::ATK_KIND_SIRI_MOTI:
                case ATK_CK_WORK::ATK_KIND_SIBIRE:
                case ATK_CK_WORK::ATK_KIND_KUSI:
                case ATK_CK_WORK::ATK_KIND_PUSH:
                case ATK_CK_WORK::ATK_KIND_HIKIYOSE2:
                case ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP:
                case ATK_CK_WORK::ATK_KIND_HIZA_TUKI_FAR:
                    setRno0123(R0_DAMAGE, R1_DM_DOWN, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_SUITORI:
                    if (emBaseFlg & EMBASEFLG_SUITORI) {
                        setRno0123(R0_DAMAGE, R1_DM_SUITORI, 0, 0);
                    } else {
                        setRno0123(R0_DAMAGE, R1_DM_DOWN, 0, 0);
                    }
                    break;
                case ATK_CK_WORK::ATK_KIND_YUKIDAMA:
                    if (emBaseFlg & EMBASEFLG_YUKIDAMA) {
                        setRno0123(R0_DAMAGE, R1_DM_YUKIDAMA, 0, 0);
                    } else {
                        setRno0123(R0_DAMAGE, R1_DM_DOWN, 0, 0);
                    }
                    break;
                case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
                case ATK_CK_WORK::ATK_KIND_FLY:
                case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_START, 0, 0);
                    break;
                case ATK_CK_WORK::ATK_KIND_HUTTOBI:
                case ATK_CK_WORK::ATK_KIND_FLY_FAR:
                case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
                case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
                    if (GameRnd() & 1)
                        setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                    break;
                default:
                    setRno0123(R0_DAMAGE, R1_DM_DOWN, 0, 0);
                    break;
                }
            }
        } else if (!(emBaseFlgDm & DMFLG_NO_STAND) && !(emBaseFlg2 & EMBASEFLG2_JUMP)) {
            /* standing, kneeling or sitting */
            if (nameId == -1 && dmKind != ATK_CK_WORK::ATK_KIND_SUITORI)
                ang[1] = Adjust_theta(ang[1] + GameRand_set_sp1_1() * (PI / 180.0f * 20.0f));
            speedY = dmFlySpeedY;
            gravity = dmFlyAddY;
            if (dmKind == ATK_CK_WORK::ATK_KIND_MEGUMI)
                ComboRewardCtrl.create_Roulette(pos);
            switch (dmKind) {
            case ATK_CK_WORK::ATK_KIND_SUITORI:
                if (emBaseFlg & EMBASEFLG_SUITORI) {
                    setRno0123(R0_DAMAGE, R1_DM_SUITORI, 0, 0);
                } else {
                    setRno0123(R0_DAMAGE, R1_DM_SIRI_MOTI_START, 0, 0);
                }
                break;
            case ATK_CK_WORK::ATK_KIND_HIKIYOSE2:
                ang[1] = Muki_plus_y(pos, dm.pos, 0.0f, PI);
                setRno0123(R0_DAMAGE, R1_DM_HIKIYOSE2, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_KUSI:
                if (emBaseFlgDm & DMFLG_KUSI) {
                    speedY = 1.3f;
                    gravity = 0.05f;
                    dmZmove = 4.0f;
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_START, 0, 0);
                } else {
                    setRno0123(R0_DAMAGE, R1_DM_KUSI, 0, 0);
                }
                break;
            case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
                ang[1] = Adjust_theta(ang[1] + GameRand_set_sp1_1() * (PI / 180.0f * 20.0f));
                /* fall through */
            case ATK_CK_WORK::ATK_KIND_WEAK:
            case ATK_CK_WORK::ATK_KIND_NOKE:
            case ATK_CK_WORK::ATK_KIND_RENDA:
            case ATK_CK_WORK::ATK_KIND_SIBIRE:
            case ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP:
                if (Dest_ck(pos, ang[1], dm.pos, PI / 180.0f * 120.0f)) {
                    if (dm.atk.powerType == ATK_CK_WORK::POWER_HEAVY) {
                        if (GameRnd() & 1)
                            setRno0123(R0_DAMAGE, R1_DM_NOKE_BIG, 0, 0);
                        else
                            setRno0123(R0_DAMAGE, R1_DM_NOKE_BIG_YOROKE, 0, 0);
                    } else {
                        setRno0123(R0_DAMAGE, R1_DM_NOKE, 0, 0);
                    }
                    if (dmKind == ATK_CK_WORK::ATK_KIND_RENDA)
                        setDmCnt(5);
                } else {
                    if (dmComboNum < 3) {
                        setRno0123(R0_DAMAGE, R1_DM_BACK, 0, 0);
                    } else {
                        ang[1] = Muki_plus_y(pos, dm.pos, 0.0f, PI);
                        setRno0123(R0_DAMAGE, R1_DM_NOKE, 0, 0);
                    }
                    if (dmKind == ATK_CK_WORK::ATK_KIND_RENDA)
                        setDmCnt(5);
                    else if (dmKind == ATK_CK_WORK::ATK_KIND_PUSH_FAR)
                        setDmCnt(3);
                }
                if (emBaseFlgDm & DMFLG_KUSI) {
                    speedY = 1.3f;
                    gravity = 0.05f;
                    dmZmove = 4.0f;
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_START, 0, 0);
                }
                break;
            case ATK_CK_WORK::ATK_KIND_HIKIYOSE:
                ang[1] = Muki_plus_y(pos, dm.pos, 0.0f, PI);
                setRno0123(R0_DAMAGE, R1_DM_HIKIYOSE, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_HUTTOBI:
            case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
                if (GameRnd() & 1)
                    setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_DOWN:
                setRno0123(R0_DAMAGE, R1_DM_DOWN, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
                setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_START, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
                if (GameRnd() & 1)
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_START, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_START, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY:
                if (GameRnd() & 1)
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_START, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_START, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_HAJIKI:
                setRno0123(R0_DAMAGE, R1_DM_SIRI_MOTI_START, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY_FAR:
                setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_HIZA_TUKI_FAR:
                dmZmove = 5.0f;
                /* fall through */
            case ATK_CK_WORK::ATK_KIND_HIZA_TUKI:
                setRno0123(R0_DAMAGE, R1_DM_HIZA_TUKI_START, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_SIRI_MOTI:
                setRno0123(R0_DAMAGE, R1_DM_SIRI_MOTI_START, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_YUKIDAMA:
                if (emBaseFlg & EMBASEFLG_YUKIDAMA) {
                    setRno0123(R0_DAMAGE, R1_DM_YUKIDAMA, 0, 0);
                } else {
                    if (GameRnd() & 1)
                        setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                }
                break;
            case ATK_CK_WORK::ATK_KIND_MEGUMI:
                setRno0123(R0_DAMAGE, R1_DM_MEGUMI, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_PUSH:
                {
                    VEC move;
                    MTX mat;
                    dmMove[0] = 0.0f;
                    dmMove[1] = 0.0f;
                    dmMove[2] = 0.2f;
                    dmMove[3] = 1.0f;
                    sceVu0UnitMatrix(mat);
                    sceVu0RotMatrixY(mat, mat, dmAngY);
                    capVu0ApplyMatrixXYZ(move, mat, dmMove);
                    capVu0AddVectorXYZ(pos, pos, move);
                    if (emBaseFlgDm & (DMFLG_KNEEL | DMFLG_KNEEL_WAIT))
                        setRno0123(R0_DAMAGE, R1_DM_HIZA_TUKI_START, 0, 0);
                    else if (emBaseFlgDm & (DMFLG_SIT | DMFLG_SIT_WAIT))
                        setRno0123(R0_DAMAGE, R1_DM_SIRI_MOTI_START, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_NOKE, 0, 0);
                }
                break;
            default:
                setRno0123(R0_DAMAGE, R1_DM_NOKE, 0, 0);
                break;
            }
        } else if ((emBaseFlgDm & DMFLG_AIR) || (emBaseFlg2 & EMBASEFLG2_JUMP)) {
            /* in the air */
            if (dmKind == ATK_CK_WORK::ATK_KIND_MEGUMI)
                ComboRewardCtrl.create_Roulette(pos);
            speedY = dmFlySpeedY2;
            gravity = dmFlyAddY2;
            switch (dmKind) {
            case ATK_CK_WORK::ATK_KIND_SUITORI:
                if (emBaseFlg & EMBASEFLG_SUITORI) {
                    setRno0123(R0_DAMAGE, R1_DM_SUITORI, 0, 0);
                } else {
                    if (emBaseFlgDm & DMFLG_AIR_UTU)
                        setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                }
                break;
            case ATK_CK_WORK::ATK_KIND_WEAK:
            case ATK_CK_WORK::ATK_KIND_DOWN:
            case ATK_CK_WORK::ATK_KIND_RENDA:
            case ATK_CK_WORK::ATK_KIND_HIKIYOSE:
            case ATK_CK_WORK::ATK_KIND_SIBIRE:
            case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
            case ATK_CK_WORK::ATK_KIND_KUSI:
            case ATK_CK_WORK::ATK_KIND_HIKIYOSE2:
                if (emBaseFlgDm & DMFLG_AIR_UTU)
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_NOKE:
            case ATK_CK_WORK::ATK_KIND_MEGUMI:
                setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_HUTTOBI:
            case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
                if (GameRnd() & 1)
                    setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
                if (emBaseFlgDm & DMFLG_AIR_UTU)
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY:
                if (emBaseFlgDm & DMFLG_AIR_UTU)
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
                if (emBaseFlgDm & DMFLG_AIR_UTU)
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY_FAR:
                setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_START, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_HIZA_TUKI_FAR:
                dmZmove = 5.0f;
                /* fall through */
            case ATK_CK_WORK::ATK_KIND_HIZA_TUKI:
                if (emBaseFlgDm & DMFLG_AIR_UTU)
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_SIRI_MOTI:
            case ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP:
                if (emBaseFlgDm & DMFLG_AIR_UTU)
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_YUKIDAMA:
                if (emBaseFlg & EMBASEFLG_YUKIDAMA) {
                    setRno0123(R0_DAMAGE, R1_DM_YUKIDAMA, 0, 0);
                } else {
                    if (GameRnd() & 1)
                        setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                }
                break;
            default:
                setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                break;
            }
        } else if (emBaseFlgDm & DMFLG_DOWN) {
            /* just hit the ground */
            if (dmKind == ATK_CK_WORK::ATK_KIND_MEGUMI)
                ComboRewardCtrl.create_Roulette(pos);
            speedY = dmFlySpeedY;
            gravity = dmFlyAddY;
            switch (dmKind) {
            case ATK_CK_WORK::ATK_KIND_SUITORI:
                if (emBaseFlg & EMBASEFLG_SUITORI) {
                    setRno0123(R0_DAMAGE, R1_DM_SUITORI, 0, 0);
                } else {
                    if (emBaseFlgDm & DMFLG_DOWN_UTU)
                        setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                }
                break;
            case ATK_CK_WORK::ATK_KIND_HIZA_TUKI_FAR:
                dmZmove = 8.0f;
                /* fall through */
            case ATK_CK_WORK::ATK_KIND_WEAK:
            case ATK_CK_WORK::ATK_KIND_HAJIKI:
            case ATK_CK_WORK::ATK_KIND_RENDA:
            case ATK_CK_WORK::ATK_KIND_HIZA_TUKI:
            case ATK_CK_WORK::ATK_KIND_SIRI_MOTI:
            case ATK_CK_WORK::ATK_KIND_SIBIRE:
            case ATK_CK_WORK::ATK_KIND_PUSH_FAR:
            case ATK_CK_WORK::ATK_KIND_KUSI:
            case ATK_CK_WORK::ATK_KIND_HIKIYOSE2:
                if (emBaseFlgDm & DMFLG_DOWN_UTU)
                    setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_LOOP, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
                setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_START, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
            case ATK_CK_WORK::ATK_KIND_FLY:
                setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP_KAITEN, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_NOKE:
            case ATK_CK_WORK::ATK_KIND_HUTTOBI:
            case ATK_CK_WORK::ATK_KIND_DOWN:
            case ATK_CK_WORK::ATK_KIND_FLY_FAR:
            case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
            case ATK_CK_WORK::ATK_KIND_HIKIYOSE:
            case ATK_CK_WORK::ATK_KIND_MEGUMI:
            case ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP:
                if (GameRnd() & 1)
                    setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                else
                    setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_YUKIDAMA:
                if (emBaseFlg & EMBASEFLG_YUKIDAMA) {
                    setRno0123(R0_DAMAGE, R1_DM_YUKIDAMA, 0, 0);
                } else {
                    if (GameRnd() & 1)
                        setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI, 0, 0);
                }
                break;
            default:
                setRno0123(R0_DAMAGE, R1_DM_HUTTOBI, 0, 0);
                break;
            }
        } else if (emBaseFlgDm & DMFLG_LIE) {
            /* lying on the ground */
            speedY = dmFlySpeedY;
            gravity = dmFlyAddY;
            switch (dmKind) {
            case ATK_CK_WORK::ATK_KIND_FLY_HIGH_2:
                setRno0123(R0_DAMAGE, R1_DM_UKI_UTU_START, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
            case ATK_CK_WORK::ATK_KIND_FLY:
                setRno0123(R0_DAMAGE, R1_DM_UKI_AO_LOOP_KAITEN, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_KUSI:
                setRno0123(R0_DAMAGE, R1_DM_KUSI, 0, 0);
                break;
            case ATK_CK_WORK::ATK_KIND_PUSH:
                {
                    MTX mat;
                    VEC move;
                    dmMove[0] = 0.0f;
                    dmMove[1] = 0.0f;
                    dmMove[2] = 0.2f;
                    dmMove[3] = 1.0f;
                    sceVu0UnitMatrix(mat);
                    sceVu0RotMatrixY(mat, mat, dmAngY);
                    capVu0ApplyMatrixXYZ(move, mat, dmMove);
                    capVu0AddVectorXYZ(pos, pos, move);
                    if (emBaseFlgDm & DMFLG_LIE_UTU)
                        setRno0123(R0_DAMAGE, R1_DM_HIZA_TUKI_END, 0, 0);
                    else if (emBaseFlgDm & DMFLG_LIE_AO)
                        setRno0123(R0_DAMAGE, R1_DM_SIRI_MOTI_END, 0, 0);
                    else
                        setRno0123(R0_DAMAGE, R1_DM_NOKE, 0, 0);
                }
                break;
            }
        }
    }
    if (rno1 != R1_DM_YUKIDAMA && onMatObj && (emBaseFlg & EMBASEFLG_YUKIDAMA))
        setRno0123(R0_DAMAGE, R1_DM_YUKIDAMA, 0, 0);
}

void cEmBase::Pl_Item_Kouka(int &damage)
{
    switch (emType) {
    case EM_TYPE_SWORD:
    case EM_TYPE_SPEAR:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_9:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_SOLDIER))
            damage = (int)(damage * 1.25f);
        break;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
    case EM_TYPE_TEPPOU:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_YUMI))
            damage = (int)(damage * 1.5f);
        break;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_SHINOBI))
            damage = (int)(damage * 1.5f);
        break;
    case EM_TYPE_HAMMER:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_HAMMER))
            damage = (int)(damage * 2.0f);
        break;
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_TOSSHIN))
            damage = (int)(damage * 2.0f);
        break;
    case EM_TYPE_BOMB:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_BOMB))
            damage = (int)(damage * 1.5f);
        break;
    case EM_TYPE_MACHINE:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_MACHINE))
            damage = (int)(damage * 3.0f);
        break;
    case EM_TYPE_OBJECT:
    case EM_TYPE_KIBA:
        break;
    }
    if (nameId != -1 && PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_NAME) == 1)
        damage = (int)(damage * 1.1f);
}

/* How many bodies it touches. */
static inline u32 obaHitNum(cOba *oba)
{
    return oba->hitNum;
}

void cEmBase::em_oba_hit_ck()
{
    emBaseFlg &= ~EMBASEFLG_OBA_HIT;
    if (emBaseFlg & EMBASEFLG_CLIP)
        return;
    if (!(emBaseFlg2 & EMBASEFLG2_NO_OBA) && oba.Oba_ck_hit(0))
        emBaseFlg |= EMBASEFLG_OBA_HIT;
    if (!(emBaseFlg & EMBASEFLG_GAMAN) && (emBaseFlgDm & (DMFLG_800000 | DMFLG_HUTTOBI)) && !(emBaseFlg & EMBASEFLG_NO_PUSH)) {
        for (u8 i = 0; i < obaHitNum(&oba); i++) {
            cEmBase *em = (cEmBase *)oba.hitEm[i];
            if (((em->emBaseFlgDm & DMFLG_LOW) || em->emBaseFlgDm == 0) && !(em->emBaseFlg & EMBASEFLG_FIXED)
                && !busyouCk(1) && !(em->emBaseFlg2 & EMBASEFLG2_NO_PUSHED) && !(em->emBaseFlg & EMBASEFLG_GAMAN)) {
                em->emBaseFlg |= EMBASEFLG_DM_PUSHED;
                memset(&em->dm.atk, 0, sizeof(em->dm.atk));
                em->dm.emflg = 0;
                copyVec(em->dm.pos, dm.pos);
                em->dm.ang = dm.ang;
                em->dm.effAng = 0.0f;
                break;
            }
        }
    }
}

/* Stops at walls: tests the way since the last frame and a little ahead, normally only every scrSetTimeMax frames. At a
   wall it goes back to oldPos; after 30 such tests in a row it turns round if it is walking. */
void cEmBase::em_hit_ck()
{
    u32 flgOld = emBaseFlg;

    emBaseFlg &= ~EMBASEFLG_WALL_HIT;
    if (wallTurnWait > 0)
        wallTurnWait--;
    if (scrSetTime < 0) {
        scrSetTime++;
    } else {
        scrSetTime--;
        if (scrSetTime > 0 && !(flgOld & EMBASEFLG_WALL_HIT))
            return;
    }
    if (scrSetTime == 0)
        scrSetTime = scrSetTimeMax - 1;
    emBaseFlg |= EMBASEFLG_OLD_POS;
    u32 kind = ATARI_WALL_PL;
    if (wallKind == 0)
        kind = ATARI_WALL;
    VEC start;
    VEC end;
    VEC ofs;
    VEC dir;
    VEC move;
    copyVec(start, oldPos);
    sceVu0SubVector(move, pos, oldPos);
    ofs[1] = 0.0f;
    f32 height = 10.0f;
    capVu0NormalizeW(dir, move);
    capVu0ScaleVector(ofs, dir, 15.0f);
    capVu0AddVectorXYZ(end, pos, ofs);
    capVu0SubVectorXYZ(start, start, dir);
    start[1] = oldPos[1] + height;
    end[1] = pos[1] + height;
    if (end[1] < start[1])
        end[1] = start[1];
    if (cAD.HitCheckPointerSaveBool(start, end, kind, 0, &hitPoly[1])) {
        if (wallTurnWait == 0 && wallHitTime > 30) {
            switch (emType) {
            case EM_TYPE_KIBA:
                if (rno1 == R1_MOVE2) {
                    ang[1] = Adjust_theta(ang[1] + PI);
                    wallTurnWait = 180;
                }
                break;
            default:
                if (rno1 == R1_MOVE) {
                    ang[1] = Adjust_theta(ang[1] + PI);
                    wallTurnWait = 180;
                }
                break;
            }
        }
        emBaseFlg |= EMBASEFLG_WALL_HIT;
        if (wallHitTime < 30000)
            wallHitTime++;
        copyVec(pos, oldPos);
    } else {
        wallHitTime = 0;
    }
}

int cEmBase::set_moveXZ_jumping(f32 *from, f32 *to)
{
    if (capVu0LengthABnotY(from, to) > 55.0f)
        return 0;
    if (to[1] - from[1] > 25.0f)
        return 0;
    capVu0SubVectorXYZ(jumpMove, to, from);
    sceVu0ScaleVectorXYZ(jumpMove, jumpMove, 0.3f * 0.1f);
    return 1;
}

void cEmBase::set_moveXZ_jumping_Direct(f32 *out, f32 *move)
{
    sceVu0ScaleVectorXYZ(out, move, 0.3f * 0.1f);
}

void cEmBase::moveXZ_jumping()
{
    capVu0AddVectorXYZ(pos, pos, jumpMove);
}

void cEmBase::moveY_jumpU()
{
    pos[1] += speedY;
    speedY -= gravity;
    if (moveY_jumpU_sub())
        jumpDown = 1;
}

int cEmBase::moveY_jumpU_sub()
{
    VEC start;
    VEC end;
    VEC hitPos;
    u32 hit;

    copyVec(start, oldPos);
    copyVec(end, oldPos);
    start[1] = oldPos[1];
    end[1] += 2.0f;
    u32 *poly = cAD.HitCheck(hit, start, end, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        if (hitPos[1] <= pos[1] + 2.0f)
            pos[1] = hitPos[1] - 2.0f;
    }
    if (speedY <= 0.0f)
        return 1;
    return 0;
}

void cEmBase::moveY_jumpD()
{
    pos[1] += speedY;
    speedY -= gravity;
    if (moveY_jumpD_sub()) {
        if (rno1 != R1_JUMP_ATK_DOWN)
            setRno01(R0_MOVE, R1_JUMP_GROUND);
        else
            setRno01(R0_MOVE, R1_JUMP_ATK_GROUND);
    }
}

int cEmBase::moveY_jumpD_sub()
{
    VEC start;
    VEC end;
    VEC hitPos;
    u32 hit;

    start = pos;
    end = pos;
    start[1] = oldPos[1] + 5.0f;
    end[1] -= 10000.0f;
    u32 *poly = cAD.HitCheck(hit, start, end, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, hitPos);
        groundY = hitPos[1];
        if (pos[1] - hitPos[1] < 5.0f) {
            pos[1] = hitPos[1];
            cAD.getFlag(poly, 0, floorFlag);
            if (floorFlag & ATARI_WALL) {
                em_moveY_noride_proc(poly);
                return 0;
            }
            return 1;
        }
        return 0;
    }
    return 1;
}

void cEmBase::em_moveY_noride_proc(u32 *poly)
{
    VEC normal;
    VEC move;
    VEC end;
    VEC start;
    VEC hitPos;
    u32 hit;
    f32 speed = speedY;

    if (speed >= 0.0f)
        return;
    cAD.getHosen(poly, 0, normal);
    speed = -speed;
    capVu0NormalizeW(normal, normal);
    if (normal[1] > 0.0f)
        normal[1] += -1.0f;
    capVu0ScaleVector(move, normal, speed);
    capVu0AddVectorXYZ(end, pos, move);
    copyVec(start, end);
    start[1] = pos[1];
    u32 *hitPoly = cAD.HitCheck(hit, start, end, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(hitPoly, 0, hitPos);
        copyVec(pos, hitPos);
    } else {
        copyVec(pos, end);
    }
}

/* Falls, or stands on the ground, and sets the height of the shadow. Without any ground below it keeps its height for 600
   frames, then falls, and is put back on the ground after 1200. */
void cEmBase::em_pos_setY()
{
    emBaseFlg &= ~EMBASEFLG_GROUND;
    if (!(emBaseFlg & EMBASEFLG_OBA_HIT) && (emBaseFlg2 & EMBASEFLG2_NO_POS_Y))
        return;
    VEC normal = {0.0f, 0.0f, 0.0f, 1.0f};
    if (!(emBaseFlg2 & EMBASEFLG2_JUMP) && speedY > 0.0f)
        moveY_jumpU_sub();
    f32 y = getPosY_2(ATARI_GROUND, normal);
    set_em2_flag_Off(EM2_FLAG_NORIDE);
    if (y != POS_Y_NONE) {
        if (motStopTimer == 0) {
            pos[1] += speedY;
            if (pos[1] <= y) {
                pos[1] = y;
                if (floorFlag & ATARI_WALL) {
                    capVu0AddVectorXYZ(pos, pos, normal);
                    set_em2_flag_On(EM2_FLAG_NORIDE);
                } else {
                    gravity = gravityDef;
                    speedY = -3.0f;
                    emBaseFlg |= EMBASEFLG_GROUND;
                }
            } else {
                speedY -= gravity;
            }
        }
        noGroundTime = 0;
    } else {
        noGroundTime++;
        if (noGroundTime > 600)
            pos[1] += speedY;
        if (noGroundTime > 1200) {
            f32 groundY = GetPosY(pos, ATARI_GROUND);
            if (groundY != POS_Y_NONE)
                pos[1] = groundY;
        }
    }
    if (motStopTimer == 0) {
        if (emBaseFlg & EMBASEFLG_GROUND)
            kageY = pos[1];
        else
            kageY = -100.0f;
    } else {
        if (y != POS_Y_NONE)
            kageY = y;
        else
            kageY = -100.0f;
    }
}

f32 cEmBase::getPosY_2(u32 kind, f32 *normal)
{
    VEC end;
    VEC start;
    u32 hit;

    copyVec(end, pos);
    copyVec(start, pos);
    start[1] += 30.0f;
    end[1] -= 1000.0f;
    u32 *poly = cAD.HitCheckPointerSave(hit, start, end, kind, 0, hitPoly, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, start);
        cAD.getFlag(poly, 0, floorFlag);
        cAD.getHosen(poly, 0, normal);
        return start[1];
    }
    return POS_Y_NONE;
}

void cEmBase::em_kage_set()
{
    if (!(emBaseFlg & EMBASEFLG_CLIP) && !(emflg & EMFLG_KAGE)) {
        effect_sys.emi_set(EFF_COM_KAGE, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_2, 0, 0);
        if (shinobi_type == SHINOBI_TYPE_FLY)
            effect_sys.emi_set(EFF_COM_KAGE_SHINOBI, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_2, 0, 0);
        emflg |= EMFLG_KAGE;
    }
}

void cEmBase::em_kage_del()
{
    f32 (*mat)[4][4] = partsMat(getPartsPtr(PARTS_ROOT));

    emflg &= ~EMFLG_KAGE;
    effect_sys.eff_del(EFF_COM_KAGE, cEFF_SYSTEM::EFF_KIND_2, mat, this, 0);
    effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, this, 0);
    attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
    emBaseFlg &= ~EMBASEFLG_ATTR_EFF;
    attrEffTimer = 0;
}

void cEmBase::kageDispSet(u8 on)
{
    effect_sys.eff_disp(on, EFF_COM_KAGE, cEFF_SYSTEM::EFF_NONE, NULL, this);
}

/* Plays the sound of a hit by the kind of the weapon (dm.atk.se). pl: the player or the playable character who has
   struck, as each has sounds of his own. */
void cEmBase::hit_se_call()
{
    u32 bankNo;
    u32 no = 0;
    cPl *pl = PlCtrl.pPl;
    u32 rand = GameRnd() & 7;

    if (dm.emflg & EMFLG_PL) {
        pl = PlCtrl.pPl;
    } else if (dm.emflg & (EMFLG_EMPL | EMFLG_EMPL_WEP)) {
        for (u32 i = 0; i < EmCtrl.actGroupNum; i++) {
            cEmGroupInfo::EM_GROUP_INFO *actGroup = EmCtrl.actGroup[i];
            for (u32 j = 0; j < actGroup->infoNum; j++) {
                if (actGroup->info[j].emId == dm.uniqueId) {
                    if (actGroup->info[j].em)
                        pl = (cPl *)actGroup->info[j].em;
                    break;
                }
            }
        }
    }
    u8 often = 0;
    if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL) {
        bankNo = EmCtrl.dmSeBankNo;
        no = SE_HIT_CRITICAL;
    } else if (basaraUpTime != 0 && dm.atk.type != ATK_CK_WORK::ATK_TYPE_L2) {
        bankNo = EmCtrl.dmSeBankNo;
        no = SE_HIT_BASARA_UP;
        often = 1;
    } else {
        u8 hitSe = dm.atk.hitSe;
        switch (dm.atk.se) {
        case ATK_CK_WORK::ATK_SE_PL_L:
        case ATK_CK_WORK::ATK_SE_PL_JUMP_H:
        case ATK_CK_WORK::ATK_SE_PL_JUMP_L:
            pl->getlAttackHitCode(dm.atk.no, rand, hitSe, &bankNo, &no);
            break;
        case ATK_CK_WORK::ATK_SE_PL_L2:
            pl->getl2AttackHitCode(dm.atk.no, &bankNo, &no);
            break;
        case ATK_CK_WORK::ATK_SE_PL_SP:
            pl->getSpHitCode(dm.atk.no, &bankNo, &no);
            break;
        case ATK_CK_WORK::ATK_SE_PL_RYUHA0:
        case ATK_CK_WORK::ATK_SE_PL_RYUHA1:
        case ATK_CK_WORK::ATK_SE_PL_RYUHA2:
        case ATK_CK_WORK::ATK_SE_PL_RYUHA3:
        case ATK_CK_WORK::ATK_SE_PL_RYUHA4:
        case ATK_CK_WORK::ATK_SE_PL_RYUHA5:
        case ATK_CK_WORK::ATK_SE_PL_RYUHA6:
        case ATK_CK_WORK::ATK_SE_PL_RYUHA7:
        case ATK_CK_WORK::ATK_SE_PL_RYUHA8:
        case ATK_CK_WORK::ATK_SE_PL_RYUHA9:
            pl->getRyuhaHitCode(dm.atk.se - ATK_CK_WORK::ATK_SE_PL_RYUHA0, dm.atk.no, &bankNo, &no);
            break;
        case ATK_CK_WORK::ATK_SE_PL_GUARD_HAJIKI:
            bankNo = pl->wepBankNo;
            no = rand + 8;
            break;
        case ATK_CK_WORK::ATK_SE_SWORD:
            bankNo = EmCtrl.dmSeBankNo;
            no = (GameRnd() & 1) + SE_HIT_SWORD;
            break;
        case ATK_CK_WORK::ATK_SE_SPEAR:
            bankNo = EmCtrl.dmSeBankNo;
            no = (GameRnd() & 1) + SE_HIT_SPEAR;
            break;
        case ATK_CK_WORK::ATK_SE_WEP002:
            return;
        case ATK_CK_WORK::ATK_SE_WEP005:
            bankNo = EmCtrl.dmSeBankNo;
            no = SE_HIT_WEP005;
            break;
        case ATK_CK_WORK::ATK_SE_WEP015:
            bankNo = EmCtrl.dmSeBankNo;
            no = SE_HIT_WEP015;
            break;
        case ATK_CK_WORK::ATK_SE_WEP009:
            bankNo = EmCtrl.dmSeBankNo;
            no = SE_HIT_WEP009;
            break;
        case ATK_CK_WORK::ATK_SE_WEP003:
            bankNo = EmCtrl.dmSeBankNo;
            no = SE_HIT_WEP003;
            break;
        case ATK_CK_WORK::ATK_SE_ASHI:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = STAGE_SE_HIT_ASHI;
            break;
        case ATK_CK_WORK::ATK_SE_KAMA:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = STAGE_SE_HIT_KAMA;
            break;
        case ATK_CK_WORK::ATK_SE_WEP010:
            bankNo = EmCtrl.dmSeBankNo;
            no = SE_HIT_WEP010;
            break;
        case ATK_CK_WORK::ATK_SE_SMALL_GEAR:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = STAGE_SE_HIT_SMALL_GEAR;
            break;
        case ATK_CK_WORK::ATK_SE_GEAR:
            bankNo = Game.get_pRoom()->stageBankNo;
            if (Game.get_pRoom()->scrNo == STAGE_TAKAMATSU)
                no = STAGE_SE_HIT_GEAR_TAKAMATSU;
            else
                no = STAGE_SE_HIT_GEAR;
            break;
        case ATK_CK_WORK::ATK_SE_UMA:
            bankNo = EmCtrl.dmSeBankNo;
            no = SE_HIT_UMA;
            break;
        default:
            bankNo = pl->wepBankNo;
            no = 16;
            break;
        }
    }
    EmCtrl.call_DmCheck_SE(pos, bankNo, no, often);
}

void cEmBase::em_atk_set(u16 type, u8 attr, u8 se, u16 no, u16 flag, u16 offFlag)
{
    atkType = type;
    atk.range = 1.0f;
    atk.power = atkPower;
    atk.type = type;
    atk.no = no;
    atk.basaraUpTime = 0;
    atk.attr = attr;
    atk.se = se;
    if (no <= EM_ATK_NO_MAX) {
        atk.kind = em_atk_kind_tbl[type - EM_ATK_TYPE_B][no - 1];
        if (emflg & EMFLG_ENEMY)
            atk.flag = flag | ATK_CK_WORK::ATK_FLAG_PASS_ENEMY;
        else
            atk.flag = flag | (ATK_CK_WORK::ATK_FLAG_PASS_PL | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND);
        atk.flag &= ~offFlag;
        emBaseFlg2 |= EMBASEFLG2_ATTACK;
    }
}

/* What the sequence of the motion triggers in this frame: steps, the noise of a fall, the sound of the weapon, the attack
   and the shot. For all enemies together there are at most three steps per frame. */
void cEmBase::em_base_seq_move(u32 isEvent)
{
    if (get_motStopTimer())
        return;
    u32 seqFlag = motion.motion[MOTION_HALF_0].seqFlag;
    u32 group = isEvent == 1 ? 2 : 0; /* of the effects: a cutscene stops only group 0 */
    u32 seNo = 0;
    int seOn = 0;
    if ((floorFlag & FLOOR_EARTH) || (floorFlag & FLOOR_2)) {
        seNo = SE_FLOOR_EARTH;
        seOn = 1;
    }
    if (floorFlag & FLOOR_MUD) {
        seNo = SE_FLOOR_MUD;
        seOn = 1;
    }
    if (floorFlag & FLOOR_SNOW) {
        seNo = SE_FLOOR_EARTH;
        seOn = 1;
    }
    if ((floorFlag & FLOOR_SHORE) || (floorFlag & FLOOR_WATER)) {
        seNo = SE_FLOOR_WATER;
        seOn = 1;
    }
    if (floorFlag & FLOOR_40) {
        seNo = SE_FLOOR_40;
        seOn = 1;
    }
    if ((floorFlag & FLOOR_GRASS) || (floorFlag & FLOOR_20)) {
        seNo = SE_FLOOR_GRASS;
        seOn = 1;
    }
    if (seqFlag & SEQ_STEP_R) {
        f32 (*mat)[4] = getPartsPtr(PARTS_FOOT_R)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else if (effect_sys.emLefEffCall(0, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
            effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), mat[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
        if (EmCtrl.footSeNum < 3 && seOn) {
            SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_STEP_R, pos, 0, 0, 0, 0);
            EmCtrl.footSeNum++;
        }
    }
    if (seqFlag & SEQ_STEP_L) {
        f32 (*mat)[4] = getPartsPtr(PARTS_FOOT_L)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else if (effect_sys.emLefEffCall(0, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
            effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), mat[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
        if (EmCtrl.footSeNum < 3 && seOn) {
            SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_STEP_L, pos, 0, 0, 0, 0);
            EmCtrl.footSeNum++;
        }
    }
    if (seqFlag & SEQ_FALL_EFF) {
        f32 (*mat)[4] = getPartsPtr(PARTS_ROOT)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_FALL_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else if (effect_sys.emLefEffCall(1, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
            effect_sys.emi_set(effect_sys.emLefEffCall(1, floorFlag), mat[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
    }
    if (seqFlag & SEQ_FALL_SE)
        SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_FALL, pos, 0, 0, 0, 0);
    if (seqFlag & SEQ_FALL_SE_2)
        SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_FALL_2, pos, 0, 0, 0, 0);
    if (seqFlag & SEQ_ATK_SE) {
        if (getWep00Ptr())
            EmCtrl.call_Attack_SE(pos, (eEmId)getWep00Ptr()->getId());
    }
    if ((seqFlag & SEQ_ATK) && (emBaseFlg2 & EMBASEFLG2_ATTACK)) {
        if (getWep00Ptr()) {
            f32 power = atkPower;
            if (emBaseFlg & EMBASEFLG_FEVER)
                power *= EmCtrl.getFeverDamageRate();
            if (atkUpTime > 0)
                power *= EmCtrl.getFeverDamageRate();
            getWep00Ptr()->atk_req(atk, power, atkPowerAdd);
        }
    }
    if (seqFlag & SEQ_ATK_EFF)
        em_atk_eff_call();
    if ((seqFlag & SEQ_TOBI_HOLD) && tobiNo != -1)
        TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND_R)->getWMat2());
    if ((seqFlag & SEQ_TOBI_SHOT) && tobiNo != -1)
        em_Tobi_Shot();
    check_Seq_Original(seqFlag, group);
}

/* The trail that the weapon draws in an attack, by the eEmId of the weapon and the kind of the attack; for some weapons
   it starts further along the blade. */
void cEmBase::em_atk_eff_call()
{
    if (wep00Ptr) {
        VEC swordPos = {0.0f, 0.0f, 2.0f, 1.0f};
        VEC spearPos = {0.0f, 0.0f, 1.0f, 1.0f};
        switch (wep00Ptr->getId()) {
        case EM_ID_WEP060:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, swordPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)),
                                   wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, swordPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            }
            break;
        case EM_ID_WEP000:
        case EM_ID_WEP016:
        case EM_ID_WEP017:
        case EM_ID_WEP020:
        case EM_ID_WEP025:
        case EM_ID_WEP028:
        case EM_ID_WEP036:
        case EM_ID_WEP039:
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            }
            break;
        case EM_ID_WEP047: {
            VEC effPos = {0.0f, 0.0f, -3.0f, 1.0f};
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            }
            break;
        }
        case EM_ID_WEP050: {
            VEC effPos = {0.0f, 0.0f, 3.0f, 1.0f};
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            }
            break;
        }
        case EM_ID_WEP004:
        case EM_ID_WEP022:
        case EM_ID_WEP030:
        case EM_ID_WEP041:
            switch (atkType) {
            case EM_ATK_TYPE_B:
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH_12, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            }
            break;
        case EM_ID_WEP009:
        case EM_ID_WEP023:
        case EM_ID_WEP031:
        case EM_ID_WEP042:
            effect_sys.emi_set(EFF_WEP009, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                               cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
            break;
        case EM_ID_WEP061:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_THRUST_B, spearPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)),
                                   wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_THRUST, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            }
            break;
        case EM_ID_WEP001:
        case EM_ID_WEP018:
        case EM_ID_WEP021:
        case EM_ID_WEP026:
        case EM_ID_WEP029:
        case EM_ID_WEP048:
        case EM_ID_WEP051:
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_THRUST_B, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_THRUST, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            }
            break;
        case EM_ID_WEP037:
        case EM_ID_WEP040: {
            VEC effPos = {0.0f, 0.0f, 4.0f, 1.0f};
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_THRUST_B, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_THRUST, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
                break;
            }
            break;
        }
        case EM_ID_WEP005:
            effect_sys.emi_set(EFF_WEP005, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            break;
        case EM_ID_WEP015:
        case EM_ID_WEP024:
        case EM_ID_WEP032:
        case EM_ID_WEP043:
        case EM_ID_WEP052:
            effect_sys.emi_set(EFF_WEP015, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                               cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 0);
            break;
        }
    }
}

/* Stands until its target is near or its leader walks on. With EMBASEFLG_ATK_UP charges up and then attacks. */
void cEmBase::em_r1_move_wait00()
{
    switch (rno2) {
    case 0: /* begins to stand; with EMBASEFLG_ATK_UP the charging effect starts, and a named captain may order all soldiers to attack */
        motion.setMotion(motionPtr, mot_no_ret_wait00(), NULL, 0, sequencePtr, mot_no_ret_wait00(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        act_flag = 0;
        rno2++;
        if (emBaseFlg & EMBASEFLG_ATK_UP) {
            if (hp >= initHp / 3) {
                timer = 120;
                effect_sys.emi_set(EFF_COM_ATK_UP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                if (!(emflg & EMFLG_FRIEND) && (emBaseFlg & EMBASEFLG_TARGET_PL) && targetDist < battleDist
                    && Game.GetRealDifficulty() == DIFFICULTY_HARD && EmCtrl.emDrawNumOld >= 6 && GameRnd() % 10 < emExt->bukaAtkRate
                    && nameId != -1) {
                    if (EmCtrl.bukaAtkOn == 0)
                        SndSE.seReq3D(voiceBank(), VOICE_KAKARE + (GameRnd() & 3), pos, 0, 0, 0, 0);
                    EmCtrl.setBukaAtk(90);
                }
            } else {
                effect_sys.emi_set(EFF_COM_ATK_UP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                timer = 30;
            }
        }
        /* fall through */
    case 1: /* turns to its target and decides whether to attack, walk or circle around the target */
        emBaseFlg2 |= EMBASEFLG2_NO_POS_Y;
        if (get_motStopTimer())
            break;
        if (!(emBaseFlg & EMBASEFLG_STAY)) {
            if (emBaseFlg & EMBASEFLG_ATK_UP) {
                ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 3.0f);
                if (--timer == 0) {
                    atkUpTime = 180;
                    if (demonType == DEMON_TYPE_KAMA && (u8)GameRnd() < 0x80) {
                        setRno01(R0_MOVE, R1_JUMP_ATK_UP);
                        effect_sys.eff_del(EFF_COM_ATK_UP, cEFF_SYSTEM::EFF_NONE, partsMat(this), this, 0);
                        EmCtrl.bukaAtkKind = 0;
                    } else {
                        setRno01(R0_MOVE, R1_B_ATK01);
                    }
                }
            } else if (targetOn) {
                ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 3.0f);
                if ((emBaseFlg & EMBASEFLG_GENE) || (emBaseFlg & EMBASEFLG_EVENT_ROOT)) {
                    setRno01(R0_MOVE, R1_MOVE);
                } else {
                    if (targetDist < searchDist && (!groupManager || ((cEmBase *)groupManager)->get_act_flag() == 1)) {
                        setRno01(R0_MOVE, R1_MOVE);
                        act_flag = 1;
                    }
                    if (targetDist < battleDist) {
                        VEC camAng;
                        VEC dir;
                        copyVec(camAng, CamWork.get_ang());
                        copyVec(dir, CamWork.get_pos());
                        capVu0SubVectorXYZ(dir, pos, dir);
                        if (camAng[1] - atan2f(dir[0], dir[2]) < 0.0f)
                            setRno01(R0_MOVE, R1_UKAGAI_L);
                        else
                            setRno01(R0_MOVE, R1_UKAGAI_R);
                    }
                }
            }
            if (nameId == -1 && (emflg & EMFLG_ENEMY) && Game.get_pRoom()->gameNonStopCnt % 20u == uniqueId % 20
                && GameRnd() < 2) {
                u32 no = VOICE_WAIT;
                u32 bank = voiceBank();
                switch ((u8)(GameRnd() % 5)) {
                case 0:
                    break;
                case 1:
                    no = VOICE_WAIT + 1;
                    bank = voiceBank();
                    break;
                case 2:
                    no = VOICE_WAIT + 2;
                    bank = voiceBank();
                    break;
                case 3:
                    no = STAGE_SE_WAIT;
                    bank = Game.get_pRoom()->stageBankNo;
                    break;
                case 4:
                    no = STAGE_SE_WAIT + 1;
                    bank = Game.get_pRoom()->stageBankNo;
                    break;
                }
                SndSE.seReq3D(bank, no, pos, 0, 0, 0, 0);
            }
        } else {
            if (groupManager && !(groupManager->emBaseFlg2 & EMBASEFLG2_NO_POS_Y)
                && (groupManager->emflgOld & EMFLG_MOVED) && targetDist > 20.0f) {
                setRno01(R0_MOVE, R1_MOVE);
                act_flag = 1;
            }
            emBaseFlg &= ~EMBASEFLG_ATK_UP;
            emBaseFlg2 &= ~EMBASEFLG2_DEVIL_EFF;
            atkUpTime = 0;
        }
        motion.moveMotion();
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        setKyoukouRtn();
        break;
    }
}

/* Stands without charging up: when it has lost its target, when it has to stay at its position (EMBASEFLG_STAY) and the
   target is near, or in place of an attack that it does not have (cEmBase.h). */
void cEmBase::em_r1_move_wait01()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_wait01(), NULL, 0, sequencePtr, mot_no_ret_wait01(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        act_flag = 0;
        rno2++;
        /* fall through */
    case 1: /* turns to its target; walks to it or circles around it as soon as it is near enough */
        emBaseFlg2 |= EMBASEFLG2_NO_POS_Y;
        if (get_motStopTimer())
            break;
        if (!(emBaseFlg & EMBASEFLG_STAY) && targetOn) {
            ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 3.0f);
            if ((emBaseFlg & EMBASEFLG_GENE) || (emBaseFlg & EMBASEFLG_EVENT_ROOT)) {
                setRno01(R0_MOVE, R1_MOVE);
            } else {
                if (targetDist < searchDist && (!groupManager || ((cEmBase *)groupManager)->get_act_flag() == 1)) {
                    setRno01(R0_MOVE, R1_MOVE);
                    act_flag = 1;
                }
                if (targetDist < battleDist) {
                    VEC camAng;
                    VEC dir;
                    copyVec(camAng, CamWork.get_ang());
                    copyVec(dir, CamWork.get_pos());
                    capVu0SubVectorXYZ(dir, pos, dir);
                    if (camAng[1] - atan2f(dir[0], dir[2]) < 0.0f)
                        setRno01(R0_MOVE, R1_UKAGAI_L);
                    else
                        setRno01(R0_MOVE, R1_UKAGAI_R);
                }
            }
        }
        motion.moveMotion();
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        setKyoukouRtn();
        break;
    }
}

/* Walks to movePos. Most other states end here. */
void cEmBase::em_r1_move_move()
{
    switch (rno2) {
    case 0: /* begins to walk; after an attack, half of the time goes straight on for up to 120 frames */
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 15.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        timer2 = 0;
        if ((emBaseFlg2Old & EMBASEFLG2_ATK_STEP) && (GameRnd() & 1))
            timer2 = 120;
        rno2++;
        /* fall through */
    case 1: /* walks; faster far from its target with EMBASEFLG_GENE, or on the order of a captain; circles around the target when near */
        if (emBaseFlg & EMBASEFLG_GENE) {
            if (targetDist > searchDist)
                setMotionSpeed(this, walkSpeed + 0.5f);
            else
                setMotionSpeed(this, walkSpeed + 0.0f);
        } else if (emBaseFlg & EMBASEFLG_BUKA_ATK) {
            setMotionSpeed(this, walkSpeed + 0.3f);
        } else {
            setMotionSpeed(this, walkSpeed + 0.0f);
        }
        if (!get_motStopTimer()) {
            if (emBaseFlg & EMBASEFLG_WALL_HIT)
                timer2 = 0;
            if (--timer2 < 0)
                timer2 = 0;
            if (timer2 == 0)
                ang[1] = Muki_plus_y(pos, movePos, ang[1], PI / 180.0f * 6.0f);
            motion.moveMotion();
            if (timer2 == 0) {
                if (battleDist > targetDist) {
                    if (emBaseFlg & EMBASEFLG_STAY) {
                        setRno01(R0_MOVE, R1_WAIT01);
                    } else {
                        VEC camAng;
                        VEC dir;
                        copyVec(camAng, CamWork.get_ang());
                        copyVec(dir, CamWork.get_pos());
                        capVu0SubVectorXYZ(dir, pos, dir);
                        if (camAng[1] - atan2f(dir[0], dir[2]) < 0.0f)
                            setRno01(R0_MOVE, R1_UKAGAI_L);
                        else
                            setRno01(R0_MOVE, R1_UKAGAI_R);
                    }
                }
            } else {
                if (groupManager) {
                    if (groupManager->emBaseFlg2 & EMBASEFLG2_NO_POS_Y)
                        setRno01(R0_MOVE, R1_WAIT00);
                    else if ((emBaseFlg & EMBASEFLG_STAY) && !(groupManager->emflgOld & EMFLG_MOVED))
                        setRno01(R0_MOVE, R1_WAIT00);
                }
            }
            if (timer2 == 0 && !(emBaseFlg & EMBASEFLG_STAY))
                em_r1_sub_battle_bk();
            VEC move;
            VEC turn;
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            setKyoukouRtn();
        }
        break;
    }
    if (!(emBaseFlg & EMBASEFLG_STAY) && targetOn == 0 && !(emBaseFlg & EMBASEFLG_EVENT_ROOT))
        setRno01(R0_MOVE, R1_WAIT00);
}

/* Walks straight ahead until the motion ends. Nothing uses it: the classes that set R1_MOVE2 have a function of their own
   for it. */
void cEmBase::em_r1_move_move2()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 15.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* walks straight on; at the end of the motion circles around its target */
        if ((emBaseFlg & EMBASEFLG_GENE) && targetDist > searchDist)
            setMotionSpeed(this, walkSpeed + 0.5f);
        else
            setMotionSpeed(this, walkSpeed + 0.0f);
        if (!get_motStopTimer()) {
            if (motion.moveMotion()) {
                VEC camAng;
                VEC dir;
                copyVec(camAng, CamWork.get_ang());
                copyVec(dir, CamWork.get_pos());
                capVu0SubVectorXYZ(dir, pos, dir);
                if (camAng[1] - atan2f(dir[0], dir[2]) < 0.0f)
                    setRno01(R0_MOVE, R1_UKAGAI_L);
                else
                    setRno01(R0_MOVE, R1_UKAGAI_R);
            }
            VEC move;
            VEC turn;
            motion.getNullMove(move, turn, false);
            motion.addNullMove(move, turn);
            setKyoukouRtn();
        }
        break;
    }
    if (targetOn == 0 && !(emBaseFlg & EMBASEFLG_EVENT_ROOT))
        setRno01(R0_MOVE, R1_WAIT00);
}

/* Circles around its target and waits for a chance to attack (em_r1_sub_battle_bk). */
void cEmBase::em_r1_move_ukagai_l()
{
    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: /* begins, for three to six rounds of the motion */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        battleWait = 120;
        rno2++;
        timer = (GameRnd() & 3) + 2;
        /* fall through */
    case 1: /* looks at its target; then circles the other way, or walks after the target if it is too far away */
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], turnStep);
        if (motion.moveMotion()) {
            if (--timer < 0)
                setRno01(R0_MOVE, R1_UKAGAI_R);
            if (targetDist > battleDist * 2.0f)
                setRno01(R0_MOVE, R1_MOVE);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        em_r1_sub_battle_bk();
        setKyoukouRtn();
        break;
    }
}

/* Circles the other way: the same motion, played backwards. */
void cEmBase::em_r1_move_ukagai_r()
{
    emBaseFlg2 |= EMBASEFLG2_UKAGAI;
    switch (rno2) {
    case 0: /* begins, for three to six rounds of the motion */
        motion.setMotion(motionPtr, mot_no_ret_ukagai_l(), NULL, 0, sequencePtr, mot_no_ret_ukagai_l(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT | _Motion::FLAG_REVERSE);
        battleWait = 120;
        rno2++;
        timer = (GameRnd() & 3) + 2;
        /* fall through */
    case 1: /* as in em_r1_move_ukagai_l() */
        if (get_motStopTimer())
            break;
        /* em_r1_move_ukagai_l() uses targetPos */
        ang[1] = Muki_plus_y(pos, movePos, ang[1], turnStep);
        if (motion.moveMotion()) {
            if (--timer < 0)
                setRno01(R0_MOVE, R1_UKAGAI_L);
            if (targetDist > battleDist * 2.0f)
                setRno01(R0_MOVE, R1_MOVE);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        em_r1_sub_battle_bk();
        setKyoukouRtn();
        break;
    }
}

/* Decides while it walks or circles whether it attacks, guards, charges up or follows the order of its general. When the
   player has not fought for a long time (plWaitTime), it attacks him from behind too. */
void cEmBase::em_r1_sub_battle_bk()
{
    int canAtk = 1;

    /* attacks the player only from the front, unless the player has not fought for a long time */
    if (emBaseFlg & EMBASEFLG_TARGET_PL) {
        if (!Dest_ck(PlCtrl.pPl->pos, PlCtrl.pPl->ang[1], pos, PI / 180.0f * 80.0f))
            canAtk = 0;
    }
    if (EmCtrl.plWaitTime > 600)
        canAtk = 1;
    if (targetOn && (!(emBaseFlg & EMBASEFLG_BUKA_ATK) || nameId != -1)
        && (((Game.get_pRoom()->gameNonStopCnt + uniqueId) % EmCtrl.attackInterval == 0 && battleWait == 0
             && canBattle == 1)
            || devilTimer > 0)
        && canAtk == 1 && battleDist > targetDist && Dest_ck(pos, ang[1], targetPos, PI / 6.0f)) {
        if (targetDist < battleDist * 1.5f && (int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate) {
            battleWait = 300;
            setRno01(R0_MOVE, R1_ATK_DASH);
        }
        if ((int)(GameRnd() % 10) < emExt->atkFreq + EmCtrl.attackRate) {
            if (GameRnd() < 150) {
                battleWait = 300;
                if (demonType == DEMON_TYPE_KAMA)
                    setRno01(R0_MOVE, R1_JUMP_ATK_UP);
                else
                    setRno01(R0_MOVE, R1_ATK_DASH);
            } else {
                battleWait = 300;
                setRno01(R0_MOVE, R1_S_ATK01);
            }
        }
        if ((emBaseFlg & EMBASEFLG_TARGET_PL) && guardWait == 0) {
            int add = devilTimer > 0 ? 3 : 0;
            if ((PlCtrl.pPl->plStatus & PL_STATUS_ATTACK) && (int)(GameRnd() % 10) < emExt->guardRate + add)
                setRno01(R0_MOVE, R1_GUARD);
        }
        if (Game.GetRealDifficulty() != DIFFICULTY_HARD && nameId != -1 && (emflg & EMFLG_ENEMY) && devilTimer == 0) {
            int add = hp < initHp / 2 ? 3 : 0;
            if ((int)(GameRnd() % 10) < emExt->atkUpRate + add) {
                emBaseFlg |= EMBASEFLG_ATK_UP;
                setRno01(R0_MOVE, R1_WAIT00);
            }
        }
    }
    if ((emBaseFlg & EMBASEFLG_BUKA_ATK) && nameId == -1 && isBukaAtkReady(EmCtrl) && canAtk == 1
        && (emBaseFlg & EMBASEFLG_TARGET_PL) && targetDist < battleDist * 1.5f) {
        switch (EmCtrl.bukaAtkKind) {
        case 0:
            setDmCnt(20);
            setRno01(R0_MOVE, R1_ATK_DASH);
            break;
        case 1:
            setDmCnt(20);
            setRno01(R0_MOVE, R1_ATK_DASH);
            break;
        }
    }
    if (targetOn == 0) {
        if (uniqueId & 1)
            setRno01(R0_MOVE, R1_WAIT00);
        else
            setRno01(R0_MOVE, R1_WAIT01);
    }
}

/* Holds its guard up. An attack against it leads to em_r1_dm_hajiki_r() or em_r1_dm_hajikare(), and from there back to
   here. */
void cEmBase::em_r1_move_guard()
{
    switch (rno2) {
    case 0: /* raises its guard, for three to five rounds of the motion */
        motion.setMotion(motionPtr, mot_no_ret_g_wait(), NULL, 0, sequencePtr, mot_no_ret_g_wait(), 0.0f, 60.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        timer = GameRnd() % 3 + 2;
        /* fall through */
    case 1: /* guards; after blocking an attack, goes on as long as the player attacks it */
        emBaseFlg |= EMBASEFLG_GUARD;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (emBaseFlg & EMBASEFLG_HAJIKI) {
                if (PlCtrl.pPl->plStatus & PL_STATUS_ATTACK) {
                    if (Dest_ck(PlCtrl.pPl->pos, PlCtrl.pPl->ang[1], pos, PI / 6.0f))
                        timer = 2;
                } else {
                    timer = -1;
                }
            }
            if (--timer < 0) {
                guardWait = 1200;
                emBaseFlg &= ~EMBASEFLG_HAJIKI;
                setRno01(R0_MOVE, R1_MOVE);
                if (battleDist > targetDist) {
                    VEC camAng;
                    VEC dir;
                    copyVec(camAng, CamWork.get_ang());
                    copyVec(dir, CamWork.get_pos());
                    capVu0SubVectorXYZ(dir, pos, dir);
                    setRno01(R0_MOVE, camAng[1] - atan2f(dir[0], dir[2]) < 0.0f ? R1_UKAGAI_L : R1_UKAGAI_R);
                }
            }
        }
        if ((emBaseFlg & EMBASEFLG_BUKA_ATK) && nameId == -1) {
            if (GameRnd() & 1)
                setRno01(R0_MOVE, R1_UKAGAI_L);
            else
                setRno01(R0_MOVE, R1_UKAGAI_R);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Runs away in panic (setKyoukouRtn). */
void cEmBase::em_r1_move_nige()
{
    dmRepeat = 0;
    switch (rno2) {
    case 0: { /* begins to run; one in five cries out, of the named ones every second */
        motion.setMotion(motionPtr, mot_no_ret_move(), NULL, 0, sequencePtr, mot_no_ret_move(), 0.0f, 30.0f,
                         MOT_FLG_DEFAULT);
        timer = 0;
        timer1 = GameRnd() % 130 + 20;
        setMotionSpeed(this, walkSpeed + 0.0f);
        u32 rate = 5;
        if (nameId != -1)
            rate = 2;
        if (GameRnd() % rate == 0)
            SndSE.seReq3D(voiceBank(), GameRnd() % 5 + VOICE_NIGE, pos, 0, 0, 0, 0);
        /* perhaps a slip: this only changes the sign; away from the target would be + PI, as further down */
        nigeAng = -Muki_plus_y(pos, targetPos, ang[1], PI);
        rno2++;
    }
        /* fall through */
    case 1: /* runs, away from walls; from time to time, or at a wall, may fall to its knees or on its backside */
        ang[1] = Rot_theta_AB(nigeAng, ang[1], PI / 12.0f);
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        timer++;
        if ((u16)timer % 16 == 0) {
            MTX mat;
            VEC front = {0.0f, 0.0f, 0.0f, 1.0f};
            f32 newAng;
            front[2] = 20.0f;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, ang[1]);
            sceVu0ApplyMatrix(front, mat[0], front);
            capVu0AddVectorXYZ(front, pos, front);
            if (atari_Check(pos, front, newAng))
                nigeAng = newAng;
        }
        if ((timer & 0x1F) == 0 && (emBaseFlg & EMBASEFLG_WALL_HIT)) {
            dmZmove = 0.0f;
            dmKind = 0;
            gravity = 0.0f;
            speedY = -3.0f;
            if (GameRnd() & 4)
                setRno01(R0_DAMAGE, R1_DM_SIRI_MOTI_START);
            if (GameRnd() & 4)
                setRno01(R0_DAMAGE, R1_DM_HIZA_TUKI_START);
        }
        if (timer > timer1) {
            timer1 = GameRnd() % 130 + 20;
            dmZmove = 0.0f;
            dmKind = 0;
            gravity = 0.0f;
            speedY = -3.0f;
            nigeAng = -Muki_plus_y(pos, targetPos, ang[1], PI);
            nigeAng = Adjust_theta(nigeAng + PI);
            if (GameRnd() & 4)
                setRno01(R0_DAMAGE, R1_DM_HIZA_TUKI_START);
            if (GameRnd() & 4)
                setRno01(R0_DAMAGE, R1_DM_SIRI_MOTI_START);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

int cEmBase::atari_Check(f32 *from, f32 *to, f32 &angle)
{
    VEC start;
    VEC end;
    VEC normal;
    u32 hit;

    copyVec(start, from);
    copyVec(end, to);
    start[1] += 15.0f;
    end[1] += 15.0f;
    u32 *poly = cAD.HitCheck(hit, start, end, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hit == 0)
        return 0;
    cAD.getHosen(poly, 0, normal);
    MTX mat;
    VEC dir = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 turn = PI / 3.0f;
    if (GameRnd() & 1)
        turn = -(PI / 3.0f);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, turn);
    sceVu0ApplyMatrix(dir, mat[0], normal);
    angle = getWorldDirY(dir);
    return 1;
}

/* An attack has knocked it up into the air, face down. */
void cEmBase::em_r1_dm_uki_utu_start()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* begins to fly */
        motion.setMotion(motionPtr, MOT_DM_UKI_UTU_START, NULL, 0, sequencePtr, MOT_DM_UKI_UTU_START, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        if (GameRnd() & 0x40)
            effect_sys.emi_set(EFF_DM_UKI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        rno2++;
        /* fall through */
    case 1: /* on the way up, until the motion ends */
        emBaseFlgDm |= DMFLG_AIR_UTU;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        break;
    case 2: /* begins to fall */
        motion.setMotion(motionPtr, MOT_DM_UKI_UTU_LOOP, NULL, 0, sequencePtr, MOT_DM_UKI_UTU_LOOP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        timer = 0;
        rno2++;
        /* fall through */
    case 3: /* falls until it is on the ground; a general may recover in the air */
        emBaseFlgDm |= DMFLG_AIR_UTU;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (speedY < 0.0f) {
            if (emBaseFlg & EMBASEFLG_GROUND)
                rno2++;
            if (busyouCk(1) && timer < 2 && !(emflg & EMFLG_DIE_EVENT)) {
                timer++;
                if (GameRnd() < 50)
                    setRno01(R0_MOVE, R1_JUMP_TOP);
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        break;
    case 4: /* hits the ground */
        motion.setMotion(motionPtr, MOT_DM_UKI_UTU_END, NULL, 0, sequencePtr, MOT_DM_UKI_UTU_END, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 5: /* at the end of the motion lies there */
        emBaseFlgDm |= DMFLG_DOWN_UTU;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_DOWN_UTU);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* An attack has knocked it up into the air, face up. */
void cEmBase::em_r1_dm_uki_ao_start()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* begins to fly */
        motion.setMotion(motionPtr, MOT_DM_UKI_AO_START, NULL, 0, sequencePtr, MOT_DM_UKI_AO_START, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        if (GameRnd() & 0x40)
            effect_sys.emi_set(EFF_DM_UKI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        rno2++;
        /* fall through */
    case 1: /* on the way up, until the motion ends */
        emBaseFlgDm |= DMFLG_AIR_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            rno2++;
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixY(mat, mat, dmAngY);
            capVu0ApplyMatrixXYZ(slide, mat, dmMove);
            capVu0AddVectorXYZ(pos, pos, slide);
            dmMove[2] *= 0.7f;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* begins to fall */
        motion.setMotion(motionPtr, MOT_DM_UKI_AO_LOOP, NULL, 0, sequencePtr, MOT_DM_UKI_AO_LOOP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        timer = 0;
        rno2++;
        /* fall through */
    case 3: /* falls until it is on the ground; a general may recover in the air */
        emBaseFlgDm |= DMFLG_AIR_AO;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (speedY < 0.0f) {
            if (emBaseFlg & EMBASEFLG_GROUND)
                rno2++;
            if (busyouCk(1) && timer < 2 && !(emflg & EMFLG_DIE_EVENT)) {
                timer++;
                if (GameRnd() < 50)
                    setRno01(R0_MOVE, R1_JUMP_TOP);
            }
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 4: /* hits the ground */
        motion.setMotion(motionPtr, MOT_DM_UKI_AO_END, NULL, 0, sequencePtr, MOT_DM_UKI_AO_END, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 5:
        emBaseFlgDm |= DMFLG_DOWN_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 6: /* bounces */
        motion.setMotion(motionPtr, MOT_DM_BOUND_AO, NULL, 0, sequencePtr, MOT_DM_BOUND_AO, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 7: /* at the end of the motion lies there */
        setDmCnt(2);
        emBaseFlgDm |= DMFLG_LIE | DMFLG_LIE_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_DOWN_AO);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Hit in the air, also during a jump of its own, or just after hitting the ground, face up. */
void cEmBase::em_r1_dm_uki_ao_loop()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* flies on */
        motion.setMotion(motionPtr, MOT_DM_UKI_AO_LOOP, NULL, 0, sequencePtr, MOT_DM_UKI_AO_LOOP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* flies until it is on the ground; a general may recover in the air */
        emBaseFlgDm |= DMFLG_AIR_AO;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (speedY < 0.0f) {
            if (emBaseFlg & EMBASEFLG_GROUND)
                rno2++;
            if (busyouCk(1) && timer < 2 && !(emflg & EMFLG_DIE_EVENT)) {
                timer++;
                if (GameRnd() < 50)
                    setRno01(R0_MOVE, R1_JUMP_TOP);
            }
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* hits the ground */
        motion.setMotion(motionPtr, MOT_DM_UKI_AO_END, NULL, 0, sequencePtr, MOT_DM_UKI_AO_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 3:
        emBaseFlgDm |= DMFLG_DOWN_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 4: /* bounces */
        motion.setMotion(motionPtr, MOT_DM_BOUND_AO, NULL, 0, sequencePtr, MOT_DM_BOUND_AO, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 5: /* at the end of the motion lies there */
        setDmCnt(2);
        emBaseFlgDm |= DMFLG_LIE | DMFLG_LIE_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_DOWN_AO);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Hit in the air or just after hitting the ground, face down. */
void cEmBase::em_r1_dm_uki_utu_loop()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* flies on */
        motion.setMotion(motionPtr, MOT_DM_UKI_UTU_LOOP, NULL, 0, sequencePtr, MOT_DM_UKI_UTU_LOOP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* flies until it is on the ground; a general may recover in the air */
        emBaseFlgDm |= DMFLG_AIR_UTU;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (speedY < 0.0f) {
            if (emBaseFlg & EMBASEFLG_GROUND)
                rno2++;
            if (busyouCk(1) && timer < 2 && !(emflg & EMFLG_DIE_EVENT)) {
                timer++;
                if (GameRnd() < 50)
                    setRno01(R0_MOVE, R1_JUMP_TOP);
            }
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* hits the ground */
        motion.setMotion(motionPtr, MOT_DM_UKI_UTU_END, NULL, 0, sequencePtr, MOT_DM_UKI_UTU_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 3: /* at the end of the motion lies there */
        emBaseFlgDm |= DMFLG_DOWN_UTU;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_DOWN_UTU);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Falls to its knees: from an attack (ATK_KIND_HIZA_TUKI), while it runs away in panic, or when it is pushed on its
   knees. em_r1_dm_hiza_tuki_end() goes on. */
void cEmBase::em_r1_dm_hiza_tuki_start()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: { /* begins to fall */
        f32 blend = 0.0f;
        if (emBaseFlgDmOld & (DMFLG_KNEEL | DMFLG_KNEEL_WAIT))
            blend = 30.0f;
        motion.setMotion(motionPtr, MOT_DM_HIZA_TUKI_START, NULL, 0, sequencePtr, MOT_DM_HIZA_TUKI_START, 0.0f,
                         blend, defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer = 0;
        em_original();
        rno2++;
        if (dmRepeat)
            timer2 = 0;
    }
        /* fall through */
    case 1: /* falls; with dmRepeat starts again after ten frames */
        if (dmRepeat && ++timer2 > 10) {
            int no = GameRnd() & 3;
            switch (no) {
            case 0:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            }
            dmZmove *= 0.1f;
            rno2 = 0;
            dmRepeat--;
        }
        setDmCnt(1);
        emBaseFlgDm |= DMFLG_LOW | DMFLG_KNEEL;
        guardWait = 60;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* flies back, bent over */
        motion.setMotion(motionPtr, MOT_DM_HIZA_TUKI_LOOP, NULL, 0, sequencePtr, MOT_DM_HIZA_TUKI_LOOP, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer = 0;
        rno2++;
        /* fall through */
    case 3: /* flies until it is slow enough */
        emBaseFlgDm |= DMFLG_LOW | DMFLG_KNEEL;
        if (get_motStopTimer())
            break;
        if (!(dmMove[2] > 1.0f))
            rno2++;
        timer++;
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.5f;
        break;
    case 4: /* falls to its knees */
        motion.setMotion(motionPtr, MOT_DM_HIZA_TUKI_STOP, NULL, 0, sequencePtr, MOT_DM_HIZA_TUKI_STOP, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 5:
        emBaseFlgDm |= DMFLG_LOW | DMFLG_KNEEL;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_HIZA_TUKI_END);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Kneels and stands up again: after em_r1_dm_hiza_tuki_start(), or when an attack only pushes one that lies face down. */
void cEmBase::em_r1_dm_hiza_tuki_end()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: { /* kneels; soldiers of a demon army (ck_DemonArmy) stand up in the next frame */
        motion.setMotion(motionPtr, MOT_DM_HIZA_TUKI_WAIT, NULL, 0, sequencePtr, MOT_DM_HIZA_TUKI_WAIT, 0.0f, 10.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        int side = cEmGroupInfo::SIDE_ENEMY;
        if (emflg & EMFLG_FRIEND)
            side = cEmGroupInfo::SIDE_FRIEND;
        if (EmCtrl.ck_DemonArmy(side) == 1) {
            timer = 0;
            rno2 = 2;
        } else {
            timer = GameRnd() % 5;
        }
    }
        /* fall through */
    case 1: /* kneels for up to five rounds of the motion and turns slowly to its target */
        guardWait = 60;
        emBaseFlgDm |= DMFLG_LOW | DMFLG_KNEEL_WAIT;
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f);
        if (motion.moveMotion()) {
            if (--timer < 0)
                rno2++;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* begins to stand up */
        motion.setMotion(motionPtr, MOT_DM_HIZA_TUKI_END, NULL, 0, sequencePtr, MOT_DM_HIZA_TUKI_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 3:
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_MOVE);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Falls on its backside: from an attack (ATK_KIND_SIRI_MOTI, ATK_KIND_HAJIKI, or ATK_KIND_SUITORI if it is not held), in
   panic, or when it is pushed while it sits. em_r1_dm_siri_moti_end() goes on. Nobody gets here with
   ATK_KIND_SIRI_MOTI_STOP: Dm_ck() makes one that stands stagger instead. */
void cEmBase::em_r1_dm_siri_moti_start()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    if (emBaseFlgDmOld & DMFLG_SIT_WAIT)
        return;
    switch (rno2) {
    case 0: { /* begins to fall */
        if (dmKind == ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP)
            effect_sys.emi_set(EFF_DM_SIRI_MOTI_STOP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        f32 blend = 0.0f;
        if (emBaseFlgDmOld & (DMFLG_SIT | DMFLG_SIT_WAIT))
            blend = 25.0f;
        motion.setMotion(motionPtr, MOT_DM_SIRI_MOTI_START, NULL, 0, sequencePtr, MOT_DM_SIRI_MOTI_START, 0.0f,
                         blend, defMotFlg | MOT_FLG_DEFAULT);
        if (dmKind == ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP)
            setMotionSpeed(this, 1.8f);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer = 0;
        em_original();
        rno2++;
        if (dmRepeat)
            timer2 = 0;
    }
        /* fall through */
    case 1: /* falls; with dmRepeat starts again after ten frames */
        if (dmRepeat && ++timer2 > 10) {
            int no = GameRnd() & 3;
            switch (no) {
            case 0:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            }
            dmZmove *= 0.1f;
            rno2 = 0;
            dmRepeat--;
        }
        setDmCnt(1);
        guardWait = 60;
        emBaseFlgDm |= DMFLG_LOW | DMFLG_SIT;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* flies back, bent over */
        motion.setMotion(motionPtr, MOT_DM_SIRI_MOTI_LOOP, NULL, 0, sequencePtr, MOT_DM_SIRI_MOTI_LOOP, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        if (dmKind == ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP)
            setMotionSpeed(this, 1.8f);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        if (dmKind == ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP)
            dmMove[2] = 0.0f;
        timer = 0;
        rno2++;
        /* fall through */
    case 3: /* flies until it is slow enough; after ATK_KIND_SIRI_MOTI_STOP does not fly, but stops for ten frames */
        guardWait = 60;
        emBaseFlgDm |= DMFLG_LOW | DMFLG_SIT;
        if (get_motStopTimer())
            break;
        if (!(dmMove[2] > 1.0f)) {
            if (dmKind == ATK_CK_WORK::ATK_KIND_SIRI_MOTI_STOP) {
                motStopTimer = 10;
                emBaseFlg |= EMBASEFLG_HIT_SE;
            }
            rno2++;
        }
        timer++;
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.5f;
        break;
    case 4: /* falls on its backside */
        motion.setMotion(motionPtr, MOT_DM_SIRI_MOTI_STOP, NULL, 0, sequencePtr, MOT_DM_SIRI_MOTI_STOP, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 5:
        emBaseFlgDm |= DMFLG_LOW | DMFLG_SIT;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_SIRI_MOTI_END);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Sits and stands up again: after em_r1_dm_siri_moti_start(), or when an attack only pushes one that lies face up. */
void cEmBase::em_r1_dm_siri_moti_end()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: { /* sits; soldiers of a demon army (ck_DemonArmy) stand up in the next frame */
        motion.setMotion(motionPtr, MOT_DM_SIRI_MOTI_WAIT, NULL, 0, sequencePtr, MOT_DM_SIRI_MOTI_WAIT, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        int side = cEmGroupInfo::SIDE_ENEMY;
        if (emflg & EMFLG_FRIEND)
            side = cEmGroupInfo::SIDE_FRIEND;
        if (EmCtrl.ck_DemonArmy(side) == 1) {
            timer = 0;
            rno2 = 2;
        } else {
            timer = GameRnd() % 5;
        }
    }
        /* fall through */
    case 1: /* sits for up to five rounds of the motion and turns slowly to its target */
        guardWait = 60;
        emBaseFlgDm |= DMFLG_LOW | DMFLG_SIT_WAIT;
        if (get_motStopTimer())
            break;
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f);
        if (motion.moveMotion()) {
            if (--timer < 0)
                rno2++;
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* begins to stand up */
        motion.setMotion(motionPtr, MOT_DM_SIRI_MOTI_END, NULL, 0, sequencePtr, MOT_DM_SIRI_MOTI_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 3:
        guardWait = 60;
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_MOVE);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* An attack has knocked it up from the ground. */
void cEmBase::em_r1_dm_uki_ao_loop_kaiten()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* begins to fly, spinning */
        motion.setMotion(motionPtr, MOT_DM_UKI_AO_KAITEN, NULL, 0, sequencePtr, MOT_DM_UKI_AO_KAITEN, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        if (GameRnd() & 0x40)
            effect_sys.emi_set(EFF_DM_UKI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* flies until it is on the ground; a general may recover in the air */
        emBaseFlgDm |= DMFLG_AIR_AO;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (speedY < 0.0f) {
            if (emBaseFlg & EMBASEFLG_GROUND)
                rno2++;
            if (busyouCk(1) && timer < 2 && !(emflg & EMFLG_DIE_EVENT)) {
                timer++;
                if (GameRnd() < 50)
                    setRno01(R0_MOVE, R1_JUMP_TOP);
            }
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* hits the ground */
        motion.setMotion(motionPtr, MOT_DM_UKI_AO_END, NULL, 0, sequencePtr, MOT_DM_UKI_AO_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 3:
        emBaseFlgDm |= DMFLG_DOWN_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 4: /* bounces */
        motion.setMotion(motionPtr, MOT_DM_BOUND_AO, NULL, 0, sequencePtr, MOT_DM_BOUND_AO, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 5: /* at the end of the motion lies there */
        setDmCnt(2);
        emBaseFlgDm |= DMFLG_LIE | DMFLG_LIE_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_DOWN_AO);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Hits the ground on its back. Nothing leads here. */
void cEmBase::em_r1_dm_tatakituke()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* hits the ground */
        motion.setMotion(motionPtr, MOT_DM_UKI_AO_END, NULL, 0, sequencePtr, MOT_DM_UKI_AO_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: /* at the end of the motion lies there */
        setDmCnt(2);
        guardWait = 60;
        emBaseFlgDm |= DMFLG_LIE | DMFLG_LIE_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_DOWN_AO);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Stunned. Other states lead here when EMBASEFLG_PIYO is set. */
void cEmBase::em_r1_dm_piyo()
{
    VEC move;
    VEC turn;

    emBaseFlgDm |= DMFLG_PIYO;
    switch (rno2) {
    case 0: /* begins to sway */
        motion.setMotion(motionPtr, MOT_DM_PIYO, NULL, 0, sequencePtr, MOT_DM_PIYO, GameRand_set_sp0_1() * 10.0f, 30.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        vsyncCount = Sys.vsyncCount;
        timer = 120;
        rno2++;
        /* fall through */
    case 1: /* sways for 120 frames, with the effect at its head */
        if (--timer < 0) {
            piyo_stop();
            rno2++;
        }
        if (!(emBaseFlg & EMBASEFLG_CLIP)) {
            if ((Game.get_pRoom()->gameNonStopCnt & 1) == 0)
                effect_sys.emi_set(EFF_COM_PIYO, NULL, NULL, partsMat(getPartsPtr(PARTS_HEAD)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_PIYO, 0, 0);
        }
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* recovers */
        motion.setMotion(motionPtr, MOT_DM_PIYO_END, NULL, 0, sequencePtr, MOT_DM_PIYO_END, 0.0f, 5.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 3:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_MOVE);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEmBase::em_r1_dm_hinotama_eff_ctrl()
{
    if (emBaseFlg & EMBASEFLG_CLIP)
        return;
    switch (dm.atk.type) {
    case cPl::CPL_ATK_TYPE_RYUHA0:
    case cPl::CPL_ATK_TYPE_RYUHA1:
    case cPl::CPL_ATK_TYPE_RYUHA2:
    case cPl::CPL_ATK_TYPE_RYUHA3:
    case cPl::CPL_ATK_TYPE_RYUHA4:
    case cPl::CPL_ATK_TYPE_RYUHA5:
    case cPl::CPL_ATK_TYPE_RYUHA6:
    case cPl::CPL_ATK_TYPE_RYUHA7:
    case cPl::CPL_ATK_TYPE_RYUHA8:
    case cPl::CPL_ATK_TYPE_RYUHA9:
        if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_HINOTAMA) {
            if (!(Game.get_pRoom()->gameNonStopCnt & 3))
                effect_sys.emi_set(EFF_HINOTAMA, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            if (!(emBaseFlg & EMBASEFLG_NO_PUSH)) {
                ATK_CK_WORK work;
                work.range = 1.0f;
                work.no = 1;
                work.type = ATK_CK_WORK::ATK_TYPE_HINOTAMA;
                work.flag = ATK_CK_WORK::ATK_FLAG_PASS_ENEMY | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND;
                work.se = ATK_CK_WORK::ATK_SE_NONE;
                work.kind = ATK_CK_WORK::ATK_KIND_HUTTOBI;
                work.power = dm.atk.power * 0.5f;
                work.attr = ATK_CK_WORK::ATK_ATTR_FIRE;
                work.basaraUpTime = 0;
                Attack_ck(*this, pos, pos, work);
            }
        } else {
            if (!(Game.get_pRoom()->gameNonStopCnt & 3))
                effect_sys.emi_set(EFF_HUTTOBI, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        break;
    }
}

/* An attack knocks it away (ATK_KIND_HUTTOBI). There are two sets of motions, chosen at random (timer). After
   ten frames a wall ends the flight (em_r1_dm_kabe_down). */
void cEmBase::em_r1_dm_huttobi()
{
    VEC slide;
    VEC move;
    VEC turn;
    MTX mat;

    switch (rno2) {
    case 0: /* begins to fly; an enemy that faced the attacker keeps facing him */
        timer = 0;
        timer1 = 0;
        if (GameRnd() & 1)
            timer = 1;
        if (timer == 1)
            motion.setMotion(motionPtr, MOT_DM_FLY, NULL, 0, sequencePtr, MOT_DM_FLY, 0.0f, 0.0f,
                             defMotFlg | MOT_FLG_DEFAULT);
        else
            motion.setMotion(motionPtr, MOT_DM_HUTTOBI_START, NULL, 0, sequencePtr, MOT_DM_HUTTOBI_START, 0.0f, 0.0f,
                             defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        if (!Dest_ck(pos, ang[1], dm.pos, PI / 6.0f))
            ang[1] = dm.ang;
        else
            ang[1] = Muki_plus_y(pos, dm.pos, 0.0f, PI);
        if (!(emBaseFlg & EMBASEFLG_NO_PUSH)) {
            if (dieTime == 0 && dm.atk.attr == ATK_CK_WORK::ATK_ATTR_NONE)
                effect_sys.emi_set(EFF_COM_HIT, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            if (GameRnd() & 0x40)
                effect_sys.emi_set(EFF_DM_UKI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        rno2++;
        /* fall through */
    case 1:
        setDmCnt(2);
        em_r1_dm_hinotama_eff_ctrl();
        emBaseFlgDm |= DMFLG_HUTTOBI;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        if (emflg & EMFLG_DIE_EVENT)
            dmMove[2] *= 0.97f;
        else
            dmMove[2] *= 0.95f;
        break;
    case 2: /* flies on */
        if (timer == 1)
            motion.setMotion(motionPtr, MOT_DM_FLY, NULL, 0, sequencePtr, MOT_DM_FLY, 0.0f, 20.0f,
                             defMotFlg | MOT_FLG_DEFAULT);
        else
            motion.setMotion(motionPtr, MOT_DM_HUTTOBI_LOOP, NULL, 0, sequencePtr, MOT_DM_HUTTOBI_LOOP, 0.0f, 0.0f,
                             defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 3: /* flies until it is on the ground and slow enough; with timer 1 goes straight on to 6 */
        setDmCnt(5);
        emBaseFlgDm |= DMFLG_HUTTOBI;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (speedY < 0.0f) {
            f32 limit = 1.5f;
            if (!(emflg & EMFLG_DIE_EVENT))
                limit = 0.8f;
            if ((emBaseFlg & EMBASEFLG_GROUND) && fabsf(dmMove[2]) < limit) {
                emBaseFlg &= ~EMBASEFLG_NO_PUSH;
                if (timer == 1)
                    rno2 = 6;
                else
                    rno2++;
            }
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        if (emflg & EMFLG_DIE_EVENT)
            dmMove[2] *= 0.95f;
        else
            dmMove[2] *= 0.93f;
        break;
    case 4: /* hits the ground */
        emBaseFlg &= ~EMBASEFLG_NO_PUSH;
        motion.setMotion(motionPtr, MOT_DM_HUTTOBI_END, NULL, 0, sequencePtr, MOT_DM_HUTTOBI_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 5:
        if (dm.atk.type != cPl::CPL_ATK_TYPE_SP)
            setDmCnt(2);
        emBaseFlgDm |= DMFLG_DOWN_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        break;
    case 6: /* bounces */
        motion.setMotion(motionPtr, MOT_DM_BOUND_AO, NULL, 0, sequencePtr, MOT_DM_BOUND_AO, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 7: /* at the end of the motion lies there */
        if (dm.atk.type != cPl::CPL_ATK_TYPE_SP)
            setDmCnt(2);
        emBaseFlgDm |= DMFLG_DOWN_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_DOWN_AO);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        if (emflg & EMFLG_DIE_EVENT)
            dmMove[2] *= 0.98f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    timer1++;
    if ((emBaseFlgDm & DMFLG_HUTTOBI) && (emBaseFlg & EMBASEFLG_WALL_HIT) && timer1 > 10) {
        emBaseFlgDm &= ~DMFLG_HUTTOBI;
        setRno01(R0_DAMAGE, R1_DM_KABE_DOWN);
    }
}

/* Only the end of em_r1_dm_huttobi(). Nothing leads here. */
void cEmBase::em_r1_dm_huttobi_s()
{
    VEC slide;
    VEC move;
    VEC turn;
    MTX mat;

    switch (rno2) {
    case 0: /* does nothing */
        rno2++;
        /* fall through */
    case 1: /* does nothing */
        rno2++;
        /* fall through */
    case 2: /* hits the ground */
        timer1 = 0;
        emBaseFlg &= ~EMBASEFLG_NO_PUSH;
        motion.setMotion(motionPtr, MOT_DM_HUTTOBI_END, NULL, 0, sequencePtr, MOT_DM_HUTTOBI_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        ang[1] = Muki_plus_y(pos, dm.pos, 0.0f, PI);
        rno2++;
        /* fall through */
    case 3:
        if (dm.atk.type != cPl::CPL_ATK_TYPE_SP)
            setDmCnt(2);
        emBaseFlgDm |= DMFLG_DOWN_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.9f;
        break;
    case 4: /* bounces */
        motion.setMotion(motionPtr, MOT_DM_BOUND_AO, NULL, 0, sequencePtr, MOT_DM_BOUND_AO, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        effect_sys.emi_set(EFF_COM_BOUND, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        rno2++;
        /* fall through */
    case 5: /* slides until it is slow enough, then lies there */
        if (dm.atk.type != cPl::CPL_ATK_TYPE_SP)
            setDmCnt(2);
        emBaseFlgDm |= DMFLG_DOWN_AO;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if ((emBaseFlg & EMBASEFLG_GROUND) && fabsf(dmMove[2]) < 1.5f)
            setRno01(R0_DAMAGE, R1_DM_DOWN_AO);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.98f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    timer1++;
    if ((emBaseFlgDm & DMFLG_HUTTOBI) && (emBaseFlg & EMBASEFLG_WALL_HIT) && timer1 > 10) {
        emBaseFlgDm &= ~DMFLG_HUTTOBI;
        setRno01(R0_DAMAGE, R1_DM_KABE_DOWN);
    }
}

/* Knocked away, spinning. */
void cEmBase::em_r1_dm_kaiten_huttobi()
{
    VEC slide;
    VEC move;
    VEC turn;
    MTX mat;

    switch (rno2) {
    case 0: /* begins to fly */
        timer1 = 0;
        motion.setMotion(motionPtr, MOT_DM_KAITEN_START, NULL, 0, sequencePtr, MOT_DM_KAITEN_START, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        if (!(emBaseFlg & EMBASEFLG_NO_PUSH)) {
            if (dieTime == 0 && dm.atk.attr == ATK_CK_WORK::ATK_ATTR_NONE)
                effect_sys.emi_set(EFF_COM_HIT, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            if (GameRnd() & 0x40)
                effect_sys.emi_set(EFF_DM_UKI, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        rno2++;
        /* fall through */
    case 1:
        setDmCnt(2);
        em_r1_dm_hinotama_eff_ctrl();
        emBaseFlgDm |= DMFLG_HUTTOBI;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        if (emflg & EMFLG_DIE_EVENT)
            dmMove[2] *= 0.97f;
        else
            dmMove[2] *= 0.95f;
        break;
    case 2: /* flies on */
        motion.setMotion(motionPtr, MOT_DM_KAITEN_LOOP, NULL, 0, sequencePtr, MOT_DM_KAITEN_LOOP, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 3: /* flies until it is on the ground and slow enough */
        setDmCnt(5);
        emBaseFlgDm |= DMFLG_HUTTOBI;
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        if (speedY < 0.0f) {
            f32 limit = 1.5f;
            if (!(emflg & EMFLG_DIE_EVENT))
                limit = 0.8f;
            if ((emBaseFlg & EMBASEFLG_GROUND) && fabsf(dmMove[2]) < limit)
                rno2++;
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        if (emflg & EMFLG_DIE_EVENT)
            dmMove[2] *= 0.97f;
        else
            dmMove[2] *= 0.93f;
        break;
    case 4: /* hits the ground */
        emBaseFlg &= ~EMBASEFLG_NO_PUSH;
        motion.setMotion(motionPtr, MOT_DM_KAITEN_END, NULL, 0, sequencePtr, MOT_DM_KAITEN_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 5:
        if (dm.atk.type != cPl::CPL_ATK_TYPE_SP)
            setDmCnt(2);
        emBaseFlgDm |= DMFLG_DOWN_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        break;
    case 6: /* bounces */
        effect_sys.eff_del(EFF_DM_KAITEN, cEFF_SYSTEM::EFF_KIND_0, partsMat(getPartsPtr(PARTS_HEAD)), this, 0);
        motion.setMotion(motionPtr, MOT_DM_BOUND_AO, NULL, 0, sequencePtr, MOT_DM_BOUND_AO, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 7: /* at the end of the motion lies there */
        if (dm.atk.type != cPl::CPL_ATK_TYPE_SP)
            setDmCnt(2);
        emBaseFlgDm |= DMFLG_DOWN_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_DAMAGE, R1_DM_DOWN_AO);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        if (emflg & EMFLG_DIE_EVENT)
            dmMove[2] *= 0.98f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    timer1++;
    if ((emBaseFlgDm & DMFLG_HUTTOBI) && (emBaseFlg & EMBASEFLG_WALL_HIT) && timer1 > 10) {
        emBaseFlgDm &= ~DMFLG_HUTTOBI;
        setRno01(R0_DAMAGE, R1_DM_KABE_DOWN);
    }
}

/* Has hit a wall in flight and sinks down. */
void cEmBase::em_r1_dm_kabe_down()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* hits the wall */
        emBaseFlg &= ~EMBASEFLG_NO_PUSH;
        motion.setMotion(motionPtr, MOT_DM_DOWN, NULL, 0, sequencePtr, MOT_DM_DOWN, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        emBaseFlg |= EMBASEFLG_FIXED;
        effect_sys.emi_set(EFF_COM_KABE, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        setDmCnt(20);
        rno2++;
        /* fall through */
    case 1: /* sinks down, then lies on its face */
        guardWait = 60;
        emBaseFlgDm |= DMFLG_COLLAPSE;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            emBaseFlg &= ~EMBASEFLG_FIXED;
            setRno01(R0_DAMAGE, R1_DM_DOWN_UTU);
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* An attack makes it collapse on the spot (ATK_KIND_DOWN, and most hits that kill it). */
void cEmBase::em_r1_dm_down()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* begins to collapse, with one of two motions */
        timer = GameRnd() & 1;
        switch (timer) {
        case 0:
            motion.setMotion(motionPtr, MOT_DM_DOWN, NULL, 0, sequencePtr, MOT_DM_DOWN, 0.0f, 0.0f,
                             defMotFlg | MOT_FLG_DEFAULT);
            break;
        case 1:
            motion.setMotion(motionPtr, MOT_DM_DOWN_2, NULL, 0, sequencePtr, MOT_DM_DOWN_2, 0.0f, 0.0f,
                             defMotFlg | MOT_FLG_DEFAULT);
            break;
        }
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        rno2++;
        if (dmRepeat)
            timer2 = 0;
        /* fall through */
    case 1: /* collapses; with dmRepeat starts again after ten frames; then lies on its face */
        if (dmRepeat && ++timer2 > 10) {
            int no = GameRnd() & 3;
            switch (no) {
            case 0:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            }
            dmZmove *= 0.1f;
            rno2 = 0;
            dmRepeat--;
        }
        guardWait = 60;
        emBaseFlgDm |= DMFLG_COLLAPSE;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            emBaseFlg &= ~EMBASEFLG_FIXED;
            setRno01(R0_DAMAGE, R1_DM_DOWN_UTU);
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Lies face down. All that ends on the face leads here. */
void cEmBase::em_r1_dm_down_utu()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* lies on its face */
        motion.setMotion(motionPtr, MOT_DM_LIE_UTU, NULL, 0, sequencePtr, MOT_DM_LIE_UTU, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        timer = GameRnd() % 10 + 3;
        rno2++;
        /* fall through */
    case 1: /* lies for 4 to 13 rounds of the motion and gets up; a dead one begins to fade after the first */
        setDmCnt(1);
        emBaseFlgDm |= DMFLG_LIE | DMFLG_LIE_UTU;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                if (--timer < 0)
                    setRno01(R0_DAMAGE, R1_DM_DOWN_UTU_OKI);
            } else {
                emflg |= EMFLG_DIE;
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Gets up from its face. */
void cEmBase::em_r1_dm_down_utu_oki()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* begins to get up; cannot be hit for 40 frames */
        motion.setMotion(motionPtr, MOT_DM_UTU_OKI, NULL, 0, sequencePtr, MOT_DM_UTU_OKI, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        setDmCnt(40);
        /* fall through */
    case 1:
        emBaseFlgDm |= DMFLG_OKI;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_MOVE);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Lies face up. All that ends on the back leads here. */
void cEmBase::em_r1_dm_down_ao()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* lies on its back */
        motion.setMotion(motionPtr, MOT_DM_LIE_AO, NULL, 0, sequencePtr, MOT_DM_LIE_AO, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        timer = GameRnd() % 10 + 3;
        rno2++;
        /* fall through */
    case 1: /* lies for 4 to 13 rounds of the motion and gets up; a dead one begins to fade after the first */
        setDmCnt(1);
        emBaseFlgDm |= DMFLG_LIE | DMFLG_LIE_AO;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                if (--timer < 0)
                    setRno01(R0_DAMAGE, R1_DM_DOWN_AO_OKI);
            } else {
                emflg |= EMFLG_DIE;
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Gets up from its back. */
void cEmBase::em_r1_dm_down_ao_oki()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* begins to get up; cannot be hit for 40 frames */
        motion.setMotion(motionPtr, MOT_DM_AO_OKI, NULL, 0, sequencePtr, MOT_DM_AO_OKI, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        setDmCnt(40);
        /* fall through */
    case 1:
        emBaseFlgDm |= DMFLG_OKI;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_MOVE);
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Staggers from a hit in the back; from the third hit of a combo on, turns round instead (em_r1_dm_noke). */
void cEmBase::em_r1_dm_back()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_DM_BACK, NULL, 0, sequencePtr, MOT_DM_BACK, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        rno2++;
        if (dmRepeat)
            timer2 = 0;
        /* fall through */
    case 1: /* staggers; with dmRepeat starts again after ten frames; then walks on, is stunned or falls dead */
        if (dmRepeat && ++timer2 > 10) {
            int no = GameRnd() & 3;
            switch (no) {
            case 0:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            }
            dmZmove *= 0.1f;
            rno2 = 0;
            dmRepeat--;
        }
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                if (emBaseFlg & EMBASEFLG_PIYO) {
                    emBaseFlg &= ~EMBASEFLG_PIYO;
                    setRno01(R0_DAMAGE, R1_DM_PIYO);
                } else {
                    setRno01(R0_MOVE, R1_MOVE);
                }
            } else if (GameRnd() & 1) {
                setRno01(R0_DAMAGE, R1_DM_HUTTOBI);
            } else {
                setRno01(R0_DAMAGE, R1_DM_DOWN);
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        break;
    }
}

/* The attacker pulls it in (ATK_KIND_HIKIYOSE). */
void cEmBase::em_r1_dm_hikiyose()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;
    f32 dist;

    switch (rno2) {
    case 0: /* begins to fly; looks for the attacker, by uniqueId when it is not the player */
        motion.setMotion(motionPtr, MOT_DM_FLY, NULL, 0, sequencePtr, MOT_DM_FLY, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        if (dm.emflg & EMFLG_PL) {
            dmAngY = Muki_plus_y(pos, PlCtrl.pPl->pos, 0.0f, PI);
            copyVec(dm.pos, PlCtrl.pPl->pos);
        } else {
            int isFound = 0;
            for (u32 i = 0; i < EmCtrl.actGroupNum; i++) {
                cEmGroupInfo::EM_GROUP_INFO *actGroup = EmCtrl.actGroup[i];
                for (u32 j = 0; j < actGroup->infoNum; j++) {
                    if (actGroup->info[j].emId == dm.uniqueId) {
                        if (actGroup->info[j].em) {
                            dmAngY = Muki_plus_y(pos, actGroup->info[j].em->pos, 0.0f, PI);
                            copyVec(dm.pos, actGroup->info[j].em->pos);
                        }
                        isFound = 1;
                        break;
                    }
                }
                if (isFound == 1)
                    break;
            }
        }
        capVu0LengthAB(dm.pos, pos); /* not used */
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = 2.0f;
        dmMove[3] = 1.0f;
        dmZmove = 0.0f;
        timer = 0;
        timer1 = GameRnd(); /* not used */
        rno2++;
        /* fall through */
    case 1: /* flies to the attacker, until it is near or 40 frames have passed */
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        timer++;
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dist = capVu0LengthAB(dm.pos, pos);
        if (timer > 40 || dist < 20.0f) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                if (emBaseFlg & EMBASEFLG_PIYO) {
                    emBaseFlg &= ~EMBASEFLG_PIYO;
                    setRno01(R0_DAMAGE, R1_DM_PIYO);
                } else {
                    setRno01(R0_DAMAGE, R1_DM_HIZA_TUKI_START);
                }
            } else {
                setRno01(R0_DAMAGE, R1_DM_DOWN);
            }
        }
        break;
    case 2: /* never reached */
        motion.setMotion(motionPtr, MOT_DM_BOUND_AO, NULL, 0, sequencePtr, MOT_DM_BOUND_AO, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 3:
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                if (emBaseFlg & EMBASEFLG_PIYO) {
                    emBaseFlg &= ~EMBASEFLG_PIYO;
                    setRno01(R0_DAMAGE, R1_DM_PIYO);
                } else {
                    setRno01(R0_DAMAGE, R1_DM_HIZA_TUKI_END);
                }
            } else if (GameRnd() & 1) {
                setRno01(R0_DAMAGE, R1_DM_HUTTOBI);
            } else {
                setRno01(R0_DAMAGE, R1_DM_DOWN);
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Impaled (ATK_KIND_KUSI). */
void cEmBase::em_r1_dm_kusi()
{
    VEC move;
    VEC turn;
    VEC slide;
    MTX mat;
    VEC fallMove;
    VEC fallTurn;

    emBaseFlgDm |= DMFLG_KUSI;
    switch (rno2) {
    case 0: /* hangs a little above the ground */
        motion.setMotion(motionPtr, MOT_DM_BACK, NULL, 0, sequencePtr, MOT_DM_BACK, 12.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_STOP);
        timer = 0;
        timer1 = 60;
        timer2 = 1;
        speedY = 0.0f;
        gravity = 0.0f;
        pos[1] += GameRand_set_sp0_1() * 5.0f + 5.0f;
        rno2++;
        /* fall through */
    case 1: /* for 60 frames */
        emBaseFlgDm |= DMFLG_KUSI;
        motion.moveMotion();
        if (--timer1 <= 0)
            rno2++;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* comes free and sinks to the ground */
        speedY = -0.3f;
        gravity = 0.0f;
        motion.setMotion(motionPtr, MOT_DM_BACK, NULL, 0, sequencePtr, MOT_DM_BACK, 12.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 3: /* staggers, then walks on or falls dead */
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                setRno01(R0_MOVE, R1_MOVE);
            } else {
                setRno01(R0_DAMAGE, R1_DM_DOWN);
            }
        }
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(fallMove, fallTurn, false);
        motion.addNullMove(fallMove, fallTurn);
        break;
    }
}

/* Stumbles towards the attacker (ATK_KIND_HIKIYOSE2). */
void cEmBase::em_r1_dm_hikiyose2()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_DM_BACK, NULL, 0, sequencePtr, MOT_DM_BACK, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        rno2++;
        /* fall through */
    case 1: /* stumbles, then walks on, is stunned or falls dead */
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                if (emBaseFlg & EMBASEFLG_PIYO) {
                    emBaseFlg &= ~EMBASEFLG_PIYO;
                    setRno01(R0_DAMAGE, R1_DM_PIYO);
                } else {
                    setRno01(R0_MOVE, R1_MOVE);
                }
            } else if (GameRnd() & 1) {
                setRno01(R0_DAMAGE, R1_DM_HUTTOBI);
            } else {
                setRno01(R0_DAMAGE, R1_DM_DOWN);
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        break;
    }
}

/* Somebody holds it and drains its health (setSuitori). */
void cEmBase::em_r1_dm_suitori()
{
    VEC move;
    VEC turn;

    setDmCnt(1);
    switch (rno2) {
    case 0: /* stands still in one frame of the motion */
        motion.setMotion(motionPtr, MOT_DM_BACK, NULL, 0, sequencePtr, MOT_DM_BACK, 12.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_STOP);
        rno2++;
        /* fall through */
    case 1: /* loses one point of health per frame until it is let go (onMatFlag); an ally keeps the last one */
        motion.moveMotion();
        if (emflg & EMFLG_FRIEND) {
            if (hp > 1)
                lifeDownSet(1);
        } else {
            lifeDownSet(1);
        }
        if (onMatFlag) {
            if (*onMatFlag == 0) {
                suitoriEndSet();
                dmZmove = 0.0f;
                if (!(emflg & EMFLG_DIE_EVENT))
                    setRno01(R0_DAMAGE, R1_DM_HIZA_TUKI_START);
                else
                    setRno01(R0_DAMAGE, R1_DM_DOWN);
            }
        } else {
            suitoriEndSet();
            setRno01(R0_DAMAGE, R1_DM_DOWN);
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Sticks to a snowball (setYukidama). */
void cEmBase::em_r1_dm_yukidama()
{
    setDmCnt(10);
    switch (rno2) {
    case 0: /* stands still in one frame of the motion */
        motion.setMotion(motionPtr, MOT_DM_FLY, NULL, 0, sequencePtr, MOT_DM_FLY, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_STOP);
        rno2++;
        /* fall through */
    case 1: /* until the snowball is gone, then flies up */
        motion.moveMotion();
        if (!onMatFlag || *onMatFlag == 0) {
            yukidamaEndSet();
            speedY = 2.0f;
            gravity = 0.1f;
            setRno01(R0_DAMAGE, R1_DM_UKI_UTU_START);
        }
        break;
    }
}

/* Hit by the special attack RYUHA_MEGUMI (ATK_KIND_MEGUMI). */
void cEmBase::em_r1_dm_megumi()
{
    VEC move;
    VEC turn;

    setDmCnt(2);
    switch (rno2) {
    case 0: /* stands still in one frame of the motion, with the effect */
        motion.setMotion(motionPtr, MOT_DM_BACK, NULL, 0, sequencePtr, MOT_DM_BACK, 12.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_ROOT_MOVE | _Motion::FLAG_STOP);
        timer = 0;
        timer1 = 60;
        timer2 = 0;
        emBaseFlg |= EMBASEFLG_NO_FADE;
        effect_sys.emi_set(EFF_DM_MEGUMI, pos, NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        rno2++;
        /* fall through */
    case 1: /* turns round and round; after 60 frames fades away and is removed */
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        timer++;
        if (timer % 35 == 0)
            SndSE.seReq3D(PlCtrl.pPl->get_ryuhaBankNo2(RYUHA_MEGUMI), 2, pos, 0, 0, 0, 0);
        ang[1] = Adjust_theta(ang[1] - 0.4f);
        if (timer > timer1) {
            alpha--;
            if (alpha == 0) {
                rno2++;
                emflg |= EMFLG_DIE;
                if (timer2 == 0)
                    timer2 = 1;
            }
        }
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Staggers from an ordinary hit. */
void cEmBase::em_r1_dm_noke()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: { /* begins to stagger, with one of two motions */
        switch (GameRnd() & 1) {
        case 0:
            motion.setMotion(motionPtr, MOT_DM_NOKE, NULL, 0, sequencePtr, MOT_DM_NOKE, 0.0f, 0.0f,
                             defMotFlg | MOT_FLG_DEFAULT);
            break;
        case 1:
            motion.setMotion(motionPtr, MOT_DM_NOKE_2, NULL, 0, sequencePtr, MOT_DM_NOKE_2, 0.0f, 0.0f,
                             defMotFlg | MOT_FLG_DEFAULT);
            break;
        }
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer1 = 1; /* 1 = may guard again before the end */
        if ((emBaseFlgDmOld & (DMFLG_KNEEL | DMFLG_KNEEL_WAIT)) || (emBaseFlgDmOld & (DMFLG_SIT | DMFLG_SIT_WAIT)))
            timer1 = 0;
        em_original();
        rno2++;
        if (dmRepeat)
            timer2 = 0;
    }
        /* fall through */
    case 1: /* staggers; with dmRepeat starts again after ten frames; may raise its guard; at the end walks on, is stunned or falls dead */
        if (dmRepeat && ++timer2 > 10) {
            int no = GameRnd() & 3;
            switch (no) {
            case 0:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            }
            dmZmove *= 0.1f;
            rno2 = 0;
            dmRepeat--;
        }
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (dmCnt == 0 && timer1 == 1 && (emBaseFlg & EMBASEFLG_TARGET_PL) && guardWait == 0
            && (Game.get_pRoom()->gameNonStopCnt & 3) == 0) {
            int add = devilTimer > 0 ? 3 : 0;
            if ((PlCtrl.pPl->plStatus & PL_STATUS_ATTACK) && (int)(GameRnd() % 10) < emExt->dmGuardRate + add)
                setRno01(R0_MOVE, R1_GUARD);
        }
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                if (emBaseFlg & EMBASEFLG_PIYO) {
                    emBaseFlg &= ~EMBASEFLG_PIYO;
                    setRno01(R0_DAMAGE, R1_DM_PIYO);
                } else {
                    setRno01(R0_MOVE, R1_MOVE);
                }
            } else if (GameRnd() & 1) {
                setRno01(R0_DAMAGE, R1_DM_HUTTOBI);
            } else {
                setRno01(R0_DAMAGE, R1_DM_DOWN);
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        break;
    }
}

/* Staggers from a heavy attack (POWER_HEAVY). */
void cEmBase::em_r1_dm_noke_big()
{
    MTX mat;
    VEC slide;

    switch (rno2) {
    case 0: { /* begins to stagger, with one of two motions */
        switch (GameRnd() & 1) {
        case 0:
            motion.setMotion(motionPtr, MOT_DM_NOKE_BIG, NULL, 0, sequencePtr, MOT_DM_NOKE_BIG, (int)(GameRnd() % 5),
                             0.0f, defMotFlg | MOT_FLG_DEFAULT);
            break;
        case 1:
            motion.setMotion(motionPtr, MOT_DM_NOKE_BIG_2, NULL, 0, sequencePtr, MOT_DM_NOKE_BIG_2,
                             (int)(GameRnd() % 5), 0.0f, defMotFlg | MOT_FLG_DEFAULT);
            break;
        }
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer = 0;
        timer1 = 1; /* 1 = may guard again before the end */
        if ((emBaseFlgDmOld & (DMFLG_KNEEL | DMFLG_KNEEL_WAIT)) || (emBaseFlgDmOld & (DMFLG_SIT | DMFLG_SIT_WAIT)))
            timer1 = 0;
        em_original();
        rno2++;
        if (dmRepeat)
            timer2 = 0;
    }
        /* fall through */
    case 1: { /* staggers, with dust or water at its feet while it is fast. A general may raise his guard; at the end it
                 walks on, is stunned or falls dead */
        if (dmRepeat && ++timer2 > 10) {
            int no = GameRnd() & 3;
            switch (no) {
            case 0:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            }
            dmZmove *= 0.1f;
            rno2 = 0;
            dmRepeat--;
        }
        if (dmMove[2] > 1.0f) {
            f32 (*partsPos)[4];
            if (timer % 3 == 0) {
                partsPos = getPartsPtr(PARTS_FOOT_R)->getWMat2();
                if (floorFlag & FLOOR_WATER) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    VEC effPos;
                    effPos[0] = partsPos[3][0];
                    effPos[1] = y;
                    effPos[2] = partsPos[3][2];
                    effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else if (effect_sys.emLefEffCall(0, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
                    effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), partsPos[3], NULL, NULL, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
            }
            if (timer % 3 == 0) {
                partsPos = getPartsPtr(PARTS_FOOT_L)->getWMat2();
                if (floorFlag & FLOOR_WATER) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    VEC effPos;
                    effPos[0] = partsPos[3][0];
                    effPos[1] = y;
                    effPos[2] = partsPos[3][2];
                    effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else if (effect_sys.emLefEffCall(0, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
                    effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), partsPos[3], NULL, NULL, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
            }
        }
        timer++;
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (dmCnt == 0 && timer1 == 1 && busyouCk(0) && (emBaseFlg & EMBASEFLG_TARGET_PL) && guardWait == 0
            && (Game.get_pRoom()->gameNonStopCnt & 3) == 0) {
            int add = devilTimer > 0 ? 3 : 0;
            if ((PlCtrl.pPl->plStatus & PL_STATUS_ATTACK) && (int)(GameRnd() % 10) < emExt->dmGuardRate + add)
                setRno01(R0_MOVE, R1_GUARD);
        }
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                if (emBaseFlg & EMBASEFLG_PIYO) {
                    emBaseFlg &= ~EMBASEFLG_PIYO;
                    setRno01(R0_DAMAGE, R1_DM_PIYO);
                } else {
                    setRno01(R0_MOVE, R1_MOVE);
                }
            } else if (GameRnd() & 1) {
                if (GameRnd() & 1)
                    setRno01(R0_DAMAGE, R1_DM_HUTTOBI);
                else
                    setRno01(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI);
            } else {
                setRno01(R0_DAMAGE, R1_DM_DOWN);
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        break;
    }
    }
}

/* Staggers from a heavy attack, chosen at random instead of em_r1_dm_noke_big(): flies back, lands on its feet and staggers. */
void cEmBase::em_r1_dm_noke_big_yoroke()
{
    MTX mat;
    VEC slide;
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0: /* begins to stagger */
        motion.setMotion(motionPtr, MOT_DM_YOROKE_START, NULL, 0, sequencePtr, MOT_DM_YOROKE_START,
                         (int)(GameRnd() % 5), 0.0f, defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer = 0;
        em_original();
        rno2++;
        if (dmRepeat)
            timer2 = 0;
        /* fall through */
    case 1: /* staggers, with dust or water at its feet; with dmRepeat starts again after ten frames */
        if (dmRepeat && ++timer2 > 10) {
            int no = GameRnd() & 3;
            switch (no) {
            case 0:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_ARM_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PARTS_LEG_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            }
            dmZmove *= 0.1f;
            rno2 = 0;
            dmRepeat--;
        }
        setDmCnt(1);
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (dmMove[2] > 1.0f) {
            f32 (*partsPos)[4];
            if (timer % 3 == 0) {
                partsPos = getPartsPtr(PARTS_FOOT_R)->getWMat2();
                if (floorFlag & FLOOR_WATER) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    VEC effPos;
                    effPos[0] = partsPos[3][0];
                    effPos[1] = y;
                    effPos[2] = partsPos[3][2];
                    effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else if (effect_sys.emLefEffCall(0, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
                    effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), partsPos[3], NULL, NULL, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
            }
            if (timer % 3 == 0) {
                partsPos = getPartsPtr(PARTS_FOOT_L)->getWMat2();
                if (floorFlag & FLOOR_WATER) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    VEC effPos;
                    effPos[0] = partsPos[3][0];
                    effPos[1] = y;
                    effPos[2] = partsPos[3][2];
                    effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else if (effect_sys.emLefEffCall(0, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
                    effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), partsPos[3], NULL, NULL, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
            }
        }
        timer++;
        if (motion.moveMotion())
            rno2++;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, ang[1]);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.8f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    case 2: /* flies back, bent over */
        motion.setMotion(motionPtr, MOT_DM_YOROKE_LOOP, NULL, 0, sequencePtr, MOT_DM_YOROKE_LOOP, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        timer = 0;
        rno2++;
        /* fall through */
    case 3: /* flies until it is slow enough */
        setDmCnt(1);
        emBaseFlgDm |= DMFLG_LOW;
        if (get_motStopTimer())
            break;
        if (dmMove[2] > 1.0f) {
            f32 (*partsPos)[4];
            if (timer % 3 == 0) {
                partsPos = getPartsPtr(PARTS_FOOT_R)->getWMat2();
                if (floorFlag & FLOOR_WATER) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    VEC effPos;
                    effPos[0] = partsPos[3][0];
                    effPos[1] = y;
                    effPos[2] = partsPos[3][2];
                    effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else if (effect_sys.emLefEffCall(0, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
                    effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), partsPos[3], NULL, NULL, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
            }
            if (timer % 3 == 0) {
                partsPos = getPartsPtr(PARTS_FOOT_L)->getWMat2();
                if (floorFlag & FLOOR_WATER) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    VEC effPos;
                    effPos[0] = partsPos[3][0];
                    effPos[1] = y;
                    effPos[2] = partsPos[3][2];
                    effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else if (effect_sys.emLefEffCall(0, floorFlag) != cEFF_SYSTEM::EFF_NONE) {
                    effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), partsPos[3], NULL, NULL, this, 0,
                                       cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
            }
        } else {
            rno2++;
        }
        timer++;
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        break;
    case 4: /* lands on its feet and staggers */
        motion.setMotion(motionPtr, MOT_DM_YOROKE_END, NULL, 0, sequencePtr, MOT_DM_YOROKE_END, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 5: /* at the end of the motion walks on, is stunned or falls dead */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                if (emBaseFlg & EMBASEFLG_PIYO) {
                    emBaseFlg &= ~EMBASEFLG_PIYO;
                    setRno01(R0_DAMAGE, R1_DM_PIYO);
                } else {
                    setRno01(R0_MOVE, R1_MOVE);
                }
            } else if (GameRnd() & 1) {
                if (GameRnd() & 1)
                    setRno01(R0_DAMAGE, R1_DM_HUTTOBI);
                else
                    setRno01(R0_DAMAGE, R1_DM_KAITEN_HUTTOBI);
            } else {
                setRno01(R0_DAMAGE, R1_DM_DOWN);
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

/* Its guard has blocked an attack. Nothing leads here; em_r1_dm_hajiki_r() is used instead. */
void cEmBase::em_r1_dm_hajiki_l()
{
    VEC slide;
    MTX mat;

    switch (rno2) {
    case 0: { /* blocks the attack, which pushes it back */
        motion.setMotion(motionPtr, mot_no_ret_g_hajiki_l(), NULL, 0, sequencePtr, mot_no_ret_g_hajiki_l(), 0.0f,
                         30.0f, defMotFlg | MOT_FLG_DEFAULT);
        effect_sys.emi_set(EFF_COM_GUARD, getPartsPtr(PARTS_HEAD)->getWMat2()[3], NULL, NULL, this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dm.atk.power * 0.02f;
        if (dmMove[2] > 5.0f)
            dmMove[2] = 5.0f;
        dmMove[3] = 1.0f;
        call_GuardSE();
        int rate = 5;
        if (nameId != -1)
            rate = 2;
        if (GameRnd() % rate == 0)
            call_GuardVoice();
        else
            setKakare();
        rno2++;
    }
        /* fall through */
    case 1: { /* at the end of the motion guards on, but a general may attack or jump away from the player */
        emBaseFlg |= EMBASEFLG_GUARD;
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            setRno01(R0_MOVE, R1_GUARD);
            if (busyouCk(1) && (emBaseFlg & EMBASEFLG_TARGET_PL)) {
                switch (dm.atk.type) {
                case cPl::CPL_ATK_TYPE_L:
                case cPl::CPL_ATK_TYPE_FIRE_SHOT:
                    switch (dm.atk.no) { /* the later the attack in the combo, the more often the general attacks */
                    case 5:
                        if (GameRnd() > 240) {
                            setRno01(R0_MOVE, R1_B_ATK01);
                        } else if (GameRnd() > 150) {
                            VEC jump = {0.0f, 0.0f, 30.0f, 1.0f};
                            sceVu0UnitMatrix(mat);
                            sceVu0RotMatrixY(mat, mat, dm.ang);
                            capVu0ApplyMatrixXYZ(slide, mat, jump);
                            capVu0AddVectorXYZ(slide, pos, slide);
                            set_moveXZ_jumping(pos, slide);
                            setRno01(R0_MOVE, R1_JUMP_UP);
                        }
                        break;
                    case 6:
                        if (GameRnd() > 200)
                            setRno01(R0_MOVE, R1_B_ATK01);
                        break;
                    case 7:
                        setRno01(R0_MOVE, R1_B_ATK01);
                        break;
                    case 8:
                        setDmCnt(10);
                        setRno01(R0_MOVE, R1_B_ATK01);
                        break;
                    default:
                        if (GameRnd() > 150) {
                            VEC jump = {0.0f, 0.0f, 30.0f, 1.0f};
                            sceVu0UnitMatrix(mat);
                            sceVu0RotMatrixY(mat, mat, dm.ang);
                            capVu0ApplyMatrixXYZ(slide, mat, jump);
                            capVu0AddVectorXYZ(slide, pos, slide);
                            set_moveXZ_jumping(pos, slide);
                            setRno01(R0_MOVE, R1_JUMP_UP);
                        }
                        break;
                    }
                    break;
                case cPl::CPL_ATK_TYPE_JUMP_L:
                    if (GameRnd() > 200)
                        setRno01(R0_MOVE, R1_B_ATK01);
                    break;
                case cPl::CPL_ATK_TYPE_JUMP_H:
                    if (GameRnd() > 200)
                        setRno01(R0_MOVE, R1_B_ATK01);
                    break;
                case cPl::CPL_ATK_TYPE_RYUHA0:
                case cPl::CPL_ATK_TYPE_RYUHA1:
                case cPl::CPL_ATK_TYPE_RYUHA2:
                case cPl::CPL_ATK_TYPE_RYUHA3:
                case cPl::CPL_ATK_TYPE_RYUHA4:
                case cPl::CPL_ATK_TYPE_RYUHA5:
                case cPl::CPL_ATK_TYPE_RYUHA6:
                case cPl::CPL_ATK_TYPE_RYUHA7:
                case cPl::CPL_ATK_TYPE_RYUHA8:
                case cPl::CPL_ATK_TYPE_RYUHA9:
                    if (guardCnt > 3 && GameRnd() > 200)
                        setRno01(R0_MOVE, R1_B_ATK01);
                    break;
                case cPl::CPL_ATK_TYPE_SP:
                case cPl::CPL_ATK_TYPE_GUARD_HAJIKI:
                case cPl::CPL_ATK_TYPE_UMA:
                    break;
                default:
                    if (dm.atk.no > 7)
                        setRno01(R0_MOVE, R1_B_ATK01);
                    break;
                }
            }
        }
        VEC move;
        VEC turn;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dm.ang);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* Its guard has blocked an attack (guard_move). */
void cEmBase::em_r1_dm_hajiki_r()
{
    VEC slide;
    MTX mat;

    switch (rno2) {
    case 0: { /* blocks the attack, which pushes it back */
        motion.setMotion(motionPtr, mot_no_ret_g_hajiki_r(), NULL, 0, sequencePtr, mot_no_ret_g_hajiki_r(), 0.0f,
                         30.0f, defMotFlg | MOT_FLG_DEFAULT);
        effect_sys.emi_set(EFF_COM_GUARD, getPartsPtr(PARTS_HEAD)->getWMat2()[3], NULL, NULL, this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dm.atk.power * 0.02f;
        if (dmMove[2] > 5.0f)
            dmMove[2] = 5.0f;
        dmMove[3] = 1.0f;
        call_GuardSE();
        int rate = 5;
        if (nameId != -1)
            rate = 2;
        if (GameRnd() % rate == 0)
            call_GuardVoice();
        else
            setKakare();
        timer = 0;
        rno2++;
    }
        /* fall through */
    case 1: { /* at the end of the motion guards on, but a general may attack or jump away from the player */
        emBaseFlg |= EMBASEFLG_GUARD;
        if (get_motStopTimer())
            break;
        timer++;
        if (motion.moveMotion()) {
            setRno01(R0_MOVE, R1_GUARD);
            if (busyouCk(1) && (emBaseFlg & EMBASEFLG_TARGET_PL)) {
                switch (dm.atk.type) {
                case cPl::CPL_ATK_TYPE_L:
                case cPl::CPL_ATK_TYPE_FIRE_SHOT:
                    switch (dm.atk.no) { /* the later the attack in the combo, the more often the general attacks */
                    case 5:
                        if (GameRnd() > 240) {
                            setRno01(R0_MOVE, R1_B_ATK01);
                        } else if (GameRnd() > 150) {
                            VEC jump = {0.0f, 0.0f, 30.0f, 1.0f};
                            sceVu0UnitMatrix(mat);
                            sceVu0RotMatrixY(mat, mat, dm.ang);
                            capVu0ApplyMatrixXYZ(slide, mat, jump);
                            capVu0AddVectorXYZ(slide, pos, slide);
                            set_moveXZ_jumping(pos, slide);
                            setRno01(R0_MOVE, R1_JUMP_UP);
                        }
                        break;
                    case 6:
                        if (GameRnd() > 200)
                            setRno01(R0_MOVE, R1_B_ATK01);
                        break;
                    case 7:
                        setRno01(R0_MOVE, R1_B_ATK01);
                        break;
                    case 8:
                        setDmCnt(10);
                        setRno01(R0_MOVE, R1_B_ATK01);
                        break;
                    default:
                        if (GameRnd() > 150) {
                            VEC jump = {0.0f, 0.0f, 30.0f, 1.0f};
                            sceVu0UnitMatrix(mat);
                            sceVu0RotMatrixY(mat, mat, dm.ang);
                            capVu0ApplyMatrixXYZ(slide, mat, jump);
                            capVu0AddVectorXYZ(slide, pos, slide);
                            set_moveXZ_jumping(pos, slide);
                            setRno01(R0_MOVE, R1_JUMP_UP);
                        }
                        break;
                    }
                    break;
                case cPl::CPL_ATK_TYPE_JUMP_L:
                    if (GameRnd() > 200)
                        setRno01(R0_MOVE, R1_B_ATK01);
                    break;
                case cPl::CPL_ATK_TYPE_JUMP_H:
                    if (GameRnd() > 200)
                        setRno01(R0_MOVE, R1_B_ATK01);
                    break;
                case cPl::CPL_ATK_TYPE_RYUHA0:
                case cPl::CPL_ATK_TYPE_RYUHA1:
                case cPl::CPL_ATK_TYPE_RYUHA2:
                case cPl::CPL_ATK_TYPE_RYUHA3:
                case cPl::CPL_ATK_TYPE_RYUHA4:
                case cPl::CPL_ATK_TYPE_RYUHA5:
                case cPl::CPL_ATK_TYPE_RYUHA6:
                case cPl::CPL_ATK_TYPE_RYUHA7:
                case cPl::CPL_ATK_TYPE_RYUHA8:
                case cPl::CPL_ATK_TYPE_RYUHA9:
                    if (guardCnt > 3 && GameRnd() > 200)
                        setRno01(R0_MOVE, R1_B_ATK01);
                    break;
                case cPl::CPL_ATK_TYPE_SP:
                case cPl::CPL_ATK_TYPE_GUARD_HAJIKI:
                case cPl::CPL_ATK_TYPE_UMA:
                    break;
                default:
                    if (dm.atk.no > 7)
                        setRno01(R0_MOVE, R1_B_ATK01);
                    break;
                }
            }
        }
        VEC move;
        VEC turn;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dm.ang);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* Its guard was broken (guard_move). */
void cEmBase::em_r1_dm_hajikare()
{
    VEC slide;
    MTX mat;

    switch (rno2) {
    case 0: { /* staggers back */
        motion.setMotion(motionPtr, mot_no_ret_g_hajikare(), NULL, 0, sequencePtr, mot_no_ret_g_hajikare(), 0.0f,
                         30.0f, defMotFlg | MOT_FLG_DEFAULT);
        f32 (*partsPos)[4] = getPartsPtr(PARTS_HEAD)->getWMat2();
        if (dm.atk.type != cPl::CPL_ATK_TYPE_GUARD_HAJIKI)
            effect_sys.emi_set(EFF_COM_GUARD, partsPos[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        dmMove[3] = 1.0f;
        call_GuardSE();
        int rate = 5;
        if (nameId != -1)
            rate = 2;
        if (GameRnd() % rate == 0) {
            if (voiceNo == VOICE_NO_COMMON)
                SndSE.seReq3D(voiceBank(), VOICE_NAME_HAJIKARE, pos, 0, 0, 0, 0);
            else
                SndSE.seReq3D(voiceBank(), voiceNo + VOICE_HAJIKARE, pos, 0, 0, 0, 0);
        }
        rno2++;
    }
        /* fall through */
    case 1: { /* at the end of the motion guards again, but a general may jump away from the player */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            setRno01(R0_MOVE, R1_GUARD);
            if (busyouCk(1) && (emBaseFlg & EMBASEFLG_TARGET_PL)) {
                if (GameRnd() > 150) {
                    VEC jump = {0.0f, 0.0f, 30.0f, 1.0f};
                    sceVu0UnitMatrix(mat);
                    sceVu0RotMatrixY(mat, mat, dm.ang);
                    capVu0ApplyMatrixXYZ(slide, mat, jump);
                    capVu0AddVectorXYZ(slide, pos, slide);
                    set_moveXZ_jumping(pos, slide);
                    setRno01(R0_MOVE, R1_JUMP_UP);
                }
            }
        }
        VEC move;
        VEC turn;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, dmAngY);
        capVu0ApplyMatrixXYZ(slide, mat, dmMove);
        capVu0AddVectorXYZ(pos, pos, slide);
        dmMove[2] *= 0.7f;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* Jumps to the position given to set_moveXZ_jumping(). */
void cEmBase::em_r1_move_jump_up()
{
    emBaseFlg2 |= EMBASEFLG2_JUMP;
    switch (rno2) {
    case 0: /* leaves the ground; cannot be hit for 20 frames */
        motion.setMotion(motionPtr, MOT_JUMP_UP, NULL, 0, sequencePtr, MOT_JUMP_UP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        speedY = jumpSpeed;
        gravity = gravityDef;
        setDmCnt(20);
        /* fall through */
    case 1: /* on the way up */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            rno2++;
        break;
    case 2: /* at the top */
        motion.setMotion(motionPtr, MOT_JUMP_TOP, NULL, 0, sequencePtr, MOT_JUMP_TOP, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        /* fall through */
    case 3:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_JUMP_DOWN);
        break;
    }
}

/* In the air, falls as in a jump: a general who recovers after a hit, or a ninja who stops flying or comes back after the
   trick with the wooden log. */
void cEmBase::em_r1_move_jump_top()
{
    emBaseFlg2 |= EMBASEFLG2_JUMP;
    switch (rno2) {
    case 0: /* a little up again */
        motion.setMotion(motionPtr, MOT_JUMP_TOP, NULL, 0, sequencePtr, MOT_JUMP_TOP, 8.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        speedY = 1.38f;
        gravity = gravityDef;
        /* fall through */
    case 1:
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno01(R0_MOVE, R1_JUMP_DOWN);
        break;
    }
}

/* The way down of a jump. */
void cEmBase::em_r1_move_jump_down()
{
    emBaseFlg2 |= EMBASEFLG2_JUMP;
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_JUMP_DOWN, NULL, 0, sequencePtr, MOT_JUMP_DOWN, 0.0f, 0.0f,
                         defMotFlg | _Motion::FLAG_LOOP);
        rno2++;
        /* fall through */
    case 1: /* turns to its target while falling; moveY_jumpD() ends the fall on the ground */
        ang[1] = Muki_plus_y(pos, targetPos, ang[1], PI / 180.0f * 5.0f);
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        break;
    }
}

/* Lands after a jump (moveY_jumpD). */
void cEmBase::em_r1_move_jump_ground()
{
    VEC move;
    VEC turn;

    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, MOT_JUMP_GROUND, NULL, 0, sequencePtr, MOT_JUMP_GROUND, 0.0f, 0.0f,
                         defMotFlg | MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: /* at the end of the motion waits or attacks, by chance; an EM_TYPE_BOMB always attacks */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (nameId != -1 && busyouCk(1))
                setKakare();
            setRno01(R0_MOVE, R1_WAIT00);
            if (getEmType() == EM_TYPE_BOMB) {
                setRno01(R0_MOVE, R1_B_ATK01);
            } else if (getEmType() == EM_TYPE_SHINOBI || getEmType() == EM_TYPE_SHINOBI_2) {
                u8 no = GameRnd() % 6;
                switch (no) {
                case 0:
                case 1:
                    setRno01(R0_MOVE, R1_WAIT00);
                    break;
                case 2:
                case 3:
                case 4:
                case 5:
                    setDmCnt(20);
                    setRno01(R0_MOVE, R1_B_ATK01);
                    break;
                }
            } else {
                u8 no = GameRnd() % 6;
                switch (no) {
                case 0:
                    setRno01(R0_MOVE, R1_WAIT00);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    if (emflg & EMFLG_FRIEND)
                        setRno01(R0_MOVE, R1_WAIT00);
                    else
                        setRno01(R0_MOVE, R1_ATK_DASH);
                    break;
                }
            }
        }
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cEmBase::deleteWepWork()
{
    if (wep00Ptr) {
        wep00Ptr->Release();
        if (wep00Ptr->getWorkType() == WORK_TYPE_WEP)
            pEmGroupInfo->stockWep.add(wep00Ptr);
        else
            EmCtrl.EmWepWorkDel(wep00Ptr);
        wep00Ptr = NULL;
    }
    if (wep01Ptr) {
        wep01Ptr->Release();
        if (wep01Ptr->getWorkType() == WORK_TYPE_WEP)
            pEmGroupInfo->stockWep.add((cEmWep *)wep01Ptr);
        else
            EmCtrl.EmWepWorkDel(wep01Ptr);
        wep01Ptr = NULL;
    }
}

/* The motions of each EM_TYPE; 0 = it has none for this state. */
u8 cEmBase::mot_no_ret_wait00()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x26;
    case EM_TYPE_SPEAR:
    case EM_TYPE_KIBA:
        return 0;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x51;
    case EM_TYPE_TEPPOU:
        return 0x57;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x5B;
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x36;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0xF;
    case EM_TYPE_SHIELD:
        return 0x9B;
    case EM_TYPE_HORN:
        return 0x97;
    case EM_TYPE_IWA:
        return 0xA6;
    case EM_TYPE_HAMMER:
        return 0xA9;
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
        return 0xAE;
    case EM_TYPE_BOMB:
    case EM_TYPE_NIGE:
        return 0xA1;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_wait01()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x26;
    case EM_TYPE_SPEAR:
    case EM_TYPE_KIBA:
        return 0;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x51;
    case EM_TYPE_TEPPOU:
        return 0x57;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x5B;
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x36;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0xF;
    case EM_TYPE_HORN:
        return 0x97;
    case EM_TYPE_IWA:
        return 0xA6;
    case EM_TYPE_HAMMER:
        return 0xA9;
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
        return 0xAE;
    case EM_TYPE_BOMB:
    case EM_TYPE_NIGE:
        return 0xA1;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_move()
{
    switch (emType) {
    case EM_TYPE_SWORD:
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x45;
    case EM_TYPE_SPEAR:
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x1D;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4F;
    case EM_TYPE_TEPPOU:
        return 0x58;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x6C;
    case EM_TYPE_SHIELD:
        return 0x9F;
    case EM_TYPE_HORN:
        return 0x98;
    case EM_TYPE_HAMMER:
        return 0xAA;
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
        return 0xAF;
    case EM_TYPE_BOMB:
    case EM_TYPE_NIGE:
        return 0xA2;
    case EM_TYPE_IWA:
        return 0xB4;
    case EM_TYPE_MACHINE:
    case EM_TYPE_KIBA:
        return 0;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_ukagai_l()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x28;
    case EM_TYPE_SPEAR:
        return 0x2;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x5D;
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x37;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x10;
    case EM_TYPE_SHIELD:
        return 0xA0;
    case EM_TYPE_HAMMER:
        return 0xAB;
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
        return 0xB0;
    case EM_TYPE_MACHINE:
        return 0x1;
    case EM_TYPE_KIBA:
        return 0x9;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_ukagai_r()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x29;
    case EM_TYPE_SPEAR:
        return 0x3;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x5E;
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x38;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x11;
    case EM_TYPE_SHIELD:
        return 0xA0;
    case EM_TYPE_HAMMER:
        return 0xAC;
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
        return 0xB1;
    case EM_TYPE_MACHINE:
        return 0x2;
    case EM_TYPE_KIBA:
        return 0;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_g_wait()
{
    switch (emType) {
    case EM_TYPE_SWORD:
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x46;
    case EM_TYPE_SPEAR:
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x1E;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x6D;
    case EM_TYPE_KIBA:
        return 0;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_g_hajiki_r()
{
    switch (emType) {
    case EM_TYPE_SWORD:
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x47;
    case EM_TYPE_SPEAR:
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x1F;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x6E;
    case EM_TYPE_KIBA:
        return 0;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_g_hajiki_l()
{
    switch (emType) {
    case EM_TYPE_SWORD:
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x48;
    case EM_TYPE_SPEAR:
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x20;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x6F;
    case EM_TYPE_KIBA:
        return 0;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_g_hajikare()
{
    switch (emType) {
    case EM_TYPE_SWORD:
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x49;
    case EM_TYPE_SPEAR:
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x21;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x70;
    case EM_TYPE_KIBA:
        return 0;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_atk_wait()
{
    switch (emType) {
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x50;
    case EM_TYPE_TEPPOU:
        return 0x56;
    case EM_TYPE_IWA:
        return 0xA6;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_suwari_atk_wait()
{
    switch (emType) {
    case EM_TYPE_YUMI:
        return 0x50;
    case EM_TYPE_YUMI_RENSYA:
        return 0x50;
    case EM_TYPE_TEPPOU:
        return 0x5A;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_atk_end()
{
    switch (emType) {
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4D;
    case EM_TYPE_TEPPOU:
        return 0x54;
    case EM_TYPE_IWA:
        return 0xA8;
    case EM_TYPE_HAMMER:
        return 0xA9;
    case EM_TYPE_TOSSHIN:
    case EM_TYPE_FIRE:
        return 0xAE;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_dash_atk()
{
    switch (emType) {
    case EM_TYPE_SWORD:
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x39;
    case EM_TYPE_SPEAR:
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x22;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x6A;
    case EM_TYPE_HAMMER:
        return 0xAD;
    case EM_TYPE_TOSSHIN:
        return 0xB2;
    case EM_TYPE_FIRE:
        return 0xB3;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

/* The motion of the first strong attack by emType, 0 = it has none. */
u8 cEmBase::mot_no_ret_b_atk_1()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x52;
    case EM_TYPE_SPEAR:
        return 0x53;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4E;
    case EM_TYPE_TEPPOU:
        return 0x55;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x63;
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0xDC;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0xDD;
    case EM_TYPE_SHIELD:
        return 0x9E;
    case EM_TYPE_HORN:
        return 0x99;
    case EM_TYPE_IWA:
        return 0xA7;
    case EM_TYPE_HAMMER:
        return 0xAD;
    case EM_TYPE_TOSSHIN:
        return 0xB2;
    case EM_TYPE_FIRE:
        return 0xB3;
    case EM_TYPE_MACHINE:
        return 0x3;
    case EM_TYPE_KIBA:
        return 0x4;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_b_atk_2()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x2C;
    case EM_TYPE_SPEAR:
        return 0x5;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4E;
    case EM_TYPE_TEPPOU:
        return 0x55;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x64;
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0xDC;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0xDD;
    case EM_TYPE_HORN:
        return 0x99;
    case EM_TYPE_IWA:
        return 0xA7;
    case EM_TYPE_HAMMER:
        return 0xAD;
    case EM_TYPE_TOSSHIN:
        return 0xB2;
    case EM_TYPE_FIRE:
        return 0xB3;
    case EM_TYPE_MACHINE:
    case EM_TYPE_KIBA:
        return 0x4;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_b_atk_3()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x2D;
    case EM_TYPE_SPEAR:
        return 0x6;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4E;
    case EM_TYPE_TEPPOU:
        return 0x59;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x65;
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0xDC;
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0xDD;
    case EM_TYPE_HORN:
        return 0x99;
    case EM_TYPE_IWA:
        return 0xA7;
    case EM_TYPE_HAMMER:
        return 0xAD;
    case EM_TYPE_TOSSHIN:
        return 0xB2;
    case EM_TYPE_FIRE:
        return 0xB3;
    case EM_TYPE_MACHINE:
        return 0x5;
    case EM_TYPE_KIBA:
        return 0x7;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_b_atk_4()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x2E;
    case EM_TYPE_SPEAR:
        return 0x7;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4E;
    case EM_TYPE_TEPPOU:
        return 0x55;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x66;
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0xDC;
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0xDD;
    case EM_TYPE_HORN:
        return 0x99;
    case EM_TYPE_IWA:
        return 0xA7;
    case EM_TYPE_HAMMER:
        return 0xAD;
    case EM_TYPE_TOSSHIN:
        return 0xB2;
    case EM_TYPE_FIRE:
        return 0xB3;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_s_atk_1()
{
    switch (emType) {
    case EM_TYPE_SWORD:
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x52;
    case EM_TYPE_SPEAR:
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x53;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4E;
    case EM_TYPE_TEPPOU:
        return 0x55;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x63;
    case EM_TYPE_HORN:
        return 0x99;
    case EM_TYPE_IWA:
        return 0xA7;
    case EM_TYPE_HAMMER:
        return 0xAD;
    case EM_TYPE_TOSSHIN:
        return 0xB2;
    case EM_TYPE_FIRE:
        return 0xB3;
    case EM_TYPE_KIBA:
        return 0x3;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_s_atk_2()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x30;
    case EM_TYPE_SPEAR:
        return 0x9;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4E;
    case EM_TYPE_TEPPOU:
        return 0x55;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x64;
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x52;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x53;
    case EM_TYPE_HORN:
        return 0x99;
    case EM_TYPE_IWA:
        return 0xA7;
    case EM_TYPE_HAMMER:
        return 0xAD;
    case EM_TYPE_TOSSHIN:
        return 0xB2;
    case EM_TYPE_FIRE:
        return 0xB3;
    case EM_TYPE_KIBA:
        return 0x3;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_s_atk_3()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x31;
    case EM_TYPE_SPEAR:
        return 0xA;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4E;
    case EM_TYPE_TEPPOU:
        return 0x55;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x65;
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x52;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x53;
    case EM_TYPE_HORN:
        return 0x99;
    case EM_TYPE_IWA:
        return 0xA7;
    case EM_TYPE_HAMMER:
        return 0xAD;
    case EM_TYPE_TOSSHIN:
        return 0xB2;
    case EM_TYPE_FIRE:
        return 0xB3;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

u8 cEmBase::mot_no_ret_s_atk_4()
{
    switch (emType) {
    case EM_TYPE_SWORD:
        return 0x32;
    case EM_TYPE_SPEAR:
        return 0xB;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        return 0x4E;
    case EM_TYPE_TEPPOU:
        return 0x55;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        return 0x66;
    case EM_TYPE_BUSYOU_5:
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        return 0x52;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        return 0x53;
    case EM_TYPE_HORN:
        return 0x99;
    case EM_TYPE_IWA:
        return 0xA7;
    case EM_TYPE_HAMMER:
        return 0xAD;
    case EM_TYPE_TOSSHIN:
        return 0xB2;
    case EM_TYPE_FIRE:
        return 0xB3;
    case EM_TYPE_PL:
        break;
    }
    return 0;
}

f32 cEmBase::capVu0LengthABnotY(f32 *a, f32 *b)
{
    VEC from;
    VEC to;

    from[0] = a[0];
    from[1] = 0.0f;
    from[2] = a[2];
    from[3] = 1.0f;
    to[0] = b[0];
    to[1] = 0.0f;
    to[2] = b[2];
    to[3] = 1.0f;
    return capVu0LengthAB(from, to);
}

void cEmBase::call_GuardSE()
{
    u32 bankNo = EmCtrl.dmSeBankNo;

    EmCtrl.call_Guard_SE(pos, bankNo, (GameRnd() & 1) + SE_GUARD);
}

void cEmBase::call_GuardVoice()
{
    if (voiceNo == VOICE_NO_COMMON)
        SndSE.seReq3D(voiceBank(), VOICE_NAME_GUARD, pos, 0, 0, 0, 0);
    else
        SndSE.seReq3D(voiceBank(), voiceNo + VOICE_GUARD, pos, 0, 0, 0, 0);
}

void cEmBase::setKakare()
{
    if (!(emflg & EMFLG_FRIEND) && (dm.emflg & EMFLG_PL) && EmCtrl.emDrawNumOld >= 6
        && GameRnd() % 10 < emExt->bukaAtkRate && nameId != -1) {
        if (EmCtrl.bukaAtkOn == 0)
            SndSE.seReq3D(voiceBank(), VOICE_KAKARE + (GameRnd() & 3), pos, 0, 0, 0, 0);
        EmCtrl.setBukaAtk(90);
    }
}

void cEmBase::motStopTimerMove()
{
    if (wep00Ptr)
        wep00Ptr->set_motStopTimer(motStopTimer);
    if (wep01Ptr)
        wep01Ptr->set_motStopTimer(motStopTimer);
    if (motStopTimer)
        motStopTimer--;
}

void cEmBase::moveBasaraUpTimer()
{
    if (!(emBaseFlgDm & DMFLG_BASARA_UP_STOP) && basaraUpTime > 0)
        basaraUpTime--;
    if (basaraUpTime > 0 && (emBaseFlgDm & DMFLG_BASARA_UP_KEIZOKU))
        basaraUpKeizokuTime++;
    else
        basaraUpKeizokuTime = 0;
}
