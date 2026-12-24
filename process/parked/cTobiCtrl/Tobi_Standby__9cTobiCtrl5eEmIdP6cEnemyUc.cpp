/* 87.4%. top and end are right (= 0 in front of the chain). Stuck: the counter gets $s2, needs $s0; the return -1 for a missing tobi is a block of its own
   behind the end. Next: another nesting of the returns, the counter of the first loop declared at the top. */
int cTobiCtrl::Tobi_Standby(eEmId id, cEnemy *em, u8 partsNo)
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
        return -1;
    }
    for (int i = top; i < end; i++) {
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
    if (top == TOBI_PL_TOP) {
        f32 maxDist = -1000.0f;
        int far = -1;

        for (int i = 0; i < end; i++) {
            f32 dist = capVu0LengthAB(work[i].tobi->pos, work[i].tobi->startPos);
            if (maxDist < dist) {
                maxDist = dist;
                far = i;
            }
        }
        if (far != -1) {
            Tobi_Cancel(far);
            EmCtrl.EmWepWorkFree();
            work[far].tobi = dynamic_cast<cTobiBase *>(EmCtrl.CreateEmWepE(id));
            work[far].tobi->Init(em, partsNo);
            work[far].state = STATE_STANDBY;
            return far;
        }
    }
    return -1;
}
