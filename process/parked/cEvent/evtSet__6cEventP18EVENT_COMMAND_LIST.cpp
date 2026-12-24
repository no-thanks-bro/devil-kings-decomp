/* 61.5%, order: the store of playing comes first, before the constants of the loop; ours puts it behind "frame = 0".
   Excluded: all 24 orders of the four statements in front, 60 orders with the loop. Best (69%): work, playing, frame, endFrame.
   Next: probably the same cause as in evtDataLoadInit; the clearing loop as an inline. */
void cEvent::evtSet(EVENT_COMMAND_LIST *list)
{
    playing = 1;
    frame = 0;
    work = list->work;
    endFrame = list->endFrame;
    for (u32 i = 0; i < MODEL_MAX; i++) {
        model[i].motIdx = 0;
        model[i].loopCnt = 1;
        model[i].em = NULL;
        model[i].scrMdl = NULL;
        model[i].mot = NULL;
        model[i].seq = NULL;
        model[i].motFileNo = EVT_FILE_NONE;
        model[i].partner = NULL;
        model[i].motSet = 0;
    }
}
