/* The DMA controller (Sony's libdma). */
#ifndef LIBDMA_H
#define LIBDMA_H

#include "types.h"

typedef struct sceDmaChan sceDmaChan; /* the registers of one channel */

/* The first word of a tag in a chain of packets; the upper half of the tag's 64 bits is an address. */
enum
{
    DMATAG_REFE = 0x00000000,
    DMATAG_CNT = 0x10000000,
    DMATAG_NEXT = 0x20000000,
    DMATAG_REF = 0x30000000,
    DMATAG_CALL = 0x50000000,
    DMATAG_RET = 0x60000000,
    DMATAG_END = 0x70000000
};

/* An address in the upper half of such a tag. */
#define DMA_ADDR(addr) ((u64)((u32)(addr) & 0x0FFFFFFF) << 32)

/* Commands for the vector unit's interface, in the second half of a DMA tag. */
enum
{
    VIF_FLUSH = 0x11000000,
    VIF_MSCNT = 0x17000000,
    VIF_DIRECT = 0x50000000
};
#define VIF_SET_STCYCL(wl, cl) (0x01000000 | (wl) << 8 | (cl))
/* num vectors of four words go to addr. */
#define VIF_SET_UNPACK_V4_32(addr, num) ((addr) | (num) << 16 | 0x6C000000)
enum
{
    VIF_UNPACK_TOPS = 0x8000 /* in addr: counted from the buffer that is filled now */
};

#ifdef __cplusplus
extern "C" {
#endif
int sceDmaReset(int mode);
void sceDmaSend(sceDmaChan *channel, void *tag);
int sceDmaSync(sceDmaChan *channel, int mode, int timeout);
#ifdef __cplusplus
}
#endif

#endif
