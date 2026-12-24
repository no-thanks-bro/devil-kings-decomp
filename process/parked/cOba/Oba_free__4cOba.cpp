/* 96.88%, the order of two of the eight stores at the end: the game has sw 0x10; sb hitNum (0x32); sb 0x31, ours stores hitNum
   earlier. Excluded: about 30 orders of the statements. Next: a part of them in a small inline function. */
void cOba::Oba_free()
{
    OBA_SUB *p = sub;

    while (p) {
        OBA_SUB *work = p;
        p = p->next;
        work->mat = NULL;
        work->next = NULL;
        EmCtrl.freeObaSubWork(work);
    }
    field_0x04 = 0;
    sub = NULL;
    isInit = 0;
    em = NULL;
    emPos = NULL;
    emAng = NULL;
    field_0x31 = 0;
    hitNum = 0;
}
