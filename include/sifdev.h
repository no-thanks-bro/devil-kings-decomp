/* Files of the I/O processor (Sony's libkernel). */
#ifndef SIFDEV_H
#define SIFDEV_H

#include "types.h"

enum { SCE_RDONLY = 1, SCE_WRONLY = 2, SCE_CREAT = 0x200, SCE_TRUNC = 0x400 };
enum { SCE_SEEK_SET = 0, SCE_SEEK_CUR = 1, SCE_SEEK_END = 2 };

#ifdef __cplusplus
extern "C" {
#endif
int sceOpen(const char* name, int flag, ...);
int sceClose(int fd);
int sceRead(int fd, void* buffer, int size);
int sceWrite(int fd, const void* buffer, int size);
int sceRemove(const char* name);
int sceLseek(int fd, int offset, int whence);
int sceSifStopModule(int id, int args, const char* argp, int* result);
int sceSifUnloadModule(int id);
#ifdef __cplusplus
}
#endif

#endif
