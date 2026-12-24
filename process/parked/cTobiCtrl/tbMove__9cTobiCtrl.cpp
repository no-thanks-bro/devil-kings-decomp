/* 65.3%. Stuck: the order of the tests: the first arm is the one that goes on to the later tests, the PauseProcessing() of the first and the
   third arm are one block at the end. Next: a pointer to the entry, work[i].tobi read again for each test. */
void cTobiCtrl::tbMove()
{
    for (int i = 0; i < TOBI_MAX; i++) {
        if (work[i].state && work[i].isMove) {
            if (Flg_ck(Sys.stopFlag, STOP_ENEMY) && (work[i].tobi->emflg & EMFLG_TEKI))
                work[i].tobi->PauseProcessing();
            else if ((Flg_ck(Sys.stopFlag, STOP_PLAYER) && (work[i].tobi->emflg & EMFLG_PL))
                     || (Flg_ck(Sys.stopFlag, STOP_SUB_CHAR) && (work[i].tobi->emflg & EMFLG_FRIEND)))
                work[i].tobi->PauseProcessing();
            else if ((work[i].tobi->getId() & 0x3D1) && Flg_ck(Sys.stopFlag, STOP_ENEMY))
                work[i].tobi->PauseProcessing();
            else if (work[i].tobi->isSuspend() != 1 && work[i].tobi->Move() == 1)
                Tobi_Cancel(i);
        }
    }
}
