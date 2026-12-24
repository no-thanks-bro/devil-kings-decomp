/* Not compiled in this form; the plain form had 60.5%.
   Solved: why &work[1].end is loaded whole. The filter loop starts from an inline member of the class, in all three functions alike:
   `tagVec *getFilter(int no) { return work[no].filter; }` (and one for workID), p = cOtw_tag.getFilter(1). It is added in two steps where the
   offset is 0x8000 or more, so loop.c does not know the first value of p and leaves no address of filter behind the loop. A plain function
   getWork(no)->filter does it for work only.
   BUT the game has no such member: the build refuses an inline function of a class that the game's file lacks (deadstrip.py). These numbers come from
   try.py only. The form for the source is still to be found: a static inline function of otw.cpp that takes the object, not tried yet.
   initialize and initializeID now have all instructions of the game (95 and 98, initializeGame not compiled in this form); left is the order in the
   last block of each half with an offset from 0x8000 on (17 and 18 places). The game: lui v1; addiu v1 (address of end); ori v0,0x8000; lui a1,0x2000;
   ours has lui a1 between lui and addiu. In the cycles of sched2 this fits if one more instruction stood beside the first lui
   and went away after sched2, or if a border (the note of a loop) stood behind the address of end. Neither is proved.
   Nearest: `tagVec *next = &end; do { } while (0);` in front of p->tag gives lui; addiu together in initializeID, but breaks initialize (31.96%).
   p->pad before p->tag in the end tag: initialize 90.53%, initializeID 79.59%.
   Excluded: getters for ot, for the filter address in the tag, for end; inline functions for a tag; a pointer or reference to cOtw_tag, to work or to
   filter; p++ in place of filter; the whole table or one loop as an inline function; end.pad before end.tag; earlier: 56 loop forms, permute.py 6 minutes.
   Next idea: what makes the constant 0x8000 come before 0x20000000 in the first scheduling (dump .sched), then the statement that gives it. */
void classOTW_TAG::initializeGame()
{
    tagVec *p;
    u32 i;
    p = cOtw_tag.work[0].ot;
    for (i = OT_NUM - 1; i != 0; i--) {
        p->tag = (u64)(u32)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)(u32)cOtw_tag.work[0].filter << 32 | DMATAG_NEXT;
    p->pad = 0;
    p = cOtw_tag.getFilter(0);
    for (i = OT_FILTER_NUM - 1; i != 0; i--) {
        p->tag = (u64)(u32)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)(u32)&cOtw_tag.work[0].end << 32 | DMATAG_NEXT;
    p->pad = 0;
    cOtw_tag.work[0].end.tag = DMATAG_END;
    cOtw_tag.work[0].end.pad = 0;
    p = cOtw_tag.work[1].ot;
    for (i = OT_NUM - 1; i != 0; i--) {
        p->tag = (u64)(u32)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)(u32)cOtw_tag.work[1].filter << 32 | DMATAG_NEXT;
    p->pad = 0;
    p = cOtw_tag.getFilter(1);
    for (i = OT_FILTER_NUM - 1; i != 0; i--) {
        p->tag = (u64)(u32)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)(u32)&cOtw_tag.work[1].end << 32 | DMATAG_NEXT;
    p->pad = 0;
    cOtw_tag.work[1].end.tag = DMATAG_END;
    cOtw_tag.work[1].end.pad = 0;
    p = cOtw_tag.workID[0].ot;
    for (i = OTID_NUM - 1; i != 0; i--) {
        p->tag = (u64)(u32)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)(u32)cOtw_tag.workID[0].filter << 32 | DMATAG_NEXT;
    p->pad = 0;
    p = cOtw_tag.getFilterID(0);
    for (i = OTID_FILTER_NUM - 1; i != 0; i--) {
        p->tag = (u64)(u32)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)(u32)&cOtw_tag.workID[0].end << 32 | DMATAG_NEXT;
    p->pad = 0;
    cOtw_tag.workID[0].end.tag = DMATAG_END;
    cOtw_tag.workID[0].end.pad = 0;
    p = cOtw_tag.workID[1].ot;
    for (i = OTID_NUM - 1; i != 0; i--) {
        p->tag = (u64)(u32)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)(u32)cOtw_tag.workID[1].filter << 32 | DMATAG_NEXT;
    p->pad = 0;
    p = cOtw_tag.getFilterID(1);
    for (i = OTID_FILTER_NUM - 1; i != 0; i--) {
        p->tag = (u64)(u32)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)(u32)&cOtw_tag.workID[1].end << 32 | DMATAG_NEXT;
    p->pad = 0;
    cOtw_tag.workID[1].end.tag = DMATAG_END;
    cOtw_tag.workID[1].end.pad = 0;
}
