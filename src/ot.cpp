/* A chain of packets in the order in which they are added. */
#include "ot.h"
#include "eeregs.h"
#include "global.h"
#include "libdma.h"

classOT_TAG ot_tag;

void classOT_TAG::initialize()
{
    bufferNo = Sys.bufferNo;
    ot_tag.last = NULL;
    ot_tag.lastSize = 0;
}

/* Links the previous packet to this one. */
void classOT_TAG::ot_set(u64 *packet, u32 size)
{
    if (last != NULL)
        *last = (u64)(lastSize | DMATAG_NEXT) | (u64)((u32)packet & 0x0FFFFFFF) << 32;
    lastSize = size;
    last = packet;
}

/* Ends the chain, if there is one, and waits until the transfers to VIF1 and to the GIF and those from the scratchpad are finished. */
void classOT_TAG::draw_ot()
{
    if (last != NULL) {
        *last = lastSize | DMATAG_END;
        sceDmaSync((sceDmaChan *)D1_CHCR, 0, 0);
        sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
        sceDmaSync((sceDmaChan *)D8_CHCR, 0, 0);
    }
}
