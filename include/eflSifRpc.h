#ifndef EFLSIFRPC_H
#define EFLSIFRPC_H

#include "types.h"

/* The first two words of everything that is sent to the I/O processor */
typedef struct RPC_HEAD {
    u32 command;
    u32 guid;
} RPC_HEAD;

/* The kinds of requests */
enum {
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
void* flSifRpcSend(u32 kind, void* data, u32 size);
#ifdef __cplusplus
}
#endif

#endif
