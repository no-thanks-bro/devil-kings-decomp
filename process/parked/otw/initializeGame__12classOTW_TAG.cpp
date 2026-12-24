/* 60.5%, the same place as in initialize.
   The first half (work[0]) matches; for work[1] the game loads &work[1].end (cOtw_tag + 0x8110) by lui/addiu, ours makes
   it from the address of filter + 0x80 (cse finds the related value).
   Excluded: an inline function with its own locals, other loops, end as filter[8] or ot[..] or by a pointer, 2D, flat and
   separate arrays, end set earlier, the order of tag and pad, permute.py 6 minutes (92.63% only with senseless code).
   Also excluded: next / cur as variables of their own, for, do, while (56 versions).
   It is not "the last loop": it happens for every end whose offset in cOtw_tag is 0x8000 or more, in all three functions. cse2 takes the oldest
   related address that is in a register: with filter in one it is filter + 0x80; with only cOtw_tag in one the distance is too large
   and the address is loaded whole, as in the game. So filter must not be a known constant behind the second loop.
   Best form: for the filter loop `p = getWork(1)->filter` with `static inline OT_WORK *getWork(int no) { return &cOtw_tag.work[no]; }` (work must be
   reachable): initialize then has all 95 instructions of the game, the half of work[0] matches, only the order of 17 at the end of work[1] differs.
   The same getter for workID changes nothing (offset 0x8120 + 0x400). Also excluded: end written before p->tag, nested assignments, p + 1, a local
   pointer to cOtw_tag, inline functions for the tag or for the end (about 120 forms).
   Next idea: one form of the start of the filter loop that gives no constant for work and workID alike. */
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
    p = cOtw_tag.work[0].filter;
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
    p = cOtw_tag.work[1].filter;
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
    p = cOtw_tag.workID[0].filter;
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
    p = cOtw_tag.workID[1].filter;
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
