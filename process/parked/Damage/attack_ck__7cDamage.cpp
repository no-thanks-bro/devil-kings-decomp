/* First version, 32%, wants cTobiCtrl's list of 30 places (state 2 = can be hit, its cTobiBase) as `work`.
   `this` gets $s3, needs $s4; hitNum gets $s6, needs $s7. The flags of the blow are loaded anew for each test in the loop of the enemies,
   once in the part of the player and in the loop of the shots: ours keeps them everywhere. hitEm[hitNum] in the search is so in the game. */
int cDamage::attack_ck()
{
    VEC pos;
    f32 hitLength[ATK_HIT_MAX];
    cEnemy *hitEm[ATK_HIT_MAX];
    VEC dir;
    int hitNum = 0;
    int isHit = 0;
    f32 rangeSq = atk->range * atk->range;
    cObj *emParent = em ? cObj::get_pParentObj(em) : NULL;
    int i;

    cEnemy *pl = PlCtrl.pPl;
    do {
        if (pl == em)
            break;
        if (pl->dm.isHit == 1)
            break;
        if (pl->emflg & EMFLG_EVENT)
            break;
        if (pl == emParent)
            break;
        if (pl == parent)
            break;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_02) && (pl->emflg & EMFLG_1P))
            break;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_01) && (pl->emflg & EMFLG_ENEMY))
            break;
        if (atk->flag & ATK_CK_WORK::ATK_FLAG_04) {
            if (pl->emflg & EMFLG_FRIEND)
                break;
            if (pl->emflg & EMFLG_1P)
                break;
        }
        for (cYarare *yarare = pl->yarare; yarare; yarare = yarare->next) {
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
                            hitEm[hitNum] = pl;
                        }
                    }
                }
                isHit = 1;
                hit_param_set(pl, yarare);
                break;
            }
        }
    } while (0);

    for (cEnemyHuman *human = EmCtrl.emArrayMoveBegin(); human; human = human->next) {
        if (!(human->emflgOld & EMFLG_ON_MAT_KEEP))
            continue;
        if (human->emBaseFlg & EMBASEFLG_CLIP)
            continue;
        if (human->dmCnt)
            continue;
        if (human == em)
            continue;
        if (human == emParent)
            continue;
        if (human == parent)
            continue;
        if (human->dm.isHit)
            continue;
        if (human->emflg & EMFLG_EVENT)
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_02) && (human->emflg & EMFLG_1P))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_01) && (human->emflg & EMFLG_ENEMY))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_04) && (human->emflg & EMFLG_FRIEND))
            continue;
        for (cYarare *yarare = human->yarare; yarare; yarare = yarare->next) {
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
                isHit = 1;
                hit_param_set(human, yarare);
                break;
            }
        }
    }

    for (int j = 0; j < TOBI_WORK_MAX; j++) {
        if (TobiCtrl.work[j].state != TOBI_WORK::STATE_ON)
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
        if (tobi->emflg & EMFLG_EVENT)
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_02) && (tobi->emflg & EMFLG_1P))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_01) && (tobi->emflg & EMFLG_ENEMY))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_04) && (tobi->emflg & EMFLG_FRIEND))
            continue;
        for (cYarare *yarare = tobi->yarare; yarare; yarare = yarare->next) {
            sceVu0ApplyMatrix(pos, tobi->getPartsPtr(yarare->partsNo)->getWMat2()[0], yarare->pos);
            capVu0SubVectorXYZ(dir, pos, start);
            if (dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2] < rangeSq + yarare->radiusSq) {
                hit_param_set(tobi, yarare);
                break;
            }
        }
    }

    for (u32 j = 0; j < EmCtrl.setYarareNum; j++) {
        SET_YARARE *set = &EmCtrl.setYarare[j];
        if (set->wait)
            continue;
        if (set->hit)
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_02) && (set->kind & EMFLG_1P))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_01) && (set->kind & EMFLG_ENEMY))
            continue;
        if ((atk->flag & ATK_CK_WORK::ATK_FLAG_04) && (set->kind & EMFLG_FRIEND))
            continue;
        for (cYarare *yarare = set->yarare; yarare; yarare = yarare->next) {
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
