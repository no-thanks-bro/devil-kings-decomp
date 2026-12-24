#ifndef OT_H
#define OT_H

#include <new>
#include "types.h"

/* A chain of packets in the order in which they are added. */
class classOT_TAG
{
public:
    virtual ~classOT_TAG() {}
    void initialize();
    void ot_set(u64 *packet, u32 size);
    void draw_ot();

private:
    int field_0x00; /* 0x00: not used by any function */
    u64 *last;    /* 0x04 */
    u32 lastSize; /* 0x08: in units of 16 bytes */
    u8 bufferNo;  /* 0x0C */
};

extern classOT_TAG ot_tag;

#endif
