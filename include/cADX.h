#ifndef CADX_H
#define CADX_H

#include "cMemory.h"
#include "cri_adx.h"

/* File access on the disc, and sound streams. */
class cADX
{
public:
    enum ADXT_WORK_PURPOSE
    {
        PURPOSE_NONE = 0,
        PURPOSE_BGM = 1,
        PURPOSE_EVENT = 2,
        PURPOSE_FADE_OUT = 3 /* it ends soon: its channel can be reused */
    };
    enum ADXT_CHANNEL
    {
        CHANNEL_NUM = 3,
        CHANNEL_NONE = 4
    };
    enum ADXT_FADE_KIND
    {
        FADE_NONE = 0,
        FADE_IN = 1,
        FADE_OUT = 2
    };
    enum ADXT_STATUS
    {
        STATUS_STOP = 0,
        STATUS_DECINFO = 1,
        STATUS_PREP = 2,
        STATUS_PLAYING = 3,
        STATUS_DECEND = 4,
        STATUS_PLAYEND = 5,
        STATUS_ERROR = 6,
        STATUS_DEAD = 7, /* nothing was started on this channel, or it was stopped */
        STATUS_PAUSE = 8
    };
    enum ADXT_FLAG
    {
        FLAG_PAUSE = 1, /* starts paused */
        FLAG_VOICE = 2 /* a voice: has its own volume setting, separate from the music */
    };
    enum AFS_PAT_ID
    {
        AFS_LINK_DATA = 0, /* all files that are loaded completely */
        AFS_LINK_DATA_01 = 1, /* movies */
        AFS_LINK_DATA_02 = 2, /* streams */
        AFS_NUM = 3
    };
    enum /* changeStream(): the music that more than one file starts */
    {
        STREAM_MENU = 2, /* the results, the weapons and the selection of a player in the story */
        STREAM_OPTION = 3,
        STREAM_STAGE_SELECT = 6,
        STREAM_EVENT = 0x35 /* the first one of the cutscenes; also at the start of a battle and after its results */
    };
    enum
    {
        LINK_DATA_FILE_NUM = 6566,
        LINK_DATA_01_FILE_NUM = 132,
        LINK_DATA_02_FILE_NUM = 4073,
        STREAM_WORK_SIZE = 0x3D9E4
    };

    /* a sound stream; the volumes are in percent */
    struct ADXT_WORK
    {
        ADXT adxt; /* 0x00: ADXT_DEAD or the handle */
        ADXT handle; /* 0x04 */
        u32 fileNo; /* 0x08 */
        int volumeRate; /* 0x0C */
        int defaultVolumeRate; /* 0x10: volume defined for the file */
        ADXT_WORK_PURPOSE purpose; /* 0x14 */
        u32 flag; /* 0x18: ADXT_FLAG */
        ADXT_FADE_KIND fadeKind; /* 0x1C */
        u32 fadeTime; /* 0x20 */
        f32 fadeRate; /* 0x24: current value */
        f32 fadeStartRate; /* 0x28 */
        u8 buffer[STREAM_WORK_SIZE]; /* 0x2C */
        /* size 0x3DA10 */
    };

    /* an AFS archive */
    struct AFS_WORK
    {
        u8 loaded; /* 0x00 */
        u32 infoSize; /* 0x04 */
        u32 fileNum; /* 0x08 */
        void *info; /* 0x0C */
    };

    cADX();
    virtual ~cADX();
    void init();
    void release();
    void vsyncIntrFunc();
    void main();
    void errorCallBack(void *obj, char *message);
    void initAdxtWork(ADXT_CHANNEL channel);
    void loadPartition(AFS_PAT_ID id);
    void unloadPartition(AFS_PAT_ID id);
    void *afsReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);
    int asyncReadAlloc(int fileNo, cMemory::HEAP_KIND kind);
    int isAsyncReadAllocEnd(int id, void **data, u32 *size);
    void initStream();
    ADXT_CHANNEL changeStream(ADXT_WORK_PURPOSE purpose, u32 no, u32 fadeOutTime, u32 fadeInTime, u32 flag, u32 volumeRate, f32 fadeOutRate, f32 fadeInRate);
    ADXT_CHANNEL getUsableStreamChannel();
    void playStream(ADXT_CHANNEL channel, u32 no, ADXT_WORK_PURPOSE purpose, u32 flag, int volumeRate);
    void stopStream(ADXT_CHANNEL channel);
    void stopStreamSetPurpose(ADXT_WORK_PURPOSE purpose);
    void pauseStream(ADXT_CHANNEL channel, u32 on);
    void pauseStreamSetPurpose(ADXT_WORK_PURPOSE purpose, u32 on);
    /* rate: initial volume, -1 = the default for this kind of fade */
    void fadeSetStream(ADXT_CHANNEL channel, ADXT_FADE_KIND kind, u32 time, f32 rate);
    void stopAllStream();
    int getStreamStatus(ADXT_CHANNEL channel);
    void setMasterVolumeRateStream(int rate);
    int get_masterVolumeRateStream() { return masterVolumeRate; }
    void setUserVolumeRateStream(int rate);
    int get_userVolumeRateStream() { return userVolumeRate; }
    void setUserVolumeRateVoice(int rate);
    int get_userVolumeRateVoice() { return userVoiceRate; }
    void setChannelVolumeRateStream(ADXT_CHANNEL channel, int rate);
    int getChannelVolumeRateStream(ADXT_CHANNEL channel) { return stream[channel].volumeRate; }
    int get_nowVolumeRateStream(ADXT_CHANNEL channel) { return nowVolumeRate[channel]; }
    void updateVolumeStream();
    int isAlive(ADXT_CHANNEL channel);
    int getStreamFileDefaultVolumeRate(u32 no, u32 unused);
    void setStreamFileDefaultVolumeRate(u32 no, int rate);
    void setADXOutputMono(u32 on);
    int getADXOutputMono();
    ADXT_CHANNEL getChannelByPurpose(ADXT_WORK_PURPOSE purpose);
    ADXT_WORK_PURPOSE getPurposeByChannel(ADXT_CHANNEL channel);
    /* -1 = not fading */
    f32 getFadeVolumeRate(ADXT_CHANNEL channel);
    void dispDebugInfo();

    ADXT_WORK stream[CHANNEL_NUM]; /* 0x00000 */
    AFS_WORK afs[AFS_NUM]; /* 0xB8E30 */
    int moduleId; /* 0xB8E60: IOP module id of the library */
    int masterVolumeRate; /* 0xB8E64 */
    int userVolumeRate; /* 0xB8E68 */
    int userVoiceRate; /* 0xB8E6C */
    int nowVolumeRate[CHANNEL_NUM]; /* 0xB8E70: product of all volume rates */
    u32 outputMono; /* 0xB8E7C */
    int asyncId; /* 0xB8E80: number of files read in the background */
    u32 asyncFlag; /* 0xB8E84: ASYNC_READING */
    ADXF asyncFile; /* 0xB8E88 */
    int asyncSize; /* 0xB8E8C */
    void *asyncBuffer; /* 0xB8E90 */
    /* 0xB8E94: virtual table */
    /* size 0xB8E98 */
};

extern cADX Adx;

#endif
