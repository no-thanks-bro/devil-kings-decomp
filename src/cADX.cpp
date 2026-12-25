/* The files of the disc and the sound streams, with CRI's library. */
#include "cADX.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cGame.h"
#include "cSoundManager.h"
#include "global.h"
#include "hdd.h"
#include "libc.h"
#include "sifdev.h"

#define SOURCE_FILE "D:/muhon/prog/cADX.cpp"

#define ADXT_DEAD ((ADXT)0xFFFFFFFF)

enum
{
    ASYNC_READING = 1,

    CACHE_FILE_MAX = 128,
    CACHE_SIZE = 411,

    FILE_STREAM_VRT = 2426,
    FILE_STBGM_DPL2_VRS = 2427,
    FILE_BOSSBGM_DPL2_VRB = 2428,
    FILE_IDBGM_DPL2_VRI = 2429,

    /* the tables of volumes; the one of all streams has a mark in front and one behind */
    STREAM_FILE_NUM = 4069,
    VOLUME_TBL_NUM = STREAM_FILE_NUM + 2,
    VOLUME_TBL_START = 255,
    VOLUME_TBL_END = 254,
    ID_BGM_FIRST = 2,
    ID_BGM_NUM = 9,
    STAGE_BGM_FIRST = 11,
    STAGE_BGM_NUM = 29,
    BOSS_BGM_FIRST = 40,
    BOSS_BGM_NUM = 13,

    OUT_VOLUME_MAX = 127
};

/* the volume of a file in percent */
struct VOLUME_DATA
{
    u8 rate;
    u8 field_0x01[3]; /* 0x01: not used */
};

/* stream.vrt: the volumes of all streams, in groups */
struct VOLUME_GROUP
{
    u32 num;
    u32 field_0x04[3];   /* 0x04: not used */
    VOLUME_DATA data[1]; /* 0x10 */
};

struct VOLUME_FILE
{
    u32 groupNum;
    u32 fileNum; /* 0x04 */
    u32 field_0x08[2]; /* 0x08: not used */
    u32 offset[1]; /* 0x10: of each group */
};

/* the volumes of one kind of music for Dolby Pro Logic II */
struct VOLUME_DPL2_FILE
{
    u32 num;
    VOLUME_DATA data[1]; /* 0x04 */
};

cADX Adx;
u8 streamFileDefaultVolumeRateTbl[VOLUME_TBL_NUM];
u8 stbgmDPL2DefaultVolumeRateTbl[STAGE_BGM_NUM];
u8 bossbgmDPL2DefaultVolumeRateTbl[BOSS_BGM_NUM];
u8 idbgmDPL2DefaultVolumeRateTbl[ID_BGM_NUM];

cADX::cADX()
{
    for (u32 i = 0; i < CHANNEL_NUM; i++)
        initAdxtWork((ADXT_CHANNEL)i);
    streamFileDefaultVolumeRateTbl[0] = VOLUME_TBL_START;
    streamFileDefaultVolumeRateTbl[VOLUME_TBL_NUM - 1] = VOLUME_TBL_END;
    asyncFlag = 0;
    asyncId = 0;
}

cADX::~cADX()
{
}

void cADX::init()
{
    ADXPS2_SPRM_DVD dvd;
    ADXPS2_FCACHE cache;

    memset(&dvd, 0, sizeof(dvd));
    dvd.rtdir = "";
    dvd.field_0x04 = 0;
    dvd.field_0x08 = 0;
    dvd.field_0x0c = 0;
    dvd.field_0x10 = 0;
    ADXPS2_SetupDvdFs(&dvd);
    memset(&cache, 0, sizeof(cache));
    cache.fname = "/linkData/cacheDvd.dir";
    cache.maxfile = CACHE_FILE_MAX;
    cache.size = CACHE_SIZE;
    cache.work = Memory.allocHeap(CACHE_SIZE, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 112);
    ADXPS2_LoadFcacheDvd(&cache);
    ADXM_SetupThrd(NULL);
    ADXPS2_SetupVoice(8, 0);
    ADXT_Init();
    ADXT_SetNumRetry(-1);
    loadPartition(AFS_LINK_DATA);
    loadPartition(AFS_LINK_DATA_01);
    loadPartition(AFS_LINK_DATA_02);
}

void cADX::release()
{
    int result;

    ADXT_Finish();
    ADXM_ShutdownThrd();
    sceSifStopModule(moduleId, 0, NULL, &result);
    sceSifUnloadModule(moduleId);
}

void cADX::vsyncIntrFunc()
{
    ADXM_ExecVint(0);
}

void cADX::main()
{
    static u32 lastVsync = 0;

    if (lastVsync == Sys.vsyncCount)
        return;
    lastVsync = Sys.vsyncCount;
    for (u32 i = 0; i < CHANNEL_NUM; i++) {
        ADXT_CHANNEL channel = (ADXT_CHANNEL)i;
        if (!isAlive(channel))
            continue;
        int status = getStreamStatus(channel);
        if (status != STATUS_PLAYING) {
            if (status == STATUS_PLAYEND || status == STATUS_ERROR)
                stopStream(channel);
            continue;
        }
        if (stream[i].fadeKind != FADE_NONE) {
            if (stream[i].fadeKind == FADE_IN) {
                stream[i].fadeRate += (100.0f - stream[i].fadeStartRate) / stream[i].fadeTime;
                if (stream[i].fadeRate > 100.0f) {
                    stream[i].fadeRate = 100.0f;
                    stream[i].fadeKind = FADE_NONE;
                }
            }
            if (stream[i].fadeKind == FADE_OUT) {
                stream[i].fadeRate -= stream[i].fadeStartRate / stream[i].fadeTime;
                if (stream[i].fadeRate < 0.0f)
                    stopStream(channel);
            }
            updateVolumeStream();
        }
    }
    ADXM_ExecMain();
}

void cADX::errorCallBack(void *obj, char *message)
{
}

void cADX::initAdxtWork(ADXT_CHANNEL channel)
{
    stream[channel].adxt = ADXT_DEAD;
    stream[channel].volumeRate = 100;
    stream[channel].defaultVolumeRate = 100;
    stream[channel].purpose = PURPOSE_NONE;
    stream[channel].fileNo = LINK_DATA_FILE_NUM;
    stream[channel].fadeKind = FADE_NONE;
    stream[channel].fadeTime = 0;
    stream[channel].fadeRate = 100.0f;
}

/* GUESS: the name. */
static inline void setLoaded(cADX *adx, cADX::AFS_PAT_ID id, u8 on)
{
    adx->afs[id].loaded = on;
}

void cADX::loadPartition(AFS_PAT_ID id)
{
    setLoaded(this, id, 1);
    switch (id) {
    case AFS_LINK_DATA:
        afs[AFS_LINK_DATA].fileNum = LINK_DATA_FILE_NUM;
        afs[AFS_LINK_DATA].infoSize = ADXF_CALC_PTINFO_LONG_SIZE(LINK_DATA_FILE_NUM);
        afs[AFS_LINK_DATA].info = Memory.allocHeap(ADXF_CALC_PTINFO_LONG_SIZE(LINK_DATA_FILE_NUM), cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 388);
        ADXF_LoadPartitionFmgLongNw(AFS_LINK_DATA, "/linkData/linkData.afs", NULL, afs[AFS_LINK_DATA].info);
        while (ADXF_GetPtStat(id) != ADXF_STAT_READEND)
            ADXM_ExecMain();
        break;
    case AFS_LINK_DATA_01:
        afs[AFS_LINK_DATA_01].fileNum = LINK_DATA_01_FILE_NUM;
        afs[AFS_LINK_DATA_01].infoSize = ADXF_CALC_PTINFO_LONG_SIZE(LINK_DATA_01_FILE_NUM);
        afs[AFS_LINK_DATA_01].info = Memory.allocHeap(ADXF_CALC_PTINFO_LONG_SIZE(LINK_DATA_01_FILE_NUM), cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 410);
        ADXF_LoadPartitionFmgLongNw(AFS_LINK_DATA_01, "/linkData/linkDt01.afs", NULL, afs[AFS_LINK_DATA_01].info);
        while (ADXF_GetPtStat(id) != ADXF_STAT_READEND)
            ADXM_ExecMain();
        break;
    case AFS_LINK_DATA_02:
        afs[AFS_LINK_DATA_02].fileNum = LINK_DATA_02_FILE_NUM;
        afs[AFS_LINK_DATA_02].infoSize = ADXF_CALC_PTINFO_LONG_SIZE(LINK_DATA_02_FILE_NUM);
        afs[AFS_LINK_DATA_02].info = Memory.allocHeap(ADXF_CALC_PTINFO_LONG_SIZE(LINK_DATA_02_FILE_NUM), cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 432);
        ADXF_LoadPartitionFmgLongNw(AFS_LINK_DATA_02, "/linkData/linkDt02.afs", NULL, afs[AFS_LINK_DATA_02].info);
        while (ADXF_GetPtStat(id) != ADXF_STAT_READEND)
            ADXM_ExecMain();
        break;
    }
}

void cADX::unloadPartition(AFS_PAT_ID id)
{
    if (afs[id].loaded == 1)
        Memory.freeHeap(afs[id].info, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 469);
}

void *cADX::afsReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size)
{
    ADXF file = ADXF_OpenAfs(AFS_LINK_DATA, fileNo);
    int fileSize = ADXF_GetFsizeSct(file) * ADXF_SECTOR_SIZE;
    void *buffer = Memory.allocHeap(fileSize, kind, 0, 0x80, SOURCE_FILE, 493);

    ADXF_ReadNw(file, fileSize / ADXF_SECTOR_SIZE, buffer);
    do {
        ADXM_ExecMain();
    } while (ADXF_GetStat(file) != ADXF_STAT_READEND);
    ADXF_Close(file);
    if (size != NULL)
        *size = fileSize;
    return buffer;
}

/* Starts reading a file. Returns the number for isAsyncReadAllocEnd(), -1 = another file is still being read. */
int cADX::asyncReadAlloc(int fileNo, cMemory::HEAP_KIND kind)
{
    if (asyncFlag & ASYNC_READING)
        return -1;
    asyncId++;
    asyncFile = ADXF_OpenAfs(AFS_LINK_DATA, fileNo);
    asyncSize = ADXF_GetFsizeSct(asyncFile) * ADXF_SECTOR_SIZE;
    asyncBuffer = Memory.allocHeap(asyncSize, kind, 0, 0x80, SOURCE_FILE, 562);
    ADXF_ReadNw(asyncFile, asyncSize / ADXF_SECTOR_SIZE, asyncBuffer);
    asyncFlag |= ASYNC_READING;
    return asyncId;
}

/* id is ignored: only one file is read at a time. */
int cADX::isAsyncReadAllocEnd(int id, void **data, u32 *size)
{
    if (ADXF_GetStat(asyncFile) != ADXF_STAT_READEND)
        return 0;
    *data = asyncBuffer;
    if (size != NULL)
        *size = asyncSize;
    ADXF_Close(asyncFile);
    asyncFlag &= ~ASYNC_READING;
    return 1;
}

/* At the start of the program: reads the default volumes of all streams and of three kinds of music from their files
   (without a file 100 percent), and creates the players of the streams. */
void cADX::initStream()
{
    userVolumeRate = 100;
    userVoiceRate = 100;
    masterVolumeRate = 60;
    updateVolumeStream();

    VOLUME_FILE *file = (VOLUME_FILE *)FileReadAlloc(FILE_STREAM_VRT, cMemory::HEAP_DEFAULT, NULL);
    u32 i = 0;
    u32 no = 0;
    if (file != NULL) {
        if (file->fileNum != STREAM_FILE_NUM) {
            for (i = 0; i < VOLUME_TBL_NUM; i++)
                streamFileDefaultVolumeRateTbl[i] = 100;
            streamFileDefaultVolumeRateTbl[0] = VOLUME_TBL_START;
            streamFileDefaultVolumeRateTbl[VOLUME_TBL_NUM - 1] = VOLUME_TBL_END;
        } else {
            for (i = 0; i < file->groupNum; i++) {
                VOLUME_GROUP *group = (VOLUME_GROUP *)((u8 *)file + file->offset[i]);
                VOLUME_DATA *data = group->data;
                for (u32 j = 0; j < group->num; j++) {
                    streamFileDefaultVolumeRateTbl[no + 1] = data[j].rate;
                    no++;
                }
            }
        }
    } else {
        for (i = 0; i < VOLUME_TBL_NUM; i++)
            streamFileDefaultVolumeRateTbl[i] = 100;
        streamFileDefaultVolumeRateTbl[0] = VOLUME_TBL_START;
        streamFileDefaultVolumeRateTbl[VOLUME_TBL_NUM - 1] = VOLUME_TBL_END;
    }
    if (file != NULL)
        Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 727);

    VOLUME_DPL2_FILE *stageBgm = (VOLUME_DPL2_FILE *)FileReadAlloc(FILE_STBGM_DPL2_VRS, cMemory::HEAP_DEFAULT, NULL);
    if (stageBgm != NULL) {
        for (i = 0; i < STAGE_BGM_NUM; i++)
            stbgmDPL2DefaultVolumeRateTbl[i] = stageBgm->data[i].rate;
    } else {
        for (i = 0; i < STAGE_BGM_NUM; i++)
            stbgmDPL2DefaultVolumeRateTbl[i] = 100;
    }
    if (stageBgm != NULL)
        Memory.freeHeap(stageBgm, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 757);

    VOLUME_DPL2_FILE *bossBgm = (VOLUME_DPL2_FILE *)FileReadAlloc(FILE_BOSSBGM_DPL2_VRB, cMemory::HEAP_DEFAULT, NULL);
    if (bossBgm != NULL) {
        for (i = 0; i < BOSS_BGM_NUM; i++)
            bossbgmDPL2DefaultVolumeRateTbl[i] = bossBgm->data[i].rate;
    } else {
        for (i = 0; i < BOSS_BGM_NUM; i++)
            bossbgmDPL2DefaultVolumeRateTbl[i] = 100;
    }
    if (bossBgm != NULL)
        Memory.freeHeap(bossBgm, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 785);

    VOLUME_DPL2_FILE *idBgm = (VOLUME_DPL2_FILE *)FileReadAlloc(FILE_IDBGM_DPL2_VRI, cMemory::HEAP_DEFAULT, NULL);
    if (idBgm != NULL) {
        for (i = 0; i < ID_BGM_NUM; i++)
            idbgmDPL2DefaultVolumeRateTbl[i] = idBgm->data[i].rate;
    } else {
        for (i = 0; i < ID_BGM_NUM; i++)
            idbgmDPL2DefaultVolumeRateTbl[i] = 100;
    }
    if (idBgm != NULL)
        Memory.freeHeap(idBgm, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 813);

    for (i = 0; i < CHANNEL_NUM; i++) {
        ADXT_WORK *work = &Adx.stream[i];
        work->handle = ADXT_Create(2, work->buffer, STREAM_WORK_SIZE);
    }
}

/* Plays a stream in place of the current one with the same purpose, which fades out. */
cADX::ADXT_CHANNEL cADX::changeStream(ADXT_WORK_PURPOSE purpose, u32 no, u32 fadeOutTime, u32 fadeInTime, u32 flag, u32 volumeRate, f32 fadeOutRate, f32 fadeInRate)
{
    for (u32 i = 0; i < CHANNEL_NUM; i++) {
        if (isAlive((ADXT_CHANNEL)i) && stream[i].purpose == purpose)
            fadeSetStream((ADXT_CHANNEL)i, FADE_OUT, fadeOutTime, fadeOutRate);
    }
    ADXT_CHANNEL channel = getUsableStreamChannel();
    playStream(channel, no, purpose, flag, volumeRate);
    if (fadeInTime != 0)
        fadeSetStream(channel, FADE_IN, fadeInTime, fadeInRate);
    return channel;
}

cADX::ADXT_CHANNEL cADX::getUsableStreamChannel()
{
    for (u32 i = 0; i < CHANNEL_NUM; i++) {
        if (!isAlive((ADXT_CHANNEL)i))
            return (ADXT_CHANNEL)i;
    }
    for (u32 i = 0; i < CHANNEL_NUM; i++) {
        if (stream[i].purpose == PURPOSE_FADE_OUT)
            return (ADXT_CHANNEL)i;
    }
    return (ADXT_CHANNEL)0;
}

void cADX::playStream(ADXT_CHANNEL channel, u32 no, ADXT_WORK_PURPOSE purpose, u32 flag, int volumeRate)
{
    stopStream(channel);

    ADXT_WORK *work = &Adx.stream[channel];
    work->adxt = work->handle;
    work->volumeRate = volumeRate;
    work->defaultVolumeRate = getStreamFileDefaultVolumeRate(no, 0);
    work->fileNo = no;
    if (flag & FLAG_PAUSE)
        ADXT_Pause(work->adxt, 1);
    else
        ADXT_Pause(work->adxt, 0);
    work->flag = flag;
    work->purpose = purpose;
    ADXT_StartAfs(work->adxt, AFS_LINK_DATA_02, no);
    work->fadeKind = FADE_NONE;
    updateVolumeStream();
    Game.RecordMusicGalleryData(no);
}

void cADX::stopStream(ADXT_CHANNEL channel)
{
    ADXT_WORK *work = &Adx.stream[channel];

    if (isAlive(channel)) {
        ADXT_Pause(work->adxt, 0);
        ADXT_Stop(work->adxt);
        initAdxtWork(channel);
    }
}

void cADX::stopStreamSetPurpose(ADXT_WORK_PURPOSE purpose)
{
    for (u32 i = 0; i < CHANNEL_NUM; i++) {
        if (isAlive((ADXT_CHANNEL)i) && stream[i].purpose == purpose)
            stopStream((ADXT_CHANNEL)i);
    }
}

void cADX::pauseStream(ADXT_CHANNEL channel, u32 on)
{
    ADXT_WORK *work = &stream[channel];

    if (isAlive(channel)) {
        if (on == 1)
            ADXT_Pause(work->adxt, 1);
        else
            ADXT_Pause(work->adxt, 0);
    }
}

void cADX::pauseStreamSetPurpose(ADXT_WORK_PURPOSE purpose, u32 on)
{
    for (u32 i = 0; i < CHANNEL_NUM; i++) {
        if (isAlive((ADXT_CHANNEL)i) && stream[i].purpose == purpose)
            pauseStream((ADXT_CHANNEL)i, on);
    }
}

void cADX::fadeSetStream(ADXT_CHANNEL channel, ADXT_FADE_KIND kind, u32 time, f32 rate)
{
    if (isAlive(channel)) {
        ADXT_WORK *work = &stream[channel];
        work->fadeKind = kind;
        work->fadeTime = time;
        work->fadeRate = rate;
        work->fadeStartRate = rate;
        if (kind == FADE_IN) {
            if (rate == -1.0f) {
                work->fadeRate = 0.0f;
                work->fadeStartRate = 0.0f;
            }
        } else if (kind == FADE_OUT) {
            if (rate == -1.0f) {
                work->fadeRate = 100.0f;
                work->fadeStartRate = 100.0f;
            }
            work->purpose = PURPOSE_FADE_OUT;
        }
    }
}

void cADX::stopAllStream()
{
    for (u32 i = 0; i < CHANNEL_NUM; i++)
        stopStream((ADXT_CHANNEL)i);
}

int cADX::getStreamStatus(ADXT_CHANNEL channel)
{
    ADXT_WORK *work = &Adx.stream[channel];

    if (!isAlive(channel))
        return STATUS_DEAD;
    switch (ADXT_GetStat(work->adxt)) {
    case ADXT_STAT_STOP:
        return STATUS_STOP;
    case ADXT_STAT_DECINFO:
        return STATUS_DECINFO;
    case ADXT_STAT_PREP:
        return STATUS_PREP;
    case ADXT_STAT_PLAYING:
        if (ADXT_GetStatPause(work->adxt) == 1)
            return STATUS_PAUSE;
        return STATUS_PLAYING;
    case ADXT_STAT_DECEND:
        return STATUS_DECEND;
    case ADXT_STAT_PLAYEND:
        return STATUS_PLAYEND;
    case ADXT_STAT_ERROR:
    default:
        return STATUS_ERROR;
    }
}

void cADX::setMasterVolumeRateStream(int rate)
{
    masterVolumeRate = rate;
    updateVolumeStream();
}

void cADX::setUserVolumeRateStream(int rate)
{
    userVolumeRate = rate;
    updateVolumeStream();
}

void cADX::setUserVolumeRateVoice(int rate)
{
    userVoiceRate = rate;
    updateVolumeStream();
}

void cADX::setChannelVolumeRateStream(ADXT_CHANNEL channel, int rate)
{
    stream[channel].volumeRate = rate;
    updateVolumeStream();
}

void cADX::updateVolumeStream()
{
    /* the volume of the library in tenths of a decibel, for 0 to 127 */
    static s16 outVolumeTbl[] = {
        -999, -361, -326, -301, -281, -265, -252, -240, -230, -221, -213, -205, -198, -192, -186, -180,
        -175, -170, -165, -161, -156, -152, -149, -145, -141, -138, -135, -132, -128, -126, -123, -120,
        -117, -115, -112, -110, -107, -105, -103, -101, -98, -96, -94, -92, -90, -88, -87, -85,
        -83, -81, -79, -78, -76, -74, -73, -71, -70, -68, -67, -65, -64, -62, -61, -60,
        -58, -57, -56, -54, -53, -52, -51, -49, -48, -47, -46, -45, -44, -43, -41, -40,
        -39, -38, -37, -36, -35, -34, -33, -32, -31, -30, -29, -28, -27, -26, -25, -24,
        -24, -23, -22, -21, -20, -19, -18, -18, -17, -16, -15, -14, -13, -13, -12, -11,
        -10, -10, -9, -8, -7, -7, -6, -5, -4, -4, -3, -2, -2, -1, 0, 0,
    };
    f32 master = masterVolumeRate;

    for (int i = 0; i < CHANNEL_NUM; i++) {
        f32 user;
        if (stream[i].flag & FLAG_VOICE)
            user = userVoiceRate;
        else
            user = userVolumeRate;
        if (isAlive((ADXT_CHANNEL)i)) {
            f32 channelRate = stream[i].volumeRate;
            f32 fileRate = stream[i].defaultVolumeRate;
            f32 fade = 100.0f;
            if (stream[i].fadeKind != FADE_NONE)
                fade = stream[i].fadeRate;
            f32 volume = (master / 100.0f) * (user / 100.0f) * (channelRate / 100.0f) * (fileRate / 100.0f) * (fade / 100.0f) + 0.0001f;
            nowVolumeRate[i] = (int)(volume * 100.0f);
            int outVolume = outVolumeTbl[(u32)(volume * OUT_VOLUME_MAX)];
            ADXT_SetOutVol(stream[i].adxt, outVolume);
        }
    }
}

int cADX::isAlive(ADXT_CHANNEL channel)
{
    return stream[channel].adxt != ADXT_DEAD;
}

int cADX::getStreamFileDefaultVolumeRate(u32 no, u32 unused)
{
    int rate = streamFileDefaultVolumeRateTbl[no - 1];

    if (SoundManager.getOutputType() == cSoundManager::OUTPUT_DPL2) {
        if (no - STAGE_BGM_FIRST < STAGE_BGM_NUM)
            rate = stbgmDPL2DefaultVolumeRateTbl[no - STAGE_BGM_FIRST];
        else if (no - BOSS_BGM_FIRST < BOSS_BGM_NUM)
            rate = bossbgmDPL2DefaultVolumeRateTbl[no - BOSS_BGM_FIRST];
        else if (no - ID_BGM_FIRST < ID_BGM_NUM)
            rate = idbgmDPL2DefaultVolumeRateTbl[no - ID_BGM_FIRST];
    }
    return rate;
}

void cADX::setStreamFileDefaultVolumeRate(u32 no, int rate)
{
    streamFileDefaultVolumeRateTbl[no - 1] = rate;
    for (u32 i = 0; i < CHANNEL_NUM; i++) {
        if (stream[i].fileNo == no)
            stream[i].defaultVolumeRate = rate;
    }
}

void cADX::setADXOutputMono(u32 on)
{
    outputMono = on;
    ADXT_SetOutputMono(on);
}

int cADX::getADXOutputMono()
{
    return outputMono;
}

cADX::ADXT_CHANNEL cADX::getChannelByPurpose(ADXT_WORK_PURPOSE purpose)
{
    for (u32 i = 0; i < CHANNEL_NUM; i++) {
        if (isAlive((ADXT_CHANNEL)i) && stream[i].purpose == purpose)
            return (ADXT_CHANNEL)i;
    }
    return CHANNEL_NONE;
}

cADX::ADXT_WORK_PURPOSE cADX::getPurposeByChannel(ADXT_CHANNEL channel)
{
    return stream[channel].purpose;
}

f32 cADX::getFadeVolumeRate(ADXT_CHANNEL channel)
{
    f32 rate = -1.0f;

    if (stream[channel].fadeKind != FADE_NONE)
        rate = stream[channel].fadeRate;
    return rate;
}

void cADX::dispDebugInfo()
{
}
