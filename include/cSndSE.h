#ifndef CSNDSE_H
#define CSNDSE_H

#include "types.h"
#include "Cse.h"
#include "CseDmc.h"

/* The sound effects of the game: the sound banks in the memory of the sound chip, their volume, the reverb. */
class cSndSE
{
public:
    enum
    {
        BANK_NUM = CCseDmc::BANK_NUM,
        FILE_NONE = 6566,            /* cADX::LINK_DATA_FILE_NUM */
        FILE_PHD_NEXT = 0x7FFFFFFF,  /* bankLoadRequest(): the file after the BD file */
        FILE_TSB_NEXT = 0x7FFFFFFE,  /* the file after that one */
        SPU_MEMORY_SIZE = 0x200000
    };

    /* step: the progress of loading a bank */
    enum
    {
        STEP_START = 0,
        STEP_LOAD = 1,
        STEP_WAIT = 2 /* waits for the transfer to the sound chip */
    };

    /* the mode of a reverb */
    enum SND_TYPE
    {
        SND_TYPE_OFF = 0,
        SND_TYPE_ROOM = 1,
        SND_TYPE_STUDIO_A = 2,
        SND_TYPE_STUDIO_B = 3,
        SND_TYPE_STUDIO_C = 4,
        SND_TYPE_HALL = 5,
        SND_TYPE_NUM = 6
    };

    /* the layout of the sound chip memory, in the format of CCse::RegistMemMap() */
    struct SPU_MAP
    {
        char magic[8];          /* 0x00: "SPUMAPDT" */
        u32 pageNum;            /* 0x08: number of divisions of the memory, always 1 here */
        int field_0x0c;         /* 0x0C: only set to 0 */
        u32 bankSize[BANK_NUM]; /* 0x10: size of the BD file, 0 = empty */
    };

    /* the files of a bank */
    struct BANK_DATA
    {
        u32 bdFileNo;  /* 0x0: the sound data; FILE_NONE = the bank is free */
        u32 phdFileNo; /* 0x4 */
        u32 tsbFileNo; /* 0x8 */
        u32 isLoaded;  /* 0xC */
    };

    cSndSE();
    virtual ~cSndSE();
    void init();
    void main();
    /* Returns the bank that loadSoundData() will load the files into. */
    u32 bankLoadRequest(u32 bdFileNo, u32 phdFileNo, u32 tsbFileNo);
    void resetBankLoadRequest();
    int getBankNoFromBDFilecode(u32 fileNo);
    /* bd, phd, tsb: receive the address of the file, may be NULL. */
    void loadBankData(u32 bankNo, u32 bdFileNo, u8 **bd, u32 phdFileNo, u8 **phd, u32 tsbFileNo, u8 **tsb);
    void dispBankLoadInfo();
    int isFinishedLoadSPU();
    /* Called repeatedly until it returns 1. */
    int loadSoundData();
    void seReq2D(u32 bankNo, u32 no, int kind);
    void seReq3D(u32 bankNo, u32 no, f32 *pos, u32 prog, u32 id1, u32 id2, int low);
    void setMasterVolumeRateSE(int rate);
    void setUserVolumeRateSE(int rate);
    void updateVolumeSE();
    SndEffectAttr getRoomSndFX(u16 no);
    void setReverb(SndEffectAttr attr);
    void resetReverb();
    void clearFxAttr(SndEffectAttr &attr);
    SndEffectAttr getNowSetSndFX();
    u32 getUseMemoryOfSPUforSndFX(u32 type);
    void checkSPUMemory();
    void setSoundMode(CSE_SD_MODE mode);
    u32 getSoundMode();
    void setBankVolume(u32 bankNo, int volume);
    BANK_DATA *get_bankData(u32 bankNo) { return &bankData[bankNo]; }
    int get_masterVolumeRateSE() { return masterVolumeRate; }
    int get_userVolumeRateSE() { return userVolumeRate; }
    int get_nowVolumeRateSE() { return nowVolumeRate; }

    SPU_MAP spuMap;               /* 0x000 */
    int sndType[SND_TYPE_NUM];    /* 0x050: SND_TYPE_OFF ... in order; never read */
    int isInit;                   /* 0x068 */
    int masterVolumeRate;         /* 0x06C: in percent */
    int userVolumeRate;           /* 0x070: the setting of the player, in percent */
    int nowVolumeRate;            /* 0x074: product of both rates */
    BANK_DATA bankData[BANK_NUM]; /* 0x078 */
    SndEffectAttr fxAttr;         /* 0x178: the current reverb */
    /* 0x17C: virtual table */
    /* size 0x180 */
};

extern cSndSE SndSE;

extern const char *SndFxTypeNameTbl[cSndSE::SND_TYPE_NUM];

#endif
