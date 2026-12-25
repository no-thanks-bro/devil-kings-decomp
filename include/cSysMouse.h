/* Reads the USB mouse through Sony's driver on the I/O processor. */
#ifndef CSYSMOUSE_H
#define CSYSMOUSE_H

#include "types.h"
#include "sif.h"
#include "cMouse.h"

/* The bytes of the reply that lists the connected mice. */
enum
{
    USBMOUSE_INFO_MAX_CONNECT,
    USBMOUSE_INFO_NOW_CONNECT,
    USBMOUSE_INFO_STATUS /* one for each mouse, not 0: connected */
};

class cSysMouse : public cMouse
{
public:
    void initialize();
    void execute();
    void terminate();
    static void rpccall_end(void *para);

private:
    enum { PACKET_SIZE = 0x20 };

    int isBound;                                                 /* 0x04 */
    sceSifClientData client;                                     /* 0x08 */
    u32 sendBuffer[PACKET_SIZE / 4] __attribute__((aligned(64))); /* 0x40 */
    u8 info[PACKET_SIZE] __attribute__((aligned(64)));           /* 0x80 */
    s8 data[PACKET_SIZE] __attribute__((aligned(64)));           /* 0xC0 */
    u8 location[PACKET_SIZE] __attribute__((aligned(64)));       /* 0x100 */
};

#endif
