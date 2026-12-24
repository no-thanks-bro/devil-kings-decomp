/* 61.54%, the last function of the file. All 26 instructions stand in the game's order, only registers differ: the 1 for playing gets $v0, needs $v1;
   the load of list->work gets $v1, needs $v0; the loop's 0x19A6 then gets $t0, needs $v1.
   Why (dump of -O2, .sched and .lreg; r118 = the 1, r119 = work, r120 = endFrame): all three live in block 0. local-alloc deals out by uses / length:
   r120 (2 insns), r118 (4), r119 (5), and lengthens each life by one insn on both sides. r118 and r120 get $v0; r119 touches r120 and gets $v1.
   The game needs r119 before r118, and one more insn between the store of work and the load of endFrame after the first scheduling
   (the constant 0x19A6 or the address of the end of the loop would do; ours has two insns of the loop's front between the store of playing and the load of work).
   With `work` in front (69%) the order is wrong; the load cannot pass the store of playing afterwards, so that is no half solution.
   Excluded: all 24 orders of the four statements, each with a pointer or a reference to the model in the loop, a second pointer to the list; getters for
   work and endFrame, a setter for playing, the loop or one step of it as an inline; int i, i in front; locals for the constants, one local for both
   constants; permute.py 5 minutes from both forms.
   Also excluded: a variable that is 0 in front of the loop (`int no = 0;`, idiom "half the priority"), used for motIdx, motSet or frame, declared
   first or right before the loop, i as this variable: the same 61.54%. `frame = i = 0` in the head of the loop: 57.69%, other order.
   Next: something more in block 0 that leaves no code, so that the first scheduling comes out differently. */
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
