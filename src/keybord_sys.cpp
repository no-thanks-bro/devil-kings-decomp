/* Reads the USB keyboard. */
#include "cSysKeyBord.h"
#include "stdio.h"

/* The commands of the driver. */
enum
{
    USBKEYBD_GET_INFO = 1,
    USBKEYBD_READ = 2,
    USBKEYBD_GET_LOCATION = 3
};

enum { LOCATION_DEPTH = 7 };

static volatile int rpcEnd;

void cSysKeyBord::initialize() {}

/* Asks the USB driver on the I/O processor for the keyboards and gives the data of the first one that has any to
   update(). port: the last number in its location that is not 0. */
void cSysKeyBord::execute()
{
    u32 port = 0;

    if (isBound) {
        int error;

        rpcEnd = 0;
        error = sceSifCallRpc(&client, USBKEYBD_GET_INFO, 0, sendBuffer, PACKET_SIZE, info, PACKET_SIZE, rpccall_end, NULL);
        if (error != 0) {
            scePrintf("Error%d : sceUsbMouseGetInfo\n", error);
            return;
        }
        do {
        } while (rpcEnd != 1);

        for (u32 no = 0; no < info[USBKEYBD_INFO_MAX_CONNECT]; no++) {
            if (info[USBKEYBD_INFO_STATUS + no] != 0) {
                sendBuffer[0] = no;
                rpcEnd = 0;
                error = sceSifCallRpc(&client, USBKEYBD_READ, 0, sendBuffer, PACKET_SIZE, data, PACKET_SIZE, rpccall_end, NULL);
                if (error != 0) {
                    scePrintf("Error%d : sceUsbKeybdRead\n", error);
                    continue;
                }
                do {
                } while (rpcEnd != 1);
                if (data[1] != 0) {
                    sendBuffer[0] = no;
                    rpcEnd = 0;
                    error = sceSifCallRpc(&client, USBKEYBD_GET_LOCATION, 0, sendBuffer, PACKET_SIZE, location, PACKET_SIZE,
                                          rpccall_end, NULL);
                    if (error != 0) {
                        scePrintf("Error%d : sceUsbKeybdGetLocation\n", error);
                        continue;
                    }
                    do {
                    } while (rpcEnd != 1);
                    for (u32 i = 0; i < LOCATION_DEPTH; i++) {
                        if (location[i] != 0) {
                            port = location[i];
                        }
                    }
                    update(data, no, port);
                    return;
                }
            }
        }
        update(NULL, 0, 0);
    }
}

void cSysKeyBord::terminate() {}

void cSysKeyBord::rpccall_end(void *para)
{
    rpcEnd = 1;
}
