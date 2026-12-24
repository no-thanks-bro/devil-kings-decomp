/* 84.38%, 96 instructions, the game 95.
   The first half (work[0]) matches; for work[1] the game loads &work[1].end (cOtw_tag + 0x8110) by lui/addiu, ours makes
   it from the address of filter + 0x80 (cse finds the related value).
   Excluded: an inline function with its own locals, other loops, end as filter[8] or ot[..] or by a pointer, 2D, flat and
   separate arrays, end set earlier, the order of tag and pad, permute.py 6 minutes (92.63% only with senseless code).
   Next idea: a call or a volatile access that makes cse forget the address of filter in the second half. */
void classOTW_TAG::initialize()
{
    tagVec *p;
    u32 i;
    if (Sys.bufferNo == 0) {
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
    } else {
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
    }
}
