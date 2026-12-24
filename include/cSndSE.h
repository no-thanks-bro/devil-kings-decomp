#ifndef CSNDSE_H
#define CSNDSE_H

#include "types.h"
#include "Cse.h"
#include "CseDmc.h"

/* The sound effects of the game. */
class cSndSE
{
public:
    cSndSE();
    virtual ~cSndSE();
    void init();
    void main();
    u32 bankLoadRequest(u32 fileNo, u32 a, u32 b);
    void resetBankLoadRequest();
    int getBankNoFromBDFilecode(u32);
    void loadBankData(u32, u32, u8 **, u32, u8 **, u32, u8 **);
    void dispBankLoadInfo();
    int isFinishedLoadSPU();
    int loadSoundData();
    void seReq2D(u32 bankNo, u32 no, int kind);
    void seReq3D(u32 bankNo, u32 no, f32 *pos, u32 a, u32 b, u32 c, int kind);
    void setMasterVolumeRateSE(int); /* return type ? */
    void setUserVolumeRateSE(int rate);
    void updateVolumeSE();
    SndEffectAttr getRoomSndFX(u16 no);
    void setReverb(SndEffectAttr);
    void resetReverb();
    void clearFxAttr(SndEffectAttr &);
    int getNowSetSndFX();
    int getUseMemoryOfSPUforSndFX(u32);
    void checkSPUMemory(); /* return type ? */
    void setSoundMode(CSE_SD_MODE);
    void getSoundMode(); /* return type ? */
    void setBankVolume(u32 bankNo, int volume);
    inline cSndSE *get_bankData(u32); /* inline, not written yet */
    inline int get_masterVolumeRateSE(); /* inline, not written yet */
    int get_userVolumeRateSE() { return userVolumeRate; }
    int get_nowVolumeRateSE() { return nowVolumeRateSE; }

    u8 field_0x00;             /* 0x000 ? */
    u8 field_0x01;             /* 0x001 ? */
    u8 field_0x02;             /* 0x002 ? */
    u8 field_0x03;             /* 0x003 ? */
    u8 field_0x04;             /* 0x004 ? */
    u8 field_0x05;             /* 0x005 ? */
    u8 field_0x06;             /* 0x006 ? */
    u8 field_0x07;             /* 0x007 ? */
    int field_0x08;            /* 0x008 */
    int field_0x0c;            /* 0x00C */
    int field_0x10;            /* 0x010 */
    int field_0x14[14];        /* 0x014 */
    int field_0x4c;            /* 0x04C ? */
    int field_0x50;            /* 0x050 ? */
    int field_0x54;            /* 0x054 ? */
    int field_0x58;            /* 0x058 ? */
    int field_0x5c;            /* 0x05C ? */
    int field_0x60;            /* 0x060 ? */
    int field_0x64;            /* 0x064 ? */
    int field_0x68;            /* 0x068 */
    f32 masterVolumeRateSE;    /* 0x06C ? */
    int userVolumeRate;        /* 0x070: in percent */
    int nowVolumeRateSE;       /* 0x074 ? */
    int field_0x78;            /* 0x078 */
    int field_0x7c;            /* 0x07C ? */
    int field_0x80;            /* 0x080 ? */
    int field_0x84;            /* 0x084 */
    int field_0x88;            /* 0x088 */
    int field_0x8c;            /* 0x08C ? */
    int field_0x90;            /* 0x090 ? */
    u8 field_0x94[224];        /* 0x094 ?: 14 of 0x10 bytes, int first in each */
    u8 field_0x174[0x4];       /* 0x174 */
    SndEffectAttr field_0x178; /* 0x178 */
    /* 0x17C: virtual table */
    /* size 0x180 */
};

extern cSndSE SndSE;

extern u8 SndFxTypeNameTbl[0x38]; /* 0x2AE0B8 ? */

#endif
