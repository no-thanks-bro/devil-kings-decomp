#ifndef CADX_H
#define CADX_H

#include "cMemory.h"

/* The files of the disc, and the sound streams. */
class cADX
{
public:
    enum ADXT_WORK_PURPOSE
    {
        PURPOSE_BGM = 1,
        PURPOSE_EVENT = 2,
        PURPOSE_OLD_BGM = 3 /* GUESS: a piece that was changed for another one and fades out */
    };
    enum ADXT_CHANNEL
    {
        CHANNEL_NONE = 4
    };
    enum ADXT_FADE_KIND
    {
        FADE_IN = 1,
        FADE_OUT = 2
    };
    enum ADXT_STATUS
    {
        STATUS_READY = 8 /* GUESS: loaded, and waits for the end of its pause */
    };

    void *afsReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);
    int asyncReadAlloc(int fileNo, cMemory::HEAP_KIND kind);
    int isAsyncReadAllocEnd(int id, void **data, u32 *size);
    ADXT_CHANNEL changeStream(ADXT_WORK_PURPOSE purpose, u32 no, u32 fadeTime, u32 volume, u32 pause, u32 rate, f32 to, f32 from);
    void pauseStream(ADXT_CHANNEL channel, u32 on);
    void fadeSetStream(ADXT_CHANNEL channel, ADXT_FADE_KIND kind, u32 time, f32 rate);
    int getStreamStatus(ADXT_CHANNEL channel);
    ADXT_CHANNEL getChannelByPurpose(ADXT_WORK_PURPOSE purpose);
    ADXT_WORK_PURPOSE getPurposeByChannel(ADXT_CHANNEL channel);
    f32 getFadeVolumeRate(ADXT_CHANNEL channel);
};

extern cADX Adx;

#endif
