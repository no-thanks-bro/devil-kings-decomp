#ifndef EFLSIFRPC_H
#define EFLSIFRPC_H

#include "types.h"

/* The first two words of everything that is sent to the I/O processor */
typedef struct RPC_HEAD
{
    u32 command; /* 0x0: what the I/O processor is asked to do */
    u32 guid;    /* 0x4 */
} RPC_HEAD;

/* RPC_HEAD::command */
enum
{
    SE_KEY_ON = 0x10000000,
    SE_KEY_OFF = 0x10000001,
    SE_STOP = 0x10000002,
    SE_CHANGE = 0x10000003,
    SE_LFO = 0x10000004,
    SE_SET_CONDITION = 0x10000006,
    SE_EFFECT = 0x10000007,
    SE_MIX = 0x10000008,
    SYS_MONO = 0x10000009,
    SYS_VOLUME = 0x1000000A,
    SYS_FADE = 0x1000000B,
    SYS_RESET_FADE = 0x1000000C,
    GET_TRANS_STATUS = 0x20000000,
    GET_VOICE_STATUS = 0x20000001,
    GET_USED_VOICES = 0x20000002,
    GET_THREAD_STATUS = 0x20000003,
    SEND_BD = 0x30000000
};

/* The request SEND_BD: copies the sounds of a bank into the memory of the sound chip */
typedef struct TRANSFER_REQUEST
{
    RPC_HEAD head;
    const void *data; /* 0x08 */
    u32 addr;         /* 0x0C */
    u32 size;         /* 0x10 */
} TRANSFER_REQUEST;

/* The kinds of requests */
enum
{
    RPC_COMMAND = 1,
    RPC_STATUS = 2,
    RPC_TRANSFER = 3,
    RPC_THREAD = 0x63,
    RPC_INIT = 0x309
};

#ifdef __cplusplus
extern "C" {
#endif
int flSifRpcInit();
void *flSifRpcSend(u32 kind, void *data, u32 size);
#ifdef __cplusplus
}
#endif

#endif
