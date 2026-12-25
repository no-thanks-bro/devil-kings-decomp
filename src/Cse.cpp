/* A class around the sound library cse_.c. */
#include "Cse.h"
#include "cse_.h"
#include "eflSifRpc.h"
#include "emlSe.h"
#include "emlSystem.h"

CCse Cse;

CCse::CCse()
{
    sound_mode = CSE_SD_STEREO;
}

CCse::~CCse()
{
}

void CCse::IopModuleLoad()
{
}

void CCse::IopModuleLoadMem(void *)
{
}

void CCse::Init()
{
    cseInitSoundEngine(0);
    mlSysSetMono(0);
}

void CCse::Finish()
{
}

void CCse::Server()
{
    cseExecServer();
}

void CCse::RegistExtraFunc(void *func)
{
    cseTsbRegistExtraFunc((TSB_EXTRA_FUNC)func);
}

void CCse::SetSoundMode(u32 mode)
{
    switch (mode) {
    case CSE_SD_MONO:
        sound_mode = CSE_SD_MONO;
        mlSysSetMono(1);
        break;
    case CSE_SD_STEREO:
        sound_mode = CSE_SD_STEREO;
        mlSysSetMono(0);
        break;
    case CSE_SD_SURROUND:
        sound_mode = CSE_SD_SURROUND;
        mlSysSetMono(0);
        break;
    }
}

u32 CCse::GetSoundMode()
{
    return sound_mode;
}

void CCse::SetMasterVolume(u32 volume)
{
    mlSysSetMasterVolume(volume);
}

int CCse::SeRequest(u32 bank, u32 no)
{
    return cseTsbRequest(bank, no, 0);
}

int CCse::SeReqPrg(u32 bank, u32 no, u32 prog)
{
    return cseTsbRequest(bank, no, 1, TSB_ARG_PROG, prog);
}

void CCse::RegistMemMap(const void *map)
{
    cseMemMapInit(map);
}

void CCse::MemMapChangePage(u32 page)
{
    cseMemMapChgPage(page);
}

u32 CCse::MemMapGetPage()
{
    return cseMemMapGetCurrPage();
}

u32 CCse::MemMapGetBankAddr(u32 bank)
{
    return cseMemMapGetBankAddr(bank);
}

u32 CCse::MemMapGetBankSize(u32 bank)
{
    return cseMemMapGetBankSize(bank);
}

void CCse::RegistPhd(u32 bank, const void *phd)
{
    cseMemMapSetPhdAddr(bank, phd);
}

void CCse::RegistTsb(u32 bank, const void *tsb)
{
    cseTsbSetBankAddr(bank, tsb);
}

void *CCse::GetTsbDataAddr(u32 bank, u32 no)
{
    return cseTsbGetDataAddr(bank, no);
}

int CCse::SendBd(u32 bank, const void *bd, u32 size, u32 offset)
{
    u32 addr = cseMemMapGetBankAddr(bank) + offset;

    return cseSendBd2Spu(bd, size, addr);
}

u32 CCse::GetVTransStatus(u32 mode)
{
    return cseCheckVTransStatus(mode);
}

void *CCse::GetVoiceStatus()
{
    return cseCheckVoiceStatus();
}

void *CCse::GetThreadStatus()
{
    RPC_HEAD request;

    request.command = GET_THREAD_STATUS;
    return cseGetThreadStatus(RPC_THREAD, &request, 0x20);
}

u8 CCse::IsInitialize()
{
    return cseIsInitialize();
}

void CCse::SetEffect(int core, int mode, s16 depth, u8 delay, u8 feedback)
{
    mlSeSetEffect(core, mode, depth, delay, feedback);
}

void CCse::ResetEffect(int core)
{
    mlSeSetEffect(core, 0, 0, 0, 0);
}

void CCse::SetMMIX(int core, u16 mix)
{
    mlSeSetMMIX(core, mix);
}

int CCse::GetBdSize(void *phd)
{
    return cseGetBdSize(phd);
}

int CCse::PhdMerge(void *out, void **phd, u32 num)
{
    return csePhdMerge(out, phd, num);
}

void CCse::SetMasterFade(int volume, int time)
{
    mlSysSetMasterFade(volume, time);
}

void CCse::ResetMasterFade()
{
    mlSysResetMasterFade();
}

void CCse::SetBankFade(int bank, int volume, int time)
{
    mlSysSetBankFade(bank, volume, time);
}

void CCse::ResetBankFade(u32 bank)
{
    mlSysResetBankFade(bank);
}
