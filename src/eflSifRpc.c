/* Sends the requests to the I/O processor. */
#include "eflSifRpc.h"
#include "cselib.h"
#include "eekernel.h"
#include "libc.h"
#include "sif.h"

#define SOURCE_FILE "D:/muhon/prog/CSE/eflSifRpc.c"

#define ALIGN64 __attribute__((aligned(64)))

/* The programs on the I/O processor that take the requests */
enum
{
    COMMAND_SERVER = 0x01234567,
    STATUS_SERVER = 0x09876543,
    THREAD_SERVER = 0x77755500
};

static sceSifClientData command_client;
static sceSifClientData status_client;
static sceSifClientData thread_client;

static struct
{
    u8 send[0x40];
    u8 receive[0x40];
} command_buffer ALIGN64;

static struct
{
    u8 send[0x20];
    u8 receive[0x20];
} status_buffer ALIGN64;

static u8 thread_send[0x10] ALIGN64;
static u8 thread_receive[0x400] ALIGN64;

/* The current request */
static sceSifClientData *client;
static u8 *send_buffer;
static u8 *receive_buffer;
static u32 send_size;
static u32 receive_size;

static int rpc_sema; /* created, but never waited for */

int flSifRpcInit()
{
    SemaParam sema;

    sema.initCount = 1;
    sema.maxCount = 1;
    rpc_sema = CreateSema(&sema);
    if (rpc_sema == -1) {
        scePrintf("[CSE] Missing at CreateSema\n");
        CSE_ASSERT(0, 0x4E);
    }
    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&command_client, COMMAND_SERVER, 0) < 0) {
            scePrintf("sndtest(EE_RPC) : Error : sceSifBindRpc \n");
            CSE_ASSERT(0, 0x5F);
        }
        DelayThread(1000);
    } while (command_client.serve == NULL);
    do {
        if (sceSifBindRpc(&status_client, STATUS_SERVER, 0) < 0) {
            scePrintf("sndtest(EE_RPC) : Error : sceSifBindRpc \n");
            CSE_ASSERT(0, 0x71);
        }
        DelayThread(1000);
    } while (status_client.serve == NULL);
    do {
        if (sceSifBindRpc(&thread_client, THREAD_SERVER, 0) < 0) {
            scePrintf("sndtest(EE_RPC) : Error : sceSifBindRpc \n");
            CSE_ASSERT(0, 0x84);
        }
        DelayThread(1000);
    } while (thread_client.serve == NULL);
    return 0;
}

/* Sends a request and waits for the reply */
void *flSifRpcSend(u32 kind, void *data, u32 size)
{
    int result;

    switch (kind) {
    case RPC_COMMAND:
    case RPC_TRANSFER:
    case RPC_INIT:
        memset(command_buffer.send, 0xFF, sizeof(command_buffer.send));
        memset(command_buffer.receive, 0xFF, sizeof(command_buffer.receive));
        memcpy(command_buffer.send, data, size <= sizeof(command_buffer.send) ? size : sizeof(command_buffer.send));
        client = &command_client;
        send_buffer = command_buffer.send;
        receive_buffer = command_buffer.receive;
        send_size = sizeof(command_buffer.send);
        receive_size = sizeof(command_buffer.receive);
        break;
    case RPC_STATUS:
        memset(status_buffer.send, 0xFF, sizeof(status_buffer.send));
        memset(status_buffer.receive, 0xFF, sizeof(status_buffer.receive));
        memcpy(status_buffer.send, data, size <= sizeof(status_buffer.send) ? size : sizeof(status_buffer.send));
        client = &status_client;
        send_buffer = status_buffer.send;
        receive_buffer = status_buffer.receive;
        send_size = sizeof(status_buffer.send);
        receive_size = sizeof(status_buffer.receive);
        break;
    case RPC_THREAD: /* data is not sent */
        memset(thread_send, 0xFF, sizeof(thread_send));
        memset(thread_receive, 0xFF, sizeof(thread_receive));
        client = &thread_client;
        send_buffer = thread_send;
        receive_buffer = thread_receive;
        send_size = sizeof(thread_send);
        receive_size = sizeof(thread_receive);
        break;
    default:
        scePrintf("sndtest(EE_RPC) : Error : Unknown command.\n");
        return NULL;
    }
    while (sceSifCheckStatRpc(&client->rpcd) == 1) {
    }
    FlushCache(WRITEBACK_DCACHE);
    do {
        result = sceSifCallRpc(client, kind, 0, send_buffer, send_size, receive_buffer, receive_size, NULL, NULL);
        if (result < 0) {
            scePrintf("sceSifCallRpc : error!\n");
        }
    } while (result != 0);
    return receive_buffer;
}
