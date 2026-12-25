#ifndef COBJLOAD_H
#define COBJLOAD_H

#include "cMemory.h"
#include "types.h"

/* Numbers of the files on the disc: the first one of each kind that cObjLoad knows. */
enum
{
    FILE_PKM_TOP = 0x9CD, /* motions */
    FILE_PKS_TOP = 0xA1E, /* sequences */
    FILE_MDB_TOP = 0xA49, /* models */
    FILE_T32_TOP = 0xE39, /* textures */
    FILE_SCR_GROUND_TOP = 0x14CE, /* textures of the ground, one for each scenery */
    FILE_SCR_TOP = 0x1505,        /* textures of the models that stand on it */
    FILE_SCR_TOP_20 = 0x14F8, /* the same, from number 0x20 on */
    FILE_NONE = 0x19A6
};

/* The models, motions, sequences and textures of the units in a battle. They come together in three files for each
   player and room; what a unit asks for beforehand is marked and loaded alone when the files lack it. */
class cObjLoad
{
public:
    enum
    {
        MDB_NUM = 523,
        PKM_NUM = 81,
        PKS_NUM = 43,
        T32_NUM = 302,
        /* words of the flags, one bit for each file */
        MDB_FLAG_NUM = (MDB_NUM + 31) / 32,
        PKM_FLAG_NUM = (PKM_NUM + 31) / 32,
        PKS_FLAG_NUM = (PKS_NUM + 31) / 32,
        T32_FLAG_NUM = (T32_NUM + 31) / 32,
        MDB_EXTRA_NUM = 50, /* models without a file number: mdbPtrSet() */
        MDB_LIST_MAX = 150
    };

    cObjLoad() {}
    virtual ~cObjLoad() {}
    void Initialize();
    void Release();
    int pksLoad(u32 fileNo);
    int pkmLoad(u32 fileNo);
    int t32Load(u32 fileNo, cMemory::HEAP_KIND kind);
    int mdbLoad(u32 fileNo);
    void t32AllLoad();
    void mdbAllLoad();
    void pkmAllLoad();
    void pksAllLoad();
    void noPackDataLoad();
    void mdbPartsLoad();
    int mdbPtrSet(u32 data);
    void *getPkmPtr(u32 fileNo);
    void *getPksPtr(u32 fileNo);
    void *getMdbPtr(u32 fileNo);
    int ckMdbLoad(u32 fileNo);
    void *getT32Ptr(u32 fileNo);

    u32 mdbFlag[MDB_FLAG_NUM];           /* 0x0000: asked for; Flg_on(), counted from FILE_MDB_TOP */
    u32 t32Flag[T32_FLAG_NUM];           /* 0x0044: loaded */
    u32 t32EmPlFlag[T32_FLAG_NUM];       /* 0x006C: of a character who is there as an enemy, loaded by cEmCtrl::EmDataSetup() */
    u32 pkmFlag[PKM_FLAG_NUM];           /* 0x0094 */
    u32 pksFlag[PKS_FLAG_NUM];           /* 0x00A0 */
    void *mdb[MDB_NUM + MDB_EXTRA_NUM];  /* 0x00A8 */
    void *pkm[PKM_NUM];                  /* 0x099C */
    void *pks[PKS_NUM];                  /* 0x0AE0 */
    void *t32[T32_NUM];                  /* 0x0B8C */
    u32 mdbListNum;                      /* 0x1044 */
    int mdbExtraNo;                      /* 0x1048: the place in mdb for the next mdbPtrSet() */
    void *mdbList[MDB_LIST_MAX];         /* 0x104C: all models that are there */
    /* 0x12A4: virtual table */
}; /* size 0x12A8 */

extern cObjLoad ObjLoad; /* 0x583F90 */
extern int Pack_data_top[22]; /* for each player: the number of its first file; three for each room */

#endif
