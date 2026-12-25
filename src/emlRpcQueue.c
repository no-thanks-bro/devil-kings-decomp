/* The queue of requests that wait for the I/O processor. */
#include "emlRpcQueue.h"
#include "cselib.h"
#include "eflSifRpc.h"
#include "libc.h"

enum { QUEUE_MAX = 32 };

typedef struct REQUEST
{
    u32 kind;
    u32 data[16];
    u32 size;
} REQUEST;

static REQUEST queue[QUEUE_MAX] __attribute__((aligned(64)));
static u32 write_pos;
static u32 read_pos;
static u32 queue_num;
static u32 transfer_num; /* requests of the kind RPC_TRANSFER */

int mlRpcQueueInit()
{
    write_pos = 0;
    read_pos = 0;
    queue_num = 0;
    transfer_num = 0;
    return 0;
}

/* Puts a request into the queue; returns how many are in it, -1 = the queue is full */
int mlRpcQueueSetData(u32 kind, void *data, u32 size)
{
    if (queue_num == QUEUE_MAX) {
        scePrintf("mlRpcQueueSetData : Queue is full!\n");
        return -1;
    }
    queue[write_pos].kind = kind;
    queue[write_pos].size = size;
    memset(queue[write_pos].data, 0, sizeof(queue[write_pos].data));
    memcpy(queue[write_pos].data, data, size);
    write_pos = (write_pos + 1) % QUEUE_MAX;
    queue_num++;
    if (kind == RPC_TRANSFER) {
        transfer_num++;
    }
    return queue_num;
}

/* Sends what is in the queue. A request that the I/O processor refuses goes to the end of the queue. */
int mlRpcQueueSend()
{
    int *reply;
    u32 i;

    for (i = queue_num; i != 0; i--) {
        reply = flSifRpcSend(queue[read_pos].kind, queue[read_pos].data, queue[read_pos].size);
        if (*reply >= 0) {
            queue_num--;
            if (queue[read_pos].kind == RPC_TRANSFER) {
                transfer_num--;
            }
        } else if (mlRpcQueueSetData(queue[read_pos].kind, queue[read_pos].data, queue[read_pos].size) >= 0) {
            queue_num--;
            if (queue[read_pos].kind == RPC_TRANSFER) {
                transfer_num--;
            }
        } else { /* the queue is full, so the request already lies at its end */
            write_pos = (write_pos + 1) % QUEUE_MAX;
        }
        read_pos = (read_pos + 1) % QUEUE_MAX;
    }
    return queue_num;
}

int mlRpcQueueGetNumVtransReq()
{
    return transfer_num;
}
