/* execSave__Fv, 288 bytes, 95.8%: only the order of two instructions and their registers.
   Stuck: at the end the game loads the 1 for mc_system_processing first and then the upper half of its address, here it is the
   other way round. (In execLoad, with the same statements, a loop keeps that address in a register: no hint.)
   Excluded: all 24 orders of the four statements, chained assignments, return for break, case 2, a pointer to appWork.
   Next idea: one of the four is done by a small inline function (the end of a job: the same statements in execLoad). */
static void execSave()
{
    int size;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (appWork.step) {
    case 0:
        size = mcGetFileWorkSize(CARD_FILE_SAVE);
        appWork.buf = Memory.allocHeap(size, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 4623);
        mcRequestSave(CARD_FILE_SAVE, (u8 *)appWork.buf);
        appWork.step++;
        save_status = RESULT_NONE;
    case 1:
        if (checkSave() == 1)
            appWork.step++;
        break;
    default:
        mcFreeFileWorkArea();
        Memory.freeHeap(appWork.buf, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 4649);
        mc_system_processing = 1;
        appWork.buf = NULL;
        appWork.exec = NULL;
        mcWork.status = MC_IDLE;
        break;
    }
}
