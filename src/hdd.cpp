/* Files that are read as a whole. */
#include "hdd.h"
#include "cADX.h"
#include "libc.h"
#include "sifdev.h"
#include "stdio.h"

#include "filename.inc"

enum
{
    NAME_SIZE = 256,
    SECTOR_SIZE = 2048
};

void *FileReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size)
{
    return Adx.afsReadAlloc(fileNo, kind, size);
}

void *FileReadAlloc(const char *name, cMemory::HEAP_KIND kind, u32 *size)
{
    char path[NAME_SIZE];
    void *buffer = NULL;

    sceSnprintf(path, NAME_SIZE, "host0:d:%s", name);
    convDVDName(path);
    int fd = sceOpen(path, SCE_RDONLY);
    if (fd >= 0) {
        int fileSize = sceLseek(fd, 0, SCE_SEEK_END);
        fileSize = (fileSize + SECTOR_SIZE - 1) / SECTOR_SIZE * SECTOR_SIZE;
        sceLseek(fd, 0, SCE_SEEK_SET);
        buffer = Memory.allocHeap(fileSize, kind, 0, 0x80, "D:/muhon/prog/hdd.cpp", 154);
        if (buffer != NULL)
            sceRead(fd, buffer, fileSize);
        sceClose(fd);
        if (size != NULL)
            *size = fileSize;
    }
    return buffer;
}

bool canReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size)
{
    return true;
}

/* "host0:d:dir/file" -> "cdrom0:\DIR\FILE;1" */
void convDVDName(char *name)
{
    char path[NAME_SIZE];
    char work[NAME_SIZE];
    char *p = name;
    int i = 0;

    memset(work, 0, NAME_SIZE);
    for (; *p != ':'; i++, p++)
        work[i] = *p;
    memcmp(work, "host0", 5); /* the result is not used: every name becomes one on the disc */
    p++;
    sceSnprintf(path, NAME_SIZE, "cdrom0:");
    if (strncasecmp(p, "d:", 2) == 0) {
        while (*p != ':')
            p++;
        p++;
    }

    memset(work, 0, NAME_SIZE);
    for (i = 0; *p != '\0'; i++, p++) {
        if (*p >= 'a' && *p <= 'z')
            work[i] = *p - ('a' - 'A');
        else if (*p == '/')
            work[i] = '\\';
        else
            work[i] = *p;
    }
    strcat(path, work);
    strcat(path, ";1");
    sceSnprintf(name, NAME_SIZE - 1, "%s", path);
}
