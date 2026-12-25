/* What every playable character can do (class cPl): the states rno1 for standing, running, guarding, being hit, dodging, jumping,
   gliding, riding and cutscenes. What only one character has is in cPl00.cpp to cPl20.cpp. */
#include "cObj.h"
#include "cPl.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "TxtReader2.h"
#include "sub_mori.h"
#include "caplib.h"
#include "cCamera.h"
#include "cCloth.h"
#include "cCockpit.h"
#include "cComboRewardCtrl.h"
#include "cEffSys.h"
#include "cEm35.h"
#include "cEmGroupInfo.h"
#include "cGame.h"
#include "RoomBase.h"
#include "cMemory.h"
#include "cPlCtrl.h"
#include "cPlMain.h"
#include "cPlWep.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "cVoice.h"
#include "em_sub.h"
#include "global.h"
#include "hdd.h"
#include "main.h"
#include "pad.h"
#include "sub_draw.h"

#define SOURCE_FILE "D:/muhon/prog/cPl.cpp"

/* The effects */
enum
{
    EFF_LAND = 0x6,
    EFF_LAND_2 = 0x32, /* EFF_LAND_...: landing, by the kind of ground (floorFlag) or, in two stages, by the stage */
    EFF_GUARD_HAJIKI = 0x46,
    EFF_LAND_4 = 0xAD,
    EFF_LAND_20 = 0x100,
    EFF_LAND_200 = 0x103,
    EFF_LAND_OKEHAZAMA = 0x116,
    EFF_ATK_HAJIKARE = 0x178,
    EFF_FEVER_2 = 0x19C,
    EFF_KAKKU_LAND_9 = 0x224,
    EFF_LAND_SAIHOKUTAN = 0x2C4,
    EFF_TAME_16 = 0x37D
};

enum
{
    EVENT_766 = 0x766 /* cPl::plEventFileCode: the cutscene in which the repeated motions of the character run at half speed */
};

/* The files with the effects of the characters, from this number on */
enum
{
    FILE_PL_EFFECT = 0xFC4
};

/* By character: the size, the distance kept from walls, and atari_r, which nothing reads */
static const f32 scale_tbl[] = {
    1.0f, 1.0f, 1.0f, 1.05f, 0.95f, 1.2f, 0.95f, 0.89f, 0.89f, 0.98f, 1.05f,
    1.14f, 1.0f, 1.65f, 0.92f, 0.95f, 1.0f, 0.95f, 0.93f, 1.05f, 1.0f, 1.14f
};
static const f32 kabe_r_tbl[] = {
    12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 11.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f,
    12.0f, 12.0f, 10.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f
};
static const f32 atari_r_tbl[] = {
    2.0f, 2.0f, 2.0f, 2.2f, 1.7f, 2.1f, 2.0f, 1.8000001f, 2.0f, 2.0f, 2.1f,
    4.0f, 2.1f, 2.3999999f, 1.8000001f, 1.8000001f, 2.0f, 2.0f, 2.2f, 2.1f, 2.2f, 4.0f
};

/* Removes a dead character that has faded away: shadow, effects and model are hidden, and the object becomes free. */
static inline void vanish(cPl *pl)
{
    pl->alpha = 0;
    pl->kageDispSet(0);
    effect_sys.eff_disp(0, cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, pl);
    pl->HideSuspend();
    pl->PartsInit();
    pl->state &= ~cObj::OBJ_ACTIVE;
}

cPl::cPl()
{
}

cPl::~cPl()
{
}

void cPl::setPlParam(u32 level, _PLAYER_PARAM &param)
{
    maxSuperComboGauge = 0;
    maxSuperComboGaugeStock = 0;
    plLevel = level;
    superComboGauge = 0;
    superComboGaugeStock = 0;
    atkBasePower = param.atkPower;
    defBasePower = param.defPower;
    setHp(param.level[level].hp);
    maxSuperComboGaugeStock = param.level[level].comboStockMax;
    maxSuperComboGauge = param.superComboGaugeMax;
    plAttr = param.attr;
    plPowerType = param.powerType;
    jumpSpeed = speedY = param.jumpSpeed * 10.0f;
    gravityDef = gravity = param.jumpAddSpeed * 10.0f;
    height = param.height * 10.0f;
}

void cPl::setPlSkill(_PLAYER_SKILL *skill)
{
    plSkill = skill;
}

void cPl::set_Pl_init()
{
    copyVec(pos, Game.get_pRoom()->startPlPos);
    copyVec(oldPos, pos);
    copyVec(ang, Game.get_pRoom()->startPlAng);
    copyVec(oldAng, ang);
    for (u16 i = 0; i < RYUHA_USE_MAX; i++)
        ryuhaNo[i] = Game.get_ryuhaNo(i);
    ryuhaNum = RYUHA_USE_MAX;
    ryuhaTime = 0;
}

void cPl::set_EmPl_init()
{
    u32 level = Game.data.player[Game.selectPlayerNo].battleCounter[Game.mode];
    if (level >= EM_DIFFICULTY_RATE::LEVEL_NUM + 1) /* a slip: LEVEL_NUM itself is already one too many */
        level = EM_DIFFICULTY_RATE::LEVEL_NUM - 1;
    hp = initHp = (int)(initHp * EmCtrl.difficultyRate[Game.GetRealDifficulty()].emplHp[level]);
    atkBasePower *= EmCtrl.difficultyRate[Game.GetRealDifficulty()].emplAtkPower[level];
    eplAlgLoad();
    ryuhaNo[0] = EmPlRyuhaSelTbl[get_PlKind()][0];
    ryuhaNo[1] = EmPlRyuhaSelTbl[get_PlKind()][1];
    ryuhaNum = RYUHA_USE_MAX;
    ryuhaTime = 0;
    atkTblNo = 0;
    emplActWait = 0;
    atkHitBit = 0;
    atkHitBitOld = 0;
    setNowAct(0, atkTbl[0]);
    if (!(emflg & EMFLG_FRIEND))
        height *= 1.15f;
}

/* Everything that all characters share at the start of a battle, for the player and for the AI: counters, size, cloth,
   the attack tables, position on the ground, sounds. The character's own Initialize() is called near the end and changes
   these values. */
void cPl::commonInitialize()
{
    if (check_EmPl())
        set_EmPl_init();
    else
        set_Pl_init();
    moveArea = 60;
    yarareNum = 0;
    basaraUpTime = 0;
    basaraUpKeizokuTime = 0;
    fireKill = 0;
    devilTimer = 0;
    motStopTimer = 0;
    comboCounter = 0;
    preComboCounter = 0;
    addComboNum = 0;
    addSuperComboGaugeNum = 0;
    addItemGauge = 0;
    superComboGauge = 0;
    oldSuperComboGauge = 0;
    plGamanClear();
    invincibleTime = 0;
    emDieCounter = 0;
    preEmDieCounter = 0;
    addEmDieCounter = 0;
    nowGetItemNum = 0;
    preGetItemNum = 0;
    addGetItemNum = 0;
    nowGetItemRareNum = 0;
    preGetItemRareNum = 0;
    addGetItemRareNum = 0;
    paramSkillFlg = 0;
    paramSkillTime = 0;
    runSpeedRate = 1.0f;
    atkBasePowerRate = 1.0f;
    defBasePowerRate = 1.0f;
    setCamParam(20.0f, 42.0f, 13.5f, 20.0f, 40.0f);
    plStatus = 0;
    dmStatus = 0;
    plStatusOld = 0;
    SpStat_data_clear();
    tobiNo = TOBI_NONE;
    criticalRate = criticalAdd + 5;
    int plId = get_PlId();
    if (plId == PL_ID_MECHA) {
        effect_sys.loadEmiData(FILE_PL_EFFECT + PL_ID_MECHA);
        plId = LORD_XAVIER;
    }
    effect_sys.loadEmiData(plId + FILE_PL_EFFECT);
    f32 scaleAdd = 0.0f;
    if (check_EmPl() && !(emflg & EMFLG_FRIEND))
        scaleAdd += 0.15f;
    f32 rate = scale_tbl[plId] + scaleAdd;
    kabe_r = kabe_r_tbl[plId] * rate;
    atari_r = atari_r_tbl[plId] * rate;
    cParts::scale[0] = rate;
    cParts::scale[1] = rate;
    cParts::scale[2] = rate;
    height *= rate;
    { /* the cloth is attached while the character stands at the origin */
        VEC savePos;
        VEC saveAng;
        copyVec(savePos, pos);
        copyVec(saveAng, ang);
        ang[0] = 0.0f;
        ang[1] = 0.0f;
        ang[2] = 0.0f;
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        PartsInit();
        if (clothInfoTbl) {
            for (int i = 0; i < clothNum; i++)
                PenClothSet(this, &clothInfoTbl[i], 10.0f);
        }
        copyVec(pos, savePos);
        copyVec(ang, saveAng);
    }
    /* The tables of the attacks: every step is a light one (ATK_KIND_WEAK) that passes through the own side; exceptions
       follow. */
    u32 i;
    u32 j;
    for (i = 0; i < CPL_ATK_TYPE_MAX; i++) {
        for (j = 0; j < ATTACK_STEP_MAX; j++)
            attackKind[i][j] = ATK_CK_WORK::ATK_KIND_WEAK;
    }
    attackKind[i][j] = ATK_CK_WORK::ATK_KIND_WEAK; /* a slip: writes behind the end of the table, into attackFlag, which is filled below */
    attackKind[CPL_ATK_TYPE_UMA][0] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
    for (j = 0; j < ATTACK_STEP_MAX; j++) {
        attackKind[CPL_ATK_TYPE_JUMP_H][j] = ATK_CK_WORK::ATK_KIND_HUTTOBI;
        attackKind[CPL_ATK_TYPE_GUARD_HAJIKI][j] = ATK_CK_WORK::ATK_KIND_HAJIKI;
    }
    for (i = 0; i < CPL_ATK_TYPE_MAX; i++) {
        for (j = 0; j < ATTACK_STEP_MAX; j++) {
            if (check_EmPl()) {
                if (emflg & EMFLG_ENEMY)
                    attackFlag[i][j] = ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_PASS_ENEMY;
                else
                    attackFlag[i][j] = ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND | ATK_CK_WORK::ATK_FLAG_PASS_PL;
            } else {
                attackFlag[i][j] = ATK_CK_WORK::ATK_FLAG_PASS_FRIEND | ATK_CK_WORK::ATK_FLAG_PASS_PL;
            }
        }
    }
    for (j = 0; j < ATTACK_STEP_MAX; j++) {
        if (check_EmPl()) {
            if (emflg & EMFLG_ENEMY)
                attackFlag[CPL_ATK_TYPE_GUARD_HAJIKI][j] = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND |
                                                            ATK_CK_WORK::ATK_FLAG_PASS_ENEMY;
            else
                attackFlag[CPL_ATK_TYPE_GUARD_HAJIKI][j] = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08 | ATK_CK_WORK::ATK_FLAG_PASS_FRIEND |
                                                            ATK_CK_WORK::ATK_FLAG_PASS_PL;
        } else {
            attackFlag[CPL_ATK_TYPE_GUARD_HAJIKI][j] = ATK_CK_WORK::ATK_FLAG_NO_GUARD | ATK_CK_WORK::ATK_FLAG_08 |
                                                          ATK_CK_WORK::ATK_FLAG_PASS_FRIEND | ATK_CK_WORK::ATK_FLAG_PASS_PL;
        }
    }
    for (i = 0; i < RYUHA_MAX; i++) {
        for (j = 0; j < ATTACK_STEP_MAX; j++) {
            ryuhaHitSe[i][j].bank = PL_SE_BANK_PLCOM;
            ryuhaHitSe[i][j].no = PLCOM_SE_HIT;
        }
    }
    for (i = 0; i < ATTACK_STEP_MAX; i++)
        l2AttackHitSe[i] = PLCOM_SE_HIT;
    motion.init(this, motionPtr);
    if (!check_EmPl())
        defEquipPower = 0.0f;
    /* Puts the character on the ground below or above its start position. */
    VEC start;
    VEC end;
    VEC hitPos;
    u32 hit;
    start = pos;
    end = pos;
    start[1] += 10000.0f;
    end[1] -= FLOOR_DEPTH;
    /* All kinds below ATARI_CAMERA: every FLOOR_... and the walls, but not ATARI_GROUND_PL */
    u32 *poly = cAD.HitCheck(hit, start, end, 0xFFFF, 0, 0, NULL, NULL);
    if (hit != 0) {
        cAD.getKoten(poly, 0, hitPos);
        pos[1] = hitPos[1];
    }
    u16 no = get_wait_motNo();
    motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_LOOP);
    motion.moveMotion();
    PartsInit();
    set_Pl_SE();
    CreateWeapon();
    SetWepParent();
    Initialize();
    EmPl_Only_Initialize();
    copyMtx(get_oldWMat(), getWMat2());
    cParts *parts = child;
    for (int k = 0; k < numParts; k++) {
        copyMtx(parts->get_oldWMat(), parts->getWMat2());
        parts = parts->child;
    }
    plEquipDataSet();
    copyVec(get_oldWMat()[3], getWMat2()[3]);
    fireKill = 0;
}

void cPl::EmPl_Only_Initialize()
{
}

void cPl::set_Pl_SE()
{
    int plId = get_PlId();
    if (check_EmPl()) {
        _PLEM_BANK_DATA emBank;
        if (PlCtrl.get_PlEmBankNo(&emBank, plId) == 1) {
            plEmBankNo = emBank.bankNo;
            wepBankNo = emBank.wepBankNo;
        }
    } else {
        _PL_BANK_DATA bank;
        bank = PlCtrl.get_PlBankNo();
        plBankNo = bank.coreBankNo;
        ryuhaBankNo[0] = bank.ryuhaBankNo[0];
        ryuhaBankNo[1] = bank.ryuhaBankNo[1];
        wepBankNo = bank.wepBankNo;
    }
    {
        u16 kindTbl[] = { 0, 0, 0, 0, 0, 1, 0, 2, 2, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1 };
        footKind = kindTbl[plId];
    }
    plCoreBankNo = Game.get_pRoom()->coreBankNo;
    plplComBankNo = Game.get_pRoom()->plComBankNo;
    plemComBankNo = Game.get_pRoom()->emComBankNo;
}

/* One frame of a character, the player's or one of the AI. In this order: counters, a hit that was taken (Dm_ck), the
   action (r0_move), the movement that the action asks for, and what the sequence of the motion triggers (seq...). The
   ...Old members keep the values of the last frame. */
void cPl::Main()
{
    VEC move;
    VEC nullMove;
    VEC turn;

    copyVec(oldPos, pos);
    oldHp = hp;
    copyVec(oldAng, ang);
    ckBlockNoTblMake();
    for (u32 i = 0; i < defaultWepNum; i++)
        plWep[i]->Show();
    plDataProc();
    motStopTimerMove();
    plModeCheck();
    if (rno1 != PL_RNO1_EVENT) {
        Dm_ck();
        if (plFlag & PLFLG_FEVER_2) {
            if (Game.get_pRoom()->get_gameFrameCnt() % 10 == 0)
                effect_sys.emi_set(EFF_FEVER_2, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        if (plFlag & PLFLG_FEVER) {
            if (rno1 != PL_RNO1_TAME && Game.get_pRoom()->get_gameFrameCnt() % 3 == 0)
                effect_sys.emi_set(EFF_COM_DEVIL, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
    }
    plStatusOld = plStatus;
    plStatus = 0;
    dmStatusOld = dmStatus;
    dmStatus = 0;
    spStatFlag = 0;
    emBaseFlg2 = 0;
    attackStepOld = attackStep;
    SpStat_data_clear();
    plUmaCheck();
    plEquip_Proc();
    plCk();
    if (rno1 != PL_RNO1_EVENT && hp < 0 && rno1 != PL_RNO1_DIE && rno1 != PL_RNO1_FLY_DIE) {
        if (plFlag & PLFLG_AIR)
            setRno12(PL_RNO1_FLY_DIE, 0);
        else
            setRno12(PL_RNO1_DIE, 0);
    }
    switch (rno0) {
    case PL_RNO0_INIT:
        r0_init();
        break;
    case PL_RNO0_MOVE:
        r0_move();
        break;
    case PL_RNO0_SCENARIO:
        r0_scenario();
        break;
    }
    motStopMotMove();
    if (!check_EmPl())
        hpSub(ck_DarkWepHpDown());
    /* Chance decides for each step of these attacks whether it is a critical hit (criticalRate, in percent). */
    switch (nowAttackType) {
    case CPL_ATK_TYPE_L:
    case CPL_ATK_TYPE_JUMP_L:
    case CPL_ATK_TYPE_JUMP_H:
    case CPL_ATK_TYPE_GUARD_HAJIKI:
        if (attackStepOld != attackStep || (plFlag & PLFLG_ATK_START)) {
            plFlag &= ~PLFLG_CRITICAL;
            plFlag &= ~PLFLG_ATK_START;
            if (GameRnd() % 100 < criticalRate)
                plFlag |= PLFLG_CRITICAL;
        }
        break;
    default:
        plFlag |= PLFLG_ATK_START;
        plFlag &= ~PLFLG_CRITICAL;
        break;
    }
    /* Never true: the counter starts at 0 and only goes up. */
    if (++paramSkillTime < 0) {
        paramSkillFlg = 0;
        paramSkillTime = 0;
        runSpeedRate = 1.0f;
        atkBasePowerRate = 1.0f;
        defBasePowerRate = 1.0f;
    }
    if (plFlag & PLFLG_AIR) {
        if (!(plStatus & PL_STATUS_NO_MOVE)) {
            MTX mat;
            copyVec(move, airMove);
            sceVu0RotMatrixY(mat, unitMat, ang[1]);
            sceVu0ApplyMatrix(move, mat[0], move);
            copyVec(nullMove, move);
            copyVec(turn, unitVec);
        } else {
            capVu0UnitVector(move);
            capVu0UnitVector(nullMove);
            capVu0UnitVector(turn);
        }
    } else {
        if (!(plStatus & PL_STATUS_NO_MOVE)) {
            get_plNullMove(nullMove, turn);
            copyVec(move, nullMove);
            move[1] = 0.0f;
        } else {
            capVu0UnitVector(move);
            capVu0UnitVector(nullMove);
            capVu0UnitVector(turn);
        }
    }
    /* Other bodies and hits push the character. tokusyuMove replaces the normal movement while tokusyu_flag is set. */
    plFlag &= ~PLFLG_OBA_HIT;
    if (!(emBaseFlg2 & EMBASEFLG2_NO_OBA)) {
        cOba *body = &oba;
        if (body->Oba_ck_hit(1)) {
            VEC push;
            copyVec(push, body->push);
            if (tokusyu_flag)
                capVu0AddVectorXYZ(tokusyuMove, push, tokusyuMove);
            else
                capVu0AddVectorXYZ(move, push, move);
            plFlag |= PLFLG_OBA_HIT;
        }
    }
    capVu0AddVectorXYZ(move, pushMove, move);
    capVu0UnitVector(pushMove);
    if (motStopTimer) {
        capVu0UnitVector(move);
        capVu0UnitVector(nullMove);
        capVu0UnitVector(turn);
    }
    if (tokusyu_flag)
        moveXZ(tokusyuMove, tokusyuTurn);
    else
        moveXZ(move, turn);
    floorFlag = 0;
    if (Flg_ck(Sys.debugFlag, DBG_PL_Y_MANUAL_CONTROL)) {
        if (Sys.pad[PAD_1].rawRightY > 0xB0) {
            if (Sys.pad[PAD_1].rawRightY > 0xF8)
                pos[1] += 8.0f;
            else
                pos[1] += 1.0f;
        }
        if (Sys.pad[PAD_1].rawRightY < 0x50) {
            if (Sys.pad[PAD_1].rawRightY < 8)
                pos[1] -= 8.0f;
            else
                pos[1] -= 1.0f;
        }
    } else if (!motStopTimer) {
        moveY();
    }
    if (emBaseFlg & EMBASEFLG_ATTR_EFF)
        zokusei_mark_eff_move();
    parts_rot_proc();
    PartsWorldCalc();
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    if (clothInfoTbl) {
        for (int i = 0; i < clothNum; i++) {
            if (!(seq & PL_SEQ_CLOTH_RESET))
                PenClothMove3(this, &clothInfoTbl[i], i);
            else
                PenClothReset(this, &clothInfoTbl[i]);
        }
    }
    seqSEChk();
    seqFootEffect(seq);
    seqLandEffect(seq);
    seqDownEffect(seq);
    seqRotControl(seq);
    seqCallCamVibe(seq);
    seqAtkRBitChk(seq);
    if (plStatus & PL_STATUS_ATK_R)
        setDefaultWepAttack(0);
    seqAtkLBitChk(seq);
    if (plStatus & PL_STATUS_ATK_L)
        setDefaultWepAttack(1);
    if (seqCallAtkREffChk(seq))
        setWepZanzouEff(0);
    if (seqCallAtkLEffChk(seq))
        setWepZanzouEff(1);
    if (seqCallWepAtkSeChk(seq))
        setWepAtkSe(seq);
    seqCallPlAtkVoiceChk(seq);
    seqFreeChk(seq);
    setBlockNo((int)(pos[2] / BLOCK_SIZE) * BLOCK_LINE_NUM + (int)(pos[0] / BLOCK_SIZE));
    if (plStatus & PL_STATUS_DM)
        plStatus |= PL_STATUS_NO_TURN;
    plMoveJoyCk();
    /* A character of the AI drops its item when it is defeated and fades out; it also fades out when it is far from the
       camera. */
    if (check_EmPl()) {
        if (emflg & EMFLG_DIE_EVENT) {
            plFlag &= ~PLFLG_FEVER_2;
            plFlag &= ~PLFLG_FEVER;
            if (itemTblNo) {
                ComboRewardCtrl.set_NewItem(itemTblNo, getWMat2()[3], 1);
                itemTblNo = 0;
                emflg &= ~EMFLG_DROP_ITEM;
            }
        }
        if (emflg & EMFLG_DIE) {
            if (alpha) {
                if (emBaseFlg & EMBASEFLG_DIE_SOON)
                    alpha = 0;
                else if (alpha > 8)
                    alpha -= 8;
                if (alpha <= 8)
                    vanish(this);
            } else if (state & OBJ_ACTIVE) {
                vanish(this);
            }
        } else if (camDist < EmCtrl.camFadeDist) {
            if (!(emBaseFlg & EMBASEFLG_NO_FADE) && (s8)alpha >= 0) {
                alpha += 16;
                if (alpha > ALPHA_OPAQUE)
                    alpha = ALPHA_OPAQUE;
            }
        } else if (alpha > 8) {
            alpha -= 8;
        } else {
            alpha = 0;
        }
    }
    stickAngle = Sys.pad[PAD_1].worldAngle;
}

/* Once per frame, except in a cutscene: takes over what was counted since the last frame (add... members: defeated
   enemies, items), picks up items, and runs the timers of the combo, the guard, the health and the gauge. For a character of the
   AI only the timers of the special attacks, of gamanDamage and of invincibleTime run. */
void cPl::plDataProc()
{
    if (rno1 == PL_RNO1_EVENT)
        return;
    plRyuhaTimeCalc();
    if (!check_EmPl()) {
        preEmDieCounter = emDieCounter;
        emDieCounter += addEmDieCounter;
        if (emDieCounter > COMBO_MAX)
            emDieCounter = COMBO_MAX;
        addEmDieCounter = 0;
        if (preEmDieCounter < 1000 && emDieCounter >= 1000)
            ComboRewardCtrl.rareLv = 1;
        preGetItemNum = nowGetItemNum;
        nowGetItemNum += addGetItemNum;
        addGetItemNum = 0;
        preGetItemRareNum = nowGetItemRareNum;
        nowGetItemRareNum += addGetItemRareNum;
        addGetItemRareNum = 0;
        u8 itemNo = ComboRewardCtrl.itemNum;
        if (itemNo)
            getItem(itemNo);
        if ((plFlag & PLFLG_EXP_ADD) && --expAddTime <= 0)
            plFlag &= ~PLFLG_EXP_ADD;
        plComboCalc();
        plGuardTimerCalc();
        plVitalCalc();
        plGaugeCalc();
        superComboStartCheck();
        if (!Flg_ck(Sys.roomFlag, ROOM_FLAG_BOSS_DIE) && !isEmDie() && ck_Moribund() && --moribundSeTime <= 0) {
            moribundSeTime = 57;
            plSeReq2D(PL_SE_BANK_CORE, CORE_SE_MORIBUND, 0, pos);
        }
        plFeverCalc();
    }
    if (gamanTime > 0)
        gamanTime--;
    else
        plGamanClear();
    invincibleMove();
}

void cPl::commonRelease()
{
    if (tobiNo >= 0 && tobiNo != TOBI_NONE) {
        TobiCtrl.Tobi_Cancel(tobiNo);
        tobiNo = TOBI_NONE;
    }
    state &= ~OBJ_ACTIVE;
    freeYarareAtWork();
    oba.Oba_free();
    effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, this, 0);
    setRno0123(0, 0, 0, 0);
    ckPlFlagBits = 0;
    plFlag = 0;
    plStatus = 0;
    plStatusOld = 0;
    dmStatus = 0;
    dmStatusOld = 0;
    spStatFlag = 0;
    resetAttackStep();
    emBaseFlg2 = 0;
    if (check_EmPl())
        setNowAct(0, atkTbl[atkTblNo]);
}

/* The action of this frame: reads the buttons, then calls the function for rno1, one r1_...() for each PL_RNO1_... value.
   Called by Main() while rno0 is PL_RNO0_MOVE. */
void cPl::r0_move()
{
    sub_move();
    switch (rno1) {
    case PL_RNO1_WAIT:
        r1_wait();
        break;
    case PL_RNO1_RUN:
        r1_run();
        break;
    case PL_RNO1_GUARD_LOOP:
        r1_guardLoop();
        break;
    case PL_RNO1_GUARDING:
        r1_guarding();
        break;
    case PL_RNO1_GUARD_HAJIKI:
        r1_guard_hajiki();
        break;
    case PL_RNO1_ATK_HAJIKARE:
        r1_atk_hajikare();
        break;
    case PL_RNO1_JUMP_READY:
        r1_jumpReady();
        break;
    case PL_RNO1_JUMP_U:
        r1_jumpU();
        break;
    case PL_RNO1_JUMP_D:
        r1_jumpD();
        break;
    case PL_RNO1_JUMP_LAND:
        r1_jumpLand();
        break;
    case PL_RNO1_KAIHI:
        r1_kaihi();
        break;
    case PL_RNO1_DOWN_KAIHI:
        r1_down_kaihi();
        break;
    case PL_RNO1_KAKKU:
        r1_Kakku();
        break;
    case PL_RNO1_KAKKU_LAND:
        r1_KakkuLand();
        break;
    case PL_RNO1_TAME:
        r1_Tame();
        break;
    case PL_RNO1_L_ATTACK:
        r1_lAttack();
        break;
    case PL_RNO1_L_ATTACK_BACK:
        r1_lAttackBack();
        break;
    case PL_RNO1_L2_ATTACK:
        r1_l2Attack();
        break;
    case PL_RNO1_L2_ATTACK_BACK:
        r1_l2AttackBack();
        break;
    case PL_RNO1_L_ATTACK_JUMP:
        r1_lAttackJump();
        break;
    case PL_RNO1_H_ATTACK_JUMP:
        r1_hAttackJump();
        break;
    case PL_RNO1_RYUHA0:
        r1_Attack_ryuha0();
        break;
    case PL_RNO1_RYUHA1:
        r1_Attack_ryuha1();
        break;
    case PL_RNO1_RYUHA2:
        r1_Attack_ryuha2();
        break;
    case PL_RNO1_RYUHA3:
        r1_Attack_ryuha3();
        break;
    case PL_RNO1_RYUHA4:
        r1_Attack_ryuha4();
        break;
    case PL_RNO1_RYUHA5:
        r1_Attack_ryuha5();
        break;
    case PL_RNO1_RYUHA6:
        r1_Attack_ryuha6();
        break;
    case PL_RNO1_RYUHA7:
        r1_Attack_ryuha7();
        break;
    case PL_RNO1_RYUHA8:
        r1_Attack_ryuha8();
        break;
    case PL_RNO1_RYUHA9:
        r1_Attack_ryuha9();
        break;
    case PL_RNO1_SP_PREPARE:
        r1_spPrepare();
        break;
    case PL_RNO1_SP_COMBO:
        r1_spCombo();
        break;
    case PL_RNO1_L_ATTACK_KAKKU:
        r1_lAttackKakku();
        break;
    case PL_RNO1_H_ATTACK_KAKKU:
        r1_hAttackKakku();
        break;
    case PL_RNO1_L_DAMAGE:
        r1_lDamage();
        break;
    case PL_RNO1_HIKIYOSE:
        r1_Hikiyose();
        break;
    case PL_RNO1_FLY_DAMAGE:
        r1_flyDamage();
        break;
    case PL_RNO1_FLY_BOUND_DAMAGE:
        r1_flyBoundDamage();
        break;
    case PL_RNO1_HUTTOBI_DAMAGE:
        r1_huttobiDamage();
        break;
    case PL_RNO1_DOWN_DAMAGE:
        r1_DownDamage();
        break;
    case PL_RNO1_UTU_DOWN_DAMAGE:
        r1_UtuDownDamage();
        break;
    case PL_RNO1_AO_DOWN_DAMAGE:
        r1_AoDownDamage();
        break;
    case PL_RNO1_UTU_OKI_DAMAGE:
        r1_utu_okiDamage();
        break;
    case PL_RNO1_AO_OKI_DAMAGE:
        r1_ao_okiDamage();
        break;
    case PL_RNO1_PIYO:
        r1_piyo_Damage();
        break;
    case PL_RNO1_UKI_AO_START_DAMAGE:
        r1_uki_ao_start_Damage();
        break;
    case PL_RNO1_UKI_AO_LOOP_DAMAGE:
        r1_uki_ao_loop_Damage();
        break;
    case PL_RNO1_UKI_AO_KAITEN_DAMAGE:
        r1_uki_ao_kaiten_Damage();
        break;
    case PL_RNO1_BOUND_DAMAGE:
        r1_bound_Damage();
        break;
    case PL_RNO1_KABE_DWON_DAMAGE:
        r1_kabe_dwon_Damage();
        break;
    case PL_RNO1_SIBIRE_DAMAGE:
        r1_sibireDamage();
        break;
    case PL_RNO1_UMA_RIDE:
        r1_umaRide();
        break;
    case PL_RNO1_UMA_GETDOWN:
        r1_umaGetdown();
        break;
    case PL_RNO1_UMA_WAIT:
        r1_umaWait();
        break;
    case PL_RNO1_UMA_RUN:
        r1_umaRun();
        break;
    case PL_RNO1_UMA_STOP:
        r1_umaStop();
        break;
    case PL_RNO1_UMA_L_ATTACK:
        r1_umalAttack();
        break;
    case PL_RNO1_UMA_H_ATTACK:
        r1_umahAttack();
        break;
    case PL_RNO1_UMA_DAMAGE:
        r1_umaDamage();
        break;
    case PL_RNO1_UMA_BUTTOBI:
        r1_umaButtobi();
        break;
    case PL_RNO1_UMA_RUN_START:
        r1_umaRunStart();
        break;
    case PL_RNO1_DIE:
        r1_Die();
        break;
    case PL_RNO1_FLY_DIE:
        r1_fly_Die();
        break;
    case PL_RNO1_EVENT:
        r1_event();
        break;
    }
}

/* Turns the pressed buttons (padBit) into actions (padTrg, padOn). */
void cPl::sub_move()
{
    setPlPadData();
    padOn = 0;
    if (!seqNoButtonChk(motion.motion[MOTION_HALF_0].seqFlag)) {
        if (padBitTrg & PL_PAD_BIT_JUMP) {
            padTrg |= PL_PAD_JUMP;
            padTrg &= ~(PL_PAD_L_ATTACK | PL_PAD_L2_ATTACK);
        }
        if (padBit & PL_PAD_BIT_L1)
            padOn |= PL_PAD_GUARD;
        if (padBitTrg & PL_PAD_BIT_ATTACK) {
            if (!(plFlag & PLFLG_AIR)) {
                if (padBit & PL_PAD_BIT_R1) {
                    padTrg |= PL_PAD_RYUHA0;
                } else if (rno1 == PL_RNO1_L_ATTACK || rno1 == PL_RNO1_L2_ATTACK) {
                    if (!(padTrg & (PL_PAD_RYUHA0 | PL_PAD_RYUHA1 | PL_PAD_JUMP | PL_PAD_SP_COMBO)))
                        padTrg |= PL_PAD_L_ATTACK;
                } else {
                    padTrg |= PL_PAD_L_ATTACK;
                }
            } else {
                padTrg |= PL_PAD_L_ATTACK;
            }
        }
        if (padBitTrg & PL_PAD_BIT_ATTACK_2) {
            if (!(plFlag & PLFLG_AIR)) {
                if (padBit & PL_PAD_BIT_R1) {
                    padTrg |= PL_PAD_RYUHA1;
                } else if (rno1 == PL_RNO1_L_ATTACK || rno1 == PL_RNO1_L2_ATTACK) {
                    if (!(padTrg & (PL_PAD_RYUHA0 | PL_PAD_RYUHA1 | PL_PAD_JUMP | PL_PAD_SP_COMBO)))
                        padTrg |= PL_PAD_L2_ATTACK;
                } else {
                    padTrg |= PL_PAD_L2_ATTACK;
                }
            } else {
                padTrg |= PL_PAD_L2_ATTACK;
            }
        }
    }
    if (padBitTrg & PL_PAD_BIT_SPECIAL)
        padTrg |= PL_PAD_SP_COMBO;
    padOnAll |= padOn;
}

/* The player stands. */
void cPl::r1_wait()
{
    switch (rno2) {
    case 0: {
        resetWepMove();
        u8 no = get_wait_motNo();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        resetWepMove();
        resetAttackStep();
        if (!(plStatusOld & PL_STATUS_WAIT))
            plPadInputClear();
        rno2 = 1;
    }
        /* fall through */
    case 1: /* until the player wants something else */
        plStatus |= PL_STATUS_FREE;
        plStatus |= PL_STATUS_WAIT;
        if (!motStopTimer)
            motion.moveMotion();
        checkPadChangeAction(NULL);
        break;
    }
}

/* The player runs. */
void cPl::r1_run()
{
    switch (rno2) {
    case 0: {
        resetWepMove();
        u8 no = get_run_motNo();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        if (!(plStatusOld & PL_STATUS_WAIT))
            plPadInputClear();
        rno2 = 1;
    }
        /* fall through */
    case 1: /* until the stick is released or the player wants something else */
        plStatus |= PL_STATUS_FREE;
        plStatus |= PL_STATUS_WAIT | PL_STATUS_RUN;
        cMotion2 *m = &motion;
        setPlMotionSpeed(this, runSpeedRate);
        if (!motStopTimer)
            m->moveMotion();
        checkPadChangeAction(NULL);
        if (rno1 == PL_RNO1_RUN && Pl_Keyck_run())
            setRno12(PL_RNO1_WAIT, 0);
        break;
    }
}

int cPl::Pl_Keyck_run()
{
    return (padBit & PL_PAD_BIT_MOVE) == 0;
}

/* The player holds up the guard. LORD_ITSUKI and LORD_YUKIMURA have additions of their own. */
void cPl::r1_guardLoop()
{
    plStatus |= PL_STATUS_FREE;
    switch (rno2) {
    case 0: { /* raises the guard; LORD_ITSUKI starts with the standing motion, unless the last motion was a guard or a dodge */
        if (!(plStatusOld & (PL_STATUS_KAIHI | PL_STATUS_GUARD))) {
            plSeReq3D(PL_SE_BANK_PLCOM, PLCOM_SE_GUARD, pos);
            plSeReq3D(PL_SE_BANK_PL, PL_SE_GUARD, pos);
        }
        int plId = get_PlId();
        if (plId == LORD_ITSUKI) {
            u32 motionNo = motion.motion[MOTION_HALF_0].motionNo;
            cMotion2 *m = &motion;
            switch (motionNo) {
            case PL_MOT_GUARD:
            case PL_MOT_GUARDING:
            case PL_MOT_KAIHI_B:
            case 9: /* no state of this class plays it */
            case PL_MOT_GUARD_HAJIKI:
            case PL_MOT_KAIHI_M:
            case PL_MOT_KAIHI_R:
            case PL_MOT_KAIHI_L:
                m->setMotion(motionPtr, PL_MOT_GUARD, NULL, 0, sequencePtr, PL_MOT_GUARD, 0.0f, 10.0f,
                                 _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
                timer = -1;
                break;
            default:
                m->setMotion(motionPtr, PL_MOT_WAIT, NULL, 0, sequencePtr, PL_MOT_WAIT, 21.0f, 0.0f,
                                 _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
                timer = 0;
                break;
            }
        } else {
            if (plId == LORD_YUKIMURA)
                timer = 3;
            motion.setMotion(motionPtr, PL_MOT_GUARD, NULL, 0, sequencePtr, PL_MOT_GUARD, 0.0f, 10.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        }
        resetWepMove();
        resetAttackStep();
        rno2++;
    }
        /* fall through */
    case 1: { /* guards; LORD_ITSUKI changes to the guard motion here, LORD_YUKIMURA makes a sound every 9 frames */
        int plId = get_PlId();
        if (plId == LORD_ITSUKI) {
            if (timer == 0) {
                if (!motStopTimer)
                    timer++;
            } else if (timer > 0) {
                motion.setMotion(motionPtr, PL_MOT_GUARD, NULL, 0, sequencePtr, PL_MOT_GUARD, 0.0f, 10.0f,
                                 _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
                timer = -1;
            }
        } else if (plId == LORD_YUKIMURA) {
            if (--timer <= 0) {
                timer = 9;
                plSeReq3D(PL_SE_BANK_PLCOM, PLCOM_SE_GUARD_YUKIMURA, pos);
            }
        }
        guard_loop_main();
        break;
    }
    }
}

/* While the guard is up. The movement contained in the motion is added to the position here and once more by Main(). */
void cPl::guard_loop_main()
{
    plStatus |= PL_STATUS_GUARD_LOOP;
    if (!motStopTimer) {
        VEC move;
        VEC turn;
        motion.moveMotion();
        get_plNullMove(move, turn);
        motion.addNullMove(move, turn);
    }
    checkPadChangeAction(NULL);
}

/* The guard has stopped an attack, which pushes the player back. */
void cPl::r1_guarding()
{
    switch (rno2) {
    case 0: /* stops the attack */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_GUARDING, NULL, 0, sequencePtr, PL_MOT_GUARDING, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_COM_GUARD, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_NECK)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        plSeReq3D(PL_SE_BANK_PLCOM, PLCOM_SE_GUARDING, pos);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_GUARDING, pos);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = -dmZmove;
        if (dmMove[2] < -5.0f)
            dmMove[2] = -5.0f;
        rno2 = 1;
        /* fall through */
    case 1: /* is pushed back until the motion ends */
        plStatus |= PL_STATUS_GUARD;
        if (!motStopTimer) {
            MTX mat;
            dmMove[2] *= 0.8f;
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            set_SpStatData_1(SP_STAT_SPEED, 1.2f);
            sceVu0RotMatrixY(mat, unitMat, ang[1]);
            sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

void cPl::r1_guarding_end_ck()
{
}

/* The guard went up just in time: the attack is parried. */
void cPl::r1_guard_hajiki()
{
    setDmCnt(6);
    switch (rno2) {
    case 0: { /* the parry, which is an attack of its own */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_GUARD_HAJIKI, NULL, 0, sequencePtr, PL_MOT_GUARD_HAJIKI, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_GUARD_HAJIKI, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_NECK)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        ATK_CK_WORK atk;
        pl_AttackCk(&atk, 20.0f, pos, pos, CPL_ATK_TYPE_GUARD_HAJIKI, 1, 9);
        plSeReq3D(PL_SE_BANK_PLCOM, PLCOM_SE_GUARD_HAJIKI, pos);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_GUARD_HAJIKI, pos);
        rno2 = 1;
    }
        /* fall through */
    case 1:
        plStatus |= PL_STATUS_GUARD;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    case 2: /* never reached: a light attack out of the guard */
        setAttackType(CPL_ATK_TYPE_GUARD_HAJIKI);
        motion.setMotion(motionPtr, PL_MOT_L_ATTACK, NULL, 0, sequencePtr, PL_MOT_L_ATTACK, 0.0f, 30.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        attackStep = 1;
        rno2++;
        plPadInputClear();
        /* fall through */
    case 3:
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                setRno12(PL_RNO1_L_ATTACK_BACK, 0);
            plStatus |= PL_STATUS_ATTACK_END;
        }
        break;
    }
}

/* The attack of the player was parried. */
void cPl::r1_atk_hajikare()
{
    plStatus |= PL_STATUS_ATK_HAJIKARE;
    switch (rno2) {
    case 0: /* staggers back */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_ATK_HAJIKARE, NULL, 0, sequencePtr, PL_MOT_ATK_HAJIKARE, 0.0f, 75.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_ATK_HAJIKARE, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_NECK)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        plSeReq3D(PL_SE_BANK_PLCOM, PLCOM_SE_GUARDING, pos);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_ATK_HAJIKARE, pos);
        rno2 = 1;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = 0.4f;
        dmMove[3] = 1.0f;
        timer = 0;
        /* fall through */
    case 1: /* for 59 frames, with dust or water under both feet; dmMove only measures the time here, it moves nobody */
        if (!motStopTimer) {
            timer++;
            motion.moveMotion();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
            dmMove[2] *= 0.95f;
            if (dmMove[2] <= 0.02f) {
                dmMove[2] = 0.0f;
                rno2++;
            }
            timer++;
            if (timer % 3 == 0) {
                VEC effPos;
                f32 (*mat)[4] = getPartsPtr(jntNo[CPL_JNT_TBL_FOOT_L])->getWMat2();
                if (floorFlag & FLOOR_WATER) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    effPos[0] = mat[3][0];
                    effPos[1] = y;
                    effPos[2] = mat[3][2];
                    effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else {
                    u32 no = effect_sys.plLefEffCall(0, floorFlag);
                    if (no != cEFF_SYSTEM::EFF_NONE)
                        effect_sys.emi_set(no, mat[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
                mat = getPartsPtr(jntNo[CPL_JNT_TBL_FOOT_R])->getWMat2();
                if (floorFlag & FLOOR_WATER) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    effPos[0] = mat[3][0];
                    effPos[1] = y;
                    effPos[2] = mat[3][2];
                    effect_sys.emi_set(EFF_COM_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else {
                    u32 no = effect_sys.plLefEffCall(0, floorFlag);
                    if (no != cEFF_SYSTEM::EFF_NONE)
                        effect_sys.emi_set(no, mat[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
            }
        }
        break;
    case 2: { /* starts the standing motion */
        plStatus |= PL_STATUS_NO_TURN;
        resetWepMove();
        u8 no = get_wait_motNo();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 60.0f, _Motion::FLAG_LOOP);
        resetWepMove();
        resetAttackStep();
        rno2++;
    }
        /* fall through */
    case 3: /* until the motion ends or the player wants something else */
        if (!motStopTimer) {
            MTX mat;
            if (motion.moveMotion())
                setRno12(PL_RNO1_WAIT, 0);
            set_SpStatData_1(SP_STAT_SPEED, 1.2f);
            sceVu0RotMatrixY(mat, unitMat, dmAngY);
            sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
            checkPadChangeAction(NULL);
        }
        break;
    }
}

/* A hit that only makes the player flinch. */
void cPl::r1_lDamage()
{
    int no = PL_MOT_DM_14;
    switch (rno2) {
    case 0: /* starts to flinch: hit from the front with one of three motions, from behind with a fourth one */
        resetWepMove();
        if (Dest_ck(pos, ang[1], dm.pos, PI / 2.0f)) {
            u32 seNo;
            u8 kind = GameRnd() % 3;
            switch (kind) {
            case 0:
                if (GameRnd() & 1)
                    seNo = (GameRnd() & 3) + 0x34;
                else
                    seNo = (GameRnd() & 1) + 0x38;
                plSeReq3D(PL_SE_BANK_PL, seNo, pos);
                break;
            case 1:
                if (GameRnd() & 1) {
                    no = PL_MOT_DM_12;
                    seNo = (GameRnd() & 3) + 0x34;
                } else {
                    no = PL_MOT_DM_12;
                    seNo = (GameRnd() & 1) + 0x38;
                }
                plSeReq3D(PL_SE_BANK_PL, seNo, pos);
                break;
            case 2:
                if (GameRnd() & 1) {
                    no = PL_MOT_DM_13;
                    seNo = (GameRnd() & 3) + 0x34;
                } else {
                    no = PL_MOT_DM_13;
                    seNo = (GameRnd() & 1) + 0x38;
                }
                plSeReq3D(PL_SE_BANK_PL, seNo, pos);
                break;
            }
        } else {
            no = GameRnd() % 1 + PL_MOT_DM_BACK;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        rno2 = 1;
        if (dmRepeat)
            timer3 = 0;
        /* fall through */
    case 1: /* flinches until the motion ends; with dmRepeat restarts once after ten frames, with less force */
        if (dmRepeat && ++timer3 > 10) {
            int parts = GameRnd() & 3;
            switch (parts) {
            case 0:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_SHOULDER_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_COLLARBONE_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_HIP_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_HIP_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            }
            dmZmove *= 0.3f;
            rno2 = 0;
            dmRepeat = 0;
        }
        plStatus |= PL_STATUS_DM;
        if (motion.motion[MOTION_HALF_0].motionNo == PL_MOT_DM_BACK)
            dmStatus |= PL_DMST_L_BACK;
        else
            dmStatus |= PL_DMST_L;
        if (!motStopTimer) {
            MTX mat;
            dmMove[2] *= 0.75f;
            if (motion.moveMotion() == _Motion::STATE_END)
                dm_to_normal();
            set_SpStatData_1(SP_STAT_SPEED, 1.2f);
            sceVu0RotMatrixY(mat, unitMat, dmAngY);
            sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
            if (check_EmPl() && (kaihiDir & PL_KAIHI_DM))
                dm_to_normal();
            plDmCancelActionCk();
        }
        break;
    }
}

/* The attacker pulls the player in. */
void cPl::r1_Hikiyose()
{
    MTX mat;

    plStatus |= PL_STATUS_DM | PL_STATUS_NO_TURN;
    dmStatus |= PL_DMST_HIKIYOSE;
    switch (rno2) {
    case 0: /* starts to fly; looks for the attacker, by uniqueId if it is not the player */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_HIKIYOSE, NULL, 0, sequencePtr, PL_MOT_HIKIYOSE, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
        plSeReq3D(PL_SE_BANK_PL, PL_SE_BLOWN, pos);
        rno2 = 1;
        if (dm.emflg & EMFLG_PL) {
            dmAngY = Muki_plus_y(pos, PlCtrl.pPl->pos, 0.0f, PI);
            ang[1] = -dmAngY;
            copyVec(dm.pos, PlCtrl.pPl->pos);
        } else {
            int isFound = 0;
            for (u32 i = 0; i < EmCtrl.actGroupNum; i++) {
                cEmGroupInfo::EM_GROUP_INFO *group = EmCtrl.actGroup[i];
                for (u32 j = 0; j < group->infoNum; j++) {
                    if (group->info[j].emId == dm.uniqueId) {
                        if (group->info[j].em) {
                            dmAngY = Muki_plus_y(pos, group->info[j].em->pos, 0.0f, PI);
                            ang[1] = -dmAngY;
                            copyVec(dm.pos, group->info[j].em->pos);
                        }
                        isFound = 1;
                        break;
                    }
                }
                if (isFound == 1)
                    break;
            }
        }
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = 2.0f;
        dmMove[3] = 1.0f;
        dmZmove = 0.0f;
        timer = 0;
        timer2 = GameRnd();
        /* fall through */
    case 1:
        setDmCnt(1);
        if (!motStopTimer) {
            if (motion.moveMotion())
                rno2++;
        }
        break;
    case 2: /* flies on */
        motion.setMotion(motionPtr, PL_MOT_HIKIYOSE_LOOP, NULL, 0, sequencePtr, PL_MOT_HIKIYOSE_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        timer2 = 0;
        rno2++;
        /* fall through */
    case 3: /* until the attacker is close or 40 frames have passed; dmMove[2] stays 2, so the last condition is never true */
        setDmCnt(5);
        if (!motStopTimer) {
            timer++;
            motion.moveMotion();
            plStatus |= PL_STATUS_DOWN_KAIHI_OK;
            f32 dist = capVu0LengthAB(dm.pos, pos);
            if (timer > 40 || dist < 20.0f || fabsf(dmMove[2]) < 0.1f) {
                plFlag &= ~PLFLG_AIR;
                setRno12(PL_RNO1_L_DAMAGE, 0);
            }
            plDmCancelActionCk();
        }
        break;
    }
    set_SpStatData_1(SP_STAT_SPEED, 1.2f);
    sceVu0RotMatrixY(mat, unitMat, dmAngY);
    sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
}

/* A hit has thrown the player up into the air. */
void cPl::r1_flyDamage()
{
    plStatus |= PL_STATUS_DOWN_KAIHI_OK;
    dmStatus |= PL_DMST_FLY;
    switch (rno2) {
    case 0:
        plStatus |= PL_STATUS_JUMP_U;
        plFlag |= PLFLG_AIR;
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_FLY, NULL, 0, sequencePtr, PL_MOT_FLY, 0.0f, 0.0f, 0);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
        plSeReq3D(PL_SE_BANK_PL, PL_SE_BLOWN, pos);
        if (!check_EmPl())
            setDmCnt(40);
        timer = 0;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        copyVec(airMove, unitVec);
        rno2++;
        /* fall through */
    case 1: /* flies until it is on the ground again */
        plStatus |= PL_STATUS_DM;
        if (!motStopTimer) {
            dmMove[2] *= 0.8f;
            motion.moveMotion();
        }
        if (speedY < 0.0f && (plFlag & PLFLG_GROUND)) {
            plFlag &= ~PLFLG_AIR;
            setRno12(PL_RNO1_BOUND_DAMAGE, 0);
            dmLandEffSet();
        }
        plDmCancelActionCk();
        break;
    }
}

/* A bounce after a flight. Not in use: no state leads here, r1_bound_Damage() is the one that runs. */
void cPl::r1_flyBoundDamage()
{
    dmStatus |= PL_DMST_FLY_BOUND;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_FLY_BOUND, NULL, 0, sequencePtr, PL_MOT_FLY_BOUND, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP);
        resetAttackStep();
        plPadInputClear();
        rno2++;
        /* fall through */
    case 1:
        setDmCnt(5);
        plStatus |= PL_STATUS_DM;
        if (!motStopTimer) {
            if (motion.moveMotion())
                setRno12(PL_RNO1_BOUND_DAMAGE, 0);
        }
        break;
    }
}

/* A hit knocks the player away. There are two sets of motions, chosen at random (timer), but after the first motion
   the motions of the other set follow. */
void cPl::r1_huttobiDamage()
{
    plStatus |= PL_STATUS_DM | PL_STATUS_NO_TURN;
    dmStatus |= PL_DMST_HUTTOBI;
    switch (rno2) {
    case 0: /* starts to fly, facing the attacker */
        resetWepMove();
        timer = 0;
        if (GameRnd() & 1)
            timer = 1;
        if (timer == 1) {
            motion.setMotion(motionPtr, PL_MOT_HUTTOBI_KAITEN, NULL, 0, sequencePtr, PL_MOT_HUTTOBI_KAITEN, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        } else {
            motion.setMotion(motionPtr, PL_MOT_HUTTOBI, NULL, 0, sequencePtr, PL_MOT_HUTTOBI, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        }
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
        plSeReq3D(PL_SE_BANK_PL, PL_SE_BLOWN, pos);
        rno2 = 1;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = -dmZmove;
        dmMove[3] = 1.0f;
        ang[1] = Muki_plus_y(pos, dm.pos, 0.0f, PI);
        rno2++; /* a slip: rno2 is already 1 */
        /* fall through */
    case 1: /* flies on; runs for one frame only, because rno2 was counted up once too often */
        if (!motStopTimer) {
            if (motion.moveMotion())
                rno2++;
            dmMove[2] *= 0.97f;
        }
        break;
    case 2: /* flies on */
        if (timer == 1) {
            motion.setMotion(motionPtr, PL_MOT_HUTTOBI_LOOP, NULL, 0, sequencePtr, PL_MOT_HUTTOBI_LOOP, 0.0f, 20.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        } else {
            motion.setMotion(motionPtr, PL_MOT_HUTTOBI_KAITEN_LOOP, NULL, 0, sequencePtr, PL_MOT_HUTTOBI_KAITEN_LOOP, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        }
        timer2 = 0;
        rno2++;
        /* fall through */
    case 3: /* flies until it is on the ground and slow enough, or hits a wall */
        setDmCnt(5);
        if (!motStopTimer) {
            motion.moveMotion();
            plStatus |= PL_STATUS_DOWN_KAIHI_OK;
            if ((plFlag & PLFLG_GROUND) && fabsf(dmMove[2]) < 1.5f) {
                rno2++;
                plFlag &= ~PLFLG_AIR;
                dmLandEffSet();
            }
            dmMove[2] *= 0.96f;
            plDmCancelActionCk();
            if (timer2 <= 0) {
                if (plFlag & PLFLG_KABE) {
                    dmZmove = 0.0f;
                    setRno12(PL_RNO1_KABE_DWON_DAMAGE, 0);
                }
            } else {
                timer2--;
            }
        }
        break;
    case 4: /* lands */
        if (timer == 1) {
            motion.setMotion(motionPtr, PL_MOT_HUTTOBI_LAND, NULL, 0, sequencePtr, PL_MOT_HUTTOBI_LAND, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        } else {
            motion.setMotion(motionPtr, PL_MOT_HUTTOBI_KAITEN_LAND, NULL, 0, sequencePtr, PL_MOT_HUTTOBI_KAITEN_LAND, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        }
        rno2++;
        /* fall through */
    case 5: /* slides until the motion ends, or hits a wall */
        setDmCnt(5);
        if (!motStopTimer) {
            plStatus |= PL_STATUS_DOWN_KAIHI_OK;
            if (motion.moveMotion())
                rno2++;
            dmMove[2] *= 0.98f;
            plDmCancelActionCk();
            if (plFlag & PLFLG_KABE) {
                dmZmove = 0.0f;
                setRno12(PL_RNO1_KABE_DWON_DAMAGE, 0);
            }
        }
        break;
    case 6: /* bounces */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_BOUND, NULL, 0, sequencePtr, PL_MOT_BOUND, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 7: /* until the motion ends, with dust; then it lies on its back */
        dmStatus |= PL_DMST_FLY_BOUND;
        plStatus |= PL_STATUS_DOWN_KAIHI_OK;
        if (!motStopTimer) {
            if (motion.moveMotion())
                setRno12(PL_RNO1_AO_DOWN_DAMAGE, 0);
        }
        dmMove[2] *= 0.98f;
        if (Game.get_pRoom()->get_gameFrameCnt() % 3 == 0) {
            cParts *parts = getPartsPtr(jntNo[CPL_JNT_TBL_ROOT]);
            u32 no = effect_sys.plLefEffCall(0, floorFlag);
            if (no != cEFF_SYSTEM::EFF_NONE)
                effect_sys.emi_set(no, parts->getWMat2()[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        break;
    }
    MTX mat;
    set_SpStatData_1(SP_STAT_SPEED, 1.2f);
    sceVu0RotMatrixY(mat, unitMat, ang[1]);
    sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
}

/* A hit makes the player fall down on the spot. */
void cPl::r1_DownDamage()
{
    plStatus |= PL_STATUS_DM;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_DOWN, NULL, 0, sequencePtr, PL_MOT_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
        if (GameRnd() & 4)
            plSeReq3D(PL_SE_BANK_PL, GameRnd() % 3 + 0x2D, pos);
        rno2++;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        timer = 0;
        if (dmRepeat)
            timer3 = 0;
        /* fall through */
    case 1: /* falls; with dmRepeat restarts once after ten frames; then lies face down */
        if (dmRepeat && ++timer3 > 10) {
            int parts = GameRnd() & 3;
            switch (parts) {
            case 0:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_SHOULDER_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_COLLARBONE_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_HIP_R)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_COM_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_HIP_L)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_HIT, 0, 0);
                break;
            }
            dmZmove *= 0.3f;
            rno2 = 0;
            dmRepeat = 0;
        }
        if (!check_EmPl()) {
            setDmCnt(2);
            if (++timer < 20)
                dmStatus |= PL_DMST_FALL;
            else
                dmStatus |= PL_DMST_DOWN;
        } else {
            int isLong = 0;
            timer++;
            if ((dm.emflg & EMFLG_PL) && PlCtrl.pPl->getId() == LORD_KENSHIN && dm.atk.type == CPL_ATK_TYPE_L)
                isLong = dm.atk.no == 8;
            if (isLong) {
                if (timer < 40)
                    dmStatus |= PL_DMST_L;
                else
                    dmStatus |= PL_DMST_DOWN;
            } else {
                if (timer < 70)
                    dmStatus |= PL_DMST_L;
                else
                    dmStatus |= PL_DMST_DOWN;
            }
        }
        if (!motStopTimer) {
            dmMove[2] *= 0.8f;
            if (motion.moveMotion())
                setRno12(PL_RNO1_UTU_DOWN_DAMAGE, 0);
        }
        break;
    }
}

/* The player lies face down. */
void cPl::r1_UtuDownDamage()
{
    plStatus |= PL_STATUS_DM;
    dmStatus |= PL_DMST_DOWN;
    switch (rno2) {
    case 0: /* lies down */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_UTU_DOWN, NULL, 0, sequencePtr, PL_MOT_UTU_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* lies for 20 frames */
        timer++;
        if (!motStopTimer)
            motion.moveMotion();
        if (timer > 20)
            setRno12(PL_RNO1_UTU_OKI_DAMAGE, 0);
        break;
    }
}

/* The player lies face up. */
void cPl::r1_AoDownDamage()
{
    plStatus |= PL_STATUS_DM;
    dmStatus |= PL_DMST_DOWN;
    switch (rno2) {
    case 0: /* lies down */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_AO_DOWN, NULL, 0, sequencePtr, PL_MOT_AO_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* lies for 20 frames */
        timer++;
        if (!motStopTimer)
            motion.moveMotion();
        if (timer > 20)
            setRno12(PL_RNO1_AO_OKI_DAMAGE, 0);
        break;
    }
}

/* The player gets up from lying face down. */
void cPl::r1_utu_okiDamage()
{
    plStatus |= PL_STATUS_DM;
    if (!check_EmPl())
        setDmCnt(3);
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_UTU_OKI, NULL, 0, sequencePtr, PL_MOT_UTU_OKI, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        if (++timer < 20)
            dmStatus |= PL_DMST_DOWN;
        else
            dmStatus |= PL_DMST_OKI;
        if (!motStopTimer) {
            if (motion.moveMotion())
                dm_to_normal();
        }
        break;
    }
}

/* The player hits the ground after a flight and bounces. */
void cPl::r1_bound_Damage()
{
    plStatus |= PL_STATUS_DM;
    dmStatus |= PL_DMST_FLY_BOUND;
    switch (rno2) {
    case 0: { /* bounces */
        resetWepMove();
        int no = PL_MOT_BOUND;
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        rno2++;
        timer = 0;
    }
        /* fall through */
    case 1: /* when the motion ends, lies face up */
        if (!motStopTimer) {
            dmMove[2] *= 0.7f;
            if (motion.moveMotion())
                setRno12(PL_RNO1_AO_DOWN_DAMAGE, 0);
            timer++;
            if (dm.emflg & EMFLG_PL) {
                if (PlCtrl.pPl->getId() == LORD_NOUHIME && dm.atk.type == CPL_ATK_TYPE_L) {
                    if (dmComboNum >= 2)
                        setDmCnt(2);
                } else {
                    if (dmComboNum >= 3)
                        setDmCnt(2);
                }
            } else {
                setDmCnt(2);
            }
        }
        break;
    }
}

/* The player gets up from lying face up. */
void cPl::r1_ao_okiDamage()
{
    plStatus |= PL_STATUS_DM;
    if (!check_EmPl())
        setDmCnt(3);
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_AO_OKI, NULL, 0, sequencePtr, PL_MOT_AO_OKI, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 0;
        rno2++;
        /* fall through */
    case 1:
        if (++timer < 20)
            dmStatus |= PL_DMST_DOWN;
        else
            dmStatus |= PL_DMST_OKI;
        if (!motStopTimer) {
            if (motion.moveMotion())
                dm_to_normal();
        }
        break;
    }
}

/* The player is stunned. */
void cPl::r1_piyo_Damage()
{
    dmStatus |= PL_DMST_PIYO;
    switch (rno2) {
    case 0: /* begins to sway */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_PIYO, NULL, 0, sequencePtr, PL_MOT_PIYO, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 240;
        plSeReq3D(PL_SE_BANK_PL, PL_SE_PIYO, pos);
        rno2++;
        /* fall through */
    case 1: { /* sways for 240 frames; moving the stick or pressing the direction buttons shortens the time and speeds up the motion */
        timer--;
        f32 speed = getPlMotionSpeed(this);
        if (plPiyoGachaCk() == 1) {
            timer -= 4;
            speed += 1.0f;
            if (speed > 3.0f)
                speed = 3.0f;
        } else {
            speed -= 0.5f;
            if (speed <= 1.0f)
                speed = 1.0f;
        }
        cMotion2 *m = &motion;
        setPlMotionSpeed(this, speed);
        if (!motStopTimer)
            m->moveMotion();
        if (timer <= 0) {
            rno2++;
            m->setMotion(motionPtr, PL_MOT_PIYO_END, NULL, 0, sequencePtr, PL_MOT_PIYO_END, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE);
        }
        if (timer & 1)
            effect_sys.emi_set(EFF_COM_PIYO, NULL, NULL, partsMat(getPartsPtr(jntNo[CPL_JNT_TBL_HEAD])), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    }
    case 2: /* recovers until the motion ends */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                setDmCnt(60);
                plFlag &= ~PLFLG_PIYO;
                dm_to_normal();
            }
        }
        break;
    }
}

/* 1 = the player moves the stick or the direction buttons in this frame, to recover sooner. */
int cPl::plPiyoGachaCk()
{
    return (padBitTrg & PL_PAD_BIT_MOVE) != 0;
}

void cPl::r1_uki_ao_start_Damage()
{
    plStatus |= PL_STATUS_DM;
    dmStatus |= PL_DMST_FLY;
}

void cPl::r1_uki_ao_loop_Damage()
{
    plStatus |= PL_STATUS_DM;
    dmStatus |= PL_DMST_FLY;
}

void cPl::r1_uki_ao_kaiten_Damage()
{
    plStatus |= PL_STATUS_DM;
    dmStatus |= PL_DMST_FLY;
}

/* The player has hit a wall and falls down in front of it. */
void cPl::r1_kabe_dwon_Damage()
{
    plStatus |= PL_STATUS_DM;
    switch (rno2) {
    case 0: /* hits the wall */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_DOWN, NULL, 0, sequencePtr, PL_MOT_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_COM_KABE, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_TORSO)), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (plStatusOld & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
        if (GameRnd() & 4)
            plSeReq3D(PL_SE_BANK_PL, GameRnd() % 5 + 0x28, pos);
        timer = 0;
        rno2++;
        setDmCnt(motStopTimer + 40);
        copyVec(airMove, unitVec);
        /* fall through */
    case 1: /* falls; then lies face down */
        if (++timer < 60)
            dmStatus |= PL_DMST_FALL;
        else
            dmStatus |= PL_DMST_DOWN;
        if (!check_EmPl())
            setDmCnt(10);
        if (!motStopTimer) {
            if (motion.moveMotion()) {
                plFlag &= ~PLFLG_AIR;
                setRno12(PL_RNO1_UTU_DOWN_DAMAGE, 0);
            } else if (plFlag & PLFLG_GROUND) {
                plFlag &= ~PLFLG_AIR;
            }
        }
        break;
    }
}

/* The player dies on the ground: no health is left. */
void cPl::r1_Die()
{
    switch (rno2) {
    case 0: /* begins to fall */
        motion.setMotion(motionPtr, PL_MOT_DIE, NULL, 0, sequencePtr, PL_MOT_DIE, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
        if (check_EmPl())
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), plKind + 10, pos, 0, 0, 0, 0);
        rno2++;
        /* fall through */
    case 1: /* falls */
        plStatus |= PL_STATUS_DM;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2: /* lies there and may be removed (EMFLG_DIE) */
        emflg |= EMFLG_DIE;
        plStatus |= PL_STATUS_DM;
        if (!motStopTimer)
            motion.moveMotion();
        break;
    }
}

/* The player dies in the air. */
void cPl::r1_fly_Die()
{
    setDmCnt(2);
    plStatus |= PL_STATUS_DM;
    switch (rno2) {
    case 0: /* flies up */
        plFlag &= ~PLFLG_FEVER_2;
        plFlag |= PLFLG_AIR;
        plStatus |= PL_STATUS_JUMP_U;
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_FLY, NULL, 0, sequencePtr, PL_MOT_FLY, 0.0f, 0.0f, 0);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
        if (check_EmPl())
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), plKind + 10, pos, 0, 0, 0, 0);
        copyVec(airMove, unitVec);
        speedY = 80.0f * 0.01f;
        gravity = 9.0f * 0.01f;
        rno2++;
        /* fall through */
    case 1: /* until it is on the ground again */
        plStatus |= PL_STATUS_DM;
        if (!motStopTimer)
            motion.moveMotion();
        if (speedY < 0.0f && (plFlag & PLFLG_GROUND)) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        break;
    case 2: /* bounces */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_BOUND, NULL, 0, sequencePtr, PL_MOT_BOUND, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 3:
        plStatus |= PL_STATUS_DM;
        dmStatus |= PL_DMST_FLY_BOUND;
        if (!motStopTimer) {
            if (motion.moveMotion())
                rno2++;
        }
        break;
    case 4: /* lies face up */
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_AO_DOWN, NULL, 0, sequencePtr, PL_MOT_AO_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        /* fall through */
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion())
                rno2++;
        }
        break;
    case 6: /* may be removed (EMFLG_DIE) */
        emflg |= EMFLG_DIE;
        plStatus |= PL_STATUS_DM;
        if (!motStopTimer)
            motion.moveMotion();
        break;
    }
}

void cPl::r1_sibireDamage()
{
    resetAttackStep();
    plPadInputClear();
    if (plStatusOld & PL_STATUS_ATTACK)
        plStatus |= PL_STATUS_ATTACK_END;
    setRno12(PL_RNO1_PIYO, 0);
    r1_piyo_Damage();
}

void cPl::r1_jumpReady()
{
    setRno12(PL_RNO1_JUMP_U, 0);
    r1_jumpU();
}

/* A jump, on the way up. The buttons start an attack in the air or a glide. */
void cPl::r1_jumpU()
{
    int isNext = 0;
    switch (rno2) {
    case 0: { /* leaves the ground */
        rno2 = 1;
        plFlag |= PLFLG_AIR;
        plStatus |= PL_STATUS_JUMP_U;
        resetWepMove();
        u8 no = get_jumpU0_motNo();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, 0);
        resetAttackStep();
        plPadInputClear();
        jumpRateSet();
        plSeReq3D(PL_SE_BANK_PLCOM, PLCOM_SE_JUMP, pos);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_JUMP, pos);
        kakkuNum = 1;
    }
        /* fall through */
    case 1: /* rises until moveY() says that it falls (PL_STATUS_JUMP_D) */
    case 2: /* never reached */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (rno2 == 1) {
                    u8 no = get_jumpU_motNo();
                    motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, 0);
                } else {
                    u8 no = get_jumpD_motNo();
                    motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_LOOP);
                }
            }
            switch (getPlPadStat(NULL)) {
            case PL_PAD_STAT_L_ATTACK:
                setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                isNext = 1;
                break;
            case PL_PAD_STAT_L2_ATTACK:
                setRno12(PL_RNO1_H_ATTACK_JUMP, 0);
                isNext = 1;
                break;
            case PL_PAD_STAT_JUMP:
                if (kakkuOk && kakkuNum) {
                    setRno12(PL_RNO1_KAKKU, 0);
                    isNext = 1;
                    break;
                }
                /* fall through */
            case PL_PAD_STAT_RUN:
            default:
                copyVec(airMove, unitVec);
                break;
            }
            if (Pl_Keyck_jumpU()) {
                copyVec(airMove, unitVec);
                airMove[2] = airSpeed;
            }
        }
        if (!isNext && (plStatusOld & PL_STATUS_JUMP_D)) {
            setRno12(PL_RNO1_JUMP_D, 0);
            plStatus |= PL_STATUS_JUMP_D;
        }
        break;
    }
}

int cPl::Pl_Keyck_jumpU()
{
    return (padBit & PL_PAD_BIT_MOVE) != 0;
}

/* The player falls, after a jump or because there is no ground below. The buttons do the same as on the way up. */
void cPl::r1_jumpD()
{
    switch (rno2) {
    case 0: /* begins to fall */
    case 2: /* another motion has ended in the air: back to the falling motion */
        if (rno2 == 0) {
            rno2 = 1;
            plFlag |= PLFLG_AIR;
            plStatus |= PL_STATUS_JUMP_D;
            resetWepMove();
            int no = get_jumpD_motNo();
            if (plJumpMotCk()) {
                motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_LOOP);
            }
            resetAttackStep();
        } else {
            rno2 = 1;
            u8 no = get_jumpD_motNo();
            motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        }
        /* fall through */
    case 1: /* falls until the ground is reached */
        if (plFlag & PLFLG_GROUND) {
            setRno12(PL_RNO1_JUMP_LAND, 0);
            r1_jumpLand();
        } else if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (motion.motion[MOTION_HALF_0].motionNo != PL_MOT_JUMP_D)
                    rno2 = 2;
            }
            switch (getPlPadStat(NULL)) {
            case PL_PAD_STAT_L_ATTACK:
                setRno12(PL_RNO1_L_ATTACK_JUMP, 0);
                break;
            case PL_PAD_STAT_L2_ATTACK:
                setRno12(PL_RNO1_H_ATTACK_JUMP, 0);
                break;
            case PL_PAD_STAT_JUMP:
                if (kakkuOk && kakkuNum) {
                    setRno12(PL_RNO1_KAKKU, 0);
                    break;
                }
                /* fall through */
            case PL_PAD_STAT_RUN:
            default:
                copyVec(airMove, unitVec);
                break;
            }
            if (Pl_Keyck_jumpD()) {
                copyVec(airMove, unitVec);
                airMove[2] = airSpeed;
            }
        }
        break;
    }
}

int cPl::Pl_Keyck_jumpD()
{
    return (padBit & PL_PAD_BIT_MOVE) != 0;
}

/* The player lands after a jump. */
void cPl::r1_jumpLand()
{
    switch (rno2) {
    case 0: {
        rno2 = 1;
        plFlag &= ~PLFLG_AIR;
        resetWepMove();
        u8 no = get_jumpLand_motNo();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, 0);
        resetAttackStep();
        plPadInputClear();
        gravity = gravityDef;
        speedY = jumpSpeed;
    }
        /* fall through */
    case 1: /* until the motion ends or the player wants something else */
        plStatus |= PL_STATUS_JUMP_LAND;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                setRno12(PL_RNO1_WAIT, 0);
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* The motion of a dodge: from the direction of the stick relative to where the player faces, for the AI from kaihiDir. */
int cPl::getPl_Keyck_kaihi()
{
    int no = PL_MOT_KAIHI_M;
    f32 stick = 0.0f;
    if (!check_EmPl()) {
        if (padBitOld & PL_PAD_BIT_MOVE) {
            f32 angY = Adjust_theta(ang[1]);
            stick = Adjust_theta(Adjust_theta(stickAngle) - angY);
        }
        if (stick >= -PI / 4.0f && stick <= PI / 4.0f)
            no = PL_MOT_KAIHI_M;
        else if (stick >= PI / 4.0f && stick <= PI * 3.0f / 4.0f)
            no = PL_MOT_KAIHI_L;
        else if (stick >= -PI * 3.0f / 4.0f && stick <= -PI / 4.0f)
            no = PL_MOT_KAIHI_R;
        else if ((stick >= -PI && stick <= -PI * 3.0f / 4.0f) || (stick >= PI * 3.0f / 4.0f && stick <= PI))
            no = PL_MOT_KAIHI_B;
        return no;
    } else {
        no = PL_MOT_KAIHI_B;
        if (kaihiDir & PL_KAIHI_L)
            no = PL_MOT_KAIHI_L;
        if (kaihiDir & PL_KAIHI_R)
            no = PL_MOT_KAIHI_R;
        if (kaihiDir & PL_KAIHI_M)
            no = PL_MOT_KAIHI_M;
        if (kaihiDir & PL_KAIHI_B)
            no = PL_MOT_KAIHI_B;
        return no;
    }
}

void cPl::pl_kaihi_move()
{
}

/* A dodge, in the direction of getPl_Keyck_kaihi(). */
void cPl::r1_kaihi()
{
    if (!check_EmPl())
        setDmCnt(3);
    plStatus |= PL_STATUS_KAIHI;
    switch (rno2) {
    case 0: { /* starts the motion for this direction */
        resetWepMove();
        int no = getPl_Keyck_kaihi();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (get_PlId() != PL_ID_MECHA)
            plSeReq3D(PL_SE_BANK_PL, no == PL_MOT_KAIHI_M ? 0x22 : 0x23, pos);
        timer = 0;
        rno2++;
        if (check_EmPl())
            setDmCnt(20);
    }
        /* fall through */
    case 1: /* until the motion ends; PL_ID_MECHA has its own sound, at a frame that depends on the direction */
        plStatus |= PL_STATUS_NO_TURN;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
            if (get_PlId() != PL_ID_MECHA) {
                if (seq & PL_SEQ_EFF)
                    plSeReq3D(PL_SE_BANK_PLCOM, PLCOM_SE_KAIHI, pos);
            } else {
                switch (motion.motion[MOTION_HALF_0].motionNo) {
                case PL_MOT_KAIHI_M:
                    if (motFramePassCheck(10.0f))
                        SndSE.seReq3D(plEmBankNo, MECHA_SE_KAIHI, pos, 0, 0, 0, 0);
                    break;
                case PL_MOT_KAIHI_B:
                    if (motFramePassCheck(11.0f))
                        SndSE.seReq3D(plEmBankNo, MECHA_SE_KAIHI, pos, 0, 0, 0, 0);
                    break;
                default:
                    if (motFramePassCheck(0.0f))
                        SndSE.seReq3D(plEmBankNo, MECHA_SE_KAIHI, pos, 0, 0, 0, 0);
                    break;
                }
            }
        }
        break;
    }
}

/* The player recovers in the air after a hit and lands on the feet. */
void cPl::r1_down_kaihi()
{
    plStatus |= PL_STATUS_KAIHI;
    setDmCnt(2);
    switch (rno2) {
    case 0: /* turns over in the air, rising a little */
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_DOWN_KAIHI, NULL, 0, sequencePtr, PL_MOT_DOWN_KAIHI, 0.0f, 5.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        speedY = 40.0f * 0.01f;
        gravity = 3.5f * 0.01f;
        plFlag |= PLFLG_AIR;
        timer = 0;
        rno2++;
        /* fall through */
    case 1: /* until the motion ends (then the player falls) or the ground is reached */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plStatus |= PL_STATUS_JUMP_D;
                setDmCnt(40);
                gravity = gravityDef;
                setRno12(PL_RNO1_JUMP_D, 0);
            }
            if (Pl_Keyck_down_kaihi()) {
                copyVec(airMove, unitVec);
                airMove[2] = airSpeed / 3.0f;
            }
            if (speedY < 0.0f && (plFlag & PLFLG_GROUND)) {
                setRno12(PL_RNO1_JUMP_LAND, 0);
                r1_jumpLand();
            }
        }
        break;
    }
}

int cPl::Pl_Keyck_down_kaihi()
{
    return (padBit & PL_PAD_BIT_MOVE) != 0;
}

/* The player charges up (PLFLG_FEVER). An enemy may also make his men attack. */
void cPl::r1_Tame()
{
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_TAME, NULL, 0, sequencePtr, PL_MOT_TAME, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        resetWepMove();
        resetAttackStep();
        rno2 = 1;
        timer = 0;
        plFlag |= PLFLG_FEVER;
        effect_sys.emi_set(EFF_COM_ATK_UP, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (emflg & EMFLG_ENEMY) {
            if (EmCtrl.emDrawNumOld > 8 && GameRnd() > 128) {
                if (EmCtrl.bukaAtkOn == 0)
                    SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), plKind + 70, pos, 0, 0, 0, 0);
                EmCtrl.setBukaAtk(90);
            }
            for (int i = 0; i < WEP_MAX; i++) {
                if (plWep[i])
                    plWep[i]->wepFlag |= cPlWep::WEP_FLAG_RESET_MOVE;
            }
        }
        timer4 = 0;
        /* fall through */
    case 1: /* for 120 frames */
        plStatus |= PL_STATUS_FREE;
        if (!motStopTimer) {
            if (++timer > 120)
                setRno12(PL_RNO1_WAIT, 0);
            motion.moveMotion();
            if (get_PlId() == LORD_HOUJO)
                effect_sys.emi_set(EFF_TAME_16, NULL, NULL, partsMat(plWep[0]->getPartsPtr(0)), plWep[0], 0,
                                   cEFF_SYSTEM::EFF_KIND_0, cEFF_SYSTEM::EMI_SET_KEEP, 2);
            if (--timer4 <= 0) {
                timer4 = 27;
                plSeReq3D(PL_SE_BANK_PLCOM, PLCOM_SE_TAME, pos);
            }
        }
        break;
    }
}

/* The heavy attack in the air. */
void cPl::r1_hAttackJump()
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
        plPadInputClear();
        /* fall through */
    case 1:
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
                motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LOOP,
                                 0.0f, 0.0f, _Motion::FLAG_LOOP);
                plSeReq3D(PL_SE_BANK_PL, PL_SE_H_ATTACK_JUMP, pos);
            }
        }
        break;
    case 2: /* the attack: down to the ground */
        plStatus |= PL_STATUS_ATTACK;
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
            motion.setMotion(motionPtr, PL_MOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PL_MOT_H_ATTACK_JUMP_LAND,
                             0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
        break;
    case 3: { /* landing */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plPadInputClear();
                plStatus |= PL_STATUS_ATTACK_END;
                setRno12(PL_RNO1_WAIT, 0);
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & PL_SEQ_EFF)
            effect_sys.emi_set(EFF_COM_LAND, NULL, NULL, partsMat(plWep[0]->getPartsPtr(0)), plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
        if (seq & (PL_SEQ_CANCEL_NORM | PL_SEQ_CANCEL_ATK))
            resetAttackStep();
        checkPadChangeAction(&seq);
        break;
    }
    }
}

int cPl::r1_hAttackJump_sub()
{
    return 0;
}

/* A glide: moves to a height of 32 above the ground, up or down, then sinks slowly.
   dmMove[2] is this height, dmMove[3] the rest of the way to it. */
void cPl::r1_Kakku()
{
    switch (rno2) {
    case 0: /* measures the height of the ground; after an attack during a glide continues with 2 at once */
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_KAKKU) {
            rno2 = 2;
            motion.setMotion(motionPtr, PL_MOT_KAKKU, NULL, 0, sequencePtr, PL_MOT_KAKKU, 0.0f, 10.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        } else {
            VEC start;
            VEC end;
            VEC hitPos;
            u32 hit;
            start = pos;
            end = pos;
            start[1] = pos[1] + 5.0f;
            end[1] -= FLOOR_DEPTH;
            u32 *poly = cAD.HitCheck(hit, start, end, ATARI_GROUND_PL, 0, 0, NULL, NULL);
            if (hit) {
                cAD.getKoten(poly, 0, hitPos);
                dmMove[2] = hitPos[1] + 32.0f;
            } else {
                dmMove[2] = pos[1];
            }
            speedY = 0.0f;
            gravity = 0.0f;
            dmMove[3] = dmMove[2] - pos[1];
            motion.setMotion(motionPtr, PL_MOT_KAKKU_U, NULL, 0, sequencePtr, PL_MOT_KAKKU_U, 0.0f, 10.0f, 0);
        }
        copyVec(airMove, unitVec);
        break;
    case 1: /* moves to this height, slower and slower, until the motion ends */
        speedY = dmMove[3] / 8.0f;
        if (speedY >= 10.0f)
            speedY = 10.0f;
        dmMove[3] -= speedY;
        if (dmMove[3] < 10.0f * 0.01f && dmMove[3] > -10.0f * 0.01f) {
            dmMove[3] = 0.0f;
            speedY = 0.0f;
        }
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
                motion.setMotion(motionPtr, PL_MOT_KAKKU, NULL, 0, sequencePtr, PL_MOT_KAKKU, 0.0f, 10.0f,
                                 _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
                plPadInputClear();
                gravity = 0.0f;
                speedY = -(gravityDef * 1.5f);
            }
        }
        break;
    case 2: /* glides down; the buttons start an attack or end the glide */
        if (!motStopTimer) {
            motion.moveMotion();
            if (get_PlId() == LORD_KASUGA)
                stopCloth(2);
        }
        if (plFlag & PLFLG_GROUND) {
            plFlag &= ~PLFLG_AIR;
            setRno12(PL_RNO1_KAKKU_LAND, 0);
        } else {
            switch (getPlPadStat(NULL)) {
            case PL_PAD_STAT_L_ATTACK:
                setRno12(PL_RNO1_L_ATTACK_KAKKU, 0);
                break;
            case PL_PAD_STAT_L2_ATTACK:
                setRno12(PL_RNO1_H_ATTACK_KAKKU, 0);
                break;
            case PL_PAD_STAT_JUMP:
                gravity = gravityDef;
                setRno12(PL_RNO1_JUMP_D, 0);
                kakkuNum = 0;
                break;
            case PL_PAD_STAT_RUN:
            default:
                copyVec(airMove, unitVec);
                break;
            }
            copyVec(airMove, unitVec);
            airMove[2] = airSpeed;
        }
        break;
    }
    plStatus |= PL_STATUS_KAKKU;
}

/* The player lands after a glide. */
void cPl::r1_KakkuLand()
{
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PL_MOT_KAKKU_LAND, NULL, 0, sequencePtr, PL_MOT_KAKKU_LAND, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        gravity = gravityDef;
        speedY = jumpSpeed;
        rno2 = 1;
        /* fall through */
    case 1: /* until the motion ends or the player wants something else */
        plStatus |= PL_STATUS_JUMP_LAND;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                setRno12(PL_RNO1_WAIT, 0);
            else if (get_PlId() == LORD_SASUKE && motFramePassCheck(0.0f) == 1)
                effect_sys.emi_set(EFF_KAKKU_LAND_9, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0,
                                   0);
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

/* The attacks of each character are in its own class (cPl00 and so on). Here a character without the attack returns to normal. */
void cPl::r1_lAttack()
{
    pl_to_normal();
}

void cPl::r1_lAttackBack()
{
    pl_to_normal();
}

void cPl::r1_l2Attack()
{
    pl_to_normal();
}

void cPl::r1_l2AttackBack()
{
    pl_to_normal();
}

void cPl::r1_lAttackJump()
{
    pl_to_normal();
}

void cPl::r1_lAttackKakku()
{
    pl_to_normal();
}

void cPl::r1_hAttackKakku()
{
    pl_to_normal();
}

void cPl::r1_Attack_ryuha_jyunbi()
{
}

void cPl::r1_Attack_ryuha0()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_Attack_ryuha1()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_Attack_ryuha2()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_Attack_ryuha3()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_Attack_ryuha4()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_Attack_ryuha5()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_Attack_ryuha6()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_Attack_ryuha7()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_Attack_ryuha8()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_Attack_ryuha9()
{
    checkPadChangeAction(NULL);
}

void cPl::r1_spCombo()
{
    plStatus |= PL_STATUS_SP_COMBO;
}

void cPl::r1_spPrepare()
{
    spDown(100);
    setRno12(PL_RNO1_SP_COMBO, 0);
    r1_spCombo();
}

/* The player gets on a horse. */
void cPl::r1_umaRide()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_NO_TURN;
    plFlag |= PLFLG_UMA_RIDE;
    switch (rno2) {
    case 0: /* mounts; from now on the horse carries the player */
        rno2 = 1;
        uma->setUmaNori(this);
        plFlag |= PLFLG_UMA | PLFLG_UMA_NORIORI;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PL_MOT_UMA_RIDE, NULL, 0, sequencePtr, PL_MOT_UMA_RIDE, 0.0f, 0.0f, 0);
        plSeReq3D(PL_SE_BANK_PL, PL_SE_UMA_RIDE, pos);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plPadInputClear();
                plUmaChgAct();
                plFlag &= ~PLFLG_UMA_NORIORI;
                plFlag &= ~PLFLG_UMA_RIDE;
            }
        }
        break;
    }
}

/* The player gets off the horse. */
void cPl::r1_umaGetdown()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_NO_TURN;
    switch (rno2) {
    case 0: /* starts to dismount */
        rno2 = 1;
        plFlag |= PLFLG_UMA_NORIORI;
        uma->setUmaOri();
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PL_MOT_UMA_GETDOWN, NULL, 0, sequencePtr, PL_MOT_UMA_GETDOWN, 0.0f, 10.0f, 0);
        /* fall through */
    case 1: /* until the horse releases the player */
        if (!motStopTimer) {
            if (!(*uma->getUmaState() & cEm35::UMA_STATE_ORI)) {
                uma = NULL;
                rno2++;
                plFlag &= ~PLFLG_UMA;
                plFlag &= ~PLFLG_UMA_NORIORI;
                plFlag |= PLFLG_AIR;
            }
            motion.moveMotion();
        }
        break;
    case 2: /* begins to fall */
        rno2 = 3;
        plFlag |= PLFLG_AIR;
        motion.setMotion(motionPtr, PL_MOT_JUMP_D, NULL, 0, sequencePtr, PL_MOT_JUMP_D, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP);
        gravity = gravityDef;
        speedY = -gravityDef * 6.0f;
        /* fall through */
    case 3: /* falls until the ground is reached */
        if (!motStopTimer) {
            motion.moveMotion();
            if (plFlag & PLFLG_GROUND) {
                setRno12(PL_RNO1_JUMP_LAND, 0);
                r1_jumpLand();
            }
        }
        break;
    }
}

/* On a standing horse. In all states on a horse the rider cannot be hit: attacks hit the horse (Dm_ck). */
void cPl::r1_umaWait()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_NO_TURN;
    switch (rno2) {
    case 0:
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PL_MOT_UMA_WAIT, NULL, 0, sequencePtr, PL_MOT_UMA_WAIT,
                         0.0f, 10.0f, _Motion::FLAG_LOOP);
        /* fall through */
    case 1: /* until the horse or the player does something else */
        if (!motStopTimer)
            motion.moveMotion();
        plUmaChgAct();
        break;
    }
}

/* On a running horse. */
void cPl::r1_umaRun()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_NO_TURN;
    switch (rno2) {
    case 0: /* starts at the same frame of the motion as the horse */
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PL_MOT_UMA_RUN, NULL, 0, sequencePtr, PL_MOT_UMA_RUN,
                         uma->motion.motion[MOTION_HALF_0].frame, 10.0f, _Motion::FLAG_LOOP);
        /* fall through */
    case 1: /* until the horse or the player does something else */
        if (!motStopTimer)
            motion.moveMotion();
        plUmaChgAct();
        break;
    }
}

/* On a horse that comes to a stop. */
void cPl::r1_umaStop()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_NO_TURN;
    switch (rno2) {
    case 0: /* starts at the same frame of the motion as the horse */
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PL_MOT_UMA_STOP, NULL, 0, sequencePtr, PL_MOT_UMA_STOP,
                         uma->motion.motion[MOTION_HALF_0].frame, 10.0f, 0);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                plUmaChgAct();
        }
        break;
    }
}

/* The light attack on a horse. */
void cPl::r1_umalAttack()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_NO_TURN | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0: {
        int step = 1;
        rno2 = step;
        resetWepMove();
        attackStep = step;
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_UMA);
        motion.setMotion(motionPtr, PL_MOT_UMA_L_ATTACK, NULL, 0, sequencePtr, PL_MOT_UMA_L_ATTACK, 0.0f, 0.0f, 0);
    }
        /* fall through */
    case 1: /* attacks until the motion ends */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plUmaChgAct();
                plPadInputClear();
                plStatus |= PL_STATUS_ATTACK_END;
            } else {
                int id = get_PlId();
                u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                if (id == LORD_RANMARU && (seq & PL_SEQ_EFF))
                    effect_sys.emi_set(EFF_COM_WEP_PL07, NULL, NULL, partsMat(plWep[0]->getPartsPtr(0)), plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_PL_ATTACK, 0, 0);
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        break;
    }
}

/* The heavy attack on a horse. No state leads here. */
void cPl::r1_umahAttack()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_NO_TURN | PL_STATUS_ATTACK;
    switch (rno2) {
    case 0:
        rno2 = 1;
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_L);
        attackStep++;
        plPadInputClear();
        motion.setMotion(motionPtr, PL_MOT_UMA_H_ATTACK, NULL, 0, sequencePtr, PL_MOT_UMA_H_ATTACK, 0.0f, 10.0f, 0);
        /* fall through */
    case 1: /* attacks until the motion ends */
        plStatus |= PL_STATUS_ATTACK;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plPadInputClear();
                plStatus |= PL_STATUS_ATTACK_END;
                plUmaChgAct();
            }
        }
        break;
    }
}

/* The horse has been hit. */
void cPl::r1_umaDamage()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_NO_TURN;
    switch (rno2) {
    case 0:
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PL_MOT_UMA_DAMAGE, NULL, 0, sequencePtr, PL_MOT_UMA_DAMAGE, 0.0f, 10.0f, 0);
        /* fall through */
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                plUmaChgAct();
        }
        break;
    }
}

/* The horse has been knocked down. */
void cPl::r1_umaButtobi()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_DM | PL_STATUS_NO_TURN;
    dmStatus |= PL_DMST_HUTTOBI;
    switch (rno2) {
    case 0: /* is thrown out of the saddle */
        rno2++;
        resetWepMove();
        plFlag |= PLFLG_UMA_NORIORI;
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_ATTACK)
            plStatus |= PL_STATUS_ATTACK_END;
        motion.setMotion(motionPtr, PL_MOT_UMA_BUTTOBI, NULL, 0, sequencePtr, PL_MOT_UMA_BUTTOBI, 0.0f, 0.0f, 0);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = 0.0f;
        dmMove[3] = 1.0f;
        speedY = 0.0f;
        gravity = 0.0f;
        plSeReq3D(PL_SE_BANK_PL, PL_SE_UMA_BUTTOBI, pos);
        /* fall through */
    case 1: /* when the motion ends, leaves the horse and flies away backwards */
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
                plStatus |= PL_STATUS_JUMP_U;
                plFlag |= PLFLG_AIR;
                plFlag &= ~PLFLG_UMA;
                uma->setUmaKirihanasi();
                uma = NULL;
                motion.setMotion(motionPtr, PL_MOT_HUTTOBI_LOOP, NULL, 0, sequencePtr, PL_MOT_HUTTOBI_LOOP, 0.0f, 20.0f,
                                 _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
                dmMove[0] = 0.0f;
                dmMove[1] = 0.0f;
                dmMove[2] = -1.0f;
                dmMove[3] = 1.0f;
                speedY = 2.0f;
                gravity = gravityDef;
            }
        }
        break;
    case 2: /* flies until the ground is reached */
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
            motion.setMotion(motionPtr, PL_MOT_HUTTOBI_LAND, NULL, 0, sequencePtr, PL_MOT_HUTTOBI_LAND, 0.0f, 20.0f,
                             _Motion::FLAG_ROOT_MOVE);
            dmLandEffSet();
        }
        break;
    case 3: /* slides until the motion ends, then bounces */
        if (motion.moveMotion() == _Motion::STATE_END) {
            rno2++;
            motion.setMotion(motionPtr, PL_MOT_BOUND, NULL, 0, sequencePtr, PL_MOT_BOUND, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE);
        }
        break;
    case 4: /* when the motion ends, lies face up */
        if (motion.moveMotion() == _Motion::STATE_END) {
            plFlag &= ~PLFLG_UMA_NORIORI;
            uma = NULL;
            setRno12(PL_RNO1_AO_DOWN_DAMAGE, 0);
        }
        dmMove[2] += 0.2f * 0.1f;
        break;
    }
    MTX mat;
    set_SpStatData_1(SP_STAT_SPEED, 1.2f);
    sceVu0RotMatrixY(mat, unitMat, ang[1]);
    sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
}

void cPl::r1_umaRunStart()
{
    setRno12(PL_RNO1_UMA_RUN, 0);
    r1_umaRun();
}

/* The rider follows the state of the horse. */
void cPl::set_umaNextAct()
{
    u32 state = *uma->getUmaState();
    if ((state & cEm35::UMA_STATE_WAIT) && rno1 != PL_RNO1_UMA_WAIT)
        setRno12(PL_RNO1_UMA_WAIT, 0);
    else if ((state & cEm35::UMA_STATE_RUN) && rno1 != PL_RNO1_UMA_RUN)
        setRno12(PL_RNO1_UMA_RUN, 0);
    else if ((state & cEm35::UMA_STATE_RUN_START) && rno1 != PL_RNO1_UMA_RUN_START)
        setRno12(PL_RNO1_UMA_RUN_START, 0);
    else if ((state & cEm35::UMA_STATE_STOP) && rno1 != PL_RNO1_UMA_STOP)
        setRno12(PL_RNO1_UMA_STOP, 0);
}

void cPl::plUmaChgAct()
{
    switch (getPlPadStatUma(NULL)) {
    case PL_PAD_STAT_L_ATTACK:
        setRno12(PL_RNO1_UMA_L_ATTACK, 0);
        break;
    case PL_PAD_STAT_JUMP:
        if (!check_EmPl())
            setRno12(PL_RNO1_UMA_GETDOWN, 0);
        break;
    case PL_PAD_STAT_RUN:
    default:
        set_umaNextAct();
        break;
    }
}

/* The two special attacks on a horse: the short one costs a tenth of the gauge, the long one a whole gauge. */
void cPl::plUmaCheck()
{
    plFlag &= ~PLFLG_UMA_RIDE;
    if (!(plFlag & PLFLG_UMA)) {
        umaAtkTime = 0;
        field_0x1628 = 0;
        plFlag &= ~(PLFLG_UMA_RYUHA | PLFLG_UMA_SP);
        return;
    }
    int stat = getPlPadStatUma(NULL);
    if (stat == PL_PAD_STAT_SP_COMBO) {
        if (!(plFlag & PLFLG_UMA_SP) && !(plFlag & PLFLG_UMA_NORIORI) && rno1 != PL_RNO1_EVENT
            && (superComboGaugeStock > 0 || superComboGauge >= maxSuperComboGauge) && !(dmStatus & PL_DMST_HUTTOBI)) {
            umaAtkTime = 900;
            plFlag |= PLFLG_UMA_SP;
            spSub(maxSuperComboGauge, 0);
            if (!check_EmPl())
                plSeReq3D(PL_SE_BANK_PLEMCOM, PLEMCOM_SE_UMA_ATTACK, pos);
            ATK_CK_WORK atk;
            VEC start = {0.0f, 5.0f, 0.0f, 1.0f};
            VEC end;
            sceVu0ApplyMatrix(end, get_oldLMat()[0], start);
            sceVu0ApplyMatrix(start, getWMat2()[0], start);
            pl_AttackCk(&atk, 10.0f, start, end, CPL_ATK_TYPE_UMA, 1, 9);
        }
        padTrg &= ~PL_PAD_SP_COMBO;
    } else if (stat == PL_PAD_STAT_L2_ATTACK) {
        if (!(plFlag & PLFLG_UMA_SP) && !(plFlag & PLFLG_UMA_NORIORI) && rno1 != PL_RNO1_EVENT
            && (superComboGaugeStock > 0 || superComboGauge >= maxSuperComboGauge / 10)
            && !(dmStatus & PL_DMST_HUTTOBI)) {
            umaAtkTime = 120;
            plFlag |= PLFLG_UMA_RYUHA;
            spSub(maxSuperComboGauge / 10, 0);
            if (!check_EmPl())
                plSeReq3D(PL_SE_BANK_PLEMCOM, PLEMCOM_SE_UMA_ATTACK, pos);
            uma->setUmaRyuhaAttackStart();
            setRno12(PL_RNO1_UMA_RUN, 0);
        }
        padTrg &= ~PL_PAD_L2_ATTACK;
    }
    if (plFlag & PLFLG_UMA_SP) {
        if (--umaAtkTime <= 0) {
            umaAtkTime = 0;
            plFlag &= ~(PLFLG_UMA_RYUHA | PLFLG_UMA_SP);
        } else {
            uma->setUmaSpAttack();
        }
    } else if (plFlag & PLFLG_UMA_RYUHA) {
        if (--umaAtkTime <= 0) {
            umaAtkTime = 0;
            plFlag &= ~PLFLG_UMA_RYUHA;
        } else {
            uma->setUmaRyuhaAttack();
        }
    }
}

/* A cutscene moves the character: the motions of evtMotNo one after the other. The last one is repeated without end; if its
   evtMotLoopNum is 1, the character stays in its last frame instead. */
void cPl::r1_event()
{
    plStatus |= PL_STATUS_ATTACK;
    switch (rno2) {
    case 0: { /* stands in the first frame of the first motion */
        rno2 = 1;
        plFlag &= ~PLFLG_AIR;
        timer = 0;
        u8 no = evtMotNo[0];
        motion.setMotion(evtMotion, no, NULL, 0, evtSequence, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        motion.moveMotion();
        PartsInit();
        break;
    }
    case 1: /* becomes visible */
        rno2 = 2;
        Show();
        /* fall through */
    case 2: { /* starts the next motion of the list */
        rno2++;
        u8 no = evtMotNo[timer];
        motion.setMotion(evtMotion, no, NULL, 0, evtSequence, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        timer2 = evtMotLoopNum[timer];
        resetWepMove();
        resetAttackStep();
    }
        /* fall through */
    case 3: /* plays it as often as evtMotLoopNum says */
        plStatus |= PL_STATUS_NO_TURN;
        if (motion.moveMotion()) {
            if (--timer2 <= 0) {
                if (++timer < evtMotNum) {
                    rno2 = 2;
                } else {
                    timer = evtMotNum - 1;
                    timer2 = evtMotLoopNum[timer];
                }
            } else {
                u8 no = evtMotNo[timer];
                motion.setMotion(evtMotion, no, NULL, 0, evtSequence, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
                if (plEventFileCode == EVENT_766)
                    setMotionSpeed(this, 0.5f);
            }
        }
        break;
    }
}

void cPl::r0_scenario()
{
}

void cPl::WepRelease()
{
    int isEmPl = check_EmPl();
    cMemory::HEAP_KIND kind = isEmPl ? cMemory::HEAP_EM_PLAYER : cMemory::HEAP_PLAYER;
    for (u32 i = 0; i < WEP_MAX; i++) {
        cObj *wep = plWep[i];

        if (wep) {
            wep->Release();
            Memory.set_heapKindCheckFlag(1);
            Memory.freeHeapKindCheck(wep, kind, 0, SOURCE_FILE, 6182);
            Memory.set_heapKindCheckFlag(0);
            delete wep;
        }
    }
}

void cPl::SetWepParent()
{
    for (int i = 0; i < WEP_MAX; i++) {
        if (plWep[i])
            plWep[i]->set_ParentPl(this);
    }
}

void cPl::Settokusyu_trans(f32 *move, f32 *turn)
{
    copyVec(tokusyuMove, move);
    copyVec(tokusyuTurn, turn);
}

void cPl::Settokusyu_flag(u8 flag)
{
    tokusyu_flag = flag;
}

void cPl::setWepParam()
{
    u8 pl = plKind;
    if (pl >= PL_KIND_MAX)
        pl %= PL_KIND_MAX;
    u8 kind = wepKind;
    if (kind >= WEP_KIND_MAX)
        kind %= WEP_KIND_MAX;
    u8 level = wepLevel;
    WEP_PARAM *file = (WEP_PARAM *)FileReadAlloc(FILE_WEP_PARAM + pl, cMemory::HEAP_DEFAULT, NULL);
    WEP_PARAM param = file[kind];
    atkWepPower = PlCtrl.get_weplevelAtk(param.atkPower, level, param.atkGrow);
    defEquipPower = PlCtrl.get_weplevelAtk(param.defPower, level, param.defGrow);
    wepAttr = param.attr;
    criticalRate += param.criticalRate;
    if (criticalRate > 100)
        criticalRate = 100;
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 6272);
}

void cPl::get_CreateWepData(u16 &no, u16 &no2, u8 &isEmPl)
{
    if (check_EmPl()) {
        u8 pl = plKind;
        u8 wep = wepKind;
        no = PlSelWepTbl[pl][wep][0];
        no2 = PlSelWepTbl[pl][wep][1];
        isEmPl = 1;
    } else {
        no = Game.plWepSet->id[0];
        no2 = Game.plWepSet->id[1];
        isEmPl = 0;
    }
}

void cPl::plCameraLoad()
{
    int fileTbl[PL_KIND_MAX] = {
        0x524, 0x525, 0x526, 0x527, 0x528, 0x529, 0x52A, 0x52B, 0x52C, 0x52D, 0x52E,
        0x52F, 0x530, 0x531, 0x532, 0x533, 0x524, 0x524, 0x524, 0x524, 0x524, 0x524
    };
    u8 kind = plKind;
    if (kind >= PL_KIND_MAX)
        kind %= PL_KIND_MAX;
    plCamera = (PL_CAMERA_FILE *)FileReadAlloc(fileTbl[kind], cMemory::HEAP_PLAYER, NULL);
}

void cPl::plCameraReq(u32 no, u8 kind)
{
    if (!check_EmPl()) {
        cCamera *cam = &CamWork; /* FAKE: not used. The game takes the address in front of the test, and again for each call; the local is not proven */
        u8 *data = (u8 *)plCamera;
        u32 *offset = &((PL_CAMERA_FILE *)data)->offset[no];
        data += *offset;
        if (kind == 0)
            CamWork.ReqEventCamera(data);
        else
            CamWork.ReqEventCameraAtPos(data, getWMat2()[3]);
    }
}

void cPl::plGuardTimerCalc()
{
    if ((plStatus & (PL_STATUS_KAIHI | PL_STATUS_GUARD | PL_STATUS_GUARD_LOOP))
        && !(plStatusOld & (PL_STATUS_KAIHI | PL_STATUS_GUARD | PL_STATUS_GUARD_LOOP)) && guardTimer == 0)
        guardTimer = 10;
    if (guardTimer != 0) {
        if (--guardTimer <= 0)
            guardTimer = 0;
    }
}

void cPl::plRyuhaTimeCalc()
{
    ryuhaTime--;
    ryuhaTime = ryuhaTime < 0 ? 0 : (ryuhaTime > 60 ? 60 : ryuhaTime);
    if ((plFlag & PLFLG_NO_RYUHA) && ryuhaTime == 0) {
        plFlag &= ~PLFLG_NO_RYUHA;
        if (!(plFlag & PLFLG_UMA))
            padTrg &= ~(PL_PAD_RYUHA0 | PL_PAD_RYUHA1);
    }
}

void cPl::plComboCalc()
{
    preComboCounter = comboCounter;
    if (!(plFlag & PLFLG_SP_COMBO)) {
        if (addComboNum || addSPComboNum) {
            u32 add = get_addComboCounter() + addSPComboNum;
            addComboNum = 0;
            comboCounter += add;
            if (comboCounter > COMBO_MAX)
                comboCounter = COMBO_MAX;
            plStatus |= PL_STATUS_ATK_HIT;
            comboTimer = comboTimeAdd + 90;
            if (preComboCounter <= 500) {
                if (preComboCounter < 400 && comboCounter >= 400 && !(plFlag & PLFLG_DEVIL))
                    plFeverStart();
            } else {
                u32 next = (preComboCounter / 500 + 1) * 500;
                if (preComboCounter < next && comboCounter >= next && !(plFlag & PLFLG_DEVIL))
                    plFeverStart();
            }
        } else if (!ck_ComboTimerStop()) {
            if (--comboTimer < 0) {
                comboCounter = 0;
                comboTimer = 0;
            }
        }
    }
    addSPComboNum = 0;
}

void cPl::plModeCheck()
{
    if (!(plFlag & PLFLG_ATK_UP) || atkUpLevel < 0) {
        atkUpLevel = 0;
        plFlag &= ~PLFLG_ATK_UP;
    }
    if (!(plFlag & PLFLG_ARMOR) || armorNum <= 0) {
        armorNum = 0;
        plFlag &= ~PLFLG_ARMOR;
    }
}

void cPl::plVitalCalc()
{
    if (emflg & EMFLG_DIE_EVENT)
        return;
    int sub = 0;
    if (spStatFlag & SP_STAT_HP_SUB)
        sub = spStatHpSub;
    sub += equipHpSub;
    hpSub(sub);
    hpAdd(equipHpAdd);
}

/* A character of darkness with a weapon of darkness loses health with every swing. Returns the loss in this frame.
   bitTbl: the bit in the sequence of the motion that marks the swing. */
int cPl::ck_DarkWepHpDown()
{
    int sub = 0;
    u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
    u32 bitTbl[PL_KIND_MAX] = {0, 0, 0, PL_SEQ_EFF_2, 0, 0, 0, 0, 0, 0x20000000, PL_SEQ_EFF, 0, 0, 0, 0, 0x20000000};
    if (plAttr != ATK_CK_WORK::ATK_ATTR_DARK)
        return 0;
    if (wepAttr != ATK_CK_WORK::ATK_ATTR_DARK)
        return 0;
    u32 bit = bitTbl[get_PlId()];
    if (bit == 0)
        return 0;
    if (seq & bit) {
        if (!darkWepDown) {
            darkWepDown = 1;
            sub = 500;
        }
    } else if (darkWepDown) {
        darkWepDown = 0;
    }
    return sub;
}

/* A hit with a weapon of darkness gives some health back, but not during a super combo or its counterpart on a horse. */
void cPl::hpAddDarkWepHit(int add)
{
    if (isSpCombo() == 1)
        return;
    if (plFlag & PLFLG_UMA_SP)
        return;
    hpAdd(add);
}

void cPl::plGaugeCalc()
{
    if (emflg & EMFLG_DIE_EVENT)
        return;
    if (spStatFlag & SP_STAT_GAUGE_SUB)
        spSub(spStatGaugeSub, 0);
    preSuperComboGaugeStock = superComboGaugeStock;
    oldSuperComboGauge = superComboGauge;
    int add = 0;
    if (!(spStatFlag & SP_STAT_NO_GAUGE_ADD))
        add = addSuperComboGaugeNum;
    addSuperComboGaugeNum = 0;
    if (!isSpCombo() && !(plFlag & PLFLG_UMA_SP))
        spAdd(add);
    add = 0;
    if (ck_Moribund()) {
        if (!(plFlag & PLFLG_UMA))
            add += 9;
    }
    if (!isSpCombo() && !(plFlag & PLFLG_UMA_SP))
        spAdd(add);
    spAdd(addItemGauge);
    addItemGauge = 0;
}

void cPl::plFeverCalc()
{
    if (plFlag & PLFLG_DEVIL) {
        if (--devilTime <= 0) {
            plFlag &= ~PLFLG_DEVIL;
            emflg &= ~EMFLG_NO_HIT;
            devilTime = 0;
        } else {
            emflg |= EMFLG_NO_HIT;
        }
    }
}

void cPl::plFeverStart()
{
    plFlag |= PLFLG_DEVIL;
    devilTime = 600;
}

void cPl::SpStat_data_clear()
{
    spStatDm = 1.0f;
    spStatSpeed = 1.0f;
    spStatDef = 0.0f;
    spStatAtk = 0.0f;
    spStatHpSub = 0;
    spStatGaugeSub = 0;
}

/* The effects of the items that the player wears, for the whole battle; commonInitialize() calls it once. A character of
   the AI only gets the neutral values. If several worn items set atkRate, the last one below counts. */
void cPl::plEquipDataSet()
{
    eqAddExp = 0;
    equipSpeedRate = 1.0f;
    superComboGaugeRate = 1.0f;
    equipHpAdd = 0;
    equipHpSub = 0;
    comboTimeAdd = 0;
    atkRate = 1.0f;
    defRate = 1.0f;
    dmRate = 1.0f;
    criticalAdd = 0;
    resurrectNum = 0;
    itemHpMax = 0;
    itemHpRate = 0;
    atkEquipPower = 0.0f;
    defEquipPower2 = 0.0f;
    equipFlag = 0;
    if (check_EmPl())
        return;
    itemHpMax = PlCtrl.equipHpAdd;
    initHp += itemHpMax;
    hp = initHp;
    itemHpRate = PlCtrl.equipRecoverAdd;
    atkEquipPower = PlCtrl.equipAttackAdd;
    defEquipPower2 = PlCtrl.equipDefenceAdd;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_EXP) == 1)
        eqAddExp = 10;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_SPEED) == 1)
        equipSpeedRate *= 1.6f;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_L2_STRONG) == 1)
        equipFlag |= PL_EQUIPFLG_L2_STRONG;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_NO_FIRE) == 1)
        equipFlag |= PL_EQUIPFLG_NO_FIRE;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_NO_THUNDER) == 1)
        equipFlag |= PL_EQUIPFLG_NO_THUNDER;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_NO_ICE) == 1)
        equipFlag |= PL_EQUIPFLG_NO_ICE;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_NO_DARK) == 1)
        equipFlag |= PL_EQUIPFLG_NO_DARK;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_GAUGE_RATE) == 1)
        superComboGaugeRate = 1.1f;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_FREE_GAUGE) == 1)
        equipFlag |= PL_EQUIPFLG_FREE_GAUGE;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_NO_PIYO) == 1)
        equipFlag |= PL_EQUIPFLG_NO_PIYO;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_HP_ADD) == 1)
        equipHpAdd = 2;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_COMBO_TIME) == 1)
        comboTimeAdd = 30;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_ATK_HP_SUB) == 1) {
        atkRate = 4.0f;
        equipHpSub = 10;
    }
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_ATK_DM) == 1) {
        dmRate = 2.0f;
        atkRate = 2.0f;
    }
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_ATK_NO_HP_ADD) == 1) {
        atkRate = 2.0f;
        equipFlag |= PL_EQUIPFLG_NO_HP_ADD;
    }
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_NO_HP_ADD) == 1)
        equipFlag |= PL_EQUIPFLG_NO_HP_ADD;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_ATK_NO_GUARD) == 1) {
        atkRate = 1.5f;
        equipFlag |= PL_EQUIPFLG_NO_GUARD;
    }
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_NO_GUARD) == 1)
        equipFlag |= PL_EQUIPFLG_NO_GUARD;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_RESURRECT) == 1)
        resurrectNum = 1;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_ONE_HIT) == 1 || PlCtrl.ckPlEquipBit(PL_EQUIP_ONE_HIT_2) == 1)
        equipFlag |= PL_EQUIPFLG_ONE_HIT;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_HP_GAUGE) == 1)
        equipFlag |= PL_EQUIPFLG_HP_GAUGE;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_CRITICAL) == 1)
        criticalAdd = 10;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_BARE_HAND) == 1)
        equipFlag |= PL_EQUIPFLG_BARE_HAND;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_HAJIKI_DOUBLE) == 1)
        equipFlag |= PL_EQUIPFLG_HAJIKI_DOUBLE;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_RARE_ITEM) == 1)
        ComboRewardCtrl.rareLv = 1;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_FULL_GAUGE) == 1) {
        superComboGaugeStock = maxSuperComboGaugeStock;
        preSuperComboGaugeStock = superComboGaugeStock;
        superComboGauge = maxSuperComboGauge;
        oldSuperComboGauge = superComboGauge;
    }
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_COMBO_FRIEND) == 1)
        equipFlag |= PL_EQUIPFLG_FRIEND;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_BIG_FIRE_SHOT) == 1)
        equipFlag |= PL_EQUIPFLG_BIG_FIRE_SHOT;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_SHINGEN) == 1)
        equipFlag |= PL_EQUIPFLG_SHINGEN;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_DM_GAUGE) == 1)
        equipFlag |= PL_EQUIPFLG_DM_GAUGE;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_MITUHIDE) == 1)
        equipFlag |= PL_EQUIPFLG_MITUHIDE;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_COMBO_DOUBLE) == 1)
        equipFlag |= PL_EQUIPFLG_COMBO_DOUBLE;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_TIME_LIMIT) == 1) {
        if (Game.get_pRoom()->get_scr_no() == STAGE_DEFENCE) {
            PlCtrl.clrPlEquipBit(PL_EQUIP_TIME_LIMIT);
        } else {
            equipFlag |= PL_EQUIPFLG_TIME_LIMIT;
            equipFlag |= PL_EQUIPFLG_TIME_START;
        }
    }
}

/* Turns the character, or the horse he rides, to the direction of the left stick; if the AI plays him, to movePos. Also
   keeps the positions of the sticks. */
void cPl::plMoveJoyCk()
{
    if (rno1 == PL_RNO1_EVENT)
        return;
    if (check_EmPl()) {
        if (!(plStatus & PL_STATUS_NO_TURN)) {
            f32 speed = PI / 180.0f * 10.0f;
            if (plStatus & PL_STATUS_TURN_SLOW)
                speed = PI / 180.0f * 15.0f;
            ang[1] = Muki_plus_y(pos, movePos, ang[1], speed);
        } else if ((plFlag & PLFLG_UMA) && uma) {
            uma->setUmaMove();
            if (*uma->getUmaState() & cEm35::UMA_STATE_KEEP_RUN)
                uma->ang[1] = Muki_plus_y(uma->pos, movePos, uma->ang[1], PI / 180.0f * 10.0f);
        }
    } else {
        if (!(plStatus & PL_STATUS_NO_TURN)) {
            if (plStatus & PL_STATUS_TURN_SLOW) {
                if (padBit & PL_PAD_BIT_MOVE)
                    ang[1] = Ang_mult_late(Sys.pad[PAD_1].worldAngle, ang[1], 0.025f);
            } else {
                if (padBit & PL_PAD_BIT_MOVE)
                    ang[1] = Ang_mult_late(Sys.pad[PAD_1].worldAngle, ang[1], 0.3f);
            }
        } else if (plFlag & PLFLG_UMA) {
            if ((padBit & PL_PAD_BIT_MOVE) && uma) {
                uma->setUmaMove();
                if (*uma->getUmaState() & cEm35::UMA_STATE_KEEP_RUN)
                    uma->ang[1] = Ang_mult_late(Sys.pad[PAD_1].worldAngle, uma->ang[1], 0.08f);
            }
        }
        leftX = Sys.pad[PAD_1].leftX;
        leftY = Sys.pad[PAD_1].leftY;
        rightX = Sys.pad[PAD_1].rightX;
        rightY = Sys.pad[PAD_1].rightY;
    }
}

int cPl::get_PlId()
{
    int id = getId();
    if (check_EmPl())
        id -= EM_ID_PL_TOP;
    return id;
}

void cPl::umaQuickStart()
{
    if (uma) {
        uma->setUmaNoriquick(this);
        plFlag |= PLFLG_UMA;
        setRno12(PL_RNO1_UMA_WAIT, 0);
    }
}

void cPl::umaQuickReStart()
{
    plFlag |= PLFLG_UMA;
    setRno12(PL_RNO1_UMA_WAIT, 0);
}

void cPl::umaQuickEnd()
{
    if (uma) {
        uma->setUmaOriquick();
        plFlag &= ~PLFLG_UMA;
        setRno12(PL_RNO1_WAIT, 0);
        PartsInit();
    }
}

void cPl::setPlPadData()
{
    padBitOld = padBit;
    padBit = 0;
    if (PadCheck.checkPad(cPadCheck::BUTTON_ATTACK, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_ATTACK;
    if (PadCheck.checkPad(cPadCheck::BUTTON_ATTACK_2, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_ATTACK_2;
    if (PadCheck.checkPad(cPadCheck::BUTTON_SPECIAL, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_SPECIAL;
    if (PadCheck.checkPad(cPadCheck::BUTTON_JUMP, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_JUMP;
    if (PadCheck.checkPad(cPadCheck::BUTTON_CAMERA, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_CAMERA;
    if (PadCheck.checkPad(cPadCheck::BUTTON_L1, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_L1;
    if (PadCheck.checkPad(cPadCheck::BUTTON_R1, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_R1;
    if (PadCheck.checkPad(cPadCheck::BUTTON_UP, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_UP;
    if (PadCheck.checkPad(cPadCheck::BUTTON_DOWN, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_DOWN;
    if (PadCheck.checkPad(cPadCheck::BUTTON_LEFT, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_LEFT;
    if (PadCheck.checkPad(cPadCheck::BUTTON_RIGHT, cPadCheck::TIMING_HOLD))
        padBit |= PL_PAD_BIT_RIGHT;
    if (Sys.pad[PAD_1].leftY > 100)
        padBit |= PL_PAD_BIT_UP;
    else if (Sys.pad[PAD_1].leftY < -100)
        padBit |= PL_PAD_BIT_DOWN;
    if (Sys.pad[PAD_1].leftX > 100)
        padBit |= PL_PAD_BIT_RIGHT;
    else if (Sys.pad[PAD_1].leftX < -100)
        padBit |= PL_PAD_BIT_LEFT;
    u16 change = padBit ^ padBitOld;
    padBitTrg = change & padBit;
    padBitRel = change & padBitOld;
}

void cPl::seqFreeChk(u32)
{
}

void cPl::parts_rot_proc()
{
}

void cPl::set_eventMotionData(void *motionData, void *sequence, u8 *no, u8 *loopNum, u8 num, u32 fileCode)
{
    for (u16 i = 0; i < EVT_MOT_MAX; i++) {
        evtMotNo[i] = no[i];
        evtMotLoopNum[i] = loopNum[i];
    }
    evtMotNum = num;
    evtMotion = motionData;
    evtSequence = sequence;
    plEventFileCode = fileCode;
}

void cPl::get_plNullMove(f32 *move, f32 *turn)
{
    u32 id = get_PlId();
    switch (id) {
    case LORD_RANMARU:
    case LORD_XAVIER:
    case PL_ID_MECHA:
    case EM_ID_PL_TOP + LORD_RANMARU:
    case EM_ID_PL_TOP + LORD_XAVIER:
    case EM_ID_PL_TOP + PL_ID_MECHA:
        motion.getNullMove(move, turn, true);
        break;
    default:
        motion.getNullMove(move, turn, false);
        break;
    }
}

void cPl::dmLandEffSet()
{
    u8 scrNo = Game.get_pRoom()->get_scr_no();
    if (scrNo == STAGE_OKEHAZAMA)
        effect_sys.emi_set(EFF_LAND_OKEHAZAMA, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    else if (scrNo == STAGE_SAIHOKUTAN && !(floorFlag & (FLOOR_SNOW | FLOOR_20)))
        effect_sys.emi_set(EFF_LAND_SAIHOKUTAN, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    else if (floorFlag & FLOOR_2)
        effect_sys.emi_set(EFF_LAND_2, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    else if (floorFlag & FLOOR_MUD)
        effect_sys.emi_set(EFF_LAND_4, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    else if (floorFlag & FLOOR_WATER)
        effect_sys.emi_set(EFF_COM_FALL_WATER, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    else if (floorFlag & FLOOR_20)
        effect_sys.emi_set(EFF_LAND_20, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    else if (floorFlag & FLOOR_SHORE)
        effect_sys.emi_set(EFF_LAND_200, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
    else
        effect_sys.emi_set(EFF_LAND, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
}

void cPl::plEquip_Proc()
{
    /* The time limit of PL_EQUIPFLG_TIME_LIMIT for each stage, in seconds */
    static s16 timeTbl[] = {
        240, 345, 450, 390, 270, 435, 300, 300, 390, 210, 195, 195, 180, 210, 450, 165, -1, 240
    };
    if (check_EmPl())
        return;
    if (equipFlag & PL_EQUIPFLG_SHINGEN)
        plEquip_Shingen();
    if (equipFlag & PL_EQUIPFLG_MITUHIDE) {
        if (Game.get_pRoom()->get_gameFrameCnt() % 180 == 0)
            pEmGroupInfo->setKyoukouMituhide();
    }
    if (equipFlag & PL_EQUIPFLG_TIME_LIMIT) {
        if (equipFlag & PL_EQUIPFLG_TIME_START) {
            equipFlag &= ~PL_EQUIPFLG_TIME_START;
            cCockpit_ItemTimer *itemTimer = Game.get_pRoom()->get_pCockpit()->get_ItemTimer();
            itemTimer->setTimer(timeTbl[Game.get_pRoom()->get_scr_no()]);
        } else if (Game.get_pRoom()->get_pCockpit()->get_ItemTimer()->isEndTimer() == 1) {
            if (rno1 != PL_RNO1_DIE && rno1 != PL_RNO1_FLY_DIE && !(plStatusOld & PL_STATUS_SP_COMBO)
                && rno1 != PL_RNO1_EVENT) {
                hp = -1;
                if (plFlag & PLFLG_AIR)
                    setRno12(PL_RNO1_FLY_DIE, 0);
                else
                    setRno12(PL_RNO1_DIE, 0);
            }
        }
    }
}

void cPl::plEquip_Shingen()
{
    if (ck_Moribund() && oldHp > HP_MORIBUND)
        Voice.playVoice(LORD_SHINGEN, 0x86, cVoice::FLAG_WAIT, 100);
}

void cPl::plEventFlagOn()
{
    plFlag |= PLFLG_EVENT;
}
