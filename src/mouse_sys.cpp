/* Reads the USB mouse. */
#include "cSysMouse.h"
#include "stdio.h"

/* The commands of the driver. */
enum
{
    USBMOUSE_GET_INFO = 1,
    USBMOUSE_READ = 2,
    USBMOUSE_GET_LOCATION = 3
};

enum { LOCATION_DEPTH = 7 };

static volatile int rpcEnd;

void cSysMouse::initialize() {}

/* Asks the USB driver on the I/O processor for the mice and gives the data of the first one that has any to update().
   port: the last number in its location that is not 0. */
void cSysMouse::execute()
{
    u32 port = 0;

    if (isBound) {
        int error;

        rpcEnd = 0;
        error = sceSifCallRpc(&client, USBMOUSE_GET_INFO, 0, sendBuffer, PACKET_SIZE, info, PACKET_SIZE, rpccall_end, NULL);
        if (error != 0) {
            scePrintf("Error%d : sceUsbMouseGetInfo\n", error);
            return;
        }
        do {
        } while (rpcEnd != 1);

        for (u32 no = 0; no < info[USBMOUSE_INFO_MAX_CONNECT]; no++) {
            if (info[USBMOUSE_INFO_STATUS + no] != 0) {
                rpcEnd = 0;
                sendBuffer[0] = no;
                error = sceSifCallRpc(&client, USBMOUSE_GET_LOCATION, 0, sendBuffer, PACKET_SIZE, location, PACKET_SIZE,
                                      rpccall_end, NULL);
                if (error != 0) {
                    scePrintf("Error%d : sceUsbMouseGetLocation\n", error);
                    continue;
                }
                do {
                } while (rpcEnd != 1);
                while (true) {
                    rpcEnd = 0;
                    sendBuffer[0] = no;
                    error = sceSifCallRpc(&client, USBMOUSE_READ, 0, sendBuffer, PACKET_SIZE, data, PACKET_SIZE, rpccall_end, NULL);
                    if (error != 0) {
                        scePrintf("Error%d : sceUsbMouseRead\n", error);
                        break;
                    }
                    do {
                    } while (rpcEnd != 1);
                    if (data[0] == 0) {
                        break;
                    }
                    for (u32 i = 0; i < LOCATION_DEPTH && location[i] != 0; i++) {
                        port = location[i];
                    }
                    update(data, no, port);
                    return;
                }
            }
        }
        update(NULL, 0, 0);
    }
}

void cSysMouse::terminate() {}

void cSysMouse::rpccall_end(void *para)
{
    rpcEnd = 1;
}
