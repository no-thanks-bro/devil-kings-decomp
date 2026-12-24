/* 60.5%, the same place as in initialize.
   The first half (work[0]) matches; for work[1] the game loads &work[1].end (cOtw_tag + 0x8110) by lui/addiu, ours makes
   it from the address of filter + 0x80 (cse finds the related value).
   Excluded: an inline function with its own locals, other loops, end as filter[8] or ot[..] or by a pointer, 2D, flat and
   separate arrays, end set earlier, the order of tag and pad, permute.py 6 minutes (92.63% only with senseless code).
   Also excluded: next / cur as variables of their own, for, do, while (56 versions).
   Where filter comes from: loop.c writes the last value of p behind each loop as filter + 0x70, and cse2 then makes &end from it. In the game it
   does so behind every loop but the last one of the function. Next idea: a form in which p is not used behind the last loop. */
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
