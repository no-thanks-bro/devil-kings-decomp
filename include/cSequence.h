#ifndef CSEQUENCE_H
#define CSEQUENCE_H

#include "types.h"

/* One entry of a sequence: what happens at a certain frame of a motion. */
struct SeqKey
{
    enum
    {
        NO_SE = 0xFFFF
    };

    u16 frame; /* 0x00: in 1/64 of a frame */
    u16 se;    /* 0x02: GUESS: a sound, NO_SE = none, as in most entries of the files; never read */
    u32 flag;  /* 0x04 */
};

/* A sequence, as stored in the file; its entries follow, sorted by frame. */
struct SeqInfo
{
    u16 num;           /* 0x00: number of entries */
    f32 startFrame;    /* 0x04 */
    f32 endFrame;      /* 0x08 */
    f32 interval;      /* 0x0C: entries closer together than this are treated as one */
    SeqKey key[1];     /* 0x10: num entries */
};

/* A file with several sequences ("pkSq") */
struct SeqPackage
{
    s8 id[4];       /* 0x00: "pkSq" */
    u8 num;         /* 0x04 */
    SeqInfo *seq[1]; /* 0x08: num entries; offsets in the file, NULL = none */
};

/* Converts a frame number with six fractional bits. */
inline f32 SeqFrameToFloat(u16 frame)
{
    return (frame >> 6) + (frame & 0x3F) * (1.0f / 64.0f);
}

/* The sequence of a motion: flags and sounds at certain frames. */
class cSequence
{
public:
    cSequence();
    ~cSequence();
    void init();
    void set(void *data, bool reverse);
    void setFromPack(void *pack, u32 no, bool reverse);
    SeqKey *get(u32 no);
    SeqKey *getFromFrameNo(f32 frame, u32 *no);
    u32 getFlag(f32 from, f32 to, u32 no, u32 *nextNo, u16 *se);
    u32 getFlag_Rev(f32 from, f32 to, u32 no, u32 *nextNo, u16 *se);
    u32 getFlag2(f32 from, f32 to, u32 *nextNo, u16 *se);

    bool isPlayedBackwards()
    {
        if (isReverse)
            return true;
        return false;
    }

    f32 field_0x00;   /* 0x00: only set to 0 */
    f32 field_0x04;   /* 0x04: only set to 0 */
    u8 field_0x08[4]; /* 0x08: not used */
    bool isReverse;   /* 0x0C: played backwards */
    SeqInfo *info;    /* 0x10: NULL = no sequence */
    SeqKey *key;      /* 0x14 */
}; /* size 0x18 */

void pkSeqOffsetToPhysicalAddress(void *pack);
SeqPackage *GetSeqInfoFromPackage(void *pack);
void *GetSeqDataFromPackage(void *pack, u32 no);

#endif
