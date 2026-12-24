#include "cPl.h"
#include "AtariCtrl.h"
#include "cCloth.h"
#include "cComboRewardCtrl.h"
#include "cEffSys.h"
#include "cEm35.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cPlWep.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "caplib.h"
#include "em_sub.h"
#include "global.h"
#include "include_asm.h"
#include "main.h"
#include "sub_draw.h"

/* The effects */
enum
{
    EFF_GUARD = 0x43,
    EFF_GUARD_HAJIKI = 0x46,
    EFF_KABE = 0x5B,
    EFF_STEP_WATER = 0xA7,
    EFF_H_ATTACK_JUMP = 0xBE,
    EFF_ATK_HAJIKARE = 0x178,
    EFF_FEVER_2 = 0x19C,
    EFF_KAKKU_LAND_9 = 0x224,
    EFF_UMA_L_ATTACK_7 = 0x237,
    EFF_PIYO = 0x367,
    EFF_TAME_16 = 0x37D,
    EFF_TAME = 0x41F,
    EFF_FEVER = 0x420,
    EFF_DM_REPEAT = 0x4E8 /* one blow hits it again and again */
};

enum
{
    ATARI_GROUND = 0x100000 /* for cAtariData: only what the player can stand on */
};

/* Bits of _Motion::seqFlag */
enum
{
    SEQ_CANCEL = 0x3000,       /* GUESS: from here on the next act can begin (two bits) */
    SEQ_CLOTH_RESET = 0x80000, /* the cloth begins anew */
    SEQ_EFF = 0x1000000        /* the moment for an effect or a sound of the motion */
};

/* Positive for a motion that is played backwards too. */
static inline f32 getPlMotionSpeed(cPl *pl)
{
    f32 speed = pl->motion.motion[MOTION_HALF_0].speed;
    if (pl->motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE)
        speed = -speed;
    return speed;
}

static inline void setPlMotionSpeed(cPl *pl, f32 speed)
{
    if (pl->motion.motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE)
        speed = -speed;
    pl->motion.motion[MOTION_HALF_0].speed = speed;
}

/* A dead one that has faded away. */
static inline void vanish(cPl *pl)
{
    pl->alpha = 0;
    pl->kageDispSet(0);
    effect_sys.eff_disp(0, cEFF_SYSTEM::EFF_NONE, 0xFFF, NULL, pl);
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
    copyVec(field_0x530, ang);
    for (u16 i = 0; i < RYUHA_MAX; i++)
        ryuhaNo[i] = Game.get_ryuhaNo(i);
    ryuhaNum = 2;
    field_0xcb2 = 0;
}

void cPl::set_EmPl_init()
{
    u32 level = Game.data.player[Game.selectPlayerNo].warNum[Game.mode];
    if (level >= EM_DIFFICULTY_RATE::LEVEL_NUM + 1)
        level = EM_DIFFICULTY_RATE::LEVEL_NUM - 1;
    hp = initHp = (int)(initHp * EmCtrl.difficultyRate[Game.GetRealDifficulty()].emplHp[level]);
    atkBasePower *= EmCtrl.difficultyRate[Game.GetRealDifficulty()].emplAtkPower[level];
    eplAlgLoad();
    ryuhaNo[0] = EmPlRyuhaSelTbl[get_PlKind()][0];
    ryuhaNo[1] = EmPlRyuhaSelTbl[get_PlKind()][1];
    ryuhaNum = 2;
    field_0xcb2 = 0;
    atkTblNo = 0;
    emplActWait = 0;
    atkHitBit = 0;
    atkHitBitOld = 0;
    setNowAct(0, atkTbl[0]);
    if (!(emflg & EMFLG_FRIEND))
        height *= 1.15f;
}

void cPl::commonInitialize()
{
    static const f32 scaleTbl[] = {
        1.0f, 1.0f, 1.0f, 1.05f, 0.95f, 1.2f, 0.95f, 0.89f, 0.89f, 0.98f, 1.05f,
        1.14f, 1.0f, 1.65f, 0.92f, 0.95f, 1.0f, 0.95f, 0.93f, 1.05f, 1.0f, 1.14f
    };
    static const f32 kabeTbl[] = {
        12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 11.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f,
        12.0f, 12.0f, 10.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f
    };
    static const f32 atariTbl[] = {
        2.0f, 2.0f, 2.0f, 2.2f, 1.7f, 2.1f, 2.0f, 1.8000001f, 2.0f, 2.0f, 2.1f,
        4.0f, 2.1f, 2.3999999f, 1.8000001f, 1.8000001f, 2.0f, 2.0f, 2.2f, 2.1f, 2.2f, 4.0f
    };
    VEC startPos;
    VEC startAng;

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
    criticalRate = field_0x16e4 + 5;
    int plId = get_PlId();
    if (plId == 21) {
        effect_sys.loadEmiData(0xFD9);
        plId = 11;
    }
    effect_sys.loadEmiData(plId + 0xFC4);
    f32 scaleAdd = 0.0f;
    if (check_EmPl() && !(emflg & EMFLG_FRIEND))
        scaleAdd += 0.15f;
    f32 rate = scaleTbl[plId] + scaleAdd;
    kabe_r = kabeTbl[plId] * rate;
    atari_r = atariTbl[plId] * rate;
    cParts::scale[0] = rate;
    cParts::scale[1] = rate;
    cParts::scale[2] = rate;
    height *= rate;
    copyVec(startPos, pos);
    copyVec(startAng, ang);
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
    copyVec(pos, startPos);
    copyVec(ang, startAng);
    u32 i;
    u32 j;
    for (i = 0; i < CPL_ATK_TYPE_MAX; i++) {
        for (j = 0; j < 8; j++)
            attackKind[i][j] = 0;
    }
    attackKind[i][j] = 0;
    attackKind[CPL_ATK_TYPE_15][0] = 2;
    for (j = 0; j < 8; j++) {
        attackKind[CPL_ATK_TYPE_JUMP_H][j] = 2;
        attackKind[CPL_ATK_TYPE_L2][j] = 8;
    }
    for (i = 0; i < CPL_ATK_TYPE_MAX; i++) {
        for (j = 0; j < 8; j++) {
            if (check_EmPl()) {
                if (emflg & EMFLG_ENEMY)
                    attackFlag[i][j] = 9;
                else
                    attackFlag[i][j] = 14;
            } else {
                attackFlag[i][j] = 6;
            }
        }
    }
    for (j = 0; j < 8; j++) {
        if (check_EmPl()) {
            if (emflg & EMFLG_ENEMY)
                attackFlag[CPL_ATK_TYPE_L2][j] = 0x8D;
            else
                attackFlag[CPL_ATK_TYPE_L2][j] = 0x8E;
        } else {
            attackFlag[CPL_ATK_TYPE_L2][j] = 0x8E;
        }
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 8; j++) {
            ryuhaHitSe[i][j].bank = PL_SE_BANK_PLCOM;
            ryuhaHitSe[i][j].no = 50;
        }
    }
    for (i = 0; i < 8; i++)
        l2AttackHitSe[i] = 50;
    motion.init(this, motionPtr);
    if (!check_EmPl())
        defEquipPower = 0.0f;
    VEC hitPos;
    u32 hit;
    startPos = pos;
    startAng = pos;
    startPos[1] += 10000.0f;
    startAng[1] -= 10000.0f;
    u32 *poly = cAD.HitCheck(hit, startPos, startAng, 0xFFFF, 0, 0, NULL, NULL);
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
        field_0x7e0 = kindTbl[plId];
    }
    plCoreBankNo = Game.get_pRoom()->coreBankNo;
    plplComBankNo = Game.get_pRoom()->plComBankNo;
    plemComBankNo = Game.get_pRoom()->emComBankNo;
}

void cPl::Main()
{
    VEC move;
    VEC nullMove;
    VEC turn;

    copyVec(oldPos, pos);
    oldHp = hp;
    copyVec(field_0x530, ang);
    ckBlockNoTblMake();
    for (u32 i = 0; i < defaultWepNum; i++)
        plWep[i]->Show();
    plDataProc();
    motStopTimerMove();
    plModeCheck();
    if (rno1 != PL_RNO1_EVENT) {
        Dm_ck();
        if (plFlag & PLFLG_FEVER_2) {
            if ((u32)Game.get_pRoom()->gameFrameCnt % 10 == 0)
                effect_sys.emi_set(EFF_FEVER_2, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        if (plFlag & PLFLG_FEVER) {
            if (rno1 != PL_RNO1_TAME && (u32)Game.get_pRoom()->gameFrameCnt % 3 == 0)
                effect_sys.emi_set(EFF_FEVER, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_ROOT)), this, 0,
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
    case 0:
        r0_init();
        break;
    case 1:
        r0_move();
        break;
    case 2:
        r0_scenario();
        break;
    }
    motStopMotMove();
    if (!check_EmPl())
        hpSub(ck_DarkWepHpDown());
    switch (nowAttackType) {
    case CPL_ATK_TYPE_L:
    case CPL_ATK_TYPE_JUMP_L:
    case CPL_ATK_TYPE_JUMP_H:
    case CPL_ATK_TYPE_L2:
        if (attackStepOld != attackStep || (plFlag & PLFLG_ATK_START)) {
            plFlag &= ~PLFLG_KYOUKA;
            plFlag &= ~PLFLG_ATK_START;
            if (GameRnd() % 100 < criticalRate)
                plFlag |= PLFLG_KYOUKA;
        }
        break;
    default:
        plFlag |= PLFLG_ATK_START;
        plFlag &= ~PLFLG_KYOUKA;
        break;
    }
    if (++paramSkillTime < 0) {
        paramSkillFlg = 0;
        paramSkillTime = 0;
        runSpeedRate = 1.0f;
        atkBasePowerRate = 1.0f;
        defBasePowerRate = 1.0f;
    }
    if (plFlag & PLFLG_AIR) {
        if (!(plStatus & PL_STATUS_4000)) {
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
        if (!(plStatus & PL_STATUS_4000)) {
            get_plNullMove(nullMove, turn);
            copyVec(move, nullMove);
            move[1] = 0.0f;
        } else {
            capVu0UnitVector(move);
            capVu0UnitVector(nullMove);
            capVu0UnitVector(turn);
        }
    }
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
        if (Sys.pad[0].rawRightY > 0xB0) {
            if (Sys.pad[0].rawRightY > 0xF8)
                pos[1] += 8.0f;
            else
                pos[1] += 1.0f;
        }
        if (Sys.pad[0].rawRightY < 0x50) {
            if (Sys.pad[0].rawRightY < 8)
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
            if (!(seq & SEQ_CLOTH_RESET))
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
    if (plStatus & PL_STATUS_L_ATK_SEQ)
        setDefaultWepAttack(0);
    seqAtkLBitChk(seq);
    if (plStatus & PL_STATUS_R_ATK_SEQ)
        setDefaultWepAttack(1);
    if (seqCallAtkREffChk(seq))
        setWepZanzouEff(0);
    if (seqCallAtkLEffChk(seq))
        setWepZanzouEff(1);
    if (seqCallWepAtkSeChk(seq))
        setWepAtkSe(seq);
    seqCallPlAtkVoiceChk(seq);
    seqFreeChk(seq);
    setBlockNo((int)(pos[2] / 200.0f) * 60 + (int)(pos[0] / 200.0f));
    if (plStatus & PL_STATUS_DM)
        plStatus |= PL_STATUS_STAND_UP;
    plMoveJoyCk();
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
                if (alpha <= 8) {
                    vanish(this);
                }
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
    stickAngle = Sys.pad[0].worldAngle;
}

void cPl::plDataProc()
{
    if (rno1 == PL_RNO1_EVENT)
        return;
    plRyuhaTimeCalc();
    if (!check_EmPl()) {
        preEmDieCounter = emDieCounter;
        emDieCounter += addEmDieCounter;
        if (emDieCounter > 99999)
            emDieCounter = 99999;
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
        if (!Flg_ck(Sys.roomFlag, 230) && !isEmDie() && ck_Moribund() && --moribundSeTime <= 0) {
            moribundSeTime = 57;
            plSeReq2D(PL_SE_BANK_CORE, 34, 0, pos);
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
    effect_sys.eff_del(0xFFF, 0xFFF, NULL, this, 0);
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

void cPl::sub_move()
{
    setPlPadData();
    padOn = 0;
    if (!seqNoButtonChk(motion.motion[MOTION_HALF_0].seqFlag)) {
        if (padBitTrg & 0x40) {
            padTrg |= PL_PAD_JUMP;
            padTrg &= ~(PL_PAD_L_ATTACK | PL_PAD_L2_ATTACK);
        }
        if (padBit & 0x4)
            padOn |= PL_PAD_GUARD;
        if (padBitTrg & 0x80) {
            if (!(plFlag & PLFLG_AIR)) {
                if (padBit & 0x8) {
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
        if (padBitTrg & 0x10) {
            if (!(plFlag & PLFLG_AIR)) {
                if (padBit & 0x8) {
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
    if (padBitTrg & 0x20)
        padTrg |= PL_PAD_SP_COMBO;
    padOnAll |= padOn;
}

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
    case 1:
        plStatus |= PL_STATUS_FREE;
        plStatus |= PL_STATUS_WAIT;
        if (!motStopTimer)
            motion.moveMotion();
        checkPadChangeAction(NULL);
        break;
    }
}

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
    case 1:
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

void cPl::r1_guardLoop()
{
    plStatus |= PL_STATUS_FREE;
    switch (rno2) {
    case 0: {
        if (!(plStatusOld & (PL_STATUS_KAIHI | PL_STATUS_GUARD))) {
            plSeReq3D(PL_SE_BANK_PLCOM, 4, pos);
            plSeReq3D(PL_SE_BANK_PL, 0x30, pos);
        }
        int plId = get_PlId();
        if (plId == 8) {
            u32 motionNo = motion.motion[MOTION_HALF_0].motionNo;
            cMotion2 *m = &motion;
            switch (motionNo) {
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 28:
            case 29:
                m->setMotion(motionPtr, PLMOT_GUARD, NULL, 0, sequencePtr, PLMOT_GUARD, 0.0f, 10.0f,
                                 _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
                timer = -1;
                break;
            default:
                m->setMotion(motionPtr, 0, NULL, 0, sequencePtr, 0, 21.0f, 0.0f,
                                 _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
                timer = 0;
                break;
            }
        } else {
            if (plId == 2)
                timer = 3;
            motion.setMotion(motionPtr, PLMOT_GUARD, NULL, 0, sequencePtr, PLMOT_GUARD, 0.0f, 10.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        }
        resetWepMove();
        resetAttackStep();
        rno2++;
    }
    case 1: {
        int plId = get_PlId();
        if (plId == 8) {
            if (timer == 0) {
                if (!motStopTimer)
                    timer++;
            } else if (timer > 0) {
                motion.setMotion(motionPtr, PLMOT_GUARD, NULL, 0, sequencePtr, PLMOT_GUARD, 0.0f, 10.0f,
                                 _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
                timer = -1;
            }
        } else if (plId == 2) {
            if (--timer <= 0) {
                timer = 9;
                plSeReq3D(PL_SE_BANK_PLCOM, 0xB4, pos);
            }
        }
        guard_loop_main();
        break;
    }
    }
}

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

void cPl::r1_guarding()
{
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_GUARDING, NULL, 0, sequencePtr, PLMOT_GUARDING, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_GUARD, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_BODY)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        plSeReq3D(PL_SE_BANK_PLCOM, 3, pos);
        plSeReq3D(PL_SE_BANK_PL, 0x31, pos);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = -dmZmove;
        if (dmMove[2] < -5.0f)
            dmMove[2] = -5.0f;
        rno2 = 1;
    case 1:
        plStatus |= PL_STATUS_GUARD;
        if (!motStopTimer) {
            MTX mat;
            dmMove[2] *= 0.8f;
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            set_SpStatData_1(SP_STAT_80, 1.2f);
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

void cPl::r1_guard_hajiki()
{
    setDmCnt(6);
    switch (rno2) {
    case 0: {
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_GUARD_HAJIKI, NULL, 0, sequencePtr, PLMOT_GUARD_HAJIKI, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_GUARD_HAJIKI, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_BODY)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        ATK_CK_WORK atk;
        pl_AttackCk(&atk, 20.0f, pos, pos, CPL_ATK_TYPE_L2, 1, 9);
        plSeReq3D(PL_SE_BANK_PLCOM, 0xBA, pos);
        plSeReq3D(PL_SE_BANK_PL, 0x33, pos);
        rno2 = 1;
    }
    case 1:
        plStatus |= PL_STATUS_GUARD;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    case 2:
        setAttackType(CPL_ATK_TYPE_L2);
        motion.setMotion(motionPtr, PLMOT_L2_ATTACK, NULL, 0, sequencePtr, PLMOT_L2_ATTACK, 0.0f, 30.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        attackStep = 1;
        rno2++;
        plPadInputClear();
    case 3:
        plStatus |= PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                setRno12(PL_RNO1_L_ATTACK_BACK, 0);
            plStatus |= PL_STATUS_NO_CANCEL;
        }
        break;
    }
}

void cPl::r1_atk_hajikare()
{
    plStatus |= PL_STATUS_ATK_HAJIKARE;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_ATK_HAJIKARE, NULL, 0, sequencePtr, PLMOT_ATK_HAJIKARE, 0.0f, 75.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_ATK_HAJIKARE, NULL, NULL, partsMat(getPartsPtr(PL_PARTS_BODY)), this, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        plSeReq3D(PL_SE_BANK_PLCOM, 3, pos);
        plSeReq3D(PL_SE_BANK_PL, 0x32, pos);
        rno2 = 1;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = 0.4f;
        dmMove[3] = 1.0f;
        timer = 0;
    case 1:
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
                f32 (*mat)[4] = getPartsPtr(jntNo[2])->getWMat2();
                if (floorFlag & 0x10) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    effPos[0] = mat[3][0];
                    effPos[1] = y;
                    effPos[2] = mat[3][2];
                    effect_sys.emi_set(EFF_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else {
                    u32 no = effect_sys.plLefEffCall(0, floorFlag);
                    if (no != cEFF_SYSTEM::EFF_NONE)
                        effect_sys.emi_set(no, mat[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
                mat = getPartsPtr(jntNo[3])->getWMat2();
                if (floorFlag & 0x10) {
                    f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
                    effPos[0] = mat[3][0];
                    effPos[1] = y;
                    effPos[2] = mat[3][2];
                    effect_sys.emi_set(EFF_STEP_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                } else {
                    u32 no = effect_sys.plLefEffCall(0, floorFlag);
                    if (no != cEFF_SYSTEM::EFF_NONE)
                        effect_sys.emi_set(no, mat[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
                }
            }
        }
        break;
    case 2: {
        plStatus |= PL_STATUS_STAND_UP;
        resetWepMove();
        u8 no = get_wait_motNo();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 60.0f, _Motion::FLAG_LOOP);
        resetWepMove();
        resetAttackStep();
        rno2++;
    }
    case 3:
        if (!motStopTimer) {
            MTX mat;
            if (motion.moveMotion())
                setRno12(PL_RNO1_WAIT, 0);
            set_SpStatData_1(SP_STAT_80, 1.2f);
            sceVu0RotMatrixY(mat, unitMat, dmAngY);
            sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
            checkPadChangeAction(NULL);
        }
        break;
    }
}

void cPl::r1_lDamage()
{
    int no = PLMOT_DM_14;
    switch (rno2) {
    case 0:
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
                    no = PLMOT_DM_12;
                    seNo = (GameRnd() & 3) + 0x34;
                } else {
                    no = PLMOT_DM_12;
                    seNo = (GameRnd() & 1) + 0x38;
                }
                plSeReq3D(PL_SE_BANK_PL, seNo, pos);
                break;
            case 2:
                if (GameRnd() & 1) {
                    no = PLMOT_DM_13;
                    seNo = (GameRnd() & 3) + 0x34;
                } else {
                    no = PLMOT_DM_13;
                    seNo = (GameRnd() & 1) + 0x38;
                }
                plSeReq3D(PL_SE_BANK_PL, seNo, pos);
                break;
            }
        } else {
            no = GameRnd() % 1 + PLMOT_DM_BACK;
        }
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_08)
            plStatus |= PL_STATUS_NO_CANCEL;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        rno2 = 1;
        if (dmComboAdd)
            dmComboTimer = 0;
    case 1:
        if (dmComboAdd && ++dmComboTimer > 10) {
            int parts = GameRnd() & 3;
            switch (parts) {
            case 0:
                effect_sys.emi_set(EFF_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(5)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_6, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(9)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_6, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(15)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_6, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(18)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_6, 0, 0);
                break;
            }
            dmZmove *= 0.3f;
            rno2 = 0;
            dmComboAdd = 0;
        }
        plStatus |= PL_STATUS_DM;
        if (motion.motion[MOTION_HALF_0].motionNo == PLMOT_DM_BACK)
            dmStatus |= PL_DMST_L_BACK;
        else
            dmStatus |= PL_DMST_L;
        if (!motStopTimer) {
            MTX mat;
            dmMove[2] *= 0.75f;
            if (motion.moveMotion() == _Motion::STATE_END)
                dm_to_normal();
            set_SpStatData_1(SP_STAT_80, 1.2f);
            sceVu0RotMatrixY(mat, unitMat, dmAngY);
            sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
            if (check_EmPl() && (kaihiDir & 0x80))
                dm_to_normal();
            plDmCancelActionCk();
        }
        break;
    }
}

void cPl::r1_Hikiyose()
{
    MTX mat;

    plStatus |= PL_STATUS_DM | PL_STATUS_STAND_UP;
    dmStatus |= PL_DMST_HIKIYOSE;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_HIKIYOSE, NULL, 0, sequencePtr, PLMOT_HIKIYOSE, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_08)
            plStatus |= PL_STATUS_NO_CANCEL;
        plSeReq3D(PL_SE_BANK_PL, 0x3A, pos);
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
    case 1:
        setDmCnt(1);
        if (!motStopTimer) {
            if (motion.moveMotion())
                rno2++;
        }
        break;
    case 2:
        motion.setMotion(motionPtr, PLMOT_HIKIYOSE_LOOP, NULL, 0, sequencePtr, PLMOT_HIKIYOSE_LOOP, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        timer2 = 0;
        rno2++;
    case 3:
        setDmCnt(5);
        if (!motStopTimer) {
            timer++;
            motion.moveMotion();
            plStatus |= PL_STATUS_200000;
            f32 dist = capVu0LengthAB(dm.pos, pos);
            if (timer > 40 || dist < 20.0f || fabsf(dmMove[2]) < 0.1f) {
                plFlag &= ~PLFLG_AIR;
                setRno12(PL_RNO1_L_DAMAGE, 0);
            }
            plDmCancelActionCk();
        }
        break;
    }
    set_SpStatData_1(SP_STAT_80, 1.2f);
    sceVu0RotMatrixY(mat, unitMat, dmAngY);
    sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
}

void cPl::r1_flyDamage()
{
    plStatus |= PL_STATUS_200000;
    dmStatus |= PL_DMST_FLY;
    switch (rno2) {
    case 0:
        plStatus |= PL_STATUS_JUMP_U;
        plFlag |= PLFLG_AIR;
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_FLY, NULL, 0, sequencePtr, PLMOT_FLY, 0.0f, 0.0f, 0);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_08)
            plStatus |= PL_STATUS_NO_CANCEL;
        plSeReq3D(PL_SE_BANK_PL, 0x3A, pos);
        if (!check_EmPl())
            setDmCnt(40);
        timer = 0;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        copyVec(airMove, unitVec);
        rno2++;
    case 1:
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

void cPl::r1_flyBoundDamage()
{
    dmStatus |= PL_DMST_FLY_BOUND;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_FLY_BOUND, NULL, 0, sequencePtr, PLMOT_FLY_BOUND, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP);
        resetAttackStep();
        plPadInputClear();
        rno2++;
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

void cPl::r1_huttobiDamage()
{
    plStatus |= PL_STATUS_DM | PL_STATUS_STAND_UP;
    dmStatus |= PL_DMST_HUTTOBI;
    switch (rno2) {
    case 0:
        resetWepMove();
        timer = 0;
        if (GameRnd() & 1)
            timer = 1;
        if (timer == 1) {
            motion.setMotion(motionPtr, PLMOT_HUTTOBI_B, NULL, 0, sequencePtr, PLMOT_HUTTOBI_B, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        } else {
            motion.setMotion(motionPtr, PLMOT_HUTTOBI, NULL, 0, sequencePtr, PLMOT_HUTTOBI, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        }
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_08)
            plStatus |= PL_STATUS_NO_CANCEL;
        plSeReq3D(PL_SE_BANK_PL, 0x3A, pos);
        rno2 = 1;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = -dmZmove;
        dmMove[3] = 1.0f;
        ang[1] = Muki_plus_y(pos, dm.pos, 0.0f, PI);
        rno2++;
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion())
                rno2++;
            dmMove[2] *= 0.97f;
        }
        break;
    case 2:
        if (timer == 1) {
            motion.setMotion(motionPtr, PLMOT_HUTTOBI_LOOP, NULL, 0, sequencePtr, PLMOT_HUTTOBI_LOOP, 0.0f, 20.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        } else {
            motion.setMotion(motionPtr, PLMOT_HUTTOBI_B_LOOP, NULL, 0, sequencePtr, PLMOT_HUTTOBI_B_LOOP, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        }
        timer2 = 0;
        rno2++;
    case 3:
        setDmCnt(5);
        if (!motStopTimer) {
            motion.moveMotion();
            plStatus |= PL_STATUS_200000;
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
    case 4:
        if (timer == 1) {
            motion.setMotion(motionPtr, PLMOT_HUTTOBI_LAND, NULL, 0, sequencePtr, PLMOT_HUTTOBI_LAND, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        } else {
            motion.setMotion(motionPtr, PLMOT_HUTTOBI_B_LAND, NULL, 0, sequencePtr, PLMOT_HUTTOBI_B_LAND, 0.0f, 0.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        }
        rno2++;
    case 5:
        setDmCnt(5);
        if (!motStopTimer) {
            plStatus |= PL_STATUS_200000;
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
    case 6:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_BOUND, NULL, 0, sequencePtr, PLMOT_BOUND, 0.0f, 10.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        rno2++;
    case 7:
        dmStatus |= PL_DMST_FLY_BOUND;
        plStatus |= PL_STATUS_200000;
        if (!motStopTimer) {
            if (motion.moveMotion())
                setRno12(PL_RNO1_AO_DOWN_DAMAGE, 0);
        }
        dmMove[2] *= 0.98f;
        if (Game.get_pRoom()->get_gameFrameCnt() % 3 == 0) {
            cParts *parts = getPartsPtr(jntNo[4]);
            u32 no = effect_sys.plLefEffCall(0, floorFlag);
            if (no != cEFF_SYSTEM::EFF_NONE)
                effect_sys.emi_set(no, parts->getWMat2()[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        break;
    }
    MTX mat;
    set_SpStatData_1(SP_STAT_80, 1.2f);
    sceVu0RotMatrixY(mat, unitMat, ang[1]);
    sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
}

void cPl::r1_DownDamage()
{
    plStatus |= PL_STATUS_DM;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_DOWN, NULL, 0, sequencePtr, PLMOT_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_08)
            plStatus |= PL_STATUS_NO_CANCEL;
        if (GameRnd() & 4)
            plSeReq3D(PL_SE_BANK_PL, GameRnd() % 3 + 0x2D, pos);
        rno2++;
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = dmZmove;
        timer = 0;
        if (dmComboAdd)
            dmComboTimer = 0;
    case 1:
        if (dmComboAdd && ++dmComboTimer > 10) {
            int parts = GameRnd() & 3;
            switch (parts) {
            case 0:
                effect_sys.emi_set(EFF_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(5)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_6, 0, 0);
                break;
            case 1:
                effect_sys.emi_set(EFF_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(9)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_6, 0, 0);
                break;
            case 2:
                effect_sys.emi_set(EFF_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(15)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_6, 0, 0);
                break;
            case 3:
                effect_sys.emi_set(EFF_DM_REPEAT, NULL, NULL, partsMat(getPartsPtr(18)), this, 0,
                                   cEFF_SYSTEM::EFF_KIND_6, 0, 0);
                break;
            }
            dmZmove *= 0.3f;
            rno2 = 0;
            dmComboAdd = 0;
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
            if ((dm.emflg & EMFLG_PL) && PlCtrl.pPl->getId() == 6 && dm.atk.type == 0)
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

void cPl::r1_UtuDownDamage()
{
    plStatus |= PL_STATUS_DM;
    dmStatus |= PL_DMST_DOWN;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_UTU_DOWN, NULL, 0, sequencePtr, PLMOT_UTU_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 0;
        rno2++;
    case 1:
        timer++;
        if (!motStopTimer)
            motion.moveMotion();
        if (timer > 20)
            setRno12(PL_RNO1_UTU_OKI_DAMAGE, 0);
        break;
    }
}

void cPl::r1_AoDownDamage()
{
    plStatus |= PL_STATUS_DM;
    dmStatus |= PL_DMST_DOWN;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_AO_DOWN, NULL, 0, sequencePtr, PLMOT_AO_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 0;
        rno2++;
    case 1:
        timer++;
        if (!motStopTimer)
            motion.moveMotion();
        if (timer > 20)
            setRno12(PL_RNO1_AO_OKI_DAMAGE, 0);
        break;
    }
}

void cPl::r1_utu_okiDamage()
{
    plStatus |= PL_STATUS_DM;
    if (!check_EmPl())
        setDmCnt(3);
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_UTU_OKI, NULL, 0, sequencePtr, PLMOT_UTU_OKI, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 0;
        rno2++;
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

void cPl::r1_bound_Damage()
{
    plStatus |= PL_STATUS_DM;
    dmStatus |= PL_DMST_FLY_BOUND;
    switch (rno2) {
    case 0: {
        resetWepMove();
        int no = PLMOT_BOUND;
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
    case 1:
        if (!motStopTimer) {
            dmMove[2] *= 0.7f;
            if (motion.moveMotion())
                setRno12(PL_RNO1_AO_DOWN_DAMAGE, 0);
            timer++;
            if (dm.emflg & EMFLG_PL) {
                if (PlCtrl.pPl->getId() == 4 && dm.atk.type == 0) {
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

void cPl::r1_ao_okiDamage()
{
    plStatus |= PL_STATUS_DM;
    if (!check_EmPl())
        setDmCnt(3);
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_AO_OKI, NULL, 0, sequencePtr, PLMOT_AO_OKI, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 0;
        rno2++;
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

void cPl::r1_piyo_Damage()
{
    dmStatus |= PL_DMST_PIYO;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_PIYO, NULL, 0, sequencePtr, PLMOT_PIYO, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        timer = 240;
        plSeReq3D(PL_SE_BANK_PL, 0x3D, pos);
        rno2++;
    case 1: {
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
            m->setMotion(motionPtr, PLMOT_PIYO_END, NULL, 0, sequencePtr, PLMOT_PIYO_END, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE);
        }
        if (timer & 1)
            effect_sys.emi_set(EFF_PIYO, NULL, NULL, partsMat(getPartsPtr(jntNo[11])), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        break;
    }
    case 2:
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

void cPl::r1_kabe_dwon_Damage()
{
    plStatus |= PL_STATUS_DM;
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_DOWN, NULL, 0, sequencePtr, PLMOT_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_KABE, NULL, NULL, partsMat(getPartsPtr(1)), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (plStatusOld & PL_STATUS_08)
            plStatus |= PL_STATUS_NO_CANCEL;
        if (GameRnd() & 4)
            plSeReq3D(PL_SE_BANK_PL, GameRnd() % 5 + 0x28, pos);
        timer = 0;
        rno2++;
        setDmCnt(motStopTimer + 40);
        copyVec(airMove, unitVec);
    case 1:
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

void cPl::r1_Die()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, PLMOT_DIE, NULL, 0, sequencePtr, PLMOT_DIE, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_08)
            plStatus |= PL_STATUS_NO_CANCEL;
        if (check_EmPl())
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), plKind + 10, pos, 0, 0, 0, 0);
        rno2++;
    case 1:
        plStatus |= PL_STATUS_DM;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                rno2++;
        }
        break;
    case 2:
        emflg |= EMFLG_DIE;
        plStatus |= PL_STATUS_DM;
        if (!motStopTimer)
            motion.moveMotion();
        break;
    }
}

void cPl::r1_fly_Die()
{
    setDmCnt(2);
    plStatus |= PL_STATUS_DM;
    switch (rno2) {
    case 0:
        plFlag &= ~PLFLG_FEVER_2;
        plFlag |= PLFLG_AIR;
        plStatus |= PL_STATUS_JUMP_U;
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_FLY, NULL, 0, sequencePtr, PLMOT_FLY, 0.0f, 0.0f, 0);
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_08)
            plStatus |= PL_STATUS_NO_CANCEL;
        if (check_EmPl())
            SndSE.seReq3D(Game.get_pRoom()->get_stageBankNo(), plKind + 10, pos, 0, 0, 0, 0);
        copyVec(airMove, unitVec);
        speedY = 80.0f * 0.01f;
        gravity = 9.0f * 0.01f;
        rno2++;
    case 1:
        plStatus |= PL_STATUS_DM;
        if (!motStopTimer)
            motion.moveMotion();
        if (speedY < 0.0f && (plFlag & PLFLG_GROUND)) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
        }
        break;
    case 2:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_BOUND, NULL, 0, sequencePtr, PLMOT_BOUND, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
    case 3:
        plStatus |= PL_STATUS_DM;
        dmStatus |= PL_DMST_FLY_BOUND;
        if (!motStopTimer) {
            if (motion.moveMotion())
                rno2++;
        }
        break;
    case 4:
        rno2++;
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_AO_DOWN, NULL, 0, sequencePtr, PLMOT_AO_DOWN, 0.0f, 0.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
    case 5:
        if (!motStopTimer) {
            if (motion.moveMotion())
                rno2++;
        }
        break;
    case 6:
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
    if (plStatusOld & PL_STATUS_08)
        plStatus |= PL_STATUS_NO_CANCEL;
    setRno12(PL_RNO1_PIYO, 0);
    r1_piyo_Damage();
}

void cPl::r1_jumpReady()
{
    setRno12(PL_RNO1_JUMP_U, 0);
    r1_jumpU();
}

void cPl::r1_jumpU()
{
    int isNext = 0;
    switch (rno2) {
    case 0: {
        rno2 = 1;
        plFlag |= PLFLG_AIR;
        plStatus |= PL_STATUS_JUMP_U;
        resetWepMove();
        u8 no = get_jumpU0_motNo();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, 0);
        resetAttackStep();
        plPadInputClear();
        jumpRateSet();
        plSeReq3D(PL_SE_BANK_PLCOM, 2, pos);
        plSeReq3D(PL_SE_BANK_PL, 0x1F, pos);
        kakkuNum = 1;
    }
    case 1:
    case 2:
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

void cPl::r1_jumpD()
{
    switch (rno2) {
    case 0:
    case 2:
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
    case 1:
        if (plFlag & PLFLG_GROUND) {
            setRno12(PL_RNO1_JUMP_LAND, 0);
            r1_jumpLand();
        } else if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                if (motion.motion[MOTION_HALF_0].motionNo != PLMOT_JUMP_D)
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
    case 1:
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

int cPl::getPl_Keyck_kaihi()
{
    int no = PLMOT_KAIHI_M;
    f32 stick = 0.0f;
    if (!check_EmPl()) {
        if (padBitOld & PL_PAD_BIT_MOVE) {
            f32 angY = Adjust_theta(ang[1]);
            stick = Adjust_theta(Adjust_theta(stickAngle) - angY);
        }
        if (stick >= -PI / 4.0f && stick <= PI / 4.0f)
            no = PLMOT_KAIHI_M;
        else if (stick >= PI / 4.0f && stick <= PI * 3.0f / 4.0f)
            no = PLMOT_KAIHI_L;
        else if (stick >= -PI * 3.0f / 4.0f && stick <= -PI / 4.0f)
            no = PLMOT_KAIHI_R;
        else if ((stick >= -PI && stick <= -PI * 3.0f / 4.0f) || (stick >= PI * 3.0f / 4.0f && stick <= PI))
            no = PLMOT_KAIHI_B;
        return no;
    } else {
        no = PLMOT_KAIHI_B;
        if (kaihiDir & PL_KAIHI_L)
            no = PLMOT_KAIHI_L;
        if (kaihiDir & PL_KAIHI_R)
            no = PLMOT_KAIHI_R;
        if (kaihiDir & PL_KAIHI_M)
            no = PLMOT_KAIHI_M;
        if (kaihiDir & PL_KAIHI_B)
            no = PLMOT_KAIHI_B;
        return no;
    }
}

void cPl::pl_kaihi_move()
{
}

void cPl::r1_kaihi()
{
    if (!check_EmPl())
        setDmCnt(3);
    plStatus |= PL_STATUS_KAIHI;
    switch (rno2) {
    case 0: {
        resetWepMove();
        int no = getPl_Keyck_kaihi();
        motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, 0.0f, _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        if (get_PlId() != 21)
            plSeReq3D(PL_SE_BANK_PL, no == PLMOT_KAIHI_M ? 0x22 : 0x23, pos);
        timer = 0;
        rno2++;
        if (check_EmPl())
            setDmCnt(20);
    }
    case 1:
        plStatus |= PL_STATUS_STAND_UP;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                pl_to_normal();
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
            if (get_PlId() != 21) {
                if (seq & SEQ_EFF)
                    plSeReq3D(PL_SE_BANK_PLCOM, 1, pos);
            } else {
                switch (motion.motion[MOTION_HALF_0].motionNo) {
                case PLMOT_KAIHI_M:
                    if (motFramePassCheck(10.0f))
                        SndSE.seReq3D(plEmBankNo, 0xF, pos, 0, 0, 0, 0);
                    break;
                case PLMOT_KAIHI_B:
                    if (motFramePassCheck(11.0f))
                        SndSE.seReq3D(plEmBankNo, 0xF, pos, 0, 0, 0, 0);
                    break;
                default:
                    if (motFramePassCheck(0.0f))
                        SndSE.seReq3D(plEmBankNo, 0xF, pos, 0, 0, 0, 0);
                    break;
                }
            }
        }
        break;
    }
}

void cPl::r1_down_kaihi()
{
    plStatus |= PL_STATUS_KAIHI;
    setDmCnt(2);
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_DOWN_KAIHI, NULL, 0, sequencePtr, PLMOT_DOWN_KAIHI, 0.0f, 5.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        speedY = 40.0f * 0.01f;
        gravity = 3.5f * 0.01f;
        plFlag |= PLFLG_AIR;
        timer = 0;
        rno2++;
    case 1:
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

void cPl::r1_Tame()
{
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_TAME, NULL, 0, sequencePtr, PLMOT_TAME, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        resetWepMove();
        resetAttackStep();
        rno2 = 1;
        timer = 0;
        plFlag |= PLFLG_FEVER;
        effect_sys.emi_set(EFF_TAME, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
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
        tameSeTime = 0;
    case 1:
        plStatus |= PL_STATUS_FREE;
        if (!motStopTimer) {
            if (++timer > 120)
                setRno12(PL_RNO1_WAIT, 0);
            motion.moveMotion();
            if (get_PlId() == 16)
                effect_sys.emi_set(EFF_TAME_16, NULL, NULL, partsMat(plWep[0]->getPartsPtr(0)), plWep[0], 0,
                                   cEFF_SYSTEM::EFF_KIND_0, 2, 2);
            if (--tameSeTime <= 0) {
                tameSeTime = 27;
                plSeReq3D(PL_SE_BANK_PLCOM, 0xBD, pos);
            }
        }
        break;
    }
}

void cPl::r1_hAttackJump()
{
    switch (rno2) {
    case 0:
        motion.setMotion(motionPtr, PLMOT_H_ATTACK_JUMP, NULL, 0, sequencePtr, PLMOT_H_ATTACK_JUMP, 0.0f, 10.0f, 0);
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_JUMP_H);
        attackStep++;
        rno2 = 1;
        speedY = jumpSpeed / 5.0f;
        gravity = gravityDef / 5.4f;
        plPadInputClear();
    case 1:
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
                motion.setMotion(motionPtr, PLMOT_H_ATTACK_JUMP_LOOP, NULL, 0, sequencePtr, PLMOT_H_ATTACK_JUMP_LOOP,
                                 0.0f, 0.0f, _Motion::FLAG_LOOP);
                plSeReq3D(PL_SE_BANK_PL, 2, pos);
            }
        }
        break;
    case 2:
        plStatus |= PL_STATUS_08;
        if (plStatusOld & PL_STATUS_JUMP_D)
            gravity = gravityDef * 2.3f;
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
            motion.setMotion(motionPtr, PLMOT_H_ATTACK_JUMP_LAND, NULL, 0, sequencePtr, PLMOT_H_ATTACK_JUMP_LAND, 0.0f,
                             0.0f, _Motion::FLAG_ROOT_MOVE);
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
        break;
    case 3: {
        plStatus |= PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plPadInputClear();
                plStatus |= PL_STATUS_NO_CANCEL;
                setRno12(PL_RNO1_WAIT, 0);
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_JUMP_L);
        u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
        if (seq & SEQ_EFF)
            effect_sys.emi_set(EFF_H_ATTACK_JUMP, NULL, NULL, partsMat(plWep[0]->getPartsPtr(0)), plWep[0], 0,
                               cEFF_SYSTEM::EFF_KIND_99, 0, 0);
        if (seq & SEQ_CANCEL)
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

void cPl::r1_Kakku()
{
    switch (rno2) {
    case 0:
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_KAKKU) {
            rno2 = 2;
            motion.setMotion(motionPtr, PLMOT_KAKKU, NULL, 0, sequencePtr, PLMOT_KAKKU, 0.0f, 10.0f,
                             _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        } else {
            VEC start;
            VEC end;
            VEC hitPos;
            u32 hit;
            start = pos;
            end = pos;
            start[1] = pos[1] + 5.0f;
            end[1] -= 10000.0f;
            u32 *poly = cAD.HitCheck(hit, start, end, ATARI_GROUND, 0, 0, NULL, NULL);
            if (hit) {
                cAD.getKoten(poly, 0, hitPos);
                dmMove[2] = hitPos[1] + 32.0f;
            } else {
                dmMove[2] = pos[1];
            }
            speedY = 0.0f;
            gravity = 0.0f;
            dmMove[3] = dmMove[2] - pos[1];
            motion.setMotion(motionPtr, PLMOT_KAKKU_U, NULL, 0, sequencePtr, PLMOT_KAKKU_U, 0.0f, 10.0f, 0);
        }
        copyVec(airMove, unitVec);
        break;
    case 1:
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
                motion.setMotion(motionPtr, PLMOT_KAKKU, NULL, 0, sequencePtr, PLMOT_KAKKU, 0.0f, 10.0f,
                                 _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
                plPadInputClear();
                gravity = 0.0f;
                speedY = -(gravityDef * 1.5f);
            }
        }
        break;
    case 2:
        if (!motStopTimer) {
            motion.moveMotion();
            if (get_PlId() == 15)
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

void cPl::r1_KakkuLand()
{
    switch (rno2) {
    case 0:
        resetWepMove();
        motion.setMotion(motionPtr, PLMOT_KAKKU_LAND, NULL, 0, sequencePtr, PLMOT_KAKKU_LAND, 0.0f, 0.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetAttackStep();
        plPadInputClear();
        gravity = gravityDef;
        speedY = jumpSpeed;
        rno2 = 1;
    case 1:
        plStatus |= PL_STATUS_JUMP_LAND;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                setRno12(PL_RNO1_WAIT, 0);
            else if (get_PlId() == 9 && motFramePassCheck(0.0f) == 1)
                effect_sys.emi_set(EFF_KAKKU_LAND_9, NULL, NULL, partsMat(this), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0,
                                   0);
            u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
            checkPadChangeAction(&seq);
        }
        break;
    }
}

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

void cPl::r1_umaRide()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_STAND_UP;
    plFlag |= PLFLG_UMA_RIDE;
    switch (rno2) {
    case 0:
        rno2 = 1;
        uma->setUmaNori(this);
        plFlag |= PLFLG_UMA | PLFLG_UMA_NORIORI;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PLMOT_UMA_RIDE, NULL, 0, sequencePtr, PLMOT_UMA_RIDE, 0.0f, 0.0f, 0);
        plSeReq3D(PL_SE_BANK_PL, 0x20, pos);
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

void cPl::r1_umaGetdown()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_STAND_UP;
    switch (rno2) {
    case 0:
        rno2 = 1;
        plFlag |= PLFLG_UMA_NORIORI;
        uma->setUmaOri();
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PLMOT_UMA_GETDOWN, NULL, 0, sequencePtr, PLMOT_UMA_GETDOWN, 0.0f, 10.0f, 0);
    case 1:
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
    case 2:
        rno2 = 3;
        plFlag |= PLFLG_AIR;
        motion.setMotion(motionPtr, PLMOT_JUMP_D, NULL, 0, sequencePtr, PLMOT_JUMP_D, 0.0f, 10.0f, _Motion::FLAG_LOOP);
        gravity = gravityDef;
        speedY = -gravityDef * 6.0f;
    case 3:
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

void cPl::r1_umaWait()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_STAND_UP;
    switch (rno2) {
    case 0:
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PLMOT_UMA_WAIT, NULL, 0, sequencePtr, PLMOT_UMA_WAIT,
                         0.0f, 10.0f, _Motion::FLAG_LOOP);
    case 1:
        if (!motStopTimer)
            motion.moveMotion();
        plUmaChgAct();
        break;
    }
}

void cPl::r1_umaRun()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_STAND_UP;
    switch (rno2) {
    case 0:
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PLMOT_UMA_RUN, NULL, 0, sequencePtr, PLMOT_UMA_RUN,
                         uma->motion.motion[MOTION_HALF_0].frame, 10.0f, _Motion::FLAG_LOOP);
    case 1:
        if (!motStopTimer)
            motion.moveMotion();
        plUmaChgAct();
        break;
    }
}

void cPl::r1_umaStop()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_STAND_UP;
    switch (rno2) {
    case 0:
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PLMOT_UMA_STOP, NULL, 0, sequencePtr, PLMOT_UMA_STOP,
                         uma->motion.motion[MOTION_HALF_0].frame, 10.0f, 0);
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                plUmaChgAct();
        }
        break;
    }
}

void cPl::r1_umalAttack()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_STAND_UP | PL_STATUS_08;
    switch (rno2) {
    case 0: {
        int step = 1;
        rno2 = step;
        resetWepMove();
        attackStep = step;
        plPadInputClear();
        setAttackType(CPL_ATK_TYPE_15);
        motion.setMotion(motionPtr, PLMOT_UMA_L_ATTACK, NULL, 0, sequencePtr, PLMOT_UMA_L_ATTACK, 0.0f, 0.0f, 0);
    }
    case 1:
        plStatus |= PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plUmaChgAct();
                plPadInputClear();
                plStatus |= PL_STATUS_NO_CANCEL;
            } else {
                int id = get_PlId();
                u32 seq = motion.motion[MOTION_HALF_0].seqFlag;
                if (id == 7 && (seq & SEQ_EFF))
                    effect_sys.emi_set(EFF_UMA_L_ATTACK_7, NULL, NULL, partsMat(plWep[0]->getPartsPtr(0)), plWep[0], 0,
                                       cEFF_SYSTEM::EFF_KIND_99, 0, 0);
            }
        }
        set_wepAtkAdj(ATTACK_POS_SCALE_TYPE_L);
        break;
    }
}

void cPl::r1_umahAttack()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_STAND_UP | PL_STATUS_08;
    switch (rno2) {
    case 0:
        rno2 = 1;
        resetWepMove();
        setAttackType(CPL_ATK_TYPE_L);
        attackStep++;
        plPadInputClear();
        motion.setMotion(motionPtr, PLMOT_UMA_H_ATTACK, NULL, 0, sequencePtr, PLMOT_UMA_H_ATTACK, 0.0f, 10.0f, 0);
    case 1:
        plStatus |= PL_STATUS_08;
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                plPadInputClear();
                plStatus |= PL_STATUS_NO_CANCEL;
                plUmaChgAct();
            }
        }
        break;
    }
}

void cPl::r1_umaDamage()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_STAND_UP;
    switch (rno2) {
    case 0:
        rno2 = 1;
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        motion.setMotion(motionPtr, PLMOT_UMA_DAMAGE, NULL, 0, sequencePtr, PLMOT_UMA_DAMAGE, 0.0f, 10.0f, 0);
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END)
                plUmaChgAct();
        }
        break;
    }
}

void cPl::r1_umaButtobi()
{
    invincibleTime = 2;
    setDmCnt(2);
    plStatus |= PL_STATUS_DM | PL_STATUS_STAND_UP;
    dmStatus |= PL_DMST_HUTTOBI;
    switch (rno2) {
    case 0:
        rno2++;
        resetWepMove();
        plFlag |= PLFLG_UMA_NORIORI;
        resetAttackStep();
        plPadInputClear();
        if (plStatusOld & PL_STATUS_08)
            plStatus |= PL_STATUS_NO_CANCEL;
        motion.setMotion(motionPtr, PLMOT_UMA_BUTTOBI, NULL, 0, sequencePtr, PLMOT_UMA_BUTTOBI, 0.0f, 0.0f, 0);
        dmMove[0] = 0.0f;
        dmMove[1] = 0.0f;
        dmMove[2] = 0.0f;
        dmMove[3] = 1.0f;
        speedY = 0.0f;
        gravity = 0.0f;
        plSeReq3D(PL_SE_BANK_PL, 0x21, pos);
    case 1:
        if (!motStopTimer) {
            if (motion.moveMotion() == _Motion::STATE_END) {
                rno2++;
                plStatus |= PL_STATUS_JUMP_U;
                plFlag |= PLFLG_AIR;
                plFlag &= ~PLFLG_UMA;
                uma->setUmaKirihanasi();
                uma = NULL;
                motion.setMotion(motionPtr, PLMOT_HUTTOBI_LOOP, NULL, 0, sequencePtr, PLMOT_HUTTOBI_LOOP, 0.0f, 20.0f,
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
    case 2:
        if (!motStopTimer)
            motion.moveMotion();
        if (plFlag & PLFLG_GROUND) {
            rno2++;
            plFlag &= ~PLFLG_AIR;
            motion.setMotion(motionPtr, PLMOT_HUTTOBI_LAND, NULL, 0, sequencePtr, PLMOT_HUTTOBI_LAND, 0.0f, 20.0f,
                             _Motion::FLAG_ROOT_MOVE);
            dmLandEffSet();
        }
        break;
    case 3:
        if (motion.moveMotion() == _Motion::STATE_END) {
            rno2++;
            motion.setMotion(motionPtr, PLMOT_BOUND, NULL, 0, sequencePtr, PLMOT_BOUND, 0.0f, 10.0f,
                             _Motion::FLAG_ROOT_MOVE);
        }
        break;
    case 4:
        if (motion.moveMotion() == _Motion::STATE_END) {
            plFlag &= ~PLFLG_UMA_NORIORI;
            uma = NULL;
            setRno12(PL_RNO1_AO_DOWN_DAMAGE, 0);
        }
        dmMove[2] += 0.2f * 0.1f;
        break;
    }
    MTX mat;
    set_SpStatData_1(SP_STAT_80, 1.2f);
    sceVu0RotMatrixY(mat, unitMat, ang[1]);
    sceVu0ApplyMatrix(pushMove, mat[0], dmMove);
}

void cPl::r1_umaRunStart()
{
    setRno12(PL_RNO1_UMA_RUN, 0);
    r1_umaRun();
}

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
                plSeReq3D(PL_SE_BANK_PLEMCOM, 0x27, pos);
            ATK_CK_WORK atk;
            VEC start = {0.0f, 5.0f, 0.0f, 1.0f};
            VEC end;
            sceVu0ApplyMatrix(end, get_oldLMat()[0], start);
            sceVu0ApplyMatrix(start, getWMat2()[0], start);
            pl_AttackCk(&atk, 10.0f, start, end, CPL_ATK_TYPE_15, 1, 9);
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
                plSeReq3D(PL_SE_BANK_PLEMCOM, 0x27, pos);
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

INCLUDE_ASM(r1_event__3cPl);

INCLUDE_ASM(r0_scenario__3cPl);

INCLUDE_ASM(WepRelease__3cPl);

INCLUDE_ASM(SetWepParent__3cPl);

INCLUDE_ASM(Settokusyu_trans__3cPlPfT1);

INCLUDE_ASM(Settokusyu_flag__3cPlUc);

INCLUDE_ASM(setWepParam__3cPl);

INCLUDE_ASM(get_CreateWepData__3cPlRUsT1RUc);

INCLUDE_ASM(plCameraLoad__3cPl);

INCLUDE_ASM(plCameraReq__3cPlUiUc);

INCLUDE_ASM(plGuardTimerCalc__3cPl);

INCLUDE_ASM(plRyuhaTimeCalc__3cPl);

INCLUDE_ASM(plComboCalc__3cPl);

INCLUDE_ASM(plModeCheck__3cPl);

INCLUDE_ASM(plVitalCalc__3cPl);

INCLUDE_ASM(ck_DarkWepHpDown__3cPl);

INCLUDE_ASM(hpAddDarkWepHit__3cPli);

INCLUDE_ASM(plGaugeCalc__3cPl);

INCLUDE_ASM(plFeverCalc__3cPl);

INCLUDE_ASM(plFeverStart__3cPl);

INCLUDE_ASM(SpStat_data_clear__3cPl);

INCLUDE_ASM(plEquipDataSet__3cPl);

INCLUDE_ASM(plMoveJoyCk__3cPl);

INCLUDE_ASM(get_PlId__3cPl);

INCLUDE_ASM(umaQuickStart__3cPl);

INCLUDE_ASM(umaQuickReStart__3cPl);

INCLUDE_ASM(umaQuickEnd__3cPl);

INCLUDE_ASM(setPlPadData__3cPl);

INCLUDE_ASM(seqFreeChk__3cPlUi);

INCLUDE_ASM(parts_rot_proc__3cPl);

INCLUDE_ASM(set_eventMotionData__3cPlPvT1PUcT3UcUi);

INCLUDE_ASM(get_plNullMove__3cPlPfT1);

INCLUDE_ASM(dmLandEffSet__3cPl);

INCLUDE_ASM(plEquip_Proc__3cPl);

INCLUDE_ASM(plEquip_Shingen__3cPl);

INCLUDE_ASM(plEventFlagOn__3cPl);
