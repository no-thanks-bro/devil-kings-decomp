/* The sound library, as the game calls it: every function hands its work on to the file that does it. */
#include "cse_.h"
#include "cselib.h"
#include "eflSifRpc.h"
#include "emlMemMap.h"
#include "emlPhd.h"
#include "emlRpcQueue.h"
#include "emlSe.h"
#include "emlSystem.h"
#include "emlTsb.h"
#include "libc.h"
#include "stdarg.h"

#define SOURCE_FILE "D:/muhon/prog/CSE/cse_.c"

/* What the I/O processor is asked */
enum
{
    GET_TRANS_STATUS = 0x20000000,
    GET_VOICE_STATUS = 0x20000001,
    SEND_BD = 0x30000000
};

/* The transfers to the sound memory that the I/O processor still has to do */
typedef struct TRANS_STATUS
{
    RPC_HEAD head;
    u8 sending;    /* 0x8 */
    u8 waiting;    /* 0x9 */
    u8 received;   /* 0xA */
    u8 mbx_remain; /* 0xB */
} TRANS_STATUS;

typedef struct TRANSFER_REQUEST
{
    RPC_HEAD head;
    const void *data; /* 0x08 */
    u32 addr;         /* 0x0C */
    u32 size;         /* 0x10 */
} TRANSFER_REQUEST;

static struct
{
    u8 initialized;
    u32 count;            /* 0x04: calls of cseExecServer() */
    u32 bd_id[BANK_MAX];  /* 0x08: which sounds are in a bank; 0xFFFFFFFF = none */
} work = { 0 };

int cseInitSoundEngine(int mode)
{
    u32 i;

    flSifRpcInit();
    mlRpcQueueInit();
    mlSysInitSoundEngine(mode);
    mlTsbInit();
    work.initialized = 1;
    work.count = 0;
    for (i = 0; i < BANK_MAX; i++) {
        work.bd_id[i] = 0xFFFFFFFF;
    }
    return 0;
}

u8 cseIsInitialize()
{
    return work.initialized;
}

int cseExecServer()
{
    mlTsbExecServer();
    mlRpcQueueSend();
    work.count++;
    return 0;
}

/* mode 0: everything, 1: without what is being sent */
int cseCheckVTransStatus(int mode)
{
    RPC_HEAD request;
    TRANS_STATUS *reply;
    u32 status = 0;

    request.command = GET_TRANS_STATUS;
    reply = flSifRpcSend(RPC_STATUS, &request, sizeof(request));
    if (mlRpcQueueGetNumVtransReq()) {
        status |= TRANS_QUEUED;
    }
    if (reply->received) {
        status |= TRANS_RECEIVED;
    }
    if (reply->waiting) {
        status |= TRANS_WAITING;
    }
    if (reply->sending) {
        status |= TRANS_SENDING;
    }
    switch (mode) {
    case 0:
        if (status != 0) {
            status |= TRANS_BUSY;
        }
        break;
    case 1:
        if ((status & (TRANS_QUEUED | TRANS_RECEIVED | TRANS_WAITING)) == 0) {
            status = 0;
        } else {
            status |= TRANS_BUSY;
        }
        break;
    default:
        scePrintf("[C.S.E] Unknown parameter in cseCheckVtransStatus().\n");
        CSE_ASSERT(0, 0xD2);
        break;
    }
    return status;
}

int cseCheckDmaRemain()
{
    RPC_HEAD request;
    TRANS_STATUS *reply;

    request.command = GET_TRANS_STATUS;
    reply = flSifRpcSend(RPC_STATUS, &request, sizeof(request));
    return reply->received;
}

int cseCheckMbxRemain()
{
    RPC_HEAD request;
    TRANS_STATUS *reply;
    int queued;

    queued = mlRpcQueueGetNumVtransReq();
    request.command = GET_TRANS_STATUS;
    reply = flSifRpcSend(RPC_STATUS, &request, sizeof(request));
    return reply->mbx_remain - queued;
}

void *cseCheckVoiceStatus()
{
    RPC_HEAD request;

    request.command = GET_VOICE_STATUS;
    return flSifRpcSend(RPC_STATUS, &request, sizeof(request));
}

void *cseGetThreadStatus(u32 kind, void *data, u32 size)
{
    return flSifRpcSend(kind, data, size);
}

int cseMemMapInit(const void *map)
{
    return mlMemMapInit(map);
}

int cseMemMapChgPage(u32 page)
{
    return mlMemMapChgPage(page);
}

u32 cseMemMapGetCurrPage()
{
    return mlMemMapGetCurrPage();
}

u32 cseMemMapGetBankAddr(u32 bank)
{
    return mlMemMapGetBankAddr(bank);
}

u32 cseMemMapGetBankSize(u32 bank)
{
    return mlMemMapGetBankSize(bank);
}

int cseMemMapSetPhdAddr(u32 bank, const void *phd)
{
    return mlMemMapSetPhdAddr(bank, phd);
}

const void *cseMemMapGetPhdAddr(u32 bank)
{
    return mlMemMapGetPhdAddr(bank);
}

int cseTsbRegistExtraFunc(TSB_EXTRA_FUNC func)
{
    return mlTsbRegistExtraFunc(func);
}

int cseTsbSetBankAddr(int bank, const void *tsb)
{
    return mlTsbSetBankAddr(bank, tsb);
}

const void *cseTsbGetBankAddr(int bank)
{
    return mlTsbGetBankAddr(bank);
}

TSB_DATA *cseTsbGetDataAddr(u32 bank, u32 no)
{
    return mlTsbGetDataAddr(bank, no);
}

/* Copies the sounds of a bank into the sound memory, unless they are already there */
int cseSendBd2SpuWithId(const void *bd, u32 size, int bank, u32 id)
{
    TRANSFER_REQUEST request;

    memset(&request, 0, sizeof(request));
    bank &= 0xF;
    if (work.bd_id[bank] != id) {
        work.bd_id[bank] = id;
        request.head.command = SEND_BD;
        request.data = bd;
        request.addr = mlMemMapGetBankAddr(bank);
        request.size = size;
        mlRpcQueueSetData(RPC_TRANSFER, &request, sizeof(request));
    }
    return 0;
}

int cseSendBd2Spu(const void *bd, u32 size, u32 addr)
{
    return mlSeSendBd2Spu(bd, addr, size);
}

u32 cseGetIdStoredBd(int bank)
{
    return work.bd_id[bank & 0xF];
}

int cseGetBdSize(const void *phd)
{
    return GetBdSize(phd);
}

/* Not in use: PhdMerge() of PhdMerge.cpp does it */
int csePhdMerge(void *out, void **phd, u32 num)
{
    return 0;
}

/* Does what the table says for a sound. After `num` follow as many pairs of a TSB_ARG_... and its value. */
int cseTsbRequest(u16 bank, u16 no, int num, ...)
{
    int request[TSB_ARG_MAX]; /* a TSB_REQUEST */
    va_list args;
    int kind;
    int value;
    int i;

    memset(request, 0, sizeof(request));
    request[TSB_ARG_VOL_RATE] = 100;
    va_start(args, num);
    for (i = 0; i < num; i++) {
        kind = va_arg(args, int);
        value = va_arg(args, int);
        switch (kind) {
        case TSB_ARG_PROG:
        case TSB_ARG_NOTE:
        case TSB_ARG_ID1:
        case TSB_ARG_ID2:
        case TSB_ARG_PRIORITY:
        case TSB_ARG_VOL:
        case TSB_ARG_PAN:
        case TSB_ARG_PITCH:
        case TSB_ARG_FIELD_0X20:
        case TSB_ARG_FIELD_0X24:
            request[kind] += value;
            break;
        case TSB_ARG_VOL_RATE:
            request[TSB_ARG_VOL_RATE] = request[TSB_ARG_VOL_RATE] * value / 100;
            break;
        case TSB_ARG_ATTR:
            request[TSB_ARG_ATTR] = value;
            break;
        }
    }
    va_end(args);
    return mlTsbRequest(bank, no, (TSB_REQUEST *)request);
}

int cseSysSetEffect(int core, int mode, s16 depth, u8 delay, u8 feedback)
{
    return mlSeSetEffect(core, mode, depth, delay, feedback);
}

int cseSysSetMMIX(int core, u16 mix)
{
    return mlSeSetMMIX(core, mix);
}

int cseSysSetMono(int mono)
{
    return mlSysSetMono(mono);
}

int cseSysSetMasterVolume(int volume)
{
    return mlSysSetMasterVolume(volume);
}

int cseSysSetBankVolume(int bank, int volume)
{
    return mlSysSetBankVolume(bank, volume);
}

int cseSysSetMasterFade(int volume, int time)
{
    return mlSysSetMasterFade(volume, time);
}

int cseSysSetBankFade(int bank, int volume, int time)
{
    return mlSysSetBankFade(bank, volume, time);
}

int cseSysResetMasterFade()
{
    return mlSysResetMasterFade();
}

int cseSysResetBankFade(int bank)
{
    return mlSysResetBankFade(bank);
}

int cseSeStopAll()
{
    mlTsbStopAll();
    mlSeStopAll();
    return 0;
}

int cseSeKeyoffAll()
{
    return mlSeKeyoffAll();
}

int cseSeStopBankAll(int bank)
{
    return mlSeStopBankAll(bank);
}

int cseSeKeyoffBankAll(int bank)
{
    return mlSeKeyoffBankAll(bank);
}

int cseSeStopGlobalAll()
{
    return mlSeStopGlobalAll();
}

int cseSeKeyoffGlobalAll()
{
    return mlSeKeyoffGlobalAll();
}

int cseSeStop(SE_PARAM *se)
{
    return mlSeStop(se);
}

int cseSeKeyoff(SE_PARAM *se)
{
    return mlSeKeyoff(se);
}
