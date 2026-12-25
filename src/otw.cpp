/* The ordering tables: they sort the packets of a frame by depth and send them. */
#include "otw.h"
#include "eekernel.h"
#include "eeregs.h"
#include "global.h"
#include "libdma.h"
#include "libgraph.h"

classOTW_TAG cOtw_tag;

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

/* Clears the tables that are filled next. */
void classOTW_TAG::initialize()
{
    tagVec *p;
    u32 i;

    if (Sys.bufferNo == 0) {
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
    } else {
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
    }
}

/* Clears those of the menus and the cockpit. */
void classOTW_TAG::initializeID()
{
    tagVec *p;
    u32 i;

    if (Sys.bufferNo == 0) {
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
    } else {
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
}

/* Sends the tables that were filled last to the GS. */
void classOTW_TAG::draw_ot()
{
    sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(1, 0);

    *D1_QWC = 0;
    if (Sys.bufferNo == 1)
        *D1_TADR = (u32)cOtw_tag.work[0].ot;
    else
        *D1_TADR = (u32)cOtw_tag.work[1].ot;
    *D1_CHCR = DMA_CHAIN_TTE;
    *D1_CHCR = DMA_CHAIN_TTE | DMA_START;
}

void classOTW_TAG::draw_otID()
{
    sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    FlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(1, 0);

    *D1_QWC = 0;
    if (Sys.bufferNo == 1)
        *D1_TADR = (u32)cOtw_tag.workID[0].ot;
    else
        *D1_TADR = (u32)cOtw_tag.workID[1].ot;
    *D1_CHCR = DMA_CHAIN_TTE;
    *D1_CHCR = DMA_CHAIN_TTE | DMA_START;
}

/* draw_otID() for the handler of the vertical blank, which draws while something is loaded. */
void classOTW_TAG::draw_otID2()
{
    sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    iFlushCache(WRITEBACK_DCACHE);
    sceGsSyncPath(1, 0);

    *D1_QWC = 0;
    if (Sys.bufferNo == 1)
        *D1_TADR = (u32)cOtw_tag.workID[0].ot;
    else
        *D1_TADR = (u32)cOtw_tag.workID[1].ot;
    *D1_CHCR = DMA_CHAIN_TTE;
    *D1_CHCR = DMA_CHAIN_TTE | DMA_START;
}

/* Inserts a chain of packets, from first to last, after the tag. The last packet keeps its size and continues where the tag pointed. */
static inline void addPrim(tagVec *tag, u32 *first, u32 *last)
{
    u64 next = ((u32 *)tag)[1];
    tag->tag = (u64)(u32)first << 32 | DMATAG_NEXT;
    *(u64 *)last = (*(u64 *)last & 0x0FFFFFFF) | DMATAG_NEXT;
    *(u64 *)last |= next << 32;
}

/* A larger pri is drawn earlier. With 0 the packets come after the first tag of filter. */
void classOTW_TAG::set_ot0(u32 *first, u32 *last, u32 pri)
{
    tagVec *tag;
    if (pri >= OT_NUM)
        pri = OT_NUM - 1;
    if (Sys.bufferNo == 0)
        tag = &cOtw_tag.work[0].ot[OT_NUM - pri];
    else
        tag = &cOtw_tag.work[1].ot[OT_NUM - pri];
    addPrim(tag, first, last);
}

/* As set_ot0(), for filter. Here 0 is not allowed: the packets would replace the end tag. */
void classOTW_TAG::set_fil_ot(u32 *first, u32 *last, u32 pri)
{
    tagVec *tag;
    if (pri >= OT_FILTER_NUM)
        pri = OT_FILTER_NUM - 1;
    if (Sys.bufferNo == 0)
        tag = &cOtw_tag.work[0].filter[OT_FILTER_NUM - pri];
    else
        tag = &cOtw_tag.work[1].filter[OT_FILTER_NUM - pri];
    addPrim(tag, first, last);
}

/* As set_ot0(), for the menus and the cockpit. */
void classOTW_TAG::set_ot_id(u32 *first, u32 *last, u32 pri)
{
    tagVec *tag;
    if (pri >= OTID_NUM)
        pri = OTID_NUM - 1;
    if (Sys.bufferNo == 0)
        tag = &cOtw_tag.workID[0].ot[OTID_NUM - pri];
    else
        tag = &cOtw_tag.workID[1].ot[OTID_NUM - pri];
    addPrim(tag, first, last);
}
