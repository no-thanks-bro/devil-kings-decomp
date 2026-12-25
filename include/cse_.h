#ifndef CSE__H
#define CSE__H

#include "eflSifRpc.h"
#include "emlSe.h"
#include "emlTsb.h"
#include "types.h"

/* The interface of the sound library */

/* The values that a caller of cseTsbRequest() can add to those of the table: the members of TSB_REQUEST */
enum
{
    TSB_ARG_PROG,
    TSB_ARG_NOTE,
    TSB_ARG_ID1,
    TSB_ARG_ID2,
    TSB_ARG_PRIORITY,
    TSB_ARG_VOL,
    TSB_ARG_PAN,
    TSB_ARG_PITCH,
    TSB_ARG_PLAY_TIME,
    TSB_ARG_VOICE_MAX,
    TSB_ARG_VOL_RATE, /* in percent */
    TSB_ARG_ATTR,
    TSB_ARG_MAX
};

/* Return value of cseCheckVTransStatus(): 0 = nothing to do, otherwise TRANS_BUSY and the pending work */
enum
{
    TRANS_QUEUED = 0x1,     /* not sent yet */
    TRANS_RECEIVED = 0x10,  /* the I/O processor has received it, */
    TRANS_WAITING = 0x100,
    TRANS_SENDING = 0x1000, /* and is copying it */
    TRANS_BUSY = 0x80000000
};

#ifdef __cplusplus
extern "C" {
#endif
int cseInitSoundEngine(int mode);
u8 cseIsInitialize();
int cseExecServer();
int cseCheckVTransStatus(int mode);
int cseCheckDmaRemain();
int cseCheckMbxRemain();
void *cseCheckVoiceStatus();
void *cseGetThreadStatus(u32 kind, void *data, u32 size);

int cseMemMapInit(const void *map);
int cseMemMapChgPage(u32 page);
u32 cseMemMapGetCurrPage();
u32 cseMemMapGetBankAddr(u32 bank);
u32 cseMemMapGetBankSize(u32 bank);
int cseMemMapSetPhdAddr(u32 bank, const void *phd);
const void *cseMemMapGetPhdAddr(u32 bank);

int cseTsbRegistExtraFunc(TSB_EXTRA_FUNC func);
int cseTsbSetBankAddr(int bank, const void *tsb);
const void *cseTsbGetBankAddr(int bank);
TSB_DATA *cseTsbGetDataAddr(u32 bank, u32 no);

int cseSendBd2SpuWithId(const void *bd, u32 size, int bank, u32 id);
int cseSendBd2Spu(const void *bd, u32 size, u32 addr);
u32 cseGetIdStoredBd(int bank);
int cseGetBdSize(const void *phd);
int csePhdMerge(void *out, void **phd, u32 num);

int cseTsbRequest(u16 bank, u16 no, int num, ...);

int cseSysSetEffect(int core, int mode, s16 depth, u8 delay, u8 feedback);
int cseSysSetMMIX(int core, u16 mix);
int cseSysSetMono(int mono);
int cseSysSetMasterVolume(int volume);
int cseSysSetBankVolume(int bank, int volume);
int cseSysSetMasterFade(int volume, int time);
int cseSysSetBankFade(int bank, int volume, int time);
int cseSysResetMasterFade();
int cseSysResetBankFade(int bank);

int cseSeStopAll();
int cseSeKeyoffAll();
int cseSeStopBankAll(int bank);
int cseSeKeyoffBankAll(int bank);
int cseSeStopGlobalAll();
int cseSeKeyoffGlobalAll();
int cseSeStop(SE_PARAM *se);
int cseSeKeyoff(SE_PARAM *se);
#ifdef __cplusplus
}
#endif

#endif
