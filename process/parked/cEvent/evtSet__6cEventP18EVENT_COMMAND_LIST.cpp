/* Two halves of the truth. (1) `playing = 1; work = ...; frame = 0; endFrame = ...;` (as here) has the game's order of all 26 instructions, only the registers
   differ (61.5%): the 1 for playing gets $v0, needs $v1; the load of list->work gets $v1, needs $v0. (2) With `work` in front (69%) the two registers
   are right, but the load stands before the store of playing. So the load of work was in front of that store when the registers were dealt out, and behind it at the end.
   Excluded: all orders of the four statements, locals for work and endFrame, for the 1, the loop as for, while, do, with a pointer to the model, i in front.
   Next: list or its members through an inline; the clearing loop as an inline function of cEvent (EVT_MODEL is private). */
void cEvent::evtSet(EVENT_COMMAND_LIST *list)
{
    playing = 1;
    work = list->work;
    frame = 0;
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
