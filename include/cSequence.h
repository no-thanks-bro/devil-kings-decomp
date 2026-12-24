#ifndef CSEQUENCE_H
#define CSEQUENCE_H

#include "types.h"

class cSequence
{
public:
    cSequence();
    ~cSequence();
    void init();
    void set(void *, bool);
    void setFromPack(void *, u32, bool); /* return type ? */
    int get(u32);
    int getFromFrameNo(f32, u32 *);
    int getFlag(f32, f32, u32, u32 *, u16 *);
    int getFlag_Rev(f32, f32, u32, u32 *, u16 *);
    void getFlag2(f32, f32, u32 *, u16 *); /* return type ? */

    f32 field_0x00;   /* 0x000 ? */
    f32 field_0x04;   /* 0x004 ? */
    int field_0x08;   /* 0x008 ? */
    int field_0x0c;   /* 0x00C ? */
    void *field_0x10; /* 0x010 */
    void *field_0x14; /* 0x014 ? */
    /* size 0x18 or more */
};

void pkSeqOffsetToPhysicalAddress(void *);
int GetSeqInfoFromPackage(void *);
int GetSeqDataFromPackage(void *, u32);

#endif
