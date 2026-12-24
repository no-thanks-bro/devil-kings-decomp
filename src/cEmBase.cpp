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

#define PI 3.1415927f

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

INCLUDE_ASM(Main__7cEmBase);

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

INCLUDE_ASM(em_base_initialize__7cEmBase);

void cEmBase::Initialize()
{
    PartsWorldCalc();
    cObj::scale[2] = cObj::scale[1] = cObj::scale[0] = scale;
}

INCLUDE_ASM(em_base_init__7cEmBase);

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

INCLUDE_ASM(guard_move__7cEmBase);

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

INCLUDE_ASM(em_oba_hit_ck__7cEmBase);

INCLUDE_ASM(em_hit_ck__7cEmBase);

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

INCLUDE_ASM(moveY_jumpD_sub__7cEmBase);

INCLUDE_ASM(em_moveY_noride_proc__7cEmBasePUi);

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

INCLUDE_ASM(em_kage_del__7cEmBase);

void cEmBase::kageDispSet(u8 on)
{
    effect_sys.eff_disp(on, EFF_KAGE, EFF_KIND_ALL, NULL, this);
}

INCLUDE_ASM(hit_se_call__7cEmBase);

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

INCLUDE_ASM(em_base_seq_move__7cEmBaseUi);

INCLUDE_ASM(em_atk_eff_call__7cEmBase);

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
