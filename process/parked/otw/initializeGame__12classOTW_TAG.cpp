/* MATCH (182 instructions). With it in src/otw.cpp the built SLUS_212.97 has the hash of config/checksums.sha1. It waits only for tools/objcmp.py.
   What stops it: progress.py says that draw_ot and set_ot0 (unchanged, right in the linked game) have cOtw_tag+0x10000. Cause, in Object.refs():
   the assembler sorts a HI16 in front of any LO16 of the same symbol and offset, so a LO16 can come without a HI16 directly in front of it in the
   table; refs() then takes the upper half of the last HI16 of that symbol (last[k]), here that of cOtw_tag+0x89b0. The linker uses only the
   lower 16 bits of a LO16. objcmp.py is protected: the main session decides. The comparison must not become weaker: the HI16 itself is compared.
   When it is mended: put this in place of the INCLUDE_ASM line, take the include of include_asm.h out, and the file is complete. */
/* Every tag points to the next one, the last tag of a table to the next table; the end tag stops the chain. */
void classOTW_TAG::initializeGame()
{
    tagVec *p;
    u32 i;

    p = cOtw_tag.work[0].ot;
    for (i = OT_NUM - 1; i != 0; i--) {
        p->tag = (u64)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)cOtw_tag.work[0].filter << 32 | DMATAG_NEXT;
    p->pad = 0;
    p = cOtw_tag.work[0].filter;
    for (i = OT_FILTER_NUM - 1; i != 0; i--) {
        p->tag = (u64)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)&cOtw_tag.work[0].end << 32 | DMATAG_NEXT;
    p->pad = 0;
    cOtw_tag.work[0].end.tag = DMATAG_END;
    cOtw_tag.work[0].end.pad = 0;

    p = cOtw_tag.work[1].ot;
    for (i = OT_NUM - 1; i != 0; i--) {
        p->tag = (u64)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)cOtw_tag.work[1].filter << 32 | DMATAG_NEXT;
    p->pad = 0;
    p = cOtw_tag.work[1].filter;
    for (i = OT_FILTER_NUM - 1; i != 0; i--) {
        p->tag = (u64)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)&cOtw_tag.work[1].end << 32 | DMATAG_NEXT;
    p->pad = 0;
    cOtw_tag.work[1].end.tag = DMATAG_END;
    cOtw_tag.work[1].end.pad = 0;

    p = cOtw_tag.workID[0].ot;
    for (i = OTID_NUM - 1; i != 0; i--) {
        p->tag = (u64)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)cOtw_tag.workID[0].filter << 32 | DMATAG_NEXT;
    p->pad = 0;
    p = cOtw_tag.workID[0].filter;
    for (i = OTID_FILTER_NUM - 1; i != 0; i--) {
        p->tag = (u64)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)&cOtw_tag.workID[0].end << 32 | DMATAG_NEXT;
    p->pad = 0;
    cOtw_tag.workID[0].end.tag = DMATAG_END;
    cOtw_tag.workID[0].end.pad = 0;

    p = cOtw_tag.workID[1].ot;
    for (i = OTID_NUM - 1; i != 0; i--) {
        p->tag = (u64)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)cOtw_tag.workID[1].filter << 32 | DMATAG_NEXT;
    p->pad = 0;
    p = cOtw_tag.workID[1].filter;
    for (i = OTID_FILTER_NUM - 1; i != 0; i--) {
        p->tag = (u64)(p + 1) << 32 | DMATAG_NEXT;
        p->pad = 0;
        p++;
    }
    p->tag = (u64)&cOtw_tag.workID[1].end << 32 | DMATAG_NEXT;
    p->pad = 0;
    cOtw_tag.workID[1].end.tag = DMATAG_END;
    cOtw_tag.workID[1].end.pad = 0;
}
