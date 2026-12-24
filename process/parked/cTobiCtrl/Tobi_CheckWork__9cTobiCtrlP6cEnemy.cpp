/* 91.7%. Stuck: two instructions fewer: top is copied to the counter (daddu v1,v0) and 0 comes from a register that is set in front of the first test.
   Next: top = 0 in front of the if chain, an inline function that gives top and end (Tobi_Standby has the same). */
int cTobiCtrl::Tobi_CheckWork(cEnemy *em)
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
        return 1;
    }
    for (int i = top; i < end; i++) {
        if (work[i].state == STATE_FREE)
            return 0;
    }
    return 1;
}
