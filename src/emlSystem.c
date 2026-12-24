#include "emlSystem.h"
#include "cselib.h"
#include "eflSifRpc.h"
#include "emlRpcQueue.h"
#include "libc.h"

enum { BANK_ALL = 0xFF };

/* What the I/O processor is asked to do */
enum
{
    SYS_MONO = 0x10000009,
    SYS_VOLUME = 0x1000000A,
    SYS_FADE = 0x1000000B,
    SYS_RESET_FADE = 0x1000000C
};

/* The requests */
typedef struct INIT_REQUEST
{
    RPC_HEAD head;
    int mode; /* 0x8 */
} INIT_REQUEST;

typedef struct MONO_REQUEST
{
    RPC_HEAD head;
    u8 mono; /* 0x8 */
    u8 field_0x9[3];
} MONO_REQUEST;

typedef struct VOLUME_REQUEST
{
    RPC_HEAD head;
    u8 bank;   /* 0x8 */
    u8 volume; /* 0x9 */
    u8 field_0xa[2];
} VOLUME_REQUEST;

typedef struct FADE_REQUEST
{
    RPC_HEAD head;
    u8 bank;   /* 0x08 */
    int time;  /* 0x0C */
    u8 volume; /* 0x10 */
} FADE_REQUEST;

typedef struct RESET_REQUEST
{
    RPC_HEAD head;
    u8 bank; /* 0x8 */
    u8 field_0x9[3];
} RESET_REQUEST;

int mlSysInitSoundEngine(int mode)
{
    INIT_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.mode = mode;
    flSifRpcSend(RPC_INIT, &request, sizeof(request));
    return 0;
}

int mlSysSetMono(int mono)
{
    MONO_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SYS_MONO;
    request.mono = mono & 1;
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}

int mlSysSetMasterVolume(int volume)
{
    return mlSysSetBankVolume(BANK_ALL, volume);
}

int mlSysSetBankVolume(int bank, int volume)
{
    VOLUME_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SYS_VOLUME;
    if (bank != BANK_ALL) {
        request.bank = bank & 0xF;
    } else {
        request.bank = bank;
    }
    request.volume = volume & 0x7F;
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}

int mlSysSetMasterFade(int volume, int time)
{
    return mlSysSetBankFade(BANK_ALL, volume, time);
}

int mlSysSetBankFade(int bank, int volume, int time)
{
    FADE_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SYS_FADE;
    if (bank != BANK_ALL) {
        request.bank = bank & 0xF;
    } else {
        request.bank = bank;
    }
    request.volume = volume & 0x7F;
    request.time = time;
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}

int mlSysResetMasterFade()
{
    return mlSysResetBankFade(BANK_ALL);
}

int mlSysResetBankFade(int bank)
{
    RESET_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SYS_RESET_FADE;
    if (bank != BANK_ALL) {
        request.bank = bank & 0xF;
    } else {
        request.bank = bank;
    }
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}
