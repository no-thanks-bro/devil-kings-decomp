/* Which targets an attack hits: compares the sphere of the attack with the spheres of the bodies. */
#include "Damage.h"
#include "cEnemy.h"
#include "cEmCtrl.h"
#include "cEnemyHuman.h"
#include "cPlCtrl.h"
#include "cTobiBase.h"
#include "cTobiCtrl.h"
#include "cYarare.h"
#include "caplib.h"
#include "libc.h"
#include "vec.h"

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

/* pos and ang come from the topmost model that the attacker is attached to; without an attacker the hit comes from
   start. effAng: the direction in which the weapon moved, relative to the target. */
void cDamage::hit_param_set(cEnemy *target, cYarare *yarare)
{
    VEC effDir;

    target->dm.isHit = 1;
    target->dm.partsNo = yarare->partsNo;
    target->dm.atk = *atk;
    if (em) {
        cObj *top = cObj::get_pParentObj(em);
        if (top) {
            cObj *last;
            do {
                last = top;
                top = cObj::get_pParentObj(top);
            } while (top);
            top = last;
        } else {
            top = em;
        }
        copyVec(target->dm.pos, top->pos);
        target->dm.ang = top->ang[1];
        target->dm.emflg = em->emflg;
        target->dm.uniqueId = top->uniqueId;
    } else {
        VEC dir;
        copyVec(target->dm.pos, start);
        capVu0SubVectorXYZ(dir, target->getWMat2()[3], target->dm.pos);
        target->dm.ang = atan2f(dir[0], dir[2]);
        target->dm.emflg = emflg;
        target->dm.uniqueId = 0;
    }
    if (pEnd) {
        capVu0SubVectorXYZ(effDir, start, end);
        target->dm.effAng = atan2f(effDir[2], effDir[0]);
        target->dm.effAng = Adjust_theta(target->dm.effAng - target->ang[1]);
        target->dm.effAng = Adjust_theta(target->dm.effAng + PI);
    } else {
        target->dm.effAng = 0.0f;
    }
    /* The hit counts, but does no damage. */
    if ((atk->flag & ATK_CK_WORK::ATK_FLAG_NO_FRIEND) && (target->emflg & EMFLG_FRIEND)) {
        target->dm.atk.power = 0.0f;
        target->dm.atk.basaraUpTime = 0;
    }
    if ((atk->flag & ATK_CK_WORK::ATK_FLAG_NO_ENEMY) && (target->emflg & EMFLG_ENEMY)) {
        target->dm.atk.power = 0.0f;
        target->dm.atk.basaraUpTime = 0;
    }
}

/* Checks what the attack hits: the player, the other characters, projectiles and the parts of the rooms that can be
   hit. Returns 1 if it hit a character; projectiles and parts of the rooms do not count. */
int cDamage::attack_ck()
{
    cYarare *yarare;
    VEC pos;
    f32 hitLength[ATK_HIT_MAX];
    cEnemy *hitEm[ATK_HIT_MAX];
    VEC dir;
    int isHit = 0;
    int hitNum = 0;
    f32 rangeSq = atk->range * atk->range;
    cObj *emParent = em ? cObj::get_pParentObj(em) : NULL;
    int i;

    cEnemy *pl = PlCtrl.pPl;
    do {
        if (pl == em)
            break;
        if (pl->dm.isHit == 1)
            break;
        if (*pl->getEmflg() & EMFLG_NO_HIT)
            break;
        if (pl == emParent)
            break;
        if (pl == parent)
            break;
        u32 flag = atk->flag;
        if ((flag & ATK_CK_WORK::ATK_FLAG_PASS_PL) && (*pl->getEmflg() & EMFLG_PL_SELF))
            break;
        if ((flag & ATK_CK_WORK::ATK_FLAG_PASS_ENEMY) && (*pl->getEmflg() & EMFLG_ENEMY))
            break;
        if (flag & ATK_CK_WORK::ATK_FLAG_PASS_FRIEND) {
            if (*pl->getEmflg() & EMFLG_FRIEND)
                break;
            if (*pl->getEmflg() & EMFLG_PL_SELF)
                break;
        }
        for (yarare = pl->yarare; yarare; yarare = yarare->next) {
            sceVu0ApplyMatrix(pos, pl->getPartsPtr(yarare->partsNo)->getWMat2()[0], yarare->pos);
            capVu0SubVectorXYZ(dir, pos, start);
            f32 length = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
            if (length < rangeSq + yarare->radiusSq) {
                if (hitNum < ATK_HIT_MAX) {
                    hitLength[hitNum] = length;
                    hitEm[hitNum] = pl;
                    hitNum++;
                } else {
                    for (i = 0; i < ATK_HIT_MAX; i++) {
                        if (length < hitLength[i]) {
                            hitLength[i] = length;
                            hitEm[hitNum] = pl; /* a slip: hitNum is behind the end of the array here; it should be hitEm[i] */
                        }
                    }
                }
                hit_param_set(pl, yarare);
                isHit = 1;
                break;
            }
        }
    } while (0);

    /* the enemies and allies */
    cEnemyHuman *human = EmCtrl.emArrayMoveBegin();
    while (human) {
        if (!(human->emflgOld & EMFLG_MOVED)) {
            human = human->next;
            continue;
        }
        if (human->emBaseFlg & EMBASEFLG_CLIP) {
            human = human->next;
            continue;
        }
        if (human->dmCnt) {
            human = human->next;
            continue;
        }
        if (human == em) {
            human = human->next;
            continue;
        }
        if (human == emParent) {
            human = human->next;
            continue;
        }
        if (human == parent) {
            human = human->next;
            continue;
        }
        if (human->dm.isHit) {
            human = human->next;
            continue;
        }
        if (human->emflg & EMFLG_NO_HIT) {
            human = human->next;
            continue;
        }
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_PASS_PL) && (human->emflg & EMFLG_PL_SELF)) {
            human = human->next;
            continue;
        }
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_PASS_ENEMY) && (human->emflg & EMFLG_ENEMY)) {
            human = human->next;
            continue;
        }
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_PASS_FRIEND) && (human->emflg & EMFLG_FRIEND)) {
            human = human->next;
            continue;
        }
        for (yarare = human->yarare; yarare; yarare = yarare->next) {
            sceVu0ApplyMatrix(pos, human->getPartsPtr(yarare->partsNo)->getWMat2()[0], yarare->pos);
            capVu0SubVectorXYZ(dir, pos, start);
            f32 length = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
            if (length < rangeSq + yarare->radiusSq) {
                if (hitNum < ATK_HIT_MAX) {
                    hitLength[hitNum] = length;
                    hitEm[hitNum] = human;
                    hitNum++;
                } else {
                    for (i = 0; i < ATK_HIT_MAX; i++) {
                        if (length < hitLength[i]) {
                            hitLength[i] = length;
                            hitEm[hitNum] = human;
                        }
                    }
                }
                hit_param_set(human, yarare);
                isHit = 1;
                break;
            }
        }
        human = human->next;
    }

    /* the projectiles */
    for (int j = 0; j < cTobiCtrl::TOBI_MAX; j++) {
        if (TobiCtrl.work[j].state != cTobiCtrl::STATE_SHOT)
            continue;
        cEnemy *tobi = TobiCtrl.work[j].tobi;
        if (tobi->dmCnt)
            continue;
        if (tobi == em)
            continue;
        if (tobi == emParent)
            continue;
        if (tobi == parent)
            continue;
        if (tobi->dm.isHit)
            continue;
        if (tobi->emflg & EMFLG_NO_HIT)
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_PASS_PL) && (tobi->emflg & EMFLG_PL_SELF))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_PASS_ENEMY) && (tobi->emflg & EMFLG_ENEMY))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_PASS_FRIEND) && (tobi->emflg & EMFLG_FRIEND))
            continue;
        for (yarare = tobi->yarare; yarare; yarare = yarare->next) {
            sceVu0ApplyMatrix(pos, tobi->getPartsPtr(yarare->partsNo)->getWMat2()[0], yarare->pos);
            capVu0SubVectorXYZ(dir, pos, start);
            if (dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2] < rangeSq + yarare->radiusSq) {
                hit_param_set(tobi, yarare);
                break;
            }
        }
    }

    /* the parts of the rooms */
    for (u32 j = 0; j < EmCtrl.setYarareNum; j++) {
        cEmCtrl *ctrl = &EmCtrl;
        SET_YARARE *set = &ctrl->setYarare[j];
        if (set->wait)
            continue;
        if (set->hit)
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_PASS_PL) && (set->kind & EMFLG_PL_SELF))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_PASS_ENEMY) && (set->kind & EMFLG_ENEMY))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_PASS_FRIEND) && (set->kind & EMFLG_FRIEND))
            continue;
        for (yarare = set->yarare; yarare; yarare = yarare->next) {
            copyVec(pos, yarare->pos);
            capVu0SubVectorXYZ(dir, pos, start);
            if (dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2] < rangeSq + yarare->radiusSq) {
                set->hit = 1;
                set->atk = *atk;
                set->damage = atk->power;
                break;
            }
        }
    }

    if (em) {
        em->atkHitEmNum = hitNum;
        for (i = 0; i < hitNum; i++)
            em->setAtkHitEmPtr(i, hitEm[i]);
    }
    return isHit;
}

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

int Attack_ck_no_enemy(f32 *pos, ATK_CK_WORK &work)
{
    DmCtrl.init_atk(NULL, pos, pos, &work, NULL);
    return DmCtrl.attack_ck();
}

int Ball_at_ck(VEC &a, f32 radiusA, VEC &b, f32 radiusB)
{
    VEC dir;

    capVu0SubVectorXYZ(dir, b, a);
    if (capVu0Length(dir) < radiusA + radiusB)
        return 1;
    return 0;
}
