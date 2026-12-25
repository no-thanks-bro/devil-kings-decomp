#ifndef CSE_H
#define CSE_H

#include "types.h"

enum CSE_SD_MODE
{
    CSE_SD_MONO,
    CSE_SD_STEREO,
    CSE_SD_SURROUND
};

/* Wrapper class for the sound library. Volumes range from 0 to 127. */
class CCse
{
public:
    CCse();
    ~CCse();

    void IopModuleLoad();
    void IopModuleLoadMem(void *);
    void Init();
    void Finish();
    void Server();
    void RegistExtraFunc(void *func);

    void SetSoundMode(u32 mode);
    u32 GetSoundMode();
    void SetMasterVolume(u32 volume);

    int SeRequest(u32 bank, u32 no);
    int SeReqPrg(u32 bank, u32 no, u32 prog);

    void RegistMemMap(const void *map);
    void MemMapChangePage(u32 page);
    u32 MemMapGetPage();
    u32 MemMapGetBankAddr(u32 bank);
    u32 MemMapGetBankSize(u32 bank);
    void RegistPhd(u32 bank, const void *phd);
    void RegistTsb(u32 bank, const void *tsb);
    void *GetTsbDataAddr(u32 bank, u32 no);
    int SendBd(u32 bank, const void *bd, u32 size, u32 offset);

    u32 GetVTransStatus(u32 mode);
    void *GetVoiceStatus();
    void *GetThreadStatus();
    u8 IsInitialize();

    void SetEffect(int core, int mode, s16 depth, u8 delay, u8 feedback);
    void ResetEffect(int core);
    void SetMMIX(int core, u16 mix);
    int GetBdSize(void *phd);
    int PhdMerge(void *out, void **phd, u32 num);

    void SetMasterFade(int volume, int time);
    void ResetMasterFade();
    void SetBankFade(int bank, int volume, int time);
    void ResetBankFade(u32 bank);

protected:
    u32 sound_mode; /* 0x0: CSE_SD_MODE */
};

extern CCse Cse;

#endif
