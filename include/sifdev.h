/* File access through the I/O processor (Sony's libkernel). */
#ifndef SIFDEV_H
#define SIFDEV_H

#include "types.h"

enum { SCE_RDONLY = 1, SCE_WRONLY = 2, SCE_RDWR = 3, SCE_APPEND = 0x100, SCE_CREAT = 0x200, SCE_TRUNC = 0x400 };
enum { SCE_SEEK_SET = 0, SCE_SEEK_CUR = 1, SCE_SEEK_END = 2 };

/* The information that sceDread() returns about a file */
struct sceIoStat
{
    u32 st_mode;
    u32 st_attr;
    u32 st_size;
    u8 st_ctime[8];
    u8 st_atime[8];
    u8 st_mtime[8];
    u32 st_hisize;
    u32 st_private[6];
};

struct sceIoDirent
{
    struct sceIoStat d_stat;
    char d_name[256];
    void *d_private;
};

#ifdef __cplusplus
extern "C" {
#endif
int sceOpen(const char *name, int flag, ...);
int sceClose(int fd);
int sceRead(int fd, void *buffer, int size);
int sceWrite(int fd, const void *buffer, int size);
int sceRemove(const char *name);
int sceLseek(int fd, int offset, int whence);
int sceDopen(const char *name);
int sceDclose(int fd);
int sceDread(int fd, struct sceIoDirent *entry);
int sceStdioConvertError(int kind, int error);
int sceSifInitIopHeap(void);
int sceSifRebootIop(const char *image);
int sceSifSyncIop(void);
int sceFsReset(void);
int sceSifLoadModule(const char *name, int args, const char *argp);
int sceSifStopModule(int id, int args, const char *argp, int *result);
int sceSifUnloadModule(int id);
#ifdef __cplusplus
}
#endif

#endif
