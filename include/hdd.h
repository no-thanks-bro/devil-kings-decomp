#ifndef HDD_H
#define HDD_H

#include "cMemory.h"

/* The file names, by file number. */
extern const char *Filename[];
extern const char *Filename01[];
extern const char *Filename02[];

/* File numbers. */
enum
{
    FILE_ID_TEX = 319, /* IDTexTop.dat: the textures of the menus follow it */
    FILE_ETC_TEST00 = 895,
    FILE_EXTFONT_JAPANESE = 901, /* images of the buttons, used in texts */
    FILE_EXTFONT_ENGLISH = 902,
    FILE_EXTFONT_GERMAN = 903,
    FILE_EXTFONT_ITALIAN = 904,
    FILE_EXTFONT_FRENCH = 905,
    FILE_EXTFONT_SPANISH = 906,
    FILE_WEP_PARAM = 1332, /* WEP_PARAM of the weapons, one file for each character */
    FILE_EMI_COMMON = 4034, /* effect emitters: common, menus, then one file for each scenery */
    FILE_EMI_ID = 4035,
    FILE_EMI_ROOM = 4059,
    FILE_EFF_CORE_TEX = 5422, /* textures of the effects, and their animations */
    FILE_EFF_CORE_ANM = 5423,
    FILE_UNIT_ROOT = 5446, /* the routes of the units, one file for each scenery (cBlockRoot) */
    FILE_SET_GENE = 5484, /* the spawn points of enemies, one file for each stage (cSetGene) */
    FILE_PARTS_TEX_UNIQ = 5522 /* which pieces of the models share a texture (cPartsManager::texUniqList) */
};

/* Reads a file into newly allocated memory: by number from the archive on the disc, by name as a file of its own on
   the disc; *size receives its size, rounded up to whole sectors. */
void *FileReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);
void *FileReadAlloc(const char *name, cMemory::HEAP_KIND kind, u32 *size);
bool canReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);
void convDVDName(char *name);

#endif
