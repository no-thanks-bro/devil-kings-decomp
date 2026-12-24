#include "cPl.h"
#include "AtariCtrl.h"
#include "cCloth.h"
#include "cComboRewardCtrl.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "cPlWep.h"
#include "cRoom.h"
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
    EFF_STEP_WATER = 0xA7,
    EFF_ATK_HAJIKARE = 0x178,
    EFF_FEVER_2 = 0x19C,
    EFF_FEVER = 0x420,
    EFF_DM_REPEAT = 0x4E8 /* one blow hits it again and again */
};

/* A bit of _Motion::seqFlag */
enum
{
    SEQ_CLOTH_RESET = 0x80000 /* the cloth begins anew */
};

/* The parts of a player */
enum
{
    PARTS_ROOT = 0,
    PARTS_BODY = 2
};

/* The motions that all players have */
enum
{
    MOT_GUARD = 6,
    MOT_GUARDING = 7,
    MOT_GUARD_HAJIKI = 10,
    MOT_DM_12 = 12,
    MOT_DM_13 = 13,
    MOT_DM_14 = 14,
    MOT_DM_BACK = 15,
    MOT_HIKIYOSE = 16,
    MOT_HIKIYOSE_LOOP = 17,
    MOT_ATK_HAJIKARE = 24,
    MOT_L2_ATTACK = 35,
    MOT_FLY = 103,
    MOT_FLY_BOUND = 104
};

/* The matrix of a part, as emi_set() takes it. */
static inline f32 (*partsMat(cParts *parts))[4][4]
{
    return (f32 (*)[4][4])parts->getWMatUniq();
}

static inline void setMotionSpeed(cPl *pl, f32 speed)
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
                effect_sys.emi_set(EFF_FEVER, NULL, NULL, partsMat(getPartsPtr(PARTS_ROOT)), this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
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
    case CPL_ATK_TYPE_1:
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
        setMotionSpeed(this, runSpeedRate);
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
                m->setMotion(motionPtr, MOT_GUARD, NULL, 0, sequencePtr, MOT_GUARD, 0.0f, 10.0f,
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
            motion.setMotion(motionPtr, MOT_GUARD, NULL, 0, sequencePtr, MOT_GUARD, 0.0f, 10.0f,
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
                motion.setMotion(motionPtr, MOT_GUARD, NULL, 0, sequencePtr, MOT_GUARD, 0.0f, 10.0f,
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
        motion.setMotion(motionPtr, MOT_GUARDING, NULL, 0, sequencePtr, MOT_GUARDING, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_GUARD, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0,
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
        motion.setMotion(motionPtr, MOT_GUARD_HAJIKI, NULL, 0, sequencePtr, MOT_GUARD_HAJIKI, 0.0f, 10.0f,
                         _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_GUARD_HAJIKI, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0,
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
        motion.setMotion(motionPtr, MOT_L2_ATTACK, NULL, 0, sequencePtr, MOT_L2_ATTACK, 0.0f, 30.0f,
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
        motion.setMotion(motionPtr, MOT_ATK_HAJIKARE, NULL, 0, sequencePtr, MOT_ATK_HAJIKARE, 0.0f, 75.0f,
                         _Motion::FLAG_LOOP | _Motion::FLAG_ROOT_MOVE);
        resetWepMove();
        resetAttackStep();
        plPadInputClear();
        effect_sys.emi_set(EFF_ATK_HAJIKARE, NULL, NULL, partsMat(getPartsPtr(PARTS_BODY)), this, 0,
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
    int no = MOT_DM_14;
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
                    no = MOT_DM_12;
                    seNo = (GameRnd() & 3) + 0x34;
                } else {
                    no = MOT_DM_12;
                    seNo = (GameRnd() & 1) + 0x38;
                }
                plSeReq3D(PL_SE_BANK_PL, seNo, pos);
                break;
            case 2:
                if (GameRnd() & 1) {
                    no = MOT_DM_13;
                    seNo = (GameRnd() & 3) + 0x34;
                } else {
                    no = MOT_DM_13;
                    seNo = (GameRnd() & 1) + 0x38;
                }
                plSeReq3D(PL_SE_BANK_PL, seNo, pos);
                break;
            }
        } else {
            no = GameRnd() % 1 + MOT_DM_BACK;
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
        if (motion.motion[MOTION_HALF_0].motionNo == MOT_DM_BACK)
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
        motion.setMotion(motionPtr, MOT_HIKIYOSE, NULL, 0, sequencePtr, MOT_HIKIYOSE, 0.0f, 0.0f,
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
        motion.setMotion(motionPtr, MOT_HIKIYOSE_LOOP, NULL, 0, sequencePtr, MOT_HIKIYOSE_LOOP, 0.0f, 0.0f,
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
        motion.setMotion(motionPtr, MOT_FLY, NULL, 0, sequencePtr, MOT_FLY, 0.0f, 0.0f, 0);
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
        motion.setMotion(motionPtr, MOT_FLY_BOUND, NULL, 0, sequencePtr, MOT_FLY_BOUND, 0.0f, 0.0f,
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

INCLUDE_ASM(r1_huttobiDamage__3cPl);

INCLUDE_ASM(r1_DownDamage__3cPl);

INCLUDE_ASM(r1_UtuDownDamage__3cPl);

INCLUDE_ASM(r1_AoDownDamage__3cPl);

INCLUDE_ASM(r1_utu_okiDamage__3cPl);

INCLUDE_ASM(r1_bound_Damage__3cPl);

INCLUDE_ASM(r1_ao_okiDamage__3cPl);

INCLUDE_ASM(r1_piyo_Damage__3cPl);

INCLUDE_ASM(plPiyoGachaCk__3cPl);

INCLUDE_ASM(r1_uki_ao_start_Damage__3cPl);

INCLUDE_ASM(r1_uki_ao_loop_Damage__3cPl);

INCLUDE_ASM(r1_uki_ao_kaiten_Damage__3cPl);

INCLUDE_ASM(r1_kabe_dwon_Damage__3cPl);

INCLUDE_ASM(r1_Die__3cPl);

INCLUDE_ASM(r1_fly_Die__3cPl);

INCLUDE_ASM(r1_sibireDamage__3cPl);

INCLUDE_ASM(r1_jumpReady__3cPl);

INCLUDE_ASM(r1_jumpU__3cPl);

INCLUDE_ASM(Pl_Keyck_jumpU__3cPl);

INCLUDE_ASM(r1_jumpD__3cPl);

INCLUDE_ASM(Pl_Keyck_jumpD__3cPl);

INCLUDE_ASM(r1_jumpLand__3cPl);

INCLUDE_ASM(getPl_Keyck_kaihi__3cPl);

INCLUDE_ASM(pl_kaihi_move__3cPl);

INCLUDE_ASM(r1_kaihi__3cPl);

INCLUDE_ASM(r1_down_kaihi__3cPl);

INCLUDE_ASM(Pl_Keyck_down_kaihi__3cPl);

INCLUDE_ASM(r1_Tame__3cPl);

INCLUDE_ASM(r1_hAttackJump__3cPl);

INCLUDE_ASM(r1_hAttackJump_sub__3cPl);

INCLUDE_ASM(r1_Kakku__3cPl);

INCLUDE_ASM(r1_KakkuLand__3cPl);

INCLUDE_ASM(r1_lAttack__3cPl);

INCLUDE_ASM(r1_lAttackBack__3cPl);

INCLUDE_ASM(r1_l2Attack__3cPl);

INCLUDE_ASM(r1_l2AttackBack__3cPl);

INCLUDE_ASM(r1_lAttackJump__3cPl);

INCLUDE_ASM(r1_lAttackKakku__3cPl);

INCLUDE_ASM(r1_hAttackKakku__3cPl);

INCLUDE_ASM(r1_Attack_ryuha_jyunbi__3cPl);

INCLUDE_ASM(r1_Attack_ryuha0__3cPl);

INCLUDE_ASM(r1_Attack_ryuha1__3cPl);

INCLUDE_ASM(r1_Attack_ryuha2__3cPl);

INCLUDE_ASM(r1_Attack_ryuha3__3cPl);

INCLUDE_ASM(r1_Attack_ryuha4__3cPl);

INCLUDE_ASM(r1_Attack_ryuha5__3cPl);

INCLUDE_ASM(r1_Attack_ryuha6__3cPl);

INCLUDE_ASM(r1_Attack_ryuha7__3cPl);

INCLUDE_ASM(r1_Attack_ryuha8__3cPl);

INCLUDE_ASM(r1_Attack_ryuha9__3cPl);

INCLUDE_ASM(r1_spCombo__3cPl);

INCLUDE_ASM(r1_spPrepare__3cPl);

INCLUDE_ASM(r1_umaRide__3cPl);

INCLUDE_ASM(r1_umaGetdown__3cPl);

INCLUDE_ASM(r1_umaWait__3cPl);

INCLUDE_ASM(r1_umaRun__3cPl);

INCLUDE_ASM(r1_umaStop__3cPl);

INCLUDE_ASM(r1_umalAttack__3cPl);

INCLUDE_ASM(r1_umahAttack__3cPl);

INCLUDE_ASM(r1_umaDamage__3cPl);

INCLUDE_ASM(r1_umaButtobi__3cPl);

INCLUDE_ASM(r1_umaRunStart__3cPl);

INCLUDE_ASM(set_umaNextAct__3cPl);

INCLUDE_ASM(plUmaChgAct__3cPl);

INCLUDE_ASM(plUmaCheck__3cPl);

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
