/* The connection to the I/O processor (Sony's libkernel). */
#ifndef SIF_H
#define SIF_H

#include "types.h"

typedef void (*sceSifEndFunc)(void *);

typedef struct sceSifRpcData
{
    void *paddr;
    u32 pid;
    int tid;
    u32 mode;
} sceSifRpcData;

typedef struct sceSifClientData
{
    sceSifRpcData rpcd;
    u32 command; /* 0x10 */
    void *buff;
    void *gp;
    sceSifEndFunc func;
    void *para;
    void *serve; /* 0x24 */
} sceSifClientData;

#ifdef __cplusplus
extern "C" {
#endif
void sceSifInitRpc(u32 mode);
int sceSifBindRpc(sceSifClientData *client, u32 id, u32 mode);
int sceSifCallRpc(sceSifClientData *client, u32 command, u32 mode, void *send, int sendSize, void *receive, int receiveSize,
                  sceSifEndFunc func, void *para);
int sceSifCheckStatRpc(sceSifRpcData *rpcd);
#ifdef __cplusplus
}
#endif

#endif
