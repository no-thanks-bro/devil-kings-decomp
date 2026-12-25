/* The projectiles: gives each one a slot, readies it, shoots it and removes it. */
#include "cObj.h"
#include "cTobiCtrl.h"
#include "caplib.h"
#include "cEffSys.h"
#include "cEmBase.h"
#include "cEmCtrl.h"
#include "cGame.h"
#include "cTobiBase.h"
#include "global.h"

enum
{
    EMFLG_TEKI = EMFLG_ENEMY | EMFLG_10 | EMFLG_EMPL | EMFLG_EMPL_WEP /* the enemies, and the characters controlled by the AI on both sides */
};

cTobiCtrl TobiCtrl;

void cTobiCtrl::Initialize()
{
    for (u32 i = 0; i < TOBI_MAX; i++)
        work[i].state = STATE_FREE;
}

void cTobiCtrl::Main()
{
}

void cTobiCtrl::Release()
{
    for (u32 i = 0; i < TOBI_MAX; i++) {
        if (work[i].tobi) {
            EmCtrl.EmWepWorkDel(work[i].tobi);
            work[i].tobi = NULL;
        }
    }
}

void cTobiCtrl::tbMove()
{
    for (int i = 0; i < TOBI_MAX; i++) {
        if (work[i].state && work[i].isMove) {
            u32 flg = work[i].tobi->emflg;

            if (Flg_ck(Sys.stopFlag, STOP_ENEMY) && (flg & EMFLG_TEKI))
                work[i].tobi->PauseProcessing();
            else if (Flg_ck(Sys.stopFlag, STOP_PLAYER) && (flg & EMFLG_PL))
                work[i].tobi->PauseProcessing();
            else if (Flg_ck(Sys.stopFlag, STOP_SUB_CHAR) && (flg & EMFLG_FRIEND))
                work[i].tobi->PauseProcessing();
            /* & fits every shot; GUESS: == was meant */
            else if ((work[i].tobi->getId() & EM_ID_TAMA_PL08_SNOWBALL) && Flg_ck(Sys.stopFlag, STOP_ENEMY))
                work[i].tobi->PauseProcessing();
            else if (work[i].tobi->isSuspend() != 1 && work[i].tobi->Move() == 1)
                Tobi_Cancel(i);
        }
    }
}

int cTobiCtrl::Tobi_CheckWork(cEnemy *em)
{
    int top = 0;
    int end = 0;

    if (em->emflg & EMFLG_PL) {
        top = TOBI_PL_TOP;
        end = TOBI_ENEMY_TOP;
    } else if (em->emflg & EMFLG_TEKI) {
        top = TOBI_ENEMY_TOP;
        end = TOBI_FRIEND_TOP;
    } else if (em->emflg & EMFLG_FRIEND) {
        top = TOBI_FRIEND_TOP;
        end = TOBI_MAX;
    } else {
        return 1;
    }
    for (int i = top; i < end; i++) {
        if (work[i].state == STATE_FREE)
            return 0;
    }
    return 1;
}

void cTobiCtrl::Tobi_Cancel(int no)
{
    switch (work[no].tobi->getId()) {
    case EM_ID_TAMA_TEPPOU:
        effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, partsMat(work[no].tobi->getPartsPtr(PARTS_ROOT)), work[no].tobi, 0);
        break;
    case EM_ID_TAMA_PL07_BIGARROW:
        effect_sys.eff_del(cTobiBase::EFF_BIGARROW_TAME, cEFF_SYSTEM::EFF_KIND_0, partsMat(work[no].tobi->getPartsPtr(PARTS_ROOT)), work[no].tobi, 0);
        break;
    case EM_ID_TAMA_YUMI_FIRE:
        /* here the burning arrows are dark */
        if (Game.get_roomNo() == STAGE_HONNOUJI_B)
            effect_sys.eff_del(cTobiBase::EFF_FIRE_ARROW_DARK, cEFF_SYSTEM::EFF_KIND_0, partsMat(work[no].tobi->getPartsPtr(PARTS_ROOT)), work[no].tobi, 0);
        else
            effect_sys.eff_del(cTobiBase::EFF_FIRE_ARROW, cEFF_SYSTEM::EFF_KIND_0, partsMat(work[no].tobi->getPartsPtr(PARTS_ROOT)), work[no].tobi, 0);
        break;
    }
    work[no].tobi->TB_del_eff();
    work[no].tobi->owner = NULL;
    EmCtrl.EmWepWorkDel(work[no].tobi);
    work[no].tobi = NULL;
    work[no].state = STATE_FREE;
}

/* Creates a projectile at the joint partsNo of em, which waits until it is fired. Returns its index in work, -1 = none.
   The player, the enemies and the allies each have a range of work for themselves. */
int cTobiCtrl::Tobi_Standby(eEmId id, cEnemy *em, u8 partsNo)
{
    int i;
    int top = 0;
    int end = 0;

    if (em->emflg & EMFLG_PL) {
        top = TOBI_PL_TOP;
        end = TOBI_ENEMY_TOP;
    } else if (em->emflg & EMFLG_TEKI) {
        top = TOBI_ENEMY_TOP;
        end = TOBI_FRIEND_TOP;
    } else if (em->emflg & EMFLG_FRIEND) {
        top = TOBI_FRIEND_TOP;
        end = TOBI_MAX;
    } else {
        return -1;
    }
    for (i = top; i < end; i++) {
        if (work[i].state == STATE_FREE) {
            EmCtrl.EmWepWorkFree();
            work[i].tobi = dynamic_cast<cTobiBase *>(EmCtrl.CreateEmWepE(id));
            if (!work[i].tobi)
                return -1;
            work[i].tobi->Init(em, partsNo);
            work[i].isMove = 0;
            work[i].state = STATE_STANDBY;
            return i;
        }
    }
    if (top != TOBI_PL_TOP)
        return -1;

    /* No slot is free for the player: the shot that has flown the farthest is removed */
    f32 maxDist = -1000.0f;
    int far = -1;

    for (i = 0; i < end; i++) {
        f32 dist = capVu0LengthAB(work[i].tobi->pos, work[i].tobi->startPos);
        if (maxDist < dist) {
            maxDist = dist;
            far = i;
        }
    }
    if (far == -1)
        return -1;
    Tobi_Cancel(far);
    EmCtrl.EmWepWorkFree();
    work[far].tobi = dynamic_cast<cTobiBase *>(EmCtrl.CreateEmWepE(id));
    work[far].tobi->Init(em, partsNo);
    work[far].state = STATE_STANDBY;
    return far;
}

void cTobiCtrl::Tobi_Control(int no, MTX mat)
{
    if (!work[no].isMove) {
        work[no].isMove = 1;
        work[no].tobi->ShowSignal();
    }
}

void cTobiCtrl::Tobi_Shot(u32 no, TOBI_ATTACK_DATA &data, VEC *target)
{
    if (!work[no].isMove)
        work[no].isMove = 1;
    if (work[no].tobi->state == cTobiBase::STATE_STANDBY) {
        work[no].tobi->Shot_Init(data, target, NULL, 0);
        work[no].state = STATE_SHOT;
    }
}

void cTobiCtrl::Tobi_Shot2(u32 no, TOBI_ATTACK_DATA &data, cEnemy *em, u8 kind, VEC *target)
{
    if (!work[no].isMove) {
        work[no].isMove = 1;
        work[no].tobi->ShowSignal();
    }
    if (work[no].tobi->state == cTobiBase::STATE_STANDBY) {
        work[no].tobi->Shot_Init(data, target, em, kind);
        work[no].state = STATE_SHOT;
    }
}

void cTobiCtrl::Tobi_SetEmArray()
{
    for (int i = 0; i < TOBI_MAX; i++) {
        if (work[i].state && work[i].isMove && work[i].tobi->isShow()) {
            if (Flg_ck(Sys.stopFlag, STOP_EM_DISP)) {
                if ((work[i].tobi->emflg & EMFLG_TEKI) || (work[i].tobi->getId() & EM_ID_TAMA_PL08_SNOWBALL))
                    continue;
            } else if (Flg_ck(Sys.stopFlag, STOP_PL_DISP)) {
                if (work[i].tobi->emflg & EMFLG_PL)
                    continue;
            }
            EmCtrl.emArrayPushBack(work[i].tobi);
        }
    }
}

int cTobiCtrl::Tobi_ChangeData(u32 no, f32 syosoku, f32 gravity)
{
    if (work[no].state == STATE_FREE)
        return 1;
    if (syosoku != TOBI_NO_CHANGE)
        work[no].tobi->set_Syosoku(syosoku);
    if (gravity != TOBI_NO_CHANGE)
        work[no].tobi->set_Gravity(gravity);
    return 0;
}

int cTobiCtrl::Tobi_Standby_None(eEmId id)
{
    for (int i = TOBI_ENEMY_TOP; i < TOBI_FRIEND_TOP; i++) {
        if (work[i].state == STATE_FREE) {
            EmCtrl.EmWepWorkFree();
            work[i].tobi = dynamic_cast<cTobiBase *>(EmCtrl.CreateEmWepE(id));
            if (!work[i].tobi)
                return -1;
            work[i].tobi->Init(NULL, 0xFF);
            work[i].isMove = 0;
            work[i].state = STATE_STANDBY;
            return i;
        }
    }
    return -1;
}
