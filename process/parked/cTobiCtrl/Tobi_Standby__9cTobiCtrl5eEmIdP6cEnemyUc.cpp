/* 85.0%. Stuck: flow of the choice of top and end, as in Tobi_CheckWork. */
int cTobiCtrl::Tobi_Standby(eEmId id, cEnemy *em, u8 partsNo)
{
    int top;
    int end;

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
