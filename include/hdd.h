#ifndef HDD_H
#define HDD_H

#include "cMemory.h"

/* The names of the files, by their number. */
extern const char *Filename[];
extern const char *Filename01[];
extern const char *Filename02[];

/* Numbers of files. */
enum
{
    FILE_ID_TEX = 319 /* IDTexTop.dat: behind it are the textures of the menus */
};

/* Reads a file into new memory. With a number from the archive on the disc, with a name from the developers' PC;
   *size gets its size, rounded up to whole sectors. */
void *FileReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);
void *FileReadAlloc(const char *name, cMemory::HEAP_KIND kind, u32 *size);
bool canReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);
void convDVDName(char *name);

#endif
