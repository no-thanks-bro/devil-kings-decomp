#include "cEmBase.h"
#include "AtariCtrl.h"
#include "caplib.h"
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
#include "include_asm.h"
#include "libc.h"
#include "sub.h"

enum
{
    GROUND_WATER = 0x10,    /* bits of floorFlag */
    GROUND_SLOPE = 0x2000,  /* so steep that nobody can stand on it */
    ATARI_GROUND = 0x200000 /* for cAtariData: only what one can stand on */
};

/* The effects */
enum
{
    EFF_SLASH = 0x10,
    EFF_SLASH_B = 0x11,
    EFF_SLASH_12 = 0x12,
    EFF_THRUST = 0x13,
    EFF_THRUST_B = 0x14,
    EFF_WEP005 = 0x22,
    EFF_KAGE_SHINOBI = 0x27,
    EFF_KAGE = 0x28,
    EFF_STEP_WATER = 0xA7,
    EFF_FALL_WATER = 0xA8,
    EFF_WEP015 = 0x12D,
    EFF_WEP009 = 0x181,
    EFF_DEVIL_MODE = 0x420,
    EFF_DEVIL_START = 0x4F1,
    EFF_ALL = 0xFFF,
    EFF_KIND_ALL = 0xFFF,
    EFF_KIND_PIYO = 4
};

/* The parts of a soldier */
enum
{
    PARTS_ROOT = 0,
    PARTS_HAND = 5, /* GUESS */
    PARTS_FOOT_L = 12,
    PARTS_FOOT_R = 15
};

/* What the sequence of a motion starts (_Motion::seqFlag). */
enum
{
    SEQ_STEP_L = 0x1,
    SEQ_STEP_R = 0x2,
    SEQ_TOBI_HOLD = 0x4,  /* what it throws follows its hand */
    SEQ_TOBI_SHOT = 0x8,
    SEQ_ATK = 0x10,
    SEQ_ATK_EFF = 0x20,
    SEQ_FALL_EFF = 0x100,
    SEQ_FALL_SE = 0x200,
    SEQ_FALL_SE_2 = 0x400,
    SEQ_ATK_SE = 0x1800
};

/* The sounds of cEmCtrl::dmSeBankNo */
enum
{
    SE_STEP_L = 12, /* these four behind the number for the ground */
    SE_STEP_R = 13,
    SE_FALL = 14,
    SE_FALL_2 = 15,
    SE_HIT_CRITICAL = 0x3A,
    SE_HIT_BASARA_UP = 0xBE,
    SE_DEVIL_START = 0xBF
};

enum
{
    MOT_SHINOBI_WAIT = 0xBF,
    DIE_ALPHA_STEP = 16, /* how fast a dead one fades away */
    DEVIL_MODE_TIME = 600,
    DEVIL_MODE_MAX = 2,
    GUARD_DM_CNT = 10
};

static inline f32 (*partsMat(cParts *parts))[4][4]
{
    return (f32 (*)[4][4])parts->getWMatUniq();
}

void cEmBase::sub_main()
{
    if (emType == EM_TYPE_16) {
        if (emBaseFlgDm == 0)
            oba.field_0x04 |= 4;
        else
            oba.field_0x04 &= ~4;
    }
}

/* GUESS: EmCtrl lets all enemies strike harder. */
static inline u16 isFever(cEmCtrl *ctrl)
{
    return (s8)ctrl->field_0x106b;
}

/* So transparent that it can go. */
static inline int isFaded(u8 alpha)
{
    return alpha <= DIE_ALPHA_STEP;
}

void cEmBase::Main()
{
    Dm_ck();
    field_0x5d8 = ang[1];
    if (devilTimer > 0) {
        devilTimer--;
        if (devilTimer == 0) {
            EmCtrl.subDevilModeNum();
            atkPowerAdd = 0.0f;
        }
    }
    if (Game.GetRealDifficulty() == 2 && (emflg & EMFLG_ENEMY) && !(emflg & EMFLG_NO_DEVIL) && busyouCk(1)
        && devilTimer == 0 && EmCtrl.devilModeWait == 0 && !(emBaseFlg & EMBASEFLG_CLIP)
        && EmCtrl.devilModeNum < DEVIL_MODE_MAX && (u32)Game.get_pRoom()->gameNonStopCnt % 20 == 0
        && GameRnd() < 10 && (emBaseFlg & EMBASEFLG_TARGET_PL) && !(emBaseFlg2 & EMBASEFLG2_ATTACK)) {
        devilTimer = DEVIL_MODE_TIME;
        battleWait = 120;
        EmCtrl.addDevilModeNum();
        atkPowerAdd = 5000.0f;
        SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_DEVIL_START, pos, 0, 0, 0, 0);
        effect_sys.emi_set(EFF_DEVIL_START, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    }
    if (EmCtrl.field_0x106a != 0) {
        if ((emflg & EMFLG_ENEMY) && !(emflg & EMFLG_NO_DEVIL))
            emBaseFlg |= EMBASEFLG_1000000;
    } else {
        emBaseFlg &= ~EMBASEFLG_1000000;
    }
    if (isFever(&EmCtrl))
        emBaseFlg |= EMBASEFLG_FEVER;
    if (!(emBaseFlg & EMBASEFLG_CLIP) && ((emBaseFlg2 & EMBASEFLG2_DEVIL_EFF) || devilTimer > 0)) {
        if ((u32)Game.get_pRoom()->gameNonStopCnt % 3 == 0)
            effect_sys.emi_set(EFF_DEVIL_MODE, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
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
    if (!(emBaseFlg & EMBASEFLG_CLIP) || emType == EM_TYPE_18) {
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
            ComboRewardCtrl.set_NewItem(11, getWorldPos(), 1);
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
    field_0x6e2 = 0;
    targetOn = 0;
    targetTime = 0;
    field_0x846 = 0;
    vsyncCount = 0;
    gamanAng = 0.0f;
    gamanPartsNo = 0;
    drawTime = 0;
    attrEffTime = 0;
    kyoukou = 0;
    kyoukouTime = 0;
    gravity = 0.0f;
    atkType = 0;
    atkUpTime = 0;
    emBaseFlgDm = 0;
    tobiNo = -1;
    wallHitTime = 0;
    u8 type = emType;
    if (type < 29) {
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
    defMotFlg = 0;
    switch (kind) {
    case 2:
    case 3:
    case 4:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 35:
    case 36:
        break;
    default:
        if ((workId & 1) && emType != EM_TYPE_24)
            defMotFlg = _Motion::FLAG_MIRROR;
        break;
    }
    searchDist = emExt->searchDist;
    act_flag = 0;
    PartsInit();
    atkUpTime = 0;
    field_0x840 = 1.0f;
    switch (emType) {
    case 6:
    case 7:
    case 12:
    case 13:
        field_0x840 = 1.3f;
        break;
    case 10:
    case 11:
        field_0x840 = 1.1f;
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
    shinobi_type = 0;
    setRno0123(R0_INIT, 0, 0, 0);
    PartsInit();
}

void cEmBase::Initialize()
{
    PartsWorldCalc();
    cObj::scale[2] = cObj::scale[1] = cObj::scale[0] = scale;
}

/* 91 %, 116 of 116, order only: the game stores attrEff before the division of workId, ours after it. Next idea: scrSetTime through getWorkId(), or the statement in another place. */
void cEmBase::em_base_init()
{
    atkPower = emExt->atkPower;
    atkPowerAdd = 0.0f;
    field_0x7ec = emExt->field_0x14;
    if (nameId != -1)
        atkPower *= 1.2f;
    motion.init(this, motionPtr);
    u8 no = mot_no_ret_wait00();
    if (getEmType() == 6 || getEmType() == 7) {
        if (shinobi_type == 1)
            no = MOT_SHINOBI_WAIT;
    }
    motion.setMotion(motionPtr, no, NULL, 0, NULL, 0, 0.0f, 0.0f, defMotFlg);
    motion.moveMotion();
    em_Yarare_set();
    dm.field_0x58 = 0;
    dm.isHit = 0;
    field_0x7d4 = 0;
    field_0x7d6 = 0;
    field_0x794 = 0;
    field_0x796 = 0;
    guardCnt = 0;
    guardTime = 0;
    field_0x23c = 0;
    targetOn = 0;
    target = NULL;
    field_0x860 = -1;
    dmCnt = 3;
    kageY = pos[1] = GetPosY(pos, ATARI_GROUND);
    PartsInit();
attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
scrSetTime = workId % scrSetTimeMax;
emBaseFlg |= EMBASEFLG_YARARE;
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

int cEmBase::em_check_WepType_SE()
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

void cEmBase::r0_move()
{
    em_kage_set();
    switch (rno1) {
    default:
        setRno0123(R0_MOVE, R1_WAIT00, 0, 0);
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
    if (all) {
        switch (emType) {
        case 14:
        case 15:
            return 1;
        }
    }
    switch (emType) {
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        return 1;
    }
    return 0;
}

void cEmBase::piyo_stop()
{
    emBaseFlg &= ~EMBASEFLG_PIYO;
    effect_sys.eff_del(EFF_ALL, EFF_KIND_PIYO, NULL, this, 0);
}

int cEmBase::guard_move()
{
    int isBreak = 0;

    if (!(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL) && !(dm.atk.flag & ATK_CK_WORK::ATK_FLAG_80)) {
        if (emBaseFlg & EMBASEFLG_GUARD) {
            if (!Dest_ck(pos, ang[1], dm.pos, PI / 4.0f))
                return 0;
            piyo_stop();
            guardCnt++;
            guardTime = 0;
            emBaseFlg &= ~EMBASEFLG_GUARD;
            if (dm.atk.field_0x11 == 2) {
                if (busyouCk(1)) {
                    int breakRate;
                    int rate;

                    if (dm.emflg & EMFLG_PL)
                        isBreak = PlCtrl.ckPlEquipBit(PL_EQUIP_GUARD_BREAK) == 1;
                    breakRate = 0;
                    rate = 16;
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
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                    if (devilTimer > 0) {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                        break;
                    }
                case 13:
                case 14:
                    setRno0123(R0_DAMAGE, R1_DM_HAJIKARE, 0, 0);
                    setDmCnt(GUARD_DM_CNT);
                    if (devilTimer > 0) {
                        emBaseFlg |= EMBASEFLG_HAJIKI;
                        setRno0123(R0_DAMAGE, R1_DM_HAJIKI_R, 0, 0);
                        setDmCnt(GUARD_DM_CNT);
                    }
                    break;
                default: {
                    int breakRate;
                    int rate;

                    if (dm.emflg & EMFLG_PL)
                        isBreak = PlCtrl.ckPlEquipBit(PL_EQUIP_GUARD_BREAK) == 1;
                    breakRate = 0;
                    rate = 16;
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

INCLUDE_ASM(Dm_ck__7cEmBase);

void cEmBase::Pl_Item_Kouka(int &damage)
{
    switch (emType) {
    case 0:
    case 1:
    case 8:
    case 9:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_SOLDIER))
            damage = (int)(damage * 1.25f);
        break;
    case 2:
    case 3:
    case 4:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_2))
            damage = (int)(damage * 1.5f);
        break;
    case 6:
    case 7:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_6))
            damage = (int)(damage * 1.5f);
        break;
    case 19:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_19))
            damage = (int)(damage * 2.0f);
        break;
    case 20:
    case 21:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_20))
            damage = (int)(damage * 2.0f);
        break;
    case 22:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_22))
            damage = (int)(damage * 1.5f);
        break;
    case 24:
        if (PlCtrl.ckPlEquipBit(PL_EQUIP_ANTI_24))
            damage = (int)(damage * 3.0f);
        break;
    case 25:
    case EM_TYPE_26:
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
    if (!(emBaseFlg & EMBASEFLG_10) && (emBaseFlgDm & 0x1800000) && !(emBaseFlg & EMBASEFLG_NO_PUSH)) {
        for (u8 i = 0; i < obaHitNum(&oba); i++) {
            cEmBase *em = (cEmBase *)oba.hitEm[i];
            if (((em->emBaseFlgDm & 0x80000000) || em->emBaseFlgDm == 0) && !(em->emBaseFlg & EMBASEFLG_ON_MAT_100)
                && !busyouCk(1) && !(em->emBaseFlg2 & EMBASEFLG2_NO_PUSHED) && !(em->emBaseFlg & EMBASEFLG_10)) {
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
    emBaseFlg |= EMBASEFLG_YARARE;
    u32 kind = 0x1000;
    if (wallKind == 0)
        kind = 0x2000;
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
            case EM_TYPE_26:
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
            if (floorFlag & GROUND_SLOPE) {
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
                if (floorFlag & GROUND_SLOPE) {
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
        effect_sys.emi_set(EFF_KAGE, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_2, 0, 0);
        if (shinobi_type == 1)
            effect_sys.emi_set(EFF_KAGE_SHINOBI, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_2, 0, 0);
        emflg |= EMFLG_KAGE;
    }
}

void cEmBase::em_kage_del()
{
    f32 (*mat)[4][4] = partsMat(getPartsPtr(PARTS_ROOT));

    emflg &= ~EMFLG_KAGE;
    effect_sys.eff_del(EFF_KAGE, cEFF_SYSTEM::EFF_KIND_2, mat, this, 0);
    effect_sys.eff_del(EFF_ALL, EFF_KIND_ALL, NULL, this, 0);
    attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
    emBaseFlg &= ~EMBASEFLG_ATTR_EFF;
    attrEffTime = 0;
}

void cEmBase::kageDispSet(u8 on)
{
    effect_sys.eff_disp(on, EFF_KAGE, EFF_KIND_ALL, NULL, this);
}

void cEmBase::hit_se_call()
{
    u32 bankNo;
    u32 no = 0;
    cPl *pl = PlCtrl.pPl;
    u32 rand = GameRnd() & 7;

    if (dm.emflg & EMFLG_PL) {
        pl = PlCtrl.pPl;
    } else if (dm.emflg & (EMFLG_EMPL | EMFLG_EMPL_2)) {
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
    u8 kind = 0;
    if (dm.atk.flag & ATK_CK_WORK::ATK_FLAG_CRITICAL) {
        bankNo = EmCtrl.dmSeBankNo;
        no = SE_HIT_CRITICAL;
    } else if (basaraUpTime != 0 && dm.atk.type != ATK_CK_WORK::ATK_TYPE_17) {
        bankNo = EmCtrl.dmSeBankNo;
        no = SE_HIT_BASARA_UP;
        kind = 1;
    } else {
        u8 hitNum = dm.atk.hitNum;
        switch (dm.atk.se) {
        case 0:
        case 1:
        case 2:
            pl->getlAttackHitCode(dm.atk.no, rand, hitNum, &bankNo, &no);
            break;
        case 3:
            pl->getl2AttackHitCode(dm.atk.no, &bankNo, &no);
            break;
        case 4:
            pl->getSpHitCode(dm.atk.no, &bankNo, &no);
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            pl->getRyuhaHitCode(dm.atk.se - 5, dm.atk.no, &bankNo, &no);
            break;
        case 15:
            bankNo = pl->wepBankNo;
            no = rand + 8;
            break;
        case ATK_CK_WORK::ATK_SE_SWORD:
            bankNo = EmCtrl.dmSeBankNo;
            no = (GameRnd() & 1) + 0xC9;
            break;
        case ATK_CK_WORK::ATK_SE_SPEAR:
            bankNo = EmCtrl.dmSeBankNo;
            no = (GameRnd() & 1) + 0xCC;
            break;
        case ATK_CK_WORK::ATK_SE_WEP002:
            return;
        case ATK_CK_WORK::ATK_SE_WEP005:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xD1;
            break;
        case ATK_CK_WORK::ATK_SE_WEP015:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xD8;
            break;
        case ATK_CK_WORK::ATK_SE_WEP009:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xDA;
            break;
        case ATK_CK_WORK::ATK_SE_WEP003:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xD5;
            break;
        case 24:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = 0x34;
            break;
        case 26:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = 0x35;
            break;
        case ATK_CK_WORK::ATK_SE_WEP010:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0xD2;
            break;
        case ATK_CK_WORK::ATK_SE_SMALL_GEAR:
            bankNo = Game.get_pRoom()->stageBankNo;
            no = 4;
            break;
        case ATK_CK_WORK::ATK_SE_GEAR:
            bankNo = Game.get_pRoom()->stageBankNo;
            if (Game.get_pRoom()->scrNo == 4)
                no = 6;
            else
                no = 7;
            break;
        case 25:
            bankNo = EmCtrl.dmSeBankNo;
            no = 0x32;
            break;
        default:
            bankNo = pl->wepBankNo;
            no = 16;
            break;
        }
    }
    EmCtrl.call_DmCheck_SE(pos, bankNo, no, kind);
}

void cEmBase::em_atk_set(u16 type, u8 attr, u8 se, u16 no, u16 flag, u16 offFlag)
{
    atkType = type;
    atk.range = 1.0f;
    atk.power = atkPower;
    atk.type = type;
    atk.no = no;
    atk.gauge = 0;
    atk.attr = attr;
    atk.se = se;
    if (no <= EM_ATK_NO_MAX) {
        atk.kind = em_atk_kind_tbl[type - EM_ATK_TYPE_B][no - 1];
        if (emflg & EMFLG_ENEMY)
            atk.flag = flag | ATK_CK_WORK::ATK_FLAG_01;
        else
            atk.flag = flag | (ATK_CK_WORK::ATK_FLAG_02 | ATK_CK_WORK::ATK_FLAG_04);
        atk.flag &= ~offFlag;
        emBaseFlg2 |= EMBASEFLG2_ATTACK;
    }
}

void cEmBase::em_base_seq_move(u32 half)
{
    if (get_motStopTimer())
        return;
    u32 seqFlag = motion.motion[MOTION_HALF_0].seqFlag;
    u32 group = half == 1 ? 2 : 0;
    u32 seNo = 0;
    int seOn = 0;
    if ((floorFlag & 1) || (floorFlag & 2)) {
        seNo = 60;
        seOn = 1;
    }
    if (floorFlag & 4) {
        seNo = 80;
        seOn = 1;
    }
    if (floorFlag & 8) {
        seNo = 60;
        seOn = 1;
    }
    if ((floorFlag & 0x200) || (floorFlag & 0x10)) {
        seNo = 100;
        seOn = 1;
    }
    if (floorFlag & 0x40) {
        seNo = 140;
        seOn = 1;
    }
    if ((floorFlag & 0x100) || (floorFlag & 0x20)) {
        seNo = 120;
        seOn = 1;
    }
    if (seqFlag & SEQ_STEP_L) {
        f32 (*mat)[4] = getPartsPtr(PARTS_FOOT_L)->getWMat2();
        if (floorFlag & GROUND_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else if (effect_sys.emLefEffCall(0, floorFlag) != EFF_ALL) {
            effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), mat[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
        if (EmCtrl.footSeNum < 3 && seOn) {
            SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_STEP_L, pos, 0, 0, 0, 0);
            EmCtrl.footSeNum++;
        }
    }
    if (seqFlag & SEQ_STEP_R) {
        f32 (*mat)[4] = getPartsPtr(PARTS_FOOT_R)->getWMat2();
        if (floorFlag & GROUND_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else if (effect_sys.emLefEffCall(0, floorFlag) != EFF_ALL) {
            effect_sys.emi_set(effect_sys.emLefEffCall(0, floorFlag), mat[3], NULL, NULL, this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, group);
        }
        if (EmCtrl.footSeNum < 3 && seOn) {
            SndSE.seReq3D(EmCtrl.dmSeBankNo, seNo + SE_STEP_R, pos, 0, 0, 0, 0);
            EmCtrl.footSeNum++;
        }
    }
    if (seqFlag & SEQ_FALL_EFF) {
        f32 (*mat)[4] = getPartsPtr(PARTS_ROOT)->getWMat2();
        if (floorFlag & GROUND_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_FALL_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, group);
        } else if (effect_sys.emLefEffCall(1, floorFlag) != EFF_ALL) {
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
        TobiCtrl.Tobi_Control(tobiNo, getPartsPtr(PARTS_HAND)->getWMat2());
    if ((seqFlag & SEQ_TOBI_SHOT) && tobiNo != -1)
        em_Tobi_Shot();
    check_Seq_Original(seqFlag, group);
}

void cEmBase::em_atk_eff_call()
{
    if (wep00Ptr) {
        VEC swordPos = {0.0f, 0.0f, 2.0f, 1.0f};
        VEC spearPos = {0.0f, 0.0f, 1.0f, 1.0f};
        switch (wep00Ptr->getId()) {
        case EM_ID_WEP060:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, swordPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, swordPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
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
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            }
            break;
        case EM_ID_WEP047: {
            VEC effPos = {0.0f, 0.0f, -3.0f, 1.0f};
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            }
            break;
        }
        case EM_ID_WEP050: {
            VEC effPos = {0.0f, 0.0f, 3.0f, 1.0f};
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_SLASH_B, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_SLASH, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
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
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            }
            break;
        case EM_ID_WEP009:
        case EM_ID_WEP023:
        case EM_ID_WEP031:
        case EM_ID_WEP042:
            effect_sys.emi_set(EFF_WEP009, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 2, 0);
            break;
        case EM_ID_WEP061:
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_THRUST_B, spearPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_THRUST, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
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
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_THRUST, NULL, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            }
            break;
        case EM_ID_WEP037:
        case EM_ID_WEP040: {
            VEC effPos = {0.0f, 0.0f, 4.0f, 1.0f};
            switch (atkType) {
            case EM_ATK_TYPE_B:
                effect_sys.emi_set(EFF_THRUST_B, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
                break;
            case EM_ATK_TYPE_S:
            case EM_ATK_TYPE_DASH:
                effect_sys.emi_set(EFF_THRUST, effPos, NULL, partsMat(wep00Ptr->getPartsPtr(PARTS_ROOT)), wep00Ptr, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 0);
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
                               cEFF_SYSTEM::EFF_KIND_0, 2, 0);
            break;
        }
    }
}

INCLUDE_ASM(em_r1_move_wait00__7cEmBase);

INCLUDE_ASM(em_r1_move_wait01__7cEmBase);

INCLUDE_ASM(em_r1_move_move__7cEmBase);

INCLUDE_ASM(em_r1_move_move2__7cEmBase);

INCLUDE_ASM(em_r1_move_ukagai_l__7cEmBase);

INCLUDE_ASM(em_r1_move_ukagai_r__7cEmBase);

INCLUDE_ASM(em_r1_sub_battle_bk__7cEmBase);

INCLUDE_ASM(em_r1_move_guard__7cEmBase);

INCLUDE_ASM(em_r1_move_nige__7cEmBase);

INCLUDE_ASM(atari_Check__7cEmBasePfT1Rf);

INCLUDE_ASM(em_r1_dm_uki_utu_start__7cEmBase);

INCLUDE_ASM(em_r1_dm_uki_ao_start__7cEmBase);

INCLUDE_ASM(em_r1_dm_uki_ao_loop__7cEmBase);

INCLUDE_ASM(em_r1_dm_uki_utu_loop__7cEmBase);

INCLUDE_ASM(em_r1_dm_hiza_tuki_start__7cEmBase);

INCLUDE_ASM(em_r1_dm_hiza_tuki_end__7cEmBase);

INCLUDE_ASM(em_r1_dm_siri_moti_start__7cEmBase);

INCLUDE_ASM(em_r1_dm_siri_moti_end__7cEmBase);

INCLUDE_ASM(em_r1_dm_uki_ao_loop_kaiten__7cEmBase);

INCLUDE_ASM(em_r1_dm_tatakituke__7cEmBase);

INCLUDE_ASM(em_r1_dm_piyo__7cEmBase);

INCLUDE_ASM(em_r1_dm_hinotama_eff_ctrl__7cEmBase);

INCLUDE_ASM(em_r1_dm_huttobi__7cEmBase);

INCLUDE_ASM(em_r1_dm_huttobi_s__7cEmBase);

INCLUDE_ASM(em_r1_dm_kaiten_huttobi__7cEmBase);

INCLUDE_ASM(em_r1_dm_kabe_down__7cEmBase);

INCLUDE_ASM(em_r1_dm_down__7cEmBase);

INCLUDE_ASM(em_r1_dm_down_utu__7cEmBase);

INCLUDE_ASM(em_r1_dm_down_utu_oki__7cEmBase);

INCLUDE_ASM(em_r1_dm_down_ao__7cEmBase);

INCLUDE_ASM(em_r1_dm_down_ao_oki__7cEmBase);

INCLUDE_ASM(em_r1_dm_back__7cEmBase);

INCLUDE_ASM(em_r1_dm_hikiyose__7cEmBase);

INCLUDE_ASM(em_r1_dm_kusi__7cEmBase);

INCLUDE_ASM(em_r1_dm_hikiyose2__7cEmBase);

INCLUDE_ASM(em_r1_dm_suitori__7cEmBase);

INCLUDE_ASM(em_r1_dm_yukidama__7cEmBase);

INCLUDE_ASM(em_r1_dm_megumi__7cEmBase);

INCLUDE_ASM(em_r1_dm_noke__7cEmBase);

INCLUDE_ASM(em_r1_dm_noke_big__7cEmBase);

INCLUDE_ASM(em_r1_dm_noke_big_yoroke__7cEmBase);

INCLUDE_ASM(em_r1_dm_hajiki_l__7cEmBase);

INCLUDE_ASM(em_r1_dm_hajiki_r__7cEmBase);

INCLUDE_ASM(em_r1_dm_hajikare__7cEmBase);

INCLUDE_ASM(em_r1_move_jump_up__7cEmBase);

INCLUDE_ASM(em_r1_move_jump_top__7cEmBase);

INCLUDE_ASM(em_r1_move_jump_down__7cEmBase);

INCLUDE_ASM(em_r1_move_jump_ground__7cEmBase);

INCLUDE_ASM(deleteWepWork__7cEmBase);

INCLUDE_ASM(mot_no_ret_wait00__7cEmBase);

INCLUDE_ASM(mot_no_ret_wait01__7cEmBase);

INCLUDE_ASM(mot_no_ret_move__7cEmBase);

INCLUDE_ASM(mot_no_ret_ukagai_l__7cEmBase);

INCLUDE_ASM(mot_no_ret_ukagai_r__7cEmBase);

INCLUDE_ASM(mot_no_ret_g_wait__7cEmBase);

INCLUDE_ASM(mot_no_ret_g_hajiki_r__7cEmBase);

INCLUDE_ASM(mot_no_ret_g_hajiki_l__7cEmBase);

INCLUDE_ASM(mot_no_ret_g_hajikare__7cEmBase);

INCLUDE_ASM(mot_no_ret_atk_wait__7cEmBase);

INCLUDE_ASM(mot_no_ret_suwari_atk_wait__7cEmBase);

INCLUDE_ASM(mot_no_ret_atk_end__7cEmBase);

INCLUDE_ASM(mot_no_ret_dash_atk__7cEmBase);

INCLUDE_ASM(mot_no_ret_b_atk_1__7cEmBase);

INCLUDE_ASM(mot_no_ret_b_atk_2__7cEmBase);

INCLUDE_ASM(mot_no_ret_b_atk_3__7cEmBase);

INCLUDE_ASM(mot_no_ret_b_atk_4__7cEmBase);

INCLUDE_ASM(mot_no_ret_s_atk_1__7cEmBase);

INCLUDE_ASM(mot_no_ret_s_atk_2__7cEmBase);

INCLUDE_ASM(mot_no_ret_s_atk_3__7cEmBase);

INCLUDE_ASM(mot_no_ret_s_atk_4__7cEmBase);

INCLUDE_ASM(capVu0LengthABnotY__7cEmBasePfT1);

INCLUDE_ASM(call_GuardSE__7cEmBase);

INCLUDE_ASM(call_GuardVoice__7cEmBase);

INCLUDE_ASM(setKakare__7cEmBase);

INCLUDE_ASM(motStopTimerMove__7cEmBase);

INCLUDE_ASM(moveBasaraUpTimer__7cEmBase);
