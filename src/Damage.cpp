#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "Damage.h"
#include "cEnemy.h"
#include "cEnemyHuman.h"
#include "cPlCtrl.h"
#include "cYarare.h"
#include "caplib.h"
#include "libc.h"
#include "vec.h"
#include "include_asm.h"

#define PI 3.1415927f

cDamage DmCtrl;

void cDamage::init_atk(cEnemy *em, f32 *start, f32 *end, ATK_CK_WORK *atk, cEnemy *parent)
{
    this->em = em;
    copyVec(this->start, start);
    pStart = this->start;
    if (end) {
        copyVec(this->end, end);
        pEnd = this->end;
    } else {
        pEnd = NULL;
    }
    this->atk = atk;
    this->parent = parent;
}

void cDamage::hit_param_set(cEnemy *em, cYarare *yarare)
{
    VEC effDir;

    em->dm.isHit = 1;
    em->dm.partsNo = yarare->partsNo;
    em->dm.atk = *atk;
    if (this->em) {
        cObj *top = cObj::get_pParentObj(this->em);
        if (top) {
            cObj *last;
            do {
                last = top;
                top = cObj::get_pParentObj(top);
            } while (top);
            top = last;
        } else {
            top = this->em;
        }
        copyVec(em->dm.pos, top->pos);
        em->dm.ang = top->ang[1];
        em->dm.emflg = this->em->emflg;
        em->dm.uniqueId = top->uniqueId;
    } else {
        VEC dir;
        copyVec(em->dm.pos, start);
        capVu0SubVectorXYZ(dir, em->getWMat2()[3], em->dm.pos);
        em->dm.ang = atan2f(dir[0], dir[2]);
        em->dm.emflg = emflg;
        em->dm.uniqueId = 0;
    }
    if (pEnd) {
        capVu0SubVectorXYZ(effDir, start, end);
        em->dm.effAng = atan2f(effDir[2], effDir[0]);
        em->dm.effAng = Adjust_theta(em->dm.effAng - em->ang[1]);
        em->dm.effAng = Adjust_theta(em->dm.effAng + PI);
    } else {
        em->dm.effAng = 0.0f;
    }
    if ((atk->flag & ATK_CK_WORK::ATK_FLAG_NO_FRIEND) && (em->emflg & EMFLG_FRIEND)) {
        em->dm.atk.power = 0.0f;
        em->dm.atk.gauge = 0;
    }
    if ((atk->flag & ATK_CK_WORK::ATK_FLAG_NO_ENEMY) && (em->emflg & EMFLG_ENEMY)) {
        em->dm.atk.power = 0.0f;
        em->dm.atk.gauge = 0;
    }
}

INCLUDE_ASM(attack_ck__7cDamage);

int Attack_ck(cEnemy &em, f32 *start, f32 *end, ATK_CK_WORK &work)
{
    cEnemy *parent = (cEnemy *)cObj::get_pParentObj(&em);
    if (parent)
        parent = (cEnemy *)cObj::get_pParentObj(parent);
    DmCtrl.init_atk(&em, start, end, &work, parent);
    return DmCtrl.attack_ck();
}

int Attack_ck_tama(cEnemy &tama, cEnemy *em, f32 *start, f32 *end, ATK_CK_WORK &work)
{
    DmCtrl.init_atk(&tama, start, end, &work, em);
    return DmCtrl.attack_ck();
}

INCLUDE_ASM(Attack_ck_no_enemy__FPfR11ATK_CK_WORK);

int Ball_at_ck(VEC &a, f32 radiusA, VEC &b, f32 radiusB)
{
    VEC dir;
    capVu0SubVectorXYZ(dir, b, a);
    if (capVu0Length(dir) < radiusA + radiusB)
        return 1;
    return 0;
}
