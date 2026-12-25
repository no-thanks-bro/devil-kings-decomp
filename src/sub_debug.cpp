/* For the developers: reads files (from the disc) and writes them (to their PC), shows the input of the controllers
   on the screen, prints memory as text. */
#include "sub_debug.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "eekernel.h"
#include "eprintf.h"
#include "global.h"
#include "hdd.h"
#include "sifdev.h"
#include "stdio.h"

enum
{
    NAME_SIZE = 256,
    SECTOR_SIZE = 2048
};

int Load_file(const char *name, u8 *data)
{
    char path[NAME_SIZE];
    int size;

    sceSnprintf(path, NAME_SIZE, "host0:%s", name);
    convDVDName(path);
    FlushCache(WRITEBACK_DCACHE);
    int fd = sceOpen(path, SCE_RDONLY);
    if (fd >= 0) {
        size = sceLseek(fd, 0, SCE_SEEK_END);
        sceLseek(fd, 0, SCE_SEEK_SET);
        sceRead(fd, data, size);
        sceClose(fd);
    } else {
        size = -1;
    }
    return size;
}

int Check_file_size(const char *name)
{
    char path[NAME_SIZE];
    int size;

    sceSnprintf(path, NAME_SIZE, "host0:%s", name);
    convDVDName(path);
    FlushCache(WRITEBACK_DCACHE);
    int fd = sceOpen(path, SCE_RDONLY);
    if (fd >= 0) {
        size = sceLseek(fd, 0, SCE_SEEK_END);
        sceClose(fd);
        size = (size + SECTOR_SIZE - 1) / SECTOR_SIZE * SECTOR_SIZE;
    } else {
        size = -1;
    }
    return size;
}

int Save_file(const char *name, u8 *data, u32 size)
{
    char path[NAME_SIZE];
    int written;

    sceSnprintf(path, NAME_SIZE, "host0:%s", name);
    FlushCache(WRITEBACK_DCACHE);
    int fd = sceOpen(path, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    if (fd >= 0) {
        written = sceWrite(fd, data, size);
        sceClose(fd);
    } else {
        written = -1;
    }
    return written;
}

bool Delete_file(const char *name)
{
    char path[NAME_SIZE];

    sceSnprintf(path, NAME_SIZE, "host0:%s", name);
    FlushCache(WRITEBACK_DCACHE);
    return sceRemove(path) == 0;
}

bool Check_file_exist(const char *name)
{
    char path[NAME_SIZE];

    sceSnprintf(path, NAME_SIZE, "host0:%s", name);
    convDVDName(path);
    FlushCache(WRITEBACK_DCACHE);
    int fd = sceOpen(path, SCE_RDONLY);
    if (fd >= 0) {
        sceClose(fd);
        return true;
    }
    return false;
}

void Disp_keypad(u32 x, u32 y)
{
    JOY_WORK *pad = Sys.pad;
    eprintf(x, y, 0, 0, "on:%04x old:%04x trg:%04x rel:%04x", pad[0].on, pad[0].old, pad[0].trg, pad[0].off);
    eprintf(x, y + 8, 0, 0, "rh:%04x rv:%04x lh:%04x lv:%04x", pad[0].rawRightX, pad[0].rawRightY, pad[0].rawLeftX, pad[0].rawLeftY);
    eprintf(x, y + 16, 0, 0, "rep:%04x repeat:%04x", pad[0].repeat, pad[0].repeatSlow);
    eprintf(x, y + 32, 0, 0, "on:%04x old:%04x trg:%04x rel:%04x", pad[1].on, pad[1].old, pad[1].trg, pad[1].off);
    eprintf(x, y + 40, 0, 0, "rh:%04x rv:%04x lh:%04x lv:%04x", pad[1].rawRightX, pad[1].rawRightY, pad[1].rawLeftX, pad[1].rawLeftY);
    eprintf(x, y + 48, 0, 0, "rep:%04x repeat:%04x", pad[1].repeat, pad[1].repeatSlow);
}

void Disp_mem(u32 *data, u32 lines)
{
    for (u32 i = 0; i < lines; i++) {
        scePrintf("%08x ", data);
        scePrintf("%08x %08x %08x %08x\n", data[0], data[1], data[2], data[3]);
        data += 4;
    }
    scePrintf("\n");
}
