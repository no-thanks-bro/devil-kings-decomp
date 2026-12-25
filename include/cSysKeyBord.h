/* Reads the USB keyboard through Sony's driver on the I/O processor. */
#ifndef CSYSKEYBORD_H
#define CSYSKEYBORD_H

#include "types.h"
#include "sif.h"
#include "cKeyBord.h"

/* The bytes of the reply that lists the connected keyboards. */
enum
{
    USBKEYBD_INFO_MAX_CONNECT,
    USBKEYBD_INFO_NOW_CONNECT,
    USBKEYBD_INFO_STATUS /* one for each keyboard, not 0: connected */
};

class cSysKeyBord : public cKeyBord
{
public:
    void initialize();
    void execute();
    void terminate();
    static void rpccall_end(void *para);

private:
    enum { PACKET_SIZE = 0x80 };

    int isBound;                                                 /* 0x04 */
    sceSifClientData client;                                     /* 0x08 */
    u32 sendBuffer[PACKET_SIZE / 4] __attribute__((aligned(64))); /* 0x40 */
    u8 info[PACKET_SIZE] __attribute__((aligned(64)));           /* 0xC0 */
    s8 data[PACKET_SIZE] __attribute__((aligned(64)));           /* 0x140 */
    u8 location[PACKET_SIZE] __attribute__((aligned(64)));       /* 0x1C0 */
};

#endif
