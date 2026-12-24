/*@ cseRequestSe@main:0x120288 mlSysSetBankVolume cseSendBd2Spu mcGetStatus mcGetAccessErrorRslt mcGetTargetPortNo */
#include "sample.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    u32 cmd;
    u32 arg;
    u8 bank;
    u8 volume;
    u8 pad[2];
} RPC_PACKET;

void *memset(void *dst, int c, u32 size);
int mlRpcQueueSetData(u32 kind, void *data, u32 size);
int mlSeSendBd2Spu(int no, int size, int data);

int mlSysSetBankVolume(int bank, int volume)
{
    RPC_PACKET packet;
    memset(&packet, 0, sizeof(packet));
    packet.cmd = 0x1000000A;
    if (bank != 0xFF)
        packet.bank = bank & 15;
    else
        packet.bank = bank;
    packet.volume = volume & 0x7F;
    mlRpcQueueSetData(1, &packet, sizeof(packet));
    return 0;
}

int cseSendBd2Spu(int no, int data, int size)
{
    return mlSeSendBd2Spu(no, size, data);
}

typedef struct
{
    int active; /* 0x000 */
    u8 field_0x004[0x180];
    u32 status; /* 0x184 */
    u8 field_0x188[4];
    int accessError; /* 0x18C */
    u8 field_0x190[0x14];
    int targetPort; /* 0x1A4 */
} MC_WORK;
extern MC_WORK mcWork;

u32 mcGetStatus(void)
{
    if (mcWork.active)
        return mcWork.status;
    return 0;
}

int mcGetAccessErrorRslt(void)
{
    if (!(mcGetStatus() & 0x8000000))
        return 0;
    return mcWork.accessError;
}

int mcGetTargetPortNo(void)
{
    if (mcGetStatus() < 2)
        return -10;
    return mcWork.targetPort;
}

typedef struct
{
    u16 flag; /* 0x00 */
} SE_REQUEST;

typedef struct
{
    u8 field_0x00[4];
    u16 flag; /* 0x04 */
} SE_DATA;

enum
{
    SE_FLAG_KEEP = 2,
    SE_FLAG_STEREO = 8
};

extern void (*cseRequestCallback)(SE_REQUEST *request, SE_DATA *data);
int PlaySe(SE_REQUEST *request, u16 volume, u16 pan);

int cseRequestSe(SE_DATA *data, SE_REQUEST *request, int volume, int pan)
{
    if (data->flag & SE_FLAG_KEEP)
        request->flag = data->flag & ~SE_FLAG_STEREO;
    else
        request->flag = data->flag | SE_FLAG_STEREO;
    if (cseRequestCallback)
        cseRequestCallback(request, data);
    PlaySe(request, volume, pan);
    return 0;
}

#ifdef __cplusplus
}
#endif
