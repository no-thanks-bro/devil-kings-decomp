#ifndef CSETGENE_H
#define CSETGENE_H

#include "types.h"

/* A spawn point for groups of enemies. */
struct SET_GENE_DATA
{
    f32 x; /* 0x00 */
    f32 z; /* 0x04 */
    u8 id;      /* 0x08: Get_SetGeneData_ID() */
    u8 groupId; /* 0x09: the soldiers that appear (Group_id_tbl) */
};

/* The spawn points in one grid cell of the stage. */
struct SET_GENE_BLOCK
{
    u16 num;             /* 0x0 */
    SET_GENE_DATA *data; /* 0x4 */
};

/* The spawn point file of a stage; the spawn points follow. */
struct SET_GENE_FILE
{
    u16 num; /* 0x00: number of spawn points; they are sorted by grid cell */
    u8 field_0x02[0xE]; /* 0x02: not used */
}; /* size 0x10 */

class cSetGene
{
public:
    enum
    {
        BLOCK_LINE_NUM = 60, /* the stage has 60 x 60 grid cells */
        BLOCK_NUM = BLOCK_LINE_NUM * BLOCK_LINE_NUM,
        /* a grid cell and its neighbours; up = the previous row */
        NEAR_UP_LEFT = 0,
        NEAR_UP = 1,
        NEAR_UP_RIGHT = 2,
        NEAR_LEFT = 3,
        NEAR_CENTER = 4,
        NEAR_RIGHT = 5,
        NEAR_DOWN_LEFT = 6,
        NEAR_DOWN = 7,
        NEAR_DOWN_RIGHT = 8,
        NEAR_BLOCK_NUM = 9,
        CLIP_BLOCK_NUM = 27, /* number of grid cells that are drawn */
        FAR_BLOCK_NUM = 3
    };

    cSetGene();
    ~cSetGene();
    void Initialize();
    void Release();
    SET_GENE_BLOCK *Get_SetGeneData(u16 blockNo);
    SET_GENE_BLOCK *Get_SetGeneData(f32 *pos);
    SET_GENE_DATA *Get_SetGeneData_ID(u8 id);
    u16 getBlockNo_pos(f32 x, f32 z);
    /* Returns 1 if this stage has no file. */
    int FileRead();
    /* Returns the grid cell next to the one that contains pos; dir: NEAR_UP_LEFT to NEAR_DOWN_RIGHT. -1 = outside of the stage. */
    int get_NearBlockNo(f32 *pos, u8 dir);
    /* Searches the grid cells around pos, starting at no (0 to 8), which is advanced. */
    SET_GENE_BLOCK *getGeneData_Block(f32 *pos, u8 &no);
    /* The same, but only for grid cells that are drawn and contain a spawn point. */
    SET_GENE_BLOCK *getGeneData_Block_ClipIn(f32 *pos, u8 &no);
    int check_ClipIn(int blockNo);
    /* Returns the three drawn grid cells farthest from the camera, -1 = none. */
    int *get_FarBlockNo();

    SET_GENE_BLOCK *blockData; /* 0x0: one entry for each grid cell */
    SET_GENE_DATA *geneData;   /* 0x4 */
    u16 geneNum;               /* 0x8 */
}; /* size 0xC */

extern cSetGene cSetG;

#endif
