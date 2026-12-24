typedef unsigned char u8; typedef unsigned int u32;
struct PKT { u32 cmd; u32 a; u8 b, c, d, e; };
void *memset(void *, int, u32); int mlRpcQueueSetData(u32, void *, u32); int mlSeSendBd2Spu(int, int, int);
int mlSysSetBankVolume(int bank, int vol) { struct PKT p; memset(&p, 0, 12); p.cmd = 0x1000000a; if (bank != 0xff) p.b = bank & 15; else p.b = bank; p.c = vol & 0x7f; mlRpcQueueSetData(1, &p, 12); return 0; }
int cseSendBd2Spu(int a, int b, int c) { return mlSeSendBd2Spu(a, c, b); }
static int transfer_num;
int mlRpcQueueGetNumVtransReq() { return transfer_num; }
