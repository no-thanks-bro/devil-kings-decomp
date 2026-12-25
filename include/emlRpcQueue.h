#ifndef EMLRPCQUEUE_H
#define EMLRPCQUEUE_H

#include "types.h"

/* The queue of requests to the I/O processor. The kinds are those of eflSifRpc.h. */

#ifdef __cplusplus
extern "C" {
#endif
int mlRpcQueueInit();
int mlRpcQueueSetData(u32 kind, void *data, u32 size);
int mlRpcQueueSend();
int mlRpcQueueGetNumVtransReq();
#ifdef __cplusplus
}
#endif

#endif
