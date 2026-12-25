/* The horses. The player and other characters can get on, ride and charge with them; without a rider a horse only stands there. */
#include "cEm35.h"
#include "AtariCtrl.h"
#include "Damage.h"
#include "caplib.h"
#include "cCockpit.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cEmGroupInfo.h"
#include "cGame.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "RoomBase.h"
#include "sub.h"
#include "sub_draw.h"

enum
{
    /* The effects */
    EFF_SP_ATTACK_START = 0x22B,
    EFF_RUN_FAST = 0x22C,
    EFF_RYUHA_ATTACK_START = 0x22D,
    EFF_SP_ATTACK_END = 0x22E,
    /* The motions */
    MOT_UMA_WAIT = 0,
    MOT_UMA_NORI = 1,
    MOT_UMA_ORI = 2,
    MOT_UMA_MOVE = 3,
    MOT_UMA_STOP = 4,
    MOT_UMA_DM = 5,
    MOT_UMA_HUTTOBI = 6,   /* rears up and comes down on its feet again */
    MOT_UMA_LONG_TAIKI = 7,
    MOT_UMA_RUN_START = 8, /* its motion file does not have it */
    MOT_UMA_DIE = 9,       /* rears up and falls on its side */
    /* The sounds of cEmCtrl::seBankNo */
    SE_UMA_STOP = 0x29,
    SE_UMA_RUN = 0x2A, /* four sounds, for higher and higher speeds */
    SE_UMA_DM = 0x2E,
    SE_UMA_HUTTOBI = 0x2F,
    /* of cEmCtrl::dmSeBankNo */
    SE_UMA_RUN_WATER = 0xE0
};

/* The events in the sequence of a motion (_Motion::seqFlag) */
enum
{
    SEQ_UMA_STEP_FRONT = 0x1000000, /* a front foot touches the ground */
    SEQ_UMA_STEP_BACK = 0x2000000,  /* a back foot touches the ground */
    SEQ_UMA_STEP_BOTH = 0x4000000,  /* both touch the ground */
    SEQ_UMA_JUMP = 0x8000000, /* rears up before it falls: EFF_COM_UMA_JUMP at the front foot */
    SEQ_UMA_FALL = 0x10000000 /* hits the ground or the water */
};

/* Stops the horse if a wall is less than 30 in front of it. The player sees a sign if the way ends there. */
void cEm35::em_hit_ck()
{
    VEC start;
    VEC end;
    VEC move;
    VEC dir;
    u32 hit;
    u32 flag;
    u32 *poly;

    emBaseFlg &= ~EMBASEFLG_WALL_HIT;
    emBaseFlg |= EMBASEFLG_OLD_POS;
    if (!(emBaseFlg & EMBASEFLG_OBA_HIT) && (emBaseFlg2 & EMBASEFLG2_NO_POS_Y))
        return;
    copyVec(start, oldPos);
    f32 back = -30.0f; /* negative because move points backwards */
    sceVu0SubVector(move, oldPos, pos);
    f32 up = 3.0f;
    move[1] = 0.0f;
    capVu0NormalizeW(dir, move);
    capVu0ScaleVector(move, dir, back - capVu0Length(move));
    capVu0AddVectorXYZ(end, move, pos);
    RoomBase *room = Scenario;
    flag = 0;
    start[1] = end[1] = oldPos[1] + up;
    if (emflg & EMFLG_PL_WEP) {
        if (room)
            poly = cAD.HitCheck(hit, start, end, ATARI_WALL_PL, 0, 0x800000, &room->get_FlagObj()->num,
                                (cObj **)room->get_FlagObj()->mdl);
        else
            poly = cAD.HitCheck(hit, start, end, ATARI_WALL_PL, 0, 0, NULL, NULL);
    } else {
        poly = cAD.HitCheck(hit, start, end, ATARI_WALL, 0, 0, NULL, NULL);
    }
    if (hit) {
        emBaseFlg |= EMBASEFLG_WALL_HIT;
        wallHitTime++;
        copyVec(pos, oldPos);
        cAD.getFlag(poly, 0, flag);
    } else {
        wallHitTime = 0;
    }
    if (rider && !rider->check_EmPl()) {
        u32 no = (flag & ATARI_BATTLE_END) ? cCockpit_Stop::STOP_NO_WAY : cCockpit_Stop::STOP_NONE;
        Game.get_pRoom()->pCockpit->stopPicture.setPop(no);
    }
}

void cEm35::Initialize()
{
    scale = 1.25f;
    em_base_initialize();
    setRno0123(R0_INIT, 0, 0, 0);
    scrSetTimeMax = 1;
    oba.Oba_init_mat(this, 5.0f, 17.0f, partsMat(this), 0.0f, 0.0f, -4.0f, 0);
    oba.Oba_init_mat(this, 5.0f, 17.0f, partsMat(this), 0.0f, 0.0f, 4.0f, 0);
    oba.flag |= cOba::OBA_HEAVY;
    motion.init(this, motionPtr);
    EmCtrl.EnemyInit(this, 0);
    createYarareAtWork(0, 0, scale * 15.0f, 0.0f, 0.0f, 0.0f);
    dmSum = 0;
    dmSumTime = 0;
    field_0x23c = 0;
    targetOn = 0;
    target = NULL;
    pos[1] = GetPosY(pos, ATARI_GROUND);
    PartsWorldCalc();
    attrEff = ATK_CK_WORK::ATK_ATTR_NONE;
    scrSetTime = workId % scrSetTimeMax;
    emBaseFlg |= EMBASEFLG_OLD_POS;
    setRno01(R0_MOVE, R1_UMA_WAIT);
    atkPower = emExt->atkPower;
    atkPowerAdd = 0.0f;
    defence = emExt->defence;
    nextAlpha = alpha;
    spAttackRate = 1.0f;
    ryuhaAttackRate = 1.0f;
    PartsWorldCalc();
    ryuhaAttackOn = 0;
    umaState |= UMA_STATE_WAIT;
    spAttackOn = 0;
    moveOn = 0;
    ryuhaTimer = 0;
    dispOff = 0;
    getting = 0;
    posMoved = 0;
    copyVec(oldPos, pos);
}

void cEm35::Release()
{
    if ((emflg & EMFLG_DIE_EVENT) && groupManager == NULL)
        changeGroupManager();
    em_kage_del();
    freeYarareAtWork();
    oba.Oba_free();
    state &= ~OBJ_ACTIVE;
    state &= ~OBJ_SHOW;
    state &= ~OBJ_SIGNAL;
    emBaseFlg |= EMBASEFLG_RELEASED;
    if (tobiNo != -1) {
        TobiCtrl.Tobi_Cancel(tobiNo);
        tobiNo = -1;
    }
}

void cEm35::r0_init()
{
    setRno01(R0_MOVE, R1_UMA_WAIT);
    emflg |= EMFLG_NO_GAUGE;
}

/* As for any model, but the rider keeps his own size. */
void cEm35::PartsWorldCalcCore()
{
    cParts *parts = child;

    f32 (*world)[4] = getWMat2();
    sceVu0UnitMatrix(world);
    sceVu0RotMatrixX(world, world, ang[0]);
    sceVu0RotMatrixY(world, world, ang[1]);
    sceVu0RotMatrixZ(world, world, ang[2]);
    capVu0AddVectorXYZ(world[3], world[3], pos);
    MTX scaleMat;
    sceVu0UnitMatrix(scaleMat);
    scaleMat[0][0] = cObj::scale[0];
    scaleMat[1][1] = cObj::scale[1];
    scaleMat[2][2] = cObj::scale[2];
    capVu0MulMatrix2(world, world, scaleMat);
    if (parentFlag & PARENT_ATTACHED) {
        cParts *joint = parentObj->getPartsPtr(parentPartsNo);
        capVu0MulMatrix2(world, joint->getWMat2(), world);
    }
    for (int i = 0; i < numParts; i++) {
        f32 (*mat)[4];
        cParts *parent = parts->parent;
        if (parent) {
            capVu0MulMatrix2(parts->getGMat2(), parent->getGMat2(), parts->getLMat2());
            mat = parts->getGMat2();
        } else {
            mat = parts->getGMat2();
            copyMtx(parts->getWMat2(), world);
        }
        capVu0MulMatrix2(parts->getWMat2(), world, mat);
        capVu0MulMatrix2(parts->skinMat, mat, parts->bindMat);
        parts = parts->child;
    }
    cParts *seat = getPartsPtr(UMA_PARTS_SEAT);
    sceVu0UnitMatrix(scaleMat);
    scaleMat[0][0] = 0.8f;
    scaleMat[1][1] = 0.8f;
    scaleMat[2][2] = 0.8f;
    capVu0MulMatrix2(seat->getWMat2(), seat->getWMat2(), scaleMat);
}

/* Separates the horse from its rider at once. */
void cEm35::setUmaKirihanasi()
{
    if (!(rider->plStatusOld & PL_STATUS_SP_COMBO))
        effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_0, NULL, rider, 0);
    rider->detachParent();
    rider->pos[0] = getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][0];
    rider->pos[1] = getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][1];
    rider->pos[2] = getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][2];
    copyVec(rider->oldPos, rider->pos);
    rider->ang[0] = ang[0];
    rider->ang[1] = ang[1];
    rider->ang[2] = ang[2];
    rider->oba.flag &= ~cOba::OBA_OFF;
    rider->PartsInit();
    rider->uma = NULL;
    rider = NULL;
    getting = 0;
    umaState = 0;
    riding = 0;
    for (int i = 0; i < get_Group()->infoNum; i++) {
        if (get_Group()->info[i].emId == uniqueId)
            get_Group()->info[i].flag |= cEmGroupInfo::EM_INFO_ACTIVE;
    }
    pEmGroupInfo->AddEmGroupInfo_act(group);
    pEmGroupInfo->emNum += group->infoNum;
    ShowSignal();
    emflg |= EMFLG_NO_HIT;
}

/* The rider starts to get on. */
void cEm35::setUmaNori(cPl *pl)
{
    rider = pl;
    umaState = 0;
    riding = 0;
    getting = 1;
    setRno01(R0_MOVE, R1_UMA_NORI);
    pEmGroupInfo->gameWaitDel(group, 1);
    setBlockNo((int)(pos[2] / BLOCK_SIZE) * BLOCK_LINE_NUM + (int)(pos[0] / BLOCK_SIZE));
    EmCtrl.emArrayMovePushBack(this);
}

/* The rider sits on the horse at once. */
void cEm35::setUmaNoriquick(cPl *pl)
{
    PartsInit();
    rider = pl;
    getting = 1;
    pl->attachParent(this, UMA_PARTS_SEAT);
    pl->pos[0] = 0.0f;
    pl->pos[1] = 1.5f;
    pl->pos[2] = 1.0f;
    pl->ang[0] = 0.0f;
    pl->ang[1] = 0.0f;
    pl->ang[2] = 0.0f;
    pl->PartsInit();
    rider->umaAtoProc();
    umaState = 0;
    riding = 1;
    pEmGroupInfo->gameWaitDel(group, 1);
    setBlockNo((int)(pos[2] / BLOCK_SIZE) * BLOCK_LINE_NUM + (int)(pos[0] / BLOCK_SIZE));
    EmCtrl.emArrayMovePushBack(this);
}

/* The rider wants the horse to run; must be called every frame. */
void cEm35::setUmaMove()
{
    if (!(umaState & UMA_STATE_NORI))
        moveOn = 1;
}

/* The rider is off the horse at once and stands at its position. */
void cEm35::setUmaOriquick()
{
    if (rider) {
        if (!(rider->plStatusOld & PL_STATUS_SP_COMBO))
            effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_0, NULL, rider, 0);
        f32 y = getPosY(ATARI_GROUND);
        if (y != POS_Y_NONE)
            pos[1] = y;
        PartsWorldCalc();
        rider->detachParent();
        rider->pos[0] = getWMat2()[3][0];
        rider->pos[1] = getWMat2()[3][1];
        rider->pos[2] = getWMat2()[3][2];
        copyVec(rider->oldPos, rider->pos);
        rider->ang[0] = ang[0];
        rider->ang[1] = ang[1];
        rider->ang[2] = ang[2];
        rider->oba.flag &= ~cOba::OBA_OFF;
        rider = NULL;
        getting = 0;
        emflg |= EMFLG_NO_HIT;
        umaState = 0;
        setRno01(R0_MOVE, R1_UMA_WAIT);
        for (int i = 0; i < get_Group()->infoNum; i++) {
            if (get_Group()->info[i].emId == uniqueId)
                get_Group()->info[i].flag |= cEmGroupInfo::EM_INFO_ACTIVE;
        }
        pEmGroupInfo->AddEmGroupInfo_act(group);
        pEmGroupInfo->emNum += group->infoNum;
        ShowSignal();
    }
}

/* The rider starts to get off. */
void cEm35::setUmaOri()
{
    umaState |= UMA_STATE_ORI;
    setRno0123(R0_MOVE, R1_UMA_ORI, 0, 0);
}

int cEm35::ckUmaOri()
{
    return rider == NULL;
}

void cEm35::setUmaSpAttack()
{
    spAttackOn = 1;
    runSpeed = 1.4f;
}

/* Starts a run with an attack. If it is called again during the run, the time since the last call decides about the
   speed: 50 to 70 frames are the best. */
void cEm35::setUmaRyuhaAttackStart()
{
    if (!(umaState & UMA_STATE_RYUHA_ATTACK)) {
        runSpeed = 1.4f;
        ryuhaTimer = 120;
        if (!(umaState & UMA_STATE_RUN) && !(umaState & UMA_STATE_RUN_START))
            setRno0123(R0_MOVE, R1_UMA_MOVE, 0, 0);
    } else {
        if (ryuhaTimer > 70)
            runSpeed = 1.2f;
        else if (ryuhaTimer > 50 && ryuhaTimer <= 70)
            runSpeed = 1.7f;
        else
            runSpeed = 1.4f;
        if (!(umaState & UMA_STATE_RUN) && !(umaState & UMA_STATE_RUN_START))
            setRno01(R0_MOVE, R1_UMA_MOVE);
        ryuhaTimer = 120;
    }
}

void cEm35::setUmaRyuhaAttack()
{
    ryuhaAttackOn = 1;
}

u32 *cEm35::getUmaState()
{
    return &umaState;
}

f32 cEm35::ang_mult_late(f32 to, f32 from, f32 rate)
{
    from = Adjust_theta(from);
    to = Adjust_theta(to);
    f32 turn = Adjust_theta(to - from);
    return Adjust_theta(from + turn * rate);
}

/* Once per frame: takes over what the rider has asked for in this frame (moveOn, spAttackOn, ryuhaAttackOn), sets its
   side after him and runs the state. Without a rider it cannot be hit. */
void cEm35::Main()
{
    if (emflg & EMFLG_EVENT_WAIT)
        setRno01(R0_MOVE, R1_UMA_WAIT);
    if (rider) {
        if (!(rider->state & OBJ_SHOW)) {
            state &= ~OBJ_SHOW;
            return;
        }
        state &= ~OBJ_SHOW;
    }
    Dm_ck();
    oldAngY = ang[1];
    if (ryuhaAttackOn) {
        if (!(umaState & UMA_STATE_RYUHA_ATTACK)) {
            effect_sys.emi_set(EFF_RYUHA_ATTACK_START, NULL, NULL, partsMat(getPartsPtr(UMA_PARTS_CHEST)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            if (rider && !rider->check_EmPl())
                effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, NULL, rider, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
    } else if (umaState & UMA_STATE_RYUHA_ATTACK) {
        if (rider && !rider->check_EmPl() && !(rider->plStatusOld & PL_STATUS_SP_COMBO))
            effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_0, NULL, rider, 0);
    }
    if (spAttackOn) {
        if (!(umaState & UMA_STATE_SP_ATTACK)) {
            effect_sys.emi_set(EFF_SP_ATTACK_START, NULL, NULL, partsMat(getPartsPtr(UMA_PARTS_CHEST)), this, 0,
                               cEFF_SYSTEM::EFF_KIND_0, 0, 0);
            if (rider && !rider->check_EmPl())
                effect_sys.emi_set(EFF_COM_SP_COMBO_LOOP, NULL, NULL, NULL, rider, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
    } else if (umaState & UMA_STATE_SP_ATTACK) {
        effect_sys.emi_set(EFF_SP_ATTACK_END, NULL, NULL, partsMat(getPartsPtr(UMA_PARTS_CHEST)), rider, 0,
                           cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        if (rider && !rider->check_EmPl() && !(rider->plStatusOld & PL_STATUS_SP_COMBO))
            effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_0, NULL, rider, 0);
    }
    group->info[0].flag |= cEmGroupInfo::EM_INFO_ACTIVE;
    umaState = 0;
    if (spAttackOn)
        umaState = UMA_STATE_SP_ATTACK;
    spAttackOn = 0;
    if (ryuhaAttackOn)
        umaState |= UMA_STATE_RYUHA_ATTACK;
    ryuhaAttackOn = 0;
    if (ryuhaTimer > 0)
        ryuhaTimer--;
    emflg |= EMFLG_ALWAYS_MOVE;
    if (rider && riding == 1) {
        scrSetTime = 0;
        emflg &= ~EMFLG_NO_HIT;
        if (rider->emflg & EMFLG_FRIEND) {
            emflg &= ~EMFLG_ENEMY;
            emflg |= EMFLG_FRIEND;
        } else {
            emflg &= ~EMFLG_FRIEND;
            emflg |= EMFLG_ENEMY;
        }
        if (rider != PlCtrl.pPl)
            emflg &= ~EMFLG_PL_WEP;
        else
            emflg |= EMFLG_PL_WEP;
        if (moveOn) {
            switch (rno1) {
            case R1_UMA_WAIT:
                setRno01(R0_MOVE, R1_UMA_MOVE);
                break;
            case R1_UMA_NORI:
            case R1_UMA_ORI:
                break;
            case R1_UMA_MOVE:
                umaState |= UMA_STATE_KEEP_RUN;
                break;
            case R1_UMA_STOP:
            case R1_UMA_DM:
            case R1_UMA_HUTTOBI:
            case R1_UMA_LONG_TAIKI:
            case R1_UMA_RUN_START:
                break;
            }
        } else {
            switch (rno1) {
            case R1_UMA_WAIT:
            case R1_UMA_NORI:
            case R1_UMA_ORI:
                break;
            case R1_UMA_MOVE:
                if (!(umaState & UMA_STATE_RYUHA_ATTACK))
                    setRno01(R0_MOVE, R1_UMA_STOP);
                else
                    umaState |= UMA_STATE_KEEP_RUN;
                break;
            case R1_UMA_STOP:
            case R1_UMA_DM:
            case R1_UMA_HUTTOBI:
            case R1_UMA_LONG_TAIKI:
            case R1_UMA_RUN_START:
                break;
            }
        }
        moveOn = 0;
        spAttackRate = 1.0f;
        ryuhaAttackRate = 1.0f;
        if (umaState & UMA_STATE_SP_ATTACK)
            spAttackRate = 1.5f;
        if (umaState & UMA_STATE_RYUHA_ATTACK) {
            spAttackRate = 1.0f;
            ryuhaAttackRate = 1.5f;
        }
        rider->kageY = pos[1];
    } else {
        emflg |= EMFLG_NO_HIT;
    }
    emBaseFlg2 = 0;
    switch (rno0) {
    case R0_INIT:
        r0_init();
        return;
    case R0_MOVE:
        r0_move();
        break;
    }
    PartsWorldCalc();
    em_oba_hit_ck();
    em_hit_ck();
    em_pos_setY();
    if (posMoved == 1) {
        PartsWorldCalc();
        posMoved = 0;
    }
    em_base_seq_move(0);
    if (rider)
        rider->oba.flag |= cOba::OBA_OFF;
    nextAlpha = alpha;
    if (emflg & EMFLG_DIE) {
        if (emBaseFlg & EMBASEFLG_DIE_SOON)
            nextAlpha = 0;
        else
            nextAlpha -= DIE_ALPHA_STEP;
        if (nextAlpha < DIE_ALPHA_STEP)
            Release();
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

void cEm35::r0_move()
{
    oba.flag |= cOba::OBA_HEAVY;
    oba.flag &= ~cOba::OBA_ALONE;
    switch (rno1) {
    case R1_UMA_WAIT:
        em35_r1_move_wait();
        break;
    case R1_UMA_NORI:
        em35_r1_move_nori();
        break;
    case R1_UMA_ORI:
        em35_r1_move_ori();
        break;
    case R1_UMA_MOVE:
        em35_r1_move_move();
        break;
    case R1_UMA_STOP:
        em35_r1_move_stop();
        break;
    case R1_UMA_DM:
        em35_r1_move_dm();
        break;
    case R1_UMA_HUTTOBI:
        em35_r1_move_huttobi();
        break;
    case R1_UMA_LONG_TAIKI:
        em35_r1_move_long_taiki();
        break;
    case R1_UMA_RUN_START:
        em35_r1_move_run_start();
        break;
    }
}

/* A hit that knocks away or launches kills the horse at once, any other one takes 1 of its health. An enemy's horse is
   hurt only by the player, another one not by its own side. Nothing hurts it during setUmaSpAttack(); during
   setUmaRyuhaAttack() every hit takes 1 and it does not flinch. */
void cEm35::Dm_ck()
{
    if (!isDamaged())
        return;
    if (rider) {
        if (rider->emflg & EMFLG_ENEMY) {
            if (!(dm.emflg & EMFLG_PL))
                return;
        } else if (rider->emflg & EMFLG_FRIEND) {
            if (dm.emflg & EMFLG_FRIEND)
                return;
        }
    }
    for (int i = 0; i < group->infoNum; i++) {
        if (group->info[i].emId == uniqueId && (group->info[i].flag & cEmGroupInfo::EM_INFO_NO_HIT))
            return;
    }
    if (dmCnt)
        return;
    setDmCnt(20);
    u32 kind = dm.atk.kind;
    if (umaState & UMA_STATE_SP_ATTACK)
        return;
    lifeDownSet(1);
    if (!(emflg & EMFLG_DIE_EVENT) && (umaState & UMA_STATE_RYUHA_ATTACK))
        return;
    if (rider) {
        rider->padVibReq(PL_VIB_0, 15, 0, 0, 0, 0, NULL);
        if (rider && (emflg & EMFLG_PL_WEP))
            setHitSe();
    }
    switch (kind) {
    case ATK_CK_WORK::ATK_KIND_HUTTOBI:
    case ATK_CK_WORK::ATK_KIND_FLY_HIGH:
    case ATK_CK_WORK::ATK_KIND_FLY:
    case ATK_CK_WORK::ATK_KIND_HUTTOBI_2:
        emflg |= EMFLG_DIE_EVENT;
        SndSE.seReq3D(voiceBank(), SE_UMA_HUTTOBI, pos, 0, 0, 0, 0);
        setRno0123(R0_MOVE, R1_UMA_HUTTOBI, 0, 0);
        break;
    default:
        if (emflg & EMFLG_DIE_EVENT) {
            SndSE.seReq3D(voiceBank(), SE_UMA_HUTTOBI, pos, 0, 0, 0, 0);
            setRno0123(R0_MOVE, R1_UMA_HUTTOBI, 0, 0);
        } else {
            SndSE.seReq3D(voiceBank(), SE_UMA_DM, pos, 0, 0, 0, 0);
            setRno0123(R0_MOVE, R1_UMA_DM, 0, 0);
        }
        break;
    }
}

void cEm35::em35_r1_move_wait()
{
    umaState |= UMA_STATE_WAIT;
    emBaseFlg2 |= EMBASEFLG2_NO_POS_Y;
    switch (rno2) {
    case 0:
        umaState |= UMA_STATE_WAIT_BEGIN;
        motion.setMotion(motionPtr, MOT_UMA_WAIT, NULL, 0, sequencePtr, MOT_UMA_WAIT, 0.0f, 60.0f, MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: { /* stands; sometimes R1_UMA_LONG_TAIKI follows */
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            if (GameRnd() % 20 == 0)
                setRno0123(R0_MOVE, R1_UMA_LONG_TAIKI, 0, 0);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

void cEm35::em35_r1_move_nori()
{
    umaState |= UMA_STATE_NORI;
    switch (rno2) {
    case 0: /* takes the rider on its back */
        rider->pos[0] = 0.0f;
        rider->pos[1] = 1.5f;
        rider->pos[2] = 1.0f;
        rider->ang[0] = 0.0f;
        rider->ang[1] = 0.0f;
        rider->ang[2] = 0.0f;
        rider->attachParent(this, UMA_PARTS_SEAT);
        rider->PartsInit();
        umaState |= UMA_STATE_NORI_BEGIN;
        motion.setMotion(motionPtr, MOT_UMA_NORI, NULL, 0, sequencePtr, MOT_UMA_NORI, 0.0f, 0.0f, MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: {
        setDmCnt(20);
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            riding = 1;
            setRno01(R0_MOVE, R1_UMA_WAIT);
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
    if (rider)
        rider->kageY = pos[1];
}

/* The rider stays on the horse up to frame 40; from then on it is a horse without a rider again. */
void cEm35::em35_r1_move_ori()
{
    switch (rno2) {
    case 0:
        umaState |= UMA_STATE_ORI_BEGIN;
        motion.setMotion(motionPtr, MOT_UMA_ORI, NULL, 0, sequencePtr, MOT_UMA_ORI, 0.0f, 0.0f, MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: {
        setDmCnt(20);
        if (get_motStopTimer())
            break;
        if (motion.moveMotion()) {
            setRno01(R0_MOVE, R1_UMA_WAIT);
            setDmCnt(20);
        }
        PartsWorldCalc();
        {
            /* The rider must not get off behind a wall. */
            VEC to;
            VEC from;
            VEC dir;
            VEC koten;
            u32 hit;
            to[0] = getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][0];
            to[1] = getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][1];
            to[2] = getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][2];
            copyVec(from, pos);
            sceVu0SubVector(dir, to, from);
            dir[1] = 0.0f;
            capVu0NormalizeW(dir, dir);
            if (rider)
                capVu0ScaleVector(dir, dir, rider->kabe_r);
            else
                capVu0ScaleVector(dir, dir, 15.0f);
            capVu0AddVectorXYZ(to, to, dir);
            from[1] += 0.01f;
            u32 *poly = cAD.HitCheck(hit, from, to, ATARI_WALL_PL, 0, 0, NULL, NULL);
            if (hit) {
                cAD.getKoten(poly, 0, koten);
                capVu0SubVectorXYZ(to, koten, to);
                capVu0AddVectorXYZ(pos, to, pos);
                PartsWorldCalc();
                posMoved = 1;
                emBaseFlg |= EMBASEFLG_WALL_HIT | EMBASEFLG_OLD_POS;
            }
        }
        if (motion.motion[MOTION_HALF_0].frame >= 40.0f) {
            if (motion.motion[MOTION_HALF_0].frame == 40.0f) {
                if (!(rider->plStatusOld & PL_STATUS_SP_COMBO))
                    effect_sys.eff_del(EFF_COM_SP_COMBO_LOOP, cEFF_SYSTEM::EFF_KIND_0, NULL, rider, 0);
                rider->detachParent();
                rider->pos[0] = getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][0];
                rider->pos[1] = getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][1];
                rider->pos[2] = getPartsPtr(UMA_PARTS_SEAT)->getWMat2()[3][2];
                copyVec(rider->oldPos, rider->pos);
                rider->ang[0] = ang[0];
                rider->ang[1] = ang[1];
                rider->ang[2] = ang[2];
                rider->oba.flag &= ~cOba::OBA_OFF;
                rider->PartsInit();
                rider = NULL;
                getting = 0;
                umaState = 0;
                group->info[0].flag |= cEmGroupInfo::EM_INFO_ACTIVE;
                for (int i = 0; i < get_Group()->infoNum; i++) {
                    if (get_Group()->info[i].emId == uniqueId)
                        get_Group()->info[i].flag |= cEmGroupInfo::EM_INFO_ACTIVE;
                }
                pEmGroupInfo->AddEmGroupInfo_act(group);
                pEmGroupInfo->emNum += group->infoNum;
                ShowSignal();
                em_Hide_Off();
            }
        } else {
            umaState |= UMA_STATE_ORI;
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* Runs; during its attacks it hits the characters in front of it. It never hits the player and does not harm its own side. */
void cEm35::em35_r1_move_move()
{
    f32 speed = 0.0f;

    umaState |= UMA_STATE_RUN;
    switch (rno2) {
    case 0:
        umaState |= UMA_STATE_RUN_BEGIN;
        motion.setMotion(motionPtr, MOT_UMA_MOVE, NULL, 0, sequencePtr, MOT_UMA_MOVE, 0.0f, 0.0f, MOT_FLG_DEFAULT);
        timer = 0;
        rno2++;
        /* fall through */
    case 1: {
        runSpeed *= 0.995f;
        runSpeed = runSpeed < 1.0f ? 1.0f : runSpeed > 10.0f ? 10.0f : runSpeed;
        if (rider == PlCtrl.pPl) {
            if (PlCtrl.ckPlEquipBit(PL_EQUIP_UMA_SPEED) == 1)
                speed = 0.21f;
        } else {
            oba.flag |= cOba::OBA_ALONE;
        }
        speed += runSpeed;
        if (speed > 1.5f)
            speed = 1.5f;
        if ((umaState & UMA_STATE_RYUHA_ATTACK) && runSpeed > 1.1f) {
            if (Game.get_pRoom()->gameFrameCnt % 2u == 0)
                effect_sys.emi_set(EFF_RUN_FAST, NULL, NULL, partsMat(this), NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        if (umaState & UMA_STATE_SP_ATTACK) {
            if (Game.get_pRoom()->gameFrameCnt % 2u == 0)
                effect_sys.emi_set(EFF_RUN_FAST, NULL, NULL, partsMat(this), NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, 0);
        }
        if (get_motStopTimer())
            break;
        timer++;
        if (timer == 9) {
            if (floorFlag & FLOOR_WATER)
                SndSE.seReq3D(EmCtrl.dmSeBankNo, SE_UMA_RUN_WATER, pos, 0, 0, 0, 0);
            else if (runSpeed < 1.2f)
                SndSE.seReq3D(voiceBank(), SE_UMA_RUN, pos, 0, 0, 0, 0);
            else if (runSpeed < 1.4f)
                SndSE.seReq3D(voiceBank(), SE_UMA_RUN + 1, pos, 0, 0, 0, 0);
            else if (runSpeed < 1.6f)
                SndSE.seReq3D(voiceBank(), SE_UMA_RUN + 2, pos, 0, 0, 0, 0);
            else if (runSpeed < 1.8f)
                SndSE.seReq3D(voiceBank(), SE_UMA_RUN + 3, pos, 0, 0, 0, 0);
        }
        if (motion.moveMotion())
            timer = 0;
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        sceVu0ScaleVectorXYZ(move, move, speed);
        motion.addNullMove(move, turn);
        break;
    }
    }
    if (umaState & (UMA_STATE_SP_ATTACK | UMA_STATE_RYUHA_ATTACK)) {
        VEC atkPos;
        ATK_CK_WORK atk;
        atk.range = 5.0f;
        atk.no = 1;
        atk.type = cPl::CPL_ATK_TYPE_UMA;
        if (emflg & EMFLG_FRIEND)
            atk.flag = ATK_CK_WORK::ATK_FLAG_SHIELD_BREAK | ATK_CK_WORK::ATK_FLAG_NO_FRIEND | ATK_CK_WORK::ATK_FLAG_PASS_PL;
        else
            atk.flag = ATK_CK_WORK::ATK_FLAG_NO_ENEMY | ATK_CK_WORK::ATK_FLAG_PASS_PL;
        if (rider != PlCtrl.pPl)
            atk.flag |= ATK_CK_WORK::ATK_FLAG_08;
        if (umaState & UMA_STATE_SP_ATTACK)
            atk.attr = rider->plAttr;
        else
            atk.attr = ATK_CK_WORK::ATK_ATTR_NONE;
        atk.se = ATK_CK_WORK::ATK_SE_UMA;
        atk.kind = ATK_CK_WORK::ATK_KIND_FLY_FAR;
        if (umaState & UMA_STATE_SP_ATTACK)
            atk.power = 2600.0f;
        else
            atk.power = 1600.0f;
        atk.basaraUpTime = 0;
        copyVec(atkPos, getPartsPtr(UMA_PARTS_NECK)->getWMat2()[3]);
        Attack_ck(*this, atkPos, atkPos, atk);
        atkPos[1] -= 10.0f;
        Attack_ck(*this, atkPos, atkPos, atk);
    }
}

void cEm35::em35_r1_move_stop()
{
    umaState |= UMA_STATE_STOP;
    switch (rno2) {
    case 0:
        umaState |= UMA_STATE_STOP_BEGIN;
        motion.setMotion(motionPtr, MOT_UMA_STOP, NULL, 0, sequencePtr, MOT_UMA_STOP, 0.0f, 0.0f, MOT_FLG_DEFAULT);
        SndSE.seReq3D(voiceBank(), SE_UMA_STOP, pos, 0, 0, 0, 0);
        rno2++;
        /* fall through */
    case 1: {
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno0123(R0_MOVE, R1_UMA_WAIT, 0, 0);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

void cEm35::em35_r1_move_dm()
{
    umaState |= UMA_STATE_DM;
    switch (rno2) {
    case 0:
        umaState |= UMA_STATE_DM_BEGIN;
        motion.setMotion(motionPtr, MOT_UMA_DM, NULL, 0, sequencePtr, MOT_UMA_DM, 0.0f, 0.0f, MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: {
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno0123(R0_MOVE, R1_UMA_WAIT, 0, 0);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

void cEm35::em35_r1_move_huttobi()
{
    umaState |= UMA_STATE_HUTTOBI;
    switch (rno2) {
    case 0: /* rears up; if it dies it also falls over */
        umaState |= UMA_STATE_HUTTOBI_BEGIN;
        if (emflg & EMFLG_DIE_EVENT)
            motion.setMotion(motionPtr, MOT_UMA_DIE, NULL, 0, sequencePtr, MOT_UMA_DIE, 0.0f, 0.0f,
                             _Motion::FLAG_ROOT_MOVE);
        else
            motion.setMotion(motionPtr, MOT_UMA_HUTTOBI, NULL, 0, sequencePtr, MOT_UMA_HUTTOBI, 0.0f, 0.0f,
                             _Motion::FLAG_ROOT_MOVE);
        rno2++;
        /* fall through */
    case 1: { /* at the end of the motion it waits again, or is taken away */
        if (get_motStopTimer())
            break;
        setDmCnt(1);
        if (motion.moveMotion()) {
            if (!(emflg & EMFLG_DIE_EVENT)) {
                setRno0123(R0_MOVE, R1_UMA_WAIT, 0, 0);
            } else {
                emflg |= EMFLG_DIE;
                rno2++;
            }
        }
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    case 2: /* dead: only the motion continues */
        if (get_motStopTimer())
            break;
        motion.moveMotion();
        break;
    }
}

void cEm35::em35_r1_move_long_taiki()
{
    umaState |= UMA_STATE_WAIT;
    switch (rno2) {
    case 0:
        umaState |= UMA_STATE_WAIT_BEGIN;
        motion.setMotion(motionPtr, MOT_UMA_LONG_TAIKI, NULL, 0, sequencePtr, MOT_UMA_LONG_TAIKI, 0.0f, 60.0f,
                         MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: {
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno0123(R0_MOVE, R1_UMA_WAIT, 0, 0);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* Nothing starts this state: setUmaMove() makes the horse run at once. */
void cEm35::em35_r1_move_run_start()
{
    umaState |= UMA_STATE_RUN_START;
    switch (rno2) {
    case 0:
        umaState |= UMA_STATE_RUN_START_BEGIN;
        motion.setMotion(motionPtr, MOT_UMA_RUN_START, NULL, 0, sequencePtr, MOT_UMA_RUN_START, 0.0f, 0.0f,
                         MOT_FLG_DEFAULT);
        rno2++;
        /* fall through */
    case 1: {
        if (get_motStopTimer())
            break;
        if (motion.moveMotion())
            setRno0123(R0_MOVE, R1_UMA_MOVE, 0, 0);
        VEC move;
        VEC turn;
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
    }
}

/* The effects of the hooves at a step, a jump and a landing: dust, or splashes in water. */
void cEm35::em_base_seq_move(u32 isEvent)
{
    if (get_motStopTimer())
        return;
    u32 seqFlag = motion.motion[MOTION_HALF_0].seqFlag;
    int effGroup = isEvent == 1;
    f32 (*mat)[4];
    if (seqFlag & SEQ_UMA_STEP_FRONT) {
        mat = getPartsPtr(UMA_PARTS_FOOT_FRONT)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_UMA_STEP_WATER, effPos, ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        } else {
            effect_sys.emi_set(EFF_COM_UMA_STEP, mat[3], ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        }
    }
    if (seqFlag & SEQ_UMA_STEP_BACK) {
        mat = getPartsPtr(UMA_PARTS_FOOT_BACK)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_UMA_STEP_WATER, effPos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        } else {
            effect_sys.emi_set(EFF_COM_UMA_STEP, mat[3], ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        }
    }
    if (seqFlag & SEQ_UMA_STEP_BOTH) {
        mat = getPartsPtr(UMA_PARTS_FOOT_FRONT)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_UMA_STEP_2_WATER, effPos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        } else {
            effect_sys.emi_set(EFF_COM_UMA_STEP_2, mat[3], ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        }
        mat = getPartsPtr(UMA_PARTS_FOOT_BACK)->getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_UMA_STEP_2_WATER, effPos, ang, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        } else {
            effect_sys.emi_set(EFF_COM_UMA_STEP_2, mat[3], ang, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        }
    }
    if (seqFlag & SEQ_UMA_JUMP) {
        mat = getPartsPtr(UMA_PARTS_FOOT_FRONT)->getWMat2();
        if (floorFlag & FLOOR_WATER)
            effect_sys.emi_set(EFF_COM_UMA_JUMP_WATER, mat[3], NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        else
            effect_sys.emi_set(EFF_COM_UMA_JUMP, mat[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
    }
    if (seqFlag & SEQ_UMA_FALL) {
        mat = getWMat2();
        if (floorFlag & FLOOR_WATER) {
            f32 y = Game.get_pRoom()->getWaterY() + 1.5f;
            VEC effPos;
            effPos[0] = mat[3][0];
            effPos[1] = y;
            effPos[2] = mat[3][2];
            effect_sys.emi_set(EFF_COM_UMA_FALL_WATER, effPos, NULL, NULL, NULL, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        } else {
            effect_sys.emi_set(EFF_COM_UMA_FALL, mat[3], NULL, NULL, this, 0, cEFF_SYSTEM::EFF_KIND_0, 0, effGroup);
        }
    }
}

/* Plays the sound of the received hit; the attacker knows which one. */
void cEm35::setHitSe()
{
    u32 bank;
    u32 no;
    cPl *pl = PlCtrl.pPl;
    u32 rnd = GameRnd() & 7;

    if (dm.emflg & EMFLG_PL) {
        pl = PlCtrl.pPl;
    } else if (dm.emflg & (EMFLG_EMPL | EMFLG_EMPL_WEP)) {
        pl = NULL;
        for (u32 i = 0; i < EmCtrl.actGroupNum; i++) {
            cEmGroupInfo::EM_GROUP_INFO *group = EmCtrl.actGroup[i];
            for (u32 j = 0; j < group->infoNum; j++) {
                if (group->info[j].emId == dm.uniqueId) {
                    if (group->info[j].em)
                        pl = (cPl *)group->info[j].em;
                    break;
                }
            }
        }
        if (pl == NULL)
            return;
    }
    bank = EmCtrl.dmSeBankNo;
    switch (dm.atk.se) {
    case ATK_CK_WORK::ATK_SE_SWORD:
        no = (GameRnd() & 1) + SE_HIT_SWORD;
        break;
    case ATK_CK_WORK::ATK_SE_SPEAR:
        no = (GameRnd() & 1) + SE_HIT_SPEAR;
        break;
    case ATK_CK_WORK::ATK_SE_WEP002:
        no = SE_HIT_WEP002;
        break;
    case ATK_CK_WORK::ATK_SE_WEP005:
        no = SE_HIT_WEP005;
        break;
    case ATK_CK_WORK::ATK_SE_WEP015:
        no = SE_HIT_WEP015;
        break;
    case ATK_CK_WORK::ATK_SE_WEP009:
        no = SE_HIT_WEP009;
        break;
    case ATK_CK_WORK::ATK_SE_WEP003:
        no = SE_HIT_WEP003;
        break;
    case ATK_CK_WORK::ATK_SE_ASHI:
        bank = Game.get_pRoom()->get_stageBankNo();
        no = STAGE_SE_HIT_ASHI;
        break;
    case ATK_CK_WORK::ATK_SE_KAMA:
        bank = Game.get_pRoom()->get_stageBankNo();
        no = STAGE_SE_HIT_KAMA;
        break;
    case ATK_CK_WORK::ATK_SE_WEP010:
        no = SE_HIT_WEP010;
        break;
    case ATK_CK_WORK::ATK_SE_UMA:
        no = SE_HIT_UMA;
        break;
    case ATK_CK_WORK::ATK_SE_SMALL_GEAR:
        no = STAGE_SE_HIT_SMALL_GEAR;
        bank = Game.get_pRoom()->get_stageBankNo();
        break;
    case ATK_CK_WORK::ATK_SE_GEAR:
        no = Game.get_pRoom()->scrNo == STAGE_TAKAMATSU ? STAGE_SE_HIT_GEAR_TAKAMATSU : STAGE_SE_HIT_GEAR;
        bank = Game.get_pRoom()->get_stageBankNo();
        break;
    case ATK_CK_WORK::ATK_SE_PL_L:
    case ATK_CK_WORK::ATK_SE_PL_JUMP_H:
    case ATK_CK_WORK::ATK_SE_PL_JUMP_L:
        pl->getlAttackHitCode(dm.atk.no, rnd, dm.atk.hitSe, &bank, &no);
        break;
    case ATK_CK_WORK::ATK_SE_PL_SP:
        pl->getSpHitCode(dm.atk.no, &bank, &no);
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
        pl->getRyuhaHitCode(dm.atk.se - ATK_CK_WORK::ATK_SE_PL_RYUHA0, dm.atk.no, &bank, &no);
        break;
    default: /* ATK_SE_PL_L2 is missing here; cPl::setHitSe() has it */
        return;
    }
    SndSE.seReq3D(bank, no, pos, 0, 0, 0, 0);
}
