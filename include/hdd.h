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
    FILE_ID_TEX = 319, /* IDTexTop.dat: behind it are the textures of the menus */
    FILE_ETC_TEST00 = 895,
    FILE_WEP_PARAM = 1332, /* WEP_PARAM of the weapons, one file for each character */
    FILE_EXTFONT_JAPANESE = 901, /* pictures of the buttons for the texts */
    FILE_EXTFONT_ENGLISH = 902,
    FILE_EXTFONT_GERMAN = 903,
    FILE_EXTFONT_ITALIAN = 904,
    FILE_EXTFONT_FRENCH = 905,
    FILE_EXTFONT_SPANISH = 906,
    FILE_UNIT_ROOT = 5446, /* the ways of the units, one file for each scenery (cBlockRoot) */
    FILE_PARTS_TEX_UNIQ = 5522, /* which pieces of the models share a texture (cPartsManager::texUniqList) */
    FILE_EMI_COMMON = 4034, /* emitters of the effects: everywhere, menus, one for each scenery */
    FILE_EMI_ID = 4035,
    FILE_EMI_ROOM = 4059,
    FILE_EFF_CORE_TEX = 5422, /* textures of the effects, and how they are used */
    FILE_EFF_CORE_ANM = 5423,
    FILE_SET_GENE = 5484 /* where groups of enemies come from, one file for each stage (cSetGene) */
};

/* Reads a file into new memory. With a number from the archive on the disc, with a name from the developers' PC;
   *size gets its size, rounded up to whole sectors. */
void *FileReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);
void *FileReadAlloc(const char *name, cMemory::HEAP_KIND kind, u32 *size);
bool canReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);
void convDVDName(char *name);

#endif
