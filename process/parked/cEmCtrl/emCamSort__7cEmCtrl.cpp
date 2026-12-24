/* 76.74%, registers only, same instructions: the place in the list is in $a0 (game $a1), the flags of em in $a1 (game $a0),
   the new entry in $v1 (game $a0). The number of insert branches decides about the registers of `inserted` and of the
   constant 12; those are right with the five branches below.
   Excluded: other forms of getMoveWork, the entry in a variable, variables at the top, emflg through getEmflg() or not,
   `other` read later, permute.py for 3 minutes.
   Next idea: another number of uses of the place or of the flags, for example one insert branch more or less. */
static inline EM_MOVEING *getMoveWork(cEmCtrl *emCtrl, cEnemyHuman *em)
{
    EM_MOVEING *work = &emCtrl->moveWork[emCtrl->moveWorkNum++];

    work->em = em;
    work->prev = NULL;
    work->next = NULL;
    return work;
}

/* Puts all enemies in the order in which they are moved and drawn. */
void cEmCtrl::emCamSort()
{
    moveList.clear();
    moveWorkNum = 0;
    cEnemyHuman *em = EmCtrl.emArrayMoveBegin();
    if (em) {
        moveList.add(getMoveWork(this, em));
        for (em = em->next; em; em = em->next) {
            int inserted = 0;
            for (EM_MOVEING *pos = moveList.first; pos; pos = pos->next) {
                cEnemyHuman *other = pos->em;
if (((*em->getEmflg() & EMFLG_ON_MAT) && (*em->getEmflg() & EMFLG_EMPL)) || em->uma) { moveList.insert(pos, getMoveWork(this, em)); inserted = 1; break; }
if (em->emflg & EMFLG_ON_MAT) { if (other->emflg & EMFLG_EMPL) continue; if (other->emflg & EMFLG_ON_MAT) { if (em->camDist < other->camDist) { moveList.insert(pos, getMoveWork(this, em)); inserted = 1; break; } } else { moveList.insert(pos, getMoveWork(this, em)); inserted = 1; break; } }
else if (em->emflg & EMFLG_ON_MAT_KEEP) { if (em->camDist < other->camDist) { if (!(other->emflg & EMFLG_ON_MAT)) { moveList.insert(pos, getMoveWork(this, em)); inserted = 1; break; } } else if (!(other->emflg & EMFLG_ON_MAT_KEEP)) { moveList.insert(pos, getMoveWork(this, em)); inserted = 1; break; } }
            }
            if (!inserted)
                moveList.add(getMoveWork(this, em));
        }
    }
}
