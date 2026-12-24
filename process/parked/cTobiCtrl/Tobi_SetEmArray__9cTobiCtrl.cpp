/* 30.8%. Stuck: the loop walks with a pointer up to work + TOBI_MAX (slt), and a second one on tobi. The three emArrayPushBack are one block.
   Next: for (TOBI_WORK *p = work; ...). */
void cTobiCtrl::Tobi_SetEmArray()
{
    for (int i = 0; i < TOBI_MAX; i++) {
        if (work[i].state && work[i].isMove && work[i].tobi->isShow()) {
            if (Flg_ck(Sys.stopFlag, STOP_EM_DISP)) {
                if (!(work[i].tobi->emflg & EMFLG_TEKI) && !(work[i].tobi->getId() & 0x3D1))
                    EmCtrl.emArrayPushBack(work[i].tobi);
            } else if (Flg_ck(Sys.stopFlag, STOP_PL_DISP)) {
                if (!(work[i].tobi->emflg & EMFLG_PL))
                    EmCtrl.emArrayPushBack(work[i].tobi);
            } else {
                EmCtrl.emArrayPushBack(work[i].tobi);
            }
        }
    }
}
