/* The base class of the weapons of the playable characters. */
#include "cObj.h"
#include "cPlWep.h"
#include "cCloth.h"
#include "cEffSys.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cMemory.h"
#include "cPl.h"
#include "libgraph.h"

#define SOURCE_FILE "D:/muhon/prog/cPlWep.cpp"

namespace
{
void *pData = NULL;
}

cPlWep::cPlWep()
{
}

cPlWep::~cPlWep()
{
}

void cPlWep::commonInitialize()
{
    if (initEnd == 1)
        return;
    rno0 = PL_RNO0_INIT;
    wepStatus = 0;
    wepFlag = 0;
    hitSe = 0;
    motion.init(this, motionPtr);
    PartsWorldCalc();
    if (getClothInfoTbl()) {
        for (int no = 0; no < getClothNum(); no++)
            PenClothSet(this, &getClothInfoTbl()[no], 10.0f);
    }
    u16 i;
    u16 j;
    for (i = 0; i < ZANZOU_EFF_MAX; i++) {
        for (j = 0; j < ZANZOU_EFF_PARTS_MAX; j++) {
            zanzouEff[i][j].partsNo = 0;
            zanzouEff[i][j].effNo = ZANZOU_EFF_NONE;
        }
    }
    for (i = 0; i < cPl::ATTACK_STEP_MAX; i++) {
        for (j = 0; j < cPl::CPL_ATK_TYPE_MAX; j++)
            wepAtkSeNo[j][i] = 0xFFFFFFFF;
    }
}

void cPlWep::Main()
{
    wepStatus = 0;
    Dm_ck();
    plWepCk();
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
    PartsWorldCalc();
    if (getClothInfoTbl()) {
        for (int i = 0; i < getClothNum(); i++) {
            if (!(wepFlag & WEP_FLAG_CLOTH_RESET))
                PenClothMove3(this, &getClothInfoTbl()[i], i);
            else
                PenClothReset(this, &getClothInfoTbl()[i]);
        }
    }
    if (wepFlag & WEP_FLAG_ATTACK)
        attack();
    wepFlag = 0;
}

void cPlWep::commonRelease()
{
    state &= ~OBJ_ACTIVE;
    freeYarareAtWork();
    effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, this, 0);
}

void cPlWep::r0_move()
{
    VEC move;
    VEC turn;

    if (wepFlag & WEP_FLAG_RESET_MOVE)
        rno1 = 0;
    switch (rno1) {
    case 0:
        motion.setMotion(motionPtr, parentPl->motion.motion[MOTION_HALF_0].motionNo, NULL, 0, sequencePtr,
                         parentPl->motion.motion[MOTION_HALF_0].motionNo, 0.0f, 0.0f,
                         parentPl->motion.motion[MOTION_HALF_0].flag);
        rno1 = 1;
        /* fall through */
    case 1:
        motion.moveMotion();
        motion.getNullMove(move, turn, false);
        motion.addNullMove(move, turn);
        break;
    }
}

void cPlWep::r0_scenario()
{
}

void cPlWep::Dm_ck()
{
    if (isDamaged()) {
        wepStatus |= WEP_STATUS_DAMAGE;
        dmInfoWork = dm;
    }
}

void cPlWep::attack()
{
    if (!(wepFlag & WEP_FLAG_ATTACK))
        return;
    for (u32 i = 0; i < attackNum; i++) {
        ATK_CK_WORK work;
        VEC oldPos;
        VEC pos;
        int type;
        int step;

        if (wepStatus & WEP_STATUS_OWN_ATTACK) {
            type = ownAttackType;
            step = ownAttackStep;
        } else {
            type = parentPl->get_nowAttackType();
            step = parentPl->get_attackStep();
        }
        parentPl->set_plAtkWork(&work, attackRange[i], (cPl::CPL_ATK_TYPE)type, step, hitSe);
        cParts *parts = getPartsPtr(attackPartsNo[i]);
        copyVec(pos, attackPos[i]);
        int plId = parentPl->get_PlId();
        if (plId == LORD_MASAMUNE || plId == LORD_SHIMADSU || attackPosScaleType != cPl::ATTACK_POS_SCALE_TYPE_L)
            attackPosScale(i, pos, work);
        sceVu0ApplyMatrix(oldPos, parts->get_oldLMat()[0], pos);
        sceVu0ApplyMatrix(pos, parts->getWMat2()[0], pos);
        if (check_EmPl())
            work.range *= 1.15f;
        if (Attack_ck(*this, pos, oldPos, work)) {
            parentPl->plStatus |= PL_STATUS_ATK_HIT;
            parentPl->setAttackHitEm(getAtkHitEmPtr(atkHitEmNum - 1));
        }
    }
}

void cPlWep::keep_AttackTbl(u32 num)
{
    if (initEnd == 1)
        return;
    cMemory::HEAP_KIND heap = parentPl->check_EmPl() ? cMemory::HEAP_EM_PLAYER : cMemory::HEAP_PLAYER;
    attackRange = (f32 *)Memory.allocHeap(sizeof(f32) * num, heap, 0, 0x80, SOURCE_FILE, 379);
    attackPartsNo = (int *)Memory.allocHeap(sizeof(int) * num, heap, 0, 0x80, SOURCE_FILE, 381);
    attackPos = (VEC *)Memory.allocHeap(sizeof(VEC) * num, heap, 0, 0x80, SOURCE_FILE, 383);
}
